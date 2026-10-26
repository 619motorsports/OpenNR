# Networking

## Two-word session copy

Main `005C1F00..005C1F14` now has a readable C++ body in `session_result_interface_copy.cpp`.
The native span contains 21 bytes and seven instructions.
It copies the DWORD at offset four before it reads and copies the DWORD at offset eight.
Volatile accesses preserve this order for overlapping records.
The full return value is the receiver, and the function removes its four-byte argument.
The method name `pair_005c1f00` describes these observed fields. It is not an original symbol.

Static byte checks and private Debug and Release compilation pass with `/W4 /WX`.
The compiled methods preserve both access order and the return contract.
Retained direct callers `005BFEE0` and `005C0270` remain unrecovered.
This adds one complete body without a storage owner or caller-integration claim.
No native or rebuilt function ran for this change.
Evidence: `.local/network/session-pair-copy-readable-v1`, including the executable digest, native bytes, caller listings, and compiled disassembly.

## Session interface copy in C++

Main `005C1BC0..005C1BFE` now uses nine explicit C++ assignments instead of a naked assembly body.
The 63-byte native span contains 21 instructions.
Each DWORD store precedes the next source read at offsets four through 36.
Volatile accesses preserve forward overlap, and offset zero remains unchanged.
The corrected return type preserves the full receiver address in EAX.
The original four-byte argument cleanup remains unchanged.

The recovered caller `005BF760` compiles against the corrected member declaration.
Its next instruction overwrites EAX with the next source field.
The other retained native caller, `005BFA00`, remains unrecovered.
Private Debug and Release compilation passes for both provider and caller with `/W4 /WX`.
Static inspection retains all nine ordered load/store pairs and the receiver return.
This replaces an existing body without a new body or storage owner.
No native or rebuilt function ran for this change.
Evidence: `.local/network/session-word-copy-readable-v1`, including native bytes, both caller listings, and compiled symbol checks.

## Simulation interface copy in C++

Main `005C14C0..005C16CD` now uses readable C++ loops instead of its naked assembly body.
The native span contains 526 bytes and 172 instructions.
The method retains separate byte and DWORD accesses, forward overlap, and both sparse arrays with 48 rows each.
Each sparse row copies two DWORDs and skips the third.
Later byte copies retain their original coverage of the final gap.
Offset zero and the DWORD at offset `0x430` remain unchanged.

The static access schedules match for all 2,247 load/store pairs and 3,900 copied bytes.
The corrected return type preserves the receiver address, and argument cleanup remains four bytes.
Private Debug and Release compilation passes for the provider and recovered caller `005BF760` with `/W4 /WX`.
The other retained native caller, `005BFA00`, remains unrecovered.
This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Evidence: `.local/network/simulation-copy-readable-v1`, including native bytes, access schedules, caller listings, and compiled symbol checks.

## Race interface copy in C++

Main `005C16D0..005C19B1` now uses readable C++ loops instead of its naked assembly body.
The native span contains 738 bytes and 221 instructions.
The method retains each byte, WORD, and DWORD access in native order.
Twelve sparse rows retain their third-DWORD gaps, including the later overwrite of the final gap.
Offsets zero, `0x25`, and `0xBD` retain their original four-byte gaps.

The static schedules match for all 6,044 load/store pairs and 16,152 copied bytes.
The corrected return type preserves the receiver address, and argument cleanup remains four bytes.
Private Debug and Release compilation passes for both provider and recovered caller `005BF760` with `/W4 /WX`.
The other retained native caller, `005BFA00`, remains unrecovered.
This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Evidence: `.local/network/race-copy-readable-v1`, including native bytes, access schedules, caller listings, and compiled symbol checks.

## Named interface copy in C++

Main `005C19C0..005C1A90` now uses readable C++ instead of its naked assembly body.
The native span contains 209 bytes and 71 instructions.
The method retains separate WORD and DWORD lanes, the byte field, and four skipped DWORDs.
The sparse records retain their original order and the later overwrite of the final gap.
The final 48 WORDs remain unaligned at offset `0x1E7`.

The static schedules match for all 166 load/store pairs and 563 copied bytes.
The corrected return type preserves the receiver address, and argument cleanup remains four bytes.
Private Debug and Release compilation passes for the provider and recovered caller `005BF760` with `/W4 /WX`.
The other retained native caller, `005BFA00`, remains unrecovered.
This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Evidence: `.local/network/named-copy-readable-v1`, including native bytes, access schedules, caller listings, and compiled symbol checks.

## Model interface copy in C++

Main `005C1AA0..005C1BB8` now uses readable C++ instead of its naked assembly body.
The native span contains 281 bytes and 83 instructions.
The method captures the source pointer once, then reuses its actual argument home as the live chunk counter.
The initial values are nine and 44. They are not fixed iteration limits.
Each chunk copies 130 DWORDs before the method reloads, decrements, and stores the home word.
The branch uses that decremented value, including unsigned wrap.

The return-address intrinsic locates the argument home at entry ESP plus four.
The method cannot inline, so this location remains its own caller boundary.
The remaining mixed-width fields and byte tails retain their native order.
The return value remains the receiver, and argument cleanup remains four bytes.

Without an argument-home overlap, the static schedules match 45,634 data copies and 66,340 copied bytes.
The two counter loops then perform 53 home reads and 55 home writes.
Static recurrence checks cover zero, one, two, nine, 44, and `UINT32_MAX` home values.
These checks do not establish runtime behavior for argument-home aliases or aliases to private implementation frames.

Private Debug, Release, and Release with `/Oy` compile the provider and recovered caller `005BF760` with `/W4 /WX`.
Compiled inspection retains the actual argument home and live counter transitions with both stack layouts.
The native callers `005BFA00`, `005BFEE0`, and `005C0270` remain unrecovered.
This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Evidence: `.local/network/model-copy-readable-v1`, including native bytes, counter checks, caller listings, and compiled home review.

## Recorded grid initializer in C++

Main `005433C0..00543400` now uses readable C++ in `session_result_native_construction.cpp`.
The native span contains 65 bytes and 25 instructions.
The initializer retains all six initial DWORD stores and the late reads from the actual argument homes.
Positive sizes greater than one retain the native halving loop and final depth store.
Sizes less than two retain zero depth without a second store.
The member symbol, receiver return, and twenty-byte argument cleanup remain unchanged.

Static checks cover 582 signed size values, including power-of-two boundaries and both signed limits.
Private Debug and Release compilation passes for the provider and three caller units with `/W4 /WX`.
The recorded-model caller needs suppression of its existing C4456 shadowed-variable warning.
The menu constructors retain their actual linker alias to the unchanged member symbol.
Emitted inspection retains argument-home read order, store widths, depth branches, and return behavior.

Native callers include both menu constructors, recorded-model startup, snapshot construction, and default-results startup.
Constructor `005C1F60` remains unrecovered.
This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Argument-home aliases and aliases to private implementation frames remain unqualified by execution.
Evidence: `.local/network/grid-initialize-readable-v1`, including native bytes, signed boundary checks, caller listings, and emitted review.

## Snapshot constructor in C++

Main `005BF660..005BF751` now uses readable C++ in `session_result_native_construction.cpp`.
The native span contains 242 bytes and 59 instructions.
The constructor retains 249 DWORD stores and one byte store around the actual grid initializer and snapshot capture calls.
Its three value-table loops retain 48, 48, and twelve records.
Its 26 named records retain four embedded table stores before each outer table store.
The final snapshot table appears before the capture call.

A static decoded trace matches all 250 constructor stores and both call epochs, including the grid arguments.
This trace treats each actual callee as a boundary. It does not execute either callee.
Private Debug and Release compilation passes with `/W4 /WX`.
Emitted inspection retains all eleven table bindings, loop bounds, call order, and receiver return.
The member symbol remains unchanged.

No source caller or direct caller appears in the retained call index.
The exact absolute address also does not occur as a carrier in the original image.
Indirect or unrecognized callers remain unknown.
This change adds no caller-integration claim, body, storage owner, or original class-size claim.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Evidence: `.local/network/snapshot-construct-readable-v1`, including native bytes, the abstract store/call trace, and emitted review.

## Snapshot capture in C++

Main `005BF760..005BF9FD` now uses readable C++ in `session_result_native_construction.cpp`.
The native span contains 670 bytes and 219 instructions.
The method retains all thirty interface getter calls and thirty actual copy-method calls in native order.
Each named getter remains inside the 26-record loop.
Forward copies retain each byte, WORD, and DWORD width between these call epochs.
The saved receiver remains a volatile local and reloads after the session getter.

The decoded static trace matches 49,176 direct load/store pairs and 194,110 copied bytes.
The trace treats actual callees as boundaries and does not execute their bodies.
The corrected return type preserves the final named-copy result, rather than the snapshot receiver.
The actual constructor caller compiles against this member declaration.
Argument cleanup remains zero.

Private Debug, Release, and Release with `/Oy` compile with `/W4 /WX`.
Emitted checks retain the getter/copy order, receiver reload, final return, and eight-byte call-frame alignment.
Compiler runtime checks remain disabled only for this frame because their Debug prologue changes that alignment.
Both four-byte-aligned entry stack positions pass the static alignment checks.

This replaces an existing body without a new body or storage owner.
The former assembly body's execution results do not qualify this C++ replacement.
No native or rebuilt function ran for this change.
Private frame aliases, arbitrary callee effects, exception unwinding, and complete snapshot activation remain unqualified by execution.
Evidence: `.local/network/snapshot-capture-readable-v1`, including native bytes, the abstract copy/call trace, and emitted alignment review.

## Snapshot class name and delete method in C++

Main `005C1490..005C1495` and `005C14A0..005C14BF` now use readable C++ in `session_result_archive.cpp`.
Their native spans contain 38 bytes and fourteen instructions.
The class-name method returns the existing 24-byte string owner.
The delete method captures only the low flag byte before it restores the persistent-object table.
Bit zero controls the actual free call. The full return value remains the original receiver address.
Argument cleanup remains four bytes.

Static flag checks cover all 256 low bytes and five values with upper bits set.
The checks retain the captured flag when the table store overlaps its argument home.
Private Debug and Release compilation passes with `/W4 /WX`.
Emitted inspection retains the byte load, table publication, conditional free, and receiver return.
Compiler runtime checks remain disabled only for the delete frame.

The actual readonly callback table retains transfer, class-name, and delete slots at offsets zero, four, and eight.
The original twelve bytes identify these three native entries.
The compiled table references their unchanged member symbols.
This replaces two existing bodies without a new body, storage owner, or lifetime activation claim.
The transfer body remains assembly because its pending word must span service acquisition and the consuming setter.
No native or rebuilt function ran for this change.
The former assembly bodies' execution results do not qualify these C++ replacements.
Allocator effects, private frame aliases, and complete deletion remain unqualified by execution.
Evidence: `.local/network/snapshot-delete-readable-v1`, including native bytes, flag checks, and emitted callback-table review.

## Protocol reader construction and reset in C++

Main `006514B0..006514C9` and `006514D0..006514ED` now use readable C++ in `protocol_buffer_reader_frames.cpp`.
Their native spans contain 56 bytes and nineteen instructions.
The constructor captures the length home before the data home and calls the actual reset provider.
Reset captures both DWORD homes before its four ordered stores.
The data and length stores remain DWORDs. The two flag stores remain bytes.
Reset then calls the genuine rewind body with the captured length in EDX.

The corrected reset return type retains the original data pointer with only its low byte cleared.
The constructor returns its original receiver. Both functions retain eight-byte argument cleanup.
Static return checks cover 1,280 raw pointer values.
The seven-byte rewind body remains assembly and retains its incoming EAX word.
The remaining reader source, including its error and exception frames, remains unchanged.

Private Debug and Release compilation passes for the provider and both actual worker caller units.
The checks use `/W4 /WX` with existing C4102 and C4733 frame warnings suppressed.
These warnings come from retained address labels and manual exception frames.
Emitted inspection retains home-read order, field widths, actual calls, full return words, and argument cleanup.
This does not qualify the complete SafeSEH table or a shared project build.

This replaces two existing bodies without a new body or storage owner.
The former assembly bodies' execution results do not qualify these C++ replacements.
No native or rebuilt function ran for this change.
Private frame aliases, error unwinding, other native callers, and complete packet decoding remain unqualified by execution.
Evidence: `.local/network/protocol-reader-start-readable-v1`, including native bytes, return checks, caller listings, and emitted review.

## Protected-pool initialization in C++

Main `004F6A80..004F6B27` now uses readable C++ in `context_protected_pool_initialize.cpp`.
The complete native span contains 168 bytes and 68 instructions.
It reads the public byte-count word before the bucket-count word.
Both reads precede the three pool-header stores: width four, count zero, then pointer zero.
Only a positive signed remainder permits the later read of the actual backing-pointer argument home.
The header-loop bound starts with the captured count and then reloads the pool count after each bucket.

Each bucket receives plain DWORD stores in lock, head, then free-count order.
Each store uses a fresh bucket-base read.
After bucket setup, the function reads the current width and uses signed division to compute the fixed end address.
Cell distribution keeps the head read, cell write, fresh-base head write, and fresh-base count update in native order.
It reloads width and count after each cell and resets the bucket index only on equality.
Cursor and end comparisons remain unsigned, and all address arithmetic retains 32-bit wrap behavior.

The corrected return declaration preserves the full native EAX word.
An early exit returns the raw remainder after the header stores, without reading the backing argument.
The positive path returns the computed end address, including when it distributes no cells.
Both emitted configurations retain twelve-byte argument cleanup and contain no calls or atomic operations.

Private Debug and Release compilation passes with `/W4 /WX` for the provider and all eight direct production caller units.
The nine retained native caller bodies contain 17 calls; each discards the initializer result.
The existing C4456 warning is suppressed only for the private `recorded_model_startup.cpp` caller compilation.
Static arithmetic checks cover 330,320 cases and classify 300 zero-divisor boundaries without execution.
The canonical layout still has 1,521 cells, with bucket counts 305, 304, 304, 304, and 304.

This converts one existing complete body and adds no body or storage owner.
Historical assembly comparisons and fixture results do not qualify this C++ replacement.
Concurrent execution, fault registers, and aliases with private compiler stack slots remain unqualified.
No native or rebuilt function ran, and no shared project build ran.
Evidence: `.local/network/protected-pool-initialize-readable-v1`, including complete native and caller listings, public-home checks, compiled disassembly, and source hashes.

## Protected-cell return in C++

Main `004F69A0..004F6A7F` now uses readable C++ in `context_protected_pool_free.cpp`.
The complete native span contains 224 bytes and 88 instructions.
LLVM prints 93 rows because it prints five `LOCK` prefixes separately.
The scan retains the initial score `0x600`, strict signed comparisons, and the second score read after an improvement.
It reloads the bucket base before each atomic operation and reloads the bucket count before scan continuation.
The retry keeps the signed remainder from `IDIV`, without an added range guard.

The public cell argument remains at its actual incoming stack address.
The function reads that word only after acquiring a bucket and reading its head.
It stores the old head into the cell, reloads the base, stores the new head, then increments the free count.
It overwrites the public argument word with the final release address and reloads that word before atomic release.
The corrected return declaration preserves this full address in EAX, with four-byte argument cleanup.
No substitute argument slot or result wrapper is used.

MSVC intrinsics supply the atomic operations.
Both logical acquire paths test their own increment result rather than rereading the lock word.
Release emits separate first and later retry sites with the same acquire and release order.
Both configurations retain the late public reads, ordered DWORD stores, signed division, final return word, and `RET 4`.
The emitted provider contains no calls.

Private Debug and Release compilation passes with `/W4 /WX` for the provider and all nine production caller units.
The seven retained native caller bodies contain 34 calls; each discards the returned EAX word.
Every current source caller binds to the corrected declaration, including the retained inline assembly callers.
Static checks cover 262,144 atomic value cases, 81 signed comparisons, and 71 signed remainder cases.
The checks classify ten division-fault boundary cases without executing them.

This converts one existing complete body and adds no body or storage owner.
The former assembly body's byte comparisons and execution results do not qualify this C++ replacement.
Concurrent execution, fault registers, and aliases with private compiler stack slots remain unqualified.
No native or rebuilt function ran, and no shared project build ran.
Evidence: `.local/network/protected-pool-free-readable-v1`, including complete native and caller listings, public-home checks, compiled disassembly, and source hashes.

## Protected-cell allocation in C++

Main `004F6900..004F699B` now uses readable C++ in `context_protected_pool_allocate.cpp`.
The complete native span contains 156 bytes and 66 instructions.
LLVM prints 69 rows because it prints three `LOCK` prefixes separately.
The function retains its ECX pool receiver, full pointer return, and plain return instruction.
The header and symbol remain unchanged.

The scan keeps signed bucket-count comparisons and 32-bit index and offset arithmetic.
It reloads the bucket base at the original read epochs, including before each release.
Successful allocation keeps both head reads after the initial nonzero test.
It reads the next link, stores the new head, reloads the base, and decrements the free count before release.
The returned pointer comes from the captured head read.
A failed scan returns a full zero word.

MSVC intrinsics now supply the atomic operations.
The emitted acquire uses `LOCK XADD` and tests its own updated-value zero result.
It does not reread the lock word to decide whether acquisition succeeded.
Both release paths emit `LOCK DEC` on the freshly loaded bucket address.
The decompiler's later-memory-read interpretation does not establish this native flag contract.

Private Debug and Release compilation passes with `/W4 /WX` for the provider and four actual networking caller units.
The emitted bodies preserve the native read and store epochs and contain no calls.
The 11 retained native caller bodies contain 52 calls that use the full returned pointer.
Each caller resets ECX before it next uses that register.
Static arithmetic checks cover 262,144 atomic value cases and 81 signed-branch boundary cases.
These are arithmetic checks, not concurrent execution tests.

This converts one existing complete body and adds no body or storage owner.
The former assembly allocator's byte comparisons and execution results do not qualify this C++ replacement.
Concurrent execution, fault registers, and aliases with private compiler stack slots remain unqualified.
No native or rebuilt function ran, and no shared project build ran.
Evidence: `.local/network/protected-pool-allocate-readable-v1`, including native bytes, caller value use, compiled disassembly, and source hashes.

## Previous recording record in C++

Main `00501EE0..00501F11` now uses readable C++ in `previous_record.cpp`.
The native span contains 50 bytes and 18 instructions.
A null address returns zero without reading the record.
The function reads the WORD at offset two and returns zero when that distance is zero.
Otherwise, it subtracts the distance before reading the recording base at `00B70DB0`.
An unsigned comparison selects the direct result or a wrap through the end address at `00B70DB8`.
All address arithmetic retains 32-bit wrap behavior.
The end address is read only on the wrap path.

Optimization is disabled only for this function to retain subtraction before the first boundary read.
The emitted Debug and Release bodies preserve that order and leave the public argument home unchanged.
They contain no calls and retain the full EAX result and caller argument cleanup.
Private compilation passes with `/W4 /WX` for the provider and both existing recording caller units.
The header and symbol remain unchanged.
Static arithmetic checks cover all 65,536 WORD distances across 1,966,080 boundary cases.

The eight retained native caller listings are in the evidence packet.
The recovered callers `00501F20` and `00503480` receive new compiler checks through `recording_event_wrap.cpp` and `recording_playback.cpp`.
The other six retained native callers remain outside this conversion.
This converts one existing complete body and adds no body or storage owner.
Register values at faults and aliases with private compiler stack slots remain unqualified.
No native or rebuilt function ran, and no shared project build ran.
Evidence: `.local/network/previous-record-readable-v1`, including native bytes, caller listings, arithmetic checks, emitted checks, and source hashes.

## Protocol stream reset in C++

Main `00658BD0..00658BF1` now uses readable C++ in `protocol_stream_frames.cpp`.
The native span contains 34 bytes and 14 instructions.
It reads the allocation at offset `0x14` and calls the actual delete provider `00401CF0`.
After that call, it clears DWORDs at offsets `0x14`, `0x10`, `0x0C`, and `0x08`, in that order.
It then clears the byte at offset `0x18` and returns a full zero word in EAX.
Volatile stores preserve the widths and order after the delete callback.
The vtable and flag bytes at offsets zero, four, and five remain unchanged.

Private Debug and Release compilation passes for the provider and its retained worker caller unit with `/W4 /WX`.
Emitted checks preserve the delete call, five stores, full return word, and plain return instruction.
The delete call has the native stack alignment for both possible four-byte entry alignments.
The symbol and header remain unchanged, and the retained detach tail jump still resolves to this provider.
Existing assembly warnings C4102 and C4733 are suppressed only in these private checks.
These checks do not qualify shared SafeSEH registration or error unwinding.

The retained direct reset callers are `0063C3B0`, `00658C00`, `00658C10`, and `006B6890`.
The packet retains their native listings and all 61 constructor edges from the call index.
Only the existing provider and worker source unit receive new compiler checks.
The constructor at `00658C10` remains assembly because its ordinary C++ frame changed the reset call alignment.
All other bodies in this source unit remain unchanged.
This converts one existing complete body and adds no body or storage owner.
No native or rebuilt function ran, and no shared project build ran.
Private frame aliases and arbitrary callback stack inspection remain unqualified.
Evidence: `.local/network/protocol-stream-start-readable-v1`, including native bytes, caller listings, compiled disassembly, and source hashes.

## Session configuration transfer and result-grid archive

The accepted connected packet adds twelve networking bodies, 31 core bodies, and one RTS physics body. Their complete native spans total 4,664 bytes and 1,564 instructions. All 237 call and address fields pass normal byte checks. The packet adds no storage owner or import cell.

Normal checks pass 160 complete differential pairs and 49,504 assertions per configuration. Actual file preparation, parser callbacks, result grids, queues, local receive, dispatch, and configuration application compose. Forty-eight pairs cover twelve floating-point settings. Original public-word aliases, complete EAX results, and local-versus-remote publication order retain their native behavior. Independent private and normal reviews pass.

The actual 169-object transport component changes from 1,038 to 1,060 unresolved names. One real handler resolves, and 23 genuine borrowed data views become visible. The component remains unlinked. Cold model construction, kind-0C receiving, pointer relocation on a wire, and application startup remain unqualified.

Evidence: `.local/network/transport-server-session-state-v1`, `.local/physics/transport-server-session-state-peer-v1`, and `.local/core/lap-time-session-shared-v1`.

The networking source remains incomplete. The [source inventory](progress.md#source-inventory) records its current body count.

The source recovers the checksum function, packet writer, and packet reader in `NR2003.exe`.
A checksum is a number that detects changes in packet bytes.
This function uses CRC-32, a cyclic redundancy check, with polynomial `0xEDB88320`.
The source preserves the input seed and returns the raw CRC value without a final complement.
For zero bytes, the function returns zero regardless of the seed.

The function takes three arguments: a byte pointer, a 32-bit length, and a 32-bit seed.
For a nonzero length, the pointer must address that many readable bytes.
The original function has no pointer or length bounds check.
The source preserves that contract.

## Conditional session-reference provenance

The thirteen reference cells in cleanup `005632F0` now have one concrete conditional producer chain.
Retained producer `00563BD0` reaches factory `004ED0D0`, constructor `004F05F0`, and table `006F3A30`.
The original table word points to delete target `004F0AB0`.
Its retained complete listing has RET four after destructor `004F06F0` and conditional pool release `004F0730`.

The private evidence is `.local/network/session-model-lifetime-frontier-v1/PRODUCER-EVIDENCE.md`.
Its SHA-256 is `c84a1e8e2993e95d9b8b94bbd2d95755f76a7a193f089693938043170c52393a`.
The producer and constructor relationships still depend on decompiler evidence, supported by the raw table and constructor literal.
They do not close every writer, reentrant callback, nested interface, or native provider effect.
The source assessment therefore supplies no cleanup candidate, fabricated callback declaration, or new object owner.
No implementation count or component qualification changes.

### Factory and lifetime native capture

Six fixed windows now cover factory `004ED0D0`, constructor `004F05F0`, destructor `004F06F0`, both pool operations, and delete target `004F0AB0`.
They contain 489 bytes and 177 instructions.
The receipt is `.local/network/session-reference-factory-native-v2/llvm-01/result.json`.
Its SHA-256 is `c4c131ccc59cd5f20427a5d94d53258fa8e71a34c0d7f1d0d6d22ea04163f5cc`.
Root and independent review match 27 input records, 26 outputs, all original bytes, six direct calls, and ten closed branches.
Five computed calls retain unresolved interface and callback behavior.

The first preparer stopped before outputs or decoder execution because the earlier note gave a 33-byte delete length.
The catalog and complete RET operand establish 35 bytes through exclusive end `004F0AD3`.
A separate literal-correction packet preserves that failure and the earlier prefix hash unchanged.

The factory publishes its holder before three separate reference-count stores.
The constructor later reuses an actual public argument word for an interface result before x87 conversion.
Pool release publishes the new tail before it writes the old-tail link.
The destructor reads its nested interface before its first table publication.
These instructions strengthen the conditional producer chain without proving all writers, storage ownership, nested providers, or the cleanup's final release tail.
No source candidate, compiler run, implementation count, or component qualification changes.

### First pool allocator proposal rejected

The first readable proposal for `004F0710` uses ordered volatile pointer-word accesses without a new pool owner.
Both fixed compiler invocations succeed, but each emits 29 bytes instead of native 23 bytes.
The output places the pool in EDX instead of ECX and adds PUSH ESI before the first head read.
It also changes the head, tail, and next-word register snapshots at later accesses and return.
The final defined arithmetic flags can match. They do not repair the stack, register, and fault-state differences.

The compiler receipt is `.local/network/session-reference-pool-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `db8daa3733f78ddf73aeaab61bab497f7dbc93809fa99d4c989200c901e8d6c7`.
Root and independent review match 143 before/after records, fourteen outputs, eight packet pins, exact commands, and the environment projection.
Both full objects retain one genuine undefined slot dependency and no replacement storage definition.
Complete byte accounting leaves no gap or trailing bytes. Complete metadata and link semantics remain unqualified.
No source variant, retry, canonical adoption, normal build, runtime execution, or recovered-function credit follows.

### Pool startup and first exact publisher source

Four native startup windows now contain 102 checked bytes and 22 instructions.
Initializer cell `0071CE24` reaches `004F0550`, which calls the initializer before a separate external tail.
Cell `0071CE28` reaches publisher `004F05E0` through jump wrapper `004F05D0`.
The publisher stores header address `00A6FEE0` into global slot `00AC6AF4`, then returns.
The retained CRT route remains conditional on earlier calls and mutable table contents.

The first readable publisher compiles to the exact eleven-byte leaf in both configurations, after binding two genuine undefined DIR32 anchors.
It defines no pool owner and changes no register, flag, or extra memory-access boundary.
The compiler receipt is `.local/network/session-reference-pool-publish-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `91e96441f1a936a3349b1bfddf979700db2ad40d77f32ad77ad21eddf2b9adc8`.
Root checks 130 unchanged driver records, fourteen outputs, eight packet records, exact commands, and the environment projection.
The adjacent `FIRST-RESULT.md` retains the complete code and relocation comparison.
This first private result alone proves no normal adoption. The rejected allocator remains unchanged.
No canonical implementation or inventory credit follows this private result.

### Private publisher object qualification

The complete private objects for publisher `004F05E0` pass a separate static inspection.
Root checks all 152 recorded file identities against current files, including timestamps and physical file identities.
Each configuration retains every object byte across ten contiguous physical regions.
The inspection retains symbol indices, auxiliary records, strings, section headers, and metadata relocations without normalization.

Both genuine DIR32 relocations bind the eleven-byte body to native slot `00AC6AF4` and header `00A6FEE0`.
Each configuration rejects 57 deliberate mutations, including separate relocation errors, swapped targets, invented owners, and changed physical evidence.
The receipt is `.local/network/session-reference-pool-publish-compile-v1/inspection-01.json`.
Its SHA-256 is `8b5725a9f7453249a5adfdb75d492940913007db77af808f16f3e3264dbb72a7`.

This inspection runs no compiler, decoder, child process, or game code.
This private inspection alone supplies no normal-library adoption.
Final address resolution, startup composition, pool lifetime, and drop-in compatibility remain unproved.
The source inventory remains unchanged.

Independent review reproduces both complete parsed objects and checks the native leaf, wrapper, table cell, and all current identities.
The adjacent `INSPECTION-REVIEW.md` has SHA-256 `e81e9c0d0b5471cd38272520a1fda1e3c5931f464041827b7a5463d4121cbf02`.

### Normal pool publisher adopted

`src/network/session_reference_pool_publish.cpp` supplies the complete publisher at `004F05E0`.
Both fixed normal Win32 builds pass with zero warnings and zero errors.
Both complete objects retain the eleven-byte body, plain RET, and genuine DIR32 operands at offsets two and six.
The slot and header anchors remain undefined and unsized. No invented owner enters the function.

The normal receipt is `.local/network/session-reference-pool-publish-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `ac216ae2003b19f2ea95614f22454b3a935bba2daacc4b279899156bbe1883e7`.
Root and independent review accept 13,693 unchanged input identities, both complete objects, and the strict metadata comparison.
Each archive adds one member and retains all 1,717 old non-MASM payloads exactly, including the accepted renderer helper and `game_main.obj`.
Only the eleven named MASM timestamp fields retain their four-byte allowance.
The receipt retains 38 mutation controls per configuration and two source-delta controls.

The accepted post-build copy is `.local/graphics/renderer-export-preservation-prep-v1/runs/root-48/process-receipt.json`.
Its SHA-256 is `784cdd767916257b93ef83d6a9f2f9fd8be5e89b80ec1ca2d80985c3c9dac51c`.
Its supported phase label is `before`, not `final`. The copy contains the already qualified post-build state.
Root and independent review accept all 4,009 source/copy pairs, 8,018 own identities, and the complete separate change ledger.
The closure decision remains in `.local/network/session-reference-pool-publish-post-build-preservation-plan-v1/CLOSURE.md`.

The networking inventory becomes 629 bodies, including 627 Main-image bodies. The project inventory becomes 3,944.
Storage ownership, startup composition, lifetime, final resolution, wrappers, and drop-in compatibility remain unproved.
No original or recovered game code runs. No assets or private evidence leave the workspace.

### Adjacent pool writer boundary

Four adjacent startup windows add 102 checked bytes and 22 instructions, without another source adoption.
The initializer publishes its head at `00AC6AF8`, immediately after the accepted pool's publisher slot DWORD at `00AC6AF4`.
Its link loop freshly reads the stride after every link store. Its final stores retain SUB flags, not CMP flags.
The separate publisher writes header address `00AC6AF8` into slot `00ACC8AC`.
These accesses constrain the adjacent storage boundary without proving a complete owner or universal pool layout.

The receipt is `.local/network/session-reference-adjacent-pool-startup-native-v1/llvm-01/result.json`.
Its SHA-256 is `eac7e097d1d82b6a97b05e6578a6fbe676541c719937615ebaf1305c12f0e8c8`.
Root and independent review match 27 input records, eighteen outputs, all bytes, four commands, and both actual CRT cells.
The wrapper's actual jump reaches `004F0B60`.
The preparer's unused auxiliary label incorrectly names `004F05B0` and remains unchanged.
The adjacent contract records that defect and excludes a claim that all preparer metadata is correct.
No source credit, runtime traversal, storage owner, or drop-in qualification follows.

### Pool left gap and initial image state

The preceding pool's literal buffer bound is `00A6FEDC`. The current header starts at `00A6FEE0`.
The four intervening bytes have no proved source owner.
The preceding publisher writes its pointer slot before that pool's header, not into this gap.
Its different placement rules out an assumed universal header-buffer-trailing-slot layout.

The original PE section fields place both pools and the gap in the virtual tail of writable `.data`.
Microsoft specifies zero-filled bytes between SizeOfRawData and VirtualSize when the virtual size is larger.
The [PE specification](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#section-table-section-headers) therefore supplies initial zero state, not unchanged state at a later callback.
Computed writes, callback effects, and complete ownership remain unresolved.

The assessment is `.local/network/session-reference-pool-left-boundary-readiness-v1/ASSESSMENT.md`.
Its SHA-256 is `8abca718d0a2f442d468e3b88e1d3260acd1095a0a1f93e3d8d1bf10ed20d032`.
The later left-writer capture checks all 102 bytes and 22 instructions across four windows.
Its receipt is `.local/network/session-reference-left-pool-startup-native-v1/llvm-01/result.json`.
Its SHA-256 is `bd2d7c9938d2cc142bb0948455fae2b470d5969444e24572719de71ebba2d335`.
Root and independent review match all 33 input records, eighteen outputs, original bytes, and both startup cells.

Initializer `004F0140` retains fresh stride reads, a late buffer read, and terminal SUB flags.
Publisher `004F01C0` writes header address `00A6C268` into preceding slot `00A6C260`.
Neither body writes the gap at `00A6FEDC`. The wrapper's actual external tail is `004F0190`.
The new packet records that tail correctly and preserves the older adjacent packet's incorrect label.
The adjacent `NATIVE-CONTRACT.md` records ordered accesses and actual return words without assigning storage ownership or source credit.

### First pool-release readable proposal

The next private source selects release leaf `004F0730..004F0742`, with eighteen native bytes and six instructions.
It reuses the genuine undefined slot anchor without a storage owner.
Its volatile accesses express slot, argument, and old-tail reads before the two ordered stores.
The ignored size word remains unread. The actual compiler must still establish the native registers, fault states, unchanged flags, and plain RET.

The proposal is `.local/network/session-reference-pool-release-readable-v1/PROPOSAL.md`.
Its SHA-256 is `ac7c30af7897f510475649fcfe6afde3e636bb6039c1113db9417ec30694ea25`.
Root checks all eighteen original bytes and reads the complete source and proposal.
The proposal alone grants no canonical adoption or implementation credit.

### First pool-release compiler trial rejected

Both fixed compiler runs succeed, but each emits nineteen bytes instead of eighteen.
The source retains the native slot, argument, and old-tail read order, both ordered stores, unchanged flags, and plain RET.
However, the emitted body puts the queue in ECX, the argument in EDX, and the old tail in EAX.
Native code uses EAX, ECX, and EDX respectively.
These assignments change the register state at intermediate faults and successful return.
Matching memory effects do not repair that complete-boundary mismatch.

The compiler receipt is `.local/network/session-reference-pool-release-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `115c79efcbadc1e8223fbba242a5a7056b9376efeb7d4cb69d071d723d07be04`.
Root checks all 144 driver records, fourteen outputs, both command arrays, and the named environment projection.
The complete inspection is `.local/network/session-reference-pool-release-compile-v1/inspection-01.json`.
Its SHA-256 is `03d5a0ceccf57833506c94525808a85de6766bb3dfade1f23a211504e70c2377`.
All 166 current inspection identities match. Both complete objects retain ten physical regions, with 2,337 Debug bytes and 952 Release bytes.
Each configuration rejects 46 changed-input controls. Physical inspection passes while native qualification remains false.
The adjacent independent review agrees without another phase run.
The unchanged native gate rejects both first bodies. No source variant, retry, normal adoption, runtime execution, or implementation credit follows.

### Pool-release caller and next provider

The delete caller replaces release EAX and arithmetic flags before return, but leaves ECX and EDX unchanged.
Its actual POP still reads the saved ESI word after the release stores.
This bounded composition does not repair the first release trial or qualify every caller.

The assessment is `.local/network/session-reference-pool-release-composition-readiness-v1/ASSESSMENT.md`.
Its SHA-256 is `3605e6ae92f9f5559a68850ba1c4b3de215119791e53af5047af119d51e49fea`.
The next selected dependency is constructor provider `004F0790`, with separate caller `004ED190` and two constant DWORDs.
Their catalog windows total 88 bytes. The later first capture checks their complete instruction windows separately.
No new capture, source variant, compiler trial, or implementation credit follows from that selection.

### Native constructor clamp and holder tail

The first capture checks `004F0790..004F07D2` and `004ED190..004ED1A6`, totaling 88 bytes and 24 instructions.
All 65 input identities and ten outputs match current files. Both decoder commands return zero with empty stderr.
Root also checks the retained 81-byte constructor context, both original float constants, local branches, and the holder's tail destination.
The receipt is `.local/network/session-reference-clamp-capture-v1/llvm-01/result.json`.
Its SHA-256 is `9037f5e40a9cf279198123c9f44f91af55cf49455141fd5b6d9a897c24a8904c`.

The clamp uses actual x87 comparisons and status-word reads before its conditional receiver store.
Its three exits use RET four, consuming the constructor's pending argument without caller cleanup.
The nonnull holder route rewrites the original public argument word before its tail jump, without a new return word.
The null route skips that argument read and returns through RET four.
Exact floating-point behavior and source emission remain separate obligations. No source implementation or function credit follows.
The adjacent `NATIVE-CONTRACT.md` distinguishes each fresh sample and the two unordered-comparison routes.
Its SHA-256 is `e490f274b96727be49b731b18657b4247750142cae79cffedd0d3bbf04bd6902`.
Independent review checks both complete windows and corrects an initial overbroad unordered-route description.
The adjacent `INDEPENDENT-REVIEW.md` has SHA-256 `9a0215c5db576669ecfbc7e81245fdfc4ee717571684d016c2aaf331c72b099a`.

### Clamp source-readiness decision

The genuine zero and one owners exist, but current declarations do not establish repeated float and raw reads of one public argument home.
A supported x86 MSVC hypothesis uses `/arch:IA32` and `/fp:strict` before any emitted-object comparison.
Those switches alone do not establish native status-word instructions, argument homes, unaligned stores, or exact fault states.
No C++ proposal substitutes a numeric-only clamp.

The decision is `.local/network/session-reference-clamp-source-readiness-v1/DECISION.md`.
Its SHA-256 is `9f4376028b6d884b049860d282846a221a118930fb67c48b2d4e655809ac3603`.
No compiler experiment, declaration change, implementation credit, or complete component qualification follows.

### Factory registration provider

The factory's retained CALL at `004ED14E` reaches `register_audio_voice_004eeb20`, not a separate networking-only leaf.
The complete provider contains 206 original bytes and 76 manually checked instruction encodings.
Root matches every encoding against original PE bytes, all twelve local branches, three direct calls, and the retained factory continuation.
No duplicate decoder runs.

Its disabled route samples AL before the two saves. Other routes read the holder only after foreground or allocator effects.
The ring route pops actual EDI before it publishes the new global head and pops ESI afterward.
The list route retains physical allocator and initializer arguments, then reads its count after four link stores.
The factory continuation replaces EAX and flags but leaves ECX and EDX exposed.

The contract is `.local/network/session-reference-registration-contract-v1/CONTRACT.md`.
Its SHA-256 is `bf7f7c5a492df9c681f0effabfe98698f8781835e5a9fa9120d7a73f6b8fb5a5`.
The adjacent `manual-encoding-ledger.txt` has SHA-256 `e5235438bbb44911f60c4418c8437929712870b28d18ac772ea762bfb74fb8be`.
Foreground, allocator, initializer, computed destructor, and constructor-interface targets remain separate provider requirements.
No source variant, function credit, or complete factory qualification follows.

### Registration node providers

The retained allocator at `004EFF80` and initializer at `004EFF40` add 52 checked bytes and twenty manual instruction encodings.
Both retain actual three-word packets and RET twelve. No caller cleanup instruction replaces that native behavior.
The allocator head store precedes the caller's fresh holder read.
The initializer's first node store precedes its late first-argument read. Its payload store precedes the optional reference increment.

Both providers preserve live ESI and EDI locally, but their stores can change the pending saved words.

The contract is `.local/network/session-reference-registration-node-providers-v1/CONTRACT.md`.
Its SHA-256 is `c369247209b3c8cf20e1c717216cb25dbba2e268bb2c1bbb65ee6cb903f86151`.
The adjacent `INDEPENDENT-REVIEW.md` records an incorrect caller-context hash in that unchanged contract.
The actual thirty-byte context hash is `63a93992b5aea676c15be1d84361fc78de689992d55b3c2bf56661d6fbeedfda`.
Root and independent review match the original provider bytes and this corrected context hash.

Foreground and computed callback boundaries remain open. No source implementation, decoder run, or function credit follows.

### Registration foreground predicate

The complete predicate at `005F8850` contains 32 original bytes and ten manually checked instructions.
Its two branches reach captured instruction starts, and both returns are plain RET.
Original export metadata names `inForeground`, ordinal 254.
Original import metadata identifies `CALL [006E924C]` as `kernel32.dll!GetCurrentThreadId`.
This identifies the static import, not its loaded implementation or register effects.

The active-byte read changes AL only before TEST.
The active route reads the thread-ID word after the imported call, then returns full EAX zero or one.
The disabled route skips that call and later read, and returns full EAX one with TEST flags.
Registration still depends on actual provider-left ESI and the actual saved words.

The contract is `.local/network/session-reference-registration-foreground-v1/CONTRACT.md`.
Its SHA-256 is `f1cb7dbd3aabbac157305b7c4b4073ec0c9c69025f22db2f2262e5f352996ed6`.
Root checks all manual encodings and the original import descriptor, lookup entry, hint, and name.
No compiler, decoder, source adoption, runtime, or function credit follows.

### Resource pointers to the constructor receiver

The first helper capture checks `[00412050,004120EB)`, with 155 original bytes and 51 instructions.
It reuses the complete producer ledger and its 108-byte slice at `[00563E7C,00563EE8)` without another producer decode.
All 67 current input identities, six outputs, six branch targets, and the dispatcher call match.
The receipt is `.local/network/session-reference-a1-flow-capture-v1/llvm-01/result.json`.
Its SHA-256 is `3dd7605b69c876abbf080ade68017ada49d3b9c80bd9e9fe25a76a1a423bf6c6`.

The helper samples its selector byte before its key word and stack saves.
It then overwrites its fifth public byte with status and passes that actual byte address to dispatcher `005F79A0`.
The continuation reads the result before argument cleanup, stores a cache byte through actual ESI, then reads the public byte again.
Those reads do not establish an immutable result or completed callback `004120F0`.

Positive actual EBX permits REP MOVSD from the selected record's `1880h` region.
The fourth public word does not bound that count. Actual DF at REP, DS/ES bases, overlap, partial progress, and faults remain mandatory.
The helper reads the count-output pointer after the copy and actual POP EDI.
The producer later samples the candidate word and pushes it as factory A1, subject to the actual stack and register states.

The adjacent `NATIVE-CONTRACT.md` records the conditional physical transfer and the slice's incoming loop edge.
Deferred completion, cache writers, and the constructor's later fresh table reads remain unresolved.
Root and independent review agree. No source implementation, function credit, runtime, or complete component follows.

### Deferred resource callback and cache publication

The first callback capture checks `[004120F0,00412239)`, with 329 original bytes and 100 instructions.
All manual and LLVM boundaries agree. Eleven conditional branches and two unconditional jumps reach internal instruction starts.
The receipt is `.local/network/session-reference-deferred-callback-capture-v1/llvm-01/result.json`.
Its SHA-256 is `0a488ad30b1266f02de678f628bbbc3fe5fad4b36a07ba5ab9610e8d8e8ba59d`.
Root and independent review check all 82 input identities, six outputs, and eight local controls.

The first-provider failure route restores only saved EDI. The full route also restores EBX, EBP, and ESI saved after that provider.
The callback reads the packet selector before its index and samples table `007216D8`, with a conditional `1899h` adjustment.
The object loop retains repeated count reads, actual provider-left registers, partial byte writes, and its conditional status-pointer reload.

CALL `00412213` reaches `004EAB20` with actual record and cache-output words plus literal four.
The following store writes actual returned EAX through `[actual post-provider EBX+1890h]`.
The literal four does not prove a bound on that count or the helper's REP copy.
The later cleanup provider also changes the final return-residue boundary.

The adjacent `NATIVE-CONTRACT.md` retains both cleanup depths, stack positions, aliases, faults, and actual publication registers.
Provider `004EAB20`, table ownership, receiver provenance, and dispatcher completion remain open.
No source implementation, normal build, runtime, function credit, or complete component follows.

### Native cache-pointer provider

The first provider capture checks `[004EAB20,004EABE6)`, with 198 original bytes and eighty instructions.
Its five conditional branches reach internal instruction starts. Both native return paths remain separate.
The receipt is `.local/network/session-reference-cache-provider-capture-v2/llvm-01/result.json`.
Its SHA-256 is `c188feecda921df2b89a73adf73dabe1ceb1465d3049f04277f668147c3d937c`.
Root checks all 103 current input identities, six outputs, and the complete manual/LLVM partition.

The adjacent `NATIVE-CONTRACT.md` retains actual returned stack positions, saved words, publication registers, flags, aliases, and faults.
Its SHA-256 is `b8436a77adf7a3c964b616103a87b9348ee63e768220928193f339bd107a33af`.
Independent review agrees with the complete first capture. No decoder retry follows.

The signed entry guard rejects capacity values greater than eight, not every negative value.
Two count-provider packets remain pending together until a single thirty-two-byte cleanup.
The function overwrites its third public word with the second count and reuses its first public word as a loop counter.
The first pointer loop stores before argument cleanup. The second pointer loop cleans arguments before its store.
The final result uses actual post-provider EBP, not an assumed unchanged sum.

Both pointer loops reach existing menu provider `create_sound_bank_resource_004ea990` without a duplicate implementation.
Its current source does not prove preservation or receiver ownership at this new caller.
Count provider `004EA9F0`, final provider `004EAA60`, aliases, faults, and cached-pointer provenance remain open.
The callback's literal four does not discharge those requirements.

The original unrun packet retains a control-coverage defect: its unreachable-row fixture fails an earlier jump guard.
The separate v2 packet changes only that synthetic fixture and adds original-packet provenance.
The corrected fixture reaches the intended reachability assertion. No production graph rule, native extent, or historical pin changes.
No source implementation, normal build, runtime, function credit, or complete component follows.

### Native unique-key count provider

The first capture checks `[004EA9F0,004EAA57)`, with 103 original bytes and 42 instructions.
All nine conditional targets reach internal instruction starts. The sole RET is `004EAA56`, with no child CALL.
The receipt is `.local/network/session-reference-count-provider-capture-v1/llvm-01/result.json`.
Its SHA-256 is `a2617069a09ef7da853459703561eb295f7e43b02ed57c3eb8eb4bdae0be99fa`.
Root and independent review check all 121 input identities, six outputs, manual boundaries, and nine local controls.

The native function accumulates a full EAX count, which both retained parent call sites consume.
The decompiler's void spelling does not describe that native result mechanism.
Positive processing saves four registers before the output-pointer read, then retains fresh mode and signed-capacity reads from public homes.
The duplicate scan samples one key. An accepted insertion separately rereads the key before its output store.
The adjacent `NATIVE-CONTRACT.md` retains actual saved words, flags, aliases, and distinct fault epochs.

The local count does not establish an allocated output extent, an immutable initial capacity bound, or a universal receiver owner.
One first private source hypothesis is the next step. No canonical implementation or recovery credit follows from this capture.
Final provider `004EAA60`, complete pointer provenance, and drop-in compatibility remain open.

### First unique-key count source proposal rejected

The first private readable hypothesis compiles in both fixed configurations without diagnostics.
The compiler receipt is `.local/core/session-reference-count-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `c9ea78f98e11960888e35f379d1ce7060e13b782f639d5ab68477af72d1a26fe`.
All 245 compiler input records, fourteen outputs, commands, terminals, and projected environment remain exact.

The separate raw observer retains both complete objects and 259 unchanged input identities.
Its SHA-256 is `3a012bc74378fca285ba3a977b4dd5b21e12833da13edf88eebaa895d1d3e797`.
Root's pure whole-object reparse agrees across nine contiguous physical regions per object.
Debug contains 5,403 bytes. Release contains 934 bytes.
Both public code sections contain the same 113 bytes and 46 instructions, without code relocations.

Both bodies fail the unchanged 103-byte native gate.
They push EDI before the first public read and save EBP before the receiver-count read.
The native body performs those reads before its conditional saves and uses different register roles.
The emitted cursor setup uses ADD instead of LEA, which changes flags before a possible item-read fault.
The final SUB also replaces native DEC, so it does not preserve cursor-carry CF on carry routes.

No ordinary numeric-count failure follows solely from these physical differences.
No source variant, compiler retry, canonical implementation, normal build, or recovery credit follows.
The first source and emitted objects remain private evidence, not a recovered replacement.

### Native final cache selector

The first capture checks `[004EAA60,004EAB1A)`, with 186 original bytes and 84 instructions.
All twenty conditional branches and the single JMP reach internal instruction starts. Both bare RETs remain separate.
The receipt is `.local/network/session-reference-final-provider-capture-v1/llvm-01/result.json`.
Its SHA-256 is `6ef8b3895411eb976ca651fba8c0f494670654b6c592b8e355e75cc63bb16a49`.
Root and independent review check all 138 input identities, six outputs, exact manual boundaries, and ten controls.

The function samples three public words at different save depths and retains two negative-selector scans with ordered field reads.
The selected pointer and field-ten check use fresh reads before child `004EABF0` receives the selected word through ECX.
The later loop freshly reads count homes through actual returned ESP and uses actual provider-left registers.
Its second child receives one pushed word, with no local caller cleanup.
Both return paths change only AL, retaining upper EAX bits and their actual final flags.

The adjacent `NATIVE-CONTRACT.md` retains actual saved words, late reads, child packets, aliases, and fault epochs.
Its SHA-256 is `ce93270be291a06ea7f890e089fd6a600be1b6631ef3bc34496ff3997289883c`.
The first child capture now checks `004EABF0` and `004EAC10`, with 56 original bytes across eighteen instructions.
Its receipt is `.local/network/session-reference-child-providers-capture-v1/llvm-01/result.json`.
Its SHA-256 is `c07738b8b0320af70b8cda2143dfeb71fce08b5149c231430b107526a7826a56`.
Root and independent review check all 158 input identities, ten outputs, exact partitions, terminal graphs, and thirteen controls.

The first child stores actual provider EAX through provider-left ESI before its ownership-byte write and actual saved-word pop.
The second child tests its public sample before both field writes, then chooses RET-four or a rewritten-home tail jump.
The external target `004F0250` inherits the existing return-word position without a new CALL return word.
The next paired capture checks that tail target and the first child's allocation/result provider `004F01D0`.
The adjacent native contract has SHA-256 `c1808b5d1a484f67a107034a549feea83aaf2ab379941386b32870d642a770f1`.

No canonical implementation, owner, normal build, inventory credit, or complete replacement follows.

### Native parent-record allocation and append

The first paired capture checks thirty bytes at `004F01D0` and 26 bytes at `004F0250`, with 21 instructions overall.
Its receipt is `.local/network/session-reference-parent-record-capture-v1/llvm-01/result.json`.
Its SHA-256 is `7e777d2151037deea3ee7a4154fd697026a00f7a55236af374519c18b547b5ad`.
Root and independent review check all 182 input identities, ten outputs, complete original partitions, graphs, and thirteen controls.

The append target uses RET-four on both routes, closing the selected child's ordinary one-word tail cleanup.
Its indexed store can still change the actual return word before RET.
Signed count `80000004` also wraps that store onto the count home, so the following fresh count read remains essential.
INC preserves the earlier comparison carry, and the skip route retains incoming EDX without a public-home read.

The allocation wrapper samples its public home after the allocator returns and supplies one pushed word to the constructor.
The allocator and constructor now have the separate local native evidence described next.
The adjacent native contract has SHA-256 `428d3aaed109eaa5f5f81833bcc6be5a98a117eb213aaf02dbefdc63115047de`.
No source adoption, storage owner, inventory credit, or complete replacement follows.

### Native parent-record allocator and constructor

The first capture checks 23 bytes at `004F04F0` and 46 bytes at `004F01F0`, with 22 instructions overall.
Its receipt is `.local/menus/parent-record-construction-capture-v1/llvm-01/result.json`.
Its SHA-256 is `6e2037f2f25aadf4ed8aacf075d1a0103ab59bbb23f1bbbf611a8246f92272c0`.
Root and independent review check all 539 input identities, ten outputs, exact original/manual partitions, graphs, and fourteen controls.
Both decoder commands return zero with empty stderr, without game execution or a compiler run.

The allocator samples the current header, head, and tail before comparison.
Its unequal route freshly reads the head link, publishes that link through the sampled header, and returns the head with comparison flags.
Its equal route instead returns full EAX zero with XOR flags.
Neither route reads the wrapper's size word or removes that word through RET.
The unbacked global slot and earlier publication do not prove immutable pool binding, valid storage, or complete ownership.

The constructor captures the receiver in EAX before its public read and first field store.
It then clears ECX and performs the remaining field stores, with the table word at offset zero last.
Homes `8`, `C`, `10`, and `14` remain unwritten locally.
RET-four closes the wrapper's ordinary nonzero public cleanup, while full EAX retains the captured receiver through the wrapper's final RET.
Actual store aliases can still alter either return word and prevent the expected continuation.

The native contract has SHA-256 `f236e0f79febd82b71b37cc65062a24e494d66a9a2e3961dd54ea2cd73a163d2`.
The earlier append source remains rejected and unchanged.
No source implementation, storage owner, interface extent, inventory credit, or complete replacement follows.

### Native parent-table target and direct providers

The first capture checks 84 bytes across `004F0530`, `004F0220`, and `004F0510`, with thirty instructions overall.
The receipt is `.local/menus/parent-record-table-capture-v1/llvm-01/result.json`.
Its SHA-256 is `15ac3766574bacbcb41fce16c215f670d191ce08b50ab9d13de05fdfe43d7011`.
Root checks 569 unchanged inputs, fourteen outputs, exact original/manual partitions, local graphs, and 28 controls.
All three decoder commands return zero with empty stderr. Independent actual review agrees with the complete local evidence.

The wrapper calls detach before it reads the actual public flag byte.
Its set-bit route pushes the size and receiver, then explicitly clears both words after the pool provider's bare return.
Detach samples the signed count before table publication, without a four-child bound.
Each iteration reads a child before the pointer increment, count decrement, and child store.
Pool return samples the header, public word, and old tail before two ordered link stores.

The wrapper returns its captured receiver and reads actual saved and return words.
Aliases, fault states, global publication, and complete lifetime ownership remain explicit proof boundaries.
No new source, storage owner, interface, inventory credit, or drop-in qualification follows.

The adjacent native contract has SHA-256 `f3ed7a1e290c1d18a609d937cdfd236b1b766d1bf838d710f097eb680fdd6b00`.
The independent actual review has SHA-256 `fda8a18b7f03de84b61ce840d9b6fa6e46fd3e6058fbab40f69e390a4d82d4b0`.
Existing accepted publisher `004F01C0` stores header `00A6C268` into slot `00A6C260`.
It is separate from session publisher `004F05E0`, slot `00AC6AF4`, and header `00A6FEE0`.
The bounded writer frontier reuses the existing capture rather than another decoder run.
Publication and three literal slot references do not exclude indirect or aliased writes or establish complete storage ownership.

### Pool exit-registration boundary

The next four windows add 157 native bytes and fifty instructions for pool registration and its CRT providers.
The registered callback `004F05C0` contains only RET. It does not reset or release the pool.
The registrar calls actual exit-array append `006C4EC2`, which reads the callback argument after possible heap calls.
The growth path keeps an earlier size-query argument pending across reallocation.
The actual lock, unlock, heap, exit-array owner, and traversal still require separate composition evidence.

The receipt is `.local/network/session-reference-pool-exit-native-v1/llvm-01/result.json`.
Its SHA-256 is `b03082d9f5ed10855385aa04731ce9ecb8657fbd1a8e9aa3d22c35c556bcde2c`.
Root and independent review match 21 unchanged inputs, eighteen outputs, seven direct calls, and three closed branches.
The adjacent native contract retains the actual argument reads, publication order, return flags, and saved-word effects.
This route proves a registration attempt, not success or a complete pool lifetime.

### First full pool initializer proposal rejected

The first readable initializer for `004F0560` compiles to 76 bytes in both configurations, matching native length but not native behavior.
Before each link store, the emitted body changes EDX to the current cursor. Native code leaves incoming EDX unchanged.
The emitted body retains that cursor for the tail instead of the native final SUB.
Its final registers and comparison flags therefore differ from native register values and subtraction flags.
Fresh stride reads and head-before-tail publication match, but do not repair those differences.

The receipt is `.local/network/session-reference-pool-initialize-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `a3e2e62fea54a5789f021b5806aaae89b6ab8e8ac2fe05fd945101db015c81e4`.
Root checks 130 unchanged driver records, fourteen outputs, eight packet records, exact commands, and the environment projection.
The adjacent `FIRST-RESULT.md` retains all eighteen emitted rows and the genuine address relocations.
No source variant, retry, canonical adoption, normal build, runtime, or implementation credit follows.

## Static evidence

The executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.
The image base is `0x00400000`.
The function file offset is `0x001F75C0`.
The original table starts at address `0x007555A0` and file offset `0x003555A0`.
A static comparison found that all 256 entries match the polynomial-generated table in the source.
No table bytes or original assets need to accompany the source.

| Instruction address | Evidence |
| --- | --- |
| `0x005F75C4` | Reads the length from the second stack argument. |
| `0x005F75CA` | Checks the length for zero. |
| `0x005F75CE` | Sets the return value to zero for an empty input. |
| `0x005F75D8` | Reads the byte pointer from the first stack argument. |
| `0x005F75DE` | Reads the seed from the third stack argument. |
| `0x005F75E3` | Reads one input byte. |
| `0x005F75E6` | Combines the input byte with the low seed byte through XOR. |
| `0x005F75E8` | Shifts the seed eight bits right. |
| `0x005F75EB` | Combines the shifted seed with the table entry through XOR. |
| `0x005F75F2` | Decreases the remaining length. |
| `0x005F75F3` | Repeats until the remaining length is zero. |
| `0x005F75F9` | Restores the final checksum to the return register. |

Ghidra reports an incorrect five-argument signature and a 64-bit return value.
The instructions establish three stack arguments and a 32-bit result.
The caller at `0x005C58E7` also passes exactly three arguments.
The source uses the instruction evidence for its signature.
The local decompiler output is `.local/main/exports/NR2003.exe/functions/005f75c0.c`.

## Packet writer and reader

The packet writer at `0x005C5890` calls this function with seed `0xFFFFFFFF`.
At `0x005C58F3`, the writer complements the checksum.
At `0x005C58F5`, the writer stores four checksum bytes after the payload in little-endian order.
At `0x005C58FC`, the writer increases the packet length by four.

The packet reader at `0x005C5A00` computes the raw CRC over the complete packet.
At `0x005C5A5F`, the reader compares the result with `0xDEBB20E3`.
At `0x005C5A69`, the reader removes four bytes from the accepted packet length.
The socket receive function at `0x005C5930` calls this reader.
Its socket receive call precedes the checksum reader call.
These callers establish the networking role of the recovered functions.

The writer takes a writable byte pointer and a pointer to the 32-bit packet length.
The byte buffer must contain space for the payload and four extra bytes.
The reader takes a readable byte pointer and a pointer to the 32-bit packet length.
The reader returns a Boolean value in the low byte of the return register.
The source preserves the original buffer contract and adds no bounds check.
Both functions use the C calling convention.
The writer and reader file offsets are `0x001C5890` and `0x001C5A00`.

If the reader accepts a packet, it decreases the length by four.
If the reader rejects a packet, it preserves the length and increases the rejection counter.
The reader can reject an empty input without access to its byte pointer.
An empty payload produces four `FF` bytes because the raw checksum function returns zero.
The reader rejects that four-byte packet.
The source preserves this original edge case.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5894` | Reads the initial processor counter through the imported timer. |
| `0x005C58AF` | Extends the packet length as a signed 32-bit value. |
| `0x005C58B0` | Adds the length to the 64-bit writer byte counter. |
| `0x005C58D4` | Increases the 64-bit writer call counter. |
| `0x005C58E7` | Calls the raw CRC function with seed `0xFFFFFFFF`. |
| `0x005C58F0` | Adds four to the unsigned packet length. |
| `0x005C58FF` | Reads the final processor counter. |
| `0x005C590A` | Subtracts the initial counter with a 64-bit borrow. |
| `0x005C590E` | Adds the elapsed cycles to the 64-bit writer cycle counter. |
| `0x005C5A1F` | Extends the received length as a signed 32-bit value. |
| `0x005C5A20` | Adds the received length to the 64-bit reader byte counter. |
| `0x005C5A44` | Increases the 64-bit reader call counter. |
| `0x005C5A57` | Calls the raw CRC function over the full packet. |
| `0x005C5A64` | Selects the rejected branch after a checksum mismatch. |
| `0x005C5A6C` | Reads the final processor counter for an accepted packet. |
| `0x005C5A92` | Returns true in `AL`. |
| `0x005C5A96` | Reads the final processor counter for a rejected packet. |
| `0x005C5AC0` | Increases the 64-bit rejection counter. |
| `0x005C5ADA` | Returns false in `AL`. |

The source retains the counters in `packet_crc_stats_00f53fc0`.
The following fields preserve the original contiguous layout.

| Original address | Field |
| --- | --- |
| `0x00F53FC0` | `writer_calls` |
| `0x00F53FC8` | `writer_bytes` |
| `0x00F53FD0` | `writer_cycles` |
| `0x00F53FD8` | `reader_calls` |
| `0x00F53FE0` | `reader_bytes` |
| `0x00F53FE8` | `reader_cycles` |
| `0x00F53FF0` | `rejected_packets` |

Each counter has 64 bits and uses unsigned arithmetic that wraps on overflow.
The byte counters receive the sign extension of the 32-bit packet length.
The packet length itself retains unsigned 32-bit arithmetic.
The source does not make the original counters atomic or safe for concurrent calls.

## Processor timer

The executable import at `0x005CFCFC` jumps through the import slot at `0x006E96D4`.
This slot names `rdtsc` in `rts.dll`.
The DLL exports `rdtsc` at image address `0x10012F00`, ordinal 316, and file offset `0x00012F00`.
At `0x10012F04`, the function executes the `RDTSC` processor instruction.
At `0x10012F0F` and `0x10012F13`, it returns the low and high halves through `EAX` and `EDX`.
The source uses the MSVC `__rdtsc` intrinsic for the same instruction and 64-bit result.
The source adds no timer serialization or clock conversion.
Each wrapper subtracts the initial counter and accumulates the result modulo `2^64`.
The DLL SHA-256 is `2e75405b927c9c34f21f489d5250cef0098f0b64ba9a5d137f9eedff1127c623`.

## Scope and check

The assertion check covers zero length, the standard nine-byte vector, a split input, and a packet with its checksum trailer.
It also covers every one-byte value with three different seeds through an independent bitwise calculation.
The check uses synthetic bytes.
It covers accepted and rejected packets, the stored trailer, unchanged rejection lengths, and unaligned byte buffers.
It covers call counters, byte counters, rejection counters, counter overflow, and the empty-payload edge case.
Cycle checks compare accumulated cycles with a surrounding processor-counter interval.
The checks do not require a fixed cycle count.
The sign extension for lengths greater than `INT32_MAX` follows the assembly evidence.
The assertion check does not allocate a multi-gigabyte packet to exercise that case.
It does not run the original executable.
The source does not yet recover sessions, complete packet layouts, or the complete network protocol.

## Socket packet functions

The source recovers the complete send function at `0x005C5770`.
This function appends the checksum before it selects the socket operation.
For state 1 and phase 1, it calls `sendto` with a 16-byte destination address.
For other states and phases, it calls `send`.
For a nonzero mode, the `sendto` branch selects a socket from the original socket table.
The source retains this table as the shared symbol `sockets_00f48b60`.

The send function accepts only a result equal to the complete packet length.
A short send reports an error and returns false.
The original function does not retry a short send or `WSAEWOULDBLOCK`.
The source preserves this behavior.
The checksum writer updates the existing shared counters before the socket call.

The source also recovers the complete receive functions at `0x005C5930` and `0x005C5AE0`.
The upper function calls the original receive selector, whose initial target is `0x005C5AE0`.
The lower function first calls the socket service at `0x005C5CC0`.
The source recovers the complete socket service.
This function polls socket errors and processes packets from a separate ICMP socket.

The lower receive function uses `FIONREAD` before `recv`.
For no available bytes, it returns false without a `recv` call or a length update.
After `recv`, it stores the result in the caller length, including `0xFFFFFFFF` for `SOCKET_ERROR`.
For a positive result and no last error, it returns true.
For zero bytes, it returns false.
For an error, it preserves the original error reports and state updates.

The upper receive function rejects state 4 before it calls the selector.
After a successful socket receive, it calls the recovered checksum reader.
This call updates the shared reader counters and removes the checksum from an accepted packet length.
For a nonzero mode, state 2, and phase 0, it compares the packet with `I am a Papyrus MP Client`.
The original comparison uses 25 bytes, including the final null byte.
An equal comparison returns false, and a different comparison sets phase 1.
The original comparison function at `0x006D8090` uses case conversion and locale state.
The source recovers both branches of this comparison function.
Its locale conversion and lock helpers remain unresolved dependencies.

The source recovers the state setter at `0x005C6B70` and both phase accessors at `0x005C6B90` and `0x005C6BA0`.
The state setter resets the phase to zero.
The phase setter preserves the state.
All six functions use the C calling convention.
Each packet function returns its Boolean result in `AL`.
Compile-time assertions preserve the original 32-bit object offsets.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5787` | Calls the checksum writer with the packet buffer and length pointer. |
| `0x005C5790` | Calls the state function at dispatch offset `0x0C`. |
| `0x005C57BC` | Reads a socket from `0x00F48B60` with the index at data offset `0xE8`. |
| `0x005C57DF` | Calls `sendto` with the address at data offset `0xC8`. |
| `0x005C57FB` | Calls `send` for the other branch. |
| `0x005C5805` | Compares the socket result with the complete packet length. |
| `0x005C5834` | Reads the send error flag at `0x00753195`. |
| `0x005C595F` | Calls the receive selector at `0x007530D8` with capacity `0x308`. |
| `0x005C597B` | Calls the checksum reader after the socket operation. |
| `0x005C59BE` | Calls the original text comparison with length `0x19`. |
| `0x005C59C8` | Returns false for an equal client message. |
| `0x005C5AEB` | Calls the periodic socket service before it reads the socket field. |
| `0x005C5B04` | Calls `ioctlsocket` with `FIONREAD`. |
| `0x005C5B32` | Calls `recv` with flags zero and the caller capacity. |
| `0x005C5B40` | Stores the socket result through the caller length pointer. |
| `0x005C5B62` | Compares the last error with `WSAEMSGSIZE` (`0x2738`). |
| `0x005C5BF6` | Selects the receive error state update from flag `0x00753194`. |
| `0x005C6B7B` | Stores the state at data offset zero. |
| `0x005C6B7D` | Resets the phase at data offset four. |
| `0x005C6B9B` | Stores the phase at data offset four. |
| `0x005C6BA7` | Reads the phase at data offset four. |

The five error formats at `0x0075364C` through `0x0075365C` contain `%d`.
The source uses the C runtime to format the numeric error in the original 32-byte buffer.
Both error flags have an initial value of one in the executable.
The source retains their mutable state.
The source also recovers the report function, error setter, socket service, socket table, and log flags.
The locale conversion and lock helpers remain unresolved.
These dependencies prevent a complete network executable link.
No replacement callback or simulated protocol supplies these dependencies.

The local instruction and decompiler evidence is `.local/network/socket`.
The function file offsets equal their image addresses minus `0x00400000`.
The recovered socket code receives a 32-bit compilation check and object-layout assertions.
It does not receive a live network check.
No original game executable or function ran for these checks.

## Socket service and initialization

The service at `0x005C5CC0` decreases the signed countdown at socket data offset `0xF0`.
For a negative countdown, it stores half of the task rate and polls `SO_ERROR`.
The service reports a nonzero socket error or a failed socket query.
Then it polls the separate ICMP socket at socket data offset `0x0C`.
ICMP means Internet Control Message Protocol.
For available bytes, it calls `recvfrom` with capacity `0x200` and flags zero.

The service applies the recovered checksum reader to an ICMP packet before it reads its type.
For type 3, it compares the original address and port fields with the socket data.
For types 4 and 12, it skips these comparisons.
For other types, it returns without an ICMP report.
After an accepted type, it calls the original ICMP report function and stores twice the task rate at offset `0xB4`.
The source preserves the original fixed field reads without a minimum packet length check.

The task rate getter at `0x005F7C50` reads two mutable globals.
For a nonzero value at `0x00755A18`, it returns 36.
For zero, it returns the signed value at `0x007559B4`.
Both globals have an initial value of zero in the executable.
This getter is an executable function, not a timer import from `rts.dll`.

The report function at `0x005C2FF0` uses a 128-byte local message buffer.
It calls the recovered formatter at `0x00619640` and the report wrapper at `0x005C3030`.
The formatter emits `@#`, a decimal message code, an optional space, and the detail string.
Only a detail string that starts with a decimal digit receives the space.
A null detail produces no detail text.
The original formatter ignores its capacity argument.
The source preserves this contract.

The error setter at `0x005C3170` calls the original context search.
For a context, it stores the error code at context offset `0x1289`.
For no context, it returns without a store.
The source recovers the context search and report queue wrapper.

The socket list initializer at `0x005C6D40` calls the socket creator at `0x005C6DD0` for each address.
Each address entry has 18 bytes, and the list starts its entries at offset eight.
The creator selects UDP for address family zero and IPX for address family one.
It enables broadcast for UDP, constructs the local address, binds the socket, and selects nonblocking mode.
For a failure, it closes the socket and stores `INVALID_SOCKET`.
For a list failure, the initializer closes earlier sockets in reverse order and resets the socket count.

The address constructor at `0x005C6BB0` preserves the original IPv4 and IPX field stores.
It uses `htons` for the port and `htonl` for the IPv4 address.
It preserves the other output bytes.
The list close function at `0x005C6ED0` closes each active socket and resets the count.
Its close helper at `0x005C6F20` ignores the socket close result.

The socket table starts at `0x00F48B60`.
The separate receive address starts at `0x00F48B80`, which bounds the table to eight 32-bit socket entries.
The socket count at `0x00F48B58`, socket table, and two log flags start with zero values.
The initializer stores real socket handles in this table.
The source adds no count limit to the original initializer.
The original address list contract must limit the count to the available table entries.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5CD8` | Decreases the signed countdown with 32-bit wraparound. |
| `0x005C5CDF` | Returns for a nonnegative countdown. |
| `0x005C5CE5` | Calls the executable task rate getter. |
| `0x005C5CEA` | Uses an arithmetic shift to divide the task rate by two. |
| `0x005C5D1A` | Calls `getsockopt` with `SO_ERROR` and a four-byte result. |
| `0x005C5D85` | Reads the separate ICMP socket from data offset `0x0C`. |
| `0x005C5DDF` | Receives at most `0x200` bytes through `recvfrom`. |
| `0x005C5E36` | Applies the checksum reader to the ICMP packet. |
| `0x005C5E72` | Reads the packet type at byte offset `0x14`. |
| `0x005C5F17` | Calls the original ICMP report function. |
| `0x005C5F2B` | Stores twice the task rate at data offset `0xB4`. |
| `0x005C300A` | Calls the formatter with capacity `0x80`. |
| `0x005C3183` | Searches for the context before the error store. |
| `0x005C3197` | Stores the error code at context offset `0x1289`. |
| `0x00619653` | Compares the first detail byte with decimal digit zero. |
| `0x00619659` | Compares the first detail byte with decimal digit nine. |
| `0x00619676` | Formats the message with `@#%d%s%s`. |
| `0x005F7C50` | Reads the task rate override at `0x00755A18`. |
| `0x005F7C5E` | Reads the signed task rate at `0x007559B4`. |
| `0x005C6D59` | Creates a socket for the current address entry. |
| `0x005C6D6B` | Advances the address pointer by `0x12` bytes. |
| `0x005C6D9C` | Closes earlier sockets after a creation failure. |
| `0x005C6E1E` | Enables `SO_BROADCAST` on the UDP socket. |
| `0x005C6E43` | Binds the socket to the constructed local address. |
| `0x005C6E5F` | Selects nonblocking mode with `FIONBIO`. |
| `0x005C6BCA` | Converts the IPv4 port to network byte order. |
| `0x005C6BD7` | Converts the IPv4 address to network byte order. |
| `0x005C6C0D` | Converts the IPX port to network byte order. |
| `0x005C6F0E` | Resets the socket count after the list close. |

The local instruction evidence is `.local/network/service`.
The assertion check covers numeric message details, text details, null details, negative codes, and both task rate branches.
It also covers the primary context, final alternative context, empty context pool, and unmatched context search.
It restores the task rate globals and context storage after its checks.
These checks use only new source and synthetic values.
They do not open a socket or call the original executable.
The socket service and creator receive compilation checks and object layout assertions only.

## Socket report contexts

The source recovers the iterator at `0x005C2D60` and context search at `0x005C3060`.
Each context has `0x128D` bytes and an active flag at byte offset zero.
The primary context starts at `0x00F0D698`.
The alternative pool starts at `0x00F0E925` and contains 43 records.
The final alternative record starts at `0x00F3F447`.
Each context stores its socket object pointer at byte offset nine.
The source uses byte copies for this unaligned pointer field.

The search first checks the primary context.
Then it compares the socket object pointer in each active alternative context.
For no matching context, the original function resets the iterator and returns the first active alternative context.
For no active alternative context, it returns a null pointer.
The source preserves this fallback, including its effect on error stores and reports.

The report wrapper at `0x005C3130` calls the original `messageQueue::write` method in `rts.dll`.
The queue object starts at context offset `0x86`.
The wrapper passes zero and the message pointer as its two arguments.
It ignores the Boolean result.
The source uses the original method through its native DLL import.
It does not construct a replacement queue.
The context initialization chain remains incomplete.

| Instruction address | Evidence |
| --- | --- |
| `0x005C2D6A` | Selects the first alternative record for a null iterator. |
| `0x005C2D72` | Advances the record pointer by `0x128D`. |
| `0x005C2D78` | Compares the next pointer with the final record address. |
| `0x005C2D84` | Reads the active flag at record offset zero. |
| `0x005C306E` | Compares the primary socket object pointer with the requested object. |
| `0x005C309B` | Compares an alternative socket object pointer at offset nine. |
| `0x005C30AE` | Resets the iterator after an unmatched search. |
| `0x005C30B4` | Restarts the iterator and retains its first active record. |
| `0x005C313B` | Adds `0x86` to the context pointer for the queue object. |
| `0x005C3141` | Calls the native `messageQueue::write` import. |

## ICMP reports and socket port

The source recovers the ICMP report at `0x005C5F70` and its six text helper functions.
The report respects the original socket mode and communication log flag.
It converts the sender address to host byte order and reports the packet type and code.
For type 3, it also reports the original protocol, length, source address, destination address, and ports.
The source preserves the original field offsets and fixed 256-byte message buffer.
The original function has no packet length argument or field bounds check.

The type helper at `0x005CF740` selects labels for the original 15 ICMP types.
For an unknown type or code, the helpers format the low byte as a decimal number.
The destination-unreachable helper at `0x005CFA90` selects 16 original code labels.
The redirect helper at `0x005CFB60` selects four original code labels.
The time helper at `0x005CFBC0` and parameter helper at `0x005CFC00` each select two original labels.
The protocol helper at `0x005CFC40` selects `ICMP`, `IGMP`, `TCP`, or `UDP`.

The source preserves the original mutable text buffers.
The seven buffers at `0x00F5C94C` through `0x00F5C97C` each have eight bytes.
The 11 numeric code buffers start at `0x00FAE580` and also have eight bytes each.
Calls for the same numeric buffer replace the earlier text in that buffer.
Calls for different ICMP types retain separate numeric code buffers.
The source does not make these buffers safe for concurrent calls.

The source recovers the socket port initializer at `0x005C7CC0` and getter at `0x005C7FF0`.
For a ready port, the initializer returns success without a service lookup.
For a disabled port, it returns failure.
For other states, it calls the native `getservbyname` with `papy_mpy_ip` and `udp`.
For no service entry, it selects port `0x7FFE`.
For a service entry, it converts the service port to host byte order.
Then it sets the ready flag.

The port getter returns the port only when the network started flag and port ready flag are both nonzero.
Otherwise it returns zero.
The network started flag at `0x00F542CC`, ready flag at `0x00F542DC`, and port at `0x00F542DE` start with zero values.
The disabled flag at `0x00F542E2` also starts with zero.
The network startup chain still needs recovery before the getter can supply a complete game initialization path.

| Instruction address | Evidence |
| --- | --- |
| `0x005C5FA5` | Converts the sender address at packet offset `0x0C` with `ntohl`. |
| `0x005C5FC2` | Calls the ICMP type and code helper. |
| `0x005C5FF4` | Formats the first report with the original text at `0x0075373C`. |
| `0x005C600A` | Selects the second report only for packet type 3. |
| `0x005C6033` | Converts the destination port at packet offset `0x32`. |
| `0x005C6060` | Converts the source port at packet offset `0x30`. |
| `0x005C6095` | Subtracts `0x14` from the length at packet offset `0x1E`. |
| `0x005C60AD` | Formats the second report with the original text at `0x0075375C`. |
| `0x005CF744` | Masks the type argument to its low byte. |
| `0x005CF761` | Masks a numeric code to its low byte. |
| `0x005CFA99` | Selects destination-unreachable code labels zero through 15. |
| `0x005CFB69` | Selects redirect code labels zero through three. |
| `0x005CFBC4` | Masks the time code to its low byte before the label selection. |
| `0x005CFC04` | Masks the parameter code to its low byte before the label selection. |
| `0x005CFC44` | Masks the protocol value to its low byte before the label selection. |
| `0x005C7CE2` | Calls the native service lookup. |
| `0x005C7CF0` | Stores the default port `0x7FFE` after a failed lookup. |
| `0x005C7D04` | Converts a service port with `ntohs`. |
| `0x005C8002` | Returns the ready port in `AX` after both flag checks. |

The local instruction evidence is `.local/network/icmp`.
The assertion check covers the label categories, unknown values, low byte arguments, and shared buffer replacement.
It also covers the port getter and initializer branches that do not call the service lookup.
The check restores the text buffers and port state after its checks.
It does not call the ICMP report, service lookup, or a live socket operation.

## Packet text comparison

The source recovers the complete case-insensitive comparison at `0x006D8090`.
For zero length, it returns zero without access to either byte pointer.
For the default locale, it converts only ASCII uppercase letters to lowercase.
It compares bytes as unsigned values and returns exactly -1, zero, or 1.
It stops at the requested length, unequal bytes, or a null byte.
If either byte is null, it compares the original bytes before case conversion.

For a nonzero locale at `0x00F9F3A8`, the function uses the original locale conversion helper at `0x006C62C3`.
It converts the right byte before the left byte.
It preserves the original locale reader and writer counters at `0x00FAEC90` and `0x00FAEC8C`.
It increases the reader counter with an atomic operation.
For a positive writer counter, it decreases the reader counter and obtains locale lock 19.
After the comparison, it releases this lock or decreases the reader counter.
The source uses native Windows atomic operations for the original locked increment and decrement instructions.

The locale conversion helper and lock functions at `0x006D0236` and `0x006D0297` remain unresolved.
The source does not replace this branch with the current C runtime string comparison.
The new comparison body receives a 32-bit compilation check.
It has no runtime check because its true locale dependencies still prevent a complete link.

| Instruction address | Evidence |
| --- | --- |
| `0x006D809B` | Returns zero for a zero length. |
| `0x006D80AD` | Reads the locale selector at `0x00F9F3A8`. |
| `0x006D80BE` | Detects a null left byte before case conversion. |
| `0x006D80D2` | Adds `0x20` to an ASCII uppercase left byte. |
| `0x006D80DC` | Adds `0x20` to an ASCII uppercase right byte. |
| `0x006D8101` | Atomically increases the locale reader count. |
| `0x006D8108` | Compares the signed locale writer count with zero. |
| `0x006D8120` | Obtains locale lock 19 after a positive writer count. |
| `0x006D8145` | Converts the right byte through the original locale helper. |
| `0x006D814F` | Converts the left byte through the original locale helper. |
| `0x006D8173` | Atomically decreases the reader count for the unlocked branch. |
| `0x006D8180` | Releases locale lock 19 for the locked branch. |

The local instruction evidence is `.local/network/text`.
The locale selector and both counters start with zero values.

## Network and context startup

This batch adds 12 original function bodies and increases the network source count to 46.
The source files are `socket_startup.cpp`, `socket_startup_primitives.cpp`, and `socket_startup.h`.
The instruction evidence is `.local/network/startup`.

| Address | Recovered behavior |
| --- | --- |
| `0x005C4A80` | Normalizes the configuration, loads RAS, starts WinSock, obtains addresses and a port, and resets shared counters. |
| `0x005C4B40` | Bounds four packet configurations and applies the original port override. |
| `0x005C4C20` | Loads `rasapi32` and obtains its two original function addresses. |
| `0x005C4C80` | Clears the RAS function pointers and frees the loaded module. |
| `0x005C4CB0` | Calls `WSACleanup` under the original flag conditions and releases RAS. |
| `0x005C2560` | Bounds the channel limit, clears all 44 contexts, and registers the original communication table. |
| `0x005C25D0` | Clears the communication registration and all 44 contexts. |
| `0x005C3480` | Stores a context state at offset one and clears the counter at offset five. |
| `0x005C2DB0` | Returns the next alternative context with a nonzero state field. |
| `0x005C2E00` | Compares a context pointer with the primary context through unsigned address arithmetic. |
| `0x005C2E10` | Returns the signed context index from its offset and record size. |
| `0x005F7CD0` | Reads the actual shared task interrupt count at `0x007559C4`. |

RAS means Remote Access Service.
The RAS loader obtains `RasEnumConnectionsA` and `RasGetProjectionInfoA` through native Windows functions.
It preserves the original success result even if the module or either function is absent.
The module release preserves the original null-module branch without further pointer changes.

The packet configuration starts at `0x0075316C` and contains four eight-byte entries.
Each entry contains a signed count and an unsigned byte limit.
The count has a minimum of one and no upper bound in this function.
The byte limit has a minimum of `0x14` and a maximum of `0x304`.
A byte limit of `0xFFFFFFFF` therefore becomes `0x304`, not the minimum.
The source follows the unsigned instruction branches for this field.

The initial entries are `{2, 0x304}`, `{2, 0x104}`, `{3, 0x74}`, and `{3, 0x74}`.
The original channel limit starts at four and has bounds of one and 48.
The port override at `0x00F542E8` starts at zero.
For a nonzero override, the configuration function sets the port ready flag and stores the low 16 bits.
For zero, it clears the ready flag and preserves the previous port value.

The network startup requests WinSock version `0x0002`.
It reads the low version byte and the original disable flag at `0x00753196`.
This flag starts at one and disables the WinSock 2 path after a successful startup.
For a failed address or port step, the function calls `WSACleanup` before it releases RAS.
For successful steps, it clears all seven shared checksum counters and sets the network started flag.
The interrupt getter reads the same task signal that the recovered core scheduler uses.
The source does not create a separate interrupt counter.

The contexts now occupy one contiguous array of 44 records, each with `0x128D` bytes.
The existing primary and alternative pool names refer to the same array.
The first alternative record starts exactly `0x128D` bytes after the primary record.
This layout preserves the original pointer arithmetic for context indices and both iterators.
The startup and shutdown functions clear only the state, counter, active flag, and socket object pointer.
They preserve the remaining record bytes.

The original communication table at `0x00753024` contains five function pointers.
Its targets are `0x005C3220`, `0x005CD4B0`, `0x005CD620`, `0x005CD590`, and `0x005CD520`.
The source now recovers these callbacks and the actual five-pointer table.
It also recovers the complete address enumeration function at `0x005C7390`.
Their direct protocol and adapter dependencies still need source.
Per-context ring buffer and message queue initialization still need source.

| Instruction address | Evidence |
| --- | --- |
| `0x005C4AAF` | Calls `WSAStartup` with version `0x0002`. |
| `0x005C4AD7` | Calls the original address enumeration function. |
| `0x005C4AF0` | Calls the shared task interrupt getter. |
| `0x005C4B0D` | Clears 14 words at the checksum counter block. |
| `0x005C4B66` | Uses an unsigned branch for the first byte-limit minimum. |
| `0x005C4B72` | Uses an unsigned branch for the first byte-limit maximum. |
| `0x005C4C18` | Stores the low word of the port override. |
| `0x005C258E` | Clears state and counter fields through the recovered setter. |
| `0x005C259D` | Advances the context pointer by `0x128D`. |
| `0x005C25A6` | Compares the pointer with the end of the 44-record block. |
| `0x005C25BA` | Registers the original five-pointer communication table. |
| `0x005C2DD4` | Reads the unaligned context state at offset one. |
| `0x005C2E00` | Compares the input pointer with the primary context address. |
| `0x005C2E19` | Subtracts the primary context address with 32-bit arithmetic. |
| `0x005C2E23` | Applies the original signed division sequence for the context index. |

The task interrupt getter evidence also appears in `.local/main/exports/NR2003.exe/functions/005f7cd0.c`.
Its original body has six bytes and reads `0x007559C4`.
The assertion check covers signed count limits, unsigned byte limits, port truncation, and flag changes.
It also covers contiguous context storage, index arithmetic, unaligned state stores, and the final alternative context.
The check restores the configuration and context state afterward.
It does not start WinSock, load RAS, register callbacks, or call a live network operation.
The startup functions receive compilation checks and static evidence only.

## Context validation for damage restore

The physics restore chain adds the genuine network function at `0x005C2CF0`.
The network source count is now 47 original bodies.
The source uses the same relocated 44-record context storage as the startup functions.
It accepts record starts from the primary context through alternative context 43.
It rejects pointers outside this unsigned address range and pointers with a nonzero remainder after division by `0x128D`.

At `0x005C2CF4` and `0x005C2CFB`, the original instructions check both range limits.
At `0x005C2D0E`, they divide the pointer offset by the record size.
At `0x005C2D10`, they reject a nonzero remainder.
The decompiler evidence is `.local/main/exports/NR2003.exe/functions/005c2cf0.c`.
Read-only LLVM disassembly confirms these instruction addresses.
The physics input check covers the primary record, final record, and an interior pointer.
It does not call a network operation.

## Communication callbacks and address enumeration

This batch adds 17 original bodies and increases the network source count from 47 to 64.
The source now defines the actual communication table at `0x00753024`.
The table retains all five original targets in their original order.
It uses the same core task communication type and registration function as the existing scheduler.

| Table offset | Target | Behavior |
| --- | --- | --- |
| `0x00` | `0x005C3220` | Returns the original wrapped count difference for the primary context. |
| `0x04` | `0x005CD4B0` | Calls the first primary socket action, then the state handler. |
| `0x08` | `0x005CD620` | Polls the second action and processes each alternative context with a nonzero state. |
| `0x0C` | `0x005CD590` | Polls the first action and processes each alternative context with a nonzero state. |
| `0x10` | `0x005CD520` | Calls the second primary socket action, then the state handler. |

Both socket actions use the C calling convention and receive the actual socket object pointer.
The first action occupies dispatch offset `0x48`, and the second action occupies offset `0x4C`.
Each callback reads the context state after the socket action.
The state handlers retain the original targets for states one through four.
The poll functions and state handlers remain real unresolved dependencies.
The source does not supply replacement protocol actions.

The query callback returns zero for inactive context registration or a primary state other than two.
The primary getter at `0x005C2D50` reads only the low byte of the state at context offset one.
The complete state getter at `0x005C2D40` reads all four bytes.
A state value of 256 therefore produces no primary context.
The source preserves this distinction.

The query uses context fields at offsets `0x19`, `0x1D`, and `0x22` and the actual shared task counters.
The background count getter at `0x005F7CB0` reads `0x007559BC` from the existing core task data.
It does not define a second counter.
The four helpers at `0x005CEB90`, `0x005CEBB0`, `0x005CEBC0`, and `0x005CEBE0` preserve the 10-bit and 16-bit arithmetic.
The difference helpers return signed results after the original wraparound.
The 16-bit count helper returns a complete 32-bit value masked with `0xFFFF`.
Its instructions correct the incomplete return type in the decompiler output.

The source recovers the complete address enumeration function at `0x005C7390` through `0x005C7714`.
It first calls the original IPv4 and IPX discovery functions under their original disable flags.
Then it obtains RAS connection and projection data through the actual native function pointers.
It retains the original 16-entry connection buffer and its `0x19C`-byte entry size.
The IPv4 projection buffer contains `0x28` bytes, and the IPX projection buffer contains `0x20` bytes.
The source clears every buffer byte, including structure padding, before each native call.

The shared IPv4 array at `0x00F48490` contains six `0x119`-byte records.
The shared IPX array at `0x00F48B98` contains two `0x12B`-byte records.
The records retain the original addresses, RAS flags, address text, and connection names.
An existing address receives an updated RAS flag and connection name.
For a new address, the function uses the original parser and checks the original array capacity.
The final counts set the original ready flags and determine the result.
The IPv4 and IPX discovery functions at `0x005C7720` and `0x005C7B90` remain unresolved.

The four parser bodies at `0x005C8050`, `0x005C8160`, `0x005C81B0`, and `0x005C8220` also have source.
The IPv4 parser preserves empty earlier octets, decimal wraparound, and 16-bit port wraparound.
It requires digits in the final octet but does not reject text after a parsed port.
For a disabled network, it clears the address and preserves the caller port.
The hexadecimal parser preserves partial output after an error and accepts a colon after the requested byte count.
The IPX parser clears ten bytes before it reads the four-byte network and six-byte node.
These contracts come from the original instructions and do not define a new address format.

| Instruction address | Evidence |
| --- | --- |
| `0x005C3236` | Reads the complete primary context state before the query. |
| `0x005C324D` | Masks the current interrupt count through the 16-bit helper. |
| `0x005C3271` | Reads the actual shared background count. |
| `0x005C3281` | Returns the signed 10-bit count difference. |
| `0x005CD4C3` | Calls the first socket action at dispatch offset `0x48`. |
| `0x005CD533` | Calls the second socket action at dispatch offset `0x4C`. |
| `0x005CD5A3` | Selects the first alternative context with a nonzero state. |
| `0x005CD64A` | Calls the second action for an alternative context. |
| `0x005CEB9A` | Reads sign bit nine before the 10-bit result extension. |
| `0x005CEBCA` | Reads sign bit 15 before the 16-bit result extension. |
| `0x005CEBE4` | Masks the complete return value with `0xFFFF`. |
| `0x005C7403` | Clears the `0x19C0`-byte RAS connection buffer. |
| `0x005C7420` | Calls the original RAS connection function pointer. |
| `0x005C7470` | Calls the projection function with the IPv4 selector `0x8021`. |
| `0x005C7519` | Applies the six-entry IPv4 capacity check. |
| `0x005C75AD` | Calls the projection function with the IPX selector `0x802B`. |
| `0x005C7637` | Applies the two-entry IPX capacity check. |

The selected instruction evidence is `.local/network/communication`.
The seven helpers and four parsers also have complete decompiler output in `.local/main/exports/NR2003.exe/functions`.
Read-only LLVM disassembly confirms the count helper signatures and bit operations.
The assertion check covers count boundaries, all 1024 signed 10-bit results, query guards, and shared task state.
It also covers address parser errors, partial hexadecimal output, empty octets, and the original wraparound cases.
The checks use real recovered functions and temporary synthetic values in the actual shared state.
They restore all changed globals afterward.
They do not execute socket actions, state handlers, RAS functions, or adapter discovery.
All new source bodies receive a Win32 compilation check.
The integrated pure checks still need their final run.

## Context protocol handlers

This batch adds 17 complete bodies. The networking total is 81 bodies.
The source uses the existing 44 context records and the original socket dispatch table.
It does not create socket objects for runtime use or replace the protocol state.

| Address | Recovered body |
| --- | --- |
| `0x005CD6B0` | First action for state one. |
| `0x005CD910` | Second action for state one. |
| `0x005CDAC0` | First action for state two. |
| `0x005CDBE0` | Second action for state two. |
| `0x005CE210` | First action for state three. |
| `0x005CE3B0` | Second action for state three. |
| `0x005CE400` | Action for state four. |
| `0x005C2D20` | Read the socket mode through the context association. |
| `0x005F7CC0` | Read the original shared server count. |
| `0x005C34A0` | Store the context phase. |
| `0x005C3160` | Store the context error. |
| `0x005C3670` | Store the packet count bits. |
| `0x005C4090` | Original three-byte false result for the send fault predicate. |
| `0x005C40A0` | Original three-byte false result for the receive fault predicate. |
| `0x005C30F0` | Format and append a context report. |
| `0x005CE4D0` | Reset the original rate counters. |
| `0x005CE510` | Compare socket intervals and check the original rate counters. |

The selected evidence is `.local/network/protocol`. Each selected body has instruction and decompiler output.
Read-only LLVM disassembly confirms the server count getter at `0x005F7CC0`.
The getter reads the existing counter at `0x007559C0`.
The socket actions use the original `__cdecl` calls and table offsets from `0x08` through `0x44`.
The source retains cached socket pointers and reloads the association where the instructions reload it.

State one preserves the version string copy, count adjustment, timeout errors, and send countdown.
State two preserves packet construction, ring buffer changes, rate checks, and protected-value calls.
State three preserves the close packet, receive drain, close phase, and timeout reports.
State four preserves forced closure and the final context state change.
The signed countdown branch at `0x005CE560` uses `JG` after a wrapping decrement.
Both false predicates contain only `XOR AL,AL` and `RET`. They are original bodies, not substitute checks.

The receive handler retains the original protected record at context offset `0x5A` and lock at offset `0x66`.
The protected helper declarations retain their actual stack arguments and the original object register.
The handler preserves timestamp calls, key relocation, and the DWORD integrity comparison at `0x005CDD0B`.
Its x87 fragments preserve extended-precision multiplication, unordered comparison rejection, and the rate accumulator update.
The float constants retain the original bits at `0x006EA454` and `0x006EA67C`.
The globals at `0x00F72118` and `0x00F7212C` occupy virtual-only zero data in the original image.
The source defines those original DWORDs once. It does not initialize replacement protected objects.

The pure assertion check covers the mode getter, phase store, error store, packet count masks, and signed decrement boundaries.
It checks all 256 low-byte values for packet counts from one through 256.
It also checks both original false predicates and restores the shared server count after its getter check.
The check does not call any socket action, state handler, protected helper, or native DLL function.
All eight new source files pass the MSVC Win32 compilation check.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

Packet decoding, packet construction, packet processing, and protected-value helpers remain unresolved real dependencies.
The native ring buffer calls use the canonical imports in `src/runtime/rts.h`.
No original executable, original DLL, or live network operation ran for this batch.

The bounded text comparison now shares the canonical core locale identifier, reader counter, and writer counter.
Its lowercase and lock calls also use the recovered core declarations.
This change removes duplicate state at the same original addresses without adding a recovered-body count.


## Packet construction and processing

This batch adds 12 complete bodies. The networking total is 93 bodies.
The packet builder, decoder, and processor now use the original buffer and context fields.

| Address | Recovered body |
| --- | --- |
| `0x005CDED0` | Construct the context packet. |
| `0x005CE720` | Decode the packet header and update the count state. |
| `0x005CEA70` | Process packet records through the original ring buffers. |
| `0x005C31A0` | Read and limit the socket send capacity. |
| `0x005C31E0` | Read and limit the socket receive size. |
| `0x005C34B0` | Convert the packet byte count to record slots. |
| `0x005C3650` | Read the packet record type. |
| `0x005C3EC0` | Reserve record slots for the original transfer state. |
| `0x005C3F00` | Count the pending transfer slots. |
| `0x005C40B0` | Read the original pending-copy byte. |
| `0x005C3410` | Dispatch the original address record action. |
| `0x005F7D00` | Set the shared background count and increment its original signal. |

The selected evidence is `.local/network/packet-chain`.
Each selected function has instruction and decompiler output.
Read-only LLVM disassembly confirms the background setter and its tail call at `0x005F7D11`.
The setter changes the existing count at `0x007559BC` and signal at `0x00755A00`.
The source reuses the recovered core signal function. It does not define duplicate task data.

The builder preserves partial record consumption, ring tail changes, and the original transfer header fields.
It retains the encoded transfer length and the forward DWORD and byte copies.
The send capacity and receive size retain the unsigned `0x404` limit.
The processor retains unsigned pointer comparisons, grouped-record checks, address actions, and transfer dispatch.
The address helper retains the second stack argument that the decompiler omitted from its indirect tail call.

The decoder preserves version string parsing, product version checks, close packets, and count acceptance rules.
After a version error, it preserves the original continuation through the remaining header checks.
The decoder retains the separate server and interrupt count paths and the original background correction delay.
Its x87 fragments preserve the query accumulator update and the recovered `__ftol` calls.
The correction constants retain the original bits at `0x006EFE50` and `0x006EA494`.
The source calls the canonical native product and ring buffer imports.

The pure assertion check covers slot boundaries and all 65,536 packet header values.
It also checks the pending-copy byte and the actual background setter's signal increment.
The check restores both shared task fields afterward.
It does not construct replacement ring buffers, socket dispatch tables, or protocol callbacks.
The packet builder, decoder, and processor remain unexecuted.
All seven new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The transfer timeout helper at `0x005C3F60` remains a real unresolved dependency.
The transfer receiver at `0x005C3B30` also remains unresolved.
No original executable, original DLL, or live network operation ran for this batch.

## Transfer receive and timeout chain

This batch adds nine complete bodies. The networking total is 102 bodies.
It resolves the transfer timeout and receive dependencies from the packet functions.

| Address | Recovered body |
| --- | --- |
| `0x005C32D0` | Read the original context latency. |
| `0x005C3F60` | Check the original transfer timeout. |
| `0x005C3B30` | Dispatch the received transfer records. |
| `0x005C3BB0` | Receive transfer bytes into the original copy state. |
| `0x005C3DE0` | Process the original transfer acknowledgment. |
| `0x005C3E60` | Copy buffered bytes to the original destination. |
| `0x005C3FF0` | Rewind the transfer position and increment its retry count. |
| `0x005C4010` | Store the acknowledged position and its timestamp. |
| `0x005C4040` | Advance the original received-byte count and count timestamp. |

The selected evidence is `.local/network/transfers`.
Each recovered body has instruction and decompiler output.
The source uses the existing context records, transfer records, native ring buffer function, and shared task counters.
It does not create replacement buffers or protocol handlers.

The latency getter preserves its first float store and its second extended-precision quotient on the x87 stack.
The timeout function preserves its float latency store before the rate calculation and the original integer conversion.
Its correction uses the original constants at `0x006E97D8` and `0x006F794C`.
The timeout threshold and elapsed count retain 32-bit wraparound and the signed comparison.
The function retains the cached socket pointer and the original send and receive interval calls.

The transfer receiver preserves its acknowledgment record before the optional data record.
The data receiver retains the original states zero through three and the original invalid-state return.
The buffered path retains the `0xC00` capacity and its signed remaining-space check.
The direct path retains the original destination pointer and the low 16 bits of the byte count.
The source retains cancellation, changed tags, pending-copy flags, and forward DWORD and byte copies.
The acknowledgment path retains unsigned position limits, completion flags, and the original rewind behavior.

The pure check uses the actual primary context record and genuine recovered functions.
It covers fragment initialization, buffered copy, direct completion, cancellation, capacity clipping, and the invalid-state guard.
It also covers rewind wraparound, acknowledgment timestamps, count wraparound, and the latency getter.
The check restores the complete context record and all changed task counters and rate values.
It does not call socket dispatch, the native ring buffer function, or the timeout action.
All five new source files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

These nine bodies introduce no new unresolved dependencies.
The original socket dispatch targets and native buffer implementation still need runtime equivalence checks.
No original executable, original DLL, or live network operation ran for this batch.

## IPX adapter discovery

This batch adds four complete bodies. The networking total is 106 bodies.
IPX means Internetwork Packet Exchange, the original socket address family six.

| Address | Recovered body |
| --- | --- |
| `0x005C7B90` | Discover the original IPX adapter address. |
| `0x005C8320` | Format the IPX network and node fields. |
| `0x005C8370` | Format bytes as hexadecimal text. |
| `0x005C83D0` | Format one hexadecimal digit. |

The complete instruction evidence is `.local/network/adapters`.
Read-only LLVM disassembly supplies all four instruction listings.
The full decompiler bodies remain in `.local/main/exports/NR2003.exe/functions`.

The discovery function retains its ready flag and both disable flags.
It calls the native socket function with family six, type two, and protocol 1000.
It initializes only the first 14 address bytes and passes that same size to `bind` and `getsockname`.
After a successful address query, it updates the existing first IPX record and clears its RAS field.
It uses the recovered bounded copy for the original 257-byte name field and the original `<lan>` text.
The function closes each created socket on success and failure.
After failure, it clears the original adapter count. It does not invent an adapter or a fallback address.

The formatters retain uppercase hexadecimal digits, separate network and node fields, and the original terminating zero bytes.
The digit function leaves the output unchanged for invalid values, including 16.
The byte formatter retains the original count decrement and both digit result checks.
The IPX formatter clears both output prefixes before it processes the original four-byte network and six-byte node.

The pure assertion check covers all 16 digits and all 256 byte values.
It covers invalid digit values, an empty byte sequence, output terminators, and unchanged surrounding bytes.
It also checks the IPX fields through the existing recovered parser.
The check does not call adapter discovery or any native socket function.
All three new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The IPX discovery chain introduces no new unresolved dependencies.
The next section records the IPv4 registry and hostname discovery recovery.
No original executable, original DLL, or live network operation ran for this batch.

## IPv4 adapter and hostname discovery

This batch adds three complete bodies. The networking total is 109 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C7720` | Original IPv4 adapter discovery through registry or hostname data. |
| `0x005C7AE0` | Start the original hostname worker and wait for its result. |
| `0x005C7B30` | Resolve the original hostname and publish up to six addresses. |

The selected instruction and decompiler evidence is `.local/network/ipv4-discovery`.
The discovery function uses the existing IPv4 records, ready flag, and disable flags.
It preserves the two registry paths and their original access masks.
It preserves the first ignored key enumeration and the 32-key limit.
It clears the original 128-byte buffers before each later enumeration and value query.
The function retains the exact `IPAddress` query and both full-byte address filters, including their terminating zero bytes.
It uses the existing recovered parser and bounded copy for accepted registry values.
It closes every opened registry subkey and the opened parent key.

The registry key limit is not a six-record capacity limit.
The original loop advances accepted-record writes without a capacity check.
The source retains this unchecked path against the existing record storage.
More than six accepted registry addresses can exceed that storage.
The source does not add a cap or invent larger backing storage.
The registry path did not run.

The hostname path uses the original CRT thread entry and its original callback address.
The worker calls native `gethostname`, `gethostbyname`, and `ntohl` functions.
It reads at most six address pointers and stops before a seventh pointer read.
The worker publishes its count once at `0x005C7B7E`, after the address stores.
Failure before the address-list loop leaves the count unchanged.
The caller clears the count before thread creation and ignores the native wait result.
The wait duration retains the original 32-bit multiplication by 1000.
The worker can continue after the wait timeout. Its original shared result remains alive.

The shared result at `0x00F48E9C` contains a count followed by six address DWORDs.
The hostname buffer at `0x00F54030` contains 64 bytes.
The original hostname mode and both buffers start at zero in virtual-only image data.
The forced-modem byte at `0x0075318C` starts at one, and the timeout at `0x00753190` starts at eight.
The source retains these original values and the original `<lan>` and `core.ini says mdm` labels.
The hostname address text uses the existing original formatter declaration at `0x006C4F81`.

The pure assertion check covers only the original data layout and startup values.
It does not run registry calls, hostname resolution, thread creation, native version imports, or adapter discovery.
All four new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.

The next section records the recovery of the CRT thread function at `0x006C737B`.
The original decimal formatter at `0x006C4F81` also remains unresolved.
The source does not substitute host CRT threads, formatters, or socket callbacks.
No original executable, original DLL, or live network operation ran for this batch.

## Original CRT thread lifecycle

This batch adds eleven complete bodies. The networking total is 120 bodies.
These CRT bodies use the `nr2003::core` namespace in networking-owned files.

| Address | Recovered body |
| --- | --- |
| `0x006C737B` | Allocate the original record and start a suspended native thread. |
| `0x006C73F2` | Install thread data, call the original callback, and preserve the exception path. |
| `0x006C7485` | Call the exit hook, close the handle, free thread data, and exit. |
| `0x006CFA74` | Initialize CRT locks and the TLS index for the initial thread. |
| `0x006CFAE6` | Set the default action table and random seed in the thread record. |
| `0x006CFAF9` | Get or allocate the record without changing the caller's last-error value. |
| `0x006CFB60` | Free the original owned fields and clear the TLS slot. |
| `0x006D0513` | Store the native error and map it to the original CRT error number. |
| `0x006D0586` | Return the address of the thread's CRT error number. |
| `0x006D058F` | Return the address of the thread's native error number. |
| `0x006C4E79` | Return immediately through the original default thread hook. |

The instruction and decompiler evidence is `.local/network/crt-thread`.
The data evidence is `thread-data-evidence.json` in that directory.
LLVM instruction output also covers the exception filter and handler outside the selected entry body.

The original allocation size is `0x74`, or 116 bytes.
The source records each known field at its original offset and leaves unknown fields unnamed beyond their offsets.
The initializer writes only the action pointer at `0x50` and the random seed at `0x14`.
It does not clear the record or allocate a substitute TLS pool.
The two original hook pointers both start at the genuine one-byte `RET` body at `0x006C4E79`.

The thread start function uses native `CreateThread` with flag four and a `WINAPI` entry.
It stores the original handle before `ResumeThread` and returns the saved handle without another record read.
The worker can free the record before the creator returns.
On a resume failure, the original path frees the record without closing the created handle.
The source preserves that handle leak instead of adding cleanup.

The entry installs TLS and calls the start hook before the protected callback region.
The original scope record at `0x006FFAC0` contains `-1`, filter `0x006C7466`, and handler `0x006C747A`.
The filter passes the exception code and native exception pointers to the original helper at `0x006D0598`.
The handler passes the saved exception code to the existing immediate-exit body.
The source uses native structured exception handling, not C++ exceptions or a replacement worker.

The TLS startup path preserves the original allocation failures without rollback.
The record getter preserves `GetLastError` across TLS calls and allocation.
The free function retains the six owned-pointer frees in their original order.
It frees a non-default action table, frees the record, and clears the TLS slot.
It does not release the TLS index.

The original error table contains 45 pairs at `0x0075D870`.
The source preserves both entries for native error six and the original first-match order.
The default action table contains ten 12-byte records at `0x0075D9D8`.
The TLS index at `0x0075D74C` starts at `0xFFFFFFFF`.

The isolated assertion check covers startup data, record offsets, and the initializer's two writes.
It does not call TLS, create a thread, run a worker, or replace an original callback.
All seven new source files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
The core heap batch supplies the original zero-allocation body at `0x006D2A92`.
The next section records the recovery of the exception helper at `0x006D0598`.
No original executable, original DLL, or live network operation ran for this batch.

## Original CRT exception filter

This batch adds two complete bodies. The networking total is 122 bodies.

| Address | Recovered body |
| --- | --- |
| `0x006D0598` | Apply the original exception action and restore the thread's exception state. |
| `0x006D06D6` | Find the exception code in the original action table. |

The selected instruction and decompiler evidence is `.local/network/crt-exception`.
The data evidence is `action-data-evidence.json` in that directory.
The filter contains 318 bytes, and the lookup contains 58 bytes.
Both bodies use the existing original TLS record and action table.
The source does not add a signal model or a replacement handler.

The action lookup preserves its first record read before the count-limit comparison.
A zero count still rejects a matching first record after that read.
The lookup uses unsigned address comparisons and 32-bit address arithmetic.
It returns the original table entry, not a copied record.

The filter calls native `UnhandledExceptionFilter` for a missing entry or action zero.
Action five clears the entry and returns one.
Action one returns minus one without a callback or thread-state stores.
For a real handler address, the filter stores the native exception pointers at record offset `0x54`.
It calls that existing handler address with the original `__cdecl` argument count.
It does not construct a handler, replace the action table, or run a callback during checks.

Signal eight clears the seven floating-point actions from table index three.
The original range globals at `0x0075DA50` and `0x0075DA54` start at three and seven.
The table count at `0x0075DA5C` starts at ten.
The range loop retains signed comparisons and wrapping 32-bit addition.
The filter stores the floating-point subcode at record offset `0x58` before the two-argument handler call.
It restores the previous subcode after the handler and then restores the previous exception pointers.

| Exception code | Original subcode |
| --- | --- |
| `0xC000008E` | `0x83` |
| `0xC0000090` | `0x81` |
| `0xC0000091` | `0x84` |
| `0xC0000093` | `0x85` |
| `0xC000008D` | `0x82` |
| `0xC000008F` | `0x86` |
| `0xC0000092` | `0x8A` |

Other signal handlers receive one argument after the filter clears that entry's action.
If a handler does not return, the original state-restoration stores do not occur.
The source preserves that behavior without extra exception cleanup.

The isolated assertion check covers all ten real table entries, missing codes, the zero-count boundary, and the original range globals.
It uses the real lookup body and restores the table count after the boundary check.
It does not run the filter, TLS, a native exception path, or a handler.
All three new source files and the three touched implementation files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
No original executable, original DLL, or live network operation ran for this batch.

## Original session-context acquisition and close requests

This batch adds seven complete bodies. The networking total is 129 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C2940` | Acquire the first free alternative context and initialize its native message queue. |
| `0x005C28C0` | Release a primary context without changing its protocol state. |
| `0x005C29D0` | Release an alternative context without changing its protocol state. |
| `0x005C2CE0` | Set the close-request byte at context offset `0x24`. |
| `0x005C2910` | Report the first primary close request before setting its flag. |
| `0x005C2A20` | Set an alternative close flag and conditionally report the request. |
| `0x005C40C0` | Initialize the native transfer queue and reset the original transfer fields. |

The instruction and decompiler evidence is `.local/network/session-contexts`.
The backing-storage evidence is `storage-evidence.json` in that directory.
The source reuses the existing 44 context records at `0x00F0D698` with stride `0x128D`.
It does not create a replacement session or socket object.

The acquisition scan starts at record one and includes record 43 at `0x00F3F447`.
It selects the first record whose active byte is zero.
It calls the original protected initializer at `0x005C2610` before setting the active byte.
Then it clears the socket pointer, sets protocol state zero, and publishes the selected context.
It initializes the existing native message queue at context offset `0x86` after that publication.
On exhaustion, it stores a null context and returns zero.

The message backing begins at `0x00F406D8`, with a 512-byte stride for the original context index.
Its 44-record extent ends at `0x00F45ED8`, the existing context-startup flag.
The transfer backing begins at `0x00F45EF0`, with stride `0xD8` for the original context index.
Its 44-record extent ends at `0x00F48410`.
Both regions occupy virtual-only image data and start at zero.
The source retains these backing regions instead of allocating substitute buffers.

The native message initializer matches the original export `?init@messageQueue@@QAEXHPAE@Z`.
It uses `__thiscall` with an integer capacity and an existing byte-buffer address.
The transfer reset calls native `ringbufInit` with six cells, cell width `0x24`, and the indexed backing address.
It preserves the five reset stores at `0x1CA`, with stride `0x104`.
It also resets the original receive destination, receive state, and six single-byte transfer flags.
The source does not initialize unrelated context bytes.

Both release bodies clear only the active byte and the socket pointer at offset nine.
They do not reset protocol state, free a socket, or run a virtual method.
The primary close wrapper reports `0x403` only before the first close flag.
The alternative wrapper sets the flag first and reports each request when the original logging flag is nonzero.
The existing communication callbacks consume the same close byte during their state transitions.

The pure assertion check preserves and restores actual context record 43.
It covers every changed and unchanged byte in both release bodies and the repeated close-flag setter.
It also covers both backing extents and their startup zero bytes.
It does not call acquisition, reporting, native queue initialization, socket methods, or a worker.
All six new implementation and check files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.

The next section records the full protected initializer at `0x005C2610`.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Full protected context initializer and primary acquisition

This batch adds five complete bodies. The networking total is 134 bodies.

| Address | Recovered body |
| --- | --- |
| `0x005C2610` | Initialize the original context fields and preserve the protected-cell relocation paths. |
| `0x005C2860` | Acquire the original primary context and initialize its existing native message queue. |
| `0x004F68C0` | Fill the original key bytes from native timestamp reads. |
| `0x005F5890` | Enter the existing native critical section. |
| `0x005F58A0` | Leave the existing native critical section. |

The existing full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
LLVM instruction inspection covers `0x005C2610` through `0x005C28B9`, `0x004F68C0` through `0x004F68FD`, and both lock wrappers.
The recorded layout and instruction bounds are `.local/network/context-protected-evidence.json`.
The context initializer contains 580 bytes, and primary acquisition contains 90 bytes.
The key refill contains 62 bytes. Each lock wrapper contains 12 bytes.

The initializer retains the original `ECX` context receiver and uses the existing native lock at offset `0x66`.
It clears only the original header fields before the lock call.
It does not clear counters at `0x3A` and `0x3E`, the protected pointers, the critical section, or the message queue.
It compares the masked cell at `0x5E` against the plain cell at `0x5A`.
On mismatch, it retains the timestamp loop that publishes a nonzero fault value.
It preserves the raw-cell update condition and all three relocation conditions.

The initializer reads each relocated cell before the original provider releases it.
It stores the replacement pointer before restoring the saved cell value.
The raw, plain, and masked cells remain at offsets `0x62`, `0x5A`, and `0x5E`.
The source does not supply local replacement cells or change the original allocation failure behavior.
After the unlock, it retains the original DWORD, WORD, and byte clear sequence through offset `0x128C`.

The original pool object at `0x00F6EAFC` contains three DWORDs.
They hold the cell width, bucket count, and bucket pointer.
Each bucket contains an atomic lock word, a free-cell count, and a free-cell pointer, with stride 12.
The backing region begins at `0x00F70918` and spans `0x1800` bytes to the existing mask at `0x00F72118`.
The ready byte is the original byte at `0x00F7212A`.
These three globals occupy virtual-only image data and start at zero.

The pool initializer receives the actual object in `ECX` and three callee-cleaned stack arguments.
The allocator receives the actual object in `ECX` with no stack arguments.
The free provider receives that object and one callee-cleaned stack argument.
The source retains real declarations for these original providers instead of a host heap or a substitute pool.
The timestamp refill preserves its signed DWORD-loop threshold, remaining byte loop, and eight-byte stack cleanup.
The lock wrappers call native `EnterCriticalSection` and `LeaveCriticalSection` without extra synchronization or validation.

The primary acquisition body rejects an active primary record and stores a null output on that path.
On success, it calls the full initializer, sets the active byte, sets protocol state zero, and publishes the original record.
Then it initializes the existing native message queue with the original first 512-byte backing record.
It does not create a second primary context or change the communication callback table.

The isolated assertion check covers only the actual pool layout, backing extent, ready byte, and startup zero values.
All six new implementation and check files pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
The next section records all four protected-cell providers at their original addresses.
The original static producer at `0x005C2060` still supplies the initial protected cells and native critical sections.
The initializer, primary acquisition, timestamp refill, and native lock calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Original protected-pool providers

This batch adds four complete bodies. The networking total is 138 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x004F6A80` | 168 | Initialize the original bucket records and cell lists in the supplied backing region. |
| `0x004F6900` | 156 | Acquire a cell through the original atomic bucket scan. |
| `0x004F69A0` | 224 | Return a cell through the original bucket selection and retry loop. |
| `0x004F67D0` | 226 | Initialize the canonical backing region once and publish the timestamp mask. |

The full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers each complete body.
The static comparison script is `.local/network/protected-pool-static.ps1`.
The recorded layout and results are `.local/network/protected-pool-evidence.json`.
Comparison matches all 774 instruction bytes and all 21 relocated targets.
The three allocation providers have no relocations. The startup body uses only the existing globals and timestamp callee.

The initializer retains its `ECX` pool receiver and twelve-byte stack cleanup.
It sets the cell width to four and clears the bucket count and pointer before the remaining-byte comparison.
It subtracts twelve bytes per requested bucket without extra range checks.
For a nonpositive remainder, it leaves the backing bytes unchanged and returns an empty pool.
Otherwise, it sets each bucket lock to minus one, clears its count and head, and assigns cells in round-robin order.
It preserves the signed division and the unused byte tail after the last complete cell.

The canonical `0x1800`-byte region contains five 12-byte bucket records and 1521 four-byte cells.
The first cell starts at `0x00F70954`.
The initial free counts are 305 for bucket zero and 304 for each other bucket.
Each list uses the cell's own first DWORD as its next pointer.
The source does not supply substitute cells, allocate a second pool, or use a host heap.

The former assembly allocator preserved each original `LOCK INC` and `LOCK DEC` instruction.
It used the increment zero flag to identify an acquired bucket, rather than a later memory read.
The C++ replacement above retains the updated-value test through MSVC intrinsics.
These historical byte comparisons and fixture results do not qualify the C++ replacements above.
It scans each bucket once and returns null when no acquired bucket has a cell.
On success, it removes the first cell, decreases the free count, releases the bucket, and returns the actual cell pointer.

The return body scans acquired buckets for the smallest signed free count, with the original initial score of `0x600`.
It retains the strict comparison and first selected index.
If the selected bucket is busy, its retry loop uses the original signed-division remainder to advance the index.
It links the cell through the selected head, increases the free count, and releases the bucket.
It preserves the unchecked cell pointer and bucket-count assumptions without new validation or a fallback handler.

The startup body initializes the existing pool at `0x00F6EAFC` and backing at `0x00F70918` only when the ready byte is zero.
It preserves all original field stores, the 60-byte header boundary, and the five-bucket cell distribution.
It sets the original ready byte before the timestamp call.
It calls the existing original thunk binding at `0x005CFCFC` and stores the low timestamp DWORD in the canonical mask.
The startup body did not run during checks.

The independent fixture borrows and restores the actual pool object and its complete backing region.
It calls the real initializer, allocator, and return bodies without replacement callbacks or pool objects.
It covers the 59-byte and 60-byte empty cases, unused tail bytes, exact initial heads and counts, and a busy bucket.
It exhausts all 1521 cells, checks unique aligned addresses, returns every cell, and exhausts the restored lists again.
It preserves the ready byte and restores the previous backing bytes and pool fields.
The contended return retry and native timestamp path remain static-only checks.
All five new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused assertion checks pass with the actual-pool fixture.
Import inspection finds only Windows and development DLLs in those check executables.
The next section records the full context producer at `0x005C2060` and its original teardown.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Static protected-context production and teardown

This batch adds six complete bodies. The networking total is 144 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x005C2060` | 314 | Supply original protected cells and native locks for all 44 contexts. |
| `0x005C21B0` | 683 | Return the original cells and delete the native locks in reverse context order. |
| `0x005C21A0` | 12 | Register the actual teardown through the original CRT exit function. |
| `0x00425E80` | 88 | Apply the original DWORD and byte XOR loops. |
| `0x005F5870` | 12 | Call native `InitializeCriticalSection` on the supplied address. |
| `0x005F5880` | 12 | Call native `DeleteCriticalSection` on the supplied address. |

The full decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers every complete body.
The static comparison script is `.local/network/protected-producer-static.ps1`.
The recorded bounds, offsets, and results are `.local/network/protected-producer-evidence.json`.
Comparison matches all 1121 instruction bytes and all 50 relocated targets.
This comparison also covers both original native import slots and the actual exit callback address.

The producer starts at the protected group at `0x00F0D6F2` and advances through 44 records with stride `0x128D`.
It uses the existing context storage, pool object, backing bytes, ready byte, and mask.
It initializes the actual pool only when the ready byte is zero.
It preserves the original timestamp refill of the mask before the first cell assignment.
The raw-cell allocation remains the original inline atomic scan, including the zero flag from `LOCK INC`.
The following plain and masked cell allocations call the existing actual provider at `0x004F6900`.

The producer stores the raw pointer at `0x62`, plain pointer at `0x5A`, and masked pointer at `0x5E`.
It writes a timestamp to the raw cell, copies that value to the plain cell, and XORs the plain cell with the original mask.
It initializes the native critical section at context offset `0x66`.
The original caller pushes an extra `0x20` argument, and the native wrapper ignores that argument.
The source does not interpret it as a spin count or replace the native API.
The producer clears the two DWORDs at `0x86` and `0x8A` without clearing other context fields.

The teardown preserves its original end pointer at `0x00F4072E` and traverses the same 44 contexts in reverse order.
The relocated end expression uses the existing context storage, not an additional record or backing region.
For each context, it returns the raw cell first, then the plain cell, then the masked cell.
Each return retains the original inline bucket scan, atomic acquire and release, signed retry division, and free-count update.
It calls the actual lock-deletion wrapper after the three cell returns.
It does not clear the original pointer fields or add allocation-failure guards.

The exit-registration body passes the actual teardown address to the existing CRT method at `0x006C4F40`.
It does not substitute host `atexit` or a replacement cleanup callback.
The native lock wrappers retain the original import slots at `0x006E92EC` and `0x006E92F0`.
They preserve their original stack calls and returns without new synchronization logic.

The XOR body retains its unused register arguments and sixteen-byte stack cleanup.
It uses the original signed DWORD-loop threshold and then processes the remaining bytes in forward order.
It does not replace those loops with a new buffer operation or overlap policy.
The independent fixture covers lengths zero through 17, unaligned byte buffers, untouched guards, and either input as the output buffer.
It also covers the original zero-length call with null addresses.
This fixture calls only the real XOR body and supplies no context, cell, lock, or callback substitutes.

All six new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused assertion checks pass with the isolated XOR fixture.
Import inspection finds only Windows and development DLLs in those check executables.
The producer, teardown, exit registration, timestamp paths, and native lock-lifecycle calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Session startup and native queue callers

This batch adds eleven complete bodies. The networking total is 155 bodies.

| Address | Bytes | Recovered body |
| --- | --- | --- |
| `0x005C2A50` | 653 | Associate the actual socket, set timeouts, update protected cells, and initialize the original queues. |
| `0x005C28D0` | 49 | Start a primary session, reset task-rate adjustment, and report the start. |
| `0x005C29E0` | 56 | Start an alternative session and conditionally report the start. |
| `0x005C2E30` | 8 | Return the original socket pointer at context offset nine. |
| `0x005C2E40` | 85 | Compute the original available send slots from protocol state, queued cells, and reserved slots. |
| `0x005C2EC0` | 165 | Enqueue the original packet records through the native queue. |
| `0x005C2EA0` | 18 | Return the native receive-queue count through the original tail-call path. |
| `0x005C2F70` | 29 | Read receive cells through the original native argument order. |
| `0x005C2F90` | 25 | Store the native receive-head pointer in the supplied output address. |
| `0x005C2FB0` | 29 | Clear the used receive cells through the native tail-advance call. |
| `0x005C2FD0` | 31 | Read the existing native message queue with its original stack overwrite. |

The existing decompiler evidence is `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all eleven complete bodies.
The static comparison script is `.local/network/session-queue-static.ps1`.
The recorded bounds, backing extents, and results are `.local/network/session-queue-evidence.json`.
Comparison matches all 1148 instruction bytes and all 74 relocated targets.
These callers use the actual native queue imports. They do not supply a queue implementation or a replacement worker.

The shared startup body stores the supplied socket pointer before its three task-rate reads.
It preserves the original x87 integer loads, float multiplications, and calls to `0x006C5018`.
The first timeout argument sets fields `0x0D` and `0x15`. The second sets field `0x11`.
The body retains the original state bytes, counter stores, and protected critical-section calls.
It preserves the fault loop and all three timestamp-dependent cell relocations through the existing actual pool providers.
It does not initialize substitute cells or change allocation-failure behavior.

After the unlock, startup clears the context error word and initializes both original packet queues.
The send queue starts at context offset `0xA2`, with 65 cells of 16 bytes.
The receive queue starts at `0x11F9`, with 193 cells of 16 bytes.
Startup calls the existing transfer reset and then sets protocol state one.
The primary wrapper resets the actual task-rate adjustment and reports `0x401` after startup.
The alternative wrapper reports that code only when the original connection logging byte is nonzero.

The send backing at `0x00F023C8` contains 44 records with stride `0x410` and ends at `0x00F0D688`.
The receive backing at `0x00EE10B8` contains 44 records with stride `0xC10` and ends at `0x00F02378`.
The original context index selects both backing records.
Both regions occupy virtual-only image data and start at zero.
The source retains these extents without larger buffers, a substitute context, or a queue model.

Send availability requires protocol state two and a nonpositive send countdown.
It subtracts the queued and reserved slot counts through the original signed comparisons and wrapping arithmetic.
The enqueue body preserves type `0x20`, its extra-cell count, and the strict available-slot comparison.
It skips type one and retains the original second type read for other records.
It advances the input index by the original number of 16-byte records even when no write occurs.
The native write results remain ignored as in the original body.

Receive count preserves the stack argument rewrite before the tail jump.
The read wrapper preserves destination, count, and queue arguments in the original native order.
The head wrapper stores the returned pointer without copying a cell.
The clear wrapper uses the current receive count as the native tail-advance amount.
None of these callers adds a queue-capacity guard or changes native queue semantics.

The report reader uses the actual message queue at context offset `0x86`.
The native export is `?read@messageQueue@@QAE_NPAKPADH@Z`, with an unsigned-long output pointer, character buffer, and signed integer capacity.
Its tag output points to the original capacity argument's stack slot.
The body preserves this overwrite instead of introducing a separate output value.
The native read result returns through the original call and return path.

The isolated fixture checks only the real backing startup bytes and the socket-pointer getter across all 44 existing contexts.
It checks unchanged context bytes without constructing a socket or a replacement queue.
All eight new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and both focused checks pass.
The isolated session-queue data fixture runs without original game DLL imports.
The native import bindings receive a link-only check. No original DLL runs for that check.
Session startup, native queue operations, reporting, workers, and socket calls did not run.
No original executable, original DLL, worker, or live network operation ran for this batch.

## Native socket lifecycle callers

This batch adds five complete bodies. The networking total is 160.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C5410` | 55 | Return the original progress predicate through the actual socket state callback and phase getter. |
| `0x005C55C0` | 178 | Begin socket state, clear the original counters, and open the existing socket list when necessary. |
| `0x005C5680` | 112 | Close the native handle and preserve the original success and failure states. |
| `0x005C56F0` | 89 | Force the original close path and discard the native close result. |
| `0x005C6EC0` | 14 | Return whether the actual socket count is a positive signed integer. |

Direct LLVM instruction inspection covers all five complete spans.
The existing decompiler files are in `.local/main/exports/NR2003.exe/functions`.
The force-close body also has direct instruction evidence despite its missing initial decompiler export.
The script `.local/network/socket-lifecycle-static.ps1` matches all 448 instruction bytes and all 21 relocated targets.
The original dispatch table at `0x00753118` identifies progress, begin, close, and force-close at offsets `0x08`, `0x30`, `0x34`, and `0x38`.
These offsets contain the corresponding four recovered addresses in the original image.
The source does not supply a substitute dispatch table or construct a socket object.

The progress body skips the state callback when the original mode byte at `0xF5` is zero.
Otherwise, it calls the actual state entry and returns false only for state one with phase zero.
It preserves the native object argument and the original caller stack cleanup.

Begin first sets state one through the existing state helper and clears the ICMP cooldown at `0xB4`.
The zero-mode path clears `0xEC`, sets phase one, and reports `0x408` without a new logging guard.
The nonzero-mode path retains an existing positive socket count or opens the original address list at data offset `0x10`.
Open failure sets error `0x40C`, sets state four, reports that error, and returns through the original path.
The successful nonzero-mode path clears `0xEC` and reports `0x408` only when the original connection logging byte is nonzero.

Normal close sets state zero when the native handle already equals `INVALID_SOCKET`.
That path retains the existing handle-index field and runs no native close call.
For a valid handle, native failure selects state four and native success selects state zero.
The body then clears the handle and socket index to `INVALID_SOCKET` even after native failure.
It reports `0x40A` for zero mode or a nonzero connection logging byte.
The source adds no retry or replacement error result.

Forced close ignores the native result, clears the handle and index, and retains the original report guard.
It then sets state zero, including the already-invalid handle path.
The report occurs before that final state store, as in the original instructions.
The normal and forced paths preserve their different data-pointer reloads and call order.

The original close import thunk at `0x006C3776` jumps to import slot `0x006E9404`.
The original image imports that slot from `wsock32.dll`, ordinal three.
Static inspection of the current 32-bit Windows DLL identifies that ordinal as `closesocket`, forwarded to `ws2_32.closesocket`.
The native binding retains the WinSock `__stdcall` argument cleanup and four-byte socket handle.
No original game DLL supplies a substitute close routine.

The socket-count definition moves from `socket_service.cpp` to `socket_lifecycle_data.cpp` without new state or initialization changes.
The isolated fixture saves and restores that actual count.
It covers zero, positive and negative counts, and both signed integer extremes.
It checks unchanged count values after every predicate call.
It constructs no socket, dispatch table, callback, or replacement context.
All six new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 build and both focused checks pass with the actual-count fixture.
Import inspection finds no original game DLLs in those check executables.
The native close binding matches the original six-byte import-jump shape and receives no runtime socket call.
The lifecycle callbacks, reporting, socket opening, and native socket closing remain unexecuted.
No original executable, original game DLL, worker, or live network operation ran.

## Protected receive-value dependencies

This batch adds two complete bodies. The networking total is 162.
Both bodies close existing calls in the state-two receive handler at `0x005CDBE0`.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x0051C3F0` | 476 | Store the original protected float, retain its integrity check, and perform sampled cell moves. |
| `0x0051C5D0` | 634 | Allocate a replacement cell, return the previous cell to the actual pool, and preserve its value. |

Direct LLVM instruction inspection covers both complete spans.
The original decompiler files are in `.local/main/exports/NR2003.exe/functions`.
The script `.local/network/protected-values-static.ps1` matches all 1110 instruction bytes and all 82 relocated targets.
The source reuses the canonical pool, backing, mask, fault word, ready byte, locks, and counter binding.
It adds no protected-object model, allocator, callback, or socket implementation.

The protected record contains encoded, masked, and key pointers at offsets zero, four, and eight.
Its native critical section starts at offset `0x0C`.
The actual context contains that record at `0x5A`, with its critical section at `0x66`.
The store body first checks that the masked value XOR the global mask equals the encoded value.
A mismatch writes the counter's low word to the existing fault word and repeats only while that word remains zero.
The mismatch path raises no exception and starts no callback, worker, or socket operation.

The body stores the input float's original bits XOR the key, then stores the encoded bits XOR the global mask.
It retains the original sampled key refresh and three independent counter conditions for cell moves.
The source preserves the distinct lazy initialization paths, including the masked-cell path's direct counter assignment to the mask.
It unlocks before loading the original input float into x87 `ST0`.
The return path adds no floating-point adapter or host math replacement.

Relocation retains the original inlined pool initialization and five buckets over the existing `0x1800`-byte backing.
It removes a free cell under the original `LOCK INC` and `LOCK DEC` operations.
It selects a return bucket through the original signed free-count comparison, threshold `0x600`, and retry loop.
It returns the old cell to that bucket before copying its saved value to the replacement cell.
The caller receives the new pointer through `EAX` and retains responsibility for updating its actual record field.
The body preserves exhaustion behavior rather than adding a null-allocation guard.

The original game counter thunk at `0x005CFCFC` is `FF 25 D4 96 6E 00`.
Its import slot resolves to the original `rts.dll` export `rdtsc`, ordinal 316, at `0x10012F00`.
Static instruction inspection covers that export's complete 27-byte body through `0x10012F1A`.
It contains one `0F 31` counter instruction and returns the counter through `EDX:EAX` with a plain `RET`.
It contains no fence, `CPUID`, `RDTSCP`, or context-switch operation.

The existing refill, context initializer, and receive callers now use the canonical `__rdtsc` binding instead of importing the original DLL.
The refill's original calls at `0x004F68DC` and `0x004F68EE` already target the same game counter thunk.
The initializer's six calls at `0x005C269C`, `0x005C26AA`, `0x005C26B8`, `0x005C26E3`, `0x005C2759`, and `0x005C27CE` target that thunk.
The receive handler's five calls at `0x005CDD0F`, `0x005CDD1D`, `0x005CDD62`, `0x005CDD80`, and `0x005CDD9C` also target that thunk.
These caller changes add no recovered body or replacement clock.

The mask and fault definitions now occupy a separate data-only file, with the same zero initial values.
This split keeps their genuine storage from pulling unrelated protocol imports into the fixture.

The fixture runs inside the existing genuine heap and thread-data scope.
It uses the actual producer at `0x005C2060` to initialize all 44 canonical contexts and their native critical sections.
It checks the three original cell pointers, initial encoded zero, unlocked records, and the actual free-cell count.
It stores finite values and signed zero, relocates all three primary record cells, and exercises an owned checksum mismatch and repair.
The actual destructor at `0x005C21B0` deletes the native locks and returns the cells.
The fixture then exhausts and refills the real pool to check all 1521 distinct cell addresses.
It restores all context bytes, pool metadata, backing bytes, mask, fault, ready byte, thread data, last error, and native x87 state.
The fixture supplies no fake protected object, virtual table, callback, worker, or socket.

Both new implementations, the check file, and the updated refill caller pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the actual PE SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual producer, store, relocation, checksum repair, destructor, and pool exhaustion checks pass.

Counter-dependent branch selection uses the real processor counter. The fixture does not force those sampled branches.
Full protocol receive and native socket paths remain unexecuted.
No original executable, original game DLL, worker, or live network operation ran.

## Original socket pool acquisition and release

This batch adds four complete bodies. The networking total is 166.
The protected-value callee chain already has complete source, so this batch closes the next genuine session dependency.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C6CA0` | 69 | Find the first unoccupied socket record and connect its matching original object. |
| `0x005C6CF0` | 47 | Find an occupied record with nonzero mode and state one. |
| `0x005C6D20` | 28 | Find any occupied socket record. |
| `0x005C53B0` | 47 | Release a record and close the shared socket list only after the last record. |

The original socket factory at `0x005C51F0` calls acquisition.
The original communication tick at `0x005C6340` calls the state-one predicate at `0x005C6360`.
The original type-two release dispatcher at `0x005C3600` jumps to release at `0x005C3620`.
These caller bodies remain genuine unresolved dependencies, not substitute handlers.
The script `.local/network/socket-pool-static.ps1` matches all 191 instruction bytes and all 12 relocated targets.
Direct LLVM instruction inspection also covers the caller targets and complete return paths.

The data array starts at `0x00F48EB8` and contains 42 records with stride `0x42F`.
Its exact extent is `0xAFB6` bytes, through the exclusive end at `0x00F53E6E`.
The matching object array starts at `0x00F540C8` and contains 42 twelve-byte objects.
Its exact extent is `0x1F8` bytes, through the exclusive end at `0x00F542C0`.
Both arrays occupy the original `.data` section's virtual-only zero area, which starts at `0x00761000`.
The source defines only those arrays, with no copied address gap or additional pool state.

The existing shared native-handle array and two log flags move unchanged from `socket_service.cpp` to `socket_service_data.cpp`.
This data-only split keeps the close-list dependency from pulling unrelated reporting imports into the fixture.
It adds no body, handle, callback, or initialization change.

Acquisition scans the occupancy byte at record offset `0xF4`.
The original endpoint comparisons use `0x00F53F62` and `0x00F53F63` for occupancy and mode scans.
Those addresses terminate the scans without reading a forty-third record.
Acquisition writes only the matching object's data pointer at offset eight and returns its address.
It does not claim the record, install a dispatch table, initialize a native socket, or alter the remaining object fields.
The predicates retain the original low-byte Boolean return and treat every nonzero occupancy or mode byte as true.

Release clears the occupancy byte before the any-active predicate call.
If another record remains occupied, release returns without querying the shared socket count.
If no record remains occupied and the shared count is nonzero, release passes the original list at record offset `0x10` to native closing.
The source preserves those calls and their original order, with no replacement socket operation.

The actual-data fixture saves and restores both canonical arrays and the shared socket count.
It checks initial zero storage, all 42 matching addresses, repeated acquisition without a claim, and exhaustion.
It covers occupancy, mode, and state conditions at every actual record, including nonzero high-bit flags.
The release checks retain either a zero socket count or another occupied actual record, so native closing cannot run.
The fixture supplies no fake record, dispatch table, callback, or native handle.

All new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual socket-pool fixture passes all acquisition, predicate, release-guard, and state-restoration checks.
The factory, full communication tick, native close branch, workers, and live sockets remain unexecuted.
No original executable or original game DLL ran.

## Original socket factory and adapter availability

This batch adds three complete bodies. The networking total is 169.
It connects the original factory to the actual 42-slot pool without a replacement object or callback.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C51F0` | 442 | Check adapter availability, claim an actual pool record, install its original dispatch table, and initialize its packet header. |
| `0x005C7D30` | 36 | Require started networking, ready IPv4 discovery, and a positive signed IPv4 count. |
| `0x005C7E70` | 36 | Require started networking, ready IPX discovery, and a positive signed IPX count. |

Direct LLVM instruction inspection covers all three complete return paths.
The original factory and availability decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
The script `.local/network/socket-factory-static.ps1` matches all 514 instruction bytes and all 16 relocated code targets.
It also checks the exact 80-byte dispatch table at `0x00753118` and all 20 original pointer targets.
The table contains the original functions below, with no synthetic callback or placeholder entry.

| Table offset | Original target | Source status |
| --- | --- | --- |
| `0x00` | `0x005C53F0` | Genuine forward dependency |
| `0x04` | `0x005C5400` | Genuine forward dependency |
| `0x08` | `0x005C5410` | Existing complete body |
| `0x0C` | `0x005C5450` | Genuine forward dependency |
| `0x10` | `0x005C5460` | Genuine forward dependency |
| `0x14` | `0x005C5480` | Genuine forward dependency |
| `0x18` | `0x005C54A0` | Genuine forward dependency |
| `0x1C` | `0x005C54C0` | Genuine forward dependency |
| `0x20` | `0x005C54E0` | Genuine forward dependency |
| `0x24` | `0x005C5510` | Genuine forward dependency |
| `0x28` | `0x005C55A0` | Genuine forward dependency |
| `0x2C` | `0x005C55B0` | Genuine forward dependency |
| `0x30` | `0x005C55C0` | Existing complete body |
| `0x34` | `0x005C5680` | Existing complete body |
| `0x38` | `0x005C56F0` | Existing complete body |
| `0x3C` | `0x005C5750` | Genuine forward dependency |
| `0x40` | `0x005C5770` | Existing complete body |
| `0x44` | `0x005C5930` | Existing complete body |
| `0x48` | `0x005C60D0` | Genuine forward dependency |
| `0x4C` | `0x005C6340` | Genuine forward dependency |

The source retains fourteen unresolved table functions as real declarations with their original calling convention.
They add no recovered body and supply no substitute execution path.
The factory and table remain archive-only until those genuine dependencies have complete source.

The factory clears the output pointer before checking the original address list.
It checks family zero through IPv4 availability and family one through IPX availability, with the original `0x12`-byte entry stride.
Other family values retain the original unchecked acceptance path.
The source adds no list-count limit or replacement validation.
It preserves the original zero-count acceptance and negative-count rejection paths.

After acquisition, the factory sets the occupancy and mode bytes and installs the original type-two table.
It sets the socket and index fields to minus one without inventing other native-handle initialization.
It uses the existing packet-count setter and the original configuration words at `0x0075317C` through `0x00753188`.
Those words remain fields of the canonical `packet_config_0075316c` array, not duplicate globals.
The original packet thresholds remain `0x304`.

The factory copies exactly 37 four-byte values, or `0x94` bytes, from the original list to record offset `0x10`.
It then calls the existing state setter and clears the original `0xB8` through `0xE7` fields in their original order.
It publishes the actual object pointer before the final three zero stores, as the original body does.
The body adds no constructor, allocator, worker, socket opening, or dispatch call.

The two count definitions move unchanged from `address_enumeration.cpp` to a data-only file.
Their zero values and canonical ownership remain unchanged.
This split keeps availability checks separate from unrelated native discovery dependencies.
The fixture saves and restores the actual started byte, both ready bytes, and both signed counts.
It covers zero and high-bit flags, zero and positive counts, negative counts, and both signed integer extremes.
It checks unchanged state after each call and supplies no adapter record or native discovery result.

All new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual-state availability fixture and the shared Release library build pass.
Factory success, dispatch callbacks, adapter discovery, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket dispatch leaves

This batch adds twelve complete bodies. The networking total is 181.
It closes the factory table's parameter, state, header, buffer, and readiness leaves.
The two communication ticks at `0x005C60D0` and `0x005C6340` remain genuine unresolved dependencies.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C53F0` | 7 | Load the original shared float into x87 `ST0`. |
| `0x005C5400` | 7 | Load the same original shared float into x87 `ST0`. |
| `0x005C5450` | 10 | Read the actual four-byte socket state. |
| `0x005C5460` | 19 | Read and mask the send-capacity word. |
| `0x005C5480` | 17 | Read the unsigned receive-size word. |
| `0x005C54A0` | 17 | Read the send-interval nibble. |
| `0x005C54C0` | 22 | Read the receive-interval nibble. |
| `0x005C54E0` | 40 | Copy the original sixteen-byte header. |
| `0x005C5510` | 144 | Apply the original header negotiation limits. |
| `0x005C55A0` | 13 | Return the original packet buffer address. |
| `0x005C55B0` | 13 | Return the same original packet buffer address. |
| `0x005C5750` | 19 | Check that the signed ICMP cooldown is zero or negative. |

Direct LLVM instruction inspection covers all twelve complete spans and their return paths.
The script `.local/network/socket-dispatch-static.ps1` matches all 428 instruction bytes and both relocated constant targets.
It also checks the original four constant bytes at `0x006EA514`, which represent `5.0f`.
Both parameter functions reuse the existing `nr::physics::track_five_006ea514` definition, with no duplicate constant or adapter.
The original calling conventions and existing table declarations remain unchanged.

The state getter reads the four-byte value at record offset zero.
The capacity getter masks the low word at `0xA8`, and the receive-size getter reads the word at `0xAA`.
The interval getters retain their original nibble masks at `0xA5` and `0xA4`.
Both buffer getters return record offset `0x127` without allocating or accessing a native socket.
The readiness getter retains the signed comparison at `0xB4` and its low-byte Boolean return.

The header writer copies exactly four four-byte values from record offset `0xA4` to the caller's buffer.
The header reader takes the proposed interval from the high nibble of input byte two.
It leaves an equal interval unchanged and rejects a value below the low nibble of record byte `0xA7`.
Otherwise, it updates only bits eight through eleven of the word at `0xA4`.
The size check reads input word `0x0A`, retains equal sizes, and rejects values above the low word at record offset `0xB0`.
An accepted size updates only the word at record offset `0xA8`, including the original zero-size acceptance path.

The fixture saves and restores both canonical arrays and the complete native x87 state.
It uses real acquisition for all 42 matching records and supplies no substitute object or dispatch entry.
It covers states zero through four, masked capacity and interval fields, exact header export, and both actual packet-buffer addresses.
Each record receives 25 header cases for equal, rejected, boundary, and accepted intervals and sizes.
The cooldown cases include zero, positive and negative values, and both signed integer extremes.
The fixture leaves the shared socket count and each object's dispatch pointer unchanged.

All three new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual 42-record dispatch-leaf fixture passes all getter, header, buffer, cooldown, and state-restoration checks.
The shared MSVC Win32 Release library build passes with these leaf bodies.

Factory success, communication ticks, dispatch callbacks, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket communication ticks

This batch adds five complete bodies. The networking total is 186.
Both original communication ticks now have complete source, which closes all twenty factory-table target bodies.
The receive, shared polling, and formatting graph still has genuine unresolved dependencies.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C60D0` | 201 | Flush pending replies, decrement the ICMP cooldown, and run the state-one sender. |
| `0x005C6340` | 91 | Poll shared handshake input once per interrupt and run state-one receive. |
| `0x005C61A0` | 404 | Retain the original phase-dependent identity message and retry countdown. |
| `0x005C6B30` | 27 | Add the configured port, object index, and original bias. |
| `0x005C6B50` | 29 | Compute the original object index with signed reciprocal division. |

Direct LLVM instruction inspection covers all five complete spans and all original return paths.
The script `.local/network/socket-tick-static.ps1` matches all 752 instruction bytes and all 34 relocated targets.
It also checks 74 initialized data bytes for the original identities, formats, and last-interrupt value.
The last-interrupt value at `0x00753198` starts at minus one, not zero.
The existing pending-reply count moves unchanged from `socket_startup.cpp` to the data-only tick file.
This move adds no body or replacement state.

The original queue producer at `0x005C7330` compares the count with four at `0x005C7336`.
It uses twenty-byte entries at `0x00F48418`, with a socket index followed by a sixteen-byte native address.
The source defines exactly four entries, or 80 bytes, in the original virtual-only zero area.
It does not infer six entries from the next nearby object or copy the intervening address gap.
The producer remains a genuine unresolved function, not a fixture or substitute queue.

The first tick flushes pending replies only when the original mode byte is nonzero.
It uses the existing port getter, original full-reply format, original CRC append body, shared native handles, and original native `sendto` dependency.
The reply length includes the original terminating zero before the CRC append operation.
The tick retains the original count reset and signed loop, without a new count clamp.
It decrements the cooldown through the original 32-bit instruction and runs the sender only in state one.

The second tick retains two separate interrupt-count reads and the original last-interrupt store order.
It skips shared polling when an occupied, mode-enabled state-one record exists.
Otherwise, it retains the original polling and queue loop through `0x005C6F30` and `0x005C7330`.
It calls the original receive dependency at `0x005C63A0` only when the actual record state is one.
No replacement polling result, callback, or receive handler supplies those unresolved calls.

The sender retains both original phase branches and the original countdown at record offset `0xEC`.
It calls the actual readiness and send entries at table offsets `0x3C` and `0x40`.
The server-mode branches retain the original token formatting and identity choices.
The other branches copy the original client identity and retain the fixed twenty-five-byte send length.
Only a successful send resets the countdown from the low nibble of record byte `0xA5`.
The source keeps the actual formatted messages and native calls unexecuted.

The original native-send thunk at `0x006C37A0` is `FF 25 28 94 6E 00`.
Its import slot at `0x006E9428` belongs to original `wsock32.dll` ordinal twenty.
Static inspection of the current 32-bit Windows DLL identifies `sendto`, forwarded to `ws2_32.sendto`.
The runtime binding retains the original six-byte jump to the real `__stdcall` import with six arguments.
Static import-bridge checks cover its original slot and MSVC `__imp__sendto@24` target.
The binding adds no recovered body, and no datagram ran.
The original formatting dependency remains the canonical `core::format_006c4f81` declaration.

The token helper retains the original addition of the port, valid object index, and bias two.
The object helper retains the original signed arithmetic over the twelve-byte canonical object stride.
The fixture supplies only addresses of the actual 42 objects, including both endpoints.
It saves and restores the actual started byte, port-ready byte, and port value, and checks unchanged object storage.
It covers zero and high-bit flags, zero and positive ports, and port `0xFFFF` without an extra token truncation.
The fixture constructs no socket, dispatch table, callback, or queue and calls neither communication tick.

All six new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build, both focused executables, and the linked SafeSEH check pass.
Both executable import checks find no original game DLLs before execution.
The actual-object token fixture and the shared Release library build pass.
Factory success, communication ticks, phase sending, receive, polling, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket receive and handshake chain

This batch adds five complete bodies. The networking total is 191.
It closes the receive and polling calls from the original communication ticks.
Address decoding, address formatting, adapter lookup, and the canonical formatting backend remain genuine unresolved dependencies.
Eleven additional native WinSock import declarations also remain unresolved in this batch, without substitute bindings.

The later native import recovery supplies those eleven bridges and corrects two declarations against the original ordinal table.
The bridge at `0x006C3782` is three-argument `bind`, not five-argument `getsockopt`.
The bridge at `0x006C37D6` is one-argument `htonl`, not three-argument `bind`.
The original caller pushes match both corrected declarations. The body instructions remain unchanged.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C63A0` | 1917 | Retain the original receive phases, native calls, packet checks, state updates, and error paths. |
| `0x005C6F30` | 286 | Scan actual shared handles, receive native datagrams, check their CRC, and reject known sources. |
| `0x005C7050` | 95 | Match a bounded address prefix against eligible actual socket records. |
| `0x005C70B0` | 639 | Retain the original capacity check, queue fallback, native socket setup, and failure cleanup. |
| `0x005C7330` | 83 | Append the actual socket index and native address to the four-entry reply queue. |

Direct LLVM inspection covers all five complete spans and every original return path.
The polling range contains three separate functions, not one combined body.
The source excludes their three alignment bytes from the recovered instruction count.
The script `.local/network/socket-handshake-static.ps1` matches all 3020 instruction bytes and all 147 relocated targets.
It also checks all 17 original initialized string bytes and the exact zero-storage ranges.
Eight accumulator-form `CMP AX` instructions retain their original encodings where MSVC selects a different encoding.

The handshake setup function takes one original `SocketObject*` argument on the stack and returns a full integer through `EAX`.
Its caller pushes the object at `0x005C689A` and removes its four-byte argument at `0x005C68A0`.
The source retains the original six-byte import targets, callback fields, signed comparisons, and store order.
No replacement decoder, native provider, or virtual object supplies a missing function.

The receive body retains phases zero, one, and two, including both original identity strings and the full-reply check.
It uses the existing CRC acceptance, packet comparison, state setters, error setters, reporting, and configuration records.
It retains native availability queries, datagram reads, connection attempts, address conversion, and option-related error handling.
The original `WSAEWOULDBLOCK` checks and failure cleanup paths remain unchanged.
The complete receive body remains unexecuted.

Shared polling retains the original last-interrupt gate, current native-handle index, and shared socket-count bound.
It stores the native source address at `0x00F48B80` and its size at `0x00F48B90`.
The source defines exactly sixteen address bytes and four size bytes in the original virtual-only zero area.
The existing last-interrupt and current-index definitions move unchanged from `socket_startup.cpp` to the data-only handshake file.
Both moved values still start at zero.
The actual handle array and existing 42-record socket pool keep their canonical owners.

The address matcher requires nonzero occupancy and mode, then accepts state above one or state one with positive phase.
It compares the caller's trusted prefix length against destination bytes at record offset `0xC8`.
The source retains the original 42-record stride and endpoint, without an extra length clamp.
The queue producer retains its four-entry limit and twenty-byte stride.
It publishes the increased count before copying the native address, as the original body does.
It returns one even when the queue is full, without overwriting those four entries.

The handshake setup retains IPv4 and IPX socket creation, the original port token, native options, and nonblocking setup.
Its native calls retain their exact WinSock argument counts and `__stdcall` cleanup.
The additional native declarations and remaining native paths receive no fixture call.
The source also preserves the real address-helper declarations at `0x005C84B0`, `0x005C8410`, and `0x005C5130`.
String comparison reuses the existing `core::compare_strings_006c6530` body instead of a host string replacement.

The fixture saves and restores the actual queue, source address, size, native-handle index, pending count, and both canonical socket arrays.
It runs only the complete queue producer and address matcher, with valid two-byte and sixteen-byte prefix bounds.
It checks all four queue entries, full-queue behavior, all 42 records, and occupancy, mode, state, phase, and address-mismatch branches.
It leaves native handles and the shared socket count unchanged.
It supplies no fake queue, adapter, frame, handle, dispatch table, callback, or received datagram.
Receive, polling, native setup, and both communication ticks receive no fixture call.

All seven new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and the actual queue/address fixture pass.
Factory success, receive, polling, handshake setup, communication ticks, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original socket address dependencies

This batch adds three complete bodies. The networking total is 194.
It closes the receive chain's address decoder, address formatter, and adapter lookup.
The formatter still calls the genuine unresolved `core::format_006c4f81` backend, without a host formatting replacement.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C5130` | 164 | Find the first matching actual IPv4 or IPX adapter and return its index. |
| `0x005C8410` | 157 | Retain the original IPv4 and IPX address formats and argument order. |
| `0x005C84B0` | 114 | Decode the original native address families and port byte order. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all three complete spans and every return path.
The script `.local/network/socket-address-static.ps1` matches all 435 instruction bytes and all 12 relocated targets.
It checks the current primary Debug objects in `build/nr2003_recovered.dir/Debug`.
It also checks the original fifteen-byte IPv4 format and nine-byte IPX format.
The IPX format retains the original hyphen between its network and node fields.
The source preserves the original `CMPSW` prefix order and accumulator-form `CMP AX` encodings.

Adapter lookup returns a Boolean through `AL`, not a full integer through `EAX`.
The original success and failure paths retain unspecified upper `EAX` bits, including pointer bits in the IPX branch.
The existing receive caller already tests `AL`, and its declaration now matches that original contract.
The source retains first-match behavior, signed count checks, and original strides `0x119` and `0x12B`.
IPv4 lookup compares the address value, while IPX lookup compares exactly five two-byte values.
An absent adapter clears the caller's index to zero.

The two canonical adapter arrays move unchanged from `address_enumeration.cpp` to the data-only address file.
Their exact extents remain six IPv4 records, or `0x696` bytes, and two IPX records, or `0x256` bytes.
Both original ranges occupy the virtual-only zero area.
The source adds no duplicate adapter record, count, readiness flag, or discovery provider.

The decoder maps native IPv4 family two to the original family-zero representation.
It retains native host-order conversion for the port and IPv4 address, and leaves unrelated output bytes unchanged.
It maps native IPX family six to family one and copies the original ten address bytes without a new interpretation.
A null input or another family leaves the output unchanged.
The formatter retains the original native integer argument widths and existing IPX hexadecimal formatter.
It clears only the first output byte for null or unsupported input.

The decoder's short-conversion call targets the original thunk at `0x006C37BE`.
That thunk jumps through import slot `0x006E9470`, original `wsock32.dll` ordinal fifteen, for `ntohs`.
The remaining long conversion reuses the canonical native binding at `0x006C37C4`.
Neither conversion adds a socket, protocol provider, or replacement bit-swap routine.

The fixture saves and restores the actual adapter arrays, counts, and received-address storage.
It checks both address families and ports zero, one, `0x7FFE`, and `0xFFFF` with the genuine native byte-order imports.
Guard bytes cover the complete output and the IPv4 fields that the original decoder leaves unchanged.
The fixture covers all six IPv4 entries, both IPX entries, absent values, duplicate first matches, and zero counts.
It checks the original low-byte return on IPX failure, where upper pointer bits remain nonzero.
The fixture uses only actual storage and performs no discovery, socket setup, callback, or live network operation.

All five new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and both focused executables pass, including the actual adapter and decoder fixture.
The native import proof, original-DLL import gates, linked SafeSEH proof, and Release library build pass.
Address formatting, discovery, factory success, receive, polling, native socket setup, communication ticks, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original TAPI lifecycle and address-format coverage

This batch adds two complete bodies. The networking total is 196.
The existing three IPX hexadecimal bodies receive no additional count.
The original core formatter now supplies the genuine backend for the existing socket address formatter.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005C8730` | 52 | Initialize the original TAPI application unless its disable flag is nonzero. |
| `0x005C8770` | 51 | Shut down the initialized TAPI application and clear its handle and initialization flag. |

TAPI is the Windows telephony interface.
The begin body retains the original application-instance getter at `0x005F50C0`.
It passes the original callback target `0x005C95E0`, application name, application-handle address, and device-count address to `0x006C0FD2`.
The five-argument initialize wrapper retains its original `__stdcall` contract.
The end body calls the original one-argument shutdown wrapper at `0x006C2325` only for a nonzero application handle.
It retains the exact initialized-flag comparison with one, and ignores the native shutdown result.

The callback and dynamic TAPI wrappers remain genuine unresolved dependencies.
The source adds no callback body, substitute telephony provider, native bridge, worker, or hidden window.
The new canonical state definitions cover only the original bytes at `0x00F57599`, `0x00F5759C`, `0x00F575A0`, and `0x00F575AC`.
Their respective sizes are one, four, four, and one bytes.
The original executable places all four ranges in its virtual-only zero area.

The decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 103 bytes and every return path.
The script `.local/network/tapi-lifecycle-static.ps1` checks every instruction byte and all thirteen relocated operands.
It also checks the four original zero-storage ranges.
The current primary Debug objects pass this proof, including their four typed zero-data symbols.
The shared Debug build, both focused executables, and linked six-handler SafeSEH proof pass.
The expanded address fixture passes inside the genuine heap and thread-data lifetime.

The existing actual address fixture now calls the complete socket address formatter and its IPX hexadecimal dependencies.
It covers ports zero, one, `0x7FFE`, and `0xFFFF`, plus all-zero and all-255 IPv4 addresses.
It covers null and unsupported input, uppercase IPX digits, the original hyphen, complete output guards, and untouched bytes after the terminator.
It retains the existing save and restoration of actual adapter arrays, counts, and received-address storage.
It also saves and restores the actual thread error values, Windows last-error value, and complete x87 state.
The shared heap fixture supplies the genuine recovered heap and thread-data lifetime before this address fixture runs.
These integer and string paths require no float-entry replacement or fake formatter.

TAPI startup, TAPI shutdown, callback paths, discovery, native sockets, communication ticks, and workers remain unexecuted.
No original executable or original game DLL ran.

## Original TAPI dynamic loader

This batch adds three complete bodies. The networking total is 199.
It closes the original initialize and shutdown wrappers called by the previous TAPI lifecycle bodies.
The actual TAPI callback at `0x005C95E0` remains a genuine unresolved dependency.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x006BF2E8` | 75 | Load the original TAPI module and resolve the requested function. |
| `0x006C0FD2` | 78 | Resolve, cache, and call the five-argument initialization function. |
| `0x006C2325` | 63 | Resolve, cache, and call the one-argument shutdown function. |

The loader retains the original `TAPI32.DLL` name and native `LoadLibraryA` and `GetProcAddress` calls.
It calls `LoadLibraryA` only while the canonical module value is zero.
A failed module load stores the original `-1` sentinel and prevents subsequent loads.
The loader stores the actual `GetProcAddress` result through the caller's pointer, including a null result.
It returns zero for a resolved function and `0x80000049` for a failed module or function lookup.
It retains the original absence of locks, module release, and error translation.

Both wrappers retain their own canonical cached function values and original names `lineInitialize` and `lineShutdown`.
A failed lookup stores `-1` in that wrapper's cache and preserves the loader's error result.
A cached `-1` returns `0x80000049` without another loader call.
Successful paths call the actual resolved function with the original argument order.
The loader and wrappers retain `__stdcall` cleanup of eight, twenty, and four bytes, respectively.
The source adds no direct TAPI import, host replacement, callable placeholder, or synthetic callback.

The three canonical four-byte globals occupy original addresses `0x00F9DA04`, `0x00F9DB9C`, and `0x00F9DCA4`.
Each original range occupies the virtual-only zero area.
The source owns only these three values, without an invented shared table or adjacent storage.
The three original strings occupy `0x006FE80C`, `0x006FEF88`, and `0x006FF4A0`, with eleven, fifteen, and thirteen bytes, respectively.

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers every complete span and return path, without an omitted private fragment.
The script `.local/network/tapi-loader-static.ps1` checks all 216 code bytes, eighteen relocated operands, and 39 string bytes.
It checks all three original zero-data ranges and the typed zero-data symbols in the compiled object.
An independent instruction inventory requires a relocation at every original address operand and rejects extra address relocations.
It also reads the original PE import table to identify both native import slots.
Slot `0x006E9264` names `KERNEL32.dll:LoadLibraryA`, and slot `0x006E9260` names `KERNEL32.dll:GetProcAddress`.

The current primary Debug objects pass the complete code, data, address-relocation, and native-import proofs.
The script reads objects from `build/nr2003_recovered.dir/Debug`.
The shared Debug archive, both focused checks, original-DLL import gates, and linked six-handler SafeSEH proof pass.
The Release archive also passes.
This batch adds no runtime fixture because the requested loader paths call native TAPI modules or resolved functions.
TAPI module loads, initialization, shutdown, callbacks, hidden windows, native sockets, and workers remain unexecuted.
No original executable or original game DLL ran.

## Readable TAPI callback and complete call dispatcher

This batch translates three complete original functions into readable C++.
It does not claim new assembly recovery or instruction-byte equality.
The earlier networking count refers to mixed legacy sources, not the new readable-code goal.

| Original function | Original bytes | Readable role |
| --- | --- | --- |
| `0x005C95E0` | 97 | Handle the original six-argument TAPI callback. |
| `0x005C9650` | 1057 | Dispatch the original call states and preserve all modem setup and error paths. |
| `0x005CA1F0` | 21 | Store the original state value and clear its phase. |

The descriptive function names retain their original addresses because original internal symbol names remain unknown.
The local Windows SDK supplies the original TAPI message, call-state, and disconnect-mode names.
The callback retains its six-word `__stdcall` interface.
`LINE_CALLSTATE` forwards all original callback words to the dispatcher.
`LINE_CLOSE` retains its nonzero-state condition, error report, state transition, and terminal flag.
Other messages return without a new action.

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection supplies the branch, field, and call-order evidence.
The original dispatcher code ends at `0x005C9A70`, before three alignment bytes.
Its five-entry table at `0x005C9A74` and sixteen-byte index table at `0x005C9A88` establish the C++ switch cases.
The translated source removes the old relocated tables because C++ instruction offsets differ.

| Original branch | Original state | C++ branch and preserved action |
| --- | --- | --- |
| `0x005C968C` | 1 | `LINECALLSTATE_IDLE`: require nonzero state, store four, and set the terminal flag. |
| `0x005C96BB` | 2 | `LINECALLSTATE_OFFERING`: store the call handle, set parameters, compute the deadline, and store phase one. |
| `0x005C970F` | 4 | `LINECALLSTATE_ACCEPTED`: retain conditional report `0x41A`. |
| `0x005C974B` | 16 | `LINECALLSTATE_DIALING`: retain conditional report `0x416`. |
| `0x005C9787` | 64 | `LINECALLSTATE_BUSY`: retain report, error, state transition, and terminal flag. |
| `0x005C98DA` | 256 | `LINECALLSTATE_CONNECTED`: retain device lookup, handle replacement, setup, and original rollback order. |
| `0x005C982D` | 16384 | `LINECALLSTATE_DISCONNECTED`: retain reason reports and the nonzero-state condition. |
| `0x005C9801` | 32768 | `LINECALLSTATE_UNKNOWN`: retain the state transition and terminal flag. |

The packed modem record remains incomplete.
Small field-access helpers use `memcpy` instead of unaligned typed dereferences or an invented record layout.
Both translated functions use the actual callback-instance object's state pointer at offset eight.
The state setter writes the original four-byte fields at offsets zero and four.
The source preserves fresh state-pointer reads after callees where the original reloads that pointer.

Named offsets retain the original call handle, maximum rate, deadline, reporting flag, and communication handle.
The deadline calculation retains explicit unsigned 32-bit wraparound.
The connected branch retains a sixteen-byte report buffer and a `0x1000`-byte native device buffer.
It preserves the original clearing and size initialization before the native device lookup.
It trusts the returned `VARSTRING` offset at `0x14`, without a new bounds check or a replacement native provider.
The compiler controls stack layout and stack probes for the readable translation.

The original timeout failure performs no rollback.
A mask failure restores only timeouts.
A rate failure restores the mask and then timeouts.
A successful setup retains two separate transfer-window calls, phase three, and conditional rate reporting.
Failure retains report `0x41F`, the error call, state four, and the terminal flag.

The canonical connection-log flag at `0x00F45ED9` remains the only global state reference.
The original modem-class and rate strings remain at `0x007539E4` and `0x007539F4`.
The actual lazy-load wrappers at `0x006C1C67` and `0x006C09BA` remain genuine unresolved dependencies.
The modem timeout, mask, rate, phase, and transfer-window helpers also remain genuine unresolved dependencies.
The source adds no direct SDK substitute, synthetic callback, object, state record, handle, or worker.

All four translated implementation and data files pass MSVC Win32 compilation with warnings enabled.
The small state-setter fixture acquires an actual record through the genuine pool provider.
It saves and restores both complete canonical arrays and compares the complete record and object after each call.
It covers state zero, four, and `UINT32_MAX`, with a nonzero initial phase.
It changes no native handle, dispatch table, callback, or provider.
The standalone own-source compilation command includes `/std:c++17 /EHsc /W4 /DWIN32=1 /Isrc` and all five implementation and check files.
The shared Debug build and actual-record state check pass.
The callback and dispatcher retain static behavior evidence only.
No native callback or dispatcher fixture runs.
TAPI callbacks, modem setup, hidden windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI modem setup and rollback helpers

This batch supplies eight complete original functions as readable C++.
It closes the dispatcher's phase, timeout, communication-mask, call-rate, and transfer-window helper chain.
The native call-info wrapper retains the original lazy loader, without a direct TAPI substitute.

| Original function | Original bytes | Readable role |
| --- | --- | --- |
| `0x005CA210` | 15 | Store the original phase field at offset four. |
| `0x005CA520` | 97 | Save native communication timeouts and set the original replacement values. |
| `0x005CA590` | 28 | Restore saved communication timeouts and ignore the native result. |
| `0x005CA5B0` | 63 | Save the native communication mask and set it to zero. |
| `0x005CA5F0` | 28 | Restore the saved mask and ignore the native result. |
| `0x005CA610` | 151 | Read actual call information and select the original connection rate. |
| `0x005CAF80` | 53 | Retain the original unsigned transfer-window arithmetic. |
| `0x006C0470` | 67 | Resolve and call the actual `lineGetCallInfo` function. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers all 602 original code bytes and every return path.
These byte counts describe the original evidence, not instruction equality with the readable translation.
The functions retain their original calling conventions and actual callees.
Original internal names remain unknown, so descriptive names retain the original addresses.

The timeout setter passes the actual packed record's twenty-byte storage at `0x81` directly to `GetCommTimeouts`.
The mask setter passes the actual four-byte storage at `0x95` directly to `GetCommMask`.
Both preserve native partial writes, including writes before a failed native result.
Only a successful getter permits the corresponding setter call.
The communication handle remains the actual four-byte field at `0xA7`.
Neither helper adds validation, rollback, or error translation.

The replacement timeouts retain `MAXDWORD` for the read interval and zero for the four other fields.
The replacement mask remains zero.
Restore helpers ignore the native setter result, as the originals do.
The complete dispatcher still restores no settings after a timeout failure.
It restores only timeouts after a mask failure, and restores the mask before timeouts after a rate failure.

The call-rate reader retains a zeroed `0x1000`-byte buffer with its original total-size word.
It calls the genuine call-info wrapper with the actual handle at offset `0x9D`.
A failed call leaves the rate field unchanged and returns zero.
A successful call reads `LINECALLINFO.dwRate` at offset `0x1C`, without a buffer-growth retry.
A nonzero assumed rate takes priority over the native rate and maximum rate.
Otherwise, a nonzero maximum caps the native rate through the original unsigned comparison.

The assumed rate's canonical four-byte owner remains `0x00F575A8`.
Original initializer `0x005C86C0` identifies this backing value as the `assumedModemConnectSpeed` profile entry.
The source does not invent or run that profile initializer.
The call-info cache's canonical four-byte owner remains `0x00F9DAF8`.
Both original ranges occupy the virtual-only zero area.
The original sixteen-byte name at `0x006FEC9C` remains `lineGetCallInfo`.

The call-info wrapper retains cache-zero lookup, the cached `-1` failure sentinel, and error `0x80000049`.
It preserves the original loader error and calls only the actual resolved function.
Its two-word `__stdcall` interface remains unchanged.
The original lazy loader retains its canonical source owner.
Other unresolved TAPI parameter and device-ID wrappers remain genuine dependencies.

The transfer-window calculation performs three unsigned 32-bit divisions in the original order.
It first divides the actual task rate by the caller's divisor, then shifts the quotient left by three.
The numerator multiplication, denominator addition, shift, and final subtraction retain 32-bit wraparound.
The original divisions have no zero-divisor fallback.
The source does not use the decompiler's misleading 64-bit expression or add a substitute result.

The evidence command `.local/network/tapi-modem-evidence.ps1` checks both original zero-data ranges and the call-info name.
It reads the original PE import table for all four communication functions.
Slots `0x006E92B8`, `0x006E92BC`, `0x006E92C0`, and `0x006E92C4` identify the actual `KERNEL32.dll` setters and getters.
The source uses those real native APIs and their original two-word calling conventions.

The existing actual-record fixture now covers the phase setter and preserves every other record and object byte.
It saves and restores both complete canonical arrays, without a fake object or provider.
The transfer-window fixture saves and restores the actual task-rate globals.
Its eleven valid-domain cases cover truncation, wrapping arithmetic, unsigned inputs, and the actual task-rate override.
It does not run a native callback, communication API, TAPI loader, or zero-divisor case.

All five new implementation and data files and both focused check files pass MSVC Win32 compilation with warnings enabled.
The shared Debug build and both focused behavior checks pass.
Native modem setup, rollback, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI dispatcher APIs and handle release

This batch supplies seven complete original functions as readable C++.
It closes both remaining TAPI wrappers used by the dispatcher and the immediate handle-release helper chain.
The full teardown controller at `0x005C8FE0` remains a genuine unresolved frontier.
This batch does not claim a partial controller or a new networking model.

| Original function | Original bytes | Role |
| --- | --- | --- |
| `0x006C1C67` | 78 | Resolve and call the actual `lineSetCallParams` provider. |
| `0x006C09BA` | 81 | Resolve and call the actual `lineGetID` provider. |
| `0x006BF8DC` | 63 | Resolve and call the actual `lineDeallocateCall` provider. |
| `0x006BF5FC` | 63 | Resolve and call the actual `lineClose` provider. |
| `0x005CA070` | 53 | Close the actual communication handle and retain its original sentinel update. |
| `0x005CA130` | 43 | Deallocate the actual call and clear its stored handle even after failure. |
| `0x005CA160` | 55 | Close a nonzero line and clear its original handle and flag. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 436 original code bytes and every return path.
These counts describe source evidence, not instruction equality with the readable translation.
The four wrapper interfaces retain their original `__stdcall` argument counts of five, six, one, and one.
Their successful paths call only the actual function pointers from the canonical lazy loader.
The source adds no direct TAPI import, synthetic provider, or callback replacement.

Each wrapper retains its actual cached function word and original export name.
A zero cache calls the original loader at `0x006BF2E8`.
A failed lookup stores the original `-1` sentinel and preserves the loader's error result.
A cached failure returns `0x80000049` without another load attempt.
The original module cache and loader retain their canonical source owners.

The four new cache owners occupy original addresses `0x00F9DC48`, `0x00F9DB44`, `0x00F9DA5C`, and `0x00F9DA34`.
Each owner contains exactly four original zero-data bytes, without an invented shared API table.
The original names occupy `0x006FF2BC`, `0x006FEDF0`, `0x006FE99C`, and `0x006FE8CC`.
Their respective sizes are eighteen, ten, nineteen, and ten bytes.
The evidence command `.local/network/tapi-release-evidence.ps1` checks all four names, extents, zero-data ranges, and the original `CloseHandle` import.

Communication-handle release skips only `INVALID_HANDLE_VALUE`, not a null handle.
After any native close attempt, it stores `INVALID_HANDLE_VALUE`, including after a failed attempt.
Call release always attempts native deallocation, then clears the call-handle field at `0x9D`, including after failure.
Line release skips a zero handle without changing the byte flag at `0xA`.
After a nonzero line-close attempt, it clears the handle at `0x99` and that flag, including after failure.
All three helpers retain full 32-bit zero-or-one results, rather than an ambiguous low-byte Boolean declaration.

Original teardown controller `0x005C8FE0` supplies the immediate caller evidence for these three helpers.
Its separate call-status, asynchronous-drop, purge, reporting, and phase branches remain unrecovered, not replaced.
The source retains the incomplete packed modem record and its actual state pointer, without a fabricated complete layout.
It adds no native fixture or fake handle to reach a cleanup branch.
The small cached-failure check saves and restores the four actual cache words and the Windows last-error value.
It sets only the original `-1` failure sentinel and checks all four existing error returns.
It supplies no callable provider, loads no DLL, and runs no teardown helper.

All four implementation and data files and the cached-failure check pass MSVC Win32 compilation with warnings enabled.
The original data and native-import evidence checks pass.
The shared Debug build, cached-failure check, original-DLL import gate, and linked SafeSEH checks pass.
Native dispatcher APIs, handle release, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable complete TAPI teardown controller

This batch supplies five complete original functions as readable C++.
It closes the full teardown controller and every remaining direct status and drop dependency.
It reuses the actual communication, call, and line-release bodies, without a substitute cleanup provider.

| Original function | Original bytes | Role |
| --- | --- | --- |
| `0x005C8FE0` | 428 | Perform the complete phase-dependent teardown and preserve all original error paths. |
| `0x005CA220` | 11 | Read the actual phase field at offset four. |
| `0x005CA0B0` | 115 | Read native call status and return its original idle bit. |
| `0x006C0539` | 67 | Resolve and call the actual `lineGetCallStatus` provider. |
| `0x006BFA89` | 71 | Resolve and call the actual asynchronous `lineDrop` provider. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all 692 original code bytes and every return path.
These counts describe source evidence, not byte equality with the readable translation.
The controller includes both original success fragments and the complete failure fragment through `0x005C918B`.
The misleading decompiler signature for the status reader does not change its actual two-argument `__cdecl` interface.

The controller calls native `PurgeComm` only for a nonzero flag at offset `0xAC`.
It uses the original transmit-abort and receive-abort flags, ignores the native result, and always clears that stored flag.
This step occurs before phase selection, including for phases that later return without cleanup.
The phase getter then reads the actual record through the current object pointer.

| Actual phase | Preserved behavior |
| --- | --- |
| Zero | Close the communication handle, inspect a nonzero call, request asynchronous drop if needed, or release the call and line. |
| One | Wait for an idle call, then release the call and line. |
| Other values | Return after the initial purge-flag step. |

A phase-zero call handle of zero skips status and call deallocation but still attempts line release.
An accepted asynchronous drop includes any nonnegative original return, not only zero.
It stores phase one and returns without premature call or line release.
Phase one returns unchanged while the call is not idle.
Each status or release failure reaches the original conditional error report and state-four transition.
That failure path does not add a terminal-flag write.

Successful cleanup retains conditional report `0x41E`, state zero, and terminal-flag clearing.
Failure retains conditional report `0x41F`, the original error call, and state four.
The source preserves fresh record-pointer reads after callees where the original reloads that pointer.
It adds no new validation, retry, native handle, callback, record layout, or worker.

The idle reader retains a zeroed `0x1000`-byte buffer and its original total-size word.
It reads the actual call handle at `0x9D` and calls the genuine status wrapper.
A failed status call returns zero without changing the caller's output byte.
On success, it writes only the low bit of `LINECALLSTATUS.dwCallState` at offset `0xC` and returns one.
It does not replace that original bit operation with a whole-word state comparison or a buffer-growth retry.

The two wrappers retain cache-zero lookup, the cached `-1` sentinel, original loader errors, and error `0x80000049`.
Their actual native interfaces retain two-word and three-word `__stdcall` argument lists.
The caches occupy exactly four zero-data bytes each at `0x00F9DB04` and `0x00F9DA74`.
The original names remain at `0x006FECD4` and `0x006FE9FC`, with eighteen and nine bytes, respectively.
The evidence command `.local/network/tapi-teardown-evidence.ps1` checks both names, zero-data extents, and native `PurgeComm` slot `0x006E92A4`.

The existing actual-cache check now includes both new cached-failure paths, without a DLL load or callable replacement.
The actual-record check now covers the phase getter for zero, one, two, three, and `UINT32_MAX`.
It also checks the idle reader's cached-failure path and complete guarded output preservation.
Both checks save and restore their real cache words, full canonical arrays, and affected Windows error state.
Neither check calls the teardown controller, native TAPI, or native communication APIs.

All five implementation and data files and both updated checks pass MSVC Win32 compilation with warnings enabled.
The original data and native-import evidence checks pass.
The shared Debug checks, Release archive, original-DLL import gate, and linked SafeSEH checks pass.
Native teardown, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI phase service and asynchronous answer

This batch supplies two complete original functions as readable C++.
The networking total is 224, including the existing mixed legacy source.
It retains the original phase service and closes its genuine asynchronous-answer dependency.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8E70` | 348 | Service the original answer deadline and phase-dependent identity sends. |
| `0x006BF4E0` | 71 | Resolve and call the actual `lineAnswer` provider. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection covers all 419 original code bytes and every return path.
The separate twenty-byte switch table at `0x005C8FCC` establishes the original phase mapping, without an additional function count.
Phases zero and two return without action, phase one services the answer deadline, and phases three and four retain their identity branches.
Values outside the original switch range also return without action.
The readable C++ switch does not reuse stale instruction-offset pointers from the original executable.

Phase one retains the original signed comparison between the actual interrupt count and the stored deadline at `0xA1`.
The captured record pointer remains the same across the counter call, as in the original instructions.
A nonnegative native answer result includes asynchronous request identifiers and stores phase two.
A failed answer conditionally reports `0x41F` through the global log flag, then sets the error, state four, and terminal flag.
This error report does not use the separate record-level reporting condition.

Phase three requires a zero byte at `0xA6` and a successful actual ready call.
It copies the original seventeen-byte `Not an ID string` text and sends seventeen bytes.
Phase four retains the nonzero-`0xA6` server branch and the zero-`0xA6`, nonzero-`0xB` client branch.
Those branches copy the original twenty-one-byte server text or twenty-five-byte client text, including their terminators.
All identity writes use the original opaque record offset `0x8F2`.
The source does not invent the full modem record extent or replace these original texts with a new protocol.

All ready and send calls use the actual object's dispatch slots at `0x3C` and `0x40`.
The existing canonical interface and static offset assertions preserve their original argument contracts.
The source adds no dispatch table, callback, ready provider, native handle, or fabricated record.
It refreshes the record pointer after the actual ready call before copying, as the original does.

The answer wrapper retains its three-word `__stdcall` interface, canonical lazy loader, and original error paths.
Its cached function word occupies four original zero-data bytes at `0x00F9DA24`.
The original eleven-byte `lineAnswer` name remains at `0x006FE884`.
The identity texts remain at `0x007538E0`, `0x007538F8`, and `0x00753914`.
The evidence command `.local/network/tapi-phase-service-evidence.ps1` checks all four strings, their 74 bytes, the cache extent, and all switch targets.

The existing cached-failure check saves and restores the actual answer cache and covers only its original `-1` sentinel branch.
It loads no DLL and calls no native answer function, phase service, or virtual ready/send path.
All three implementation and data files and the updated check pass MSVC Win32 compilation with warnings enabled.
Original data and switch evidence checks pass.
The shared Debug checks, Release archive, original-DLL import gate, and linked SafeSEH checks pass.
Native answers, identity sends, TAPI services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI lifecycle service and completion poll

This batch supplies six complete original functions as readable C++.
The networking total is 230, including the existing mixed legacy source.
The service connects the recovered phase controller and teardown controller through the original state branches.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8D00` | 39 | Request shutdown without replacing an existing error state. |
| `0x005C8D30` | 96 | Release the communication handle, call, and line immediately. |
| `0x005C8DE0` | 22 | Poll the original completion subrecord at `0xA5`. |
| `0x005C8E30` | 60 | Poll active records and service their actual states. |
| `0x005C9AF0` | 10 | Read the original state word. |
| `0x005CB510` | 72 | Poll the actual native overlapped operation without a wait. |

Direct LLVM inspection covers all 299 original code bytes, including both completion-poll returns and its native error transfer.
The original decompiler files provide additional branch evidence.
The evidence command `.local/network/tapi-service-evidence.ps1` records all six span hashes and checks eleven direct targets.
It also checks both original native-import operands and their provider names.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

The shutdown request first writes one to the terminal flag at `0xC`.
State four preserves its state and phase.
Every other state becomes three through the existing setter, which clears the phase.
The immediate release ignores the original cleanup return values and skips call release only when the call handle is zero.
It conditionally reports `0x41E`, then stores state zero without clearing the terminal flag.

The service first polls every nonzero state, including states outside its dispatch branches.
It then reads the actual state again.
State one calls the existing phase service, while states three and four call the existing teardown controller.
Other states perform no additional action.
The source adds no dispatch table, callback, storage owner, or replacement native handle.

The completion subrecord retains its handle at offset two and its `OVERLAPPED` structure at offset eight.
The source does not declare a new record extent or a modem layout.
Pending byte seven must equal one before the native poll branch runs.
An internal status of `0x103` returns without record changes.
Otherwise, the original `GetOverlappedResult` call uses a zero wait argument and a local transfer count.
The original writes zero to that local count before the call.
Failure calls `GetLastError` and leaves both flag bytes unchanged.

Success clears pending byte seven and writes one to completion byte six.
A pending byte other than one skips the native call and writes completion byte six.
The original imports use `kernel32.dll`, with IAT words at `0x006E92D8` and `0x006E9278`.
MSVC object relocations identify the actual sixteen-byte and zero-byte `__stdcall` import contracts.
Static assertions retain the Win32 twenty-byte `OVERLAPPED` layout and its internal-status offset.
Both original poll adapters lead to callers that discard the error return and read actual record fields instead.

The existing state check uses the actual forty-two-slot arrays and their original acquisition function.
It covers shutdown from states zero, one, two, three, four, and `UINT32_MAX`.
It compares the complete record and object after each request, then restores the actual arrays.
The request and getter occupy a separate source file, so this check does not pull the service or native cleanup graph.
The identity-receive controller at `0x005C91B0` remains a genuine dependency frontier.

All three implementation files and the updated check pass standalone MSVC Win32 compilation with warnings enabled.
The original span, target, and native-import evidence checks pass.
The shared Debug archive, both own-source checks, and original-DLL import gates pass.
Native completion polls, cleanup, TAPI services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable complete TAPI identity receive chain

This batch supplies six complete original functions as readable C++.
The networking total is 236, including the existing mixed legacy source.
The receive controller retains the original identity exchange and its direct native-read dependencies.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9190` | 22 | Service identity reception only in state one. |
| `0x005C91B0` | 320 | Service the complete identity receive phase controller. |
| `0x005C8E00` | 40 | Read a frame into the original identity buffer. |
| `0x005C9310` | 34 | Read raw bytes through the original communication subrecord. |
| `0x005CB590` | 595 | Read and decode a communication frame with its original transport branches. |
| `0x005CB7F0` | 193 | Read raw communication bytes and retain the original failure paths. |

The controller captures the identity buffer at opaque modem offset `0x8F2` before its phase call.
Phase three reads up to `0x200` raw bytes and advances to phase four only after a nonempty successful read.
Phase four retains separate server and client branches selected by the original byte at `0xA6`.
Other phases return without action.
The separate twenty-byte switch table at `0x005C92F0` establishes all five original targets.

The server branch accepts the original client identity, sets the identity flag, and stores state two.
Its success report depends only on the global log flag.
The client branch first accepts the server identity and sets the identity flag without changing its state.
After that flag is nonzero, another server identity leaves the state unchanged.
A different decoded frame stores state two and phase one after the original conditional report.
The source preserves captured pointers and flag values across the text comparisons.

Both adapters use the original communication subrecord at modem offset `0xA5`.
The raw reader uses the actual handle at subrecord offset two and the existing `OVERLAPPED` structure at `0x424`.
It does not clear that structure before the raw read.
The framed reader calls `ClearCommError`, ignores its result, then clears the twenty-byte structure before `ReadFile`.
It appends bytes at `0x438` plus the stored count at `0x838`, with the original unsigned remaining-capacity subtraction.
The source adds no record extent, buffer owner, synthetic handle, or socket table.

The framed reader passes its actual frame object at `0x438` to the original advance and decode helpers.
Those genuine dependencies remain declarations at `0x005CC0B0` and `0x005CBF50`.
Their register object and stack cleanup contracts remain explicit through the `__fastcall` declarations with an ignored EDX argument.
The original helpers consume one and three stack arguments, respectively.
The source calls the actual state dispatch slot at offset `0xC`, without a replacement callback.

The framed reader retains both original transport branches, not only the modem branch.
Read failure stores error `0x413` for the other transport or `0x41F` for the modem, then stores state four.
The report condition reads the actual subrecord flag and the canonical global log flag.
A successful decoder writes the output size before the identity branches.
A matching client identity can return false instead of advancing the phase.
The original machine branches establish this result, despite the inaccurate decompiler return in the modem path.

The other transport also retains its unexpected-server failure branch and its separate phase setter.
Its genuine state and phase dependencies remain at `0x005CBB90`, `0x005CBBB0`, and `0x005CBBC0`.
The framed reader uses distinct original identity texts at `0x00753A08` and `0x00753A20`.
Their exact extents are twenty-one and twenty-five bytes, including terminators.
The controller reuses the existing canonical texts at `0x007538E0` and `0x007538F8`.

The evidence command `.local/network/tapi-identity-evidence.ps1` covers all 1204 original instruction bytes and their terminal boundaries.
It checks every decoded byte, direct callee, virtual-address operand, switch target, and native-import name.
It checks current Debug objects and the archive for six unique function owners and two unique identity-data owners.
It also checks canonical COFF relocations and the actual compiled identity bytes.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

All three implementation files pass standalone MSVC Win32 compilation with warnings enabled.
The shared Debug archive and both own-source check executables compile and link successfully.
The complete original-span and current-object evidence checks pass.
Runtime gates remain pending at this handoff.
No runtime fixture fabricates the unresolved modem record, frame parser, or dispatch provider.
Native reads, communication services, TAPI calls, windows, sockets, workers, and original binaries remain unexecuted.

## Readable communication frame parser and buffer advance

This batch supplies eight complete networking functions as readable C++.
The networking total is 244, including the existing mixed legacy source.
One additional generic core function supplies the actual byte search, with a separate core count.
Together, these functions close the frame and transport-helper dependencies from the identity receive chain.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005CBF00` | 80 | Discard bytes through an actual buffer pointer and retain the remaining bytes. |
| `0x005CBF50` | 330 | Decode the selected escaped frame and check its original CRC16 residue. |
| `0x005CC0B0` | 231 | Advance the input count and locate complete frames. |
| `0x005CC1A0` | 125 | Select the last complete frame from the actual input buffer. |
| `0x005F7610` | 61 | Calculate the original sixteen-bit CRC from its actual table. |
| `0x005CBB90` | 21 | Store the other transport's state and clear its phase. |
| `0x005CBBB0` | 15 | Store the other transport's phase. |
| `0x005CBBC0` | 11 | Read the other transport's phase. |
| `0x006C7500` (core) | 165 | Search bounded bytes with the original alignment and word-probe branches. |

The eight networking bodies cover 874 original instruction bytes.
The core search covers another 165 bytes, including all private branches and return fragments.
No host `memchr` replaces the original search.
The discard helper calls the existing recovered core move at `0x006C5390`.
The frame helpers retain their register-object and stack-argument contracts through the existing `__fastcall` interface.
The CRC return uses AX, because the original zero-length path leaves the upper EAX bits undefined.

The original input buffer spans `0x400` bytes from the frame pointer.
The observed fields are the used count at `0x400`, payload pointers at `0x404` and `0x408`, and ready byte at `0x40C`.
The byte counters occupy `0x40D` and `0x411`.
The source uses these packed fields without declaring a full native modem extent or a new storage owner.
The ordinary parser fixture supplies only this proven field footprint and bounded input bytes.

The advance helper adds the received count, clears readiness, and locates delimiter byte `0x7E`.
It discards leading noise, clears a delimiter-free buffer, and retains one delimiter from a delimiter-only buffer.
The boundary selector scans all complete frames and stores the last payload range.
An incomplete tail does not replace that selected range.
The decoder later discards bytes up to the closing delimiter, which remains in the buffer.

The decoder first fills the caller's output range with `0xFF`.
It uses escape byte `0x7D` and XOR value `0x20`, as the original instructions establish.
It checks the decoded bytes, including their two checksum bytes, against CRC residue `0xF0B8`.
Success copies the payload without those checksum bytes.
Invalid CRC, short frames, output-capacity failure, and a full decoded work buffer return zero and clear the output size.
The decoder consumes a selected frame even after these failures.

A trailing escape does not automatically reject an otherwise valid decoded checksum.
The original branch stops decoding that escape before the checksum check.
The source retains this behavior rather than adding a new packet rule.
The advance and decode helpers do not validate arbitrary stored pointer ranges or appended capacity.
An empty used range with a delimiter in the first buffer byte can reach the original unsafe discard calculation.
The fixture does not run invalid pointer ranges, buffer overflow, or that unsafe case.

The CRC16 table occupies 512 original read-only bytes at `0x006F8B90`.
The source retains all 256 original words, rather than generating a guessed replacement table.
The core search retains the original low-byte argument conversion, alignment reads, word probe, and first-match return.
Volatile byte and aligned word reads preserve the original candidate-word read count under optimization.
Its declaration remains in the canonical core string header.
It reads no input for a zero byte count.
It uses no native import or replacement provider.

The ordinary frame check covers fixed valid CRC vectors, escaped payload and checksum bytes, corruption, and output-capacity failure.
It also covers fragmented input, empty payload, short frames, trailing escapes, noise, repeated delimiters, and last-complete-frame selection.
It checks output guards and the actual retained-buffer and byte-counter results.
The search check covers all byte values across four alignments and bounded counts.
The existing state check also covers the three actual transport helpers with complete record comparisons and state restoration.
Neither check supplies a callback, dispatch table, native handle, worker, or communication provider.

The evidence command `.local/network/comm-frame-evidence.ps1` covers all nine decoded spans and their 1039 original instruction bytes.
It checks all direct targets, original address operands, stack cleanup, current Debug definition owners, and canonical relocations.
It also checks the actual compiled CRC table against all 512 original bytes.
Readable C++ does not claim instruction-byte equivalence with the original machine code.
Standalone MSVC Win32 compilation passes with warnings enabled.
The shared Debug archive builds successfully, and complete current-object evidence checks pass.
The optimized standalone search object retains both the original probe-word read and the conditional candidate-word reread.
The shared Debug behavior checks, original-DLL import gates, and six linked SafeSEH checks pass.
Native communication, malformed storage, and unchecked counter or pointer overflow remain unexecuted.

## Readable actual modem pool producer and event lifetime

This batch supplies three complete original networking functions as readable C++.
The networking total is 247, including the existing mixed legacy source.
The actual modem pool is separate from the forty-two-slot socket pool.
The source now owns the proven modem storage instead of assuming that the smaller socket record fits.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005CA1A0` | 67 | Acquire an available actual modem object without reserving it. |
| `0x005C8990` | 303 | Create its event and initialize the original record and dispatch fields. |
| `0x005C8AC0` | 47 | Clear occupation and release the actual event handle. |

The original allocator scans four records at `0x00F54908`, each with a `0xB02` stride.
Their full storage extent is `0x2C08` bytes, ending at `0x00F57510`.
The four common twelve-byte objects occupy 48 bytes at `0x00F57568`, ending at `0x00F57598`.
The adjacent discovery flag at `0x00F57598` is not part of that owner.
PE section evidence establishes zero startup values for both storage owners.
The relocated source retains both exact extents and the original packed stride.

The allocator selects the first record with a zero occupation byte at offset eight.
It stores that record's pointer in the corresponding object's data field, then returns the object.
It does not change occupation, state, dispatch, or any record byte.
Repeated acquisition can return the same object until the original producer marks it occupied.
All occupied records return a null object.

The constructor first compares the configuration's device word with the actual TAPI device count.
An invalid device returns zero without changing the caller's output pointer.
For a valid device, it clears that pointer before acquisition.
It calls the original `CreateEventA` contract with manual reset, false initial state, and no event name.
The event handle goes into the acquired record at `0xC1` before the failure branch.
Event failure returns zero without occupation, additional initialization, or rollback of the allocator's pointer write.

Successful creation preserves every original selected store and buffer fill.
It writes the device at `0x5D`, protocol words `0x44`, occupation, the modem subrecord selector, and the observed state flags.
The common object's tag word becomes four and its dispatch pointer selects the actual table at `0x00753928`.
The original sixty-byte configuration copy goes into offset `0x21` through forward DWORD reads and writes.
The source does not add configuration validation, clear the entire record, or initialize untouched handle fields.
It returns the acquired object only after those stores.

The outgoing frame buffer starts at `0xC5`, while its used count occupies `0x4C5`.
The initializer retains its original DWORD stores through `0x4D9`, including the bytes between that frame object and the incoming buffer.
The incoming frame buffer starts at `0x4DD`, with its used count at `0x8DD`.
Its ready byte and counters occupy `0x8E9`, `0x8EA`, and `0x8EE`.
The initializer leaves its payload pointers at `0x8E1` and `0x8E5` untouched.
Both buffers receive the original `0xFF` fill over exactly `0x400` bytes.

The incoming parser's observed field footprint ends at `0x8F2`, which is the identity buffer's original start.
That identity buffer spans `0x200` bytes through `0xAF2`.
The original sixteen-byte protocol header then occupies `0xAF2` through the record's `0xB02` end.
These boundaries come from the producer stride and the existing original field and capacity instructions.
The source keeps the record as raw bytes rather than inventing a modem class layout.

The destructor clears occupation and the line handle before the native close.
It calls `CloseHandle` even for a null event and ignores the native result, as the original does.
It then clears the stored event handle.
It does not clear the record, dispatch, common tag, call handle, or communication handle.
The existing native-handle and TAPI teardown functions remain separate parts of the original lifetime graph.

The actual dispatch table contains twenty pointer words over eighty original bytes.
Each relocated slot names its genuine original function, including the recovered shutdown, release, receive, and service functions.
Fourteen targets remain genuine forward declarations, including native setup, header operations, and send/readiness adapters.
The source supplies no substitute callback, callable stub, or fabricated transport table.
The two destructor tail adapters at `0x005C88F0` and `0x005C8980` remain outside this three-body count.

The evidence command `.local/network/tapi-pool-evidence.ps1` covers all 417 decoded original instruction bytes and their return boundaries.
It checks every original address operand, both original BSS extents, native IAT identities, and all twenty original table targets.
It also checks six unique definition owners, canonical references, BSS allocation extents, and all table relocations in each build configuration.
The event APIs retain their original `kernel32.dll` providers and sixteen-byte and four-byte `__stdcall` contracts.
Readable C++ does not claim instruction-byte equivalence with the original machine code.

The pure allocator check saves and restores all four actual records and objects.
It covers exhaustion, each available slot, unchanged record bytes, exact data-pointer writes, and repeated acquisition without implicit occupation.
It calls no constructor, dispatch entry, destructor, TAPI function, or native event API.
Standalone MSVC Win32 compilation and the complete current-object evidence checks pass.
The shared Debug and Release archives, allocator behavior check, original-DLL import gate, and six-handler SafeSEH checks pass.
Native creation, destruction, setup, communication services, windows, sockets, workers, and original binaries remain unexecuted.

## Readable modem send, readiness, and frame encoding

This batch supplies six complete original networking functions as readable C++.
The networking total is 253, including the existing mixed legacy source.
Four more genuine targets in the actual modem dispatch table now have complete bodies.
The encoder and native writer close their direct source dependencies without a substitute communication provider.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8D90` | 25 | Poll actual completion and read the current readiness byte. |
| `0x005C8DB0` | 35 | Send the original identity buffer through its communication subrecord. |
| `0x005CB390` | 346 | Encode and write a frame through the actual native event and handle. |
| `0x005CBE30` | 194 | Encode payload and checksum bytes into the original bounded frame buffer. |
| `0x005C9C40` | 13 | Return the original shared send buffer. |
| `0x005C9C50` | 13 | Return the same original receive buffer. |

Both buffer getters return the actual modem record plus `0x8F2`.
The send adapter passes that buffer and the communication subrecord at `0xA5` to the original writer interface.
The readiness method first calls the actual completion poll, then reads the current record's byte at `0xAB`.
Native completion success and pending branches produce its original boolean values zero and one.
No fixture installs a replacement dispatch table, callback, event, or native handle.

The encoder clears its stored byte count and fills the original `0x400`-byte output buffer with `0xFF`.
It uses the existing recovered CRC16 with seed `0xFFFF`, then complements the low sixteen bits.
It writes delimiter `0x7E`, escapes payload bytes `0x7E` and `0x7D`, and escapes either checksum byte when necessary.
The two checksum bytes retain their original low-byte-first order.
Success writes the closing delimiter and stores the encoded count.
Failure retains the partial output bytes and leaves the encoded count zero.

The original final-space condition reserves five bytes even when fewer checksum bytes need escaping.
The source retains this conservative condition instead of widening the original capacity.
For zero payload bytes, the original CRC returns the seed in AX.
The encoder therefore writes checksum bytes `00 00`, not a different empty-frame rule.
Stored input ranges and lengths retain their original caller contracts without new pointer validation.

The writer preserves the original identity comparisons, including the third comparison whose result does not select a branch.
Those actual text functions retain their real locale side effects.
It stores the zero-extended payload word at offset two in the original DWORD at `0x00F5A224` before encoding.
An encoder failure clears only the pending byte at subrecord offset seven.
It does not call a native API or change the completion byte on that branch.

After encoding, the writer captures the event at subrecord offset `0x1C` and clears four original overlapped words in their original order.
It preserves the separate overlapped event word at `0x18`.
It calls the actual `ResetEvent`, ignores its result, and stores the encoded byte count at `0x00F5A210`.
The actual `WriteFile` call uses the stored handle, encoded buffer, encoded count, and existing overlapped structure.
Its local transfer-count word retains the original initial payload-pointer bits before the native output write.
The source does not invent retries, synchronous waits, short-write checks, or event ownership.

A successful write stores completion one and pending zero.
Error `IO_PENDING` stores completion zero and pending one, then returns success for the asynchronous operation.
Other write errors retain completion and pending bytes while they set the original transport error and state four.
The other transport uses error `0x413`, while the modem uses `0x41F`.
The original conditional report reads the actual subrecord flag and the canonical global log flag after the state store.

The two diagnostic DWORD owners have exact four-byte zero startup extents at `0x00F5A210` and `0x00F5A224`.
The writer reuses the actual client and server texts at `0x00753A20` and `0x00753A08`.
Its separate seventeen-byte `Not an ID string` text remains at `0x00753A3C`, including its terminator.
Native IAT evidence establishes `kernel32.dll` providers for `ResetEvent`, `WriteFile`, and `GetLastError`.
Their current COFF references retain the original four-byte, twenty-byte, and zero-byte `__stdcall` argument contracts.

The existing frame check compares encoded bytes with fixed original-format vectors and then calls the real parser.
It covers empty payloads, escaped payload and checksum bytes, a large valid frame, final-space failure, and escaped-buffer exhaustion.
Guard bytes cover the full encoder buffer and its stored count.
The actual modem-pool check covers both buffer pointers and only the completion poll's non-native branches.
It covers pending zero and the original `0x103` internal-status guard with completion zero and one.
It compares complete records and restores all actual pool state.

The unchanged completion adapter at `0x005C8DE0` now occupies its own source file, without an additional body count.
This source split lets the readiness check call the genuine poll without pulling unrelated report and TAPI service objects.
The archive still contains those original service bodies and native dependencies.
Ten original modem-table targets remain genuine dependencies, including header negotiation, metadata, and native connection setup.
No native readiness completion, event reset, write, or transport failure path runs in these checks.

The evidence command `.local/network/tapi-send-evidence.ps1` covers all 626 decoded original instruction bytes and thirteen direct callee targets.
It checks original address operands, encoder stack cleanup, CRC seed and zero-length return instructions, native IAT names, and provider modules.
It also checks current Debug and Release definition owners, nineteen canonical references, four actual dispatch slots, and original data extents.
The earlier lifecycle owner proof also tracks the unchanged completion adapter's new source owner.
Standalone MSVC Win32 compilation and both primary-object proofs pass.
The shared Debug and Release archives, encoder and actual-pool checks, original-DLL import gate, and six-handler SafeSEH checks pass.
All native communication paths remain unexecuted.

## Readable modem configuration and header negotiation

This batch supplies eight complete original networking functions as readable C++.
The networking total is 261, including the existing mixed legacy source.
The two actual configuration producers and six dispatch methods form the original header negotiation chain.
Four genuine targets remain in the modem table: its two float parameters, progress predicate, and native setup method.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C8870` | 128 | Create a client and initialize its direction-dependent header. |
| `0x005C8900` | 127 | Create a server and initialize the opposite header mapping. |
| `0x005C9B00` | 19 | Read the low sixteen bits of the send-capacity DWORD. |
| `0x005C9B20` | 17 | Read and zero-extend the receive-size word. |
| `0x005C9B40` | 17 | Read the send-interval nibble. |
| `0x005C9B60` | 22 | Read the receive-interval nibble. |
| `0x005C9B80` | 40 | Export the header through four ordered DWORD copies. |
| `0x005C9BB0` | 144 | Negotiate the original interval and capacity fields from a peer header. |

Both factories call the genuine recovered constructor and return its failure value without additional writes.
Success sets the actual role byte at `0xA6`, then calls the existing packet-count helper with `0x11`.
The client writes zero to the role byte, while the server retains the successful return byte one.
Both preserve the resulting low header byte, set its high byte to `0x22`, and store `0x2222` in the next word.
The source retains the original header-write order and does not clear the rest of the record.

The client copies the record's word at `0x1D` into header offsets four and eight.
It copies the word at `0x19` into offsets six and ten.
The server uses the opposite mapping for those four fields.
Both factories store `0x200` in header offsets twelve and fourteen.
Their native constructor and event paths remain unexecuted.
No fixture installs a substitute constructor or callable table target.

The actual sixteen-byte header starts at record offset `0xAF2` and ends at the proven `0xB02` record boundary.
The send-capacity getter retains the original four-byte read at `0xAF6`, then masks its low word.
The receive-size getter retains the original two-byte read at `0xAF8`.
The interval getters use the low nibble at `0xAF3` and the high nibble of the word at `0xAF2`.
No new data owner, record class, or header extent replaces the actual modem pool.

The negotiator takes the requested interval from bits four through seven of the peer word at offset two.
It compares that value with the current interval and the minimum nibble at `0xAF5`.
A different value that meets the minimum replaces only bits eight through eleven of the local header's first word.
The other twelve bits remain unchanged.
The original unsigned lower-bound branch and masks establish this rule.

The requested capacity comes from the peer word at offset ten.
The negotiator compares it with the current low word at `0xAF6` and the maximum low word at `0xAFE`.
A different value that does not exceed the maximum replaces only the word at `0xAF6`.
The original `JA` branch establishes an unsigned upper bound, including values with bit fifteen set.
Capacity negotiation remains independent of the interval branch.
The source adds no minimum capacity, peer-length validation, clamping, or new protocol rule.

The header writer alternates each original DWORD read with its corresponding output write at offsets zero, four, eight, and twelve.
It does not stage all sixteen bytes or replace the original forward-copy behavior with an overlapping move.
The caller retains the original output-capacity contract.
The pure check covers normal export with guard bytes and a bounded overlap inside the actual complete pool allocation.
The overlap includes the next record's first word, writes zero there, and restores all pool state afterward.

The existing actual-pool check covers 315 interval and capacity combinations through the real record methods.
The cases include equality, minimum rejection, unsigned high-bit capacities, zero capacity, and maximum acceptance or rejection.
Complete record comparisons establish that only the original fields change.
Getter checks cover the original widths and masks.
The fixture calls no factory, constructor, dispatch callback, TAPI provider, native event API, or communication service.

The evidence command `.local/network/tapi-header-evidence.ps1` covers all 514 original instruction bytes and four direct factory calls.
It checks complete return boundaries, original address operands, direction-dependent word mappings, nibble bounds, unsigned capacity branches, and ordered header copies.
It also checks eight unique current archive definitions, canonical constructor and packet-count references, and six actual modem-table slots.
The existing pool proof retains the actual storage, table, and native event-provider evidence.
Standalone MSVC Win32 compilation and the primary Debug and Release object proofs pass.
The shared Debug checks, original-DLL import gates, linked SafeSEH gate, and Release archive pass.

## Readable modem metadata and native connection entry

This batch supplies four complete original networking functions as readable C++.
The networking total is 265, including the existing mixed legacy source.
All twenty original modem dispatch methods now have genuine function definitions.
Their native dependencies do not yet form a complete runnable graph.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9AA0` | 7 | Return the original sixty-valued float parameter. |
| `0x005C9AB0` | 7 | Return the original ten-valued float parameter. |
| `0x005C9AC0` | 35 | Read the original direction, state, and phase predicate. |
| `0x005C8B20` | 310 | Enter native modem setup and retain the original success and failure branches. |

The two float owners occupy original addresses `0x006F796C` and `0x006F7970`.
Their four-byte representations are `0x42700000` and `0x41200000`.
The compiler retains their readonly storage and x87 return loads.
These owners contain eight original data bytes, not additional recovered functions.

The progress predicate returns false only for nonzero direction, state one, and phase zero.
It reads the direction byte at `0xA6` before the state DWORD and phase DWORD.
Short-circuit conditions retain that read order.
The existing actual-pool fixture covers thirty-six combinations and restores the complete pool afterward.
The fixture checks both float values and compares complete records and objects after each predicate call.
It installs no provider, callback, dispatch substitute, or native handle.

The connection entry first sets state one through the actual recovered setter.
It reads a device index at `0x5D` and computes the original wrapped `0xC0` stride.
The genuine device-storage base remains an unsized external declaration at `0x00F54300`.
Its full extent remains unresolved, so this batch supplies no inferred or clipped storage array.
The original device fields at offsets zero and `0xBC` supply the line identifier and API version.

The native `lineOpen` call retains all nine original arguments and its zero-only success condition.
Success sets the line flag before the native status-message request.
A failed status-message request closes the captured line and clears the captured record's line handle and flag.
Other setup failures retain the original dependencies and do not add cleanup that the original branch omits.

The entry then retains the line-availability check, communication-handle lookup, and native communication configuration.
Client success requires the genuine dial method to return one.
A failed dial calls the genuine configuration-restore method before the common failure path.
Server success skips dialing and reports only when the actual log flag is nonzero.
Client success retains the original unconditional success report.

Failure retains the conditional report, error store, state-four transition, and terminal-byte store in that order.
The source reloads the actual record pointer at the original call boundaries.
The five communication helpers remain genuine unresolved declarations, without host replacements.
The dynamic `lineOpen` and `lineSetStatusMessages` wrappers also remain genuine unresolved dependencies.
Their original caches, function-name bytes, and stack cleanup establish their native identities and argument counts.

The local exports are `.local/network/tapi-frontier`.
The evidence command is `.local/network/tapi-frontier/check.ps1` with `-ObjectRoot` for the selected build configuration.
It covers all 359 raw instruction bytes, thirteen direct calls, complete return boundaries, and original address operands.
It also checks four actual table slots, current unique archive owners, canonical references, and both readonly float representations.
The native connection entry receives no fixture call.
The current primary Debug and Release object proofs pass.
The shared Debug checks, original-DLL import gates, six linked SafeSEH entries, and Release archive pass.
Original binaries, TAPI calls, modem setup, sockets, windows, and workers remain unexecuted.

## Readable native modem setup dependencies

This batch supplies six complete original functions as readable C++ with small native stack-probe entries.
The networking total is 271, including the existing mixed legacy source.
The native graph still has unresolved device storage and TAPI wrappers.
No replacement provider or device array makes this graph appear runnable.

| Original function | Original code bytes | Role |
| --- | --- | --- |
| `0x005C9C60` | 125 | Request the actual communication handle through `lineGetID`. |
| `0x005C9CE0` | 104 | Read address availability through `lineGetAddressStatus`. |
| `0x005C9D50` | 356 | Save and change the actual native communication configuration. |
| `0x005C9EC0` | 148 | Restore the original saved configuration fields. |
| `0x005C8C60` | 146 | Create the actual outgoing call through `lineMakeCall`. |
| `0x005C9F60` | 266 | Change the original DCB fields and retain partial writes on failure. |

The five native entries call the actual recovered stack probe at `0x006C5AF0`.
Their original allocation sizes are `0x1000`, `0x1000`, `0x100C`, `0x1004`, and `0x1000`.
The configuration and dial entries retain eight-byte stack alignment.
Private C++ bodies supply their readable control flow and add no recovered-function count.
No host stack probe, heap buffer, substitute TAPI provider, or native-path fixture replaces these entries.

The handle request uses the original fifteen-byte communication-class owner at `0x007539F8`.
Its bytes are `comm/datamodem` plus the terminating zero.
Success reads the returned VARSTRING offset, then stores the DWORD handle at record offset `0xA7`.
The address helper returns false only for a successful request with mask `0x02` set at result offset `0x1C`.
Native errors return true without an additional record change.

The configuration helper requires native success and provider subtype six.
It saves all seven DCB DWORDs and the provider DWORD before the actual DCB updater.
The provider DWORD uses the returned provider offset plus `0x20`.
The original flag mapping and separate writes remain unchanged.
Both configuration paths pass the size returned by `GetCommConfig` to `SetCommConfig`.

Failed `SetCommConfig` rejects setup only when the genuine Windows-version helper returns less than three.
Accepted setup stores the original stop-bit and parity predicates at record offsets `0x11` and `0x15`.
Restore copies the seven saved DCB DWORDs and writes the saved provider DWORD at fixed buffer offset `0x50`.
This fixed restore offset differs from the variable configuration offset in the original instructions.
The source retains this difference without a corrective interpretation.

The dial helper retains the original 4096-byte call-parameter buffer and eight DWORD writes.
It passes the actual line handle, call-handle output, destination bytes, zero country code, and parameter pointer.
A nonnegative native return produces success one.
The helper does not wait for asynchronous completion or add a new cleanup branch.

The DCB updater always stores byte size eight before baud validation.
Nine accepted input rates all select the original output rate `0x9600`.
Flow, parity, and stop-bit validation retain their original masks, mappings, and preceding partial stores.
The pure fixture covers 1,980 combinations, three initial flag patterns, complete guarded records, and unchanged input bytes.
It calls only the genuine DCB updater with ordinary independent buffers.
It supplies no native handle, record pool, callback, or provider.

The private exports are `.local/network/tapi-setup` and the existing `.local/network/tapi-frontier`.
The evidence command is `.local/network/tapi-setup/check.ps1` with `-ObjectRoot` for the selected build configuration.
It covers all 1,145 original instruction bytes, ten direct calls, complete return boundaries, and original address operands.
It checks the actual TAPI wrapper caches, function-name bytes, and native stack cleanup.
It also checks the original `KERNEL32.dll` import identities, current canonical references, five probe entries, and the readonly class owner.
The current primary Debug and Release builds and static object proofs pass.
The shared Debug checks pass after the original-DLL import gates.
Original binaries and all five native setup paths remain unexecuted.

## Readable TAPI connection and dialing wrappers

This batch closes four actual dynamic dependencies of the native modem setup chain.
The networking total is 275, including the existing mixed legacy source.
Device storage and its startup producer remain unresolved.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x006C1321` | 90 | Resolve and call the original nine-argument `lineOpen` provider. |
| `0x006C1FE1` | 71 | Resolve and call the original three-argument `lineSetStatusMessages` provider. |
| `0x006BFFD4` | 71 | Resolve and call the original three-argument `lineGetAddressStatus` provider. |
| `0x006C10C8` | 78 | Resolve and call the original five-argument `lineMakeCall` provider. |

All four bodies use the canonical loader at `0x006BF2E8`.
A zero cache requests the original export name.
A lookup failure stores the original minus-one sentinel and returns the loader error unchanged.
A cached sentinel returns `0x80000049`, without a loader or provider call.
A valid cache receives every original argument through its actual `__stdcall` interface.
The source adds no direct TAPI import or substitute provider.

The actual four cache words start at `0x00F9DBC8`, `0x00F9DC78`, `0x00F9DAB8`, and `0x00F9DBA8`.
Each cache owns four original zero bytes.
The exact export names start at `0x006FF05C`, `0x006FF3C0`, `0x006FEB38`, and `0x006FEFC0`.
Their complete null-terminated extents total 65 readonly bytes.
The source owns these data values once and reuses the existing setup declarations.

The existing cached-failure check covers all four new sentinel branches.
It saves and restores the actual cache values and leaves the native last error unchanged.
It supplies no callable address, native handle, device record, or replacement provider.
It loads no module and runs no native TAPI function.

The evidence command is `.local/network/tapi-setup-apis/check.ps1`.
It checks all 310 raw instruction bytes, four actual loader calls, every original address operand, and all eight complete data owners.
It also checks original and compiled argument cleanup, unique archive ownership, canonical dependency references, and readonly name bytes.
The local and primary Debug and Release objects pass these static checks.
Release retains the real provider arguments through a tail jump and preserves cleanup on both failure branches.
The shared Debug checks and original-DLL import gates pass, including all four restored sentinel-cache cases.
Native TAPI calls, modem setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI device enumeration and capabilities

This batch adds thirteen actual bodies and 1,656 original instruction bytes.
The networking total is 288, including the existing mixed legacy source.
The source now connects the native capability producer to enumeration and the existing modem setup chain.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C87D0` | 116 | Enumerate hardware devices and retain only accepted capability records. |
| `0x005C8850` | 23 | Reset the accepted count and readiness flag unless TAPI is disabled. |
| `0x005CA230` | 20 | Read the accepted count and apply the original disabled mask. |
| `0x005CA250` | 49 | Copy sixteen words from the selected device name. |
| `0x005CA290` | 49 | Copy thirty words from the selected device configuration. |
| `0x005C9340` | 672 | Negotiate the version, inspect capabilities, open the communication handle, and build the actual configuration. |
| `0x005CA2D0` | 174 | Write the supported rates and original default rates. |
| `0x005CA380` | 94 | Write the supported and selected flow-control values. |
| `0x005CA3E0` | 144 | Write the supported and selected parity values. |
| `0x005CA470` | 100 | Write the supported and selected stop-bit values. |
| `0x005CA4E0` | 56 | Write the original provider flags and clear the last configuration word. |
| `0x006C127F` | 81 | Resolve and call the actual six-argument `lineNegotiateAPIVersion` provider. |
| `0x006C0694` | 78 | Resolve and call the actual five-argument `lineGetDevCaps` provider. |

The hardware count comes from the original TAPI initializer.
The producer uses a `0xC0` stride and increments the accepted count only after a return value of one.
It reloads the hardware count after each native query.
It retains the original zero first-slot register and reloads the accepted count only between iterations.
After enumeration, it clears the four real modem occupation bytes and sets the readiness byte.

The producer contains no capacity check.
The complete device-storage extent at `0x00F54300` remains unresolved, so the source retains its genuine unsized external declaration.
The nearby operand `0x00F54900` belongs to a float initializer, not an array boundary or device constructor.
The source defines no inferred eight-record array, replacement allocation, or substitute provider.

The query keeps the original aligned `0x307C` stack probe.
A small native entry supplies the readable C++ body with the actual scratch regions.
The three native buffers each occupy `0x1000` bytes.
The local DCB, extension identifier, and name remain partially uninitialized until their original providers write them.
The extension identifier starts at frame offset `0x2C`, before the name at `0x3C`.
The result, native line output, and saved communication handle retain frame offsets `0x04`, `0x08`, and `0x0C`.
The query writes the device identifier before negotiation and preserves all exact-zero TAPI success checks.

The query requires the original capability bits at offsets `0x34`, `0x3C`, and `0xEC`.
It reads the actual string-format word at capability offset `0x28`.
It uses the genuine line-open, device-ID, line-close, Windows-version, and parameter-builder functions.
It accepts provider subtype six or Windows version three or later before it requests the native DCB.
The name copy accepts string format one, limits the original length to 63, and preserves the forward copy order.
It closes the native communication handle and line on their original branches.
The source adds no bounds checks or initialization that changes the original native contract.

The five builders write the actual thirty-word configuration at device offset `0x44`.
They retain unused words, partial lists, defaults, unknown-selection zeros, and the original provider-bit mapping.
The rate builder still writes 38,400 as its first rate even when the reported maximum is smaller.
The parity and stop-bit builders preserve their original selected-value mappings.
The flow-control and flag builders receive the provider subrecord at native property offset `0x3C`.
Ordered volatile output accesses preserve the observed read and write sequence.

The new readiness byte starts at `0x00F57598`, and the accepted-count word starts at `0x00F575A4`.
The two actual cache words start at `0x00F9DBC0` and `0x00F9DB18`.
The full export names start at `0x006FF02C` and `0x006FED30`.
The distinct class text at `0x007539D4` contains `comm/datamodem` and its terminating zero.
These seven complete owners total 67 bytes and have one definition each.

The parameter check supplies ordinary independent scratch buffers and one guarded thirty-word configuration.
It covers rate boundaries, untouched list slots, all selected parity and stop-bit bytes, and provider-flag combinations.
The existing cached-failure check also covers both new wrapper sentinels and restores the real cache words.
Neither check supplies a callable replacement provider, native handle, device pool, or fake native record.

The private complete exports are in `.local/network/tapi-devices`.
The evidence command is `.local/network/tapi-devices/check.ps1` with `-ObjectRoot` for the selected configuration.
It checks complete raw instruction spans, seventeen direct calls, original address operands, typed current owners, and all 67 data bytes.
It also checks genuine dependencies, original and current native cleanup, SDK import identities, the stack probe, and the unresolved storage declaration.
The primary Debug and Release archive builds and current-object evidence commands pass.
The shared Debug checks pass after the original-DLL import gate, including the parameter fixture and both new cached-failure branches.
Native TAPI calls, hardware setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable TAPI static timing, record, and profile startup

This batch adds nine actual bodies and 258 original instruction bytes.
The networking total is 297, including the existing mixed legacy source.
Five pure tail-jump entries add 25 bytes of glue but receive no recovered-body count.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C8590` | 19 | Divide the actual phase numerator by its denominator and store the float result. |
| `0x005C85C0` | 19 | Store the reciprocal of the phase scale. |
| `0x005C85F0` | 19 | Divide the actual frame numerator by its denominator and store the float result. |
| `0x005C8620` | 19 | Store the reciprocal of the frame scale. |
| `0x005C8650` | 83 | Initialize the two actual buffers and selected fields in all four modem records. |
| `0x005C86C0` | 67 | Construct the actual assumed-rate profile and set its destination, defaults, and table. |
| `0x005C86B0` | 10 | Initialize the profile and return its exit-registration result. |
| `0x005C8710` | 12 | Register the actual profile destructor and return the original registration result. |
| `0x005C8720` | 10 | Destroy the actual native profile through its existing RTS boundary. |

The five uncounted tail-jump entries start at `0x005C8580`, `0x005C85B0`, `0x005C85E0`, `0x005C8610`, and `0x005C8640`.
Each entry calls its genuine initializer through readable C++ glue.
The four small arithmetic kernels retain their actual x87 load, divide, and float-store operations.
They do not use host division, replacement constants, or SSE arithmetic.

The phase numerator at `0x006E97D4` has bits `0x48FFFFE0`, and its denominator at `0x006F7964` has bits `0x43960000`.
The frame numerator at `0x006E97DC` has bits `0x43FF8000`, and its denominator at `0x006F7968` has bits `0x40490FDB`.
Both reciprocals reuse the existing canonical one at `0x006E97D8`.
The four mutable results start at `0x00F57514`, `0x00F542F8`, `0x00F57510`, and `0x00F54900`.
The last result is a separate float, not evidence for the unresolved device-storage extent.

The record initializer reuses the proven four-record modem pool at `0x00F54908`.
It first clears the word at `0x4C5`, then fills the `0x400` bytes at `0xC5` with minus-one words.
It clears the word at `0x8DD` and the byte at `0x8E9` before it fills the second buffer at `0x4DD`.
It then clears the word at `0x8EE` before the word at `0x8EA`.
Ordered volatile accesses retain those original widths and the partial untouched record contents.
The source adds no substitute record pool or native field initialization.

The actual assumed-rate profile starts at `0x00F57538` and owns 46 original zero bytes.
The existing packed `SeriesIntegerProfile` supplies its complete base and three derived fields.
The initializer retains the original constructor arguments and writes the actual rate destination at offset `0x22`.
It writes the captured default and current values at offsets `0x26` and `0x2A` before it replaces the table pointer.
It reuses the existing complete thirteen-slot integer table at `0x006EC710`.

The constructor at `0x005CFD02` remains a genuine typed unresolved import boundary.
The original import names the six-argument native `ProfileValue` constructor in `rts.dll`.
The source does not redirect that boundary to a different constructor or count a new constructor body.
The destructor reuses `SeriesProfileValue::destroy_005CFCD2`, and exit registration reuses the actual CRT function at `0x006C4F40`.

The complete description at `0x0075397C` occupies 34 bytes, including its terminating zero.
The key at `0x007539A0` occupies 25 bytes, and the section at `0x007539BC` occupies 15 bytes.
The twelve new full data owners total 152 bytes.
Four constants are readonly, four result floats and the profile are writable, and the three texts are readonly.

The focused check snapshots and restores the real modem pool and all four timing results.
It inspects every byte after the initializer, including untouched fields and buffer endpoints.
It saves and restores all 108 x87 state bytes and compares the timing results with four literal bit patterns.
It supplies no native profile, callable replacement provider, window, handle, or device-storage model.
Native profile construction and exit registration remain unexecuted.

The private complete exports are in `.local/network/tapi-static-startup`.
The evidence command is `.local/network/tapi-static-startup/check.ps1` with `-ObjectRoot` for the selected configuration.
It checks all 283 original code and glue bytes, three direct calls, current typed owners, and all 152 data bytes.
It also checks the exact 76 x87 opcode bytes, twelve actual operand relocations, the native constructor identity, and all thirteen canonical profile-table targets.
Debug uses its existing compiler-generated initializer, with thirteen exact table-store addends and full 52-byte storage.
Release uses thirteen direct data relocations to the same actual targets.
The primary Debug and Release archive builds and complete current-object proofs pass.
The shared Debug checks pass after the original-DLL import gate, including the restored pool and x87-state fixture.
Native TAPI calls, profile construction, hardware setup, windows, sockets, workers, and original binaries remain unexecuted.

## Readable native discovery ticks and address decoding

This batch adds six actual bodies and 1,851 original instruction bytes.
The networking total is 303, including the existing mixed legacy source.
Both previously unresolved discovery ticks now have actual function definitions.
Native discovery startup and hardware behavior remain incomplete.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CCB40` | 910 | Send queued replies, broadcast server data, and process native ping requests. |
| `0x005CCED0` | 806 | Receive native datagrams and preserve all four discovery packet branches. |
| `0x005CC7B0` | 6 | Return the original enabled byte without Boolean normalization. |
| `0x005CC7C0` | 7 | Return the actual mutable interval through the x87 register. |
| `0x005CC7E0` | 6 | Return the original signed socket count. |
| `0x005C6C20` | 116 | Decode an IPv4 or IPX address through two separate output pointers. |

The send tick retains both enabled checks and the native request-queue discard branch.
Its eight-entry reply queue uses the original packed 27-byte records.
It retains the seven-byte ping reply and the actual server-payload length.
A successful server reply adds the current shared payload length after the native send returns.
The queued server branch reads its send length once before the original greater-than-one condition.

After the replies, the tick clears their count and applies the original signed 256-byte threshold.
Its countdown decreases with DWORD wraparound.
The broadcast path preserves the target flag, both address families, and the original broadcast-disable byte.
It retains the actual task-rate call, x87 integer load, interval call, multiply, and native float-to-integer conversion.
The other path reads actual 34-byte queue records and retains the original source-address matching and seven-byte ping layout.

The receive tick retains nonblocking native polling, the 256-byte receive capacity, and the signed positive-result condition.
The dispatch reads the original DWORD and masks its low byte.
The complete original five-target table and 36-byte index table establish `P`, `S`, `p`, `s`, and default branches.
Both request branches retain the signed eight-entry limit and their different count-store positions.
The source adds no negative-count guard, payload clamp, or replacement network provider.

Ping reception retains the 10-bit timestamp difference and original intermediate float rounding.
A small x87 section performs the integer load, float store, integer rate load, reverse divide, and final float store.
The resulting actual queue item occupies 22 bytes.
Server reception retains two separate decoded addresses, the payload length, and the native queue-capacity condition.
Its three native writes retain their original counts: 32 address bytes, four length bytes, and the payload bytes.

The decoder at `0x005C6C20` differs from the existing decoder at `0x005C84B0`.
It has separate address and port output pointers and no null-input guard.
IPv4 writes only the type and four address bytes, so the remaining six address bytes retain their previous contents.
IPX writes all fourteen address bytes.
An unsupported address family writes neither output.
The source retains the original native conversion calls and the observed read and write order.

The twenty new data owners contain 1,024 original bytes.
Nineteen owners contain original zero data, and the writable interval at `0x00753B54` starts with bits `0x40800000`.
The two socket producers at `0x005CC7F0` and `0x005CC870` prove the complete eight-record, twenty-byte socket table.
The receive tick proves the complete eight-record reply queue and its 27-byte stride.
The actual queue initializer at RTS address `0x10012BF0` writes exactly five DWORD fields.
The producer at `0x005CC630` supplies the three actual descriptors and queue item widths of 34, 22, and one byte.

The source defines the actual descriptors, buffers, flags, counters, and native addresses once.
It supplies no replacement queue implementation or fabricated initialized queue state.
The unresolved TAPI device-storage declaration remains unsized and unchanged.
The nearby timing float supplies no device-storage bound.

The focused metadata check uses ordinary guarded buffers and the three real getter owners.
It covers raw enabled bytes, a negative socket count, the interval, both address families, and an unsupported family.
It retains the unused IPv4 output bytes and guard bytes.
It restores all changed owners, the native last error, and the complete x87 state.
It runs no tick, native queue, discovery startup, callback, socket, or hardware operation.

The private exports and evidence command are in `.local/network/discovery-ticks`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 1,851 raw instruction bytes, 53 direct calls, complete return boundaries, and every original address operand.
It also checks all twenty complete current owners, original table mappings, real provider identities, canonical dependencies, and x87 operations.
The three supporting producer exports and native descriptor proof receive no additional recovered-body count.
The current primary Debug and Release object and archive proofs pass.
The shared Debug recovery and pixel checks pass after both original-DLL import gates and the six-handler SafeSEH gate.
These checks include the metadata fixture and its restored real getter owners.
Discovery ticks, native queues, hardware operations, and original binaries remain unexecuted.

## Readable discovery startup, socket producers, and cleanup

This batch adds seven actual bodies and 908 original instruction bytes.
The networking total is 310, including the existing mixed legacy source.
The three startup producers previously supplied evidence only and received no earlier recovered-body count.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC630` | 340 | Apply native startup guards, build both broadcast addresses, and initialize the three actual queues. |
| `0x005CC7F0` | 125 | Fill an available IPv4 record and create its actual native socket. |
| `0x005CC870` | 138 | Fill an available IPX record and create its actual native socket. |
| `0x005CC940` | 213 | Create, configure, and bind the native socket, with the original failure cleanup. |
| `0x005CC900` | 63 | Close actual sockets in reverse order and reset the count. |
| `0x005CC790` | 22 | Close enabled discovery and clear its original enabled byte. |
| `0x005C6B20` | 7 | Return the original service port plus one through its low-word contract. |

Startup calls the genuine configuration producer only when its actual readiness byte is zero.
It retains the original combined disable condition and both real network-availability calls.
Success builds the original IPv4 and IPX broadcast addresses through the actual parser and native byte-order functions.
It resets both counts before the first native queue initializer.
It then clears the full 256-byte payload, resets its size and countdown, and sets the enabled byte.

The three actual backing buffers occupy 1,088 bytes, 704 bytes, and 3,072 bytes.
The original initializer passes 32 items of 34 bytes, 32 items of 22 bytes, and 3,072 one-byte items.
The source reuses the existing complete twenty-byte queue descriptors.
It calls the genuine native queue initializer and supplies no replacement ring implementation.
No fixture initializes or services these queues.

Both socket producers retain their original signed eight-record limit.
They set the selected handle to minus one before they write its native address.
The IPv4 producer clears all sixteen address bytes.
The IPX producer clears only fourteen bytes, so the final two bytes remain unchanged.
Its network and node copies retain the original forward read and write order.
Both producers increment the current shared count only after the real socket creator returns nonzero.

The native creator selects protocol 17 for IPv4 and protocol 1,000 for every other family.
IPX skips the first socket option; other families retain the original `0x10` option.
The creator retains the sixteen-byte bind, native nonblocking request, and final `0x20` option.
The last option succeeds for every result other than minus one, as in the original branch.
Failures close the current stored handle and restore its minus-one sentinel.
The source adds no extra native error report, rollback, callback, or substitute handle.

Cleanup computes the original wrapped count minus one and retains its signed negative branch.
The active branch walks the real table backward, skips minus-one handles, and ignores native close results.
It resets the count after the loop.
The end function clears the enabled byte only after the actual cleanup call.
The derived port wraps `0xFFFF` to zero.
The original UI caller explicitly masks that result to sixteen bits before it formats the value.

Eight new complete data owners total 4,901 bytes.
They contain the three backing buffers, the ten-byte IPX broadcast value, two complete texts, and the original readiness and IPv4 fields.
The node text at `0x00753CE8` occupies thirteen bytes, including its terminating zero.
The network text at `0x00753CF8` occupies nine bytes.
All new mutable owners contain the original zero data before startup.

Configuration at `0x005CCA20` remains a genuine typed unresolved dependency.
Its supporting export receives no recovered-body count and supplies no replacement configuration.
The TAPI device-storage declaration remains unsized and unchanged.

The focused guard check covers empty and negative-count cleanup without a native close.
It also covers the zero-count end paths and sixteen combinations of the three actual service-port owners.
It restores every changed owner and compares the real socket table with its saved bytes.
It supplies no fake handle, queue, callback, configuration producer, or network provider.

The complete exports and evidence command are in `.local/network/discovery-startup`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 908 raw instruction bytes, thirty direct calls, complete return boundaries, and all original address operands.
It also checks eight full data owners, unique current archive owners, canonical dependencies, native import identities, and original socket options.
Native startup, socket creation, queue initialization, hardware operations, and original binaries remain unexecuted.
The current primary Debug and Release object and archive proofs pass.
The shared Debug recovery and pixel checks pass after their original-DLL import checks and all six linked SafeSEH entries.
The guard fixture runs no native close, queue initialization, or socket creation.

## Readable discovery configuration and native port-profile lifetime

This batch adds six actual bodies and 433 original instruction bytes.
The networking total is 316, including the existing mixed legacy source.
Discovery startup now calls the actual configuration body instead of an unresolved declaration.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CCA20` | 274 | Select the target port and address, retain native fallback, and apply the original timing rules. |
| `0x005C8120` | 60 | Read the first native hostname result and retain all three null checks. |
| `0x005CC4B0` | 10 | Initialize the port profile and return its actual exit-registration result. |
| `0x005CC4C0` | 67 | Construct the actual native integer profile and retain its destination, defaults, and complete table. |
| `0x005CC510` | 12 | Register the actual profile destructor. |
| `0x005CC520` | 10 | Destroy the actual native profile through the existing RTS boundary. |

Configuration first writes the derived service port.
Only a signed override from one through 65,535 replaces that word.
It captures the first target-text byte before it clears the actual target address word.
An empty target leaves the native address structure unchanged.
A nonempty target uses the existing numeric parser before the original hostname fallback.
Success retains the original address clear, family store, and native port and address conversions.

The hostname fallback retains the native result, address-list pointer, and first-address null checks.
It copies four native address bytes, calls the canonical byte-order function, and returns one.
Failure writes zero and returns zero.
The source adds no new family check, address-length check, resolver, or provider.

The configuration suffix retains 108 exact instruction bytes before the original return.
Thirteen operand relocations identify the actual float inputs, outputs, readiness byte, and canonical constants.
The original x87 comparisons, status masks, raw DWORD copies, branch bytes, and store order remain unchanged.
The compiler supplies the surrounding C++ function entry and return.

The send interval uses four only when its input compares less than four.
The request interval uses ten only when its input compares greater than zero and less than ten.
Both rules retain unordered comparisons and original NaN representations.
They do not use host floating-point comparisons or normalize the input bits.
The readiness store retains its original position between the request comparison and status read.

The eleven new complete data owners total 262 bytes.
The target text at `0x00F5BB58` owns 128 bytes, as the original string-profile producer establishes.
The port profile at `0x00F5A384` owns the complete existing 46-byte `SeriesIntegerProfile` layout.
The source reuses the actual thirteen-slot table at `0x006EC710` without a substitute or shortened table.
The three complete profile texts occupy 31, twenty, and fifteen bytes, including their terminating zeros.
The actual timing inputs, outputs, port fields, and four-valued minimum retain their original representations.

The native profile initializer reuses the existing `ProfileValue` constructor boundary at `0x005CFD02`.
It retains constructor arguments two and two, then captures the actual port override.
It writes the destination, default, and current value before it replaces the table pointer.
The destructor and registration functions reuse the actual RTS destructor and CRT exit-registration boundaries.
Their native bodies receive no additional count in this batch.

The original string and float profile producers supply supporting evidence only.
They establish the complete input extents and destinations without additional recovered-body counts.
The source defines no inferred string or float profile table.
The TAPI device-storage declaration remains unsized and unchanged.

The focused check calls configuration only with an empty actual target.
Eleven timing cases cover signed zeros, a subnormal, finite limits, infinities, and both quiet and signaling NaNs.
Five port cases cover the original signed range and fallback.
The check compares literal result bits and retains the native address structure.
It returns a Boolean result with precise diagnostics instead of an assertion dialog.
It restores every changed owner, the complete x87 state, and the native last error before it returns.

The complete exports and evidence command are in `.local/network/discovery-configuration`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 433 raw instruction bytes against the original image and Ghidra instruction boundaries.
It also checks ten direct calls, two original tails, full current calling signatures, and actual stack cleanup.
The data proof covers all eleven complete owners, canonical native dependencies, and the exact x87 suffix and operand owners.
Native profile construction, hostname resolution, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable discovery timing-profile startup and lifetime

This batch adds eight actual bodies and 204 original instruction bytes.
The networking total is 324, including the existing mixed legacy source.
The two complete lifetime chains now supply the original profiles for the configuration body's timing inputs.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC530` | 10 | Initialize the send-frequency profile and return its exit-registration result. |
| `0x005CC540` | 70 | Construct the actual send-frequency profile and preserve its raw default bits. |
| `0x005CC590` | 12 | Register the actual send-profile destructor. |
| `0x005CC5A0` | 10 | Destroy the actual send-frequency profile. |
| `0x005CC5B0` | 10 | Initialize the request-frequency profile and return its exit-registration result. |
| `0x005CC5C0` | 70 | Construct the actual request-frequency profile and preserve its raw default bits. |
| `0x005CC610` | 12 | Register the actual request-profile destructor. |
| `0x005CC620` | 10 | Destroy the actual request-frequency profile. |

Both initializers reuse the existing native `ProfileValue` constructor boundary at `0x005CFD02`.
They retain file zero, their original description and key, the original section, and both save arguments of two.
Each initializer captures the actual input word after the native constructor returns.
It then writes the destination, default word, current word, and canonical table pointer in that order.
The source uses raw DWORD copies rather than float assignments for the two value words.
These copies retain all input representations without an extra floating-point load or NaN conversion.

The send profile retains the actual input at `0x00753B5C`, whose initial representation is `0x40800000`.
The request profile retains the actual input at `0x00F5BB50`, whose initial representation is zero.
Both input owners already exist and receive no new data count.
The two native profile owners occupy `0x00F5A22C` and `0x00F5A3B4`.
Each complete owner occupies 46 bytes, including the final current-value word.

The source reuses the existing `PhysicsFloatProfile` layout and all thirteen canonical targets at `0x006ED6E8`.
It does not define a replacement profile class, shortened table, or substitute callback.
Raw aligned storage retains the original zero bytes without an automatic C++ global constructor.
Only the actual recovered startup entries construct these native instances.
The compiler supplies no additional host initializer for either storage owner.

Each registration function passes the corresponding actual destructor to the existing CRT exit-registration function.
Each startup function returns that original registration result.
Both destructors call the existing native RTS destructor boundary on the correct instance.
The native constructor, destructor, and CRT boundaries receive no additional recovered-body count here.

The eight new complete data owners total 220 bytes.
The two profile owners supply 92 zero bytes, and six complete texts supply 128 bytes.
The send description, key, and section occupy thirty, sixteen, and fifteen bytes.
The request description, key, and section occupy twenty-eight, twenty-four, and fifteen bytes.
These text extents include their terminating zeros.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The complete exports and evidence command are in `.local/network/discovery-timing-profiles`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 204 raw instruction bytes against the original image and every Ghidra instruction boundary.
It also checks six original calls, four original tails, full current calling signatures, actual stack cleanup, and unique archive ownership.
The data proof covers every complete owner and all thirteen original and current float-table targets.
It also checks that neither the raw storage nor its lifetime functions introduce an automatic host profile constructor.
The final shared Debug and Release builds pass this complete static proof.
Native profile construction, registration, destruction, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable discovery target-profile startup and lifetime

This batch adds thirteen actual bodies and 489 original instruction bytes.
The networking total is 337, including the existing mixed legacy source.
The complete native string profile now supplies the configuration body's 128-byte target input.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005CC420` | 10 | Initialize the target profile and return its exit-registration result. |
| `0x005CC430` | 95 | Construct the actual target profile and copy both complete 128-byte values. |
| `0x005CC490` | 12 | Register the actual target-profile destructor. |
| `0x005CC4A0` | 10 | Destroy the actual target profile. |
| `0x00422E30` | 89 | Initialize the base profile, destination, default value, and current value. |
| `0x00422E90` | 22 | Copy the complete destination into the default value. |
| `0x00422EB0` | 147 | Trim whitespace, retain at most 127 characters, and optionally copy the parsed value. |
| `0x00422F50` | 22 | Restore the complete default value. |
| `0x00422F70` | 27 | Compare the destination and default value across the full 128-byte limit. |
| `0x00422F90` | 6 | Return the actual destination pointer. |
| `0x00422FA0` | 6 | Return the actual default-value pointer. |
| `0x00422FB0` | 9 | Return the actual current-value pointer. |
| `0x00423020` | 34 | Destroy the native base and conditionally free the instance. |

The producer proves the complete 294-byte instance at `0x00F5A5E8`.
The native base occupies 34 bytes, and the destination pointer occupies four bytes.
The default buffer starts at offset `0x26`, and the current buffer starts at offset `0xA6`.
Both buffers occupy 128 bytes.
The source defines this full layout instead of the existing, smaller 32-byte string profile.
The trivial aggregate retains the original zero bytes without an automatic host profile constructor.

The startup initializer uses the actual native constructor at `0x005CFD02`.
It retains file zero, both save arguments of two, and the original description, key, and section.
It writes the actual destination pointer and canonical table pointer before both bounded copies.
The existing target owner at `0x00F5BB58` remains unchanged and receives no new data count.
The lifecycle entries retain the actual destructor and CRT exit-registration boundaries.

The value method retains the original signed-character whitespace classification.
It forces byte 127 to zero after the bounded copy.
It does not change the parsed value unless the parsed argument is true.
A null input still permits a parsed copy from the existing destination.
The three string methods ignore their output buffers and capacities and return the original internal pointers.
The initializer and default methods retain full bounded copies without an additional forced terminator.

The five complete data owners total 407 bytes.
The instance supplies 294 zero bytes, and the complete thirteen-slot table supplies 52 bytes.
The description, key, and section at `0x00753BE0`, `0x00753C00`, and `0x00753C10` supply 31, 15, and 15 bytes.
These text extents include their terminating zeros.
The table retains all nine actual string methods and four existing native base methods.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The ordinary-buffer check calls seven string methods on a local aggregate and a guarded 128-byte destination.
It covers trimming, blank input, truncation, parsed copies, null input, null destination, and exact pointer identities.
It also covers complete nonterminated default copies and a mismatch in the final byte.
It changes no native profile, global input, callback, queue, socket, or hardware owner.
It returns a Boolean result with a precise diagnostic instead of an assertion dialog.

The complete exports and evidence command are in `.local/network/discovery-target-profile`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 489 original raw bytes against the image and every Ghidra instruction boundary.
It also checks seventeen original calls, two original tails, complete current signatures, stack cleanup, and unique archive ownership.
The data proof covers all five complete owners and all thirteen original and current table targets.
The final shared Debug and Release builds pass this complete static proof.
The lifecycle methods occupy a separate source file, so the buffer fixture does not link their unresolved native imports.
The shared Debug checks pass after the original-DLL import check.
Native profile construction, registration, destruction, allocation, queues, sockets, hardware operations, and original binaries remain unexecuted.

## Readable native ring providers for discovery and session queues

This batch adds eleven actual RTS bodies and 556 original instruction bytes.
The networking total is 348, including the existing mixed legacy source.
These bodies supply the native ring operations that discovery startup, discovery ticks, and session queues already call.
They add no global data owners.

| RTS address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x10012BF0` | 39 | Initialize all five fields of the actual descriptor. |
| `0x10012C20` | 85 | Copy complete input items and advance the head with the original wrap loop. |
| `0x10012C80` | 89 | Copy complete output items and advance the tail with the original wrap loop. |
| `0x10012CE0` | 37 | Return the actual head pointer or zero when no space remains. |
| `0x10012D30` | 36 | Return the actual tail pointer or zero when no items remain. |
| `0x10012D60` | 32 | Advance the tail with the original signed wrap conditions. |
| `0x10012DD0` | 24 | Read the descriptor fields and return the actual used count. |
| `0x10012DF0` | 24 | Calculate the used count from the signed head, tail, and capacity. |
| `0x10012E10` | 24 | Read the descriptor fields and return the actual available count. |
| `0x10012E30` | 27 | Calculate the available count with the original reserved slot. |
| `0x10012E50` | 139 | Copy both wrapped spans with the original forward DWORD and byte order. |

Eight bodies retain their actual native C export names and calling signatures.
The existing EXE import adapters now bind directly to those actual bodies.
The source adds no forwarding body and gives these existing adapters no new recovered-body count.
The two arithmetic functions and wrapped-copy function retain address-based internal names.
The unused head-advance and peek methods remain outside this batch.

The original EXE thunk at `0x005CFF66` imports `ringbufHead`, not `ringbufTail`.
The source corrects that existing adapter and the caller name at `0x005C2F90` to retain the actual head behavior.
This correction adds no recovered-body count.

The descriptor still occupies twenty bytes.
Its head, tail, capacity, item width, and storage pointer occupy offsets zero, four, eight, twelve, and sixteen.
The initializer proves all five fields and retains the original store order.
The source reuses the existing discovery descriptors and backing arrays without replacement owners or inferred capacities.
The unresolved TAPI device-storage declaration remains unsized and unchanged.

The read function retains its output-first signature: output pointer, item count, then descriptor pointer.
The write function retains the descriptor-first signature.
Nonpositive read and write counts return before either function reads a descriptor.

Positive capacities use the original repeated-subtraction wrap loop.
Nonpositive capacities skip that loop, and negative indices remain negative.
The source retains the original 32-bit arithmetic wrap without additional range or capacity checks.

Both copy operations reload their index after the copy but retain the original capacity from before the copy.
The source also retains the original discarded descriptor read before each item-width read.

Used and available read capacity, tail, then head, including capacity when the arithmetic does not need it.
After the used-count call, tail reloads tail, storage, then item width.
After the available-count call, head reloads head, item width, then storage.
Tail advance reads tail before capacity.

Every descriptor access retains its native DWORD width without a new atomic operation or synchronization barrier.
Runtime thread interleavings remain unchecked.

The copy function selects the next span from the destination boundary, source boundary, and remaining byte count.
It copies forward DWORDs first, then the remaining bytes.
It wraps each pointer independently and retains the original overlap behavior.
It uses neither a host queue nor a replacement `memcpy` or `memmove` algorithm.
The complete provider graph calls no allocator, native DLL import, callback, socket, or hardware operation.

The ordinary-buffer check initializes a local descriptor with the actual recovered initializer.
Guarded local storage covers complete fields, the reserved slot, output-first reads, wrapped writes and reads, and exact tail pointers.
The check also covers repeated wrap, negative indices, zero counts, nonpositive capacity, literal overflow results, and independent span boundaries.
An overlap case checks the original DWORD-then-byte copy order.
Two alias cases overwrite descriptor fields during the actual copy and check the index reload and retained capacity.

The check changes no global descriptor, backing array, callback, or native state.
It returns a Boolean result with a precise diagnostic instead of an assertion dialog.

The complete exports and evidence command are in `.local/network/rts-ring-providers`.
The command accepts `-ObjectRoot` for the selected build configuration.
It checks all 556 original raw bytes against the RTS image and every Ghidra instruction boundary.
It also checks six original calls, all eight native export identities, actual EXE import identities, current signatures, and stack cleanup.
The current proof checks unique archive owners, direct adapter bindings, forward copy order, and the closed provider graph.
It also checks every current descriptor read sequence, post-copy reload, retained capacity, and complete initializer store order.
The final shared Debug and Release archives pass this complete static proof and the existing session-caller byte proof.

Discovery startup, discovery ticks, global queues, profile lifecycle, sockets, hardware operations, and original binaries remain unexecuted.

## Server session parameter dispatch

Two complete dispatch entries add 27 original bytes and eight instructions.
The networking total is now 350.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C34D0` | 13 | Tail-dispatch through socket table slot zero with the caller's live stack arguments. |
| `005C34E0` | 14 | Tail-dispatch through socket table slot one with the caller's live stack arguments. |

Both bodies retain the native first-argument rewrite and zero-cleanup ABI.
The real server caller supplies the socket twice for the second entry.
It then supplies the socket and rounded second result for the first entry.
The source claims no additional dispatch-table owner or replacement backend.
The private core `server-context-updates/check.ps1` checks all 27 instruction bytes in both current objects.
It also checks the typed signatures, unique archive owners, complete native boundaries, and actual server-call bindings.
Debug and Release static proofs pass.
The native session and backend dispatch graph remains unrun.

## Server socket release and serial restoration

Six complete bodies add 260 original bytes and 88 instructions.
The networking total is now 356.
They close the actual socket-release dispatcher and its serial-restoration dependencies.
The batch adds no global data owner.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x005C3600` | 56 | Dispatch socket types one through four to the actual release providers. |
| `0x005CF2C0` | 15 | Clear the local record's byte at offset `0x631`. |
| `0x005CAA80` | 5 | Tail-jump to the actual serial destructor. |
| `0x005C8980` | 5 | Tail-jump to the existing TAPI destructor. |
| `0x005CAEC0` | 46 | Restore the serial connection, clear its active byte, and close its captured event. |
| `0x005CAEF0` | 133 | Restore native port parameters, close the port, and retain the original failure reporting. |

Four bodies use readable C++.
The two five-byte tail entries remain literal native jumps with their actual separate entry identities.
The dispatcher reads the actual first DWORD and returns without a release for other type values.
Type two reuses the existing complete release provider at `0x005C53B0`.
Type four reuses the existing complete TAPI destructor at `0x005C8AC0` through its actual tail entry.
Neither existing provider receives another recovered-body count.

The original analysis joined the dispatcher to a discontiguous core caller at `0x00547250`.
A narrowly scoped private Ghidra script checks that exact 78-byte body and the complete four-entry switch before it separates the entries.
The corrected core caller occupies 22 bytes, and the separate dispatcher occupies 56 bytes.
The core caller uses the canonical socket getter and the new release entry.
Its separate core count does not enter the six networking bodies.
The read-only analysis run changes no persistent project or original image.

The original sixteen-byte jump table supplies control evidence for all four actual case targets.
The current proof decodes the complete function section, including local labels and all four compiled table entries.
It permits the local byte-clear body to inline into the first case.
It checks every remaining case's actual provider and the compiled table's full extent, targets, addends, and readonly storage.
The source adds no replacement provider table or inferred global record array.
The C++ bodies do not claim identical generated instruction encodings.

Serial restoration captures the actual record pointer for both native parameter calls.
It calls `SetCommTimeouts` with the saved timeouts at offset `0x5C` and ignores that result, as the original does.
It reloads the packed handle at offset `0x72` before `SetCommState` uses the saved DCB at offset `0x40`.
The actual SDK layouts retain twenty-byte timeouts and a twenty-eight-byte DCB.
The source supplies no substitute communications provider.

A failed state restore records state four, but the port-close attempt still occurs.
The close path reloads the socket's record pointer and its packed handle.
A successful close returns one.
On failure, the function records state four again, then reloads the record pointer and the quiet-reporting byte at offset `0x71`.
It retains the existing log flag and the exact report arguments: socket, `0x413`, and null.
The original port-handle field remains unchanged.

The destructor reloads the record after restoration, regardless of the restoration result.
It clears byte eight and captures the event at offset `0x8C`.
It calls the actual `CloseHandle` import and then clears that event field on the captured record, regardless of the close result.
Volatile BYTE and DWORD accesses retain the original field widths and pointer reloads without new guards or host synchronization.
These field accesses do not establish a complete serial-record or local-record extent.
The TAPI device-storage declaration at `0x00F54300` remains unsized and unchanged.

The private evidence directory is `.local/network/socket-release`.
Its check accepts `-ObjectRoot` for the current build configuration.
It checks all 260 original bytes and Ghidra instruction boundaries, four direct calls, four SDK calls, and six direct tails.
It also checks the corrected 22-byte caller and both complete existing providers as supporting evidence without additional networking counts.
The current checks cover full calling signatures, stack cleanup, unique archive owners, SDK identities, complete switch cases, and actual caller bindings.
The Release check also covers native SDK argument offsets, ordered calls, record reloads, conditional reporting, and event-field stores.

The final shared Debug and Release archives pass the complete static proof.
No new runtime fixture enters the public source or shared driver.
The existing import-gated Debug checks and SafeSEH checks pass with the integrated sources.
Serial restoration, native releases, callbacks, global pools, sockets, hardware operations, and original binaries remain unexecuted.

## Server transfer queries

Four complete functions add 317 original bytes without new data owners.
The networking total is now 360.
These functions supply the actual transfer and close-reason queries used by the server phase coordinator.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C39B0` | 161 | Retire a completed queued transfer and report states two or three |
| `005C3A60` | 80 | Read an eligible pending transfer's identifier and word |
| `005C3AE0` | 65 | Take a state-three transfer's identifier, word, and size |
| `005C3150` | 11 | Read the context's close-reason word |

All four bodies use readable C++.
They reuse the existing queue descriptor at context offset `0xB6`.
The original import at `005CFF7E` names `rts.dll!ringbufTail`, whose actual native entry is `10012D30`.
The source calls that existing recovered export directly, as the existing packet and acknowledgement providers do.
Queue advancement uses the existing `005CFF6C` binding to `ringbufAdvanceTail`, whose native entry is `10012D60`.

The completed-transfer query compares the captured count with the completed count before it tests the completion byte.
One path clears the matching buffer's active word.
The native loop proves five candidates with a `0x104` stride; it does not define a new buffer owner.
The other path calls the actual stored callback with four DWORD arguments.
The callback's flag word retains the captured count's upper three bytes and takes only its low byte from record offset `0x21`.
The separate count argument retains all four original bytes.

The eligible-transfer query retains the complete native return word, not only a Boolean result.
On success, it replaces the captured word's low byte with one.
On failure, it clears the word output before the identifier output and returns the word-output pointer with its low byte cleared.
The state-three query retains the context pointer's upper three bytes and changes only its result byte.
Its failure path writes no outputs.

The state-three query captures the identifier before it clears the state.
It stores that identifier before it reads the word, then stores the word before it reads the size.
These ordered accesses preserve ordinary output-buffer aliases with later context fields.
Volatile BYTE and DWORD accesses retain native widths and reloads without new locks, host atomics, or replacement callbacks.
The final state read follows any callback and queue advancement.

The private evidence directory is `.local/network/transfer-queries`.
Its static check covers all 317 original bytes, 107 Ghidra instruction boundaries, two direct calls, and the actual indirect callback.
It checks complete signatures, cdecl stack cleanup, native import identities, full return words, callback arguments, and compiled alias-sensitive accesses.
It also checks unique archive definitions and the existing recovered ring providers.
The readable bodies do not claim identical generated instruction encodings.

Private Debug and Release compilations and checks pass.
The final shared Debug and Release archives pass the complete static check.
The existing import-gated Debug checks and SafeSEH checks also pass with these integrated sources.
No new runtime fixture is necessary for this bounded static batch.
Native queues, callbacks, server integration, sockets, and original binaries remain unrun.
The TAPI storage at `00F54300` remains unsized and unchanged.

## Transfer submission and native message formatting

Three complete providers add 306 original bytes.
The networking total is now 363.
The existing message formatter receives a full native repair without another recovered-body count.
This batch adds two complete writable literal owners with eleven bytes in total.

| Native address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005C38B0` | 255 | Reserve a transfer buffer, copy the input, initialize the record, and advance the queue head |
| `005C4140` | 21 | Increment the transfer tag byte and retain the upper return bytes |
| `10012D10` | 30 | Advance the actual RTS ring head with native wrap arithmetic |
| `00619640` | 63 | Format a network message through the actual core formatter (existing count) |

All bodies use readable C++.
Submission rejects byte counts greater than 256 before it reads a queue entry.
It uses the existing `ringbufHead` provider and searches exactly five buffer flags with a `0x104` stride.
It marks the selected buffer before it stores and reloads the record's payload pointer.
No replacement queue, buffer owner, or callback provider enters this path.

The copy retains the native forward order: complete DWORDs, then the remaining bytes.
Each read immediately precedes its matching write.
This behavior is not a host `memcpy` or an overlap-safe `memmove` replacement.
A zero-byte transfer still reloads the payload pointer and initializes the record without a buffer copy.
Failure to obtain a queue entry or a required buffer returns zero without queue advancement.

The source retains the payload reload after its preceding store.
A volatile local address capture prevents MSVC from forwarding that store into the later read.
This capture adds no synchronization, no host callback, and no assembly island.
The source also captures the flag byte after the interrupt-count call and before the timestamp store.
The timestamp, completion byte, and flag byte retain their native store order.

The tag increments as a BYTE and wraps at 256.
The standalone tag function retains the context pointer's upper three return bytes.
Submission consumes only the tag's low byte, as the native caller does.
It reads the pending count before it marks the record active.
It then updates a nonpositive pending count and calls the actual head-advance export with count one.

The new `ringbufAdvanceHead` body uses the existing complete ring descriptor and arithmetic helpers.
It reads the head before the capacity and performs signed repeated subtraction only for a positive capacity.
The original import at `005CFF72` names `rts.dll!ringbufAdvanceHead`, whose actual entry is `10012D10`.
The public declaration has the ordinary native C ABI without a DLL import or a forwarding wrapper.

The existing formatter no longer calls host `sprintf` or uses pooled substitute strings.
It calls the canonical core formatter at `006C4F81` with all five original stack arguments.
Its capacity argument remains unused.
The digit test reads one signed BYTE before the formatter call.
Null detail and an empty separator retain their two distinct native addresses.

The space string at `00756654` contains two bytes, and the format string at `00756658` contains nine bytes.
Both complete strings include their terminating zeros.
The original PE section flags are `C0000040`, so both source owners remain writable.
The initial readonly assumption was incorrect and is not part of the final proof.

The empty-string views at `00F7293C` and `00F7293D` remain undefined and unsized.
The available references prove their addresses, not complete enclosing owners.
The source adds no one-byte stand-in for either view.
The four existing formatter assertions remain unchanged in a separate, unlinked source file.
They remain unrun until the actual empty-string owners close this dependency graph.
The other service primitive checks remain in the existing linked fixture.

The private evidence directory is `.local/network/transfer-startup`.
Its original check covers all 306 new bytes and 108 Ghidra instruction boundaries against LLVM and the native images.
It also checks all 63 existing formatter bytes and 23 instruction boundaries without another recovered count.
Current checks cover complete signatures, return cleanup, native import identities, unique archive owners, and both literal owners' bytes and permissions.
The compiled Release checks include the payload reload, flag capture, copy widths, tag update, record stores, and head advancement.

The existing ring proof now covers twelve bodies, 586 original bytes, nine native exports, and nine import identities.
It retains all earlier descriptor-read, two-span copy, alias, and session-queue checks.
Private Debug and Release compilation passes, including the unlinked formatter assertion source.
The final shared Debug and Release archives pass the corrected writable-literal and submission checks.
The final import-gated Debug checks and all six SafeSEH checks also pass.
No new runtime fixture enters this batch.
Native submission, queues, callbacks, formatter empty views, SDK paths, and original binaries remain unrun.

## Transfer match queries and indexed ring access

Three complete bodies add 194 original bytes without new data owners.
The networking total is now 366.
These providers close the actual transfer-query dependencies of the server status packet path.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `005C37F0` | 88 | Search queued transfers by identifier and the actual payload filter |
| `005C3850` | 28 | Read the queue count and replace AL with the signed positive-count predicate |
| `10012D80` | 78 | Return the indexed tail pointer with the native signed comparison and single wrap subtraction |

The two query bodies use `session_transfer_match.cpp` and its canonical header.
The existing `rts_ring.cpp` owns the actual exported `ringbufPeekNFromTail` body directly.
The ordinary C declarations in `rts_ring.h` and `runtime/rts.h` do not add forwarding wrappers.
The header includes a complete function-type assertion for the new export.

The match query calls the real peek provider before it captures its filter and identifier arguments.
It retains the complete filter pointer word and the identifier byte.
Each iteration reads the identifier field before the internal-buffer flag.
Only the remaining filter path reads the payload pointer.
The loop increments its DWORD index with native wrap and stops when the real peek result is null.

Both native query results change only AL.
A successful match retains the record pointer's upper 24 bits and writes one into the low byte.
The failed match returns zero because the last peek returns null.
The queue-count predicate retains the count's upper 24 bits, including a negative count's upper bytes.
Both canonical declarations therefore return a full DWORD.
The three recovered server caller sites explicitly consume only the low byte.

The peek provider first obtains the real used count.
Its signed comparison accepts the original negative-index behavior without a new guard.
It reads the tail before the capacity.
It adds the requested index to the first tail value with DWORD wrap.
It compares that sum with the captured capacity.
The wrap path subtracts the capacity exactly once, without a replacement modulo loop.
Both address paths reload the tail before the item-size and storage reads.
The source retains the original DWORD arithmetic and reuses the canonical descriptor and arithmetic providers.

The private evidence directory is `.local/network/transfer-match`.
The proof covers all 194 bytes and 87 complete Ghidra and LLVM instruction boundaries against the native images.
It checks four actual calls, all branch targets, complete signatures, cdecl return cleanup, and every current instruction byte.
The six-byte main import tail at `005CFF78` remains evidence only, without another recovered-body count.
Its native import name resolves to the actual `ringbufPeekNFromTail` export at `10012D80`.
The written Ghidra exports contain complete instruction bounds and script completion markers.
Their launchers return exit code one, so this record does not claim successful launcher termination.

Private Debug and Release compilations and static proofs pass.
The final shared Debug and Release archives pass the complete match and peek proof.
The expanded ring proof also passes in both configurations.
It covers thirteen bodies, 664 original bytes, seven actual calls, ten native exports, and ten import identities.
It retains all previous descriptor-read, copy-order, alias, and session-queue checks.
No new runtime fixture enters this batch.

The native queue paths and thread interleavings remain unrun.
The corrected formatter, its writable literal owners, and both undefined empty views remain unchanged.
`F54300` remains unsized and undefined.

## Receive transfer acceptance setters

Two complete network bodies add 34 original bytes and eight native instructions.
The networking total is now 368.
Their source is `session_transfer_accept.cpp` with its canonical header.
They supply the actual receive-state providers for the recovered server acceptance policy.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `005C3AB0` | 22 | Store the destination pointer and then set the accepted byte |
| `005C3AD0` | 12 | Set the rejection byte without another context-field store |

The acceptance provider writes a DWORD at context offset `0x5E7` before the byte at `0x5EB`.
The rejection provider writes only the byte at `0x5EC`.
Both original bodies retain the captured context pointer in EAX.
Their pointer-return declarations expose that actual word to the policy without a register adapter.
The source adds no state guard, substitute buffer, callback, or data owner.

The private evidence directory is `.local/network/transfer-accept`.
Its combined proof covers these 34 bytes and all 330 bytes of the actual core policy at `005A7290`.
It covers 139 complete Ghidra and LLVM instruction boundaries and fourteen native calls.
It checks the native policy's complete control tables and all 256 identifier outcomes against current compiled code.
Current checks also cover complete signatures, cdecl cleanup, pointer returns, field-store order, and unique archive owners.
The written Ghidra exports contain complete bounds and the script's completion marker.
Their launcher returns exit code one, without a claim of successful termination.

Private Debug and Release compilations and static checks pass.
The final shared Debug and Release archives pass the complete acceptance proof.
No new runtime fixture enters this batch.
The actual receive-state and queue paths remain unrun.
Both destination storage views remain unsized and undefined.
The earlier formatter, empty views, and unsized TAPI storage remain unchanged.

## Native message queue initialization, write, and read

This batch adds three complete RTS bodies, 283 original bytes, and 121 native instructions.
The networking total is now 371.
Their source is `rts_message_queue.cpp`.
The existing `runtime/rts.h` declarations bind directly to these actual exported class methods.
There are no new forwarding bodies or data owners.

| Native address | Bytes | Method |
| --- | ---: | --- |
| `1000CDC0` | 32 | `messageQueue::init(int, unsigned char*)` |
| `1000CE00` | 90 | `messageQueue::write(unsigned long, const char*)` |
| `1000CEA0` | 161 | `messageQueue::read(unsigned long*, char*, int)` |

The complete initializer proves an eight-byte prefix followed by the existing twenty-byte ring descriptor.
It writes the capacity at offset zero and storage pointer at offset four before it initializes the ring at offset eight.
The canonical ring initializer writes all five descriptor DWORD fields.
The complete context producer at `005C2610` starts the next field at context offset `0xA2`.
The complete context acquisition caller at `005C2940` passes the message object at offset `0x86`.
These boundaries support the full 28-byte class layout without a partial replacement class.
The caller reuses the existing 512-byte context message buffers.
Both actual constructors remain genuine imports; this batch does not recover or execute their bodies.

The writer reads the storage pointer before it reads the text argument.
It scans bytes with the native unsigned counter and includes the zero terminator in the payload length.
It preserves DWORD wrap in the length-plus-four calculation and the signed comparison against available ring space.
It writes the four-byte type from the actual argument slot before it writes the captured text pointer and length.
The actual Boolean result uses AL, the low byte of EAX.
Neither writer return requires a value in the upper three EAX bytes.

The reader first applies the native unsigned used-count comparison against four.
After it reads the type, it reloads the size argument before it reloads the destination argument.
This order preserves aliases with the type output.
Its payload loop tests `ringbufAvail`, not `ringbufUsed`.
It uses the actual one-byte scratch value, initially `0x61`.
It retains the native truncation store at destination minus one and the subsequent drain through the zero terminator.
For a non-null destination, zero and negative sizes also reach that preceding-byte store.
The source adds no size guard, storage guard, queue replacement, or drain limit.
Both Boolean methods preserve the native AL-only return contract.

The private evidence directory is `.local/network/message-queue`.
Its proof compares every original byte with the stock image and checks every Ghidra and LLVM instruction boundary.
It also checks eleven complete supporting functions: 915 original bytes and 293 instructions, with no recovered-body count.
Those functions establish the constructors, layout consumers, native import thunks, context producer, and actual report caller.
The three native import entries resolve to the exact RTS export names and addresses.
The original methods contain nine calls to the five existing canonical ring providers.
The written Support and Main exports contain complete bounds and completion markers.
Both final launchers return exit code one; this record does not claim successful launcher termination.

Private Debug and Release compilations and complete static proofs pass.
Current checks cover whole compiled bytes, branch targets, full method signatures, and `RET 8`, `RET 8`, and `RET 12` cleanup.
They check operation order, native comparisons, buffer truncation, drain behavior, and the unchanged full ring descriptor.
Final shared Debug and Release archive checks pass, including all four canonical caller bindings.
The complete ring and session-queue regression checks also pass in both configurations.
Their older table check now verifies the exact 22 static linker aliases and canonical method owners in the shared read-only profile tables.
It rejects a dynamic table initializer or substitute alias body.
No new runtime fixture enters this batch.
The SDK, global message queues, and thread interleavings remain unrun.
The corrected formatter, both undefined empty views, and unsized `F54300` remain unchanged.

## Message queue lifetime and numeric reports

This batch adds six complete RTS bodies, 236 original bytes, and 93 native instructions.
The networking total is now 377.
The sources are `rts_message_queue_lifetime.cpp` and `rts_message_format.cpp` with the canonical formatter header.
The existing `runtime/rts.h` class now declares all eight recovered native class entries without original DLL imports.
The source reuses the complete 28-byte queue and its canonical ring descriptor.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `1000CD70` | 16 | Construct an uninitialized queue with a zero prefix |
| `1000CD80` | 26 | Construct a queue through the actual initializer |
| `1000CDA0` | 32 | Check the actual empty-queue result |
| `1000CDE0` | 27 | Drain queued messages through the actual reader |
| `1000CE60` | 53 | Format a numeric report and call the text writer |
| `100166E0` | 82 | Format text through the native RTS stream providers |

The default constructor writes only the capacity and storage fields.
It leaves the embedded ring untouched, as the original does.
The other constructor reads storage before capacity, calls the existing initializer, and returns the receiver in EAX.
The empty query reads the storage DWORD before it calls the actual used-count provider.
Its exported Boolean signature exposes the result in AL.
The clear method repeatedly passes a type output, null text, and zero size to the existing reader.
It retains that reader's actual drain behavior and Boolean loop condition.

The numeric writer retains its 24-byte local buffer.
It reads the numeric value before the formatter and reloads the type argument after the formatter.
It then calls the existing text-write method without another result conversion.
The actual format is `@#%d`, not a bare decimal format.
Its complete owner at `1002B610` contains five writable bytes, including the zero terminator.
The original PE section has flags `C0000040`, and the new `char[5]` owner retains write permission.
The source does not absorb the three subsequent padding bytes into this owner.

The formatter reuses the actual 32-byte `RtsFile` type from the physics runtime code.
It initializes only four fields: base, cursor, flags, and count, in that native order.
The other stream fields remain uninitialized.
It retains the actual variable-argument address and calls the genuine RTS provider at `10018459`.
It decrements the count with DWORD wrap before its signed branch.
The nonnegative path reads the cursor byte before it writes zero.
The negative path calls the genuine RTS character-flush provider at `10018341`.
Both paths return the complete original formatter result.
Neither deeper provider has a new body in this batch, and neither is a host CRT substitute.

The private evidence directory is `.local/network/message-queue-lifetime`.
The proof checks all 236 original bytes, complete Ghidra and LLVM boundaries, seven native calls, and all current body bytes.
It checks full constructor, method, and variable-argument signatures with their actual stack cleanup.
It also checks seven complete supporting functions: 5,517 bytes and 1,805 instructions, with no recovered-body count.
Those exports include both deeper formatter providers and complete Main caller ranges.
Both Main import thunks retain their exact native RTS export identities.
One additional clear call at `004CECEC` has no Ghidra function owner.
The proof checks its five-byte call without a clipped-function claim.
Both final Ghidra exports complete with their markers and launcher exit code zero.

Private Debug and Release compilations and complete static checks pass.
The checks also enforce the four stream-field stores, writable literal extent, constructor order, and late type reload.
The earlier queue proof now requires the exact five new method owners instead of imported constructors.
Final shared Debug and Release archive checks and the earlier queue proof pass.
The complete ring and session-queue regression checks also pass in both configurations.
No new runtime fixture enters this batch.
The native global queues and RTS formatter path remain unrun.
The existing formatter repair, both undefined empty views, and unsized TAPI storage remain unchanged.

## Native formatter character output

Three complete RTS bodies add 422 original bytes and 153 native instructions.
The networking total is now 380.
The sources are `rts_formatter_output.cpp` and `rts_formatter_descriptor.cpp`.
The canonical declarations remain in `rts_message_format.h`.
These bodies supply the actual final-character path of the recovered message formatter.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10018341` | 280 | Write one character through the actual RTS stream |
| `1001CC9F` | 41 | Return the native descriptor terminal flag |
| `1001AFF2` | 101 | Lock, seek, and unlock the actual descriptor |

This batch adds no data owner.
It reuses the complete 32-byte `RtsFile`, the twenty canonical streams, and the 64 canonical low-level I/O page pointers.
The two standard-output comparisons retain their actual array offsets, 32 and 64 bytes.
The bad-descriptor anchor at `1002CD08` remains undefined and unsized.
Its flag-byte read does not prove a complete enclosing object.

The character writer reads the stream flags before it captures the descriptor.
It retains both read-and-zero operations on the count DWORD.
The incoming stream-argument slot also holds the write result, as in the native body.
The source retains that slot's read-and-zero, result stores, and final comparison.
It does not replace the slot with an independent initialized result.

The buffer selection reads the actual flag WORD, not a full DWORD.
The buffered path reads the base before the cursor and writes the new cursor before it reads the buffer size.
The stream fields and low-level I/O page pointers remain volatile.
The append path calls the actual seek wrapper without replacing the saved write result.
After a write or seek, the character writer reloads the base pointer and input character byte.
The unbuffered path passes the actual character argument address to the existing native writer.
The success path reads the complete character DWORD before it masks the result to eight bits.

The terminal query returns a complete DWORD: zero or `0x40`.
It retains the unsigned descriptor-limit comparison, signed page shift, page-pointer read, and actual flag-byte read.
The seek wrapper checks the native open flag before the actual handle lock.
After the lock, it reads the origin argument before the distance argument.
It saves the full seek result across the actual unlock.
The invalid path stores errno nine before it reads and clears the doserrno DWORD.
No host stream, host seek, callback substitute, or memory owner enters these paths.

The private evidence directory is `.local/network/formatter-output`.
The original proof covers every byte, complete Ghidra and LLVM instruction boundaries, and ten actual calls.
Three complete existing dependencies contribute 284 evidence bytes and 94 instructions without another recovered-body count.
The Support export reaches its completion marker and terminates with exit code zero.
The Support project lease is released.

Private Debug and Release compilations and static checks pass.
The checks cover whole current bodies, exact cdecl signatures, return cleanup, branch targets, and unique archive ownership.
They also cover native argument-slot reuse, WORD and BYTE reads, full return words, post-call reloads, and error-store order.
The prior message-queue proof accepts only the exact canonical character-output owner instead of an undefined symbol.
Final shared Debug and Release archive checks and the refreshed message-queue regression checks pass.

The complete stream formatter at `10018459` remains a genuine typed unresolved provider.
No runtime fixture enters this batch.
Native formatting, streams, file handles, and thread interleavings remain unrun.
Both undefined empty views and the unsized TAPI storage remain unchanged.

## Complete native stream formatter

Eleven complete RTS bodies add 2,441 original instruction bytes and 849 native instructions.
The networking total is now 391.
These bodies close the previously unresolved formatter at `10018459` and its direct character, argument, wide-conversion, and integer-division helpers.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10018459` | 1,825 | Parse the native format and write through the actual stream |
| `10018B9A` | 53 | Write one character and update the actual result counter |
| `10018BCF` | 49 | Repeat a character with the native full-word result |
| `10018C00` | 56 | Write signed source bytes with the native full-word result |
| `10018C38` | 13 | Advance and read one DWORD argument |
| `10018C45` | 16 | Advance and read one 64-bit argument |
| `10018C55` | 14 | Read one WORD argument and retain the upper return bits |
| `1001CCC8` | 89 | Apply the actual locale lock protocol to wide conversion |
| `1001CD21` | 105 | Convert one wide character through the actual Windows API |
| `1001CA00` | 104 | Divide unsigned 64-bit values with the native fault behavior |
| `1001CA70` | 117 | Calculate the unsigned 64-bit remainder with the native fault behavior |

The six source units use the `rts_stream_formatter` prefix.
Their suffixes are empty, `_arguments`, `_output`, `_wide`, `_divide`, and `_data`.
The canonical declarations are in `rts_stream_formatter.h` and `rts_message_format.h`.
No forwarding wrapper or host formatter enters this graph.

Four complete data owners add 29 bytes.
The read-only narrow literal at `10025560` contains all seven bytes of `"(null)"`, including its terminator.
The read-only wide literal at `10025550` contains all fourteen bytes of the same terminated text.
The writable DWORD slots at `1002C610` and `1002C614` contain the actual pointers to those literals.
The proof covers complete terminated sequences, native pointer values, all exported references, current relocation targets, and section permissions.

The packed classification and state lookup at `100254F4` remains undefined and unsized.
The proof covers 89 readable bytes, both native lookup views, and all actual state transitions.
Those reads do not prove the complete enclosing owner.
No lookup initializer, guessed array, or partial owner enters the source.

The formatter retains its actual 584-byte local frame without a synthetic zero-fill.
The 512-byte buffer shares that frame with the adjacent float words, as in the native body.
The source preserves signed characters, BYTE and WORD flag accesses, wrapped width and precision arithmetic, and partial-register results.
It preserves argument-cursor stores and reloads, low-then-high double reads, and the actual floating-vector slots at offsets zero, twelve, and four.
The wide-output loop retains the upper register bits when it replaces AX.
The `%n` case retains the actual WORD or DWORD output store.

The three output helpers retain full pointer or count return words, including error exits.
The locale wrapper retains all three atomic reader-counter operations and the actual lock number nineteen.
Wide conversion uses the original `WideCharToMultiByte` arguments and reuses the actual output-pointer argument slot for the API result flag.
The two integer helpers retain 221 native instruction bytes because hardware DIV faults and EDX:EAX results are observable behavior.
Their current Debug and Release bytes match the complete originals, including stack cleanup.
The remaining bodies use readable C++ without proof-only inlining restrictions.

The private evidence directory is `.local/network/stream-formatter`.
Its original proof covers all 2,441 code bytes, complete Ghidra and LLVM instruction boundaries, and 39 actual calls.
The physical envelope also contains a complete 32-byte state table and eight INT3 padding bytes.
Those forty bytes do not increase instruction-byte or data-owner totals.
Both Support exports reach their completion markers and terminate with exit code zero.
The Support lease is released.

Private and final shared Debug and Release static checks pass.
The current proof covers complete function sections, exact typed signatures, native return cleanup, branch targets, and unique archive owners.
It covers both compiled switch tables, all 54 conversion-selector bytes, compiler frame metadata, and exact canonical provider relocations.
The earlier formatter-output, message-queue lifetime, and physics startup checks require only the exact new canonical formatter owner.
They retain all other unresolved-storage exclusions.

No runtime fixture enters this batch.
Native formatting, stream faults, Windows conversion, locale changes, and thread interleavings remain unrun.
The two undefined empty views, the bad-descriptor anchor, and the unsized TAPI storage remain unchanged.

## Native product-version dependencies

Four complete RTS bodies add 380 original instruction bytes and 136 native instructions.
The networking total is now 395.
These providers supply the actual version parser and version queries used by packet validation and connection setup.
The sources are `rts_product_version.cpp` and `rts_product_version_parse.cpp`.
They define the original exported global names directly, without forwarding wrappers.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `10014980` | 64 | Return the version text and retain its actual formatting fallback |
| `100149C0` | 6 | Return the complete major-version DWORD |
| `100149D0` | 6 | Return the complete minor-version DWORD |
| `10014A30` | 304 | Parse the product name and four version numbers |

The Windows-version query at `10014B60` already has a canonical physics provider.
The global exported name now selects that provider through a symbol alias.
This binding adds no wrapper body or recovered-function count.
The five existing Main thunks retain their original identities at `005CFD92`, `005CFF3C`, `005CFF36`, `005CFF42`, and `005CFEB2`.
The proof checks each complete six-byte thunk, import slot, exported name, and actual RTS entry address.

Three complete writable owners add 95 bytes.
The version text at `1002BBA8` contains 64 bytes, including the original `"unknown"` text and all zero bytes.
The four-DWORD array at `10058B30` contains sixteen loader-zero bytes.
The format literal at `1002BC94` contains all fifteen bytes of `"%s.%d.%d.%d.%d"`, including its terminator.
The proof checks native and current permissions, exact initial bytes, complete current extents, and unique archive owners.

The complete native producer at `100146D0` supplies 400 evidence bytes and 138 instructions.
Its destination-end comparison and final terminator store prove the full 64-byte version buffer.
Its four-byte index step and sixteen-byte limit prove the full version-number array.
This producer remains evidence only and adds no recovered-body count.
The product-name view at `1002BBE8` remains undefined and unsized.
Its bounded copy does not prove a complete enclosing owner.

The text query retains the micro, mini, minor, and major DWORD reads in their actual order.
Its fallback calls the canonical RTS formatter, not a host formatter.
The parser captures its input and output pointers before it writes output bytes.
It reads the first input byte before it clears the product name and the four output DWORDs.
Each decimal loop reads the next input byte before it stores the updated output DWORD.
The source preserves signed character comparisons, empty numeric fields, wrapped DWORD arithmetic, partial outputs on failure, and full zero-or-one return words.
No bounds check or numeric-range clamp changes the native contract.

The private evidence directory is `.local/network/product-version`.
Both Support exports reach their completion markers and terminate with exit code zero.
The Support lease is released.
Private Debug and Release compilations and static checks pass with frame pointers enabled.
The checks cover complete original and current instruction spans, exact global signatures, return cleanup, branch targets, and alias-sensitive memory order.
Final shared Debug and Release archive and caller checks pass.
They require unique actual providers, exact native alias directives, direct caller relocations, and no old imports for these five APIs.
The existing physics lifetime checks also pass in both configurations with the canonical Windows provider unchanged.
The complete stream-formatter regression checks pass in both configurations.

No runtime fixture enters this batch.
The native resource loader, version fallback, Windows query, and network connection paths remain unrun.
The packed formatter lookup, both empty views, bad-descriptor anchor, and TAPI device storage remain undefined and unsized.

## Native product startup

Five complete RTS bodies add 665 original instruction bytes and 204 native instructions.
The networking total is now 400.
The product-version producer at `100146D0` now has a complete source body, not only evidence.
The sources are `rts_product_initialize.cpp`, `rts_product_startup.cpp`, and `rts_product_number.cpp`.
Their canonical declarations are in `rts_product_startup.h`.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `100146D0` | 400 | Read the native executable version resource and update the version fields |
| `10014870` | 10 | Supply the actual startup receiver and call the producer |
| `10014860` | 5 | Select the actual static startup entry |
| `10016DB7` | 11 | Call the native decimal converter and return its complete result |
| `10016D2C` | 139 | Convert the native unsigned character sequence with locale classification |

Three complete writable literals add 79 bytes.
The query paths at `1002BC28` and `1002BC50` contain 37 and 40 bytes, including their terminators.
The separator at `1002BC4E` contains the period byte and its zero terminator.
The producer loads and stores this separator as one WORD.
The proof covers every literal byte, all exported references, complete current extents, alignment bytes, and native and current permissions.

The producer reuses the canonical 64-byte version text and four-DWORD number array.
The product-name storage at `1002BBE8` remains undefined and unsized.
The startup receiver at `10058B2C` also remains undefined and unsized.
The native body returns that receiver without a field access, so it does not prove an enclosing object size.
No partial name buffer or receiver object enters the source.

The source retains the actual 272-byte frame: three output DWORDs followed by a 260-byte path.
Only the final path byte has an explicit initial value.
The original version APIs receive the actual frame fields, not independent initialized replacements.
The source retains the source-pointer reload between both bounded copies and after each decimal-conversion call.
It retains the 63-byte name copy, 62-byte version copy, native byte scans, and WORD separator insertion.
The normalization loop removes spaces, converts commas to periods, and retains the original destination limit.
It reads the source byte before it writes the final terminator.
The numeric loop retains four-byte offsets and its sixteen-byte limit.

The producer calls `GlobalFree` even when `GlobalAlloc` returns null.
The proof checks the compiled null-allocation branch into that cleanup call.
The converter retains unsigned input bytes, locale-width reads, byte classification, sign handling, and wrapped DWORD arithmetic.
It reuses the actual character table and `rts_isctype` provider.
It does not call a host decimal parser or add a numeric-range clamp.

The actual CRT slot at `1002B0D8` points to `10014860`.
The source exposes both original startup entries but does not install an automatic host constructor.
Three complete six-byte VERSION import thunks supply eighteen evidence bytes without another recovered-body count.
The proof checks their actual import slots and SDK identities.
The source retains the actual VERSION and KERNEL32 API boundaries.
The shared target links the SDK `version` import library for the three original version-resource API calls.

The private evidence directory is `.local/network/product-startup`.
The Support export reaches its completion marker and terminates with exit code zero.
The Support lease is released.
The original proof covers all five complete Ghidra and LLVM spans and thirteen actual calls.
Private Debug and Release compilations and static checks pass with frame pointers enabled.
The current proof covers whole instruction spans, typed ABI, return cleanup, branch targets, native frame fields, and alias-sensitive reloads.
It accepts actual compiler inlining without proof-only source restrictions.
Final shared Debug and Release archive checks pass.
The earlier product-version and complete stream-formatter regression checks pass in both configurations.
The physics file-operation, startup-provider, and command-line checks also pass against both shared archives.

No runtime fixture enters this batch.
Native resource queries, allocation failures, startup dispatch, and network paths remain unrun.
The earlier undefined formatter, descriptor, and TAPI storage views remain unchanged.

## Canonical profile startup bindings

Four existing Main profile boundaries now select their exact recovered RTS providers through linker aliases.
The networking total remains 400. This change adds no recovered body or data owner.
The three deleted forwarding functions were uncounted runtime bindings, as the earlier runtime documentation states.
The four canonical RTS bodies already belong to the physics count.

| Main boundary | Original import slot | Canonical RTS provider | Existing bytes |
| --- | --- | --- | ---: |
| `005CFD02` | `006E96D0` | `10012760` constructor | 77 |
| `005CFCC6` | `006E96F8` | `100127B0` initializer | 72 |
| `005CFCC0` | `006E96FC` | `10012800` uninitializer | 8 |
| `005CFCD2` | `006E96F0` | `10012810` destructor | 14 |

The shared edits add four exact aliases to `series_profiles.h` and remove three forwarding functions from `rts_bindings.cpp`.
No duplicate global class method, constructor adapter, or replacement profile object enters the source.
The original constructor returns the same object pointer through EAX and receives the object through ECX.
Its six stack arguments occupy 24 bytes, which the callee removes.
The initializer retains the same receiver and stack cleanup.
The uninitializer and destructor use ECX and remove no stack arguments.
The unused fastcall EDX parameter does not add a stack argument or replace a native input.

These aliases reuse the complete 34-byte native base record.
The field stores extend through the DWORD at offset `0x1E`.
The integer and float profiles retain their complete 46-byte layouts.
The target profile retains both 128-byte text fields and its complete 294-byte layout.
No 32-byte text profile replaces that target profile.
The existing read-only tables retain their original slot order and their exact native method identities.
Their two-stage base aliases now end at the canonical RTS initializer and uninitializer.

The private evidence directory is `.local/network/profile-bindings`.
The original proof covers four complete Main thunks, their import slots, exact decorated exports, and all four complete RTS bodies.
Those existing providers contain 171 bytes and 58 native instructions.
The four thunks contribute 24 evidence bytes and four instructions, without a recovered-body count.
Five complete supporting callers contribute 363 evidence bytes and 76 instructions.
The proof also checks all five actual compiled network constructor callers and their canonical alias destinations.
Both Main and Support exports terminate with exit code zero after their completion markers and successful saves.
Both project leases are released.

Private Debug and Release compilations and static checks pass with frame pointers enabled.
Thirteen existing source units compile against the exact alias declarations.
The checks cover whole current providers, typed signatures, native cleanup, object layouts, and both stages of table-alias resolution.
They reject forwarding bodies, duplicate providers, and the old scoped `ProfileValue` imports.
The earlier table checks require the original 22 table aliases plus these four exact canonical aliases.
Final shared Debug and Release archive checks pass.
The canonical profile-table and TAPI startup regression checks pass in both configurations.
The existing constructor's compiled-readable checks pass against both shared object directories.
The profile-file-open, file-operation, startup-provider, and command-line regression checks also pass against both shared archives.

This change closes only these four profile boundaries.
Other RTS imports remain. The full native registry still requires three undefined and unsized pool anchors.
No runtime fixture or native profile-registration path runs for this change.
All other unresolved networking storage views remain unchanged.

## Native task callback registration

The networking total is now 404. Four complete RTS functions add 64 instruction bytes and sixteen native instructions.
This change adds no data owner.

| RTS address | Bytes | Actual exported function | Existing pointer owner |
| --- | ---: | --- | --- |
| `10014690` | 16 | `replaceInServerFct` | `1002BB94` |
| `100146A0` | 16 | `replaceInBackgroundFct` | `1002BB98` |
| `100146B0` | 16 | `replaceInForegroundFct` | `1002BB9C` |
| `100146C0` | 16 | `replaceBgRequestFGActionFct` | `1002BBA0` |

The actual global export names now have source bodies in `rts_task_callbacks.cpp`.
Four ordinary declarations replace their import declarations in `runtime/rts.h`.
The existing runtime adapters remain unchanged and uncounted.
The task scheduler uses these adapters to install callbacks and restore the previous callbacks.

Each function first reads the incoming pointer from its argument slot.
Then it reads the old pointer, stores the incoming pointer, and returns the old pointer through EAX.
Each pointer occupies a complete DWORD. No function calls a callback or converts a callback result to a Boolean value.
The source uses volatile accesses for the native argument and pointer-slot memory order.
Function-pointer casts retain all pointer bits between the existing callback declarations.
Four compile-time size checks require the native four-byte pointer ABI.
These accesses add no host atomics or memory barriers.

The four writable pointer owners already belong to `physics/rts_custom_memory_data.cpp`.
Their native initial values reference the existing three predicate defaults and the existing empty dispatcher.
This change adds no replacement default callback, duplicate pointer object, or host constructor.
The existing heap and file consumers retain those same canonical owners.

The evidence directory is `.local/network/task-callbacks`.
Fresh Main and Support Ghidra exports terminate with exit code zero, complete markers, and successful saves.
Both project leases are released.
The original proof covers every instruction byte, all four decorated export identities, and all four Main import-slot identities.
Four complete Main thunks add 24 evidence bytes.
Two complete scheduler callers add 179 evidence bytes.
Together, these supporting functions contain 45 instructions and add no recovered-body count.

Private Debug and Release compilations pass with frame pointers enabled.
The current proofs cover complete function bytes, pointer widths, memory order, caller cleanup, and the unchanged old-pointer return.
They also cover all four complete runtime adapters and eight actual scheduler call relocations.
The proofs require the existing canonical pointer owners and reject the four old scoped import references.
The shared Debug and Release archive checks pass.
The canonical memory-data, default-callback, release-path, and profile-binding regressions pass in both configurations.
The prior Release proof now checks complete native-mapped inline paths instead of requiring calls that the compiler removes.
That bounded check covers sixteen complete current function sections, 664 instructions, and their exact canonical relocation graph.

No runtime fixture runs. Native callbacks, thread interleavings, heap dispatch, and hardware paths remain unrun.
All other unresolved native providers and unsized storage views remain unchanged.

## Native runtime startup and shutdown

The networking total is now 410.
Six complete RTS bodies add 893 instruction bytes, 296 native instructions, and 25 native calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10012F70` | 6 | `rtsGetHandle` |
| `10012F80` | 408 | `rtsBegin` |
| `10013120` | 72 | CPU feature detection |
| `10013170` | 327 | Native startup options |
| `10013300` | 39 | Remove one command argument |
| `10013330` | 41 | `rtsEnd` |

The startup frame contains one DWORD count, 64 pointers, 128 token bytes, and 1024 command bytes.
Its complete size is 1412 bytes. The source does not initialize the unused frame fields.
The parser retains the native signed-byte comparison, quote state, separators, pointer stores, and final count store.
The original parser has no token-count or token-buffer limit. The source adds no replacement limit.
The argument-removal body writes the count before it reads the index and array argument slots.
Its forward DWORD copies retain the native overlap behavior and full EAX index result.

The option processor reuses the canonical profile-prefix comparator at `10018240`.
It retains the four error-device choices, both debug-memory destinations, the default options filename, and the actual profile loader boundary.
Error-device calls supply complete native DWORD constants. The unresolved callee consumes their low byte.
The original option body has 66 metadata bytes and seven padding bytes after its 327 instruction bytes.
The metadata contains five code pointers and 46 selector bytes. These bytes add no data-owner count.
The original physical envelope is 400 bytes.

Startup retains the real executable-path API and the native current-directory boundary.
It preserves each failure path and its original cleanup calls.
The memory argument reload uses the complete incoming DWORD slot after file startup.
The handle reload uses the incoming pointer slot after the canonical `rts_ProfileManager_Begin` call.
Both current configurations retain these reads with normal stack protection.
Shutdown clears the handle only after all five native cleanup calls.

CPU detection clears three BYTE flags before the actual `CPUID` instruction with EAX equal to one.
It sets only the native MMX, SSE, and SSE2 bits, then returns the original CPUID EAX result.
A small assembly block retains this instruction order. The compiler intrinsic moved one flag clear after CPUID during private inspection.
The remaining CPU logic uses C++.

Ten complete writable owners add 87 bytes.
The loader-zero handle DWORD and three feature BYTEs occupy seven bytes.
Six terminated literals occupy 80 bytes: `.`, `-ke`, `-km`, `-kp`, `OPTIONS.INI`, and the original options message.
Complete native reads, writes, references, bytes, and section permissions support these owners.
The command, executable-path, directory, debug-memory, and `ProgramProfile` storage views remain undefined and unsized.
No partial buffer or replacement profile object enters the source.

The Main startup and shutdown names select their canonical RTS bodies through two exact linker aliases.
Both aliases preserve the cdecl argument slots and DWORD return layout.
They replace two documented uncounted forwarding functions and add no recovered-body count.
This also removes the inherited Debug bridge's BYTE narrowing of the third argument.
The six-byte handle getter import thunk supplies identity evidence without another forwarding body.

The evidence directory is `.local/network/runtime-startup`.
Fresh Main and Support Ghidra exports terminate with exit code zero, complete markers, and successful saves.
Both project leases are released.
The original check covers every instruction byte, the complete option metadata, exact Main import slots, and actual RTS export identities.
Complete supporting functions add 2265 evidence bytes and 677 instructions without another recovered-body count.
Private Debug and Release compilations and whole-function static checks pass with frame pointers enabled.
The checks cover exact signatures, caller cleanup, branch bounds, canonical relocations, incoming argument slots, and complete data owners.
Shared Debug and Release archive checks pass with six unique function providers and ten unique data owners.
The prior profile-binding and task-callback checks pass in both configurations.
The application import-bridge check also passes for all fifteen scoped native import entries.

Thirteen native startup backends remain genuine unresolved providers.
No runtime fixture, CPUID call, native startup call, file operation, profile operation, or hardware path runs for this change.

## Native memory startup and shutdown dispatch

The networking total is now 414.
Four complete RTS bodies add 200 instruction bytes, 56 native instructions, six calls, and four tail branches.
This change adds no data owner or unresolved dependency.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `1000C3C0` | 41 | `memBegin` |
| `1000C3F0` | 31 | `memEnd` |
| `1000C330` | 66 | Memory startup through the dispatcher |
| `1000C380` | 62 | Memory shutdown through the dispatcher |

The direct predicate runs before the dispatch predicate.
Both predicates use their low-byte nonzero result, not equality with one.
The direct startup path reads the complete incoming DWORD argument after the predicate call.
It preserves the complete result from the canonical direct heap initializer at `1000BF10`.
The direct shutdown path uses the canonical heap shutdown body at `1000BF40`.

Each dispatched path supplies a complete 32-byte frame.
The first DWORD remains undefined until the callback writes it.
Six DWORD zero stores precede the operation store, which selects operation one or two.
The dispatcher receives the canonical callback at `1000C110`, the output address, and the operation address.
Startup returns the complete output DWORD. Shutdown does not read that word.
The source retains the existing predicate pointers and dispatcher pointer at `1002BB9C`, `1002BB98`, and `1002BBA0`.

The evidence directory is `.local/network/memory-startup`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
The static proof covers every native instruction byte and three complete canonical dependencies.
Private Debug and Release compilations and whole-function checks pass with frame pointers enabled and normal stack protection.
The checks cover complete signatures, caller cleanup, branch bounds, canonical relocations, predicate order, argument width, and both complete operation frames.
The Release check also covers both complete inline dispatcher paths.
Shared Debug and Release archive checks pass with four unique lifecycle providers.
The checks require the three existing callback and heap providers and all three existing pointer owners.
The prior runtime-startup checks pass in both configurations with the two new canonical lifecycle providers.

These bodies close two actual dependencies of runtime startup and shutdown.
Eleven native startup backends and all five unsized storage views remain unresolved.
No runtime fixture, native memory call, callback, heap operation, or original binary runs for this change.

## Native file startup and shutdown

The networking total is now 422.
Eight complete RTS bodies add 283 instruction bytes, 83 native instructions, and nine calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10005B60` | 144 | `fileBegin` |
| `10005DD0` | 82 | `fileEnd` |
| `10007A00` | 19 | Clear the open-file pool |
| `10007A20` | 27 | Read all open-file pool flags |
| `10007A60` | 1 | Stop the native file log |
| `10007A70` | 3 | Read the native file-log predicate |
| `10007A80` | 1 | Write the native file log |
| `10012EE0` | 6 | `GetMainCommandString` |

Startup rejects a nonzero started flag before it clears the pool.
It copies the executable-path bytes, including the terminator, into the existing start-directory view.
The backward character search retains a separator at offsets zero, one, or two.
Only a larger signed offset causes a terminator store.
The directory-change result does not determine success. The complete drive-query result must equal one.
Startup reads the drive BYTE after that query.
Then it writes the colon, the terminator, the drive letter, and the started flag in native order.

Shutdown requires the started flag to equal one.
The original log call receives the existing log-name view and the complete closing-message literal.
Shutdown reloads the handle after the original log and stop-log calls.
It closes that handle through the existing canonical file provider before it clears the handle.
Then it scans the pool and clears the started flag.
The source adds no failure cleanup that the original lacks.

The pool helpers process twenty packed slots, each with one DWORD pointer and one BYTE flag.
Pool clearing writes each flag before its pointer.
The release predicate reads all twenty flags, even after it finds a flag equal to one.
The native log and stop-log bodies each contain only `RET`.
The native log predicate clears AL and returns.
These complete native bodies are not placeholder implementations. The private proof covers their complete bytes.

The RTS backward-search body at `100171E0` exactly matches the existing Main body at `006C5B20`.
All 39 bytes match, including both scans, the late BYTE argument read, direction-flag restoration, and caller cleanup.
An exact cdecl alias reuses the existing canonical provider without another body or recovered-body count.
The executable-path getter returns the existing undefined and unsized native buffer.

Three complete writable owners add 22 bytes.
The loader-zero started BYTE and log-handle DWORD occupy five bytes.
The terminated `CLOSING_LOG_FILE` literal occupies seventeen bytes.
Native widths, references, initial bytes, and section permissions support these complete owners.
The pool, log name, drive prefix, start directory, primary drive, and executable-path views remain undefined and unsized.
The source creates no host pool object, path buffer, filesystem substitute, or original asset copy.

The evidence directory is `.local/network/file-lifecycle`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover exact typed providers, caller cleanup, complete branches, native call order, data widths, and late handle and drive reads.
They cover both complete pool loops, the actual RET-only log bodies, and the complete shared CRT body.
Shared Debug and Release archive builds and whole-function static checks pass.
The existing runtime-startup and profile-file-open regression checks pass in both configurations.

These bodies close the file-startup and file-shutdown dependencies of runtime startup.
The separate CRT directory change also closes the current-directory dependency.
Eight native startup backends and all five original startup storage views remain unresolved.
No runtime fixture, original binary, file operation, callback, or native startup path runs for this change.

## Native profile shutdown

The networking total is now 424.
Two complete RTS bodies add 404 instruction bytes, 146 native instructions, and fifteen calls.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `100103F0` | 265 | End the profile manager |
| `100125F0` | 139 | Erase the profile tree nodes |

Shutdown clears the existing initialized BYTE before it reads the canonical file tree.
The first pass visits the values in tree order.
Each nonnull value receives its actual virtual destructor call with the complete DWORD argument one.
Shutdown reads the next node links after that call.
It calls the canonical tree getter for each end-node comparison.

The second pass erases node storage through the recovered recursive helper.
Each erase visits the left child before it reads the right child and clears the left link.
It reads the existing node-pool guard before it clears the right link.
If bit zero is clear, it sets that bit and registers the existing native exit callback.
It reads the guard again after registration and retains the original second registration path.
The actual memory-free call precedes the count read and decrement.
Shutdown clears the root after the storage pass, including the empty-tree path.

The helper retains the captured tree and node identities across calls.
Both compiled configurations use distinct negative local slots for these captured pointers.
No new tree, node pool, callback registry, allocation provider, scalar owner, or storage view supplies this graph.
The existing canonical tree getter, guard BYTE, initialized BYTE, exit callback, exit-registration provider, and memory-free provider remain unique.

The evidence directory is `.local/network/profile-shutdown`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all fifteen complete call argument, receiver, and target tuples.
They cover caller cleanup, every compiled branch target, the exact typed field helpers, and late guard and count reads.
Bounded operand checks supplement the complete source and native instruction review. They do not claim a general integer-control-flow equivalence proof.
Shared Debug and Release archive builds and whole-function static checks pass.
The runtime-startup, canonical tree-lifecycle, and profile-binding regression checks pass in both configurations.

This graph closes the profile-shutdown dependency of runtime startup.
Seven native startup backends and all five original startup storage views remain unresolved.
No original binary, virtual destructor, callback, memory-free operation, or native shutdown path runs for this change.

## Native error-console primitives

The networking total is now 432.
Eight complete RTS bodies add 235 instruction bytes and 94 native instructions. None contains a native call.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `10004CB0` | 1 | End the error subsystem |
| `10004CC0` | 10 | Set the error-device BYTE |
| `10014FE5` | 44 | Set and clear debug memory |
| `10015011` | 6 | Read the debug-memory address |
| `100153BA` | 32 | Write attributes at a byte offset |
| `100153DA` | 46 | Write attributes at a cell coordinate |
| `10015408` | 45 | Write characters at a cell coordinate |
| `10015435` | 51 | Write characters and attributes at a cell coordinate |

Error shutdown is the actual one-byte `RET` body, not a placeholder implementation.
The device setter reads only the low BYTE of its complete incoming DWORD argument.
Its larger device-string view remains undefined and unsized.

The debug-memory setter writes the base, writes the end, and adds 4,000 to the end in native order.
It then writes 2,000 words with the native `0720h` cell value.
The entry direction flag selects a positive or negative two-byte step.
The getter returns the complete base DWORD.
Two complete writable DWORD owners retain the original `000B0000h` and `000B0FA0h` initial values.
These owners add eight bytes. The source creates no console buffer or host console substitute.

The coordinate writers retain the wrapped byte address `base + 160*y + 2*x`.
The attribute-only coordinate writer adds one byte.
The raw-offset writer uses its byte offset without that increment.
Character and attribute arguments consume only the original low BYTEs of complete caller words.
The combined writer packs the character and attribute into one WORD store.
Each writer stores before it decrements the full DWORD count. A zero count retains the original unsigned underflow path.

Five native bodies preserve every general-purpose register with `PUSHAD` and `POPAD`.
Minimal assembly shells retain that contract around readable C++ operations.
Each shell passes the actual incoming-word address and saved direction flag to its helper.
It clears the direction flag before the C++ call and restores the original direction flag afterward.
The other four writers retain their forward `MOV` store direction for both entry flag values.
The shells do not promise preservation or native equivalence of arithmetic flags.
The private proof covers both direction values, all shell instructions, complete caller cleanup, and exact helper targets.

The evidence directory is `.local/network/error-console`.
The fresh Support Ghidra export terminates with exit code zero, a complete marker, and a successful save.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover the complete composed bodies, actual argument widths and read order, wrapped addresses, store widths, and loop backedges.
They cover the complete scalar initial values and permissions. The device view remains undefined and unsized.
Shared Debug and Release archive builds and whole-function static checks pass.
The runtime-startup regression checks pass in both configurations.

The actual error-startup callback assignments identify the four recovered cell writers and the debug-memory setter and getter.
The error-startup body remains unresolved. No host formatter or callback table supplies that boundary.
Four native startup backends and all five original startup storage views remain unresolved.
No original binary, console write, native callback, or startup path runs for this change.

## Native startup option-profile storage

This batch adds seven complete RTS bodies, 927 instruction bytes, and 351 native instructions.
The networking total is now 439.

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `1000D850` | 36 | Construct an option entry |
| `1000D930` | 38 | Load an option profile |
| `1000D960` | 182 | Save an option profile |
| `1000DDE0` | 323 | Read entries into the profile list |
| `1000DF30` | 195 | Release the profile list |
| `1000E170` | 55 | Read a line and remove its first LF |
| `10017AA2` | 98 | Read a bounded line from a native stream |

Load retains the captured profile pointer and reads the actual incoming filename word after release.
The filename copy retains its native unbounded BYTE loop.
The entry constructor captures its source before it clears the first BYTE and the flag at offset `65h`.
It copies at most 100 bytes without an added terminator.

The parser retains the native 112-byte scratch layout.
Its entry pointer, link pointer, success word, and 100-byte line buffer remain adjacent in native order.
Each entry allocation requests 102 bytes. Each link allocation requests eight bytes.
The parser appends each new entry through the original linked-list rotation.
The original link-allocation failure path remains unchanged, including its possible null-head access.
No added cleanup, bounds guard, or host profile model changes that path.

Save reloads the list head after it opens the native stream.
It reloads the live cursor after each formatter call and clears the dirty BYTE only after close.
Release retains the captured entry while it frees the link and then the entry.
It reloads the profile head after those allocator calls.
The canonical native allocator, string functions, formatter, stream providers, locks, and refill provider remain unique.

The line reader removes only the first LF. It does not remove CR bytes.
The native stream reader changes the actual incoming count word after lock and on each loop.
Its EOF path compares the output cursor with a late read of the actual incoming buffer word.
The terminating zero retains the original BYTE read before the zero store.
Explicit call boundaries and negative local captures prevent compiler reuse of observable incoming words.

Three complete writable strings retain `wt`, `%s\n`, and `rt`, including their terminating zero bytes.
These owners add ten bytes. The program-profile view remains undefined and unsized.
No complete profile object extent or new stream buffer supplies this graph.

The evidence directory is `.local/network/options-profile`.
Both fresh Support exports terminate with exit code zero, complete markers, and successful saves.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover full native bytes, full compiled bodies, branch targets, typed calls, argument words, captures, and scratch adjacency.
Bounded operand checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
Negative self-checks reject a changed copy count and a changed receiver identity.
Shared Debug and Release builds and whole-function static checks pass.
The shared checks retain 809 Debug instructions and 466 Release instructions across the nine composed functions.
The runtime-startup, error-console, profile-shutdown, and canonical profile-binding regression checks pass in both configurations.

This graph closes two native startup dependencies. Error startup and the native `printf` provider remain unresolved.
All five original startup storage views remain unresolved.
No original binary, native file operation, formatter, allocator callback, or startup path runs for this change.

## Native stdout formatter boundary

Three complete RTS bodies add 248 instruction bytes and 96 native instructions.
The networking total after integration is 442.
These bodies add no data owner.

| Address | Complete body | Bytes | Native instructions |
| --- | --- | ---: | ---: |
| `10017BEE..10017C2E` | Native stdout formatter | 65 | 28 |
| `1001A87A..1001A906` | Temporary stream buffer setup | 141 | 53 |
| `1001A907..1001A930` | Temporary stream buffer restore | 42 | 15 |

The function locks stream index one and uses the second record of the canonical native stream array.
It retains that stream pointer across all five calls.
It reads the actual incoming format word after the lock and temporary-buffer calls.
The formatter receives the actual variadic argument block, not a copied argument list.
The function restores the temporary buffer and unlocks the same stream before it returns the full formatter result.
Three distinct negative local slots retain the stream, temporary-buffer result, and formatter result.
No host stream, formatter, lock, or console provider replaces a native call.

Buffer setup retains the stream and buffer-slot pointers across allocator calls.
It accepts only the canonical stdout and stderr records after the native terminal check.
It updates the existing request counter before it tests the stream flags.
It stores the allocator result before it tests that result, then reads the live buffer slot again on success.
Allocation failure retains the native two-byte fallback inside the stream record.
Allocation success retains the 4096-byte buffer, field-store order, and WORD flag update.

Buffer restore reads the actual incoming enable word before it reads the stream word.
It tests the high flag BYTE, calls the canonical flush provider, and clears that BYTE with the original mask.
It retains the native DWORD reads before it clears buffer size, cursor, and base, in that order.
The temporary-buffer slot array remains an undefined, unsized view. No invented buffer allocation or array owner supplies it.
The terminal check, allocator, flush provider, stream array, and request counter remain unique canonical dependencies.

The evidence directory is `.local/network/error-startup`.
The fresh Support export terminates with exit code zero, a complete marker, and a successful save.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all 248 native bytes, all 96 native instructions, and each complete compiled body.
They cover 254 Debug instructions and 144 Release instructions.
Complete straight-line abstract traces bind the five calls and all ten DWORD arguments.
They also cover the late format read, actual argument-block pointer, captured identities, result retention, and caller cleanup.
Bounded buffer operand checks bind all three dependency calls, stream indexes, captures, allocation size, flag widths, and field-store order.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
Negative self-checks reject a changed stream index, argument-block address, and allocation size.
Shared Debug and Release builds and whole-function static checks pass.
The shared archive contains one exact definition of each new body and each existing canonical dependency.
Runtime-startup, options-profile, console, profile-shutdown, canonical profile-binding, and complete stream-formatter regression checks pass in both configurations.

Error startup remains the only unresolved native startup backend.
Its custom callback and formatter graph remains under inspection and adds no recovered count here.
All five original startup storage views remain unresolved.
No original binary, native stream operation, formatter, lock, or startup path runs for this change.

## Native error-startup closure

This graph adds 37 complete RTS bodies, 1,786 instruction bytes, and 604 native instructions.
The networking total after integration is 479.
Fourteen bodies are genuine one-byte RET callbacks. No approximate callback supplies a recovered count.

| Native range | Complete body | Bytes |
| --- | --- | ---: |
| `10004CD0..10004E84` | Error startup | 437 |
| `10014E90..10014FE4` | Custom register formatter | 341 |
| `10015018..1001503A` | Console formatter front | 35 |
| `1001503B..10015055` | Offset formatter front | 27 |
| `10015056..1001507F` | Coordinate formatter front | 42 |
| `10015080..100150BA` | Coordinate and attribute formatter front | 59 |
| `100150BB..100150D5` | Buffer formatter front | 27 |
| `10015345..10015376` | Window setup | 50 |
| `10015377..100153B9` | Window clear | 67 |
| `10015325..10015344` | Cursor and legacy register setup | 32 |
| `10004ED0..10004F0C` | Debugger formatter | 61 |
| `10016E7C..10016ECC` | Argument-block buffer formatter | 81 |
| `100150D6..1001510B` | Console output handler | 54 |
| `1001510C..10015126` | Offset output handler | 27 |
| `10015127..10015142` | Attribute output handler | 28 |
| `10015143..10015148` | Raw output handler | 6 |
| `10015149..10015162` | Uppercase hexadecimal converter | 26 |
| `10015163..1001517E` | Lowercase hexadecimal converter | 28 |
| `1001517F..100151AC` | Unsigned decimal converter | 46 |
| `100151AD..100151E6` | Signed decimal converter | 58 |
| `100151E7..10015240` | Signed wide decimal converter | 90 |
| `10015241..10015288` | Unsigned wide decimal converter | 72 |
| `10015289..100152D6` | Character and line output | 78 |

The fourteen RET addresses are `10015017`, `10004F10`, `10004F20`, `10004F30`, `10004F40`, `10004F50`, and `10004F60`.
They also include `10004F70`, `10004F80`, `10004F90`, `10004FA0`, `10004FB0`, `10004FC0`, and `10004FD0`.
Each current body retains the exact single `C3` byte.

Startup writes the sixteen real callback slots in native order.
It retains the unbounded device copy into the actual four-byte stack scratch and the final ECX pop.
The `A`, `C`, `F`, and `N` selectors retain modes one, three, two, and zero, including lowercase forms.
The full physical envelope contains 437 code bytes, 66 selector bytes, and nine padding bytes.
The canonical Windows-version provider and the late callback getter control the original fourteen debugger substitutions.

This public startup path uses the normal x86 cdecl requirement that the direction flag (DF) is clear.
The native caller at `10012F80` already uses `REPNE SCASB` without `CLD` before its error-startup call at `100130B9`.
The recovery does not claim arbitrary DF-set behavior for that normal cdecl entry or its canonical version dependency.

The custom formatter retains its actual 192-byte buffer and adjacent four-byte argument cursor in the native `0xC4` frame.
Unbounded output can overwrite that cursor. No added bound or copied argument list changes this behavior.
Each argument path retains the cursor update before the argument read.
The handler and context words remain late reads after the output length check.
The wide converters retain the native high-word and low-word order through the indirect argument pointer.

Register-save shells connect readable C++ operations to the actual custom register interfaces.
The bridge retains the real formatter EBP, all specified general-register outputs, and each supported DF transition.
Its callback domain contains the actual numeric, character, cursor, and four output handlers. Those handlers have no native stack arguments.
The saved ESP word is bookkeeping. `POPAD` does not restore it.
No arbitrary callback-stack, arithmetic-FLAGS, or SIMD-register equivalence is claimed.
The uppercase converter retains the actual `DAA`, `ADD`, and `ADC` instructions and partial EAX writes.
The raw output handler retains the complete six-byte `CLD` and `REP MOVSB` body.

Window setup reads all three incoming low BYTEs before its first global store.
Window clear retains the eight-bit row-count wrap and its original zero-count case.
It clears DF on entry and exit, then reloads the start row before the cursor call.
Character output retains LF, CR, unsigned column bounds, row wrap, and the reverse order of the eighty WORD clears.
The cursor body retains its legacy partial-register setup. The native body contains no `OUT` instruction.

Debugger output retains the actual 256-byte native stack buffer and actual variadic argument-block address.
It captures the actual Windows import once after formatting and uses that same pointer for both output calls.
The argument-block formatter initializes only four fields of the canonical 32-byte stream.
It retains the BYTE read before the terminating zero and the original flush fallback.
A negative local slot retains its full result across that fallback call.
No host formatter, host console, or replacement callback supplies this graph.

Seventeen complete DWORD scalars and one two-byte line ending add eighteen owners and seventy bytes.
The callback hole at `1003BD54` remains outside this ownership scope.
The window fields, hexadecimal lookup, and suppression flag remain undefined, unsized views.
The five original startup storage views also remain unresolved.

The evidence directory is `.local/network/error-startup`.
The fresh Support exports terminate with exit code zero, complete markers, and successful saves.
The Support project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover every native byte and instruction boundary and each complete compiled body, including composed helper bodies.
They cover 1,762 Debug instructions and 1,200 Release instructions.
Exact operand checks cover the register bridge, native arithmetic islands, variadic fronts, thirty callback stores, and full selector tables.
Bounded helper checks cover argument words, captures, cursor adjacency, decimal modes, field widths, and result retention.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
A negative self-check rejects a changed bridge offset after the extra flag save.
Shared Debug and Release builds and whole-function static checks pass.
The shared archive retains one exact definition of each new body, each scalar owner, and each canonical dependency.
The previous stdout formatter and both temporary-buffer checks pass in both configurations.
Runtime-startup, console, options-profile, product-version, profile-shutdown, and complete stream-formatter regression checks also pass in both configurations.

This graph closes the last unresolved native startup body backend. Unresolved storage does not gain a fabricated owner.
No original binary, native output, callback, formatter, or startup path runs for this change.

## Native external transfers and discovery APIs

Five complete Main bodies add 511 instruction bytes and 178 native instructions.
The networking total after integration is 484.
These bodies add no data owner.
All nineteen undefined networking views retain their unsized declarations.

| Native range | Complete body | Bytes | Native instructions |
| --- | --- | ---: | ---: |
| `005C3760..005C37EE` | External-payload transfer submission | 143 | 52 |
| `005C3870..005C38A3` | Transfer-tag availability query | 52 | 22 |
| `005CD240..005CD281` | Discovery payload setter | 66 | 25 |
| `005CD2C0..005CD33E` | Discovery request producer | 127 | 38 |
| `005CD370..005CD3EA` | Discovery response reader | 123 | 41 |

The transfer submitter captures the original context before its first call.
It replaces the actual incoming context word with the descriptor pointer before the head call.
Its final head advance reloads that actual word after the counter and tag calls.
The record pointer remains a separate captured identity.
The function reads all three payload words before its first record store.
It reads the flag BYTE after the counter call and retains the native field-store order.

The availability query retains its captured context across the head call.
A small assembly call preserves the complete incoming identifier DWORD for the canonical BYTE consumer.
The query requires a nonnull head and the absence of a matching tag.
It does not dequeue a transfer.
The query and response reader return only AL. They make no additional upper-EAX promise.

The payload setter rejects unsigned counts of 255 or more.
It copies forward DWORDs, then bytes, before it stores the discriminator and payload size.
Its public cdecl entry requires a clear direction flag, as the native copy does.
The request producer retains a 36-byte scratch frame around the 34-byte ring element.
It reads both input records after the availability call and stores the final port as a WORD.
No copied argument block or host queue replaces the native storage.

The response reader requires more than 36 queued bytes under the original signed comparison.
It reads two 16-byte address records, then captures the live length pointer for the four-byte read.
It reads the length through that captured pointer after the third call.
The maximum count remains a late incoming DWORD read.
An accepted length selects the late payload pointer and the final read.
An excessive length advances the native tail instead, without an added bounds rule.

The canonical ring providers, context tag provider, transfer matcher, and interrupt counter remain the actual dependencies.
Existing complete context records, discovery descriptors, request storage, and payload storage supply all data.
No duplicate provider, host transport, or inferred owner supplies this graph.

The evidence directory is `.local/network/session-frontier`.
The fresh Main export terminates with exit code zero, a complete marker, and a successful save.
The Main project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all 511 native bytes, all 178 instruction boundaries, and each complete compiled body.
They retain 431 Debug instructions and 257 Release instructions, including four address helpers.

Bounded native and compiled instruction traces bind the real call arguments, memory reads, stores, captures, and return values.
Five scenarios per body include empty queues, accepted and excessive lengths, zero copies, rejected counts, and signed-negative inputs.
Seven actual Main import thunks retain their RTS export identities.
Negative checks reject a stale descriptor capture, a changed copy mask, and a changed response span.
These checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.

All nine actual callers retain the complete DWORD argument cleanup and consume only AL.
The private checks bind those call targets and the following native `TEST AL,AL` instructions.

Shared Debug and Release builds and whole-function checks pass.
Each new body and each canonical dependency retains one exact archive definition.
Ring, session-queue, transfer-submission, transfer-matcher, discovery-startup, and discovery-tick regression checks pass in both configurations.
No original executable, native queue operation, transfer, discovery path, or recovered function runs for this change.

## Native loopback transport

This batch adds 29 complete Main bodies, 1,960 instruction bytes, and 502 native instructions.
The networking total becomes 513 after integration.
The complete native dispatch table has 21 slots and occupies 84 bytes.
Its final name slot follows the existing 80-byte common prefix.
No other transport table changes its type or extent.

| Native entry or ranges | Complete body | Bytes |
| --- | --- | ---: |
| `005CEEB0` | Parameter validation and startup flags | 148 |
| `005CEF50` | Stop flag | 8 |
| `005CEF60` | Client construction | 422 |
| `005CF110` | Client release | 15 |
| `005CF120` | Canonical core server-channel construction | 405 |
| `005CF2C0` | Server release | 15 |
| `005CF2D0` | Name getter | 6 |
| `005CF2E0` | First floating parameter | 7 |
| `005CF2F0` | Second floating parameter | 7 |
| `005CF300` | Progress predicate | 28 |
| `005CF320` | State getter | 10 |
| `005CF330` | Send capacity | 19 |
| `005CF350` | Receive size | 17 |
| `005CF370` | Send interval | 17 |
| `005CF390` | Receive interval | 22 |
| `005CF3B0` | Header writer | 40 |
| `005CF3E0` | Header reader | 144 |
| `005CF470` | Send-buffer getter | 24 |
| `005CF490` | Receive-buffer getter | 24 |
| `005CF4B0` | Begin state | 14 |
| `005CF4C0` | Close state | 14 |
| `005CF4D0` | Forced close state | 14 |
| `005CF4E0` | Readiness predicate | 87 |
| `005CF540` | Send submission | 27 |
| `005CF560` | Receive transfer | 153 |
| `005CF600..005CF615`, `005CF620..005CF6C8` | First tick | 191 |
| `005CF6D0` | Genuine return-only second tick | 1 |
| `005CF6E0` | Alternative-context search | 61 |
| `005CF720` | Primary-context filter | 20 |

The first tick has two code ranges, not one contiguous 191-byte range.
Ten native NOP bytes at `005CF616..005CF61F` remain excluded from its code count.
The checks bind every selected instruction boundary and every internal branch target.
The existing core declaration and actual callback bind directly to `005CF120`.
No alias, proxy, or second server constructor supplies that dependency.

Nine complete data owners occupy 129 bytes.
Both socket objects use the existing 12-byte native object layout and complete three-word constructor writes.
The four parameter cells retain their actual typed producers and references.
The checks compare complete native and compiled initial images, writable storage, owner extents, and dispatch relocations.

| Native owner range | Storage | Bytes |
| --- | --- | ---: |
| `00F5C234..00F5C23F` | Server socket object | 12 |
| `00F5C240..00F5C24B` | Client socket object | 12 |
| `00753E38..00753E8B` | Complete dispatch table | 84 |
| `00753E8C..00753E8F` | Signed server frequency | 4 |
| `00753E90..00753E93` | Server packet size | 4 |
| `00753E94..00753E97` | Signed client frequency | 4 |
| `00753E98..00753E9B` | Client packet size | 4 |
| `00F5C94A` | Started BYTE | 1 |
| `00753FBC..00753FBF` | Complete terminated `MEM` string | 4 |

The backing records at `00F5BC00` and `00F5C288` remain undefined, unsized views.
Observed accesses establish only a `0x633`-byte lower bound for each record.
They do not establish complete allocation extents, array strides, or new owners.
The nineteen prior undefined networking views remain unchanged.

The receive path captures both buffers before the actual peer-state virtual call.
It reloads the pending record after that call and copies forward DWORDs, then bytes.
It reads the actual incoming output-pointer word between these two copy stages.
It reloads the live length before it clears the pending BYTE and stores the output length.
The public cdecl copy entry requires a clear direction flag, as the native entry does.

The readiness predicate keeps signed division, including zero-divisor and signed-overflow faults.
The first tick retains its actual incoming-word rewrite and independent receiver identity.
Its server and client branches preserve their different descriptor reload positions around the peer-flag clear.
Both constructors retain late output-word reads and repeated live descriptor loads.
The header reader retains complete DWORD reads before its 16-bit masks.

The evidence directory is `.local/network/loopback`.
The fresh Main export completes with exit code zero and a successful save.
Private Debug and Release compilation and complete native/compiled static checks pass.
Bounded instruction traces compare 652 native and compiled scenario pairs in each configuration.
Four receive scenarios overwrite the actual incoming output-pointer word during the DWORD copy.
The checks also compare actual incoming words, ordered memory events, exact call arguments, and AL or DWORD results.

Negative checks reject a changed field byte, copy operation, and branch direction.
These checks supplement the complete source and native instruction review.
They do not claim general integer-control-flow equivalence or arbitrary direction-flag inputs.

Shared Debug and Release builds and complete static checks pass.
Every new body, complete owner, and canonical dependency retains one exact archive definition.
Five affected regression pairs pass for session APIs, transfer startup, transfer matching, discovery startup, and ring providers.
The discovery chain also checks its tick providers.
No original executable, loopback transfer, callback, or recovered runtime path runs for this change.

## Serial transport and server selection

This batch adds thirty-seven complete bodies, with 3,559 native code bytes, 1,164 instructions, and sixty-four calls.
The networking total becomes 550 bodies.
Each source body records its original address. Complete native boundaries and instruction evidence remain in `.local/network/serial-frontier`.

| Source unit | Bodies | Native bytes |
| --- | ---: | ---: |
| `serial_selector.cpp` | 1 | 72 |
| `serial_dispatch.cpp` | 17 | 487 |
| `serial_startup.cpp` | 2 | 353 |
| `serial_create.cpp` | 3 | 541 |
| `serial_open.cpp` | 2 | 715 |
| `serial_exchange.cpp` | 11 | 941 |
| `serial_probe.cpp` | 1 | 450 |

The server selector at `005C35A0` retains its four native branches and actual incoming configuration-word replacement before each tail jump.
The serial path retains device probing, configuration, pool acquisition, event creation, opening, connection phases, identity exchange, header updates, and dispatch.
Configuration failures retain their partial structure writes, timeout restoration, and handle cleanup.
The source adds no bounds repair, cleanup substitute, or replacement transport behavior.

The probe replaces its actual first incoming word with the handle, then reloads that word after output stores.
Opening reloads its actual receiver and configuration words after the corresponding callbacks.
Creation reads its actual output word between the DWORD copy and final byte copy.
The receive tick preserves a separate receiver capture while its actual incoming word becomes the receive-length output.
Explicit slot access prevents optimized stack protection from redirecting these operations into hidden parameter copies.

The second tick contains `005CB9D0..005CB9E5` and `005CB9F0..005CBB13`.
Ten intervening NOP bytes remain excluded from its 314 code bytes.
The completion forwarder retains its native tail frame and actual argument-word replacement.
Both parameter getters retain their full x87 returns.
Their separate native literals at `006F797C` and `006F7980` reuse the canonical `5.0f` owner only after read-only, byte, and reference checks.
Each original literal has one read reference and no exposed address identity.

Sixteen complete logical owners add 401 bytes.
They include four twelve-byte objects at `00F575B4`, four forty-nine-byte device records at `00F5A120`, and the twenty-one-slot table at `00753A50`.
The remaining owners are the started byte, disabled and count DWORDs, eight terminated COM names, identity text, and format text.
Complete images, writable permissions, producer bounds, references, and all twenty-one callback identities pass their private checks.
The backing view at `00F575E8` and name-cache view at `00F5A1EC` remain undefined and unsized.
No backing allocation follows merely from the observed record stride.

Complete source and native instruction review passes. Private Debug and Release compilation and whole PE, Ghidra, COFF, and ABI checks pass.
Each configuration passes 560 bounded native/compiled trace pairs and four real compiled-row mutation checks.
The traces cover incoming words, copy-driven aliases, callback arguments, field widths, branches, configuration failures, and cleanup order.
The mutation checks reject a changed buffer byte, callback slot, disabled branch, and window argument.
These checks do not prove general integer equivalence, arbitrary direction-flag inputs, or runtime success.
No original executable, serial device, callback, or recovered runtime path runs.
Shared Debug and Release builds and complete serial proofs pass, with one exact body, owner, and canonical dependency definition per archive.
Nine affected Debug and Release regression pairs pass, including the loopback, session, transfer, discovery, ring, and TAPI paths.
The existing Debug communications-frame identity and phase guards also pass.

### Internet client construction and transport selection

Seven complete bodies add 1,257 native bytes and 371 instructions. The networking total becomes 557 bodies.

| Address | Function | Bytes |
| --- | --- | ---: |
| `005C4CE0` | Internet client construction | 1098 |
| `005C7D20` | Internet started-byte view | 6 |
| `005C51E0` | Internet client release | 15 |
| `005C34F0` | Client transport selector | 72 |
| `005C3550` | Client release selector | 56 |
| `005CA9F0` | Serial release tail | 5 |
| `005C88F0` | TAPI release tail | 5 |

The constructor retains both socket families, configuration copies, RAS fields, option packets, failure paths, and cleanup order.
The selectors retain all four transport routes and reuse existing canonical providers.
New tables, configuration records, and state views remain undefined and unsized. No new data owner enters the count.

Two existing bodies also receive evidence-backed corrections, without added body counts.
The 105-byte address builder at `005C6BB0` retains native overlapping reads, stores, and late port capture.
The 226-byte socket opener at `005C6DD0` retains option `10h`, late output capture, and its overwritten incoming address word.
Both functions retain separate frames when optimized. Their actual incoming words remain available through explicit stack views.

Private evidence remains in `.local/network/internet-frontier`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, provider, and calling-convention checks pass.
Each configuration passes 576 bounded native/current instruction comparisons and six changed-instruction rejection checks.
Seven existing WinSock fronts retain their original import ordinals and argument cleanup.
Port comparisons cover the consumed low sixteen bits. Unspecified local socket-address padding is excluded, but initialized bytes remain checked.
These checks do not prove arbitrary stack aliases, general integer equivalence, or runtime success.
No original executable, socket provider, device, or recovered runtime path runs.
Shared Debug and Release builds and complete primary proofs pass, including unique canonical archive providers.
The serial, loopback, release, discovery, lifecycle, factory, address, handshake, and pool regression pairs also pass.

### Client session activation

Eleven complete bodies add 746 native bytes and 228 instructions. The networking total becomes 568 bodies.

| Address | Function | Bytes |
| --- | --- | ---: |
| `005BADB0` | Activate a client session | 208 |
| `0055AAD0` | Copy the client config | 23 |
| `00574000` | Reset the client view | 29 |
| `00563100` | Initialize client records | 188 |
| `005AA340` | Initialize remote client records | 31 |
| `0055AC30` | Reset client transitions | 17 |
| `0055A5B0` | Set the background request | 10 |
| `0055A4F0` | Set the background phase | 167 |
| `0061F420` | Read the active-view state | 15 |
| `00624730` | Start a view phase | 28 |
| `00624750` | End a view phase | 30 |

The activation body includes both `005BADB0..005BAE6E` and `006262D0..006262E0`. The gap adds no code bytes.
Native event row 56 at `00752530` contains mask one and the activation callback.
The registered dispatcher at `005BAD80` reads this indexed mask and callback. The dispatcher remains evidence only, not another recovered body.

The activation body retains transport selection, context acquisition, failure cleanup, record initialization, task startup, phase changes, and revision updates.
Its actual incoming config word becomes the transport pointer. A separate capture retains the original config pointer.
The two task getters share a five-word pending argument packet with session startup and the phase setter.
The packet retains both FLOAT output overwrites and late input and context reads.
The phase setter captures its actual input word only after the first view callback.

Client initialization retains all forty-eight sparse records and the existing canonical auxiliary initializer at `0059FA90`.
It retains all five floating-point instructions for the task rate and reciprocal step.
Eighteen new address views remain undefined. No new data owner enters the count.

Private evidence remains in `.local/network/session-activation`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, and typed-interface checks pass.
Each configuration passes 253 bounded native/current instruction comparisons, including 121 phase cases, full record writes, input aliases, and callback changes.
Seven changed compiled instructions fail the same comparisons. They affect a late read, input word, FLOAT slot, stride, result, branch, and request word.
Numeric initializer comparisons use only exact reciprocal rates one and minus one. Separate checks retain the complete floating-point instruction stream and operands.
Public cdecl copy entries require the standard clear direction flag.
These checks do not prove general integer or floating-point equivalence, arbitrary physical frame identity, or unspecified returns from void functions.
No original binary, socket provider, device, or new runtime fixture runs.
Shared Debug and Release builds and complete activation proofs pass, with one exact canonical body and dependency provider per archive.
The Internet, serial, loopback, socket-release, and discovery-startup regression pairs also pass.

### Server transport attachment and discovery activation

Ten complete bodies add 700 native bytes and 246 instructions. The networking total becomes 578 bodies.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `004FA790..004FA88A` | Attach server transports | 251 |
| `004FA760..004FA78B` | Reset the server context record | 44 |
| `005BAEA0..005BAF10` | Activate discovery adapters | 113 |
| `005C7D80..005C7D9A` | Read the IPv4 adapter count | 27 |
| `005C7E20..005C7E63` | Copy an IPv4 adapter address | 68 |
| `005C7EA0..005C7EBA` | Read the IPX adapter count | 27 |
| `005C7F80..005C7FE7` | Copy an IPX adapter address | 104 |
| `005BAE70..005BAE8B` | Submit a client activation packet | 28 |
| `005BAE90..005BAE9D` | Close the client activation context | 14 |
| `005BAF20..005BAF37` | Stop activation discovery | 24 |

Message kind five reaches attachment through the native dispatcher at `005A74F0`, with the call at `005A75FF`.
Native event rows 57 through 60 select the four lifecycle and discovery callbacks.
The dispatcher and larger server-start event remain evidence only, not recovered bodies in this batch.
The source reuses canonical context, selector, option-copy, transfer, discovery, and adapter providers.
One unsized read-only address view at `006F7958` remains undefined. No new data owner enters the count.

Attachment retains acquisition through the actual incoming context word and reads the config word after the mode callback.
Its index call leaves the config pointer pending for the server selector.
Discovery getters leave both arguments pending for the subsequent address-add calls.
Adapter copies retain signed bounds, wrapped address arithmetic, ordered overlapping DWORD and WORD copies, and the native fallback record.
Lifecycle bodies retain the actual-word close tail, complete submit packet, and raw or partial return paths.
The context reset requires the standard clear direction flag.

Private evidence remains in `.local/network/server-activation`.
Complete source review and whole PE, Ghidra, COFF, and typed-interface checks pass in both configurations.
Each shared configuration passes 700 bounded native/current instruction comparisons and nine changed-instruction checks.
The comparisons cover observed call packets, memory accesses, access widths, incoming words, typed results, stack cleanup, and preserved registers.
Separate guards cover negative captures, late reads, linked packets, event rows, actual caller sites, and unwanted argument-word stores.
The native caller audit limits unspecified void results to paths that discard those results.

The checks model external providers. They do not prove general integer equivalence, arbitrary physical frame identity, operating-system faults, or runtime equivalence.
No original binary, socket provider, device, or new runtime fixture runs.
Shared Debug and Release builds and complete new-body proofs pass, with unique canonical body and dependency providers.

## Client control submission

Five complete callback bodies add 159 native bytes and 59 instructions.
The networking total becomes 583 bodies. No new data owner or import enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005BB1C0..005BB1DB` | `submit_client_report_005bb1c0` | 28 |
| `005BB1E0..005BB21B` | `submit_client_external_005bb1e0` | 60 |
| `005BB220..005BB238` | `submit_client_phase_step_005bb220` | 25 |
| `005BB240..005BB258` | `submit_client_phase_select_005bb240` | 25 |
| `005BB260..005BB274` | `submit_client_close_request_005bb260` | 21 |

Native event rows 88 through 92 select these callbacks.
Their mask fields at `00752630..00752650` contain `200h`, `200h`, `1000h`, `1000h`, and `9000h`.
The dispatcher at `005BAD80` reads each mask at `005BAD94` and calls the matching target at `005BADA2`.
These observations add no event-table owner or dispatcher body count.

The report, phase, and close callbacks call the canonical transfer provider at `005C38B0`.
The external callback calls the canonical external-transfer provider at `005C3760`.
All five retain complete DWORD results and the native C calling convention.
The source adds no substitute transport.

The external callback reads the input length, adds eight with unsigned wrap, and captures the context before any payload store.
Separate forward DWORD and BYTE loops retain native overlapping-copy behavior and access widths.
The final packet uses the captured context, both zero fields, complete wrapped length, and actual destination address.
The standard calling convention requires a clear direction flag.
The destination view at `00EBBDC8` remains undefined and unsized, without a guessed capacity or extra bounds check.

Private evidence remains in `.local/network/session-control` and the fresh exports in `.local/menus/multiline-draw`.
Complete native PE and Ghidra spans, public-body COFF instructions, code relocations, typed interfaces, branches, and dependency checks pass.
The checks retain exactly four undefined canonical function and address dependencies and reject incoming-word stores.
Each shared configuration passes 1,920 bounded instruction comparisons and rejects four changed instructions.
The cases cover overlap, context aliases, wrapped lengths zero through seven, ordered accesses, call packets, full results, saved registers, and cleanup.

The two canonical providers rewrite their first outgoing argument word before their plain RET.
The bounded provider models retain that write. Neither callback exposes it through its own incoming word.
Provider internals and results remain explicit assumptions, not recovered callback substitutes.
The checks do not establish all integer states, arbitrary frame identity, operating-system faults, or runtime equivalence.

Both shared builds, unique archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, socket provider, device, or new runtime fixture runs.

## Client text submission

Eight complete bodies add 594 native bytes, 197 instructions, and fourteen calls.
The networking total becomes 591 bodies. No new data owner or import enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005BB380..005BB398` | `submit_client_kind_0d_005bb380` | 25 |
| `005BB3A0..005BB3B8` | `submit_client_kind_02_005bb3a0` | 25 |
| `005BB3C0..005BB3DB` | `submit_client_kind_05_005bb3c0` | 28 |
| `005BB420..005BB52D` | `submit_client_timed_text_005bb420` | 270 |
| `005BB530..005BB580` | `submit_client_local_text_005bb530` | 81 |
| `005B5FC0..005B602C` | `format_client_text_005b5fc0` | 109 |
| `00574370..005743A1` | `client_model_record_00574370` | 50 |
| `0055C800..0055C805` | `client_local_queue_0055c800` | 6 |

Native event rows 99, 100, 101, 104, and 105 select the five submission callbacks.
Their masks are `200h`, `200h`, `1200h`, `9200h`, and `9200h` at `00752688`, `00752690`, `00752698`, `007526B0`, and `007526B8`.
The dispatcher and imported queue thunk remain supporting evidence, not additional recovered bodies.
The local-text packet calls the canonical RTS string queue writer through its exact member-function interface.

The source retains complete results, late input reads, wrapped model indices, conditional flag reads, and signed capacity gates.
The timestamp prefix shares its native 280-byte scratch record with the timestamp and output buffer.
The formatter can write across that prefix into the timestamp bytes. The recovery retains this overlap.
The text helper trims spaces only and reads its remaining actual arguments after the first formatter call.
Seven format, model, and queue views remain undefined and unsized.

Private evidence remains in `.local/network/session-chat`, including complete exports, `audit.py`, and `review-audit.md`.
Both shared configurations pass complete native and public-body checks, typed interfaces, late-read guards, and canonical archive-provider checks.
Each shared configuration passes 384 bounded decoded comparisons and rejects nine changed instructions.
The comparisons retain ordered physical writes, external accesses, raw call words, complete results, saved registers, and cleanup.

Four disjoint format-pointer reads are excluded from the internal read trace. Their words cannot overlap the bounded prefix writes.
The formatter, context, transfer, and queue internals remain explicit provider boundaries.
Synthetic 32-byte scratch writes do not prove actual formatter output. Compiler runtime sections and final padding remain outside the public-body audit.
The checks do not establish arbitrary frames, all integer states, faults, or runtime equivalence.
Both shared builds, import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, provider, or new runtime fixture runs.

## Session state transitions

Eleven complete bodies add 1,271 native bytes and 376 instructions.
The networking total becomes 602 bodies. No new storage owner, global view, import, or substitute provider enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `00568E20..005691E0` | `SessionTransition::set_00568e20` | 961 |
| `00568C60..00568D04` | `reset_session_snapshot_00568c60` | 165 |
| `00568D10..00568D2A` | `SessionTransition::set_linked_00568d10` | 27 |
| `004ED0C0..004ED0C8` | `clear_session_object_holder_004ed0c0` | 9 |
| `004ED160..004ED175` | `release_session_object_holder_004ed160` | 22 |
| `006C4980..006C4988` | `clear_session_audio_holder_006c4980` | 9 |
| `006C4A00..006C4A15` | `release_session_audio_holder_006c4a00` | 22 |
| `00569210..00569224` | `session_square_complement_00569210` | 21 |
| `00569230..00569242` | `session_root_complement_00569230` | 19 |
| `00569250..00569258` | `session_square_00569250` | 9 |
| `00569260..00569266` | `session_root_00569260` | 7 |

The actual activation callback calls the transition at `005BB2B9`. The deactivation callback calls the linked wrapper at `005BB323`.
Those event callbacks remain unrecovered and uncounted. The transition does not replace them with a model.
C++ retains record copies, reference handling, branches, state changes, and late actual-word reads.
The copies require the standard clear direction flag. The source adds no new CLD or bounds guard.

Constructors clear and return the actual holder cell. The snapshot reuses its actual input word for both temporary references.
The release leaves retain incoming EAX on null paths and the actual result on every other path.
The snapshot's final null release returns its holder address, not an invented zero.
The duration wrapper copies raw bits without numeric conversion. The four scalar leaves retain their exact live-ST0 instruction streams.
The transition retains callback changes, repeated rate reads, actual duration words, full EAX, and native return cleanup.

Private evidence remains in `.local/network/session-events/transition`, with the native plan and exports in its parent directory.
Both shared configurations pass complete native/public/helper code, relocation, branch, typed-interface, cleanup, and native switch-data checks.
Compiler runtime sections and final padding remain excluded. The switch bytes remain in native readable, executable, non-writable storage.
Each configuration passes 374 composed comparisons and rejects eighteen decoded-instruction mutations.
Fourteen mutations change native decoded instructions. Four change decoded COFF instructions, not physical object bytes.

The comparisons compose the actual new bodies and canonical retain, release, task-rate, and integer-conversion bodies from the selected shared directory.
Fifteen function providers and the existing readonly FLOAT-one owner remain unique in both shared archives.
The trace retains ordered public accesses, access widths, argument cells, call packets, full EAX, and the x87 stack.
Only public reads of the exact immutable native switch bytes receive a read exclusion.
Returned stack-cell addresses use logical names, without an arbitrary physical-frame identity claim.

The virtual destructor remains an explicit callback boundary. Its supplied writes and raw return do not recover its implementation.
Task-rate cases use zero override and external changes between getter calls, not concurrent changes within a call.
FP cases use exact binary values and bounded integer conversion, not general x87 arithmetic, exceptions, NaNs, or rounding behavior.
Mutation rejection includes explicit stack, saved-register, or step-limit failures. Unknown-instruction errors do not count as rejection.
Arbitrary frames, all state combinations, general termination, faults, and runtime equivalence remain unproven.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The codec objects and scripts retain their saved hashes after this build.
The complete game remains unlinked. No original binary, provider, or new runtime fixture runs.

## Protected-double initialization and relocation

Six complete bodies add 1,427 native bytes, 461 instructions, and 37 direct calls.
The networking total becomes 608 bodies. The larger activation, recording, scene, input, and deactivation graphs remain incomplete.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `00550C60..00550F04` | `initialize_selected_double_00550c60` | 677 |
| `0051C850..0051CAD5` | `relocate_double_cell_0051c850` | 646 |
| `0040C050..0040C08D` | `fill_double_cycles_0040c050` | 62 |
| `0051A000..0051A011` | `selected_double_controller_0051a000` | 18 |
| `0055A690..0055A69D` | `selected_double_mode_0055a690` | 14 |
| `00557D60..00557D69` | `ProtectedDoubleConfiguration::field_00557d60` | 10 |

The real activation path calls `00550930`, which calls the new initializer at `00550951`.
Both initializer branches retain six physical scratch words, separate read orders, and actual FLOAT loads followed by DOUBLE stores.
The graph retains full two-word integrity checks, fault-counter updates, key refresh, XOR operations, and all three cell-relocation decisions.
The controller-word reload precedes cleanup of the pending unlock argument.
The final low-zero and high-minus-one stores remain ordered.

The pool reuses the canonical twelve-byte pool and bucket types without cloning the existing four-byte-cell pool.
It writes the actual incoming pointer word before each atomic operation and retains failed acquisition releases, live pool-base reads, and signed retry division.
Its replacement high-word store precedes the low-word store.
Native null replacement can fault after the preceding list insertion. The source adds no successful null fallback.
The cycle filler retains incoming EDX:EAX on zero length through a narrow entry capsule and readable loop worker.
Negative lengths retain the native signed branch and unsigned byte-loop count, not an invented early return or instruction cap.

Five writable zero-initialized owners add 6,169 bytes:

| Native range | Owner | Bytes |
| --- | --- | ---: |
| `00F6F108..00F6F113` | `protected_double_pool_00f6f108` | 12 |
| `00F6F118..00F70917` | `protected_double_storage_00f6f118` | 6144 |
| `00F72120..00F72127` | `protected_double_mask_00f72120` | 8 |
| `00F7212B` | `protected_double_ready_00f7212b` | 1 |
| `00C067D8..00C067DB` | `protected_double_selector_00c067d8` | 4 |

The complete caller at `0040BDE0` supplies three exact constructor packets with the storage base and `1800h` length.
The native pool constructor at `0040C1F0..0040C27C` writes receiver fields only at offsets zero, four, and eight.
The complete writer at `0055A6C0` supplies the actual selector DWORD store.
These support bodies add no recovered-function count.
The pool gap, unused cell tail, native neighboring owners, and COFF alignment padding do not enlarge another owner.
Views at `00C06995` and `00C055C0` remain undefined and unsized. The existing fault-counter owner remains canonical.

Private evidence remains in `.local/network/session-events/double-proposal`, including the plan, full native exports, `audit.md`, and shared commands.
The native audit checks complete PE bytes, Ghidra boundaries, normalized mnemonics, and direct targets, not every Ghidra operand spelling.
Both shared configurations pass complete public/worker/address-helper code, typed interfaces, cleanup, relocations, and reachable-flow checks.
All 461 native instructions and 1,134 Debug instructions are statically reachable.
Release reaches 660 of 661 byte-checked instructions. The remaining alignment NOP is not excluded from the byte check.
Separate compiler runtime sections and final padding remain outside this code claim.

Each shared configuration passes 180 native/current comparisons across the six new and three actual canonical bodies.
The canonical model getters and XOR body add 123 checked native bytes without new counts.
Observations retain ordered public reads and writes, widths, call packets, required results, actual incoming words, and all six scratch words.
Every interpreted return checks four distinct nonvolatile-register values against that invocation's incoming values.
The raw cycle capsule and four physical x87 conversion instructions retain exact structural guards.

Cases cover both branches, word mismatches, zero-then-nonzero fault counters, all relocations, callback changes, five buckets, contention, retries, and full lazy initialization.
Three cases compare the specified null-replacement write fault after earlier list changes. All other pairs must return normally.
Finite float cases include signed zero and the smallest positive single-precision subnormal.
Eleven decoded mutations all return normally and change observations. Nine change native rows and two change COFF rows, not physical images.

Locks and cycle values remain controlled proof boundaries, not production replacements.
The atomic schedules cover selected interference points, not arbitrary concurrency or memory-model equivalence.
FP flags, NaN payloads, general extended precision, arbitrary private-frame aliases, negative-length completion, and general termination remain unproven.
The comparisons require the normal clear-direction-flag ABI boundary.

Twelve native function providers and all five exact typed zero owners remain unique in both shared archives.
The prior transition graph retains 374 comparisons, eighteen mutations, fifteen canonical providers, and its existing readonly FLOAT-one owner per configuration.
Both codec structural checks and the unchanged-input snapshot pass after the build.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, provider, or new runtime fixture runs. The complete game remains unlinked.

## Selected session mode

Four complete bodies add 51 native bytes, sixteen instructions, and three direct calls.
The networking total becomes 612 bodies. The project total becomes 3,842.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0055A6A0..0055A6A5` | `selected_session_mode_index_0055a6a0` | 6 |
| `0055A6C0..0055A6C9` | `set_selected_session_mode_index_0055a6c0` | 10 |
| `0055A700..0055A719` | `selected_session_mode_record_0055a700` | 26 |
| `00567280..00567288` | `selected_session_kind_00567280` | 9 |

The source extends the existing selected-double unit and header. It adds no assembly, source unit, CMake entry, owner, import, or state view.
The selector retains its existing writable DWORD owner at `00C067D8`.
The mode table at `00C06995` remains an undefined unsized view.

The record getter checks the first selector read for `FFFFFFFFh`, then performs a separate second read.
The second index retains wrapped 32-bit multiplication by eight, including a second value of `FFFFFFFFh`.
The kind getter performs a signed WORD read. Its null path retains the native read fault, not a successful zero result.
The setter returns the input captured before its store, including partial overlap with its actual incoming word.
The earlier partial-EAX mode getter remains a separate, unchanged body.

The fresh PE audit binds all four complete streams to existing Ghidra address lists and physical bytes.
It records 41, two, 25, and three direct incoming edges for kind, record, index, and setter, respectively.
The actual jump at `005396C0` takes precedence over the older Ghidra call classification.
Activation event row 106 points to callback `005BB280`, which calls the kind getter at `005BB2C3` and `005BB2CD`.
That callback remains unrecovered. The two jump thunks do not enter this batch's count.

Both shared configurations pass 676 normal comparisons and twelve specified null WORD-read fault comparisons.
The nine-body graph includes the four new bodies, three unchanged selected-double bodies, and two actual canonical model getters.
Cases visit all 39 native instructions before mutations.
They retain ordered public reads and writes, access widths, full EAX, selector-read epochs, public memory, and per-call stack cleanup.
Forty setter cases cover exact and one-, two-, and three-byte overlap with five inputs and two preserved-register seed sets.

Eight native-row mutations return normally and change observations in each configuration.
Debug also passes one normal-return COFF-row mutation for a late input reload after an overlapping store.
These change decoded rows, not physical images. A separate corrupt-return assertion receives no normal-return credit.
Each return checks its actual continuation word and four distinct preserved registers.
Local instruction offsets can overlap. These checks do not establish general unique-token return provenance or arbitrary frame identity.

The full selected source unit retains complete COFF instruction, helper, compiler-code, padding, ABI, and physical relocation-field checks.
Debug covers 358 code bytes. Release covers 152.
Only the two required canonical bodies enter this code claim, with 48 Debug bytes and 23 Release bytes.
Recursive source freshness and exact selected source/header hashes also pass. No private canonical fallback supplies shared code.
The earlier six-body regression retains 180 comparisons and eleven normal-return mutations per configuration.
Its separate adapter permits only the two new canonical call names. The original proof scripts remain unchanged.

Private evidence remains in `.local/network/session-events/selected-mode-plan` and the separate `selected-mode-shared` review directory.
Before integration, all 75 frozen files retain their hashes. Afterwards, only the two planned production inputs differ and match the frozen drafts.
Both archives retain four unique new providers, the twelve earlier providers, five exact typed owners, and both ownerless views.
Both builds, import-gated Debug checks, six SafeSEH entries, codec structure, preserved codec inputs, and repository privacy pass.

The read fault is an interpreted observation, not execution of an operating-system fault or original machine code.
Controlled selector changes do not prove arbitrary concurrency. Unspecified fixture memory contains zero, not a general memory guarantee.
Private-frame aliases, general faults, all integer states, the larger model-reset pair, full activation, and runtime equivalence remain unproven.

## Default transition address

`default_session_transition_0055a610` recovers the complete body at `0055A610..0055A615`.
Its two native instructions return address `00C069D7` in EAX, then return without argument cleanup.
It does not read a pointer from that address.
The C++ body returns the address of an undefined unsized byte view as a `SessionTransition*`.
That view establishes no storage owner, initialization, or object extent.
The networking total becomes 613 bodies. The project total becomes 3,878.

Both shared library builds pass.
Static qualification binds all six original bytes, both exact compiled bodies, and their canonical address relocations.
Both archives retain one new provider and one preceding background-request getter provider.
Debug adds a balanced EBP frame. Release retains the immediate-address load and RET.
Neither form changes flags or other registers. No assembly, import, source unit, or CMake entry enters this body.
Private evidence remains in `.local/network/session-events/transition-address-v1` and the existing event exports.

Activation and deactivation retain their real pending packets across this no-argument getter.
Those callbacks remain unrecovered. Transition behavior, complete state ownership, protected frame aliases, faults, and runtime compatibility remain unproven.
No behavioral test or original code runs for this address-only body.

## Event dependency frontier

Static captures cover four complete bodies at `00504F30`, `00501A40`, `00501B00`, and `005AE3F0`.
They contain 225 bytes and 69 instruction rows. Independent inspection checks every byte and eight unchanged input fingerprints.
The scene hook tail-jumps through virtual slot eight with its original return packet.
The recycle helper reads one pointer argument and performs two ordered stores. It does not read the caller's pending `0x68` word.
Recording paths retain the actual mode reads, real allocation providers, direction-flag-dependent fills, and callback-scan tail.
Private addresses, evidence, and limits remain in `.local/network/session-events/event-provider-frontier-v1/PLAN.md`.
These bodies remain unrecovered. Compiled equivalence, ownership, provider effects, and full event behavior remain open.

### Native scene hook contract

The missing hook `00504F30..00504F3F` contains sixteen bytes and six instructions.
Four bounded CALL witnesses establish paths from activation through `00502B50` and deactivation through `005024A0`.
They do not qualify the complete caller bodies.

The hook reads the full unaligned receiver DWORD at `00B8E91D` into ECX, then tests that captured value.
The null route retains incoming EAX and EDX, zero ECX, and zero-TEST flags through plain RET.
The nonnull route reads the receiver's table into EAX, then jumps through memory at table offset eight.
That tail adds no return word.
At provider entry, the original stack packet, table EAX, receiver ECX, incoming EDX, and nonzero-TEST flags remain.
The table read and slot read remain separate fault stages.

The receipt is `.local/network/scene-hook-00504f30-contract-v1/audit-01.json`.
Its SHA-256 is `848f0215a6f81ea124135f1853cc4c5e14507dbb0189d27914b8b542d4ae23e0`.
All 24 input identities match. Thirty-four changed-input controls fail.
The fixed annotations establish neither an independent x86-semantics proof nor the unknown provider's effects.
No source, original class layout, receiver owner, slot target, normal build, runtime execution, or recovery credit follows.

### First private scene-hook match

The first readable C++ proposal emits the complete sixteen-byte hook in private Debug and Release objects.
Both instruction sections contain `8b0d0000000085c974058b01ff6008c3`.
Their sole `DIR32+2` relocation selects the undefined receiver word at `00B8E91D`.
Binding that operand reproduces the native body at `00504F30..00504F3F`.

The null route preserves ambient EAX. The nonnull route retains table EAX and receiver ECX through the memory tail jump.
The emitted instructions also retain the separate read-fault states, TEST flags, and original return packet.
Neither object adds a helper, storage owner, virtual-table definition, frame, or extra return word.
Each complete object has five sections, nine primary symbol records, and ten contiguous physical regions with combined file and section headers.
The Release `.debug$F` section and its relocation remain part of the retained object.

The compiler receipt is `.local/network/scene-hook-00504f30-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `157d9cec7e86dc840654d353f6499837cfb24359176091466224afb8a13a69bd`.
All 46 compiler inputs and fourteen outputs retain their recorded identities.
Both fixed compiler commands return zero without a link or runtime execution.
The separate full-object qualification receipt is `.local/network/scene-hook-00504f30-compile-v1/inspection-01.json`.
Its SHA-256 is `0dff558fbbc91976842a571913c001cc8bd39498a4399c5e1ee2e9d3b054443e`.
All 66 input identities remain unchanged. Thirty-eight changed-input controls fail in each configuration.
An independent static review checks the receipt, all input identities, complete objects, and retained native contract without a mismatch.

The virtual class and void declaration describe only an ABI source view, not recovered original types.
Receiver ownership, lifetime, table contents, slot implementation, complete callers, normal adoption, and final component compatibility remain unqualified.
No normal adoption or recovery count changes follow from this private qualification.

### First normal scene-hook trial stopped

The exact private source and header enter a normal trial through one new CMake source item.
Both library builds finish with zero warnings and errors.
The strict qualifier stops at the unexpected old `game_main.obj` payload change. No normal qualification receipt exists.

Both hook objects retain the complete sixteen-byte native body and genuine receiver-word binding.
Separate read-only checks cover both complete objects and the unchanged house metadata policy.
The original qualifier stopped during Debug archive comparison, before its Release object checks.
Those separate checks do not convert the failed trial into a qualification.

Both old callers retain all 984 executable bytes, all 91 relocation records, raw symbols, and exact data layouts.
Debug changes its COFF timestamp, two `.debug$T` bytes, and eight `.chks64` bytes.
Release changes only its COFF timestamp. This non-MASM member has no timestamp allowance in the frozen gate.
Both logs compile `game_main.cpp` alongside the new hook source.
The unchanged restored source has a newer timestamp than the accepted objects, consistent with that recompilation.

Each archive contains 1,728 members, including the new hook, eleven allowed MASM timestamp changes, and the unexpected caller change.
The other 1,715 old member payloads remain exact, with unchanged old names and order.
All 66 private and 173 protected input identities remain current.
The accepted 4,005-file baseline remains preserved in root34.

The local trial evidence is `.local/network/scene-hook-00504f30-normal-gate-v1`.
Its scripts, manifests, logs, objects, and archives remain unchanged after the failed qualifier.
The trial source and build files are now preserved locally, and the accepted state is restored as described next.
No compiler retry, weaker gate, source-body credit, or component qualification follows.

### Accepted state restored after the scene-hook trial

The separate failure observer retains both complete hook objects, old caller objects, native bytes, and archive comparisons.
All 307 input identities match. Thirty-three changed-input controls per configuration and three shared controls pass.
Independent static inspection agrees. The actual archives still fail the unchanged strict rule, not a revised rule.
The receipt is `.local/network/scene-hook-00504f30-normal-failure-observer-v1/observation-01.json`.
Its SHA-256 is `39e766f7ac95d84698c37ed2afdadf23a12d204c6867790ad07a80abc60d3e02`.

The recovery preserves 4,007 trial build files and 2,398 source and evidence copies before restoration.
All source copies pass independent identity and byte-pair checks.
The restore changes 43 build payloads and 39 metadata records. It leaves 3,923 files untouched.
All 4,005 selected build files match the accepted bytes and metadata after restoration.
Both archives exactly match the accepted 1,727-member archives.
The two trial source files and two hook objects remain recoverable under the local recovery directory.
Only the single trial CMake item leaves canonical text. No game-main source edit or source backdating occurs.
The code worktree is clean before this documentation update.

The restore receipt is `.local/network/scene-hook-00504f30-trial-recovery-v1/restore-01/result.json`.
Its SHA-256 is `e70c1c01d7b7330a6ee58b356c3ed6be776788ed69b7c7adcb6dfdf6c1560372`.
After restoration, the unchanged game-main source was newer than its accepted objects.
The separate source-only baseline now resolves that pending rebuild without source backdating.
No fresh build, failed-trial qualification, recovered-function credit, or drop-in replacement follows from this restoration.

### Separate source-only baseline selected

One fixed Debug/Release library pair rebuilds only unchanged `game_main.cpp`, with zero warnings and errors.
The separate pure gate retains 1,727 ordered members per archive and no hook member.
All 1,715 other non-MASM payloads remain exact against the restored baseline.
Eleven named MASM members retain only their existing four-byte timestamp allowance.
The main object retains exact code, data, physical relocations, raw symbols, auxiliary records, strings, section headers, and BSS.
Only its existing bounded metadata payloads and timestamp differ.

The qualification receipt is `.local/core/accepted-source-only-baseline-v1/qualification-01.json`.
Its SHA-256 is `e8151017abe1f0bfbbe031a1d5e22c442974e327dd85a4aa39b28438cfc6a702`.
At qualification, both reviews checked all 14,295 input identities and all 6,908 old/new member records.
Project structure, compiler commands, protected paths, and boundary counts remain unchanged.

The fresh root40 backup retains 4,005 files. Both reviews check all 8,010 source/copy identities and 4,005 exact byte pairs.
Its receipt SHA-256 is `bf73f86acf02b9fb425747c81d192761747b83ec817b5c7d6f8cb8ddb03cb4d0`.
Root selects this separate baseline in `.local/core/accepted-source-only-baseline-v1/BASELINE.md`.
Root38 and every failed trial remain separate and intact.
This selection neither qualifies the rejected hook nor permits a compiler retry or weaker gate.
The recovered-function count remains 3,942. No original code, recovered code, final executable, or replacement DLL runs.

### Native scene-receiver publication and clear

Publication `00504E90..00504ED5` contains seventy bytes and twenty instructions.
Two bounded caller prefixes reach it at `00504F8D` and `0050539D`.
They do not establish complete caller equivalence.

The body samples `00B8E59E` before it saves ESI, then samples `00B8E5A2` after that stack write.
A zero first sample reaches the genuine provider `00501F20`, with provider-entry ESP eight bytes below entry ESP.
After an ordinary provider return, the body samples `00B8E586` before it tests returned EAX, even for zero.
The receiver then comes from actual post-provider ESI, not an independently guaranteed saved receiver.
The provider's nested `00501EE0` route remains unresolved.

Successful publication interleaves its two public-word reads with receiver stores at offsets eight and twelve.
It then stores one at offset four and the captured public words at offsets sixteen and twenty.
Only then does it publish the receiver through `00B8E91D`.
The final POP and `RET 8` read the actual saved and return slots, including any earlier alias effects.
The raw EAX result and final TEST flags describe different captured values.

Clear `00504EE0..00504EEA` contains eleven bytes and four instructions.
It clears full EAX before either store, then writes zero through receiver offset four before it clears `00B8E91D`.
The two DWORD stores remain separate even when their addresses coincide.
The function does not check whether its supplied receiver equals the published receiver.
Its actual incoming reach remains unresolved. It has a plain return and retains the XOR flags.

The audit receipt is `.local/network/scene-hook-lifecycle-frontier-v1/audit-01.json`.
Its SHA-256 is `25382f22b113db32a0cc17d422e2c4f391ddde6ad7f8254ca856bc2df2b73d3d`.
All 58 input identities match. Ninety-eight changed-input controls fail, and independent inspection agrees with the retained bytes and contract.
The fixed annotations are not an independent x86 emulator or proof of provider effects.
No source recovery, receiver owner, lifetime protocol, original prototype, or component qualification follows.

### Native scene recycle contract

The missing helper `005AE3F0..005AE3FF` now has a checked sixteen-byte contract with six instructions.
It captures the pointer at `00E7D0B0`, then the first public word, then the old link through the captured pointer.
It stores that link through the captured node before it stores the node through the captured pointer.
Both DWORD stores remain separate, including alias and fault cases.
The final EAX, ECX, and EDX retain the captured cell, node, and old link respectively.
Incoming arithmetic flags survive the actual plain return.

The helper neither reads nor consumes the pending second word `68h`.
The retained callers remove both public words themselves.
Actual calls `005AE453` and `005AE623` reach this body. Thunk `005BB370` reaches the former caller through `005AE400`.
The separate event-table witnesses do not establish a direct activation-to-scene or deactivation-to-scene call path.

The receipt is `.local/network/scene-recycle-005ae3f0-contract-v1/audit-01.json`.
Its SHA-256 is `71f8c602ec5e963e338cc6ce98bb21364e0f52f5c3883cc2998a2227f1d84aec`.
All 26 input identities match. Thirty changed-input controls fail.
Independent inspection agrees with the original bytes, both caller packets, thunk, event cells, ordered accesses, registers, and flags.
The fixed ledger is not an independent x86-semantics proof or complete lifecycle model.

Both earlier private drafts remain rejected or unqualified. This audit neither retries nor requalifies them.
No source implementation, storage owner, normal build, runtime execution, or recovery credit follows.

## Scene free-cell initializer

`initialize_scene_free_cell_005ae3c0` recovers the complete eleven-byte leaf at `005AE3C0..005AE3CA`.
It stores address `00E7B688` in word `00E7D0B0`, then returns without changing registers or flags.
It does not read that address's contents or initialize the pool nodes.
The original table slot at `0071E1DC` names `005AE3B0`, whose direct jump reaches this complete store/RET path.
Five following padding bytes precede the next known entry. Ghidra has no typed function owner for this leaf.
The boundary comes from that explicit entry/path evidence, not a guessed window or a new function annotation.

The readable body uses one volatile uintptr_t assignment and two undefined, unsized byte views.
It defines no storage owner. The networking total becomes 614 bodies and the project total becomes 3,885.
Both normal library builds pass without warnings or errors.
Static qualification checks the complete fifteen-byte Debug body, eleven-byte Release body, both indexed address fields, and unique archive providers.
Debug adds only a balanced EBP frame under normal valid, disjoint private-stack conditions.
All sixteen previous compiled bodies per configuration in the three rebuilt units retain their bytes and relocation contracts.
Both complete archive symbol inventories retain every previous non-section definition and add only this initializer.
Private evidence remains in `.local/network/session-events/free-cell-adoption-v1` and the preceding initializer frontier captures.

The larger pool provider, startup registration chain, allocation/recycle bodies, and complete event behavior remain unrecovered.
Private-frame aliases, faults, asynchronous effects, complete ownership, and runtime compatibility remain unproven.
No behavioral fixture or original code runs.

## Formatted queue getter

`client_formatted_queue_0055c810` recovers the complete six-byte body at `0055C810..0055C815`.
It loads address `00C06808` into EAX and returns, without a data read or a change to other registers or flags.
Direct PE byte checks establish that operand and boundary. The original executable has stripped relocations.
Retained callers connect this queue with formatted client text writes and menu text reads.
The source name describes that role. It is not an original symbol name.

The readable source reuses the existing client-text unit and messageQueue declaration.
Its new unsized external view defines no storage, object size, initializer, or data owner.
No assembly, import, source unit, or CMake entry changes.
The networking total becomes 615 bodies. The project total becomes 3,886.

Both normal library builds pass without warnings or errors.
The complete compiled bodies contain ten Debug bytes and six Release bytes, with one exact address relocation each.
Debug adds only a balanced EBP frame. Neither executable body calls a helper.
Static checks bind unique physical archive providers and preserve all eight earlier bodies per configuration in both rebuilt units.
Private evidence remains in `.local/network/formatted-queue-getter-v1`.

The final snapshot preserves all 3,522 selected build files, with unchanged excluded-directory identities.
The queue owner, startup composition, RTC lifecycle, arbitrary aliases, faults, and complete component compatibility remain unproven.
No behavioral fixture, original code, or recovered runtime runs for this getter.

## Earlier static queue initializer probe

The complete native body at `00559DC0..00559E07` contains 72 bytes.
Six ordered DWORD stores clear capacity and storage fields for queues at `00C067EC`, `00C06808`, and `00C06824`.
The body does not clear their ring descriptors.
Three direct calls precede a tail jump, which the decompiler hides.
Both nine-byte native holder-clear providers preserve the flags from the initial XOR.

Two isolated private C++ probes compile. Complete instruction and relocation inspection rejects both as fully recovered bodies.
Release retains the call/tail-jump sequence but omits the flag-setting XOR.
A later exact COFF check binds all 100 Release bytes, fourteen relocation fields, and both nine-byte shared providers.
With incoming carry equal to one, those compiled bodies preserve one while the original returns zero under normal completed accesses.
Debug adds a frame, stack comparison, and RTC call, and replaces the tail jump with a call/return sequence.
Private evidence remains in `.local/network/queue-static-initializer-v1`.
The source draft remains private and uncounted. No queue owner or complete startup contract is established.
No link, original code, or recovered runtime runs.

## Static queue initializer

`initialize_static_queues_00559dc0` now recovers the complete 72-byte body at `00559DC0..00559E07`.
The descriptive source name is not an original symbol name.
Scoped compiler controls retain the initial XOR, six ordered DWORD stores, three calls, and final tail jump in readable C++.
Both normal library configurations match every native byte after the fourteen exact symbol relocations receive their recorded native addresses.
Neither body adds a frame, runtime-check call, or extra executable instruction.

The existing client-text unit contains the body. Its header adds the function declaration and one unsized queue view.
No storage, inferred object extent, assembly, import, source unit, or CMake entry enters this change.
The networking total becomes 616 bodies. The project total becomes 3,889.

Both normal library builds pass with zero warnings and errors.
Static checks retain all nine previous bodies and their relocations across the two rebuilt units per configuration.
Each archive contains one physical initializer provider. All 1,697 other member payloads per archive remain byte-identical.
Independent inspection covers every executable byte, including 24 and 35 Debug alignment bytes in the two units.
The CodeView inventory reports no unreviewed record. Complete metadata semantics and external PDB graphs remain outside this gate.

The first archive check fails on LLVM's member-name delimiter after its Debug code and payload checks pass.
The failed source and receipt remain unchanged. A separate correction accepts the observed `archive[member]:` format and uses fresh output paths.
The later report SHA-256 is `abbe43bdb5e3b0c29418fe35be4556a5b4dae2f875bdf95919b8ba01405729ee`.
Private evidence remains in `.local/network/queue-static-initializer-shared-v1` and the preceding size-optimized probe.

The final snapshot preserves all 3,524 selected build files. Independent inspection matches 7,048 source/copy identities and 24 qualification inputs.
The earlier CRT table and wrapper observations establish selected startup links, not complete startup execution or registration success.
The holder providers still need separate fault and intermediate-state composition evidence.
Queue ownership, complete startup and shutdown, arbitrary aliases, faults, asynchronous events, and component compatibility remain unproved.
No behavioral fixture, original executable, DLL, provider, or recovered runtime runs for this change.

### Queue storage frontier

Static inspection binds three actual calls at `0055D174`, `0055D188`, and `0055D19C` to the real messageQueue initialization import.
Their receivers are `00C067EC`, `00C06808`, and `00C06824`. Each call passes capacity 512 and its distinct native buffer address.
All three reach import tail `005CFCD8` and IAT cell `006E96EC`, which names `rts.dll:?init@messageQueue@@QAEXHPAE@Z`.

The selected queue and buffer windows lie entirely in the virtual-only part of `.data`, without file-backed payloads.
These observations do not prove logical storage extents, earlier callback effects, ownership, or complete initialization of the containing 647-byte function.
Private evidence remains in `.local/network/queue-storage-frontier-v1`, with report SHA-256 `a61a36ecc3cde957adaf8d89663e8b5eede9eaa00167b886aa732e5559168c58`.
No storage definition or recovery count enters this packet.

### Private queue lifetime paths

Three readable C++ candidates cover the CRT entry at `00559DB0`, registration at `00559E10`, and callback at `00559E20`.
Both isolated configurations reproduce all 62 selected native bytes after twelve relocation fields receive their recorded native addresses.
The objects contain only the three expected code bodies, without extra executable bytes. Seventeen compile inputs and ten qualification inputs remain unchanged.
Private evidence remains in `.local/network/queue-static-lifetime-v1`, with report SHA-256 `c2dfa9debd61f0d5e400ced42e50852503ff5ca00c9eec1957d71f423d453df3`.

The typed catalog lacks separate owners for the wrapper and callback. Their entry evidence comes from the CRT slot and callback pointer.
Shared builds, archive providers, provider composition, complete ownership, and full startup/exit behavior remain unqualified.
The candidates remain private and uncounted. No original code or recovered runtime runs.

### Canonical client queue reference

The native background callback pushes `00C067EC` at `0055CF09`, then calls through `0074DAF8`.
The queue getter at `0055C800` and initializer at `00559DC0` also use `00C067EC`.
Shared source previously gave this one native address two unresolved linker names in the core and network namespaces.
The background callback now uses `network::client_message_queue_00c067ec`, and the duplicate core declaration is gone.
This two-file correction adds no array, pointer owner, import, export, adapter, CMake entry, or recovered body.

The preceding static census retains nine native byte ranges and twenty unchanged selected inputs.
Its report SHA-256 is `e80bbc32109b6b4c5c51a7253f329fa01cce78a4398931bdd37b27153e00495f`.
That source census describes the state before the intentional correction. Its historical expectations remain unchanged.

Both normal library builds pass with zero warnings and errors. Each archive contains 1,699 members.
All 1,560 unaffected member payloads remain byte-identical in each configuration.
The 139 rebuilt members retain all 713 function byte sequences, executable padding, runtime data, directives, and RTC data.
Only the background callback's queue relocation changes, at Debug offset `33` and Release offset `1F` (hexadecimal).
Both new relocations select the same unresolved queue symbol already used by the getter and initializer.
There is no new queue definition or common allocation.

The first code/data audit stops on an uninitialized section with no raw payload. Its failed receipt remains unchanged.
A separate bounded reader accepts only four pinned before/current objects with the same 176-byte section and nine existing symbol extents.
It records the payload as absent, not as file-header bytes or synthetic zeros. All other unsupported forms still fail.
The checksum metadata retains every byte and changed offset, without a claim about its algorithm or meaning.
The final code/data report SHA-256 is `e44b281bed1d00f7aa83ee56dcdafa43901db196f6b6b7412cfbdf286df12e1c`.
This result does not accept whole objects or complete metadata semantics.

Independent inspection matches all 581 current qualification inputs and all 7,048 final source/copy identities.
The final snapshot preserves 3,524 selected files. All six excluded top-directory identities remain unchanged.
Private evidence remains in `.local/network/queue-alias-shared-v1`. No original executable, provider, or recovered runtime runs.
Storage ownership, archive-index semantics, final address mapping, and drop-in compatibility remain unproved. The project total remains 3,890.

### Third static queue getter

`message_queue_0055c820` recovers the complete six-byte body at `0055C820..0055C825`.
The descriptive source name is not an original symbol name.
The body returns address `00C06824` without a queue-content read or a flag change.
It uses the existing unsized queue declaration and the existing frame-free source block.
The change adds one declaration and one return, without assembly, storage, imports, exports, or a CMake entry.

Both isolated objects and both normal library objects contain `B8 00 00 00 00 C3`.
Their single `DIR32` relocation starts at byte one and targets `message_queue_00c06824`, with width four and addend zero.
Assigning that symbol its recorded native address reproduces all six original bytes, `B8 24 68 C0 00 C3`.
This comparison does not prove an original PE relocation record or a final replacement address map.

Both normal builds pass with zero warnings and errors. Each archive contains one external getter definition.
The three changed members retain all sixteen previous bodies and their code relocations in each configuration.
Full executable sections retain the old gaps. Debug adds ten alignment bytes and shifts only the existing initializer.
Runtime data and directives retain their previous bytes and relocations.
All 1,696 other member payloads remain byte-identical in each archive.
One copied-object opcode change fails the exact getter check. It changes no file and supplies no broad test coverage.

Private evidence remains in `.local/network/third-message-queue-getter-v1` and `.local/network/third-message-queue-getter-shared-v1`.
The shared report SHA-256 is `1f3a81ac415c17fd760d938e79c2e0e56ab564a257e72cf6788b747b01bef0d9`.
Independent inspection matches all 38 current qualification inputs and 7,048 final source/copy byte identities.
The final snapshot preserves 3,524 selected files. All six excluded directory identities remain unchanged.

Metadata semantics, archive indexes, storage ownership, final address mapping, and whole-component compatibility remain unqualified.
No behavioral fixture, original executable, DLL, provider, or recovered runtime runs.
The networking total becomes 617 bodies. The project total becomes 3,891.

### Static queue lifetime entry and exit

Three complete bodies now surround the existing static queue initializer in the client-text unit.
Their descriptive source names are not original symbol names.

| Native range | Bytes | Source function |
| --- | ---: | --- |
| `00559DB0..00559DB9` | 10 | `initialize_static_queue_lifetime_00559db0` |
| `00559E10..00559E1B` | 12 | `register_static_queue_exit_00559e10` |
| `00559E20..00559E47` | 40 | `release_static_queue_holders_00559e20` |

The original CRT slot at `0071D780` contains `00559DB0`. The wrapper calls initialization, then tail-jumps to exit registration.
Registration supplies callback `00559E20` to the existing native CRT registration interface.
The callback releases four existing holders in reverse initialization order, with the native final tail jump.
The typed catalog lacks separate wrapper and callback entries. The actual slot and callback pointer establish their selected entry paths.

Both normal builds pass with zero warnings and errors.
All 62 body bytes match the original file after twelve exact relocation fields receive their recorded native addresses.
Each archive contains one external definition for each new function.
The existing initializer has an explicit noinline attribute to retain its native call edge. Its 72-byte body remains unchanged.
All seventeen previous bodies in the three changed members retain their bytes and code relocations per configuration.
Complete executable checks also retain the old gaps and account for twenty new Debug alignment bytes.
Runtime data, directives, and significant symbols retain their expected values, apart from the three required provider references.
All 1,696 other member payloads remain byte-identical in each archive.

Source review corrects a tuple/list comparison before the qualifier runs. The frozen earlier version remains unrun, not failed.
One in-memory wrapper opcode change fails the exact body check without a file mutation or broad test claim.
The shared report SHA-256 is `9d8046ada4e8f6882d27155066dabd76c9ed032648eb2916126284fb2f54a404`.
Independent inspection matches all 47 current qualification inputs and 7,048 final source/copy byte identities.
The final snapshot preserves 3,524 selected files, with all six excluded directory identities unchanged.
Private evidence remains in `.local/network/queue-static-lifetime-v1` and `.local/network/queue-static-lifetime-shared-v1`.

The change adds no assembly, storage, import, export, source unit, or CMake entry.
It adds no CRT table definition and does not prove successful registration or complete startup and shutdown.
Metadata semantics, archive indexes, holder composition, ownership, final mapping, and component compatibility remain unqualified.
No original executable, DLL, provider, behavioral fixture, or recovered runtime runs.
The networking total becomes 620 bodies. The project total becomes 3,894.

## Record move provider boundary

The private record move at `00540F00..00540F20` remains unqualified and uncounted.
It calls the existing Main move provider at `006C5390`, not host `memmove` or a timestamp helper.
Its source retains the provider's actual returned EAX before the destination-field update.

Both captured CRT objects match the complete native interval `006C5390..006C56C4` after 46 DIR32 fields receive their native bindings.
That interval contains 821 bytes, including inline tables and padding. The 664-byte function-index entry alone does not cover it.
Both captured archives contain one move provider, with member payload identical to its standalone object.
The later menu relay build leaves those member payloads unchanged.
These checks qualify neither the private caller's emitted state nor object metadata or component compatibility.

Evidence remains in `.local/network/record-move-current-provider-v1/REVIEW.md` and `build-boundary.md`.
The review SHA-256 is `ec11d7f93f2b5047ab1536522b132329e20a4ad8fbfc8488bccf939ec2c2bfea`.
Preservation `root-50` retains the captured inputs without changes to historical expectations.
No new recovered body, original runtime, or recovered runtime follows from this audit.

## Private double-pool initializer check

The initializer at `0040C1F0..0040C27C` has a new private candidate with narrow dependencies and direct volatile field accesses.
Both configurations compile once and emit the same 235-byte body, compared with 141 native bytes.
Top-level volatile parameters do not prevent scratch reuse: the code privately overwrites the actual storage, byte-budget, and count argument words.
Its early byte-budget/count reads and late storage read retain their original slots, but that fact does not repair the later writes.
The source remains private and unqualified, without recovery credit.
The inspection receipt is `.local/network/double-pool-initializer-readable-v1/inspection-01/result.json`.
Its SHA-256 is `ee6d74edeba3586fe93ff75361a3f8e48afd592a32744838a2a0c8c828bed969`.
Independent inspection matches all 49 current inputs. No original component or recovered runtime runs.

## Recording backlink leaf

`previous_record_00501ee0` supplies Main `00501EE0..00501F11`, fifty bytes and eighteen instructions.
The source name describes the observed operation, not an original symbol name.
The leaf returns zero for a null address or zero WORD at address plus two.
Otherwise, it subtracts that unsigned WORD before it reads the base at `00B70DB0`.
An unsigned result below the base receives the wrap adjustment from `00B70DB8` minus the captured base.
The source retains raw DWORD arithmetic, conditional reads, register state, flags, and native fault stages without extra memory writes.

The first readable C++ candidate compiles to forty-eight bytes in both configurations.
It changes EDX, moves the base read before the subtraction, and changes register state at fault boundaries.
That candidate remains private and rejected despite its matching numeric expression.
The adopted body uses the existing MSVC x86 native-ABI mechanism only for this leaf.
It adds no helper, state definition, initializer, or absolute-address fallback.

The base reuses `nr::physics::default_model_word_00b70db0` in unchanged `model_select.obj`.
The end-address declaration remains undefined. Numerical proximity does not establish a shared C++ allocation.
Native stores at `00501D6E` and `00501DB2` establish mutable DWORD state at `00B70DB8`.
Those stores establish neither complete storage ownership nor initialization and shutdown guarantees.

Eight original CALL sites reach this leaf: `00501637`, `00501F4F`, `00502225`, `005026E1`, `00502934`, `0050350C`, `00504E0F`, and `0050728C`.
The retained deactivation route reaches it through `005BB2F0`, `005024A0`, and `00502690`.
These edges establish real consumers, not recovery of the complete callers.

Both private configurations compile once, and both normal library builds pass.
All four native-ABI objects match the complete original body after two exact DIR32 bindings at offsets 28 and 38.
The original Main image strips relocations and has no base-relocation directory. This check claims no original HIGHLOW records.
The combined check retains all six complete physical objects, including the failed readable pair.
Their linker directives contain only the expected CRT and OLDNAMES defaults.

Each normal archive contains 1,707 members and one new leaf provider.
All 1,695 old non-MASM payloads remain byte-identical, in their prior order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The base retains one provider at BSS offset twelve. The end-address symbol has no provider and one undefined reference.
Private-to-normal differences affect only the recorded debug/checksum metadata and associated section auxiliary records.

The combined receipt is `.local/network/record-backlink-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `5a82ec7db0a6a25a4b646ccad636b836e7554527d76de11c1e12cb02a652c42c`.
Independent inspection matched all 96 input identities after the check.
The pre-build snapshot retained 3,957 files. Independent inspection matched all 7,914 source/copy identities before the shared edit.
The snapshot receipt SHA-256 is `1a83b7e818a4b3cbb3fbc6d8bca193a1b5a87d10943d44b10c37ecab6d4bf43c`.
This bounded evidence does not establish complete metadata semantics, archive indexes, or external-write coverage.

The networking total becomes 621 bodies. The project total becomes 3,916.
End-address storage, recording lifecycle, complete callers, final linking, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Private recording-selector check

The next recording dependency is `00501F20..00501F5D`, a complete 62-byte selector with one call to the recovered backlink.
Independent inspection reads all seventeen direct CALL instructions from the original file and resolves each target to this selector.
Its deactivation caller sometimes leaves two pending traversal arguments on the stack before this no-argument call.
The native selector preserves that packet and creates only its own backlink argument below it.

One readable C++ candidate compiles once per configuration. Both objects contain the same 63-byte body.
The candidate retains the volatile DWORD read order, signed phase comparison, incoming EDX, and lack of private scratch writes.
Its boundary/base comparison also produces the same comparison flags.

However, it puts the boundary in ECX and the base in EAX, opposite the native register roles.
A base-read fault therefore retains zero in EAX instead of the boundary address.
The later phase load replaces ECX, which must retain the base on direct returns and at the backlink call.
These state differences reject the candidate, not the one-byte size difference alone.

The candidate remains private. The four new state declarations remain undefined and add no shared storage.
The existing backlink's end-address dependency also remains unresolved.
The source already sequences the reads, so equivalent expression rewrites do not supply the missing physical-register constraints.
No syntax sweep or assembly fallback follows from this check.

The complete-object receipt is `.local/network/record-selector-readable-inspection-v1/inspection-01.json`.
Its SHA-256 is `f90e4202ff87fbde4e3c4d15eaf1d056e89e553f3c6fa23a124a8c21f836a3df`.
Independent inspection matched all 69 input identities afterward, including the compile receipt's 47 rows across 45 distinct paths.
The receipt retains fourteen compiler outputs, both full physical objects, seven exact relocation bindings, and the seventeen original caller instructions.

The networking total stays 621 bodies. The project total stays 3,916.
No normal build, original component, or recovered runtime runs for this private check.

## Mini and micro version exports

`productMiniVersion` supplies RTS `100149E0..100149E5`, six bytes and two instructions.
Its original export name is `?productMiniVersion@@YAHXZ`, ordinal 259.
`productMicroVersion` supplies RTS `100149F0..100149F5`, also six bytes and two instructions.
Its original export name is `?productMicroVersion@@YAHXZ`, ordinal 258.
Original PE checks match both complete bodies, names, ordinals, and HIGHLOW operand relocations.

Each query loads one signed DWORD into EAX, then returns without argument cleanup.
The load preserves every other general register and all flags. It precedes the return-slot read.
No helper, frame, scratch write, conversion, or new data definition occurs.
The readable functions use the existing four-DWORD `rts_product_version_numbers_10058b30` array at indices two and three.
Its sole provider remains `rts_product_version.obj`, with a sixteen-byte BSS extent at offset zero.
The existing major and minor queries read indices zero and one.

The narrow header repeats the canonical array declaration without changing the broad runtime header.
The version-owner and initializer members retain their complete prior payloads.
All old array symbols and relocation records remain exact. Only the new query member adds references.
Each new body has one DIR32 binding to the array, with addends eight and twelve respectively.
Final array placement, producer behavior, initialization, and complete lifetime remain separate checks.

The private unit compiles once per configuration. Both normal library builds also pass without warnings or errors.
All four complete physical objects retain the exact six-byte bodies and original C++ function identities.
Debug contains one ten-byte CC padding gap. Release uses two separate six-byte COMDAT sections.
The physical checks cover ten regions per Debug object and fourteen per Release object.
Private-to-normal differences stay within recorded debug/checksum metadata and associated section auxiliary fields.
Changed-instruction and changed-addend checks reject both mutations in each configuration.

Each normal archive grows from 1,711 to 1,712 members, with one provider for each new function.
All 1,700 old non-MASM payloads remain byte-identical and retain their names and order.
Eleven named MASM members differ only in their four-byte timestamps.

The combined receipt is `.local/network/product-version-queries-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `f9739734b05a8673d82f10df0e36f8de3c6fb3a3f5de2bd3e57814c034f63397`.
Independent inspection matches all 79 current input identities, including fourteen compiler outputs.
The compile receipt retains 44 input rows across 42 distinct paths. Its wrapper and proposal each retain one duplicate row.

The pre-edit snapshot retains 3,967 build files. Independent inspection matches all 7,934 source/copy byte identities before the edit.
Its receipt SHA-256 is `d875d68a1f0a2e5a7fe3ba259ae90956d0cb2ceceb306e05593e2efdbc383309`.
These bounded checks do not establish complete metadata semantics, archive indexes, external-write coverage, or all callers.
The networking total becomes 623 bodies. The project total becomes 3,926.
Final export publication and drop-in compatibility remain unqualified. No original component or recovered runtime runs.
Original files and private evidence remain local and untracked.

## Record-bank initializer: native route and rejected candidates

The original initializer at `00415050..00415070` supplies the missing nonzero free-byte setup before record insertion.
Its complete 33-byte body clears EAX before four ordered DWORD stores.
It writes `8000h` to `007A67B1`, zero to `0079CFA9` and `0079CFAD`, then table address `006ECE00` to `0079C5B8`.
The stores preserve the XOR flags and the other registers. Each store can fault after the preceding instructions complete.
The existing `startup_background_0079c5b8[]` declaration remains an unresolved address view, not a bank allocation or complete owner.

CRT cell `0071B364`, index 217 in the retained table, contains wrapper address `00415040`, not the initializer address.
That wrapper calls the initializer, then tail-jumps to `00415080` for exit registration.
Independent original-byte reads match the initializer, table cell, and wrapper transfers.
This conditional route does not prove successful earlier callbacks, runtime traversal, or complete CRT lifetime.

A later complete byte check resolves the exit callback at `00415090`: its entire body is one near `RET` instruction.
It performs no bank cleanup. It reads the return word and advances ESP by four, without changing arithmetic flags or non-stack general registers.
The twelve-byte registrar at `00415080` pushes this callback, calls `006C4F40`, pops ECX, then returns.
This exit registration supplies no additional bank owner or resource lifetime evidence.
The capture remains in `.local/network/record-bank-exit-contract-v1/evidence-01.json`, with SHA-256 `3c56765bbc2a11a964b70c46ddc6c160d61de99416fd5800eba2cd3f3a4e7967`.
Its five input pins match. The accompanying assessment explicitly excludes ESP and EIP from the non-stack register count.

Two isolated readable candidates compile in both configurations but fail complete native-body checks.
The first uses a void callback view. Its 41-byte output never clears EAX or changes the incoming arithmetic flags.
The second uses the observed DWORD return value and adds `return 0`, without another store or compiler-control change.

Its 43-byte output clears EAX only after the first store. At a first-store fault, its EAX and flags can differ from native state.
Both candidates use immediate zero stores instead of the two native stores from EAX.
Matching source objects require DIR32 fields at offsets 4, 13, 18, 24, and 28 with the five original address bindings.

Both full-object inspections retain raw bytes, sections, metadata, physical regions, symbols, auxiliary records, strings, and relocations.
Each object has nine contiguous physical regions, without a state definition, helper, frame, padding, or runtime instrumentation.

The first inspection retains 72 unchanged input identities. Its receipt SHA-256 is `a5a0c5ceb80b45c14a21e86c212f9719c10bfe4be9c8854a9e19274653872a4c`.
The second retains 102 unchanged input identities. Its receipt SHA-256 is `299a941a0687819e787d11a127f82ce53ce55d00ca8c7b985d9af79a1174744e`.
The receipts remain in `.local/network/record-bank-initializer-00415050-v1/inspection-v1` and the corresponding `v2` directory.

Both candidates remain private and rejected. No further variant, new owner, shared source, or recovered-function credit follows from these results.
Complete metadata semantics, unaligned typed access, source lifetime, final mapping, and component behavior remain unqualified.
The project total stays 3,926. No original component or recovered runtime runs.

## Private session callback-scan check

Main `005AB3C0..005AB3E3` and `005AB3F0..005AB413` each contain 36 bytes and seventeen instructions.
The real recording tails at `00501B28` and `00501B72` reach these scans with their original return packets.
Each scan reads a fresh target from its callback column, passes one cdecl index argument, and advances by 36 bytes.
The native signed address comparison covers 256 slots under the ordinary callback convention.
The source declares four undefined address views, not an owned registry or immutable callback snapshot.

One fixed private compile pair succeeds. Each emitted function contains 43 bytes rather than 36.
The compiler moves the initial slot-address load before the index clear and inserts a seven-byte NOP before the loop.
The complete callback-loop suffix matches the native bytes after address binding.
Under recognized NOP behavior, the first target read has the same registers, arithmetic flags, saved words, and stack depth.
The changed initialization order alone does not establish a register or target-read fault mismatch.
Instruction-fetch behavior, CPU support, asynchronous observations, address mapping, and final PE placement remain unproved.

The unchanged byte gate fails for both functions in both configurations. The source remains private and unqualified.
Debug also contains five CC padding bytes between its two functions. Release uses two separate executable sections.
The full-object receipt is `.local/network/session-events/callback-scans-compile-v1/inspection-01.json`.
Its SHA-256 is `ca80e55ba0a2b0cdd53c5bf45c162e9a117eb560ddf8172f1d61677eed924edf`.
Independent inspection matches all 56 inputs, including 39 compile inputs and fourteen outputs.
Complete physical objects, metadata, symbols, auxiliary records, strings, bindings, and mutation controls remain retained.
No variant, state owner, normal build, recovery credit, or runtime execution follows from this check.

## Empty recording exit: byte check and instruction semantics

The actual callback at `00415090` contains only `C3`, a near RET. It is not a missing-cleanup placeholder.
One ordinary empty C++ callback compiles once per configuration, but both objects contain `C2 00 00`, or RET with zero argument cleanup.
The unchanged one-byte gate therefore fails. Both complete objects have no executable relocation, helper, or data owner.

The separate instruction-semantics review compares these two complete near returns, not arbitrary code sequences.
Both pop the same four-byte return word. The candidate's additional zero stack adjustment does not change the stack result or arithmetic flags.
This argument requires matching 32-bit stack and control state, accessible immutable instruction bytes within the code-segment limit, and a checked entry-address relation.
It does not establish identical code bytes, instruction-fetch boundaries, interior entries, code inspection, timing, or final PE mapping.
The review also distinguishes instruction-local arithmetic flags from common system effects such as resume-flag clearing.
The primary operation reference is the [Intel instruction manual](https://www.intel.com/content/dam/www/public/us/en/documents/manuals/64-ia-32-architectures-software-developer-vol-2b-manual.pdf), pages `4-553`, `4-554`, and `4-561`.

The complete-object receipt is `.local/network/record-bank-exit-readable-v1/inspection-01.json`.
Its SHA-256 is `e1afe8af40deaef199e0a222d826c533d3cf13f9d9c128d99baa373228211470`.
It retains 35 unchanged inputs, nineteen compile inputs, fourteen outputs, and both complete physical objects.
The independent assessment and system-flag addendum remain in `.local/menus/ret-zero-semantic-review-v1`.
Their separate capture SHA-256 is `c6bb60d0ce3eff554c42a16228e5ffe20096552ceaced20ec61a2ad09f7eef51`.

The byte-exact result remains false, while the conditional instruction-semantics comparison passes.
Deployment premises, complete metadata semantics, source adoption, and recovery credit remain unqualified.
No variant, normal build, original component, or recovered runtime follows from this private callback check.

## Private record-interface wrapper check

The native wrapper at `00540B80..00540B92` contains nineteen bytes and four instructions.
It reads the fourth public DWORD, adds `9F1h` to ECX, rewrites that DWORD, then jumps to `00540BD0`.
The target receives the original return word and four arguments. Its `RET 10h` owns the cleanup.

One readable C++ candidate uses two non-owning `__thiscall` views and preserves the complete fourth DWORD.
Both fixed compiler commands succeed. Both objects contain nineteen bytes and one REL32 binding to the actual insertion dependency.
However, both objects rewrite the public DWORD before the receiver adjustment.
At a store fault, ECX and arithmetic flags therefore differ from the native state.
Equal body size and the correct tail target do not qualify this changed order.

The complete-object receipt remains in `.local/network/record-interface-wrapper-readable-v1/inspection-01.json`.
Its SHA-256 is `540a58fc8ce2e6a4569291c452ae6d573bc27b5105b450a2c5359b39758aa42a`.
Independent inspection matches all 47 current input identities and the original nineteen-byte span.
The receipt retains both complete physical objects, symbols, auxiliary records, metadata, and relocation bindings.
Complete metadata semantics and the compiler's complete include closure remain unqualified.

The candidate remains private and rejected. No new source, state owner, normal build, or recovery credit follows.
The project total stays 3,926. No original component or recovered runtime runs.

## Record-bank physical return routes

The complete insertion body `00540BD0..00540D11` contains 322 bytes and 123 instructions.
A manual register review distinguishes five completed return routes, rather than a fixed success or CRC result.
These results require intact saved words and the established callee cleanup.

| Completed route | Full EAX result | Final arithmetic flags |
| --- | --- | --- |
| Count rejects an unmatched record | Cached count | Count comparison with 256 |
| Count rejects a match with update byte zero | Matching index with its low byte cleared | Count comparison with 256 |
| Free-byte comparison rejects the request | Sampled free-byte word | Comparison of that word and request length |
| Existing descriptor reaches the writer | Actual writer result | Actual writer residue |
| New descriptor reaches the final stores | Fresh count plus one, modulo 32 bits | CF from subtraction, other defined arithmetic flags from INC |

The matching path loads only AL from the fourth public word at `00540C08`.
That write explains the cleared low byte on its count-rejection route. Neither capacity rejection supplies a normalized Boolean.
After writer call `00540CF2`, the new-record route reloads free bytes and count before subtraction and increment.
It stores free bytes before count. A source implementation must retain these post-provider reads and its distinct return value.

Both epilogues restore ECX from the initial private stack word. This slot evidence does not prove arbitrary providers or aliases preserve it.
The shift loop overwrites the fourth public DWORD with its remaining count.
At `00540CAF`, it rereads that public word after the move-provider call, before decrement and the next store.
Its six-DWORD REP MOVSD has no local CLD. A forward C++ loop still needs separate direction-state and fault-stage evidence.

The receipt is `.local/network/record-bank-return-contract-v1/evidence-02.json`.
Its SHA-256 is `3ad14675e8da479802e7c0d924d94b996e2a8b0ee36043b451d6211779e58476`.
It retains 39 current identities, including all 33 unchanged historical native inputs, and checks every instruction byte against the original PE.
The earlier receipt remains superseded after a report-wording correction. The original native bytes and historical pins remain unchanged.

This manual path contract is not a symbolic proof, executable model, source adoption, or recovered-function credit.
No compiler, decoder, original component, or recovered runtime runs.

## Private record destination-move check

The complete native method at `00540F00..00540F20` contains 33 bytes and fifteen instructions.
One fixed readable candidate compiles in both configurations. Each object also contains 33 bytes and one REL32 field at offset `12h`.
Both call the genuine CRT move provider at `006C5390`, with the captured output, old destination, and length as ordinary arguments.

However, the candidate samples the public output word after only the first register push, rather than after both native pushes.
At that read fault, its stack depth and register state differ. The distinct ordinary stack words do not overlap.
The candidate keeps the output in ESI and the receiver in EDI, opposite the native assignments.
At provider entry, native ECX contains the old destination and native EDX retains its incoming value.
The candidate instead retains the receiver in ECX and loads the old destination into EDX.

Both bodies add twelve to ESP before the late destination write and preserve the provider's full EAX through the ordinary return.
Those matching effects and arguments do not remove the earlier register and fault-state differences.
The strict native-body check fails in both configurations. The candidate remains private, without a source variant or normal build.

The full-object receipt is `.local/network/record-move-00540f00-readable-v1/inspection-01.json`.
Its SHA-256 is `3b488fd55ef9aabc2ce157d5f1f7b04c995cc48ee973e6cd5f3d438e87f651d3`.
Independent inspection matches all 82 evidence inputs and two inspector inputs.
Both complete objects reconstruct from ten contiguous physical regions, with metadata, symbols, auxiliary records, strings, and relocations retained.
The receipt includes fifteen rejected mutation controls and no source-adoption or recovered-function credit.
Complete metadata semantics, include closure, final mapping, and drop-in compatibility remain unqualified. No original component or recovered runtime runs.

## Record writer: complete native contract

The unrecovered writer at `00540E70..00540EF0` contains 129 bytes and 56 instructions.
The complete insertion body reaches it at `00540C51` and `00540CF2`.
Initializer `00415050` supplies the bank's nonzero free-byte state. Its conditional startup route does not prove complete storage ownership or lifetime.

The writer tests each timestamp before its nonce store and repeats until the low timestamp DWORD is nonzero.
It samples priority, source, and length before the priority store, then samples output after that store.
Its DWORD loop rereads nonce for each source word and advances the source register before the output store.
Signed-negative lengths bypass that loop but retain their full nonzero count for the byte loop.
After copying, it rereads descriptor length and destination for CRC, then preserves full CRC EAX across the final descriptor store.

The actual timestamp call reaches Main boundary `005CFCFC`, import slot `006E96D4`, and `rts.dll!rdtsc` at `10012F00`, ordinal 316.
The old private writer instead calls the network intrinsic counter. That source binding remains unqualified.
The existing Main-only timestamp object target supplies the separate import boundary, not a complete replacement Main or RTS component.

The native receipt is `.local/network/record-writer-00540e70-contract-v1/evidence-01.json`.
Its SHA-256 is `a12b10f4d10875c0cc0d216207dc1419bcd6d6c078c58c979479125ba4de18df`.
Independent inspection matches 27 evidence inputs and two capture inputs, ten complete spans (1,613 bytes and 497 instructions), and the 1,024-byte CRC table.
It also checks the initializer route, timestamp import and export, and three rejected mutation controls.
This contract adds no implementation or recovered-function credit. No compiler, decoder, original component, or recovered runtime runs.

## Private record-writer compile check

One fixed Debug and Release pair checks the first readable proposal for `00540E70..00540EF0`.
It calls the genuine Main timestamp boundary and CRC provider, without new implementations or storage owners.
Both compiles succeed. Both emitted bodies contain 138 bytes, not the native 129 bytes.
Their REL32 fields occur at offsets six and 122, not native offsets five and 114.

The candidate unconditionally saves EBX before the timestamp call, in addition to ESI and EDI.
The provider's return word therefore occupies `S-16`, not native `S-12`, where `S` is the writer's entry ESP.
The candidate also stores the nonce before its TEST, while the native body tests EAX before that store.
Thus, a nonce-store fault retains different arithmetic flags. These differences already prevent qualification.

The full-object receipt is `.local/network/record-write-00540e70-readable-v1/inspection-01.json`.
Its SHA-256 is `6907db98800983ba9baf51e08025614c9a2eaea67fac89b6501430e129c4a4f1`.
Independent checks match all 76 input rows and reconstruct both complete objects from ten contiguous physical regions.
The objects contain 6,104 and 1,087 bytes, respectively, with one public body and two genuine undefined provider bindings.
The receipt retains metadata, symbols, auxiliary records, strings, relocations, a native positive control, and three rejected mutation controls.

The unchanged native check rejects both bodies. No source variant, compiler retry, canonical adoption, normal build, or recovery credit follows.
Complete metadata semantics, source-language edge cases, final component linkage, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs.

## Packed record-bank layout views

`src/network/record_bank.h` now supplies non-owning descriptor and bank layouts, without storage definitions or functions.
The descriptor has six DWORD fields and a 24-byte stride.
The bank has count at zero, `field_04` at four, and 256 descriptors at offset eight.
Its `8000h`-byte payload starts at `1808h`. The free-byte DWORD occupies `9808h`, and the complete view occupies `980Ch` bytes.
The header retains `field_04` because its meaning remains unproved.

Insertion body `00540BD0` supplies the slot limit, descriptor stride, payload start, and free-word accesses.
Constructor `005BFDD0..005BFED0` supplies a second embedded instance, not another reference to the static bank.
Its three initialization stores match the bank offsets relative to embedded interface `+ACA92h`.
The subsequent call can overwrite those initial values.

Body `005BFEE0..005C0262` calls actual getter `00538B20` and retains its returned source interface.
At `005C018C..005C019D`, it forms both bank addresses at interface `+9F1h` and copies `2603h` DWORDs with REP MOVSD.
With DF clear, that count covers all `980Ch` bytes. No local CLD establishes that condition.
With DF set, the instruction visits descending addresses outside the positive-offset view.
The raw copy does not rebase descriptor pointers or encoded source words.
The new header does not implement this copy or claim its general behavior.

The native capture is `.local/network/record-bank-storage-frontier-v1/capture-01/result.json`.
Its SHA-256 is `018692d8d6600918c57868e928d4ec317ddc9d4c8ca9b45d8351a2cd72d6fbe3`.
The pure layout audit checks 23 input identities and 23 rejected instruction mutations.
Its receipt SHA-256 is `65a24ebc7e34a0530ae6d8cde7cbd6836d709d97dbaae9797e18610f46142915`.
The canonical header matches the private proposal byte for byte.

One Win32 syntax-only compile passes all sixteen size, offset, and alignment assertions without warnings or an object file.
Its receipt is `.local/network/record-bank-layout-compile-v1/check-01/result.json`.
Its SHA-256 is `395ccd990dee97960c23426df61da56c2d2a74480b8e3e8bd42ea4709f2b0dc5`, with 67 unchanged input identities.
No normal build, storage owner, recovered function, runtime execution, or recovery-count change follows.
Complete outer-object layout, initialization, lifetime, aliasing, and component replacement remain unqualified.

### Record-bank suffix-removal contract

Three static reads cover bank method `00540E30..00540E68`, bridge `00540BC0..00540BCA`, and dispatch target `00540740..00540758`.
An independent audit checks all 93 bytes, 33 instructions, and 41 evidence inputs.
Its receipt is `.local/network/record-bank-trim-frontier-v1/audit-01.json`.
Its SHA-256 is `1533866e436ab1eae37d0cb2c7e883bce1cf5c30f14dad19db072be402e1bb84`.
All 33 changed-instruction controls fail the unchanged native check.

The bank method reads count before its register saves. A nonpositive signed count skips the public priority read and every write.
The positive route captures priority once, then reads count again at each loop entry.
It stops at a lower signed entry priority. Otherwise, it adds entry size to free space and decrements count with DWORD wraparound.
The final TEST precedes the free-space write and the later count write. No payload clear, compaction, count clamp, or pointer repair occurs.

The bridge adds `9F1h` to its receiver before the tail jump.
Original table cell `006ECE04` points to the captured dispatch target, which calls the method with priority one.
That target clears outer byte `43Eh` only after the bank call.
These routes establish neither the complete outer layout nor its owner.

An uncompiled private C++ proposal uses the existing packed view without another owner, helper, or assembly block.
Its generated registers, flags, and fault stages remain unchecked. No canonical implementation or recovery credit follows.

### Private suffix-removal compile check

One fixed Debug and Release pair compiles the unchanged `00540E30` proposal through the canonical packed bank view.
Both complete bodies contain 77 bytes rather than native 57 bytes. Neither body qualifies.
The emitted entry compares count in memory and returns early without loading EAX or saving registers.
The native nonpositive route instead retains count in EAX after its register saves and TEST.
This difference does not establish a public scalar return contract.

The emitted decrement precedes the free-space read. A read fault therefore exposes decrement flags instead of native priority-comparison flags.
The emitted free-space and count writes retain ADD flags. Native code applies TEST to decremented count before either write.
Both bodies still write free space before count.
The five-byte alignment NOP occurs once. The backward branch targets the later size read, not the NOP.

The complete-object receipt is `.local/network/record-bank-trim-00540e30-compile-v1/inspection-01.json`.
Its SHA-256 is `104421723e1a419fd1f3eb75d3748768ffe1dab9cc2b2a143bb986b9e12d5f15`.
Independent inspection matches all 91 input identities and both complete physical objects, with 4,615 and 906 bytes.
Each object contains nine contiguous physical regions, one public body, no undefined external symbol, and no code relocation.
The native positive control passes. Eleven changed-input controls fail the unchanged native check.
No source variant, compiler retry, normal build, canonical adoption, runtime execution, or recovery credit follows.
Complete metadata semantics and final component mapping remain unqualified.

### Record-bank caller adoption

The canonical source supplies bridge `00540BC0..00540BCA` and caller `00540740..00540758`, with eleven and 25 native bytes.
The bridge adds `9F1h` to ECX and tail-jumps to actual bank method `00540E30` with the original priority word.
The caller captures its outer receiver, passes priority one, and clears outer byte `43Eh` only after that bank call.
Both retain incoming EDX at the bank boundary. This carrier does not represent another native stack argument.
The bank method remains declaration-only. Its rejected private implementation does not enter either archive.

All four private objects match both complete native bodies and their actual REL32 bindings.
The bridge emits the native ADD, not the possible LEA noted before compilation.
The private receipt is `.local/network/record-bank-trim-callers-compile-v1/inspection-01.json`.
Its SHA-256 is `c515d181368a5492a4dc92390b45a0975c33468b57af35e06a2c639e07120213`.
It retains 108 input identities and complete physical objects. Eleven bridge mutations and seventeen caller mutations fail per configuration.

Both fixed normal library builds pass without warnings or errors.
The normal objects match all eleven bridge bytes and 25 caller bytes after binding their single REL32 fields at offsets seven and twelve.
The Debug objects contain 3,731 and 3,820 bytes. The Release objects contain 906 and 927 bytes.
Independent reconstruction matches all ten physical regions in each object.
The unchanged house policy permits only debug and checksum metadata differences from the private objects.

The normal receipt is `.local/network/record-bank-trim-callers-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `c1c27ea83d5b579682b8973b32d40661a7aa1da0e24ab35f4ed8ba474fe8a304`.
Independent inspection matches all 290 current input identities.
Each archive grows from 1,719 to 1,721 members, with one provider for each caller and no bank-method provider.

All 1,708 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the two source items.

The original CMake identity remains historical in the unchanged private manifest.
A separate frozen baseline preserves its bytes. Removing exactly the two new source lines must reproduce that baseline.
The normal gate pins the new CMake identity separately, without a metadata exception or refreshed private pin.

The protected checks retain 121 historical files and four explicit Main output-root counts.
The fresh `root-18` snapshot retains 3,989 files. Root independently matches all 7,978 source/copy identities before the edit.
Its receipt SHA-256 is `0198a6196ac25c6444c64ef45688a4ba61965ab9e1f1283bcde7a75d40c039aa`.

The networking total becomes 625 bodies. The project total becomes 3,936.
Complete bank behavior, metadata semantics, external-write coverage, archive-index semantics, state lifetime, and final component mapping remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Further record-bank caller contracts

Three more complete callers have a manual byte ledger, with 36 bytes and eight instructions.
Caller `00540870..0054087D` pushes priority four before adjusting ECX by `9F1h` and calling actual trim target `00540E30`.
The target receives incoming EAX and EDX, the ADD flags, and the priority at entry ESP plus four.
The native target's RET 4 removes that priority before the caller's plain RET.

Callers `00540BA0..00540BAA` and `00540BB0..00540BBA` adjust ECX by the same offset.
They tail-jump to distinct actual targets `00540DA0` and `00540DF0` without another stack operation.
The targets receive the original return word, public words, and direction state, with the ADD arithmetic flags.
No caller loads a bank pointer, checks an object size, or supplies a success result.

The pure capture checks fifteen current inputs, all three relative targets, and eleven rejected mutation controls.
Its receipt is `.local/network/record-bank-next-callers-frontier-v1/capture-01.json`.
Its SHA-256 is `331bc530e505781a2de025d04d1577ab8ea904c11130d4b3dad5fb317847a6af`.
The Main image has no base relocation directory. These address bindings use its preferred base.
Target implementations, complete caller reachability, receiver ownership, and drop-in behavior remain unqualified.
No decoder, compiler, recovered implementation, runtime execution, or function credit follows from this capture.

### Private priority-four caller check

The first ordinary C++ proposal for `00540870` reuses the existing bank view and actual trim declaration.
Its fastcall carrier forwards incoming EDX without another native stack argument.
Both fixed private compiles pass. Both complete objects match all fourteen native bytes and the sole REL32 binding at offset nine.
The output retains PUSH four before ADD ECX, then the genuine call and plain RET.
No provider, state owner, helper, or extra executable body enters either object.

The complete-object receipt is `.local/network/record-bank-priority-four-compile-v1/inspection-01.json`.
Its SHA-256 is `a2ace672e5707a748832d6ee7df1b925454baaf1d815c5d31e6955967f868846`.
Independent checks match all 67 current identities and both complete objects, with ten physical regions per object.
The Debug object contains 3,893 bytes. The Release object contains 940 bytes.

Twenty-five mutation controls fail per object, including the reversed PUSH and ADD sequence.
No source adoption, normal archive qualification, runtime execution, or recovery credit follows from the private result.

### Priority-four caller normal adoption

The canonical source now supplies complete caller `00540870..0054087D` through the existing trim declaration.
Only the private source's first include changes for its canonical filename. The existing bank headers remain unchanged.
Both fixed normal library builds pass without warnings or errors.
The normal objects match all fourteen native bytes, including PUSH four before ADD ECX and the actual REL32 target at offset nine.
The trim implementation remains undefined and adds no bank provider.

The normal receipt is `.local/network/record-bank-priority-four-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `c6893be9099b45fa65028214c9f40993fb9501bd87d0b29ffda000b8ce8fc3bb`.
The gate retains 258 current input identities and both complete normal objects, with ten physical regions per object.
The Debug object contains 3,765 bytes. The Release object contains 916 bytes.
Private-to-normal differences remain within the unchanged house rule for debug and checksum metadata.

Each archive grows from 1,722 to 1,723 members, with one unique priority-four caller provider.
All 1,711 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the new source item.
The protected checks retain 127 historical files, ten source proofs, twelve accumulated proof identities, and four explicit output-root counts.

The fresh `root-22` snapshot retains 3,995 files. Independent inspection matches all 7,990 source/copy byte and timestamp identities before adoption.
Its receipt SHA-256 is `2e50f07f6f52674495d3edbbe2769d1107a4e83a4c701e952c572072d9ec53f4`.

The networking total becomes 626 bodies. The project total becomes 3,938.
The bank implementation, complete metadata semantics, archive-index semantics, external-write coverage, state lifetime, and final component mapping remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Native bank queries and record check

Three bounded reads capture `00540DA0..00540DE1`, `00540DF0..00540E24`, and `00540F30..00540F9F`.
The complete spans contain 231 bytes and 117 instructions.
The pure manual audit checks all instructions, branches, calls, six return sites, and 133 rejected mutations.
Its receipt is `.local/network/record-bank-query-targets-frontier-v1/audit-01.json`.
Its SHA-256 is `5c20616a57c04fda3bfca3b5facae91d28e2c8acec7f97e88915443775a66136`.
All 34 current input identities match.

Both queries use RET 8, although the retained C declarations show one public word.
The second word receives no explicit read here, but its meaning remains unknown.
Each query captures count once and reads nonce before encoded source in every iteration.
Their AL results retain native high EAX bits rather than a normalized full-EAX Boolean.
The first query calls actual validator `00540F30` for a matching descriptor. The second query calls no provider.

The validator reads destination DWORDs before source DWORDs and XORs each destination word with the captured nonce.
Both word cursors advance before the comparison. Tail-byte reads use source before destination, without nonce XOR.
A negative size skips those comparisons but does not prevent the later CRC call.
The CRC packet uses fresh size and destination fields with seed `FFFFFFFF`.
The stored CRC receives another fresh read before cleanup of the three argument words.

The CRC equality result changes only AL and retains the provider's high EAX bits and comparison flags.
Early mismatches clear only AL. Native signed counts, unchecked pointers, field reads, and fault stages remain explicit obligations.
The existing CRC implementation remains a dependency, not a new provider qualification.
No source implementation, owner, compiler run, runtime execution, or recovery credit follows from these contracts.

### Query callers normal adoption

Readable C++ now supplies callers `00540BA0..00540BAA` and `00540BB0..00540BBA`.
Each complete eleven-byte body adds `9F1h` to ECX and jumps to its actual query target.
Both callers retain EDX, EAX, and the two public stack words.
The DWORD return views retain native EAX rather than a normalized Boolean.
The real targets remain undefined at `00540DA0` and `00540DF0`.

The private complete-object check passes for both callers in Debug and Release.
Its receipt is `.local/network/record-bank-query-callers-compile-v1/inspection-01.json`.
Its SHA-256 is `1dae383b423c6511fe5a3821ab588d3d8381dddc6d4a1b3fd2c4d8cd1f1a1816`.
The normal Debug and Release library builds also pass.
Their complete-object and archive receipt is `.local/network/record-bank-query-callers-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `9d4b0c1ef39c033256f8d1b554a8b7e017376223467aafb75123c98c60a73b2e`.
All 296 current input identities match.

Each new Debug object contains 3,847 bytes. Each Release object contains 910 bytes.
All four objects retain ten physical regions and the exact native body after relocation binding.
Only the established compiler-metadata differences occur between private and normal objects.
Both archives grow from 1,723 to 1,725 members and retain all 1,712 old non-MASM payloads unchanged.
Eleven existing MASM members differ only in their four-byte timestamps.
Each caller has one physical provider. Neither query target has a provider.

The networking total becomes 628 bodies. The project total becomes 3,940.
Complete query behavior, metadata semantics, archive-index semantics, and final component mapping remain unqualified.
No original executable or recovered runtime runs. All original files and private evidence remain local.

### Private record-validator check

The first readable proposal for `00540F30..00540F9F` uses the existing packed record view and genuine CRC declaration.
One fixed Debug and Release compiler pair passes. Both emitted bodies contain 138 bytes rather than the native 112 bytes.
The native CRC relocation starts at offset `55h`. Both objects place it at `5Dh` instead.

The emitted word loop advances its destination cursor before the source-word read.
The native body reads both words before either cursor advances.
Both bodies retain destination-before-source word reads and source-before-destination byte reads.
Those matching read orders do not repair their different register assignments and fault states.

Before the CRC call, the emitted body reads the fresh destination before either argument push.
The native body pushes seed and size before that fresh read.
Both bodies read stored CRC before cleanup of the twelve argument bytes.
The emitted early return uses a full-width AND instead of the native XOR AL clear.
The emitted equality return ends with OR flags instead of the native comparison flags.

The receipt is `.local/network/record-validator-00540f30-compile-v1/inspection-01.json`.
Its SHA-256 is `2ba371337d209bda1458ecdbe205a31fefa3319c56cf867963a2e68321a82e19`.
It retains 88 input identities and both complete objects, with ten physical regions each.
The objects contain 5,814 bytes in Debug and 1,037 bytes in Release.
The native positive fixture passes, and seven changed-input controls fail per configuration.
Each object declares only its public validator and actual undefined CRC dependency as external symbols.

No source variant, compiler retry, canonical validator, normal build, runtime execution, or recovery credit follows.
The source-body count remains 3,940. Both record-bank query implementations also remain undefined.

### Private validating bank-query check

The first readable proposal for `00540DA0..00540DE1` uses the canonical query declaration and the private validator declaration only.
It does not compile or substitute the rejected validator body.
Both fixed compiler runs pass, but each emitted body contains 82 bytes instead of native 66 bytes.
The genuine validator relocation moves from native offset 55 to emitted offset 71.

The native count read occurs at ESP S-12 before XOR EAX,EAX.
The emitted count read occurs at ESP S-16 after XOR EAX,EAX.
The changed save and zeroing order changes fault states even when the captured count agrees.
The emitted no-match return uses AND EAX,FFFFFF00 instead of native XOR AL,AL.
Their defined flags can match for small counts, but do not match universally.

Both bodies retain nonce-before-source reads, the matching record address, the encoded-field address in EDX, and two-word RET 8 exits.
The provider stack depth also remains S-20.
However, the emitted match path uses ADD ECX,EBP before the validator call.
The native two-LEA sequence retains the equality-comparison flags instead.
Matching argument values do not repair those provider-entry differences.

The receipt is `.local/network/record-bank-query-validate-compile-v1/rejection-01.json`.
Its SHA-256 is `7960e10c3fa997d164b993b0d953022a42d6b8304f4972fa08514f465248ede9`.
All 88 input identities match. Both complete objects retain ten physical regions and all metadata without normalization.
The objects contain 5,191 bytes in Debug and 1,018 bytes in Release.
Seven native-body controls and eleven object controls reject changes, with a positive native-body control.
No source variant, compiler retry, canonical query, normal build, runtime execution, or function credit follows.

### Shared session-reference lifetime frontier

The next selected boundary is Main `005632F0`, shared by local and remote model activation and unlink paths.
The retained decompile describes thirteen reference cells, replacement, reference-count changes, and conditional virtual deletion.
The four direct callers are `005631C0`, `005AA3C0`, `00563730`, and `005AA570`.
Their windows and the selected body now have a complete bounded capture: 899 bytes and 316 instructions.

Existing source supplies shared providers at `004ED0C0`, `004ED160`, `004C0E30`, and `00483BE0`.
Their audio-specific names do not establish audio types for all objects at this shared boundary.
No duplicate reference provider, independent session array, or storage owner follows from the selection.

The private selection is `.local/network/session-owner-scout-v1/LIFETIME-SELECTION.md`.
Its SHA-256 is `a23a3d95f62a21b123063838598537b9c75413878eb435c6a3d58f816820291e`.
Root checks all six recorded raw-window hashes against the original PE. These hashes do not establish instruction boundaries or call-site order.
The capture is `.local/network/session-model-lifetime-frontier-v1/llvm-01/result.json`.
Its SHA-256 is `eb4c47a07d9e07af4c2fa62872633ea965bf4e42686076f48e04e41c825325ee`.
Root and independent review check all 29 unchanged input records, 22 output records, six packet records, and original instruction bytes.
All short branches target instruction boundaries within their respective windows.

Cleanup captures the record pointer, then reuses its public receiver word as the temporary holder.
Its final release is a tail jump after actual saved-slot pops. Both unlinkers also tail-jump into cleanup after rewriting the public word.
The remote activator leaves its earlier two-word packet pending during the cleanup call.
The adjacent `NATIVE-CONTRACT.md` retains these stack effects, reference loops, callback-sensitive reads, and ordered unlink stores.
No source implementation, compiler, Ghidra query, runtime, ownership, inventory increase, or component qualification follows.

### Current RTS string-search alias closure

The raw library frontier lists `rts_file_find_last_character_100171e0` as undefined.
Its existing header supplies a linker alias to core provider `find_last_character_006c5b20`.
The current Debug and Release archives each contain one physical provider and 45 members with that exact alias directive.
An independent archive read matches the provider's 39 bytes to both original bodies, Main `006C5B20` and RTS `100171E0`.
The archives remain unchanged during each read.

The local receipt is `.local/network/current-strrchr-alias-closure-v1/audit.json`, with its reader in adjacent `audit.py`.
This evidence distinguishes an existing alias from a missing implementation. It does not establish final executable linkage.
The three actual bank targets `00540DA0`, `00540DF0`, and `00540E30` retain their documented source blockers.
No duplicate string-search body, new storage, compiler run, original execution, or function credit follows.

### Record-bank trim behavior recovery

`src/network/record_bank_trim.cpp` supplies readable C++ for Main `00540E30..00540E68`.
It uses the existing packed bank view and the existing void fastcall declaration.
The method removes the suffix whose signed priorities meet the threshold.
It retains separate volatile count reads, unchecked address arithmetic, DWORD wraparound, and the free-space write before the count write.
It leaves every record and payload byte unchanged.

The earlier byte-match rejection remains valid. The compiler emits 77 bytes instead of 57 bytes.
That difference affects temporary registers, arithmetic flags, and register state during a memory fault.
Those details are outside this C++ function's void calling contract. The method calls no external provider.
This adoption establishes its memory behavior and calling convention. It does not establish a binary patch or fault-context replacement.

Fresh native reads add two callers absent from the earlier three-body capture.
At `005410E2`, caller `005410A0` tail-jumps after it replaces its public argument with priority three.
At `0054119A`, caller `00541120` passes priority three, then restores ESI and returns.
Neither caller reads a trim result or branches on trim flags.
At `00522152`, the priority-four caller returns before a fresh byte read and TEST at `00522157..00522160`.
The existing bridge and priority-one dispatch retain the earlier documented contracts.
No complete proof of indirect callers follows from this bounded review.

A small local assertion check runs only the rebuilt trim function, in Debug and Release.
It checks negative and zero counts, signed priority comparisons, equal priorities, complete removal, DWORD addition wraparound, and unchanged surrounding bytes.
Both compiles and both assertion runs pass. No original executable runs.
The check does not cover invalid memory, concurrent writes, or fault-context registers.
The capture, check, and input hashes remain in `.local/network/record-bank-trim-semantic-boundary-v1`.
The `inputs.json` SHA-256 is `c6305585c56f5db2aa040d1da9b5db0173f231e31d259d9956c247984e794032`.
The adjacent `normal-build-inputs.json` records the current source and normal Debug and Release objects after one address comment.
The focused checks pass again. The retained caller and test input identities remain unchanged.
The two bank queries remain undefined. Their retained DWORD interfaces still require evidence for the high EAX return bits.

### Record-bank query and validator return correction

The canonical declarations now use Boolean results for both bank queries and both outer wrappers.
`record_bank_query_methods.cpp` supplies Main `00540DA0..00540DE1` and `00540DF0..00540E24`.
`record_validation.cpp` supplies the actual validator at `00540F30..00540F9F`.
These functions use the existing bank view and CRC provider. They add no storage owner or replacement provider.

The previous DWORD declarations treated incidental high EAX bits as public result bits.
The native existence query retains incoming high EAX bits on an empty bank, but explicitly clears AL.
Its matching route explicitly sets AL to one. The validator also writes only AL for its Boolean result.
A genuine validator consumer at `00540D56` applies `TEST AL,AL` immediately after the call at `00540D51`.
That evidence establishes the consumed byte result without an incoming EAX parameter.
The changed declarations preserve the two stack words and native eight-byte query cleanup.

The retained call catalog lists only the two outer wrappers as query callers.
It lists no direct callers of those wrappers. Their complete native reachability remains unknown.
The source search finds no other caller or DWORD consumer of these four query interfaces.
Thus the Boolean source interfaces replace unsupported DWORD declarations. They do not claim an observed external query consumer.
Native high EAX bits, temporary registers, arithmetic flags, and fault-context registers remain outside these source contracts.

Both queries capture count once and read nonce before encoded source at each entry.
The validating query returns the first matching record's validation result. It does not continue after that record fails validation.
The existence query does not read payload bytes or call the validator.
The validator retains nonce decoding, signed word-count checks, destination-before-source word reads, and source-before-destination tail reads.
Tail bytes receive no nonce XOR. Fresh size and destination fields feed the CRC call, followed by a fresh stored-CRC read.
The native CRC provider reads its three stack arguments and replaces arithmetic flags before its first branch.
It consumes no implicit incoming register value or flags from the validator.

A small local assertion check compiles and runs only these rebuilt functions and the existing rebuilt CRC provider.
Debug and Release pass for sizes zero through eight, unaligned words, tail bytes, nonce decoding, byte mismatches, and CRC rejection.
The check also covers matching and missing queries, existence without valid data, and negative and zero bank counts.
It does not cover invalid memory, concurrent writes, negative-size CRC traversal, or exception register contexts.
The native reads, bounded caller searches, assertions, and input hashes remain in `.local/network/record-bank-query-semantic-boundary-v1`.
No original executable runs, and no local evidence or game asset leaves this workspace.

### Record-bank validation cursor

`record_bank_validation.cpp` supplies complete Main method `00540D20..00540D97` as readable C++.
The function reuses the actual record validator and its Boolean result.
It retains both stack arguments and the native eight-byte cleanup.
The bank's `field_04` serves as the validation cursor on this path.
The source keeps that field's neutral layout name because other uses remain unproved.

The method first captures count and resets a cursor that meets or exceeds that signed count.
It then validates records until it meets the signed byte budget or revisits its initial cursor after a nonzero byte total.
After each successful validation, it freshly reads the cursor, record size, and count in native order.
It accumulates size with DWORD wraparound, writes the next cursor, and writes zero on signed cursor wrap.
A further fresh cursor read controls the next iteration against the captured count.
The byte-budget argument receives a fresh volatile read at each loop entry.

Validation failure writes the native address `00BE0E68` through the caller's output pointer and returns false.
Success leaves that output pointer untouched and returns true in AL.
The native image places `00BE0E68` in the zero-filled portion of `.data`.
The retained decompile has one reference to that address, at this failure store.
Neither fact proves the complete object's extent or owner.
The source therefore declares `record_validation_failure_00be0e68` without a replacement storage definition.

The native method does not bound the cursor or record size before its memory accesses.
An all-zero size cycle does not reach the nonzero-byte revisit guard. This source retains that behavior.
Negative sizes and invalid addresses receive no new clamp or memory probe.
Temporary register values, arithmetic flags, and fault-context registers remain outside the Boolean source contract.

A local check uses the real rebuilt validator and CRC with a separate synthetic token for the unresolved failure address.
Debug and Release pass for one-record budgets, complete cycles, nonpositive budgets, cursor reset, validation failure, and empty or negative counts.
The check does not establish the original token's storage owner or complete native reachability.
Its files and native reads remain in `.local/network/record-bank-round-robin-semantic-v1`.
No original executable runs. This addition supplies one method and leaves one explicit native data dependency.

### Record write and destination move recovery

`record_entry_write.cpp` supplies Main `00540E70..00540EF0`, with 129 native bytes.
`record_entry_move.cpp` supplies Main `00540F00..00540F20`, with 33 native bytes.
Both use the existing packed descriptor view. Their declarations reside in `record_entry_operations.h`.
Insertion `00540BD0` calls the writer at `00540C51` and `00540CF2`, and the move method at `00540CAA`.
That insertion body now has the source described in the next section.

The writer calls the genuine Main timestamp boundary `005CFCFC` until its low DWORD is nonzero.
It stores every sampled low DWORD into the nonce field, including zero samples.
Its metadata stores, fresh nonce reads per word, forward byte tail, and fresh CRC fields retain native order.
It returns the full CRC provider result after the final descriptor store.
The word view supports unaligned descriptor data without a substitute byte-copy algorithm.
The real RTS counter at `10012F00` consumes no incoming argument or register value and returns the full timestamp in EDX:EAX.
The Main import boundary remains a separate existing component dependency.

The move method captures output, then descriptor size and old destination.
It calls actual CRT move provider `006C5390` before it writes the captured output back into the descriptor.
It returns the provider's full pointer result. It does not clear or recompute the nonce, encoded source, size, or CRC.
The actual move provider loads its source, destination, and length from the three stack arguments.
It replaces incoming ECX and EDX before their first use. No implicit incoming register parameter follows from those names.

Earlier strict byte-match rejections remain valid. They do not change the preserved public arguments, memory effects, or return values.
These source bodies do not establish native temporary registers, fault-context registers, or arithmetic-flag identity.
They add no memory probe, null check, size clamp, or storage owner.
Signed-negative writer lengths retain the native large forward byte loop.

A local assertion check uses a synthetic timestamp boundary and the real rebuilt CRC, validator, and CRT move providers.
Debug and Release pass for lengths zero through twelve, unaligned word copies, byte tails, zero nonce retries, and overlapping moves.
The check also confirms source encoding, returned CRC, descriptor preservation, and successful validation after each move.
It does not exercise the original clock import, invalid pointers, negative lengths, concurrent writes, or native stack aliases.
The captures, checks, and input hashes remain in `.local/network/record-entry-operations-semantic-v1`.
No original executable runs. These additions supply two methods, with their genuine component dependencies unchanged.

### Record-bank insertion recovery

`record_bank_insertion.cpp` supplies insertion `00540BD0..00540D11` and outer wrapper `00540B80..00540B92`.
Their complete native spans contain 322 and nineteen bytes, with 123 and four instructions.
The wrapper adjusts the receiver by `9F1h` and retains the four public words.
The insertion calls the actual recovered writer and destination mover. It adds no provider or storage owner.

The source retains one captured count, nonce-before-source reads, and a fresh public source sample during each search iteration.
An existing source can bypass both capacity gates only when the overwrite word's low byte is nonzero.
Otherwise, signed count must be less than 256 and signed free space must meet the signed size.
An existing record updates in place without a count or free-space adjustment, even when its priority changes.
The method does not resort that updated record or repair a changed size.

For a new source, the method finds the last priority that does not exceed the new priority.
It shifts later descriptors through six ordered DWORD copies and moves their encoded payloads by the current insertion size.
Each move precedes the next descriptor shift. Equal priorities retain their original order.
The source preserves the overwrite word's reuse as the shift counter and each fresh size sample after a shift.
It then computes the destination from the previous record's fresh size and destination, or from payload offset `1808h`.
After the real writer returns, fresh free-space and count reads precede the ordered free-space and count stores.
All DWORD address and accounting arithmetic retains native wraparound.

The native caller catalog contains seven users of the outer wrapper.
Most discard its register residue directly. Dispatcher `005B6190` retains EAX on one return path without a scalar conversion.
Its direct user `005B5CB0` treats the dispatch as a void operation; retained users of that function also discard the result.
The source therefore uses void signatures rather than inventing a success result from the branch-dependent EAX residue.
The bounded audit does not prove complete indirect reachability.

A local integrated check uses the real rebuilt writer, mover, CRC, and validator with a synthetic clock boundary.
Debug and Release pass priority insertion, equal priorities, overlapping payload shifts, zero sizes, existing-source updates, and outer-receiver adjustment.
They also pass both capacity gates, low-byte overwrite values `100h` and `101h`, signed free-space rejection, and callback mutation of final accounting.
The native check covers both complete bodies, their three provider calls, the tail jump, and two dispatcher windows.
Evidence remains in `.local/network/record-bank-insertion-semantic-v1`. No original executable runs.
Native stack aliases, fault registers, invalid memory, negative-size traversal, and entry with DF set remain outside these checks.

### Record-bank static startup recovery

`record_bank_startup.cpp` supplies four complete Main bodies.

| Native span | Bytes | Function |
| --- | ---: | --- |
| `00415040..00415049` | 10 | Initialize the bank, then register its exit callback |
| `00415050..00415070` | 33 | Store the bank's initial state and interface table |
| `00415080..0041508B` | 12 | Call the actual exit registrar |
| `00415090` | 1 | Return without cleanup |

The native check covers all 56 bytes, thirteen instructions, three direct transfers, and CRT cell `0071B364`.
That actual cell selects the wrapper at `00415040`.
The initializer reuses the existing outer view at `0079C5B8` and the packed bank view at outer offset `9F1h`.
It writes free space `8000h`, count zero, cursor zero, then interface table `006ECE00`, in native order.
It changes no other record, payload, or outer byte.

The wrapper waits for initialization before it calls the actual registrar at `006C4F40`.
The registrar and wrapper retain the registrar's complete signed DWORD result.
The initializer uses a void source view because its wrapper does not consume its cleared EAX.
The empty exit callback recovers the original RET body. It adds no bank cleanup or replacement storage lifetime.
Earlier strict byte-match rejections remain valid; this adoption does not claim native arithmetic flags or fault-context registers.

Both original storage and table remain external views. These stores do not prove a complete outer-object owner or table extent.
A small local assertion check passes in Debug and Release.
It checks all changed and unchanged bytes, initialization before registration, callback identity, the empty callback, and a negative registration result.
Fixture storage and the registrar are synthetic definitions. No original executable or CRT table runs.
The files remain in `.local/network/record-bank-startup-semantic-v1`.
Original CRT traversal, exceptional fault states, complete storage ownership, and final component linkage remain unproved.

Both normal Debug and Release startup objects pass the focused symbol, relocation, and return checks.
Each object supplies one external definition for each of the four functions, with cdecl return cleanup and the actual exit-registrar binding.
The outer storage and interface table remain undefined address views in both objects.
The receipt is `.local/network/record-bank-startup-semantic-v1/normal-object-result.json`.
These object checks do not establish final PE linkage or original CRT execution.

### Record controller initialization

`record_controller.cpp` supplies seven complete Main methods and reuses the recovered bank insertion path.

| Native span | Bytes | Function |
| --- | ---: | --- |
| `00540320..00540359` | 58 | Reset input flags and sentinel words |
| `005404B0..005404F0` | 65 | Sample both mode flags and clear their counter |
| `005405B0..005405C2` | 19 | Reset twelve slot words |
| `005406E0..00540734` | 85 | Queue background configuration and the conditional race configuration |
| `00540760..00540857` | 248 | Prepare the controller and queue its twenty record blocks |
| `00541080..00541095` | 22 | Reset position words, then call the current virtual phase method |
| `005411B0..005411C4` | 21 | Clear the phase word and both phase bytes |

The actual table at `006ECE00` selects the configuration and preparation methods at offsets zero and eight.
Its cell at offset `44h` selects phase method `005411B0`.
The source retains virtual dispatch. It does not replace a caller's table with this one observed table.
Preparation captures the table before eight initial stores, then reads its target after those stores.
The position method writes both sentinel words before it reads the current table and target.
Thus a callback's table change affects the second virtual call.

Preparation retains all helper calls before the four packet groups.
Each group queues one `4ECh`-byte block and four `74h`-byte blocks through actual bank insertion, with priority two and no overwrite bypass.
The packet anchor at `00BF4218` remains an external view. No complete packet-bank owner follows from this loop.
The final mode query precedes the four slot stores and the exact DWORD stores for the two original double values.
The source preserves those separate stores without an approximate floating-point conversion.

Both mode flags use a fresh context-pointer sample and require mode exactly one.
Configuration submission queues the background block before it samples context mode; only mode one adds the race block.
The source uses the existing configuration getters, context provider, context owner, and bank insertion method.
All seven methods use receiver-only native interfaces. The fastcall carrier adds no public stack argument.
Native volatile-register residue, arithmetic flags, fault contexts, and complete indirect reachability remain outside this recovery claim.

Debug and Release synthetic checks pass both virtual calls, callback table changes, helper order, all twenty packet addresses and sizes, and final stores.
They also pass context changes between queries and insertions, all four configuration mode cases, and the conditional second block.
The fixtures supply test providers and storage. They do not execute the original network path.
The native check covers all seven complete spans, seventeen direct calls, and three actual table cells.
Evidence remains in `.local/network/record-controller-semantic-v1`. No original executable runs.
Both normal Debug and Release controller objects pass the focused definition, relocation, and receiver-only ABI checks.
Release retains an indirect tail call for the position method. Debug uses a checked indirect call and a plain return.
The same fixture links directly against each normal object with its matching `/MDd` or `/MD` runtime and passes.
Its import gate permits only Windows and MSVC runtime modules. It contains no original game component import.
The receipts are `normal-object-result.json` and `normal-check-result.json` in the controller evidence directory.
These results establish bounded normal-object behavior, not complete network execution or final game linkage.
## Record controller phase requests

`record_controller_phase.cpp` supplies five complete functions, with 347 native bytes and 101 instructions.

| Native span | Bytes | Function |
| --- | ---: | --- |
| `005410A0..005410E9` | 74 | Accept a position, mark its arrival, then trim priority three |
| `00541200..00541254` | 85 | Request phase two |
| `00541260..005412B4` | 85 | Request phase three |
| `005412C0..00541320` | 97 | Request phase four and store its option byte |
| `0055A730..0055A735` | 6 | Read the actual controller stage cell |

The actual controller table at `006ECE00` selects these phase requests at offsets `38h`, `3Ch`, and `40h`.
Each request samples background phase twice. The first signed result must be at least four; the second must be at most five.
The source keeps both calls. It does not replace them with one range check on a cached result.
The background request must equal three, and the signed controller stage must be less than five.
The receiver phase and both status bytes must then equal zero. Only this path writes the requested phase.
Phase four samples its option byte before it stores the phase, then stores that captured option.
The getter reads the actual stage at `00C067E0`. That cell remains external; this batch adds no stage owner.

Position acceptance does nothing when the receiver phase equals zero.
Otherwise, it retains the first load/store pair, second load/store pair, third load, both status-byte stores, and final position-word store.
This order preserves overlapping input effects. It then calls the actual bank trim method on receiver offset `9F1h`, with priority three.
The source retains receiver ECX and native callee cleanup through fastcall declarations with an unused EDX carrier.
The receiver-only requests have no public stack words. The option and position methods each consume one public stack word.

Debug and Release fixtures pass all phase gates, distinct phase samples, signed limits, both status bytes, accepted positions, and overlapping input.
Both actual normal objects also pass the same fixture with their matching `/MDd` or `/MD` runtime.
Normal object checks establish five definitions, native stack cleanup, actual provider references, and the unresolved stage cell.
The fixture import gate finds only Windows and MSVC runtime modules, with no original component import.
The native check matches all five complete spans, thirteen direct transfers, and all three actual table cells.
Evidence remains in `.local/network/record-controller-phase-semantic-v1`.
The packet dispatcher calls position acceptance at `005B6976`, using its received packet pointer as the public argument.
Its caller at `005B5D1F` ignores the dispatch result. The recovered interface therefore exposes no incidental EAX residue.
Native position acceptance rewrites its incoming argument slot before it reads the packet. The source does not reproduce that stack-slot overwrite.
The overlap check covers receiver and packet data, not packets that point into the callee stack frame.
The method count increases from 649 to 654. Original game execution, complete controller dispatch, and native fault contexts remain unproved.
## Record controller phase completion and model notice

`record_controller_finish.cpp` and `record_controller_model_notice.cpp` supply eight complete bodies.
They contain 368 native bytes and 121 instructions.

| Native span | Bytes | Function |
| --- | ---: | --- |
| `00541120..005411A0` | 129 | Finish the current phase, clear phase state through virtual dispatch, and trim priority three |
| `005411D0..005411F8` | 41 | Request phase one when the phase and both status bytes are zero |
| `0054B490..0054B4A0` | 17 | Forward packet damage adjustment to the actual core provider |
| `00592DC0..00592E1D` | 94 | Record and publish the selected model notice |
| `00501850..00501867` | 24 | Test the actual ready byte and signed recording stage |
| `00538B50..00538B55` | 6 | Read the actual published receiver pointer |
| `005ACDD0..005ACE03` | 52 | Reserve, copy, and commit a sixteen-byte event |
| `005672E0..005672E4` | 5 | Forward the complete controller-stage result |

The actual controller table selects completion and phase-one request at offsets `30h` and `34h`.
The saved function catalog omits phase-one request. Its complete native body still occupies the stated interval.
Completion requires a signed stage below five before it tests session kinds three, five, and seven.
A received position in phase three suppresses the model adjustment. Other accepted paths capture the selected model and call its virtual slot eight.
The returned packet reaches the existing core damage provider with mode `22h` through the real wrapper.
Completion then samples the selection again and obtains a fresh model pointer.
It calls model notice with its flag zero, then samples the controller table again for virtual slot `44h`.
Every normal completion path invokes that phase callback and trims the actual bank at receiver offset `9F1h`, with priority three.

Model notice calls the actual in-server predicate before it samples its enable byte.
When enabled outside the server, it tests the real ready byte and signed recording stage of at least two.
A recording path queues the model's sixteen-byte field at offset `1493h`.
After that work, it samples the model index, compares the current selection, and excludes session kind two.
The remaining path samples the actual published receiver and invokes virtual slot `34h` with the model field address.
The source reuses the existing physics ready-byte owner and core receiver-pointer cell. The recording stage remains an external native view.

Event queuing calls the actual begin provider with type ten, then reserves sixteen bytes.
A null reservation skips all source reads but still commits the event.
Otherwise, it samples the source pointer after reservation and performs four ordered DWORD load/store pairs before commit.
It does not replace these pairs with a host bulk copy. Overlapping buffers retain the native forward-copy effect.
The event providers now have complete source bodies described below. This wrapper batch adds no recording-state owner.
Their complete native bodies, including the reserve allocator target, are captured separately as provider evidence.
They use public cdecl arguments and native state. They do not require the queue wrapper's incidental volatile-register or arithmetic-flag values.
This provider capture adds no recovered body or function credit.

Debug and Release fixtures pass phase gates, completion gates, selection changes, table changes, recording gates, reserve failure, and overlapping event data.
They also pass a model-index change during event reservation and publication through the actual callback interface.
The fixtures use synthetic providers and storage at those explicit boundaries.
The native check matches all eight complete spans, their direct targets, and both actual controller-table cells.
Evidence remains in `.local/network/record-controller-finish-semantic-v1`.
Both current normal Debug and Release objects pass the definition, provider-reference, storage-reference, and stack-cleanup checks.
The stage thunk retains a tail transfer in Release. The adjustment wrapper retains its single public stack word and four-byte cleanup.
Both actual normal-object fixtures pass with their matching `/MDd` or `/MD` runtime.
Their strict import gates permit only Windows and MSVC runtime modules. No original component appears.
The normal archive members match the checked object bytes exactly in both configurations.
The receipts are `normal-object-result.json`, `normal-check-result.json`, and `archive-member-result.json` in the same evidence directory.
The method count increases from 654 to 662. These checks do not establish original game execution, arbitrary native stack aliases, or fault-context identity.
## Recording event allocation

`recording_event_begin.cpp` and `recording_event_allocate.cpp` supply seven complete functions.
They contain 922 native bytes and 253 instructions.

| Native span | Bytes | Function |
| --- | ---: | --- |
| `00501870..005019B2` | 323 | Begin an ordinary or temporary playback event |
| `00501A20..00501A30` | 17 | Reserve bytes only when a recording stage exists |
| `00501A40..00501AD2` | 147 | Align and commit the event, then restore a temporary context |
| `00501B80..00501CE1` | 354 | Allocate bytes and retire overwritten records through actual providers |
| `00501CF0..00501D1D` | 46 | Return the signed available-byte count |
| `005056A0..005056AE` | 15 | Test playback mode exactly two |
| `005AD630..005AD643` | 20 | Compute zero to three alignment bytes |

An ordinary begin reserves four bytes, publishes the returned event-header pointer, and writes the type and initial size before stage three.
A failed reservation still publishes its null result and returns without those later stores.
Playback begin saves the current header and cursor before it clears the temporary completion byte.
It constructs the eight-byte temporary record in the actual scratch window, copies the ten source flag bits, then reserves the event header.
Its failure route restores both saved pointers, clears their saved cells, and clears the stage.
The source retains fresh pointer samples between distinct native header stores.

Commit computes padding before it sets stage two. Successful padding allocation receives ordered DWORD zero stores, then byte zero stores.
A null padding allocation skips those stores. Commit still clears the event-header cell and performs its later playback test.
A temporary commit captures both saved pointers before it sets the completion byte and restores the original context.
The saved cells and recording stage then become zero. Stage-zero commit performs no provider call.

Allocation rejects stage zero and signed sizes at most zero.
Its free-space comparison uses the complete signed request. Cursor advance and both header increments use only the request's low sixteen bits.
Short space in playback returns null. Otherwise, the actual wrap provider runs before the allocator captures its starting cursor and stage.
The overwritten-record loop retains playback advancement, task-rate sampling, marker advancement, and observer dispatch in native order.
Each callback can change the oldest pointer. Later comparisons and stores use the corresponding fresh samples.
The observer pointer receives another sample before its count decrement. The new oldest record receives its separate WORD clear afterward.
The final cursor store precedes the playback test and any recording-end update.
The returned pointer remains the captured starting address, even after callbacks change global state.

The existing owners at `00B70DB0` and `00B8E59A` are reused through their canonical physics symbols.
The existing recording-end view at `00B70DB8` is also reused. Other recording cells remain explicit native address views.
The temporary completion byte remains at scratch offset `800h`, corresponding to native `00B71DD0`.
This preserves its relationship to the `800h`-byte temporary window without inventing a separate state owner.
The wrap, forward-record, and playback-advance providers remain actual unresolved dependencies. The task-rate provider already has its canonical source.
All seven functions retain public cdecl stack ownership. Pointer and signed-count results retain their full width; the predicate retains its boolean interface.

Debug and Release fixtures pass ordinary begin, payload reservation, commit padding, temporary context restoration, and short-space failure.
They also pass wrap, a `10000h`-byte request with zero low-word advance, and callback changes throughout record retirement.
The retirement check covers marker state, a replaced observer, fresh counters, doubled-rate wraparound, and the new record's WORD clear.
The native check matches all seven complete spans and their direct targets.
Evidence remains in `.local/network/recording-event-allocation-semantic-v1`.
The method count increases from 662 to 669. No original executable runs, and no native fault-frame or arbitrary stack-alias identity is claimed.

Normal Debug and Release fixtures also pass with the actual new allocation objects and the existing queue wrapper.
The fixture retains the runtime import gate and checks the wrapper's real event header and payload path.
Archive checks match all three current network members to their normal objects in both configurations.
These checks use explicit remaining provider and state fixtures; complete recording behavior and final component links remain open.


### Recording wrap and navigation

Three complete functions now have readable C++ source in `recording_event_wrap.cpp`.
Their native spans are `00501D20?00501DCA` (171 bytes), `00501EA0?00501ED8` (57 bytes), and `00501F20?00501F5D` (62 bytes).
The full-span check matches all 290 bytes and 93 instructions against the original executable.
All three use cdecl stack ownership. Navigation results retain all 32 bits.

The existing allocator calls the wrap and forward-record functions directly.
The new forward-record function calls the new last-record function, which calls the existing previous-record provider.
This closes those source references without adding a replacement provider.
The playback-advance dependency at `00503480` remains open.
The new wrapped-state declaration is an address view, not a recovered data owner.

Wrap preserves the signed stage test, saved cursor, temporary stage four, and remaining-space allocation.
Stage three captures the event pointer after that allocation and cursor reset.
The second allocation can change state. The copy retains its captured source and reads the event length again afterward.
The copy uses forward DWORD stores followed by byte stores. The restored stage precedes publication of the new event pointer.
The wrapped flag receives its final DWORD store after publication.
Other active stages preserve their separate recording-end behavior.
Navigation retains the unsigned end comparison, ring adjustment, fresh cursor test, and previous-record selection.

Private Debug and Release fixtures use the actual begin, allocation, wrap, and previous-record sources.
They cover short-space wrap, signed stages, odd copy lengths, navigation boundaries, and callbacks between the two event-length reads.
A callback changes the source length and global event pointer. The copy must use the captured source and later length.
Both configurations pass. The remaining playback and task-rate dependencies use explicit fixture providers on unused paths.
The evidence directory is `.local/network/recording-wrap-navigation-semantic-v1`.
The network count increases from 669 to 672. No data-owner credit is added.
No original executable runs. Native compiler frames and exceptional fault-register identity remain outside this source qualification.


Normal Debug (`/MDd`) and Release (`/MD`) fixtures pass with the actual production objects.
The object audit confirms all three public definitions, cdecl returns, and real allocation, space, and previous-record relocations.
The composed check preserves the callback-visible event pointer and later length sample in both configurations.
Both runtime import gates pass before fixture execution.
The archive audit matches the wrap, begin, allocation, and previous-record members to their complete normal object payloads.
The result files are `normal-object-result.json`, `normal-check-result.json`, and `archive-member-result.json` in the evidence directory.
These are focused source checks with explicit test state. They do not close playback advancement or establish a final whole-component link.


### Playback advancement and event dispatch

Eight complete functions now have readable C++ source in the three `recording_playback` source files.
The network count increases from 672 to 680. No data owner is added.

| Native span | Bytes | Function |
|---|---:|---|
| `00503480?00503694` | 533 | Advance playback |
| `00503470?00503475` | 6 | Get the recording transition |
| `005036A0?005036F3` | 84 | Update the playback deadline |
| `005AA680?005AA692` | 19 | Store the masked recording tick |
| `005AB230?005AB247` | 24 | Test the event handler |
| `005AB350?005AB35E` | 15 | Get the event handler |
| `005AB450?005AB47A` | 43 | Begin the recorded step |
| `005AB480?005AB4AA` | 43 | End the recorded step |

The native check matches all 767 recovered bytes and 270 instructions against the original executable.
The reset and model-update captures are context evidence only. They add no function credit.
Evidence remains in `.local/network/playback-advance-semantic-v1`.

The existing allocator now calls the actual playback source when it retires a record under the playback cursor.
Playback returns its success value in AL. The source interface therefore uses `bool`, replacing the earlier DWORD declaration.
The actual allocator discards the result. Other direct consumers test AL.
Two navigation commands pass the result through tail jumps; their command dispatcher discards it.
The caller listings and `return-contract.json` record these boundaries. Upper EAX bits have no source result guarantee.
All new public functions use cdecl stack ownership.

Forward navigation samples the old global record's flags. After reset, it samples the global record again.
Backward navigation retains the selected previous record and reads that record's flags again after reset.
Both paths use the existing session-transition provider at `00568D10` with the actual receiver at `00B8E5BD`.
The public direction word receives a fresh read on each continuation iteration.
After event processing, its final sample precedes end callbacks. A later callback change does not replace that captured direction.

Time calculation retains the native x87 conversions, division, and single-precision store points.
The default path rounds the direction to float before it calls the rate provider, then divides by the exact signed integer rate.
The override path tests the reciprocal flag before it freshly converts the speed word.
It reuses the existing constant at `006E97D8`. Small assembly blocks preserve this arithmetic within the readable control flow.
Both normal configurations emit three `FILD32`, two `FDIVR32`, and three `FSTP32` instructions across the alternative paths.
No double intermediate or SSE division changes the rounding sequence.
The emitted snippets remain in `normal-fpu-result.json`.

Step callbacks receive the captured time bits as an unchanged DWORD.
Each of the 256 table entries receives a fresh read before its callback runs.
An event callback receives its kind, unsigned payload length, payload pointer, and time bits in native order.
After it returns, traversal reads event size again before alignment and twice afterward for separate count and pointer updates.
A table entry can change before a later callback reads it. No callback registry or recording state owner is invented.
The deadline update retains the low-word store, flag read, high-word store, helper call, fresh speed, and carry sequence.

Private and normal Debug and Release fixtures pass the composed allocator-to-playback path and both navigation directions.
They also pass continuation records, callback changes to flags and event length, live table changes, and unchanged raw time bits.
An x86 fixture exposes the actual public direction word to callbacks and checks its later samples and final contents.
The arithmetic cases include large signed rates, reciprocal speed, and fresh deadline state after the cycles provider returns.
Normal object checks pass all definitions, provider references, and cdecl returns. Both runtime import gates pass before fixture execution.
The archive audit matches all seven composed network members to their complete normal object payloads in both configurations.

The larger reset at `005020E0`, model update at `00503700`, and cycles provider at `005F7BD0` remain genuine unresolved source boundaries.
The fixture supplies controlled versions of those boundaries, the existing rate and mask providers, and the session transition.
This batch closes the allocator's playback-advance reference. It does not close the complete playback lifecycle or final component link.
Compiler-private frames and exceptional fault-register identity remain unproved. No original executable runs.


### Playback reset and cycles

Twelve complete functions now have readable C++ source in the playback reset, model list, reset table, and cycles files.
The network count increases from 680 to 692. No native data owner is added.
The full-span check matches 1,219 native bytes and 393 instructions against the original executable.

| Native span | Bytes | Function |
|---|---:|---|
| `005020E0?00502201` | 290 | Reset playback state |
| `005AA620?005AA649` | 42 | Advance the model iterator |
| `005AA650?005AA676` | 39 | Find the next active model |
| `005AA570?005AA618` | 169 | Unlink a recorded model |
| `005AA6B0?005AA6EF` | 64 | Reset playback lists |
| `005AB420?005AB443` | 36 | Reset handler state |
| `005AB4B0?005AB4D3` | 36 | Release handler state |
| `00543410?0054343F` | 48 | Clear the recorded grid |
| `00593FC0?00594034` | 117 | Reset recorded results |
| `005632F0?0056342A` | 315 | Clear model references |
| `005F7BD0?005F7C07` | 56 | Get cycles per game tick |
| `005F7B20?005F7B26` | 7 | Get the rate adjustment |

The evidence directory is `.local/network/playback-state-reset-semantic-v1`.
These functions close the reset and cycles references in the existing playback source.
The model-update phase at `00503700` remains open.
Grid clearing still calls the actual reset and recompute providers at `00544240` and `005442C0`; their source bodies remain open.
No smaller reset or grid model replaces these boundaries.

Reset preserves the task-rate store, reciprocal step store, and 48 auxiliary reset calls.
Each auxiliary receives its index and timeout stores after its reset provider returns.
The active-model iterator visits the actual 48-record address view and samples each active byte separately.
The unlink path retains the circular links' four-byte bias, fresh link reads, and ordered neighbor stores.
It then decrements the global count, clears the record's link, and performs reference cleanup.
All recording arrays remain explicit native address views. They do not define replacement storage.

Reference cleanup captures the record pointer before it uses the public argument word as a reference holder.
The native unlink tail call shares that public word with cleanup.
Both source entries use one cleanup implementation with their actual public word; they do not substitute a separate holder local.
This preserves the visible zero store and callback changes to that word through both entries.
The four reference groups retain their distinct release, destruction, assignment, retain, and holder-release sequences.
They reuse the existing holder and voice-reference providers. Callback results receive fresh samples before later stores.

Reset samples its public mode after the earlier providers return.
The captured mode selects the release callbacks, reset callbacks, and configuration stores.
Later callback changes to that public word do not replace the captured selection.
Each handler table entry receives a fresh read before its call.
The grid clear retains the wrapped 32-bit size calculation and calls both actual grid providers in order.
Result clearing preserves its 48 unaligned rows and ordered byte and DWORD stores.

Cycles calculation reuses the canonical CPU-rate owner, task-rate provider, adjustment owner, and integer conversion helper.
It interprets the frequency bits with signed `FILD64` and stores the resulting double before the task-rate call.
The signed rate remains on the x87 stack during the fresh adjustment call.
The product and division remain on that stack until the canonical `006C5018` integer conversion.
Both normal configurations retain `FILD64`, `FSTP64`, `FILD32`, `FMULP`, and `FDIVR64` in this order.
The adjustment getter returns `FLD32` without an extra store.
The result retains the full EDX:EAX bit pattern. No unsigned floating conversion or intermediate float rounding replaces it.

Private and normal Debug and Release fixtures pass every reset mode, active iteration, and circular unlink cases.
They also pass all reference groups, destruction callbacks, live handler changes, and public-word changes during reset and cleanup.
The unlink fixture checks its actual post-return argument word, including the native tail-shared overwrite.
Cycles cases include large and high-bit frequency values, negative rates, and adjustment changes during the rate call.
The fixtures use explicit auxiliary-reset, grid-provider, selected-model, CPU-rate, task-rate, and audio-release providers.
They compose the actual holder, retain, and integer-conversion objects.

Normal object checks pass all twelve definitions, consumed provider references, and stack interfaces.
The grid clear's Release tail jump uses the same no-stack-argument recompute interface as the native tail jump.
The x87 audit and both runtime import gates pass.
The archive audit matches all seven consumed normal members in both configurations.
Native private frames and exceptional fault-register identity remain unproved. No original code runs.


## Recorded grid reset and cache queries

This batch adds 20 complete bodies and 1,728 native bytes. Networking reaches 722 bodies.
It supplies both missing methods called by the existing grid clear at `00543410`.
The playback reset at `005020E0` calls that clear method.
The model update at `00503700` and its other providers remain open.

The source uses `recording_grid_queries.cpp`, `recording_grid_cache.cpp`, and `recording_grid_internal.h`.
The declarations extend the existing `RecordedGridView` in `recording_playback_reset.h`.
All methods use the native ECX receiver and callee stack cleanup.
The row availability result has an AL Boolean contract.
The flag methods return a complete zero or one value.

| Native address | Complete bytes | Behavior |
| --- | ---: | --- |
| `00543880` | 57 | Cell timestamp |
| `005438C0` | 30 | Bit 28 |
| `00543920` | 27 | Bit 31 |
| `00543CC0` | 133 | Earliest eligible row |
| `00543D50` | 16 | Last row at fixed cutoff |
| `00543D60` | 16 | Row count at fixed cutoff |
| `00543D70` | 23 | Last column at fixed cutoff |
| `00543D90` | 23 | Latest column at fixed cutoff |
| `00543DB0` | 33 | Best interval at fixed cutoff |
| `00543DE0` | 28 | Best interval across rows at fixed cutoff |
| `00543E00` | 117 | Row available before cutoff |
| `00543E80` | 49 | Last row before cutoff |
| `00543EC0` | 69 | Row count before cutoff |
| `00543F10` | 180 | Last column before cutoff |
| `00543FD0` | 86 | Latest column before cutoff |
| `00544030` | 288 | Best interval before cutoff |
| `00544150` | 202 | Best interval across rows before cutoff |
| `00544220` | 17 | Reset one column cache |
| `00544240` | 120 | Reset all caches |
| `005442C0` | 214 | Recompute all caches |

The caller owns the grid and its three arrays. This batch defines no storage owner.
Header offsets `00/04/08/0C` contain row count, column count, shift, and matrix address.
Offsets `10/14` contain row statistics and column cache addresses.
The matrix uses wrapped 32-bit addresses and the native masked shift count.
Each cell contains a 28-bit timestamp and separate flag bits.
The row presence test includes bit 28. A flagged zero timestamp can therefore start a present row.
The timestamp search keeps the native unbounded scan until a positive timestamp appears.
It adds no column limit or input validation.

Queries preserve strict comparisons, first-match ties, and signed loop bounds.
The column search keeps the native binary search and backward zero scan.
Public argument words remain visible to output pointers.
The interval query captures both cutoff words before it clears the initial output.
The latest-column query clears the output before it reads the cutoff words.
These operations differ when the output aliases the public cutoff home.
The interval loop writes its previous timestamp into that same public low word.
A successful return writes the interval there and clears the public high word.
The row output and column output stores keep their native order.
Cache reset reloads the row-array address before each required store.
Its final two row stores share one captured address.
Cache recompute reloads array addresses after calls and keeps the native change counter behavior.

The source reuses the existing zero, millisecond scale, half, and thousand constant owners.
Their original addresses are `006EA4B0`, `006ED098`, `006EA668`, and `006EE688`.
The cutoff wrapper pushes the original immediate double bits `4110624D:D1EB851F`.
The failure result has the original minus-one double value at `006EA4B8`.
No new native constant owner receives credit.

Timestamp and interval products use `FILD64` and `FMUL64` with the canonical millisecond scale.
They return the extended x87 result without an intermediate binary64 store.
Internal ten-byte saves preserve that result without precision reduction.
The overall search rounds its accepted best value to binary64 at the native comparison boundary.
Cache writes also round only at their native binary64 destination boundary.
The column cutoff uses `FLD64`, multiply by 1000, add one half, and the existing `006C5018` conversion.
It keeps the conversion's low word, including invalid or out-of-range results.
Unordered comparisons keep the native x87 status-bit tests.
Source pragmas preserve public argument homes and disable inserted runtime checks in these two units.
They do not establish original frame layout or exceptional floating-point fault-stack identity.
The native helper's incidental EDX preservation is not a public source ABI guarantee.
The recovered reset chain does not depend on it. Other unrecovered machine callers still need interface checks.

Private Debug and Release fixtures pass the composed clear, reset, and recompute chain.
They check eligible rows, flags, zero timestamps, cache ties, best intervals, and empty grids.
Actual stack callers also check cutoff-high aliases and post-return public words.
The timestamp test checks exact ten-byte products under three precision settings and four rounding modes.
Fixtures use controlled caller-owned arrays and verified constant payloads.
They compose the actual integer conversion and existing clear source.
Their import gates admit only Windows and compiler runtimes.
No original executable runs.

The local packet is `.local/network/recording-grid-semantic-v1`.
`native-check.py` checks every byte across all twenty complete spans.
`native.json` records the original binary hash, body hashes, instruction counts, and direct targets.
`check.py` runs the private fixtures.
`check-normal.py` runs those fixtures with the four consumed normal objects.
`audit-normal.py` checks definitions, stack cleanup, x87 operations, canonical references, and archive member identity.
Normal build results are recorded below after both shared archives become current.
Both normal Debug and Release fixtures pass with their current shared-build objects.
The native ledger covers 657 instructions across 1,728 bytes.
The normal ABI and x87 audit passes all twenty definitions.
All four consumed object files match their archive members in both configurations.
The canonical constant audit passes all four read-only payloads in both configurations.
`normal-check.json`, `normal-audit-result.json`, and `constant-owner-result.json` contain the final results.
The fixture receipt records each consumed object hash and the runtime import list.
`inputs.json` seals the source, headers, documentation, evidence, fixtures, receipts, and consumed normal objects.
The grid arrays remain caller-owned. This batch adds no pool, allocation, factory, or model-update substitute.

## Recorded-model activation and shared state

This batch adds three complete networking bodies and 367 native bytes.
Networking reaches 725 bodies. One shared owner supplies 305,904 bytes and nine existing address views.

| Native address | Complete bytes | Behavior |
| --- | ---: | --- |
| `005632E0` | 15 | Store the model phase DWORD at offset `1182` |
| `005635C0` | 85 | Reset the model motion fields and clear flag bits 3 and 4 |
| `005AA460` | 267 | Prepare a model and insert its links into the recorded-model ring |

`recording_model_activation.cpp` contains these complete bodies.
`recording_playback_reset.h` declares their cdecl interfaces.
The activation method calls both real state providers before it reads the live list head.
It captures the incoming record before those calls and retains that record through link publication.
The reset preserves all other flag bits and keeps the native store order, including unaligned DWORD fields.

Activation keeps the native terminal-node rule. It stops before comparing the last node when that node links back to the head.
Therefore, this method alone does not guarantee a fully sorted ring.
The larger model update at `00503700` performs further ordering and remains unrecovered.
Key comparisons load the current model's float first and the incoming model's float second.
They use the native x87 C0 bit. Unordered comparisons retain that bit and take the native branch.
They do not become ordinary C++ less-than comparisons with different NaN behavior.
The final head update reloads both key pointers after link stores.
The empty-list path samples count after both record-link stores and before publishing the head.
The other path samples count after the head update.
No null guard or new validation changes the original accessible-memory requirements.

`recording_model_state.asm` owns the exact loader image from `00E0C238` through `00E56D27`.
It preserves all addresses within one aggregate. It does not define separate replacement cells.

| Existing view | Original address | Offset in owner | Storage or alias |
| --- | --- | ---: | --- |
| Recorded models | `00E0C238` | `00000` | 48 records of `15B8` bytes |
| Remote-client active flag | `00E0C7D2` | `0059A` | Alias inside the first model; later flags use the same record stride |
| Ring head | `00E4D4B8` | `41280` | DWORD |
| Ring count | `00E4D4BC` | `41284` | DWORD |
| Recorded time step | `00E4D4C0` | `41288` | Float bits |
| Recorded task rate | `00E4D4C4` | `4128C` | Float bits |
| Recorded auxiliaries | `00E4D4C8` | `41290` | 48 records of `32C` bytes |
| Reset and playback words | `00E56D08` | `4AAD0` | 32 bytes |
| Playback tick | `00E56D20` | `4AAE8` | Alias inside the reset words |

The original loader payload is zero across the full 305,904-byte span.
The model constructor loop at `005AA010` uses 48 records, stride `15B8`, and base `00E0C238`.
Its auxiliary loop uses 48 records, stride `32C`, and base `00E4D4C8`.
The reverse model cleanup at `005AA0D0` independently confirms the model stride and count.
The reset at `005020E0` confirms the auxiliary stride and final DWORD at record offset `328`.
The existing iterator at `005AA620` independently bounds the model end at `00E4D4B8`.
The constructor and reset code independently reference the next grid start at `00E56D28`.
The reset-word references end with the DWORD at `00E56D24`. No inferred pool extent enters this proof.
The local layout ledger records every byte of these evidence spans without adding recovered-body credit.

The owner represents the loader's zero-filled image. It does not represent state after the native constructors run.
Those unrecovered constructors allocate resources and install original virtual tables.
This batch registers no replacement constructor and supplies no fabricated virtual provider.
The existing list, recorded reset, playback dispatch, and remote-client initialization now share their actual storage views.
Grid storage, results storage, the full model update, remaining auxiliary interpolation, and constructor linkage remain open.

Private Debug and Release fixtures pass all nine addresses and the initial complete zero image.
They compose new activation with the existing iterator and unlink source.
They check normal insertion, equal keys, terminal-node behavior, NaN, positive infinity, and negative infinity.
They also check head/count overlap and a phase store into its own actual public receiver argument word.
Test inputs set required record fields explicitly after checking the loader image.
The fixtures do not claim that this setup recovers the native constructors.
Unused audio reference boundaries are explicit test callbacks that fail if invoked.
Only reconstructed fixtures execute. Their import gates admit Windows and compiler libraries.

The packet is `.local/network/recording-model-state-semantic-v1`.
`native.json` covers all three complete bodies and 120 instructions.
`native-layout.json` records the original constructor, cleanup, iterator, and reset evidence.
`private-owner.json` checks the original payload and the assembled aggregate offsets.
Run `check.py --normal` after the shared builds, then run `audit-normal.py`.
The normal audit checks actual consumer references to all nine views and eight exact archive members per configuration.
Original private frames, incidental registers, and exceptional floating-point fault-stack identity remain unproved.

Both shared normal configurations pass the final fixture and runtime import gate.
`normal-owner.json` checks the full aggregate and all nine symbol offsets in both actual normal objects.
`normal-result.json` records each fixture's consumed object hashes and result.
`normal-audit.json` checks all three definitions, cdecl returns, native x87 comparison, and actual consumer relocations.
Eight exact normal members match each shared archive.
`inputs.json` seals the final source, headers, documentation, evidence, receipts, fixtures, and consumed normal objects.
No production correction was needed after the shared builds.

## Shared auxiliary advancement behind playback

This batch supplies five complete native bodies, 2,610 bytes, and 750 instructions.
The existing core method receives one body and 2,180 bytes of credit.
The four shared physics helpers receive four bodies and 430 bytes of credit.
Networking receives no additional body credit. This batch defines no owner or import cell.

| Native address | Complete bytes | Source behavior |
| --- | ---: | --- |
| `005A0B60` | 2,180 | Advance a model auxiliary record through all native modes |
| `005F5F10` | 104 | Rebuild linear and transformed angular motion |
| `005F6070` | 71 | Copy 38 words forward, rebuild motion, and clear six words |
| `005F7150` | 173 | Calculate the quaternion derivative with native argument-word writes |
| `005F6FF0` | 82 | Normalize four components with an extended x87 reciprocal |

`model_auxiliary_advance.cpp` defines the existing `core::ServerStepAuxiliary::advance_005a0b60` method.
`model_auxiliary_math.cpp` contains the four complete shared helpers.
`model_auxiliary_math.h` declares their cdecl interfaces.
The advance method retains its ECX receiver, two raw DWORD arguments, and eight-byte callee cleanup.
The second argument contains float bits. The source reads those bits without an extra conversion.

Three actual native callers use this provider: `00503700`, `00545E80`, and `0055BFD0`.
The first caller advances 48 recorded auxiliary entries with stride `32C`.
The existing server-session source also advances 48 entries through this same method declaration.
Its actual normal object now binds to the new definition.
The larger playback update at `00503700` remains open, including model application and result or scene updates.

The source preserves selected-model, remote-server, current-frame, and history-frame branches.
Signed tick differences retain the native range from minus 36 through plus 36.
The source captures each required flag or counter before later copies can change overlapping fields.
It reloads fields after providers where the native code reloads them.
The history callback uses the actual auxiliary receiver and model index through virtual slot zero.
Its index read precedes the table read. The callback can change the real incoming step word.

The incoming tick and step words are native scratch outputs.
The selected branch writes a vector pointer into the step word before it stores elapsed float bits into the tick word.
Other branches publish scratch pointers during height correction.
The source writes these actual public words in the native order.
Its pointers address the corresponding live source scratch arrays. Their private numeric addresses differ from the original frames.

The quaternion derivative also uses its input argument words as scratch outputs.
It writes the negative dot product into the angular-pointer word before further input reads.
It then publishes the cross-product pointer into the quaternion-pointer word.
After the first output stores, it reloads the public output pointer twice and reloads that published pointer.
It keeps the captured output address for the final scalar store.
The fixture covers an output that aliases the method's own output argument word.
That case checks both the changed output destination and the final overwritten scalar value.

The frame copy retains 38 forward DWORD reads and writes, including forward-overlap propagation.
It captures its destination before those stores and retains that destination through the motion provider.
The fixture also places the destination directly on the copy method's own argument words.
After motion rebuilding, the method clears exactly six words at offsets `160` through `174`.

The arithmetic keeps the native x87 operations and float-store boundaries.
The extended angular scale and normalization reciprocal stay extended until their specified output stores.
The native reciprocal refinement remains the same bit-seed algorithm; it does not become a different square-root calculation.
The existing read-only owners supply the original constants: `006E9804`, `006EA44C`, `006EA494`, and `006E9808`.
Both normal audits check their actual payloads and permissions.

The packet is `.local/network/model-auxiliary-advance-semantic-v1`.
`native.json` checks every byte of the five complete spans.
`native-callers.json` records the three real caller spans and argument contexts without adding body credit.
`private-result.json` and `normal-result.json` record passing Debug and Release fixtures and import gates.
The fixtures cover disabled records, range limits, selected and remote branches, history callbacks, acceleration, and height correction.
They also cover ordinary math, forward overlap, public-word aliasing, and callback changes to the step word.
The existing session, motion-writer, model, and vector-transform boundaries are explicit controlled fixture providers.
These test providers do not replace production implementations or receive recovery credit.

`private-fp.json` and `normal-fp.json` cover all 217 floating-point instructions in the advance method's 21 native blocks.
The emitted checks require the same operation, memory-width, and x87-stack sequences for each block and all four helpers.
The normal Debug object includes local assembly labels that the private object omits.
The parser retains those local-label blocks within their actual function; it applies the same complete sequence requirements.
`normal-audit.json` checks all five return interfaces, actual provider definitions, and sixteen exact archive members per configuration.
Both shared libraries and the rebuilt Debug recovery checker pass their builds.
Only reconstructed fixtures execute. Their import gates admit Windows and compiler libraries.

Original private frames, incidental register values, non-returning callbacks, and exceptional floating-point fault-stack identity remain unproved.
Existing provider fidelity limits remain unchanged. No fake pool, model, constructor, or backend closes the remaining playback graph.
`inputs.json` seals the final source, headers, evidence, documentation, fixtures, receipts, and consumed normal objects.


## Best and average recorded-result generation

This batch adds four complete networking bodies, 692 native bytes, and 233 instructions.
It adds no owner or import cell.
The existing physics lap-count provider at `005443C0` supplies the signed cached-count query without duplicate body credit.

| Native address | Complete bytes | Behavior |
| --- | ---: | --- |
| `00594150` | 487 | Query all 48 rows, rank best or average times, and mirror the selected row |
| `00594060` | 97 | Write one packed ten-byte result row in native access order |
| `00594100` | 76 | Copy the first result into the selected-row slot through the actual writer |
| `005443F0` | 32 | Publish a cached column and load its time after a live cache-pointer reload |

`recording_results.cpp` contains the ranking, row writer, and selected-row mirror.
`recording_results.h` declares their cdecl interfaces.
The time arguments use their two actual DWORD words, with no implicit conversion at the call boundary.
`recording_grid_cached.cpp` supplies the actual thiscall getter with eight-byte callee cleanup.
The source uses `physics::ModelLapRecords::lap_count_005443c0` from `model_iteration.cpp` for the existing cached-count interface.
All other direct grid and reset providers already have genuine source bodies.

The rank method compares the initial cutoff with the exact native maximum before resetting results.
The native constant at `006F0EE0` is read-only and contains words `D1EB851F 4110624D`.
The source uses those same existing grid constants for its private work values, without claiming a new data owner.
The method captures the cached decision, then reads the grid argument again after reset.
It reads the live mode and cutoff words while it queries each of the 48 rows.

Mode zero selects the cached best interval or the actual interval before the cutoff.
An exact binary64 minus-one result becomes the native maximum marker.
Mode one first sets the column output to zero and checks the full signed minimum against the actual last column.
A failed check stores the maximum marker.
Otherwise, the final sample stores to binary64 before the first sample returns in extended ST(0).
The subtraction uses that stored final sample and the still-extended first sample.
The signed integer division reads the actual live minimum word. The average then stores to binary64.
No extra double or float intermediate changes that pipeline.

Ordered x87 comparisons exclude unordered values from the valid-row count and minimum selection.
Equal values retain their earlier row order. Negative and signed-zero values retain native comparison behavior.
The ranking scan retains the highest qualifying row index and queries that same bounded range for every selected row.
Each selected time becomes the maximum marker after its row is written.
The result output pointer stays captured while rows advance by exactly ten bytes.
The final selected-row mirror reloads the live result argument.
An empty valid-row set returns after reset, without calling the mirror.

The row writer captures identity, state, and the first packed field before the two native BYTE stores.
It samples later packed arguments after those stores.
The fourth field is read after the binary64 time load and before the float output store.
These accesses preserve outputs that overlap the writer's actual incoming argument words.
The packed fields use ten, ten, six, and six bits. Identity and state each use one BYTE.
The mirror reads the original packed fields before loading the float time.
It reads state before the binary64 store and identity afterward, then calls the same actual row writer.

The cached getter captures its row offset before publishing the output column.
It then reloads the object's cache pointer before loading the binary64 time.
An output can therefore redirect that live pointer without changing the captured row offset.
The new getter adds no bounds check or alternate storage.
The reused lap-count method retains its separate negative-index check and full DWORD result.

The source preserves the original public argument homes despite stack realignment.
Both normal objects derive the rank packet from the original EBX argument frame.
A named volatile parameter alone is not the qualification evidence; the emitted code and a direct assembly caller supply that proof.
The dedicated probe records the caller's exact six-word packet and changes it through an explicit reset boundary.
The real rank method must use replacement result and grid pointers, replacement mode and minimum, and the earlier captured cached decision.
Only the replacement results receive output. The original result buffer remains unchanged.
This probe is separate from the fixture that composes the actual reset implementation.

The local packet is `.local/network/recording-result-rank-semantic-v1`.
`native.json` covers every byte of all four complete spans.
`native-contract.json` records the original constant payload, public-word access order, arithmetic boundaries, and zero-credit provider reuse.
The main fixture composes twelve actual source objects in both private and normal configurations.
It includes the existing grid queries, grid cache, reset methods, clock conversion, lap-count method, and original constant providers.
Unused globals required by other methods in the reset object have explicit fixture-only storage and receive no recovery credit.

The fixtures cover all 48 ranks, cached and cutoff queries, both defined modes, ties, signed zeros, NaNs, and rejected rows.
They also cover packed-row argument aliases, a redirected live cache pointer, and the selected-row contents.
Twelve x87 precision and rounding settings check the average pipeline against its required store boundaries.
The separate public-packet probe also passes both configurations.
Its controlled reset callback supplies a test observation point and does not replace production reset behavior.

Both shared Debug and Release builds pass, including the rebuilt Debug recovery checker.
`normal-result.json` records both fixture exits, both import gates, zero compile/run codes, and all consumed input hashes.
`normal-audit.json` checks four native interfaces, x87 widths and store sequences, original public homes, and canonical provider reuse.
Twelve exact object members match each normal archive.
The native and emitted checks retain all floating-point operations; no failed operation is removed from the proof.

Native modes beyond zero and one leave the private work arrays uninitialized.
The source retains those branches and adds no fallback data or new validation.
Original private-frame contents, incidental registers, and exceptional floating-point fault-stack identity remain unproved.
The following section supplies the race-result builder at `00594340`. The larger playback update at `00503700` remains open.
Only reconstructed fixtures execute. Their import gates admit Windows and compiler libraries.
`inputs.json` seals the final source, headers, documentation, evidence, fixtures, receipts, and consumed normal objects.


## Race-result generation and its time providers

The race-result builder now calls complete source providers throughout its direct chain.
This batch adds eight networking functions, 1,132 native bytes, and 375 native instructions.
It adds no storage owner or import cell.

| Native address | Complete source function | Native bytes |
| --- | --- | ---: |
| `00594340` | `rank_recorded_race_00594340` | 867 |
| `00543AC0` | `RecordedGridView::earliest_time_00543ac0` | 132 |
| `00543BE0` | `RecordedGridView::gap_to_earliest_00543be0` | 78 |
| `005443A0` | `RecordedGridView::cached_last_row_005443a0` | 4 |
| `005443B0` | `RecordedGridView::cached_row_count_005443b0` | 4 |
| `00544410` | `RecordedGridView::cached_best_overall_00544410` | 24 |
| `00544430` | `RecordedGridView::cached_column_leader_00544430` | 19 |
| `00544450` | `RecordedGridView::cached_field38_00544450` | 4 |

The implementations are in `recording_race_results.cpp` and `recording_grid_race.cpp`.
The existing physics getter at `005443C0` supplies cached lap counts. It receives no new function credit.
The existing reset, grid queries, result writer, and scale data supply the other direct dependencies.

The builder uses a native cdecl interface with five 32-bit incoming words.
The cutoff occupies two words. Only the low byte of the fifth word controls lap-gap correction.
The grid methods retain their native thiscall interfaces and stack cleanup.
The time methods return the x87 value in `ST(0)`.

The builder compares the cutoff before reset and retains that cache decision.
It reads the grid and output from their original incoming homes after reset.
Later provider calls use the native captured receiver or the required fresh receiver.
The implementation uses `_AddressOfReturnAddress()` to locate the original words.
The emitted-code audit checks that the intrinsic refers to the actual incoming frame.

The builder ranks up to 48 rows by signed lap count and then by stored finish time.
It retains native tie order, the cutoff path, lap-gap correction, and packed field widths.
The leader average uses two binary64 samples, an extended subtraction and division, and one binary32 output store.
The leader count follows that float store through the same captured output pointer.
The final pass writes column-leader counts into bits 10 through 19 of each valid result row.
It then writes the actual grid field at offset `38` to result offset `202`.

The earliest-time query compares an extended sample before it reloads the selected binary64 sample.
Its output starts at minus one and changes only when the native comparison selects a row.
The gap query stores its first sample as binary64 before the earliest-time call.
That call uses the second original argument word as its output home.
The final subtraction uses the stored first sample and the returned extended value.
The cached overall query writes the first output before it reads the second incoming output pointer.
It reads the returned double after both output stores.

Fresh LLVM disassembly supplies all eight complete spans and their byte hashes.
Retained Ghidra output supplies another source of evidence. Its earliest-time output omits the live minimum in `ST(1)`.
The native instructions define that minimum and its comparison order.
The native callers are `00503990`, `00539ED0`, and `005946B0`.
The following sections supply `005946B0` and `00503990`. The native caller at `00539ED0` still needs source closure.

The evidence packet is `.local/network/recording-race-result-semantic-v1`.
`native.json` records complete spans, instructions, hashes, and direct calls.
`native-contract.json` checks the three actual constant payloads and the retained caller references.
`private-result.json` records successful Debug and Release fixtures and import checks.
`private-audit.json` records stack cleanup, public homes, provider reuse, and emitted x87 operations.
The common-build commands are in the packet's `CHECKS.md`.
Normal Debug and Release fixtures, public-home probes, and emitted-code audits pass.
All fourteen consumed object members match their current archives in each configuration.

The main fixture composes fourteen actual source objects, including the existing reset and writer.
It checks cached and cutoff results, all 48 rows, lap gaps, packed counts, and empty results.
It also checks the cached overall output alias and the gap query's original scratch argument word.
Twelve x87 precision and rounding settings check the leader-average store boundaries against an independent instruction reference.
A separate probe controls only reset and changes the exact five-word incoming packet from an assembly caller.
This probe checks the captured cache decision and the subsequent live grid and result reads.
The fixture's unused reset globals are test storage. They receive no production owner credit.

The source retains the native valid-grid contract and adds no bounds clamp or replacement result.
Corrupt row counts, private-frame contents, incidental registers, and exceptional FPU fault-stack identity remain unproved.
These limits do not exclude valid public homes or aliases.
All original files remained read-only, and no original executable ran.


## Recording result dispatcher and postprocessors

The result dispatcher at `005946B0` now calls both recovered result builders and their complete postprocessors.
This batch adds six networking functions, 556 native bytes, and 197 native instructions.
It adds no storage owner or import cell.

| Native address | Complete source function | Native bytes |
| --- | --- | ---: |
| `005946B0` | `build_recorded_results_005946b0` | 178 |
| `00594F10` | `recorded_result_class_00594f10` | 117 |
| `00594F90` | `classify_recorded_results_00594f90` | 60 |
| `00594FD0` | `refresh_recorded_result_states_00594fd0` | 175 |
| `00538B30` | `client_race_interface_00538b30` | 6 |
| `0053DDF0` | `ClientRaceFlags::read_flag_0053ddf0` | 20 |

The new files are `recording_result_dispatch.cpp`, `recording_result_state.cpp`, and `recording_result_state.h`.
The dispatcher uses cdecl and ten incoming 32-bit words.
It captures the output pointer before reset and reads the selection word after reset.
Modes 1, 2, and 4 select best intervals. Modes 3, 5, and 6 select the supplied best-or-average mode.
Mode 7 selects the race builder. Other values retain the reset result.
The seven native switch entries at `00594764` confirm these branches. They receive no storage credit.

The dispatcher reads both header words before the first header store.
It reads the optional state byte after that store and before the second header store.
It then applies the state postprocessor, when selected, and the classification postprocessor.
The final increment changes only the 16-bit revision at offset `206`.
All calls retain the captured output pointer, even when reset changes the original incoming pointer word.

The classification query retains the identity after its first server-thread predicate.
The server or client flag reader writes one byte into the query's original incoming word and returns that word's address.
Flag bit 1 selects class `1C` without a second thread predicate or a model callback.
Otherwise, a fresh thread predicate selects the actual server or client model provider.
A null model selects class `22`. A valid model supplies its packet through virtual slot 4.
The query writes that packet pointer into the same original incoming word before the final classification query.

The original ends with a tail jump to the existing pure pointer query at `00547F90`.
The source preserves the original incoming word and the pointer value that this provider consumes.
It does not claim the original return address, private frame, or tail-jump instruction sequence.
The existing provider reads packet offset `C`, then returns bits 10 through 15 without a callback.
Its actual source and current object interface receive separate audits.

The classification pass reads each packed result word after the classification callback returns.
It changes only bits 20 through 25 and retains callback changes in the other bits.
The state pass checks each row identity, calls the actual thread predicate, and then reads that identity again.
It updates 48 rows and the separate mirror row.
The server path retains the native `1186` offset before its state-byte read.
The client path retains its null check and zero state result.

The client interface getter reads the existing `startup_interface_slot_00be0e44` declaration.
That startup slot remains a genuine unresolved storage owner. This batch supplies no invented pointer cell or pool extent.
The other providers already have source: server predicate, race interface, server flag reader, model accessors, and packet classification.
The new source calls those canonical interfaces. It does not add replacement production providers.

The local evidence packet is `.local/network/recording-result-dispatch-semantic-v1`.
Fresh LLVM output supplies all six full spans and byte hashes in `native.json`.
The retained Ghidra functions supply another source of evidence.
`native-contract.json` checks the switch entries, header order, late packed read, and original tail query.
`private-result.json` records successful Debug and Release fixture runs and their import checks.
`private-audit.json` records stack cleanup, original public homes, unique providers, and the absence of new floating-point operations.
Normal Debug and Release fixtures, original public-word probes, and emitted-code audits pass.
All sixteen composed members match the current archives in each configuration.
A separate audit checks seven canonical providers in six current archive members, without new recovery credit.

The runtime fixture composes sixteen actual result, reset, grid, writer, and data objects.
It uses explicit test-only observation boundaries for the thread predicate, model access, server flag reader, race getter, and packet query.
These boundaries permit callback changes and null results. They receive no recovered-function credit.
The new client getter and flag reader run as actual compiled source against test-only slot storage.
The fixture does not claim complete runtime composition of the broad core provider objects.
`provider-audit.json` separately checks seven canonical providers in six actual archive members per configuration.
It checks their current hashes, stack cleanup, callback-free final packet query, and actual thread-ID import.

The fixtures cover every dispatcher branch, header words, optional state byte, mirror state, and revision wrap from `FFFF` to zero.
An assembly caller places the complete result output over the dispatcher's exact ten incoming words.
The actual reset changes those words. The dispatcher retains its captured output and reads the changed mode and headers.
Another assembly caller checks the classification word during the callback and after return.
A callback changes the packed word before the postprocessor reads it.
A controlled thread predicate changes the row identity before the state provider reads it again.
The actual earlier builder checks also retain their 48-row and x87 rounding-mode coverage.

The following section supplies `00503990`. The upstream callers at `005398F0` and `00539ED0` still need source closure.
The native mutable model interfaces remain callback boundaries. Their complete concrete tables and startup storage remain outside this batch.
The evidence does not establish arbitrary private-frame, fault-register, or return-address identity.
Valid public homes, callback-visible stores, and aliases remain part of the checked contract.
No original executable ran, and no local game or evidence file was uploaded.


## Playback result refresh and real grid copy

The playback result caller at `00503990` now calls complete source providers for its direct result path.
This batch adds six networking functions, 406 native bytes, and 143 native instructions.
It adds no storage owner or import cell.

| Native address | Complete source function | Native bytes |
| --- | --- | ---: |
| `00503990` | `update_recorded_results_00503990` | 228 |
| `00543470` | `RecordedGridView::copy_rows_00543470` | 142 |
| `005AA390` | `copy_recorded_grid_005aa390` | 18 |
| `005AA800` | `recorded_session_index_005aa800` | 6 |
| `005AA840` | `recorded_result_cutoff_005aa840` | 7 |
| `00567260` | `selected_recorded_session_00567260` | 5 |

The new files are `recording_playback_results.cpp`, `recording_playback_results.h`, and `recording_grid_copy.cpp`.
The existing selector at `0055A6A0` receives no new function credit.
The five-byte native thunk at `00567260` remains a separate complete entry that calls that selector.
The source preserves its cdecl return value and does not claim identical jump bytes or private frames.

The playback caller selects its session from the recorded-state index during phase 1.
Other phases use the existing session selector through the genuine thunk.
It captures the configuration pointer before it resets the result block.
It then reads the selected signed 16-bit kind from that captured configuration.
Kinds 1 through 6 use the best-interval builder. Kind 7 uses the race builder.
Other kinds and the minus-one selection return after reset.

The caller requests the selected source grid through the background interface's actual virtual slot `2C`.
A valid source grid passes through the real copy into the global recording grid.
The result builder retains the original source receiver after that copy.
The cutoff getter loads a binary64 value into `ST(0)`. The caller stores it as binary64 before it calls either builder.
A null source still publishes the selected session header and applies the state postprocessor.
The caller writes the zero sequence header before it writes the captured selected index.
It then calls the existing state postprocessor at `00594FD0`.

The grid copy has a thiscall interface with two incoming words and eight-byte stack cleanup.
It clears the destination before it captures the source pointer and first-row offset from their original incoming homes.
It computes signed row and column limits from the source and destination dimensions.
Its row subtraction and index arithmetic retain native 32-bit wrap behavior.
The source does not clamp invalid dimensions or replace negative limits with invented data.

The copy writes the column limit into its original first incoming word.
The captured source pointer remains separate from that word.
Each cell reads the original second incoming word again to obtain the source-row offset.
The source shift and data pointer precede the source sample. The destination shift and pointer follow that sample.
The column limit receives a fresh read after each destination store.
The destination reset and cache recomputation follow the complete cell loop.
This preserves the native clear-before-copy behavior when source and destination share storage.

The recorded index and cutoff use offsets 8 and 0 of the existing recorded-state aggregate at `00E56D08`.
The runtime fixture links the actual `recording_model_state.asm` object and receives no new owner credit for it.
The result header writes use offsets within `recording_results_00e6f86c` rather than new standalone cells.
The complete recording-grid and result-block owners remain unresolved.
The source continues to use those genuine existing declarations.

The evidence packet is `.local/network/recording-playback-result-semantic-v1`.
Fresh LLVM output and `native.json` record all six complete spans, instruction counts, direct calls, and hashes.
The retained Ghidra bodies supply another source of evidence.
`native-contract.json` checks the public copy words, cutoff store, header order, and selector target.
The direct native upstream caller is `00503700`, which remains outside this batch.
The larger race publication paths at `005398F0` and `00539ED0` remain open.

Private Debug and Release fixtures pass. Their import gates and consumed hashes are in `private-result.json`.
`private-audit.json` checks stack cleanup, the original copy homes, provider reuse, and x87 widths.
The fixture composes eighteen actual C++ objects and the existing assembly data owner.
It includes the real result builders, grid clear/reset/recompute methods, and state postprocessor.
Background, thread, and model interfaces use explicit test-only observation boundaries.
Those boundaries receive no production function or owner credit.
The canonical provider audit checks eleven existing providers in ten exact current archive members per configuration.
The normal Debug and Release fixtures and current archive-member audits pass.
The canonical provider audit checks eleven providers in ten current members per configuration.

The playback fixtures cover both result builders, phase 1, the selector path, null source, invalid kind, and minus-one selection.
The grid callback changes the selected index and kind after the caller captures them.
The checks retain the original captured session and branch.
The copy fixtures cover truncated dimensions, a negative signed row limit, and shared source/destination storage.
An assembly caller places destination cell storage over the copy's second incoming word.
The actual clear resets that row offset. The first copied sample changes it again before the next source-row read.
The caller also checks that the first incoming word returns as the column limit.
The earlier complete builder fixtures retain their 48-row and x87 rounding-mode checks.

The evidence does not establish arbitrary private-frame, fault-register, or return-address identity.
It preserves the checked valid public homes, cell-store order, callback contract, and floating-point widths.
No original executable ran, and no original assets or local evidence were uploaded.

### Session result refresh and missing-row selection

This batch adds seven complete networking functions. It adds 2,422 native bytes and no data owners.
Fresh LLVM output covers all 822 native instructions. Retained Ghidra output supplies separate evidence where available.

| Address | Native bytes | Recovered behavior |
| --- | ---: | --- |
| `005398F0` | 506 | Refresh the current session, merge result sets, publish headers, and fill missing rows |
| `00539860` | 18 | Return the indexed result block within the original receiver |
| `00594780` | 451 | Merge the best eligible time for each of 48 model identities |
| `00594950` | 500 | Merge source blocks with signed per-source quotas and a shared identity filter |
| `00594BE0` | 778 | Select missing model rows with the original sampled or uniform weights |
| `005940D0` | 36 | Find a row through a full-word identity comparison |
| `00594B50` | 133 | Insert a missing row with the captured identity and current provider state |

The source files are `recording_session_results.cpp`, `recording_result_merge.cpp`, and `recording_result_fill.cpp`.
The header declares the actual entry interfaces. The indexed row getter has four-byte thiscall stack cleanup.
The merge and fill entry points have caller stack cleanup. They read their original incoming argument words.
The pointer and quota lists remain live across the reset and writer calls.
The insertion method captures the identity after the server predicate and before the model-state provider.
It reads the complete state word before it scans result rows.

The refresh method loads the virtual table again before each callback.
Its initial ten-word builder packet grows across the original no-argument virtual callbacks.
The quota packets also remain on the stack while the configuration callbacks run.
The final configuration flag changes only the low byte of the callback's `ECX` value.
The source preserves the other three bytes in the actual fill packet.
The receiver and selected output pointer remain captured where the native caller captures them.

Both merge methods scan 48 rows and preserve stable selection order on equal times.
They compare binary32 samples against binary64 candidates with x87 unordered comparison behavior.
Selected candidates receive the native binary64 store before later ranking.
The quota method selects the fastest mirror row after the quota merge.
This row can differ from the first published row.
The best-time method retains the model generation filter and its actual model-record storage.

The fill method retains signed priorities, six-byte candidate spacing, full 48-row scans, and 32-bit weight arithmetic.
It excludes the actual selected model and skips an existing row only when its state matches.
The sampled path calls the existing model sampler and random-number providers.
Four intermediate differences receive binary32 stores. The remaining arithmetic stays on the x87 stack until the actual conversion helper.
The mode-specific sample, native binary32 multipliers, and binary64 uniform scales retain their original values and widths.
No C++ floating-point approximation replaces this pipeline.

The evidence packet is `.local/network/recording-session-result-semantic-v1`.
`native-check.py` checks every byte in all seven complete spans.
`contract-check.py` checks immutable operand bytes, section permissions, and all six native switch targets.
The switch table supplies code evidence and receives no new owner credit.
`audit-normal.py` checks the actual argument homes, stack cleanup, x87 pipeline, and current archive member identity.
`audit-providers.py` checks the six existing interface providers that the fixture controls for observation.
Their actual production symbol names must resolve uniquely in each normal archive.

Private Debug and Release fixtures pass. They compose thirty actual objects per configuration.
These include all seven new bodies, earlier result builders, grid methods, writers, model storage, sampler, random generators, and conversion helper.
The fixtures cover both refresh phases, ordinary and quota merges, generation filtering, negative limits, duplicate states, and sampled and uniform selection.
They compare the sampled arithmetic under twelve x87 precision and rounding settings for all six modes and the default branch.
Naked virtual callbacks inspect the pending builder packet and the final full flag word.
Earlier grid-copy alias and result-ranking checks remain in the composed fixture.

The fixture controls server status, model lookup, and session interfaces with explicit observation callbacks.
It also supplies unresolved sampler configuration views and a model-initialization boundary that fails if reached.
These test boundaries are not production implementations and receive no recovery credit.
The complete grid and result owners, session-object allocation, and sampler configuration owners remain unresolved.
This batch does not infer their extents or initial values.
The larger upstream paths at `00503700` and `00539ED0` remain open.
The former open `005398F0` path now has source for its complete direct result chain.

The evidence does not establish identical private frames, arbitrary fault registers, or floating-point exception stack state.
Normal observable argument accesses, callback packets, result stores, and arithmetic widths remain within the checked contract.
No original executable ran. No original assets or local evidence were uploaded.

Normal Debug and Release fixtures now pass with the current shared-build objects.
`normal-result.json` records the import gates, return codes, and consumed input hashes.
`normal-audit.json` proves the thirty consumed objects match their current archive members in each configuration.
It also checks original public homes, stack cleanup, the low-byte flag packet, and the emitted x87 pipeline.
`provider-audit.json` confirms the six controlled interface boundaries have unique canonical production definitions and matching consumed symbol interfaces.
`inputs.json` seals the evidence, sources, included headers, current normal objects, and retained decompiler inputs.

### Queued effects in the playback update path

This batch adds eight complete native bodies, with 610 bytes and 204 instructions.
Seven bodies belong to networking. The shared voice-state helper belongs to menus.
The networking addition is 584 bytes. The menus addition is 26 bytes.

| Address | Native bytes | Recovered behavior |
| --- | ---: | --- |
| `005AE660` | 104 | Drain pending effects, update their transforms and positions, and rotate voice state |
| `005AE6D0` | 238 | Allocate a node, create its voice, transfer its reference, and advance the queue |
| `005AE5D0` | 132 | Release and recycle every active node, then reset the queue indices |
| `005AE3D0` | 20 | Remove the first free node from the published pool |
| `005AE3F0` | 16 | Return a node to the captured pool head |
| `005AE340` | 69 | Build all 64 free links and initialize the pool header |
| `005AE3B0` | 5 | Enter the existing pool-pointer publisher through its native tail entry |
| `004ED230` | 26 | Move the current voice-state byte to the previous-state byte |

The source files are `recording_effect_queue.cpp`, `recording_effect_pool.cpp`, and `recording_effect_queue.h`.
The publisher at `005AE3C0` already has source in `session_activation_initialize.cpp`.
This batch reuses that definition and its existing address views. It adds no publisher body credit.
It also reuses the actual voice factory, reference holders, and default-model predicate.
The caller at `00503700` reaches the updater directly.
Other native callers include `0055BFD0` for updates and `00573CD0` for flushing.
Those larger callers remain outside this batch.

The pool owner starts at `00E7B688` and ends before `00E7D098`.
Its four header words occupy 16 bytes. Its 64 slots occupy 104 bytes each.
The complete owner therefore occupies 6,672 bytes.
The initializer supplies the exact start, stride, byte count, loop bound, and final null link.
The separate published-pointer owner at `00E7D0B0` occupies four bytes.
Independent native float stores start at the two following addresses, `00E7D098` and `00E7D0B4`.
They are outside these owners.
Both owners occupy the original image's writable, loader-zero range.
The original zero image remains distinct from the state after initialization and publication.

The source keeps one pool aggregate and one pointer cell under their existing canonical names.
It does not create separate cells for the aggregate's interior fields.
The queue entries, active-list head, and queue indices retain genuine unresolved views.
This batch supplies no invented storage for those views.

The spawn path leaves seven argument words pending across the default-model predicate.
It uses only the predicate's returned low byte to choose voice group 1 or 2.
It then completes the actual ten-word fastcall voice-factory packet.
The queue index receives fresh reads at the original provider boundaries.
The callback registration can change that index before the final wrap or increment.
The voice reference transfer retains the returned holder pointer and reloads it after a release callback.
A failed node allocation leaves the read index unchanged.
The updater retains the native retry loop if a pending queue cannot obtain a node.

The updater calls the transform provider with the node's offset-4 address.
It then reads the position provider again and passes the offset-16 address.
A missing position provider clears offsets 24, 20, and 16 in that order.
The source preserves each virtual-table load relative to the pending argument push.
This order matters when a callback points the next provider at its original public argument word.
The flush path captures the next node before any release callback can change the current node's links.
The recycler captures the published pool pointer before either store, including valid pointer-cell aliases.

The evidence packet is `.local/network/recording-effect-queue-semantic-v1`.
`native-check.py` checks every byte of all eight complete native spans with fresh LLVM disassembly.
Retained Ghidra output supplies separate evidence for the retained functions.
The five-byte tail entry has fresh native evidence; it has no separate retained function export.
`owner-check.py` checks exact loader-zero extents, writable section flags, and full original text references.
`audit.json` records the spans, owner bounds, instruction counts, and area accounting.

Private Debug and Release checks pass.
The main fixture composes thirteen actual source objects, including the existing publisher, voice factory, voice pools, reference helpers, and model predicate.
It checks all 64 usable slots, exhaustion, recycling, queue wrap, callback index changes, and release order.
It also checks missing position and child providers, captured next-node links, and fresh update links.
A callback redirects the second provider to the first callback's exact public incoming word.
The second table load precedes the push that changes that word. Both configurations pass this alias check.

A separate five-object probe controls the predicate and voice factory to inspect their public packets.
It checks all seven pending words, all ten factory words, and raw predicate values with unequal high and low bytes.
Those controlled providers are test-only observation boundaries and receive no recovery credit.
The reused publisher object's unrelated state views and initialization services also use explicit test-only boundaries.
The unrelated service functions fail if reached. The fixture does not exercise them.
The actual source, child, transform, position, and registration interfaces use explicit callback probes.

This batch adds no floating-point arithmetic. The composed voice factory retains its existing checked arithmetic and documented limits.
The evidence does not establish identical private frames, return addresses, or arbitrary fault registers.
It preserves the checked public callback words, provider interfaces, live index reads, and reference stores.
The full playback caller, model-render update, animation state, and remaining queue owners still require recovery.
No original executable ran. No original assets or local evidence were uploaded.

Normal Debug and Release checks now pass with the current shared-build objects.
`normal-result.json` records the thirteen-object composition and five-object packet probe for each configuration.
It includes their import gates, compile results, fixture results, and consumed hashes.
`normal-audit.json` verifies all thirteen actual archive members per configuration.
It also checks full-archive provider and owner uniqueness, exact BSS extents, callback load/push order, and absence of a hidden initializer.

The native initializer words at `0071E1D8` and `0071E1DC` refer to `005AE330` and `005AE3B0`.
The first wrapper calls the pool initializer and then enters the exit-registration path at `005AE390`.
That first wrapper, its exit registration, and the complete reconstructed initializer-table binding remain open.
The fixture explicitly initializes and publishes the pool through actual recovered bodies.
This batch does not claim automatic native startup closure.
`inputs.json` seals current sources, headers, normal objects, evidence, and retained exports.

### Ambient voices and effect-pool startup

This batch adds ten complete bodies, with 1,444 native bytes and 481 instructions.
The three startup bodies belong to networking and occupy 23 native bytes.
The seven ambient and voice bodies belong to menus and occupy 1,421 native bytes.
The source files use the networking directory because the playback update calls this complete group.
This batch adds no data owners.

| Address | Native bytes | Recovered behavior |
| --- | ---: | --- |
| `005AE330` | 10 | Initialize effect-pool storage, then register its native exit callback |
| `005AE390` | 12 | Register that callback through the existing CRT exit service |
| `005AE3A0` | 1 | Return from the original empty exit callback |
| `00593510` | 310 | Update ambient state, apply fading, and record a changed gain |
| `00593650` | 822 | Create, replace, clear, or roll back the ambient voice set |
| `00593470` | 94 | Clear ambient voice references through the actual reference holders |
| `00593990` | 101 | Apply the fixed or scaled gain to each current voice |
| `00593A00` | 25 | Return the gain expression directly on the x87 floating-point stack |
| `00593A20` | 47 | Record the converted gain byte and finish the event through the original tail interface |
| `004ED190` | 22 | Pass a non-null holder's original gain word to the existing gain setter |

The source files are `recording_effect_startup.cpp`, `recording_ambient.cpp`, and `recording_ambient.h`.
The native exit callback is exactly one `RET` byte. Its empty source body reproduces that actual behavior.
It is not a replacement for missing cleanup.
The startup wrapper uses the previous batch's actual 64-slot pool initializer.
The exit wrapper returns the existing registration service's result.
The original initializer word at `0071E1D8` points to the recovered wrapper at `005AE330`.
The complete initializer-table owner and its invocation binding remain unresolved.
This batch does not claim automatic whole-program startup closure.

The ambient updater is a direct dependency of playback caller `00503700`.
It manages sound voices and fading. It does not update geometric animation.
Its full provider chain now has source, including the 822-byte voice transition method.
The transition method preserves all repeated session-kind queries and fresh count reads.
A failed voice creation clears the active flag and releases only the successfully created prefix.
The normal clear loops read the count again after each complete reference operation.
The forced branch retains the native unordered floating-point comparisons.

The source reuses the actual voice factory, holder clear and release methods, reference retain helper, and gain setter.
It reads `sound_resources_00d8c358[10]`, the existing canonical owner entry at native address `00D8C380`.
The ambient slots, state fields, and fade scalar remain genuine unsized views.
The shared floating-point threshold also retains its existing declaration.
Their complete owners remain unresolved. This batch invents no storage or initial values for them.

The updater changes its original incoming mode word into a binary32 gain work word.
The event publisher and final commit call share that same original word through native tail interfaces.
The publisher retains the type-18 word on the stack while it reserves its one-byte payload.
It reads the gain only after the reserve call returns.
A reserve callback can therefore change that exact gain word before conversion.
The gain-holder method also tail-shares its original incoming gain word with the existing setter.
The gain loop reads its original gain word again for each voice.

The fade decrement stores binary32 without popping its x87 value.
The following zero comparison uses that unrounded value on the floating-point stack.
The gain expression also returns directly on that stack, without a binary32 or binary64 temporary.
The gain loop rounds each scaled value only in its outgoing binary32 argument word.
The publisher multiplies by the actual binary32 scale and calls the existing integer conversion helper.
The local immutable step and scale bits match original read-only operands at `006EA48C` and `006EE4D0`.
They receive no native owner credit.

The evidence packet is `.local/network/recording-ambient-semantic-v1`.
`native-check.py` checks every byte of all ten full spans with fresh LLVM disassembly.
The retained Ghidra exports provide separate evidence where available.
The native startup wrapper and empty callback have explicit missing-export records where no separate retained export exists.
`contract-check.py` checks the original initializer word, immutable operand bytes and permissions, public tail word, and non-popping fade store.
`audit.json` records all spans, instruction counts, direct edges, retained inputs, and area accounting.

Private Debug and Release fixtures pass.
The main fixture composes nineteen actual source objects.
These include the real voice factory, sound-resource owners, reference helpers, event begin/reserve/commit methods, and integer conversion helper.
It also uses the real CRT exit registration, append, and lock-wrapper methods.
Heap and lock services use explicit test-only boundaries. The tests cover successful and failed registration.
The fixtures cover voice rollback, live counts, captured branch inputs, fade triggering, and signed wrapping counters.
They test gain returns and conversion under twelve x87 precision and rounding settings.
The test values include quiet NaNs, signaling NaNs, infinity, and conversion overflow.
The forced-branch table also checks NaN routing and active-state behavior.

A separate eighteen-object probe controls event begin, reserve, and commit to inspect their public packets.
An assembly caller records the exact incoming word address and the word left after return.
The final commit sees that same address through both updater and publisher tail entries.
A second test places the payload on the original gain word itself.
Another valid alias lets the first voice's gain store change the gain read for the next voice.
The gain-holder tail test checks a clamp written back into its own original incoming word.
These checks pass in both private configurations.

The client and session selector interfaces use explicit observation boundaries in the runtime fixtures.
The normal audit must also verify their canonical existing definitions and actual archive members.
Unrelated services in the reused publisher object fail if reached.
Fixture state, threshold, allocator, and callback definitions receive no production function or owner credit.
The evidence does not establish identical private frames, arbitrary fault registers, or exceptional floating-point stack states.
It preserves the checked original public words, tail interfaces, callbacks, state stores, and arithmetic widths.
The full model-render dependency at `005637E0` and the larger playback caller remain open.
No original executable ran. No original assets or local evidence were uploaded.

Normal Debug and Release fixtures now pass with the final shared-build objects.
`normal-result.json` records both runtime variants, import gates, return codes, and consumed hashes for each configuration.
`normal-audit.json` verifies the nineteen composed objects against their actual archive members.
It also verifies two further canonical interface objects and unique definitions across each complete archive.
The emitted-code checks confirm the original public homes and tail interfaces, pending packets, and all native x87 store boundaries.
The new source objects define no external data owners.
`inputs.json` seals the current production sources, included headers, normal objects, native evidence, and retained-export absence checks.

## Complete playback model update

Two complete Main functions now have readable source in `recording_playback_step.cpp` and `recording_playback_time.cpp`.
They add two networking bodies, 753 native bytes, and 230 native instructions. They add no data owners.

| Native address | Function | Bytes |
| --- | --- | ---: |
| `00503700` | Advance playback models, reorder the active ring, and refresh results | 646 |
| `005AA790` | Adjust playback time from direction and task rate | 107 |

The existing playback controller at `00503480` now binds its real model-update entry.
The updater advances all 48 auxiliary records at the native 812-byte stride.
It captures the tick once and reads the step again for each auxiliary call.
Ambient voices update before the two session callbacks. Scene effects update before model iteration.
Each session callback retains the captured table, reads the current receiver after the cutoff getter, and receives a binary64 argument.
The second callback reads the session pointer and table again after the first callback returns.

The original direction argument becomes the model iterator. Its exact public stack word receives zero and each subsequent iterator result.
The source uses the return-address intrinsic to find that word. A separate compiler-selected local would change visible alias behavior.
The state query consumes AL. The updater reloads the model after activation or unlink callbacks where the native code does so.
It retains the native active-ring representation, where each link points four bytes into its record.
The minimum search keeps its x87 value live. The adjacent swaps retain all six native stores in order.
Equal values and unordered comparisons retain their native branch behavior.
The countdown decrement and rate multiplication wrap at 32 bits before the signed branch test.

The timing provider replaces its own original argument word with the signed task rate.
A negative direction uses `FILD32`, binary64 reverse division, and binary64 reverse subtraction.
It stores binary64 without popping, then compares the unrounded x87 value before the zero clamp.
A positive direction adds the same unrounded reciprocal and stores binary64. A zero direction leaves the time unchanged.
Both math constants reuse their existing canonical owners. The tick, time, and countdown reuse the existing recorded-state aggregate.
The session pointer at `00C72160` remains a genuine unresolved view. This batch supplies no storage or initial value for it.

Evidence stays in `.local/network/recording-playback-step-semantic-v1`.
Fresh LLVM listings cover both full spans. Retained Ghidra output supports the source and call review.
Private Debug and Release fixtures pass with 39 actual objects, including the recorded-state assembly owner.
They compose the real auxiliary, query, list, activation, unlink, result, grid, ranking, writer, and model-state providers.
Ambient and effect updates use explicit observation callbacks in this fixture. Their real archive providers receive separate binding checks.
Unentered services from the broad composed objects fail if reached.
The missing model-render provider at `005637E0` uses an explicit fixture observation callback.
That callback is not a production definition or a recovered body.

Assembly callers check the exact public iterator and timing words.
Fixtures cover callback changes to the iterator and session receiver, activation, removal, ring swaps, equal values, NaNs, and signed countdown overflow.
They also cover twelve x87 precision and rounding combinations.
The emitted audit checks the complete native floating-point operation sequences, memory widths, original argument addresses, and return interfaces.
Normal Debug and Release fixtures and emitted audits pass with the current shared libraries.
Run `check.py --normal` and `audit-normal.py` to repeat these checks.
`normal-result.json` and `normal-audit.json` record normal fixtures, unique canonical providers, and exact current archive members.
`inputs.json` records the final consumed source and object hashes.

The full model-render function at `005637E0` remains unresolved. This batch does not close the complete playback component link.
Original private frame identity, exceptional fault-stack identity, and arbitrary interrupted register states remain unproved.
Only reconstructed fixtures run. No original executable or DLL runs, and no original assets leave the workspace.

## Race-result finalization and submission

The complete Main finalizer at `00539ED0` now has source with its nine missing direct providers.
This group adds ten bodies, 1,813 native bytes, and 563 native instructions.
Existing builders, classifiers, grid methods, getters, and queue methods receive no new body credit.

| Native address | Function | Area | Bytes |
| --- | --- | --- | ---: |
| `00539ED0` | Finalize the session results and build the submission packet | Networking | 1,251 |
| `00539E90` | Copy per-model race flags into result words | Networking | 63 |
| `0053A3C0` | Retire eligible result models | Core | 146 |
| `0053B630` | Read the session model flag | Core | 14 |
| `0053DA40` | Copy both race totals | Core | 31 |
| `004F94C0` | Check profile limits | Core | 122 |
| `004F8F50` | Return the existing limit-manager view | Core | 6 |
| `005956A0` | Map the configured track to its result class | Core | 62 |
| `00625C80` | Copy or reject the race submission packet | Menus | 100 |
| `0061CE50` | Write through the real message queue | Menus | 18 |

The area totals are two networking bodies with 1,314 bytes, six core bodies with 381 bytes, and two menu bodies with 118 bytes.
Sources are `race_result_finalize.cpp`, `race_result_retirement.cpp`, `race_result_limits.cpp`, and `race_result_submission.cpp`.
The existing `SessionResults` view adds the real `finalize_00539ed0` method.

The finalizer resets and recomputes the real grid, refreshes the session results, and calls the real race builder.
It retains the pending cutoff and mode words across the grid callback.
Four postprocessors retain their argument packets until the common cleanup.
The totals destination remains pending through the race-interface getter.
Each virtual call reloads its table and receiver as the native code does.
Model retirement checks all 48 identity bytes, including rows after an unused identity.
It preserves the model pointer across classification and reads the final callback table again after packet adjustment.

The track class returns a complete EAX value from zero through three. The retained decompiler incorrectly describes a character result.
The profile check returns AL. Fresh native call-site checks show that all three original callers consume AL.
The minimum profile limit reads one byte. The profile value reads an unsigned 16-bit word.
The class-indexed lower and upper limits keep their unsigned byte comparisons and disabled value of 255.
The native race getter preserves ECX and EDX. The source retains the cursor and identity across its canonical getter call.
It does not impose a new register-preservation promise on that getter's C++ interface.

The entry retains the native 996-byte reservation and three saved registers.
Its submission packet starts 852 bytes below the original return address and ends directly below that address.
The packet has a 20-byte header and space for 64 records at a 13-byte stride.
The source writes only the fields that the native function writes. It preserves all unwritten incoming bytes.
Both context iterators use their actual native frame words. The warning flag and text keep their original offsets.
The error getter, formatter, local report, and initial context iterator retain the native pending argument words.
The warning transfer keeps its packet pointer pending through the unbounded terminator scan.
The final configuration argument remains pending through submission.

The distance gate uses `FILD32`, `FMUL32`, `FCOMP32`, and the native unordered branch rule.
It keeps the product on the x87 stack. The existing mutable track-reference view supplies the multiplier.
The threshold retains the original read-only binary32 value of 600. No new math-operand owner receives credit.
The busy submission path rereads the state, rewrites its original public argument, and tail-calls the real queue wrapper.
The wrapper preserves the queue method's complete return register.

`race_result_submission_data.cpp` supplies one exact writable text owner at `00756C68..00756CC3`, with 92 bytes including its terminator.
Fresh full-image disassembly finds its sole direct operand at `00625CD7`.
The original section permits writes. The compiled data unit has one exact 92-byte external data definition.
The limit manager, submission state, packet destination, queue instance, and configuration rows remain genuine storage views.
This batch supplies no replacement storage or inferred aggregate extents for those views.

Evidence stays in `.local/network/race-result-finalize-semantic-v1`.
Fresh LLVM listings cover all ten full spans. Retained Ghidra output supports the source review.
Private Debug and Release fixtures pass with 40 actual objects in the finalizer graph.
They include the real session, grid, ranking, classification, sampler, track lookup, case comparison, and interface getters.
Explicit observation contracts supply model callbacks, context iteration, formatting, transport submission, and selected view services.
A separate four-object fixture composes the real RTS message queue and ring. It writes and reads back the terminated busy report.
Controlled queue observations separately check the raw EAX return without a Boolean conversion.

Tests cover the exact 852-byte packet location, unwritten frame bytes, public argument changes, warning packets, both iterator homes, and the busy tail.
They also cover destination aliases to the original totals argument, unsigned profile bounds, retirement gates, and twelve x87 control combinations.
The emitted audit checks native arithmetic operations and widths, stack cleanup, argument packets, exact data bytes, and unique providers.
Normal Debug and Release finalizer fixtures, real queue fixtures, and emitted audits pass with the current shared libraries.
Run `check.py --normal`, `queue-check.py --normal`, and `audit-normal.py` to repeat these checks.
The normal receipts are `normal-result.json`, `normal-queue-result.json`, and `normal-audit.json`. `inputs.json` records their consumed files.

The native finalizer table and startup binding remain separate integration work.
This batch does not claim that an existing source caller already reaches this new method through a bound native table.
The broad model-render function at `005637E0` also remains unresolved.
Private helper frames and exceptional fault-stack or register states remain outside this proof.
Only reconstructed fixtures run. No original executable or DLL runs, and no original assets leave the workspace.


## Finalizer entries and pit-lane activation

This batch adds ten complete Main functions: 1,018 native bytes and 364 instructions. It adds no data owners.
Networking receives two functions, 134 bytes, and 53 instructions. Core receives one function, 96 bytes, and 37 instructions.
Physics receives seven functions, 788 bytes, and 274 instructions.

The finalizer entry at `00539D60` covers 47 bytes. It checks the completed flag and the signed phase.
For phases below six, it clears the actual grid before it calls the full finalizer.
The update entry at `00539E30` covers 87 bytes. It stores the extended clock sum as a binary64 value.
It checks all 48 pending flags through the activation gate. Phase six can then enter the existing full finalizer.
The gate at `0053A660` covers 96 bytes. It checks the model record, rank, captured state, and pit geometry.
It returns a full EAX value of zero or one. The source saves the captured state across the ordinary C++ rank getter.
This save preserves the original observation without requiring that getter to preserve EDX.

The map functions at `00536210`, `00536280`, and `005362D0` cover 69, 71, and 35 bytes.
They preserve the sentinel, signed selection, 916-byte segment stride, and dynamic dispatch.
The selector receives the address of the original public index word. The virtual tail receives that same word after selection.
The distance remains extended in ST0. It has no source return conversion that can reduce precision.
The existing selector and segment providers supply their actual source definitions.

The wrapper at `00536660` covers 36 bytes. Its pending index and output pointer remain on the stack during entry lookup.
The full geometry function at `00536760` covers 342 bytes. Its original frame contains an 88-byte state copy.
Both branches call the existing track-frame calculator. They use native FPATAN, FCOS, and FSIN operations.
The positive branch stores cosine, sine, and the final bound into the original state, entry, and index argument words.
The negative branch retains those argument words. The two branches keep their different operation and store orders.
The width calculation stores binary32 before it compares the unrounded value. Unordered comparisons keep their native branches.
The rectangle function at `005368C0` covers 157 bytes. It captures both position differences before it writes the optional flag.
That flag describes the longitudinal test. A later width failure can return false while the flag remains one.
The slow-entry gate at `00536960` covers 78 bytes. It compares the extended sum of three squared components with six.
The geometry predicates return AL. The two activation gates return full EAX values. Fresh caller evidence supports these interfaces.

Evidence stays in `.local/network/session-result-entry-pit-semantic-v1`.
Fresh LLVM output covers every full span and every direct return consumer, including the two forwarding wrappers.
Retained Ghidra output supports the control-flow review. Immutable operand bytes and native section permissions are recorded.
No storage credit applies to the two local copies of native read-only bounds.
Private Debug and Release fixtures pass with 49 actual objects per configuration.
They compose the existing finalizer, grid, ranking, result writer, model-record getter, rank getter, map selector, and segment providers.
They also use the actual track-frame calculator. Explicit fixture boundaries supply the lower coordinate calculator and clock query.
Existing formatting, model callbacks, context iteration, and transport observation boundaries remain explicit.
Tests cover 48 flags, twelve x87 control combinations, unordered values, strict boundaries, and both geometry branches.
Assembly callers check the original map argument address, the 88-byte frame location, all copied bytes, and public argument stores.
The emitted audit checks every original byte in nine bodies after it validates each canonical relocation.
The gate adds only the captured-state push and pop. Its local branch distances change by those two bytes.
Private-frame and exceptional fault-stack identity remain outside this proof.

Normal Debug and Release fixtures and emitted audits pass against the current shared libraries.
Run `check.py --normal` and `audit-normal.py --normal` to repeat these checks.
Their receipts are `normal-result.json` and `normal-audit.json`. The seal records consumed source and object hashes in `inputs.json`.

The native 23-slot tables at `006ECBC0` and `006F77B8` remain unowned. Some of their actual providers remain unresolved.
The new direct entry methods therefore do not close the native table or startup binding.
The full model-render function at `005637E0` also remains unresolved.
Only reconstructed fixtures run. No original executable or DLL runs, and no original assets leave the workspace.


## Session-result initialization and rank registration

This batch adds eleven complete Main functions: 1,345 native bytes and 432 instructions. It adds no data owners.
Networking receives five functions, 808 bytes, and 268 instructions. Core receives two functions, 220 bytes, and 64 instructions.
Menus receives three functions, 313 bytes, and 98 instructions. Physics receives one function, four bytes, and two instructions.

The result reset at `00539730` covers 151 bytes. It resets nine result blocks and scans the actual context interface.
Its three outcomes preserve the native flags. Its cursor occupies the original word immediately below the caller's return address.
The clock reset at `005397E0` covers 67 bytes. It preserves the order of all 32-bit stores.
These stores include both binary64 values of two. It reads each captured mode and direction at the native point.
The full reset at `00539AF0` covers 122 bytes. It clears the real grid, 108 notification words, and twelve completion words.
It clears both rank maps, then registers every enabled model through virtual slot `58`.
Its model iterator uses the original return-adjacent word. The registration mode is a full zero word.

The initializer at `00539BC0` covers 408 bytes. It preserves both signed session loops and their fresh count queries.
Its original mutable scratch word holds the current notification block. The source reloads that word at the native points.
The current-row path uses the existing result reset and fill providers. Its early status branch retains the native uncleared block.
Two calls to virtual slot `54` retain a staged word between them.
That word contains the first returned pointer above AL and the selected flag in AL. The second call supplies the fresh row limit.
The later fill call receives all three native words. Grid reset and final notification clearing retain their original order.
The session search at `00539B80` covers 60 bytes. It reads 16-bit session kinds at stride eight and uses signed counts.

The existing rank-map reset at `0053A460` covers 41 bytes. It clears 48 forward entries before it clears 100 reverse entries.
All new callers reuse `StartupModelFields::initialize_0053a460`, including its full EAX return of `0x7F`. This reset receives no new body credit.
The allocator at `0053A490` covers 186 bytes. It captures identity before callbacks and preserves the selected-model sentinel return.
It uses the native signed release condition. It adds no replacement guards or rank limits.
The profile-capacity provider at `00595640` covers 34 bytes. It uses the existing name lookup.
The capacity field is at row offset `0x108`, with row stride `0x120`. Only the native missing index returns zero.
The map getter at `00536170` covers four bytes. It reads the actual value at map offset four.

The default reset at `0041AB20` covers five bytes. It tail-calls the full reset with the original receiver and return address.
The default initializer at `0041AB30` covers 91 bytes. It calls the full initializer, clears rank maps, and registers enabled models.
Its mode word preserves the model pointer above CL. The actual iterator returns that pointer in ECX.
The default allocator at `0041AB90` covers 217 bytes. It captures identity before the status query.
It reads the original public mode word at its later native use. Row matching, fallback capacity, and rank stores retain native order.
Both allocators return full EAX values and remove eight argument bytes.
Readable C++ supplies the initialization and allocation logic. Small entry adapters retain the original scratch locations and staged argument packet.

Evidence stays in `.local/network/session-results-initialize-semantic-v1`.
Fresh LLVM output covers every full span and the full-image caller survey. Retained Ghidra output supports nine new functions.
The two small default entry wrappers have no retained Ghidra exports. Their full fresh LLVM spans are recorded explicitly.
Private Debug and Release fixtures pass with 54 actual objects per configuration.
They compose the existing full finalizer, grid, result writer, ranking, model iterator, model-record getter, and profile lookup.
The new initializers and allocators compose with these actual providers. Controlled context, status, session-query, and phase services expose callback observations.
Formatting, lower track coordinates, clock queries, and transport observations remain explicit fixture boundaries.
Tests check original cursor addresses, raw staged words, fresh query results, selected-model behavior, and both rank maps.
Assembly callers check the original mode address and captured identity across callbacks that change the public words.
The emitted audit checks stack cleanup, entry frames, staged packets, actual iterator residue, and unique canonical providers.
It also checks that the new native functions contain no floating-point instructions.

The previous entry fixture inherited a test allocation of `0x3000` bytes. Its flag tests reached offset `0x290F5`.
That allocation did not cover those test accesses. The previous sealed packet remains unchanged.
This packet uses a `0x30000`-byte allocation and a 23-slot fixture table. The current native store limit is offset `0x29455`.
Both current private configurations rerun the full previous entry and finalizer tests with this corrected allocation.
The receipts record both extents, both limits, and the revalidation result. The earlier fixture does not prove its original allocation was sufficient.
No production correction was required for this fixture defect.

The first normal archive audit found an existing rank-map reset provider that the initial source search missed.
The duplicate definition was removed, and all new callers now use that existing provider.
Private Debug and Release fixtures and emitted audits pass again with 54 actual objects.
Normal Debug and Release fixtures and emitted audits pass against the updated shared libraries.
Both configurations rerun the previous entry and finalizer tests with the corrected allocation.
The archive audit confirms one provider for the reused reset and every new native address.
Run `check.py --normal` and `audit-normal.py --normal` to repeat these checks.
The normal receipts are `normal-result.json` and `normal-audit.json`. The final seal records current source and object hashes in `inputs.json`.
The actual result tables remain unowned. Their startup binding and the full update at `0053B040` remain open.
This shared batch supplies the complete model-render function at `005637E0`. Its remaining lower providers still require integration.
Private helper frames and exceptional fault-stack or register identity remain outside this proof.
Only reconstructed fixtures run. No original executable or DLL runs, and no original assets leave the workspace.

### Result transport update and both native method tables

This batch adds 21 complete native functions with 760 bytes and 228 instructions.
Networking receives 19 functions and 739 bytes. Core receives one function and 18 bytes.
Menus receives one function and three bytes. Two readonly table owners add 184 bytes.
The packet is `.local/network/session-result-tables-update-semantic-v1`.

The full update at `0053B040` covers 554 bytes. It visits all 48 actual model records in native order.
It calls the actual context matcher, context index getter, external queue submitter, and ring operations.
The first pass sends 520-byte result rows. The second pass sends the actual completion packet.
The source preserves the exposed 32-byte frame and the original pending index argument below each five-word submit packet.
Callbacks can change the saved receiver and the current flag address. The source reads these words again at the native points.
The row source remains captured while the notification destination can change.

Both copies retain forward DWORD and byte operations. They do not use an overlap-safe replacement.
The second copy uses the captured packet length. The later submit reads the packet length again after the copy.
A valid overlapping fixture changes that later length from five to `0x533`. The actual queue receives the changed length.
The clock path adds the original binary64 field to the raw extended x87 result, then stores one binary64 result.
The emitted audit checks every native floating-point, copy, frame, call, and branch byte.
Only verified symbol relocation operands can differ.

The packet getter at `00535840` covers six bytes. It returns the genuine `00BDB270` view.
This batch does not claim that view's size, storage owner, initializer, or lifetime.
The core clock query at `005099E0` covers 18 bytes. It calls the actual phase service and reads the current index afterward.
It loads the binary32 value at configuration offset `0x6F`, with row stride eight, into x87 ST0.
Its result remains extended until the actual caller stores it.

The lifecycle entries at `00539B70`, `005397D0`, and `00539DD0` retain their full native spans.
They preserve partial AL results, all nine notification clears, the captured model index, and the two later flag stores.
The grid query at `00539D90` reads its original public argument after the session callback.
The current-grid query at `00539DB0` retains its captured method table across both virtual calls.
The distinct forwarders at `00539E00` and `00539E20` retain the original argument and return address.
The native empty entries at `00539E10` and `0041B3D0` are genuine three-byte `RET 4` bodies. They preserve EAX.
The nine entries from `00539610` through `00539690` retain raw scalar, partial-register, and x87 return contracts.
They use existing canonical providers. These reused providers receive no new body credit.

The default table at `006ECBC0` and concrete table at `006F77B8` each contain 23 pointers and occupy 92 bytes.
Fresh whole-image native operands establish both bases and the next independently referenced tables.
The first table's four alignment bytes are excluded. The second table ends immediately before its next table.
The source supplies one readonly owner for each table, with 46 relocations to 26 distinct actual providers.
It adds no dynamic initializer, writable cell, or replacement table provider.
The native startup constructors remain unresolved. Supplying these tables does not establish the native startup binding.

A private Release probe found that compiler function folding merged the two native forwarder addresses.
The method source now uses scoped `/Gy-` compilation. Both private configurations retain distinct method entries.
The emitted audit requires non-COMDAT method code, exact native function bytes, and all table target identities.
Runtime probes require distinct forwarder and empty-entry addresses in both configurations.

Private Debug and Release fixtures pass with 62 actual reconstructed objects and one explicit fixture storage object.
The tests compose the prior initializers, full finalizer, result writers, ranking, grids, model iteration, and actual queue providers.
Controlled lower services expose status, context, phase, clock, and callback observations. They are not recovered production providers.
The tests retain the corrected `0x30000`-byte session allocation and rerun the previous full entry and finalizer cases.
They check queue failure, coalescing, drain order, captured copy sources, fresh callback destinations, public arguments, and 12 x87 control settings.
The readonly table probes check the loaded memory permissions and all 46 target pointers.

Private and normal Debug and Release fixtures and emitted audits pass.
Both normal configurations use 62 actual reconstructed objects from the final shared builds.
The archive audit confirms current member bytes, unique providers, and distinct non-COMDAT method entries.
Run `check.py --normal`, then `audit-normal.py --normal` to repeat these checks.
The normal receipts are `normal-result.json` and `normal-audit.json`. The source and input seal is `inputs.json`.
The normal audit also checks exact archive member payloads and one canonical definition for every new and table-target native address.
Exceptional fault-stack identity and arbitrary compiler private frames remain outside the proof.
Only reconstructed fixtures run. No original executable runs, and no original assets leave the workspace.

### Native result constructors and snapshot copying

This batch adds 17 complete functions with 2,874 native bytes and 890 instructions.
Networking receives nine functions, 2,795 bytes, and 872 instructions. Core receives two functions, 65 bytes, and twelve instructions.
Menus receives six functions, fourteen bytes, and six instructions. One readonly base table adds 88 bytes.
Evidence stays in `.local/network/session-result-native-construction-v1`.

The startup entry at `00414E30` covers five bytes. It jumps to the full 60-byte initializer at `00414E40`.
The initializer uses the existing `startup_model_0076f620` view. It installs the base table and clears the native mode byte.
It calls the actual grid initializer, then installs the existing default result table at `006ECBC0`.
The source preserves the actual model-relative pointers and the original argument order.
The global model storage remains an unresolved view. This batch does not supply an inferred array extent.
The native CRT invocation of this startup entry remains a separate open dependency.

The grid initializer at `005433C0` covers 65 bytes. It stores the three actual backing pointers, capacity, row count, and signed division count.
Its original public argument words remain available during those stores. A valid stack alias changes a later argument read.
The fixture checks this case with an assembly caller. The source retains the full native load and store order.
Negative and zero row counts retain zero division count. Positive counts use the native signed division sequence.
The function returns its receiver in EAX and removes twenty argument bytes.

The concrete constructor at `005BF660` covers 242 bytes. It retains the existing persistent-object table and result subobject setup.
It installs the concrete result table at offset eight after the real grid initializer returns.
It initializes both 48-element value groups, the twelve-element group, and all 26 named interfaces in native order.
It preserves the intermediate table stores before each final interface table store.
The eight unrelated interface table addresses remain genuine unresolved views. Their fixture markers are not production table owners.
The constructor calls the complete snapshot operation and returns the original object address.

The snapshot operation at `005BF760` covers 670 bytes. It preserves the native aligned frame, saved receiver, and captured interface pointers.
It uses the actual model, session, race, and named-interface getters. The simulation getter remains an explicit controlled fixture boundary.
The operation copies model metadata, the full grid region, both rank maps, notification state, and completion state.
It copies session state and all 44 blocks of 513 DWORDs. It then copies simulation, race, and all 26 named interfaces.
Each provider is called at its native point. The source does not replace these calls with a combined snapshot model.

Five complete interface copy providers close the direct copy chain.
They are `005C14C0` with 526 bytes, `005C16D0` with 738 bytes, `005C19C0` with 209 bytes,
`005C1AA0` with 281 bytes, and `005C1BC0` with 63 bytes.
The providers retain every byte, word, DWORD, and forward block copy. Embedded table words remain unchanged where the native code skips them.
Valid overlapping source and destination regions retain native propagation. No overlap-safe replacement is used.
The source preserves native registers, argument removal, and return values through fixed ABI bodies.

The base table at `006ECC20` contains 22 slots and occupies 88 bytes. The next independently referenced table starts at `006ECC78`.
The last eleven slots reference the existing canonical pure-call provider. Its source receives no new body credit.
The remaining slots use actual reset, initialization, lifecycle, and empty methods.
The new one-byte empty phase entry at `00539830` and six menu empty entries retain their full native return instructions.
The six menu entries are `0041B370`, `0041B380`, `0041B390`, `0041B3A0`, `0041B3B0`, and `0041B3C0`.
These are genuine native empty methods. They preserve all registers and perform the original argument removal.
Scoped `/Gy-` compilation preserves their distinct physical addresses. Native one-byte returns use an explicit `C3` byte.
The table has one readonly source owner, 22 actual relocations, and twelve distinct canonical providers.

Fresh LLVM evidence covers every complete native span and the full-image table references.
Retained Ghidra files are recorded where present. Missing retained exports are recorded explicitly.
The source and baseline archive searches find no previous definitions for the 17 new addresses.
The emitted audit compares every native byte, with only individually proven symbol relocation operands excluded.
It checks the table's exact payload, readonly section, relocation order, and distinct non-COMDAT empty entries.

Private Debug and Release fixtures pass with 68 actual reconstructed objects and one explicit fixture storage object.
They retain the previous full result, finalizer, initialization, update, matching, and queue composition.
New tests cover self-copy and separate snapshot sources, valid overlap in both directions, public grid argument aliases, and signed row counts.
They check constructor table stores, all fixed iteration counts, untouched table words, and the complete large copy regions.
The snapshot test allocation is `0x50000` bytes. The highest native byte in these paths is offset `0x484DB`.
This fixture allocation does not establish a production storage owner or its extent.
The simulation getter, pure-call service, existing persistent-object table, and eight unrelated table views are explicit controlled fixture boundaries.
The production audit checks their actual canonical definitions where source already exists. Unrecovered table storage stays unresolved.

Normal Debug and Release fixtures and emitted audits pass against the final shared builds.
Both configurations compose 68 actual reconstructed objects and one explicit fixture storage object.
The audit also checks three selected canonical provider members against their current archive payloads.
All 17 native spans match, with only individually proven relocation operands excluded.
The readonly table has the exact 22 relocations and distinct native empty-method addresses.
Run `check.py --normal`, then `audit-normal.py --normal` to repeat these checks.
The normal receipts are `normal-result.json` and `normal-audit.json`. The final input seal is `inputs.json`.
The normal audit checks all current archive members and unique canonical providers.
Unrelated interface table ownership, global model storage, and the native CRT invocation remain open.
Exceptional fault-stack identity outside the reproduced native bodies remains outside this proof.
Only reconstructed fixtures run. No original executable runs, and no original assets leave the workspace.

### Startup storage and persistent snapshot serialization

This batch adds ten complete functions with 393 native bytes and 135 instructions.
Core receives five functions, 177 bytes, and 61 instructions. Networking receives five functions, 216 bytes, and 74 instructions.
Four owners add 184,240 payload bytes. The packet is `.local/network/session-result-storage-archive-v1`.

The existing startup model view at `0076F620` now has one exact 169,046-byte owner, or `0x29456` bytes.
The native serializer transfers this complete model block. The existing snapshot copy ends at model offset `0x29455`.
The next independently initialized named array starts at `00798A78`. Two original alignment bytes are excluded from model ownership.
The named array has 26 elements at stride `0x247`. Its exact payload is `0x3B36` bytes, or 15,158 bytes.
The native startup publisher compares its loop cursor against the explicit one-past-end address `0079C5AE`.
The next independently referenced pointer pair starts at `0079C5B0`. Its preceding two alignment bytes are excluded from named-array ownership.

Both owners occupy the zero-filled virtual part of the original writable data section. They have no physical file payload bytes.
The reconstructed BSS section retains both canonical symbols and their original relative placement.
It contains 184,204 owner bytes and four alignment bytes. Existing source uses the same typed symbols.
The canonical declarations now state the exact array bounds. No separate field cells or replacement storage aliases are added.
The full source scan and archive audit check for overlapping owners and duplicate canonical symbols.
The actual startup publisher's references now bind these two storage owners.

The native named startup entry at `00414F40` covers five bytes. It jumps to the full 42-byte initializer at `00414F50`.
The initializer installs the named and embedded-value tables for all 26 elements at the native offsets.
Those two unrelated method tables remain unresolved views. This storage recovery does not claim their ownership.
The model and named arrays begin as loader zeros. Their native startup functions establish the later object state.
The native CRT invocation of these functions remains open.

The full serializer at `005BFCA0` covers 166 bytes. It captures the original archive argument before the first transfer.
It transfers these five raw segments in native order:

| Object offset | Bytes |
| --- | --- |
| `0x8` | `0x29456` |
| `0x2945E` | `0x16538` |
| `0x3F996` | `0x10C0` |
| `0x40A56` | `0x3F50` |
| `0x449A6` | `0x3B36` |

Each transfer uses the full EAX status. A nonzero result succeeds even when AL is zero.
The first zero result stops the transfer chain. Failure releases the original persistent object through the actual RTS provider.
The later background-service setter receives null on failure and the original object on success.
That object word remains pending on the original stack through service acquisition. The setter reads that word at its native point.
The original archive word can change during a callback. Later transfers still use the captured archive pointer.
Raw segment transfers retain embedded pointer and table words. No replacement pointer conversion is added.
Compatibility of pointer-bearing files between the original and rebuilt images remains unproved.

The full background-service constructor at `0059B690` covers 62 bytes. It initializes the native fields and two list sentinels.
It preserves the bytes that the original constructor leaves untouched.
The acquire function at `0059B7A0` covers 58 bytes. It uses the existing typed `00DACEB0` slot and the canonical allocator.
The allocator receives the original return-adjacent output word. A cached service bypasses allocation.
Allocation failure and a successful status with a null output retain the native zero result.
The ten-byte setter at `0059BD50` stores the pending object at service offset `0x37` and removes four argument bytes.
The `00DACEB0` slot remains an unresolved storage view. This batch adds no guessed owner for that slot.

The six-byte jump entries at `005CFF12` and `005CFF5A` use the existing RTS import cells.
Fresh native import evidence identifies the original cells at `006E9500` and `006E970C`.
They bind the actual RTS release and byte-transfer providers. No new import cell or replacement API is added.
The six-byte class-name getter at `005C1490` returns the actual 24-byte name at `00752FF4`.
That name has a writable owner, as in the original data section. Its exact content is `SVRaceControlDescriptor` plus its terminating zero.
The next independently referenced class name starts immediately at `0075300C`.
The full scalar-delete entry at `005C14A0` covers 32 bytes. It reads the native low flag byte, restores the persistent-object table, and optionally frees memory.
It returns the captured receiver and removes four argument bytes.

The snapshot method table at `006F7690` now has one readonly 12-byte owner.
Its three slots contain the actual serializer, class-name getter, and scalar-delete entry.
Four original alignment bytes before the next table at `006F76A0` are excluded.
The constructor from the previous batch now binds this actual table owner.
Seven unrelated interface tables still require ownership and provider recovery.

Fresh LLVM evidence covers every full native span, import slot, and owner reference.
Retained Ghidra files are recorded where available. Missing retained files are recorded explicitly.
The full-span audit retains both native four-byte ESP-relative instructions in service acquisition.
It compares every instruction byte, with only individually proven symbol relocation operands excluded.
The owner audit checks loader zeros, permissions, exact extents, alignment, table relocations, and typed alias uniqueness.

Private Debug and Release fixtures pass with 79 actual reconstructed objects and one explicit fixture storage object.
They compose the actual RTS transfer, release, both import-binding objects, and existing persistent-object table.
The tests retain all previous result and constructor suites. They use the exact startup model extent for the real storage owner.
Tests cover both transfer directions, every segment failure, full EAX status values with zero AL, and reference counts zero, one, and two.
They check the original archive argument, pending object rewrite, fresh service slot, allocator output address, and changed transfer mode.
They also check scalar-delete flag widths, writable name bytes, readonly table pointers, array adjacency, and all 26 startup elements.
Lower file and allocation services remain explicit controlled fixture boundaries. Unused import services assert if called.
The existing pure-call service and seven unrelated table markers remain controlled fixture boundaries.
These fixture boundaries receive no recovered-function or owner credit.

Normal Debug and Release fixtures and audits pass against the final shared archives. Each fixture uses 79 actual objects and one explicit storage object.
The audit checks 82 current object payloads per configuration, including three additional canonical provider members.
Reused allocation interfaces are checked by their exact symbol names. Existing interfaces with the same native address receive no new credit.
The normal receipts are `normal-result.json` and `normal-audit.json`. The final input seal is `inputs.json`.
The normal audit checks current archive payloads, canonical definitions, import-cell targets, and actual startup publication references.
Native CRT invocation, seven interface tables, the background-service slot, and cross-image raw-pointer file compatibility remain open.
Only reconstructed fixtures run. No original executable runs, and no original assets leave the workspace.


### Background service tree cleanup

This batch closes the missing tree cleanup behind the existing background-service release function.
All seven functions belong to core. Networking receives no function or owner credit.

| Native entry | Complete bytes | Behavior |
| --- | ---: | --- |
| `0059B6D0` | 199 | Clear both service trees, in native order |
| `0059D450` | 41 | Register the first pool callback and return its address |
| `0059D480` | 41 | Register the second pool callback and return its address |
| `0059D4B0` | 1 | Return from the second native callback |
| `0059D4C0` | 1 | Return from the first native callback |
| `0059D4D0` | 139 | Destroy the first tree in postorder |
| `0059D560` | 139 | Destroy the second tree in postorder |

Fresh LLVM evidence covers 561 native bytes and 196 instructions. Retained Ghidra files are pinned when present.
The two callback entries are actual one-byte native returns. They are separate functions, with separate physical offsets.
The readable C++ retains the right-child read before the left-child clear, and the count read after memory release.
It captures each incoming node before callbacks can change the public argument word.
The second recursion restores the captured counter receiver. The first recursion uses the same incoming counter.
The service reads its next tree after the previous tree is freed.
Guard reads remain fresh after registration callbacks. The native second registration remains possible when a callback clears the guard.

The independent guard cells at `00FA9BD5` and `00FA9BD6` have two one-byte owners.
Both cells start at zero in the writable loader image. Their source storage preserves native byte adjacency.
The full native instruction scan finds eight absolute references per cell. Every reference uses one byte.
No neighboring pool bytes receive owner credit. The only direct references to `00FA9BA0` and `00FA9BC0` return those addresses.
Nearby generic constructors accept arbitrary receivers. They do not prove either global pool extent.

The private packet is `.local/network/background-state-tree-lifecycle-v1`.
Private Debug and Release fixtures pass with 84 actual reconstructed objects and one explicit fixture storage object.
They retain the prior result suites and the corrected `0x30000` session allocation.
They compose the actual acquire, snapshot transfer, RTS release, service release, tree cleanup, exit registration, and core free wrapper.
Tests change the original public node word during the first child release. The captured node remains correct.
They change right children, the second tree root, counters, and the background-service slot during callbacks.
Tests cover both snapshot outcomes, guard rechecks, registration failure, unsigned count wrap, and callback identity.
The lower RTS memory service, CRT locks, and CRT allocation services remain explicit controlled fixture boundaries.
The existing result-fixture boundaries remain controlled and receive no new recovery credit.

Native private-frame, saved-register, and fault-state identity remain unproved.
Native CRT invocation remains open. Registration through the actual exit-array provider does not close that invocation.
The background-service slot, both returned pool extents, and unrelated interface tables remain unowned views.
The previous raw-pointer snapshot cross-image compatibility limit remains unchanged.
Normal Debug and Release fixtures and audits pass against the final shared archives.
Each fixture uses 84 actual objects and one explicit fixture storage object.
The audit verifies 84 current archive-member payloads per configuration, the seven unique providers, and both guard owners.
Both configurations retain the public-node capture, callback guard rechecks, and actual registration and snapshot-release composition.
Private and normal emitted disassembly use separate filenames in the packet.
The final receipts are `normal-result.json`, `normal-audit.json`, and `inputs.json`.
Only reconstructed fixtures run. No original executable runs, and no original assets leave the workspace.


### Serial and loopback record storage

This batch supplies three actual networking storage owners. It adds no recovered functions.
The serial and loopback providers already exist. Their canonical names now bind the previously unresolved record data.

| Native address | Payload bytes | Native extent evidence |
| --- | ---: | --- |
| `00F575E8` | 11,060 | Four serial records, each `ACD` bytes |
| `00F5BC00` | 1,587 | Client record through the independent flag at offset `632` |
| `00F5C288` | 1,587 | Server record through the independent flag at offset `632` |

All three owners start at zero in the original writable loader image.
Serial startup `005CA800` and acquisition `005CBB40` use the same four-record count and `ACD` stride.
The last header DWORD starts at offset `AC9`. Its four-byte access ends exactly at the record boundary.
The full serial array ends at `00F5A11C`. That next DWORD is a separately referenced floating-point field, with no credit here.
The client loopback record ends at `00F5C233`. One excluded alignment byte precedes the existing socket object at `00F5C234`.
The server record ends at `00F5C8BB`. One excluded alignment byte precedes the separately initialized object at `00F5C8BC`.
These excluded fields and bytes are not new storage owners.

Fresh LLVM evidence records the complete native spans of ten existing providers. Those providers receive zero additional function credit.
A full native instruction scan records 103 references to these records and their immediate neighbors.
The source scan checks canonical address names and raw address literals throughout the source tree.
Each record has one typed owner. Existing accessors and constructors keep their canonical interfaces.
The compiled owner object has exactly three external data definitions, with zero-filled writable storage and no runtime initializer.

The packet is `.local/network/transport-record-storage-v1`.
Private Debug and Release fixtures pass 47 groups with 18 actual reconstructed objects.
They distinguish loader zeros from later startup resets, which clear only the native active bytes.
The tests exercise all four serial slots, exhaustion, constructor failure, public output-word replacement, and fresh descriptor reads.
They create both serial header variants in the final slot and access the last record DWORD.
Serial frame forwarding uses explicit controlled device and byte-I/O boundaries.
Local event creation and closure use the operating system. No serial device is opened.
The unowned serial name cache and identity fixture data receive no production owner credit.

Loopback tests compose the actual configuration, construction, dispatch, buffer, send, receive, and context-handshake providers.
They transfer both directions, including the largest configured packet sizes, and exercise the final handshake byte.
A controlled state callback changes the peer descriptor. The test checks captured payload addresses and the later descriptor and count reads.
The tests add no clamp to the native unbounded copy. Each test supplies sufficient buffer capacity.
No new hardware serial integration or private-frame identity claim is made.
TAPI device-storage capacity and the serial name-cache extent remain unproved.

Normal Debug and Release checks pass after both shared builds finish.
Each configuration passes 47 groups with 18 actual reconstructed objects.
The receipts are `normal-result.json`, `normal-audit.json`, and the final `inputs.json` seal.
The normal audit checks canonical owner uniqueness, reused provider definitions, selected iterator provenance, and current archive-member payloads.
Only reconstructed fixtures run. No original executable runs, and no original assets leave the workspace.

Transport component import bindings

The packet is `.local/network/transport-component-link-v1`.
The real component link includes 167 complete transport objects and two existing Winsock import thunks.
The audit checks each transport object's exact archive payload and records the unresolved COFF relocation sites.
COFF is the object-file format used by this build.

The native thunk at `006C3788` jumps through `006E9418` to WSOCK32 ordinal 21, `setsockopt`.
The native thunk at `006C37B2` jumps through `006E9454` to WSOCK32 ordinal 17, `recvfrom`.
Two linker aliases now bind their existing import declarations to the SDK import symbols.
The SDK is the Windows development kit.
Each thunk keeps its complete six-byte jump and native argument interface.
This change adds two import bindings, zero functions, zero storage owners, and zero new import cells.

Private Debug and Release fixtures pass with the actual reconstructed thunks and the SDK library.
The emitted imports select the same WSOCK32 DLL and ordinals as the original binary.
The fixtures call both functions with an invalid socket before Winsock startup.
Both functions return the native error result and startup error code. No socket or device is opened.

The full component link still fails in both configurations, with 862 unresolved symbols from inherited component dependencies.
Its direct transport frontier contains four storage views: the serial name cache, TAPI device records, and two message string views.
The actual link resolves the other direct SDK references and the existing canonical RTS profile aliases.
The audit records the remaining failures; it does not report a successful component link.

The serial cache's nearest separate field defines a 32-byte envelope. It does not prove the cache allocation extent.
TAPI enumeration uses a dynamic device count and does not enforce eight records.
The next separate field therefore does not prove an eight-record allocation.
The two message string addresses also retain their existing unresolved owner status.
No new array, capacity guard, or substitute implementation is added for these views.

Normal Debug and Release Winsock checks pass against the final shared builds.
The component audit checks all 169 current archive members in each configuration.
Both component links retain four direct storage gaps and 862 unresolved symbols from inherited dependencies.
Each link returns the expected failure code, 1120. No component executable runs.
The normal receipts are `normal-winsock-result.json` and `normal-qualification.json`.

Inherited transport import bindings

The packet is `.local/network/transport-inherited-frontier-v1`.
The audit classifies all 862 unresolved symbols from the prior 169-object component link.
It finds no address-qualified missing symbol with an existing definition at the same address.
The audit treats equal addresses in RTS and renderer DLLs as separate functions.

Twenty new import cells bind original RTS imports to existing reconstructed RTS providers.
The proof records each original Main import address, RTS export, public argument count, and result width.
All entries use the native cdecl interface. Each caller removes its argument words.
The cells add no wrapper instructions or argument copies. They retain each provider's existing frame and behavior limits.
The `fileExists` interface consumes AL. The other scalar and pointer results retain their full native return width.
These cells add 80 glue bytes, zero native storage owners, and zero recovered functions.

Both private configurations pass the cell, relocation, unique-provider, and archive-payload audits.
The repeated component link also selects the existing Windows SDK libraries `dsound.lib` and `version.lib`.
This removes four SDK references omitted by the prior standalone link command.
The twenty RTS imports also resolve. Their real providers expose twelve additional data dependencies.
The private links therefore retain 850 unresolved symbols and return the expected failure code, 1120.
Their provider payloads remain in immutable baseline archives.
Current source pins establish entry identity and argument interfaces. They do not claim that historical payloads compile from later corrected source.
The audit records every remaining symbol and its actual linker error consumers.
The four direct storage views remain unresolved. Their capacity and owner extents remain unproved.

Normal Debug and Release checks pass against both final shared archives.
Each audit checks 169 transport members, the new binding member, and all twenty canonical provider definitions and payloads.
The new diagnostic provider at `006C75A5` resolves one more inherited function reference in both configurations.
Each normal link therefore retains 849 unresolved symbols: 117 native functions, 686 data symbols, 28 RTS imports, and 18 other DLL imports.
The normal receipts are `normal-result.json`, `normal-qualification.json`, and `normal-audit.json`.
These checks do not run a component executable or open a network device.

RTS device wrapper integration

The packet is `.local/network/transport-pdevice-v1`.
The source adds nine complete RTS functions, 390 native bytes, and 150 native instructions.
All nine functions belong to networking. The change adds no native storage owner.
Five import cells add 20 glue bytes. They bind the original Main imports to the new RTS entries.

The PDevice functions are `1000CF60` (52 bytes), `1000CFA0` (25), `1000CFC0` (13), `1000CFD0` (94), and `1000D030` (47).
Their required WDevice functions are `10014C00` (14 bytes), `10014C10` (67), and `10014C60` (50).
The required WHandle close function is `10014E00` (28 bytes).
The existing WHandle constructor, assignment, getter, validity check, empty destructor, and invalidation functions remain canonical providers.
The Main task-clock wrappers at `006C38CC`, `006C38D2`, `006C38D8`, `006C38DE`, and `006C38E4` reuse their existing source.

Seven frame bridges retain 348 original instruction bytes after relocation normalization in both private configurations.
They retain the constructor's output at entry stack pointer minus four, the destructor's release argument, and the original open flags word.
The open method copies bytes through the terminating zero into its original 264-byte stack buffer.
It retains the native unbounded copy. It does not add a length guard.
The inner open method replaces its original flags argument with the returned handle before the canonical assignment call.
The control method reads the handle after it writes all seven pending argument words.
The PDevice close and control results replace AL only. Their upper EAX bits remain intact.
The open failure path calls `DeleteFileA` only when `GetLastError` returns 50.

The two remaining functions use readable C++ for construction and handle closure.
Close captures the API result, then reads the current invalid sentinel before it stores the invalid handle.
The destructor releases its captured implementation without an implicit close or an outer-pointer clear.
The fixture controls the release function and checks its original argument address.
The actual release provider remains the canonical RTS definition in the component link.

Both private configurations pass 42 fixture groups with six actual reconstructed provider objects.
The fixtures compose the corrected allocator and existing handle helpers.
Controlled callbacks replace the five Windows device APIs, allocator dispatcher, and release boundary.
No device, socket, or original executable runs.
These checks do not establish operating-system device behavior or arbitrary fault-time register and private-frame identity.

The complete 169-object transport link removes all five PDevice references in both private configurations.
It adds no new unresolved symbol and retains 844 unresolved symbols, with the expected linker result 1120.
Immutable baseline objects and archives retain this private proof.
The four direct capacity views remain unresolved. The component still does not link successfully.
Normal Debug and Release fixtures and audits pass against both final shared archives.
Each configuration passes 42 groups and checks all seven exact frame bridges, five import cells, and current canonical archive providers.
The normal component link closes the five PDevice imports and the background update function at `0059B650`.
That update exposes eleven real dependencies: five factory, copy, and comparison functions, plus six background storage views.
The normal frontier therefore changes from 849 to 854 unresolved symbols in both configurations.
This differs from the immutable private baseline, which retains 844 unresolved symbols.
Both normal links return the expected failure code, 1120. No component executable runs.
The receipts are `normal-result.json`, `normal-audit.json`, and `normal-component.json`.
The four direct capacity views remain unresolved.

PIFF reader integration behind the transport component

The packet is `.local/network/transport-piff-read-v1`.
Six complete RTS providers add 751 native code bytes and 288 instructions.
They belong to physics, with the existing PIFF writer and archive providers.
Networking adds five import cells and 20 glue bytes. The change adds no storage owner.

The functions are `1000D4C0` (peek, 100 bytes), `1000D530` (header, 75), `1000D630` (container, 282), and `1000D750` (dispatch, 162).
The required scalar reader is `10006780` (27 bytes).
The required current-position seek entry is `10006800` (105 code bytes in two ranges).
The seek ranges contain 39 and 66 code bytes. Nine interior padding bytes are excluded from the function count.
The retained decompiler incorrectly gives the dispatch helper a void return type.
The native helper returns the complete callback, recursive-parser, or seek result in EAX.

The complete parser retains its original public words, four saved-register words, and 16-byte local area.
It replaces the public file argument with the remaining container size.
It replaces the public table-count argument with the current child size after it captures the original table count.
The header reader captures its file receiver and reads later output-pointer words after each preceding read.
The dispatch helper searches for an exact identifier, then the default identifier zero.
A null callback invokes the actual recursive parser. An absent entry invokes the actual current-position seek provider.
The parser retains the native seek distance and subsequent position check. It does not add an extra header skip.
Native arithmetic and comparisons retain their original signed, wrapping, alignment, and full-result behavior.

Both private configurations pass 105 groups with nine actual origin objects.
The fixtures compose all six new functions and the existing scalar, exact-read, position, and seek providers.
Selected canonical function ranges retain their generated bytes and relocations from the recorded original object.
Controlled virtual file methods and the dispatcher supply in-memory data and status values.
The checks cover recursive containers, default callbacks, partial failures, original public-word aliases, callback argument words, and raw EAX results.
The full native instruction and control-flow audit checks all 288 operations and their actual provider operands in both configurations.

Five cells bind the original Main PIFF, signed-scalar-read, and current-seek imports to these real RTS entries.
The private 169-object transport link closes those five references and adds no unresolved symbol.
Its frontier changes from 854 to 849 unresolved symbols in both configurations. The expected linker result remains 1120.
Immutable baseline objects and archives preserve this private result.
The four direct capacity views remain unresolved. The component does not link successfully.
Normal Debug and Release fixtures pass 105 groups against the final shared archives.
The emitted audit checks all six complete functions, 288 operations, five cells, and nine current archive provider members per configuration.
The normal component link closes the five PIFF imports and four background factory, copy, and comparison references.
It adds no unresolved symbol. The normal frontier changes from 854 to 845 symbols in both configurations.
The immutable private baseline retains 849 symbols. The normal links still return 1120 and do not produce a qualified component executable.
The normal receipts are `normal-result.json`, `normal-audit.json`, and `normal-component.json`.
The normal audit includes compiler debug labels when it reads emitted instructions. It does not stop at their display separators.

The checks do not run original images or use a file, device, or network service.
Lower virtual file behavior and dispatcher scheduling remain controlled fixture boundaries.
Existing canonical provider limits remain in effect. This packet does not qualify their private frames or complete filesystem behavior.

Directory enumeration and finder storage

The packet is `.local/network/transport-directory-enumeration-v1`.
The two complete RTS entrypoints are `10005F70` and `10006060`, with 105 and 101 code bytes.
They add 206 native code bytes and 57 instructions to physics.
Each function has two code ranges. Nine interior padding bytes per function add no code credit.
Two original Main imports bind to these providers through two cells, with eight glue bytes and zero networking bodies.

Both entries require the direct or dispatch predicate to return exactly one in AL.
The direct branch transfers the original public argument words to the existing directory provider.
The dispatch branch publishes those words, an uninitialized result word, and five operation words at their original addresses.
The first-entry operation is 11. The next-entry operation is 13.
Both entries retain the complete EAX result. Predicate failure invokes the existing unavailable callback and returns zero.

The new finder owner covers exactly `1003BD78..1003BD80`, with eight loader-zero bytes.
The complete existing constructor and destructor use two pointer fields at offsets zero and four.
Their pointees have separate native allocations. They are not part of this static owner.
The native global initializer and finalizer use `1003BD78` as their receiver.
The separate open-file pool starts at `1003BD80`. Its storage extent remains unproved.
The audit records all ten text references and ten PE relocation references to the finder window.
The current baseline scan checks 2,179 archive objects and 2,015 address-qualified data definitions per configuration, with no owner overlap.
The mode word at `1003BDE8` already has a canonical definition. It adds no owner credit.
The four attribute constant views remain unowned. The fixture supplies their native values as explicit test data.

Private Debug and Release fixtures pass 31 groups with eight actual provider origins.
The fixtures compose the real startup, finder construction, first and next enumeration, filtering, handle, close, and destruction functions.
They check dot entries, hidden and system entries, offline entries, ordinary files, successive directories, mode guards, and late public arguments.
The dispatch checks retain the original result and operation pointers and full scalar status values.
Controlled Win32, allocation, release, string-helper, and exit-registration services remain explicit boundaries.
No filesystem, network device, or original image runs.
The native and emitted audit checks both complete functions, all 57 operations, both import cells, and the exact eight-byte compiled owner.

The complete private transport link closes the two imports and the finder-storage reference.
It adds no unresolved symbol. Its frontier changes from 845 to 842 symbols in both configurations, with linker result 1120.
The component does not link successfully. The four direct capacity views remain unresolved.
Immutable baseline archives and component origins preserve the private result.
Normal Debug and Release fixtures and audits pass against both final shared archives.
Each configuration passes 31 groups and checks eight actual archive provider members, both complete entrypoints, both import cells, and the eight-byte owner.
The owner scan checks 2,198 archive objects and finds exactly the intended new finder definition, with no other overlap.
The normal transport link closes five references: both directory imports, the finder owner, the car factory, and the timestamp import.
The car factory exposes the genuine borrowed table view at `006F3DC4`. Its storage extent remains unproved.
The normal frontier therefore changes from 845 to 841 unresolved symbols in both configurations.
The immutable private baseline retains 842 symbols. Both normal links return the expected failure code, 1120.
The receipts are `normal-result.json`, `normal-audit.json`, `normal-owner-overlap.json`, and `normal-component.json`.
No component executable runs.

The storage proof separates loader-zero bytes from the state after native construction.
The registration fixture checks the real registration caller with a controlled lower service. It does not qualify complete native CRT invocation.
Existing canonical provider and private-frame limits remain in effect.


## Session input token service

RTS `100145E0` now supplies the actual token service used by Main `005CFF54` and session-input parser `005AF890`.
The new function has 101 bytes and 49 instructions. One true import binding adds four glue bytes. There are no new native data owners.
The function belongs to physics. Networking receives no new function credit.

The shared tokenizer `10017B04` also required a correction to its existing 164-byte body. This correction receives no new function credit.
It now captures delimiters before the thread getter, replaces the original public delimiter word with the thread pointer, and reads text afterward.
Both entry points preserve the native public words, bitmap, saved registers, and pending arguments.

Private Debug and Release fixtures pass 39 groups with six actual provider origins. Win32 thread services remain controlled fixture boundaries.
The native audit checks both complete bodies: 265 bytes and 127 instructions. Two register TEST encodings have equivalent operand order.
The 169-object private transport frontier changes from 841 to 840 unresolved names. Only the real token import disappears.
Four direct capacity views remain unproved. The full session-input parser is not executed by this fixture.
Evidence and immutable prior providers are in `.local/network/transport-session-token-v1`.


Final normal Debug and Release checks pass: 39 groups with six current archive provider origins in each configuration.
The full native payload and import binding audit also passes against both current archives.
The normal 169-object frontier changes from 841 to 854 unresolved names. The token import and actual embedded-car table are now bound.
The table brings in nine genuine packet-query dependencies and six storage views. Five views belong to that new car graph.
The sixth is the existing protected-double mode view, reached through a complete canonical helper object.
These 15 dependencies remain explicit. The expected component link status is 1120; the component does not link yet.
The immutable private frontier of 840 remains a historical check against the earlier archive. It does not describe the expanded normal graph.


## Open-file registry startup and storage

The actual open-file registry now has its complete six-function startup chain: RTS `10005250`, `10005260`, `10005270`, `10005280`, `10007920`, and `10007930`.
These functions add 55 native bytes and 17 instructions under the existing networking provider home.
The canonical physics CRT declaration names the same entry at `10005250`; it adds no extra function or glue cell.
The original initializer table at `1002B000` contains this entry. Full process CRT invocation remains a separate requirement.

One exact 100-byte owner at `1003BD80` contains 20 packed five-byte records. The constructor clears every flag and pointer.
The native clear loop, complete registry methods, eight original text references, and eight HIGHLOW references establish these bounds.
The independently referenced started byte at `1003BDE4` remains outside this owner and is still unowned.
Conservative scans of 2,208 baseline objects in each configuration find no overlapping owner.

Private Debug and Release checks pass 54 groups with seven actual provider origins. They compose the real registry and RTS exit-registration chain.
Lower CRT heap, lock, and formatter services remain controlled fixture boundaries. The recovered destructor is the callback actually registered and invoked.
Whole-object linking changes the immutable 169-object transport frontier from 854 to 852 unresolved names, with no new unresolved names.
Only the pool owner and initializer disappear. The component still does not link; four direct capacity views remain unproved.
Evidence and immutable baselines are in `.local/network/transport-file-pool-startup-v1`.


Final normal Debug and Release checks pass: 54 groups with seven actual provider origins in each configuration.
The audit confirms all six native bodies, the 100-byte owner, and eight current archive members, including the canonical CRT table object.
Owner scans cover 2,217 objects and 2,044 address-qualified data definitions per configuration. They find only the intended 100-byte owner.
The combined normal transport frontier changes from 854 to 850 unresolved names: 13 disappear and nine appear.
The pool owner and initializer disappear with nine newly recovered car queries and two real constants from the concurrent core batch.
Eight writable car-query input views and the protected-double configuration view become explicit dependencies. They receive no owner credit here.
The immutable private frontier remains 852 against the earlier archive. It does not describe this expanded normal graph.
Expected component linker status remains 1120. Full component linkage and process CRT invocation remain incomplete.


## Scalar file readers and name dispatch

Four real RTS providers now supply `fileReadFloat` at `10006720`, `fileReadUint8` at `100067A0`, `fileReadUint16` at `100067C0`, and `fileName` at `10006A60`.
They add 90 native bytes and 39 instructions under physics. Four genuine Main import cells add 16 glue bytes under networking.
There are no new native data owners. Float reads copy opaque bytes without floating-point conversion.

Existing `10006680` and `10005AB0` also required corrections to their original public and pending argument words.
Their 131 complete code bytes receive no new function credit. The exact-read dispatcher now publishes its original homes and 24-byte scratch packet.
The direct provider now preserves the actual virtual call's output and count words.

Private Debug and Release checks pass 174 groups with nine actual provider origins. They use the real buffered reader, prepare, name, operation case 23, and BFF-header providers.
Callback-service controls test dispatch addresses and status values. Preloaded buffers avoid file and device operations; unrelated paths abort if entered.
The native audit checks all six complete control-flow graphs and 76 instructions. The fixture vtable's two used slots name the original table's actual providers.
This fixture does not execute the complete 13-slot table or qualify deeper refill frames.
The immutable 169-object transport frontier changes from 850 to 846 unresolved names, with only these four real imports removed.
Linker status remains 1120. Evidence and immutable earlier providers are in `.local/network/transport-file-scalar-read-v1`.


Final normal Debug and Release checks pass: 174 groups with nine actual provider origins in each configuration.
The emitted audit checks all six complete native control-flow graphs, 76 instructions, four real import cells, and nine current archive members.
The normal 169-object transport frontier also changes from 850 to 846 unresolved names. Exactly the four scalar-read and name imports disappear.
No new unresolved names appear. Expected linker status remains 1120, so the transport component still does not link.
The normal checks retain the controlled callback-service and preloaded-buffer limits. Refill paths and the complete virtual table remain outside this fixture.
No original executable runs, and no production source changes occur during this final verification.

## Connected file-refill frame correction

The scalar-read composition now reaches the complete buffered refill and native stream-read chain.
Five existing RTS functions were corrected. This change adds no recovered bodies, data owners, or import cells.

| RTS address | Complete bytes | Instructions | Existing function |
|---|---:|---:|---|
| `10007660` | 336 | 104 | Buffered exact read |
| `100078A0` | 128 | 35 | Refill preparation |
| `10007110` | 107 | 40 | Raw stream read |
| `1001748D` | 47 | 18 | Locked stream-read entry |
| `100174BC` | 232 | 92 | Stream-read body |

The complete total is 850 native bytes and 289 instructions. All five bodies belong to physics.
The private packet is `.local/network/transport-file-refill-frames-v1`.
It retains 393 original source, object, archive, and component inputs before the corrections.

Refill preparation publishes its original first public argument word as the read-count output.
The raw reader reloads the original output pointer after the stream call.
The stream-read entry keeps its lock argument pending through read and unlock.
The stream-read body changes its original first and fourth argument words into the remaining count and buffer capacity.
These words must remain visible to aliased output writes.
The buffered reader also retains its original offset word, saved registers, and nested refill packets.
The five native-frame kernels preserve these access and call epochs.

Private Debug and Release checks pass 256 groups with 14 actual source origins each.
The composition uses the real scalar, direct, buffered, refill, stream-read, copy, stream-lock, and BFF-header providers.
It also enters the real stream-buffer refill function.
The lower CRT read service is a controlled fixture boundary. No operating-system handle, device, or network connection opens.
The actual lock providers use a local critical section.
Borrowed fixture buffers and two unentered CRT data views receive no owner credit.

Two independent checks retain failures from the original compiled sources in both configurations.
One detects the relocated refill output word through an assembly caller and the original scalar-entry address.
The other detects missing writes to the original stream-read argument words.
A valid output alias to the first argument word also tests the native count reload after the actual copy.
This case consumes eight stream bytes for the initial four-byte request, as the original instructions require.

The complete native and emitted instruction comparison passes for all 289 operations and named call bindings.
The native control-flow ledger checks every instruction, stack join, return cleanup, and nested call depth.
The direct scalar path checks the exposed refill words against the original assembly caller.
The existing service-dispatch C++ frame is outside that absolute-frame claim.
Original code addresses, fault registers, and private helper frames are not qualified.

The private 169-object transport link still reports 846 unresolved symbols and link result `1120`.
No symbols disappear or appear in this correction-only private link.
Shared normal-object checks remain pending. Full backend linkage, native CRT invocation, and the four capacity views remain unresolved.

Normal Debug and Release checks pass 256 groups per configuration against exact current archive members.
Evidence: `.local/network/transport-file-refill-frames-v1`.

## Lower CRT read reaches controlled operating-system imports

The file-read composition now uses the actual lower CRT reader, handle locks, lookahead seek, and error providers.
Five existing RTS bodies were corrected. This change adds no functions, storage owners, or production import cells.

| RTS address | Complete bytes | Instructions | Existing function |
|---|---:|---:|---|
| `1001B1A6` | 101 | 34 | `rts_read_1001b1a6` |
| `1001B20B` | 473 | 170 | `rts_read_lk_1001b20b` |
| `1001FBA3` | 95 | 34 | `rts_lock_handle_1001fba3` |
| `1001FC02` | 34 | 10 | `rts_unlock_handle_1001fc02` |
| `1001B057` | 115 | 41 | `rts_lseek_lk_1001b057` |

The full total is 818 native bytes and 289 instructions. All five corrections belong to physics.
The packet is `.local/network/transport-lowio-read-frames-v1`.
It retains 412 source, object, archive, and component inputs before the corrections.

For locked-read entry `L`, both `ReadFile` calls publish the DWORD output at `L-16`.
The lookahead call publishes its BYTE output at `L-5`. Both API entries are `L-52`.
Text conversion changes the original count argument at `L+12` into the input cursor.
The outer reader captures the descriptor before locking and keeps the lock argument pending through read and unlock.
Handle initialization retains its captured record while the final lock call reloads the page pointer.
The seek helper retains its descriptor through callbacks and does not clear Windows error state before `SetFilePointer`.
The five native-frame kernels retain these reads, stores, and pending arguments.

Private Debug and Release checks pass 325 groups with 29 actual origins each.
This includes all 256 earlier refill cases and 69 lower-read cases.
The actual graph includes scalar reads, buffered reads, refill, stream reads, lower reads, copy, both lock layers, and lookahead seek.
It uses the actual handle getter, DOS error map, RTS thread-data initializer, seeded TLS getter, and both error-address providers.
Existing CRT data and lock providers remain canonical. No Main CRT TLS provider is substituted for its RTS counterpart.

Only the true `ReadFile` and `SetFilePointer` imports have controlled fixture implementations.
Original PE import descriptors prove their names and addresses in `KERNEL32.dll`.
Two fixture-only IAT cells contain eight bytes. They receive no production binding or owner credit.
The checks use real Windows critical sections and a real TLS slot with fixture-owned thread data.
No original game code runs. No file handle, device, or network connection opens.
First-use thread allocation and fatal services remain guarded and unentered.

The checks derive both API output addresses and the complete pending read packet from an assembly caller.
They cover binary and text reads, carriage-return conversion, control-Z, pipe lookahead, lazy handle-lock initialization, and error mapping.
Output can overwrite the original descriptor argument. The native captured record offset remains unchanged.
Output can also alias the API's own count word at `L-16`.
Failed lookahead and ignored seek results retain their original output and error effects.
Earlier test expectations were corrected from the native text cursor and pipe-newline branches. No production fix resulted from those expectations.

Immutable old objects fail the published API output-home check in both configurations, after all 256 earlier cases pass.
The corrected complete graph passes. The native and emitted comparison checks every one of the 289 operations and named bindings.
The native ledger checks all control-flow joins, call cleanup, and return depths.
The private 169-object component link remains incomplete: 846 unresolved symbols, no removals or additions, and link result `1120`.
Normal Debug and Release checks pass 325 groups each against all 29 exact current archive origins.
The normal component reports 845 unresolved symbols. Only the genuine initializer `rts_initializer_10002450` disappears; no new symbols appear.
That initializer closes in the concurrent physics batch. The lower-read corrections add no function credit or symbol removal.
The immutable private component remains at 846 unresolved symbols. Both component links still return `1120`.

This evidence does not qualify real operating-system I/O, arbitrary fault states, original code addresses, or complete native CRT startup.
The existing service-dispatch C++ private frame remains outside the absolute-frame claim.
Borrowed low-I/O pages and thread records are fixture inputs. The four transport capacity views remain unowned.

## Archive-manager startup and packed storage

Four complete RTS entries now bind the archive manager to its existing CRT initializer table and exit registration.
The bodies are `10007B70` (10 bytes), `10007B80` (10), `10007B90` (12), and `10007BA0` (10).
Their complete total is 42 native bytes and ten instructions. All four belong to physics; networking receives no body credit.
The existing constructor `10009870`, reset `10009FF0`, and destructor `100098E0` are reused without additional credit.

The canonical manager symbol now owns exactly 1,224 writable bytes at `1003CA10` through `1003CED7`.
A four-byte header precedes twenty packed records with a 61-byte stride.
The complete constructor, reset, and destructor establish the record count, stride, and field accesses.
The last active byte is `1003CA10 + 64 + 19*61`, or `1003CED7`.
The independently referenced directory-stack base is `1003CED8`. That neighboring object remains unowned.
Twenty-one native text references and 21 HIGHLOW relocation targets point within the manager.
Two separate text references identify the next object's base.
The conservative baseline scan checks 2,237 objects and 2,068 address-qualified data definitions without overlap.
No padding, separate alias cell, or neighboring directory buffer receives owner credit.

The loader supplies zero bytes. Constructor writes form a separate state change and leave some record fields unchanged.
The source keeps one byte-array owner under the existing canonical symbol. Its existing receiver remains an ABI-only interface.
There is no host container, inferred class implementation, or new dynamic initializer.

The original 55-entry RTS C++ initializer table at `1002B000` contains this initializer at index five, cell `1002B014`.
The existing source table has the same complete native contents. No table bytes receive new credit.
The new entry constructs the manager, then tail calls the real exit-registration wrapper.
That wrapper registers the actual destructor callback and preserves the complete registration status.
The constructor and destructor bridges preserve the original receiver, caller return address, and tail-call ABI.
This binds the selected native startup edge. It does not qualify invocation of the complete native CRT path or the other table entries.

Private Debug and Release checks pass 47 groups with twelve actual source origins each.
They compare every byte after construction from poisoned input, with both outside guards intact.
They invoke the actual table's index five, constructor, reset, destructor, onexit/register-exit, and both CRT lock layers.
Windows critical sections operate on the canonical process-local CRT lock objects.
Only the lower heap-size and reallocation services are controlled. No original executable, file, device, or network connection runs.
The checks retain success, registration failure, moved exit arrays, original pending callback words, and complete EAX status.
A populated case decrements all forty shared-buffer reference counts from two to one and clears the native descriptor fields.
The active bytes remain unchanged by the destructor, as the original body requires.
Zero-count buffer frees and nonempty recursive key trees remain guarded and unentered.
The other 54 table entries are outside this fixture's execution scope.
Original private helper frames, code addresses, and arbitrary fault states remain unqualified.

The private 169-object transport link changes from 845 to 843 unresolved symbols.
Only the genuine manager owner and initializer `10007B70` disappear. No new unresolved symbols appear.
The link still reports `1120`; complete transport linkage remains unfinished.
Shared Debug and Release checks pass against the current archives.

The evidence packet is `.local/network/transport-archive-manager-startup-v1`.
It retains 409 immutable baseline source, object, archive, and component inputs before production changes.
Normal checks verify twelve current archive origins, four complete native payloads, and the selected CRT relocation.

Shared-build checks pass 47 groups per configuration with twelve actual archive origins.
The normal 169-object transport link has 837 unresolved symbols, down from 845, with no new symbols.
Eight definitions close across core, profile startup, and archive-manager work. The private archive-manager-only check closes two.
The component still fails to link with status 1120.

Existing destructor `100098E0` has a concrete Debug public argument gap.
Its free call publishes the first word at S-40. The native body uses S-16; Release also uses S-16.
Zero-count frees and nonempty recursive trees remain guarded and unentered.
These checks do not qualify that path. A later correction must preserve the native free packet.


## Archive-manager destruction and actual free packets

This packet corrects five existing RTS functions. It adds no recovered body, data owner, or import cell.
The full correction covers 693 native bytes and 243 instructions:

| RTS address | Bytes | Function |
| --- | ---: | --- |
| `100098E0` | 107 | Destroy twenty archive-manager records |
| `1000A8F0` | 168 | Clear a complete recursive key subtree |
| `1000C5B0` and `1000C5F0` | 58 + 66 | Select a free service and publish its operation packet |
| `1000C110` | 187 | Dispatch all ten memory operation cases |
| `1000C200` | 107 | Free a direct global, tagged, large, or small allocation |

The complete native code and every binding match in private Debug and Release objects.
The original forty-byte internal switch table retains all ten targets. It receives no new owner credit.
Six alignment bytes between the free blocks and one byte before the switch table receive no body credit.
The packet preserves 692 baseline source, header, object, and archive inputs before edits.
It also preserves 390 additional component inputs, verified against the sealed prior 837-symbol link receipts.
Fresh static evidence records 86 incoming native call or tail branches across these five entries.
Retained Ghidra availability is recorded for each function; original bytes remain authoritative.

The prior Debug manager passed a free argument at entry S-40. Native code requires S-16.
The corrected manager and recursive subtree use their actual three-save frames in both configurations.
Their free argument is S-16. Each recursive child enters at its parent's S-20.
The child and buffer reads retain their native order after callbacks.
The subtree checks the registration guard twice and reads the tree count after freeing its node.
The manager processes twenty records in reverse order with the original 61-byte stride.
It clears the same fields and preserves the active bytes.

The public free entry now keeps its native operation storage and pending dispatcher words.
For free entry S, the operation occupies S-28 through S-4; the pending first word is S-40.
The result pointer names the actual original S+4 argument. The dispatcher can replace that word.
The ten-case operation entry retains every native branch and call, including the late output-pointer read.
Its free case passes the argument at its entry S-8.
The direct-free true tails reuse the rewritten original argument word.
The existing operation definition moves to one MASM source; the old C++ unit supplies no duplicate body.

Private Debug and Release checks pass 49 groups through fifteen actual object origins each.
The actual graph includes manager construction, reset, destruction, recursive cleanup, free selection,
memory operation, direct free, global and large free, exit registration, and both CRT lock layers.
Real Windows `GlobalAlloc`, `GlobalFree`, and critical-section operations execute in reconstructed fixtures.
No original executable, device, network connection, or game file runs.

Cases include forty buffers, zero and wrapped counts, one-to-zero frees, shared references, both tree children,
changed child and descriptor pointers, two guard reads, null recursion, tagged headers, and large-list neighbors.
The dispatch callback checks the actual output and seven-word operation addresses before it calls the genuine operation provider.
The actual operation overwrites the original free argument with zero after the direct-free call.
A real onexit lower-service callback clears the guard and causes the second native registration.

The old manager alone fails the first native-home check in Debug. Its Release fixture passes the same 49 groups.
The old complete graph fails the dispatch packet relationship in both configurations.
These preserved failures identify concrete old defects; they do not qualify old implementations.

Predicate callbacks, the configured memory dispatcher, and lower exit-heap services remain explicit controls.
All ten operation cases are statically complete, but only free opcode five executes in this composed fixture.
The actual small-region free path, other operation services, allocation failures, arbitrary faults,
and complete native CRT invocation remain outside this runtime qualification.
The unmodified explicit-home free helper used by other callers receives no new frame qualification here.
Existing readable global and large-free providers qualify only the tested state and OS-value contracts.
Their unexposed private frames and code addresses are not claimed to match the original image.

The source freeze is `transport-archive-manager-destruction-v1/source-freeze.json`.
Shared-build qualification passes for both configurations. After the coordinated builds finish, run:

```text
python .local/network/transport-archive-manager-destruction-v1/check.py --normal
python .local/network/transport-archive-manager-destruction-v1/audit.py --normal
python .local/network/transport-archive-manager-destruction-v1/frame-ledger.py --normal
python .local/network/transport-archive-manager-destruction-v1/component.py --normal
```

The normal check must verify all fifteen current archive object payloads.
The private 169-object transport link remains at 837 unresolved symbols in both configurations.
It removes no symbol and adds no symbol; status 1120 remains expected.
The private archive replaces all four old member objects before it adds the corrected objects and new MASM member.
Normal component checks must report the actual combined changes from the same 837-symbol baseline.
No link reduction is inferred from these corrections: all five providers already existed.

Normal Debug and Release checks pass 49 groups each against fifteen current archive origins. Complete five-body frame/binding audits and independent review pass. The actual 169-object transport link has 836 unresolved symbols: four prior symbols resolve, and three unowned data views become visible. It remains unlinked. Only free opcode five executes in this runtime composition.


## Global ProgramProfile startup and real teardown

Four complete RTS functions now supply the global ProgramProfile startup and exit path:

| Address | Native bytes | Instructions | Action |
| --- | ---: | ---: | --- |
| `1000D800` | 10 | 2 | Call construction, then tail-enter exit registration |
| `1000D810` | 10 | 2 | Set the global receiver, then tail-enter its existing constructor |
| `1000D820` | 12 | 4 | Register the actual exit callback and keep the full status |
| `1000D830` | 10 | 2 | Set the global receiver, then tail-enter its existing destructor |

The four functions add 42 native bytes and ten instructions to networking.
The native CRT table declares its initializer in the existing physics namespace.
This is one canonical RTS function, not another export or a cross-image address alias.

Two existing functions receive frame corrections without new body credit.
The complete destructor `1000D8E0` covers 75 bytes and 27 instructions.
The complete option release `1000DF30` covers 195 bytes and 66 instructions.
All six functions retain 312 original bytes, 103 instructions, and their checked code and data bindings.
The existing constructor `1000D880` remains readable C++ and receives no extra credit.
Its five ordered field stores and ordinary return-pointer contract remain bounded qualifications.

The global at `10046FE0` remains an unowned view under its existing canonical name.
The highest accessed field at offset `10D` does not prove the complete object size.
The fixture supplies 272 bytes; this envelope receives no storage credit.
The existing one-slot table at `100253B0` and the complete 55-slot CRT table are reused.
Neither table receives new credit. The other CRT initializer slots remain unentered controls.

The destructor writes its table before it calls Release.
Release reads the dirty byte, optionally saves, then reads the list head again.
It removes each selected link, frees the link, then frees its captured entry.
Later head and cursor reads occur after callbacks at their original times.
The destructor's separate remaining-link pass captures each successor before freeing its current link.
It clears the filename byte and the two list words at the native points.

Original stack words matter throughout this path.
For destructor entry S, Release enters at S-12; its frees publish the first word at destructor S-24.
The separate remaining-link pass publishes its free word at destructor S-16.
For Release entry R, Save receives its public filename word at R-8 and removes that word on return.
Release's two free sites use R-12.
The actual reverse-exit walker calls the destructor at exit-entry E-16, so Release frees use E-40.
The new startup and exit bridges retain native tail calls and the original callback word.

Private Debug and Release each pass 39 connected groups through seventeen actual origins.
The graph includes the selected actual CRT slot, construction, registration, reverse exit, profile destruction,
option release, the corrected free/operation/direct-free chain, real Windows GlobalFree, and both CRT lock layers.
The checks retain full success and failure status, moved exit arrays, poisoned construction bytes,
empty and populated lists, a head changed during Save, and a head changed during the first free callback.
The borrowed object's two final fixture bytes remain unchanged during construction.

A separate twelve-group fixture uses sixteen actual origins, all within the same seventeen-origin set.
It controls only the Release boundary to enter the destructor's separate remaining-link pass.
The actual destructor, free chain, reverse-exit walker, and Windows free still execute.
A free callback changes the current link's successor after capture; the native saved successor remains in use.
This fixture does not substitute a controlled Release provider in the connected graph.
Entered controls and unentered failing aliases have separate receipt fields and exact alias provenance.

Both preserved old graphs fail the actual free-word check before any affected allocation is freed.
These failures identify prior published-home defects; they do not qualify the old implementations.
The packet retains 1,092 immutable baseline inputs, including both archives and the previous component inputs.

Save, configured memory predicates and dispatcher, and lower exit-heap services remain explicit controls.
The pretermination flush slot is cleared only in fixture storage before the returning exit call.
No real profile file, original executable, device, or network connection runs.
The actual scanner, formatter, file-save backend, other initializers, and full process startup remain unqualified.
The unrelated open/delete entries receive no new frame qualification.
No new data owner or import cell is supplied.

The private 169-object transport link changes from 836 to 835 unresolved symbols in both configurations.
Only initializer `1000D800` disappears. No new unresolved symbol appears. Status 1120 remains expected.
The normal component must report actual combined changes from the same 836-symbol baseline.
It must not infer reductions from a new source file or function count.

Evidence is in `.local/network/transport-program-profile-lifetime-v1`.
Normal commands, after both coordinated builds finish, are:

```text
python .local/network/transport-program-profile-lifetime-v1/check.py --normal
python .local/network/transport-program-profile-lifetime-v1/check.py --normal --controlled-release
python .local/network/transport-program-profile-lifetime-v1/audit.py --normal
python .local/network/transport-program-profile-lifetime-v1/frame-ledger.py --normal
python .local/network/transport-program-profile-lifetime-v1/component.py --normal
python .local/network/transport-program-profile-lifetime-v1/physics-independent-review.py --normal
```

Shared-build checks pass for both configurations. Production sources remain frozen.

Normal Debug and Release checks pass 39 composed startup and teardown groups plus twelve controlled release-callback groups each. Seventeen actual origins compose; sixteen enter the separate callback boundary fixture. Complete native and frame checks and independent review pass. The transport link still fails with 834 unresolved symbols: six prior symbols resolve and four unowned controller constants become visible. ProgramProfile storage remains an unowned view.


### RTS profile collection and pool

Fourteen complete RTS bodies add 578 native bytes and 207 instructions.
All fourteen functions belong to networking. The namespace preserves the existing RTS CRT entry names.
One packed pool owner adds 4,016 bytes. No import cell or other owner is added.

#### Complete native bodies

| Address | Bytes | Function |
|---|---:|---|
| 1000E270 | 10 | Pool CRT entry |
| 1000E280 | 69 | Initialize pool links and control words |
| 1000E2D0 | 12 | Register pool exit callback |
| 1000E2E0 | 1 | Native empty pool exit callback |
| 1000E2F0 | 21 | Remove the first free node |
| 1000E310 | 18 | Return a node to the free list |
| 1000E330 | 10 | Initialize collection count |
| 1000E340 | 72 | Destroy entries and return nodes |
| 1000E390 | 239 | Insert an entry and format its persistent name |
| 1000E480 | 84 | Find an entry by section and key |
| 1000E4E0 | 10 | Collection CRT entry |
| 1000E4F0 | 10 | Construct the global collection |
| 1000E500 | 12 | Register collection exit callback |
| 1000E510 | 10 | Destroy the global collection |

The method source retains the complete native instruction sequences and all code and data bindings.
The native empty callback is an original one-byte RET. It is not a replacement for an unknown function.
The source property `/Gy-` keeps the methods in one code section and preserves their distinct callable addresses.

#### Pool storage

The owner covers `10048B70..10049B1F`. It has four control words and sixteen 250-byte nodes.
The initializer stores total size 4,000 and stride 250 independently. Its loop stops at `10049B20`.
The final node link becomes zero. The head receives the stored base pointer after the loop.
The original node constructor at `1000E200` places ProfileValue at offset CC and its final DWORD at CC+2A.
Thus the complete node ends at offset FA, which equals 250 bytes.
The independent constructor at `1000EC95` starts the next ProfileValue at `10049B20`.
No byte of that next object belongs to this pool.
All 4,016 loader bytes are zero. Startup changes only control words and the first DWORD of each node.
Poisoned-node tests preserve the other 246 bytes of every node.
Eleven covering HIGHLOW references and both baseline archive overlap scans support the owner.
Each archive contains 2,267 members and 2,099 address-qualified data definitions. Neither scan finds an overlap.
The emitted owner has one exact BSS definition, no relocations, and no dynamic initializer.

The collection at `1004B5E8` and name buffer at `1004B630` remain genuine external views.
The two separator strings and number format also remain external views. They receive no owner credit.
Fixture storage supplies 68 collection bytes and 3,072 name bytes. These fixture capacities do not establish native owner extents.

#### Public frames and ordered effects

Insertion preserves the original sixteen-byte scratch frame and four saved registers.
The saved collection word is S-16. The formatter output starts at S-12, and its first public argument is S-44.
The number comes from the input entry after the preceding name copies.
After formatting, the DWORD copy completes before the saved owner reload. The BYTE tail follows that reload.
A callback can change the saved owner. The final count store uses that changed owner and the previously captured count.
The fixture checks that alias and the original public input word.
The native signed capacity test remains unchanged. No new lower-bound check or truncation is added.

Lookup captures its initial count, then rereads the original section and key words for each comparison.
It uses the actual case-insensitive native comparator. Both original argument packets and eight-byte cleanups remain.

Destruction captures each entry before the base destructor call.
It returns that captured entry through the original two-word pool packet at S-20, then clears the collection slot.
It reloads the live count after the callback. Tests cover callbacks that shorten or extend the current iteration.
The actual ProfileValue destructor and unregister provider run. The controlled file lookup returns null after its callback.

Both CRT entries call construction and tail-enter registration. The actual register-exit and onexit providers run.
Registration preserves the full zero or FFFFFFFF result. Registered callbacks execute directly in the fixture.
The full 55-entry native CRT table binds both new entries. This proof does not establish complete CRT invocation.

#### Private checks

Debug and Release pass 37 groups with fifteen actual origins each.
Tests cover pool exhaustion and LIFO return, all collection sizes from zero through sixteen, and case-insensitive lookup.
They also cover insertion rejection, formatter aliases, live destruction counts, and successful and failed exit registration.
The code audit checks all fourteen complete bodies against fresh native bytes and every emitted binding.
The frame ledger checks all 207 instructions, stack joins, returns, tail calls, and published call packets.
The existing formatter is an explicit controlled boundary. The fixture does not claim actual formatter composition.
Heap-size/reallocation controls support actual exit registration. Windows critical sections remain actual OS services.
Unentered profile-tree, table-method, and locale paths fail explicitly. No production stub is added.
All original files remain static inputs. No original image, network service, or device is run.

The private 169-object link changes from 834 to 837 unresolved symbols in both configurations.
The two new CRT entries resolve. Five genuine collection, name, and format views become visible.
This expected LNK1120 result is not a complete component link.
Normal checks must report the current combined frontier separately after the coordinated builds.

Normal commands and limits are recorded in `.local/network/transport-profile-collection-v1/CONTRACT.md`.
The three new source files remain frozen. Shared-build checks pass within the scope below.

Normal Debug and Release checks pass 37 groups each through fifteen exact current archive origins.
Complete native code, binding, frame, pool-bound, and owner-overlap checks pass.
The combined 169-object frontier changes from 834 to 1,012 after all five area changes.
Five prior symbols resolve. The larger controller graph exposes seven missing functions and 176 data views.
The collection-only private frontier remains 837. The component remains unlinked.


### Main model frame selection from the transport frontier

This batch adds seven graphics functions: 1,282 native code bytes and 338 instructions.
The networking lane performs the recovery. The shared namespace does not change graphics inventory ownership.
The batch adds no storage owner, import cell, or duplicate motion selector.

| Address | Native code bytes | Behavior |
|---|---:|---|
| 004284F0 | 25 | Read one configuration index and calculate a wrapped address |
| 00551880 | 6 | Read the frame-enabled byte into AL |
| 00551890 | 135 | Calculate and clamp an extended height value |
| 00551920 | 43 | Select an extended lateral value |
| 00551990 | 801 | Select the complete model frame and update four rows |
| 00560550 | 91 | Select the extended suspension value |
| 00565B70 | 181 | Calculate steering geometry with native FSIN and FCOS |

#### Complete bodies and interfaces

The frame selector has two code ranges: `00551990..00551C3C` and `00551C60..00551CD3`.
A contiguous 801-byte cut would omit part of the tail and include control data.
Its eight-entry switch table occupies `00551C40..00551C5F`.
The suspension selector has a separate four-entry table at `005605AC..005605BB`.
These 48 internal control bytes receive no owner credit. Native padding also receives no code credit.
Six complete assembly scaffolds retain 1,257 code bytes and both tables.
The configuration query uses readable C++ with one volatile index load and unsigned 32-bit address arithmetic.
Its native return contract is an EAX pointer. Incidental flags and private frame identity are not claimed for this readable query.
Fresh native inspection finds nine direct callers. The current composed callers consume the EAX pointer.

The three numeric selectors use cdecl DWORD arguments and return extended values in ST0.
Their declarations use void tags, as the existing `00551950` motion selector does.
That 43-byte existing provider is reused without new credit.
The six-byte flag query changes AL and retains the other 24 EAX bits.
Direct seeded-register tests cover zero, one, 80h, and FFh.
The broad row provider at `0054D610` remains a genuine ECX-only thiscall declaration with no public arguments.
No substitute body is added for it.

#### Native public words and floating-point order

The height selector overwrites its original public index word with rounded float bits.
It passes the captured integer index to the actual suspension selector before adding the rounded public word.
Its extended comparisons preserve the original unordered branches and both clamps.
The main caller leaves three query words pending until their combined twelve-byte cleanup.

The frame selector captures the model in ESI and saves three registers.
Its first protected decode sends the original model argument word, S+4, to the actual XOR provider.
The second protected decode overwrites that same public word.
Modes one and five later replace it with the original integer difference.
The fixture captures the exact original home from an assembly caller and checks these final words.
Lock words and the native sixteen-byte XOR callee cleanup remain at their original stack depths.

The selector performs all eight mode branches. It preserves native FILD, FIDIV, FSTP, and the staged pending packets.
It tests only AL from the final enabled query.
The true branch restores the three saved registers before it enters the four-row tail.
That tail captures material before the row callback, then reads the later scalar inputs after the callback.
It passes all six actual public words to the existing coefficient writer.
The row endpoint uses the base view plus 28E4h. It is not a fabricated independent data cell.

#### Actual composition and controls

Both configurations pass 707 native-reference groups across twelve masked x87 control settings.
Ten actual origins compose: the new query and scaffolds, existing query providers, geometry helpers, coefficient writer, XOR, locks, and constants.
The ordinary query covers zero, ordinary indices, the signed boundary, and full unsigned wrap.
Numeric selectors retain their 80-bit results for comparison. The full caller compares complete bounded model, row, and output regions.
The tests use finite numeric inputs. Complete opcode checks retain the remaining native floating-point paths without claiming exhaustive runtime coverage.
The actual Windows critical-section services run.
Only private fixture processes run. No original executable, network service, or device runs.

The `0054D610` row callback is an explicit controlled boundary.
It changes the current row fields after material capture, which checks the caller's fresh later reads.
It does not approximate or qualify the unrecovered 5,074-byte row function.
The existing 941-byte coefficient writer, canonical motion query, model getters, style pair, offsets, and XOR body are actual source providers.
Canonical defined data comes from the immutable baseline archive in private checks and the current archive in normal checks.
Unowned views use explicit fixture storage. Overlapping native intervals share fixture backing storage.
Fixture capacities do not establish native owner extents.
The configuration bank and all 35 newly declared views remain unowned.
A conservative existing-owner search finds no containing owner candidate for these new view addresses.

Each private executable passes a Windows/compiler import gate.
The final producer checks imports before execution. The original passing private executables also pass the later static import scan.
No runtime test was repeated for that reporting change.

#### Evidence and remaining frontier

`native.json` records every complete code range, instruction, canonical target, and derived row-end addend.
The static audit checks six complete emitted scaffolds, all seven native-reference bodies, every required field, and both tables.
The frame ledger checks all 338 native instructions, stack joins, returns, pending words, and bounded switch destinations.
Normal checks also verify the exact current archive payload for every actual origin.

The private 169-object component changes from 1,012 to 1,046 unresolved symbols in both configurations.
The configuration query and full frame selector resolve. Thirty-five genuine views and one real row provider become visible.
The expected LNK1120 result is not a complete component link.
Normal Debug and Release checks pass 707 cases with 10 actual origins and all 12 x87 controls.
All selected normal object payloads match the current archives.
The combined normal component changes from 1,012 to 1,045 unresolved symbols: six resolve and 39 become visible.
The new frontier contains one real row function and 38 genuine data views.
This combined result includes the coordinated controller providers; it differs from the private 1,046 frontier.
Both component links retain the expected LNK1120 failure. No complete component link is claimed.

The remaining `006C522A` math entry is a ten-byte frontend into the generic binary intrinsic dispatcher.
It remains undefined. No host fmod function replaces it.
`next-crt-frontier.json` retains the fresh dispatcher, classifier, postprocessor, remainder kernel, and Pentium fallback extracts.
It also records the type map, sixteen descriptor target words, six distinct targets, and the additional `006CE426` fallback dependency.
The existing `006D7209` error dispatcher can be reused in that future graph.
Descriptor ownership and the full shared special-case fragments still need proof.


Normal commands and detailed limits are in `.local/network/transport-model-frame-selection-v1/CONTRACT.md`.
The three graphics source files are frozen. Both shared library builds and all normal checks pass.


### Binary intrinsic dependency behind model rendering

Eleven complete Main CRT bodies cover 1,384 native bytes and 406 instructions.
All eleven bodies receive core credit. Networking receives no new body credit.
Fourteen data owners cover 202 bytes. No import cell is added.

| Address | Bytes | Function |
|---|---:|---|
| 006C522A | 10 | Existing renderer binary-math entry |
| 006C5234 | 30 | Remainder kernel |
| 006CD7E0 | 62 | Binary intrinsic dispatcher |
| 006CDAB7 | 140 | Binary class dispatcher |
| 006CD8AA | 305 | Result and error dispatcher |
| 006CDB54 | 7 | Zero result |
| 006CDB8D | 42 | Swapped NaN handling |
| 006CDBB7 | 63 | Paired NaN handling |
| 006CDBF6 | 29 | Indefinite result and shared error entry |
| 006CE62C | 178 | Pentium remainder wrapper |
| 006CE426 | 518 | Pentium remainder fallback |

Entries 006CDB8F and 006CDC09 share complete bodies above. They receive no extra credit.
The source retains the original x87 instructions and shared stack frame.
The frontend consumes two extended x87 operands and returns one extended result.
The classifier retains the descriptor in EDX and the caller's EBP frame.

The result dispatcher publishes the original saved-control and error-record addresses to actual 006D7209.
The fallback retains its caller's temporary words and its FNSTENV packet.
No host remainder function replaces these paths.

#### Data

The writable descriptor at 0075CBC0 has 16 metadata bytes and sixteen code pointers.
Its exact 80-byte end meets the independently referenced double at 0075CC10.
Two sixteen-byte maps retain the original masked indices.
Other owners retain exact eight-byte or ten-byte x87 operand widths.
The six post-dispatch constants retain read-only permissions. Other new data remains writable.

No alignment padding receives ownership credit.
Both immutable baseline archives have 2,287 members and 2,106 address-named data definitions.
The conservative owner-overlap scan finds no candidate overlap for these fourteen owners.
Existing NaN storage, arithmetic flags, and error-dispatch data remain canonical providers.

#### Checks

Both private configurations pass 16,227 groups with fifteen actual provider objects.
The matrix covers thirteen input patterns, twelve masked floating controls, two fast modes, two fallback modes, and two error selectors.
It compares extended result bytes, status, control, EAX, a deeper stack value, errno, and LastError.
Three directed cases also check positive remainder, negative remainder, and invalid-input errno.
The native references and all eleven production bodies retain all original bytes and required bindings.
The frame ledger reaches all 406 instructions and checks every stack join and return.

Actual error dispatch, masked handling, status, errno, and seeded TLS providers run in these checks.
The seeded TLS path uses real Windows TLS functions.
The two allocation/fatal TLS branches are explicit failing boundaries and remain unentered.
The real RaiseException import is linked but remains unentered under the tested masked controls.
Each fixture passes its import gate before execution.
No original executable, device, or network service runs.

The private 169-object component changes from 1,045 to 1,044 unresolved symbols in both configurations.
Only the real 006C522A provider resolves. No new unresolved symbol appears.
LNK1120 remains expected; the whole component still does not link.

#### Limits and normal commands

The complete binary intrinsic graph is supplied. Other generic unary and conventional stack-argument dispatcher entries are outside this batch.
Runtime checks cover the stated masked controls and patterns. They do not qualify all unmasked hardware faults or exception callbacks.

Original instruction addresses, fault-register identity, and arbitrary asynchronous data mutation are not claimed.
No complete renderer, game startup, or transport execution claim is made.
Normal checks must use the final coordinated archives and record their actual component frontier.

```text
python .local/network/transport-crt-binary-dispatch-v1/check.py --normal
python .local/network/transport-crt-binary-dispatch-v1/audit.py --normal
python .local/network/transport-crt-binary-dispatch-v1/frame-ledger.py --normal
python .local/network/transport-crt-binary-dispatch-v1/component.py --normal
```

Production sources remain frozen.
Normal Debug and Release checks pass 16,227 groups through fifteen current archive origins.
The actual 169-object component retains 1,044 unresolved symbols.
Complete transport linkage remains unqualified.


### Session-view transfer queue integration

Five complete Main functions cover 419 native bytes and 142 instructions.
All five receive core credit. Networking receives no new body credit.
The batch adds no storage owners or import cells.

| Address | Bytes | Operation |
|---|---:|---|
| 00625E40 | 74 | Pending query |
| 00625E90 | 108 | Request enqueue |
| 00625F30 | 63 | Received-data copy |
| 00625F70 | 118 | Output publication |
| 00625FF0 | 56 | Finish and clear |

Existing 00625F00 marking and 0061F420 active-view queries remain canonical providers.
Fresh full-image inspection finds seven direct call sites for the five new functions.
All Boolean and byte results use AL. The received-data caller ignores its return value.
Readable source retains these actual interfaces. It does not claim incidental upper EAX or flags.

#### Ordered behavior

Record address arithmetic wraps at 32 bits with a 796-byte stride.
All fields reuse the existing 00F78B84 view through explicit addends.
The queue reads the original argument homes after the real active-view query.
It rejects zero, negative, and greater-than-256 request sizes before copying.

The forward copy transfers DWORDs first, then remaining bytes.
Overlapping copies retain this order.
The queue reads the sequence after copying.
Both record stores precede the global sequence store.

Received-data copying keeps the native absence of a size check.

The output reader captures the record index before any output write.
It captures the error condition before the first output can change the record.
It reads each later output pointer from its original public argument word after the preceding store.
An earlier output can therefore redirect the later byte-count or error output.

The final error decision uses the captured byte count.
After it clears readiness, it reads the descriptor pointer again before clearing the descriptor's busy word.
The finish function captures its descriptor before both record stores.

#### Evidence and checks

Both private configurations pass 9,512 native-reference comparison groups with three actual provider origins.
The actual origins supply the five new functions, existing marking, and the active-view query.
The fixtures cover signed sequence comparisons, wrapped indices, overlapping copies, request-size boundaries, and sequence overflow.
They also cover record aliases, descriptor redirection, and guarded null output pointers.

An assembly caller places output destinations inside the original argument area.
Both configurations retain the expected later argument-word redirection.
The emitted Debug and Release objects derive both public areas from the original return-address location.
No private parameter copy substitutes for those words.

The complete references match all 419 original bytes and every required field or call binding.
The native frame ledger reaches all 142 instructions and checks every stack join and return.
All seven direct-caller contracts and the two reused providers remain recorded.
A real enqueue/mark/copy/read/finish sequence also runs with fixture-staged backend output.

The backend staging is explicit test preparation.
No background worker or transport executes.
The three backing views remain unowned; fixture record extents do not establish original table bounds.
No original executable, device, or network service runs.

Each fixture passes an import check before execution.

The private 169-object component changes from 1,044 to 1,041 unresolved symbols in both configurations.
The pending, output, and finish providers resolve. No new unresolved symbol appears.
The expected LNK1120 result remains; this is not a complete component link.

#### Limits and normal commands

The source qualifies ordered ordinary accesses and the actual consumed return interfaces.
It does not qualify incidental registers, flags, private frames, hardware-fault state, or arbitrary concurrent changes.
Forward copying uses the ordinary cdecl contract with a clear direction flag.
Storage ownership, backend execution, the whole status sender, and complete game startup remain outside this batch.
The final normal component frontier must come from the coordinated current archives.

```text
python .local/network/transport-session-view-transfer-v1/check.py --normal
python .local/network/transport-session-view-transfer-v1/audit.py --normal
python .local/network/transport-session-view-transfer-v1/frame-ledger.py --normal
python .local/network/transport-session-view-transfer-v1/component.py --normal
```

Normal Debug and Release pass 9,512 groups through three exact current archive origins.
All complete references, consumed caller interfaces, and frame ledgers pass.

The combined 169-object component still fails to link, with 1,078 unresolved symbols in both configurations.
Four old symbols resolve: the row refresh and three transfer providers.
The newly entered row graph exposes 33 unowned row views and five existing lookup views.
Those 38 unresolved storage views replace no missing storage with invented owners.

### Model-data receive and readiness

Packet `.local/network/transport-model-receive-ready-v1` supplies Main 004F8800 and 004FA3C0.
These two CORE functions contain 477 native bytes and 178 instructions.
Networking receives no duplicate credit.
The receive function connects transfer-dispatch case 45 to the actual request queue and model report frame.

The readiness function connects the existing status checks to the actual lap-count provider across 48 rows.
Both original frames preserve the published 80-byte output, original public accumulator and pending index word.
The model virtual slot 30 leaves that word for the lap-count method and returns without argument cleanup.
The packet also supplies the exact 42-byte writable diagnostic string at 007487B4.

Its next independent string starts at 007487DE.
No adjacent padding receives owner credit.

Both private configurations pass 86 groups with 12 actual object origins.
Full-byte checks cover both bodies and all 27 code/data bindings.
The frame ledger covers all 178 instructions and stack joins.
The actual queue, context, timing, state, model-record and report providers compose together.

Final formatting, transport submission, error lookup, diagnostic writing and the model virtual callback remain explicit controlled boundaries.
Fixture backing arrays establish no additional native storage extent.
The private 169-object component frontier changes from 1078 to 1076, with precisely two references removed and none added.
The component remains incomplete.

No original executable or network device runs.

Normal Debug and Release each pass 86 groups through twelve exact current archive origins.
All 477 native bytes, 27 bindings, frame ledgers, and the 42-byte writable literal pass.
The combined 169-object component remains unlinked with 1,047 unresolved symbols.
Two receive/readiness functions and 29 row scalar owners resolve. No new unresolved symbol appears.
### Server status sender and context ratio

Packet `.local/network/transport-server-status-update-v1` supplies Main 00547750 and 005C3320.
The sender counts as CORE work: 648 bytes and 178 instructions.
The ratio getter counts as networking work: 129 bytes and 46 instructions.
No new owner or import cell is supplied.

Both complete native frames preserve the original iterator words, public getter word and x87 store boundaries.
All 777 bytes and 47 relocation fields match both private production objects.
The control-flow ledger covers all 224 instructions, stack joins and x87 joins.

Both configurations pass 7,250 groups across 12 masked floating-point controls and zero through six pending x87 values.
Thirteen actual object origins compose the iterator, context, timing, queue, latency, FTOL and canonical constant providers.
Only the socket interval callback and final transfer submission remain explicit controlled boundaries.
The tests check signed timer wrap, 48-entry status construction, original-home aliases and fresh post-submission timestamps.

The canonical statistics view at 00BEF2EA remains unresolved storage. fixture backing establishes no owner extent.
The backend worker at 00626030 and real transport submission remain outside this qualification.

The private 169-object frontier changes from 1047 to 1046, with the sender reference removed and no additions.
No original executable or network device runs.

Normal Debug and Release each pass 7,250 groups through thirteen exact current archive origins.
All 777 native bytes and 47 bindings pass.
The combined 169-object transport component remains unlinked with 1,044 unresolved symbols.
This batch resolves 3 previous symbols and adds none.

## Server view selection and model-mask broadcast

The packet `transport-server-view-selection-v1` adds three complete CORE functions: Main004FADD0, Main004F7F20, and Main0056E170. They total 924 native bytes and 277 instructions. Networking receives no function credit. No new data owner or import cell is claimed.

The selector preserves both 44-word arrays, signed cooldowns, expiry iteration, actual RNG, extended x87 multiplication, and canonical integer conversion. Removal still skips the shifted entry. The broadcast retains original public arguments and ordered mask stores, including overlapping masks. The readable wait query returns signed EAX and resets negative values to zero.

Private Debug and Release each pass 921 groups with 14 actual provider objects. All 12 masked floating controls and pending depths zero through six pass. Native-byte, binding, caller, and stack/x87 control-flow audits pass. No controlled function enters these fixtures. The private 169-object frontier changes from 1,044 to 1,045: one function closes and two unowned data views appear.

The views at 00B6E950 and 0074EE8C retain unknown complete extents. Worker00626030 remains unrecovered because its real exception and protocol graph is incomplete. Normal shared archives and their combined frontier await the shared build. The packet CONTRACT records addresses, frame contracts, provider evidence, limits, and normal commands.

Normal Debug and Release each pass 921 groups through fourteen exact current archive origins.
All 924 native bytes retain their stated frame or readable qualification.
The actual 169-object transport component remains unlinked with 1,047 unresolved symbols.
It resolves the selector and exposes four genuine unowned views.
Two views belong to server timing, and two belong to the newly supplied material readers.

## Chat target parser and intercepted input

The packet `transport-server-chat-target-v1` adds complete Main004FB0A0 and Main005AF770. Both belong to CORE. They total 1,055 native bytes and 385 instructions. A four-byte readonly owner supplies the terminated `!!!` token at 006F71E8.

The parser retains its numeric-format scratch, pending words, original iterator argument, output aliases, and name comparison order. The interceptor uses the actual tokenizer twice through its original public word. Its full EAX result retains the native upper bits. Existing timestamp formats, input buffer, and mode use canonical providers and aliases.

Private Debug and Release each pass 2,126 groups with 25 actual object origins. The graph includes the actual formatter engine, integer output, tokenizer, model iterator, comparison, and copy. Real Windows TLS uses a seeded slot. Non-default locale, refill, wide/float format, and TLS failure branches have explicit unentered failing boundaries. No original image, socket, or device runs.

All native bytes, 22 operand fields, caller windows, and 385 stack/control-flow instruction boundaries pass static checks. The private component remains at 1,047 unresolved symbols: two functions close and two unowned initial-value views appear. The views at 00B6E954 and 00B6E955 receive no owner credit. Worker00626030 retains its unresolved exception/protocol graph. Shared normal results remain pending.

Normal Debug and Release each pass 2,126 groups through 25 exact current archive origins.
Both complete chat frames, their 22 bindings, and the four-byte literal pass.
The actual formatter, tokenizer, copy, comparison, and iterator providers compose.
The larger worker remains unrecovered.


## Discovery advertisement preparation and publication

This investigation supplies seven complete Main functions. CORE receives six functions, 1,743 native bytes, and 586 instructions. PHYSICS receives getter 005443E0, with 15 bytes and five instructions. Networking receives no function credit. Seven writable format strings supply 119 CORE owner bytes. The separate 24-byte switch receives no owner credit.

Preparation 00547350 clears the discovery payload. Update 00547360 builds the advertisement through complete formatters 005469C0, 00546C20, and 00546EA0. Publisher 00624940 retains atomic locking and ordered copy epochs. The exact native frames preserve the 96-byte format packet and pending lap output word. Getter 005443E0 consumes that word with RET 4. The proof covers every native byte, all 87 operand fields, and all 591 instruction boundaries.

Both private configurations pass 4,670 groups with 38 actual object origins. Actual formatting, version-cache, atomic, context, and clock providers compose with the complete new graph. The model slot-30 callback remains controlled. The fixture checks all 12 masked floating-point controls and pending x87 depths zero through six. Wide, floating-format, flushing, and cold-version paths remain unentered boundaries.

The private whole-object link changes from 1,047 to 1,051 unresolved entries. It removes two discovery functions and exposes six genuine storage views. These views remain unowned; fixture storage receives no credit. Worker 00626030 and its exception/protocol graph remain unrecovered. Normal qualification will report the current shared-archive result separately.

Evidence and limits: `.local/network/transport-discovery-advertisement-v1/CONTRACT.md`, `native.json`, `audit.json`, `frame-ledger.json`, `owner-proof.json`, `private-result.json`, and `private-component.json`.

Normal Debug and Release each pass 4,670 groups through 38 exact current archive origins.
All seven native bodies, 87 bindings, and seven writable string owners pass.
The actual 169-object transport component remains unlinked with 1,051 unresolved symbols.
Two discovery functions resolve and six genuine data views remain unowned.
The larger worker and full discovery startup remain unrecovered.


## Discovery storage and lock lifetime

This investigation supplies four complete CORE functions, with 237 bytes and 63 instructions. Preparation 004F8D90 and end-view 006248E0 now bind their existing callers. Getter 00625DC0 and acknowledgement 00625E20 complete the locked discovery-output pair. Networking receives no function credit. Nine writable CORE owners supply 486 loader-zero bytes. Native byte 00F9CD87 remains uncredited alignment.

The limits record at 00BEBDF9 contains exactly 77 bytes. A native nineteen-DWORD copy plus one BYTE establishes its full span. The payload at 00F786D8 contains 384 bytes; the adjacent snapshot contains four DWORDs. Six scalar owners retain original metadata offsets from 00F9CD85 through 00F9CD8E. Full physical operand scans and both baseline archive scans support these bounds. The proof distinguishes incidental opcode bytes from genuine address operands.

Both private configurations pass 172 groups with seven actual object origins. They compose the actual publisher, task rate, interrupt getter, task data, and Windows atomic providers. Tests retain the lock across successful acquisition until acknowledgement. They check original argument-home aliases, late pointer reads, selective reset writes, and the payload/snapshot boundary. No function callback requires a controlled substitute. No original image or network device executes.

Directory startup remains unqualified: its native length-minus-one expression can read snapshot byte 15 before the unbound directory view. The preceding session base also remains unbound; its C1 offset must reuse the owned limits record. The new owners do not supply guessed preceding storage. Worker 00626030 remains unrecovered. Both actual private component links change from 1,051 to 1,042 unresolved entries, with nine removals and no additions. Normal qualification will report the final shared-archive frontier separately.

Evidence: `.local/network/transport-discovery-storage-v1/CONTRACT.md`, `native.json`, `audit.json`, `owner-proof.json`, `frame-ledger.json`, `caller-proof.json`, `private-result.json`, and `private-component.json`.

Normal Debug and Release each pass 172 groups through seven exact current archive origins.
All four native bodies and nine bounded writable owners pass.
The actual 169-object transport component remains unlinked with 1,042 unresolved symbols.
It resolves nine former gaps and exposes no new gaps.
Directory predecessor and session-base aliases remain outside this integration claim.


## Worker reference acquisition and replacement

Two complete networking methods now supply immediate dependencies of worker 00626030. Acquisition 00664AF0 contains 80 bytes and 33 instructions. Replacement 0066BED0 contains 145 bytes and 51 instructions. They add no storage owners or import cells. Complete native frames retain all five fields for four genuine Kernel32 imports. These imports use existing SDK bindings.

Acquisition captures the current object under the actual critical section. It increments the count before it reads the original public output pointer. Replacement releases the old object before it retains the captured new object. Its flag read follows the deleting callback. Native argument homes, RET 4, RET 8, and equality-path EAX remain intact. No copied helper packet changes these addresses.

Both private configurations pass 710 groups using one actual production origin. Actual Windows critical-section and interlocked services execute. Only the deleting virtual callback is controlled. Tests change original public words during that callback and alias an atomic counter with the getter's output word. Golden assertions check captured pointers, late reads, signed counter wrap, full state words, and neighboring bytes. Fixture records receive no owner credit.

Worker 00626030 remains unrecovered, including its full exception and protocol graph. Decoder 0066C940 needs 391 executable bytes across four ranges, including the nine-byte catch-return block at 0066CA95. It is not a complete 328-byte decoder. The worker ledger retains its runtime, metadata, unwind, and native throw dependencies without body credit. Both actual private component links remain at 1,042 unresolved entries, with no changes. Normal qualification will record the final shared result separately.

Evidence: `.local/network/transport-worker-reference-lifetime-v1/CONTRACT.md`, `native.json`, `audit.json`, `frame-ledger.json`, `caller-proof.json`, `worker-EH-obligations.json`, `private-result.json`, and `private-component.json`.

Normal Debug and Release each pass 710 groups through one exact current archive origin.
Both methods preserve 225 native bytes and 84 instructions through actual critical-section and atomic APIs.
The shared 169-object component remains unlinked with 1,040 unresolved symbols.
The two archive string owners resolve two former gaps; no new gap appears.

## Protocol reader and native exception construction

The connected reader graph adds 23 complete functions, with 2,183 native bytes and 833 instructions. Networking receives seven functions and 346 bytes. Core receives fifteen functions and 1,808 bytes. Menus receives one allocation wrapper and 29 bytes. No storage owner or import cell receives credit.

Reader 006514F0 retains its complete 252-byte body, including RET 4. String growth 006335D0 retains 238 bytes, including its catch and continuation. The retained 249-byte and 89-byte exports were incomplete. Native argument words, partial EAX results, error construction, and exception registrations retain their original frames. The local continuation at 0063364A receives no data-owner credit.

The existing 18-byte delete wrapper 00401CF0 now retains its conditional native tail. Old Debug publishes the free argument at entry minus eight bytes; native and old Release use plus four. The preserved Debug prefix fails before correction. Current complete checks use the corrected actual free chain. This correction receives no new function credit.

Both private configurations pass 576 complete differential groups through fourteen actual production origins. Tests include original public-word aliases, allocation callback changes, shared string counts, and complete memory packets. Three error paths construct native exceptions and call real Windows RaiseException. A first-chance observer checks each record and message, then exits before unwind. These six prefixes per configuration receive zero complete-operation groups.

Worker 00626030, decoder 0066C940, CxxFrameHandler, catches, and unwind execution remain unrecovered. Native metadata, tables, strings, and runtime state remain unowned views. Five registered handler thunks remain unresolved callable declarations. Their fixture controls fail if entered.

The lowest memory dispatcher remains an explicit fixture control. The private 169-object component remains unlinked at 1,040 unresolved symbols, with no changes. Normal results remain pending.

Evidence: `.local/network/transport-protocol-buffer-read-v1/CONTRACT.md`, `native.json`, `audit.json`, `frame-ledger.json`, `delete-baseline-regression.json`, `private-result.json`, and `private-component.json`.

Both shared configurations pass 576 complete groups through fourteen actual archive origins.
Twenty-three new bodies cover 2,183 native bytes and 833 instructions; the existing delete frame receives an eighteen-byte correction.
Six exception probes per configuration exit before unwind and receive zero complete-operation credit.
The worker, decoder, handler dispatch, catch execution, and unwind remain unproved.

## Worker decoder and returned protocol paths

Main `0066C940`, `0066C210`, `0066C490`, and `0066C7B0` now have complete source bodies.
They contain 2,226 native bytes and 713 instructions, all credited to NETWORK.
The decoder includes all 391 executable bytes through its catch body, reload block, and common return.
The greeting, reply, and payload bodies contain 638, 800, and 397 bytes.
This batch adds no data owner or import cell.

The exact frame code preserves original public words, reference callbacks, and late argument reads.
The reply constructor receives its full 4,276-byte argument packet with the native 4,288-byte cleanup.
The actual reader, string, allocation, stack-probe, and Windows atomic providers compose.
Missing lower protocol providers remain explicit declarations.
Fixture controls receive their actual native argument homes.

Private Debug and Release each pass 152 complete returned-operation groups with 17 actual origins.
Four isolated first-chance checks per configuration inspect the real Windows exception record, then stop before unwind.
Those prefixes have zero complete-operation groups.
The static ledger checks every instruction boundary and stack join, including separate catch and catch-continuation roots.

Both private 169-object component links remain unlinked at 1,040 unresolved symbols, with no removed or new symbols.
The unrecovered 591-byte worker calls this decoder at `006261A8` but does not yet pull its new archive graph.
Actual worker execution, C++ catch dispatch, unwind, handler metadata ownership, and missing lower backends remain unqualified.
The full spans, bindings, caller evidence, and test limits are in `.local/network/transport-protocol-decoder-v1`.

Both shared configurations pass 152 complete groups through seventeen actual archive origins.
Four new bodies preserve 2,226 native bytes and 713 instructions without owners or glue.
Four first-chance exception probes per configuration exit before unwind and receive zero complete-operation credit.
The shared component remains at 1,040 unresolved symbols; the worker does not yet pull this decoder graph.

## Complete worker scan and retained-channel status

The complete 591-byte Main worker `00626030` now has source, with seven connected status and expiry providers.
The eight NETWORK bodies contain 1,047 native bytes and 346 instructions.
All 56 address fields, native public words, AL-only results, signed tests, and wrapped subtractions retain their native form.
The canonical expiry predicate `0065F430` now binds the genuine reference from the prior protocol graph.
No data owner or import cell is added.

Private Debug and Release each pass 600 complete differential groups with 22 actual origins.
The actual acquire, replace, decoder, reader/string, allocation, stack-probe, and Windows critical-section/atomic providers compose.
A deletion callback changes the worker's pending replace words and input count.
The checks prove captured replacement, fresh flag and count reads, and the copied final byte.
A controlled clock callback also changes the deadline before its native late read.

The worker scans 64 records at a 796-byte stride.
The 11 record and manager views remain unowned.
Fixture storage does not establish a constructor or native array owner.
The clock and lower protocol operations remain explicit boundaries; exception dispatch and unwind remain unqualified.
No network or device backend opens, and no original image executes.

Both private 169-object component links remain unlinked at 1,040 unresolved symbols, with no removed or new symbols.
Fresh executable scans establish the internal gate/status calls, but no direct E8 call or literal pointer to the worker.
This packet does not establish application startup invocation.
The full spans, ordinary-operation checks, and limits are in `.local/network/transport-worker-backend-v1`.

Both shared configurations pass 600 complete groups through 22 actual archive origins.
Eight new bodies preserve 1,047 native bytes and 346 instructions without owners or glue.
The actual worker, status, decoder, reader, allocation, and reference graph uses real critical sections and atomic operations.
Native application invocation, the clock, lower protocol backends, and unwind remain unproved.
The component with 169 objects stays unlinked with 1,040 unresolved symbols.

## Protocol stream and result lifetime

The packet `.local/network/transport-protocol-stream-v1` adds 20 NETWORK bodies, totaling 1,111 native bytes and 409 instructions. Its complete graph covers stream growth, writes, finalization, and result ownership. Seven canonical definitions replace explicit decoder fixture controls. The audit checks all 20 complete bodies and 44 address fields. No data owner or import cell is added.

Debug and Release each pass 792 paired fixture groups through 24 actual provider origins. These comprise 600 differential worker pairs and 192 paired stream assertion groups. Each stream pair checks current and reference calls against explicit expected results. The fixture preserves native prefix truncation, ownership failure leaks, and callback changes to original public words.

The actual worker, decoder, reader, strings, reference methods, and allocation chain compose in this fixture. The lowest memory dispatcher and remaining lower protocol callbacks stay controlled. Exception handlers, C++ catch, unwind, the borrowed base virtual, and application invocation remain unqualified.

Both private 169-object component links remain unlinked at 1,040 unresolved symbols, with no added or removed names. Current shared archive checks and independent review now pass. The packet CONTRACT records all native spans, ABI obligations, and explicit boundaries.

Both shared configurations pass 792 paired fixture groups through 24 actual archive origins.
These include 600 differential worker comparisons and 192 pairs of expected-result stream assertions.
Twenty new bodies preserve 1,111 native bytes and 409 instructions without new owners.
The independent physics review passes. The component with 169 objects remains unlinked at 1,040 unresolved symbols.
Native exception handlers, safe-handler registration, unwind, and application invocation remain unqualified.

## Native protocol key setup

The packet `.local/network/transport-protocol-key-schedule-v1` adds the worker's actual key setup and block kernel. It also adds their two required string methods. The complete scope contains 1,283 bytes, 425 instructions, and 17 address fields. NETWORK receives two functions, with 986 bytes. CORE receives two functions, with 297 bytes. Seed ranges remain borrowed views, with no owner credit.

Both private configurations pass 1,000 paired groups through 26 actual provider origins. These comprise 600 differential worker pairs, 208 differential key and string pairs, and 192 paired stream assertion groups. The new cases check key limits, ownership, output overlaps, original public words, and allocation callbacks. Two separate allocation-failure prefixes check partial native state before a genuine null write. They receive zero complete-operation credit.

The string growth body includes all 231 bytes across its entry, catch, retry, and continuation code. The actual handler remains a genuine unresolved callable. Catch execution and unwind remain unqualified. Lowest allocation dispatch, the clock, and remaining lower protocol callbacks remain controlled.

Both private 169-object links remain unlinked with 1,040 unresolved symbols and no symbol-list changes. Application invocation and a working network backend remain unqualified. Shared normal archive checks remain pending.

Both shared configurations pass 1,000 paired groups through the actual worker, key schedule and string providers.
These include 808 differential groups and 192 pairs of expected-result stream assertions.
Two networking bodies and two core string bodies preserve 1,283 native bytes and 425 instructions.

The key tables remain borrowed views without owner credit. Allocation-fault prefixes receive no complete-operation credit.
The independent graphics review passes. The component with 169 objects remains unlinked at 1,040 unresolved symbols.
Native exception handlers, safe-handler registration, unwind and application invocation remain unqualified.


## Native server record storage behind the transport graph

The networking investigation qualifies one core storage owner at native `00BE1018`. Its 44 records contain 1,004 bytes each, for 44,176 bytes total. The existing aliases at `00BE11A3` and `00BE11A7` share that allocation. No function or import receives new credit.

Native context bounds, the complete record clear, and the independent counter at `00BEBCA8` establish the range. Complete operand mapping and typed-reader analysis resolve every address-like sequence. Both full archive scans show no prior owner overlap. Session storage remains unqualified and unchanged.

Private Debug and Release fixtures pass 270 assertion groups each, with four actual object origins. The checks compose real validation, indexing, clearing, and iteration providers. Immutable baseline and fresh common-archive comparisons both measure 1,040 to 1,038 unresolved symbols after adding the private owner. Exactly two record aliases disappear, with no added symbols; the component remains unlinked.

Shared Debug and Release builds now include this owner and both aliases. Each configuration passes 270 complete assertion groups through four actual providers. The common transport component now has 1,038 unresolved symbols and remains unlinked.

The independent normal review checks the exact allocation, all address classifications, and the component comparison. The source inventory remains 5,922 bodies. No function, import glue, or session storage receives new credit.

The proof and limits remain in `.local/network/transport-server-record-typed-annex-v1`. The shared checkpoint is in `.local/core/server-record-storage-v1`. Original modules never run. Complete network startup, exception unwinding, and application invocation remain unqualified.

## Readable protected-context producer

The complete producer `005C2060..005C2199` now uses C++ in `context_protected_producer.cpp`.
This conversion covers 314 native bytes and adds no function or storage-owner count.
It initializes the existing 44 records at stride `128D`.

The inline allocator retains its own atomic acquisition, unconditional fresh bucket-base read, and signed live-count loop.
Selection retains both head reads and the captured entry used for count update and lock release.
The producer then calls the two actual cell allocators.
It captures the timestamp target before publishing the second pointer and calling the clock.
After the clock, it reloads the source before writing the captured target.
The plain-pointer reload and value store precede the encoded-pointer reload and actual XOR call.

The lock entry receives the observed two cdecl words `(record+0C, 20h)` through an explicit call carrier.
The canonical one-argument lock declaration and implementation remain unchanged.
No padding object, substitute lock, or assembly bridge was added.
The two tail fields clear after the lock call.
The canonical producer declaration now returns `uint32_t` and retains complete EAX zero after all records finish.
The actual startup caller ignores this result and keeps exit registration after initialization.

Private Debug and Release compilation passes for the actual producer, native assembly baseline, real lock, and actual startup caller.
The complete baseline reconstructs all 314 original bytes after named bindings in both configurations.
Complete readable-body, callback, lock-entry packet, and caller checks pass.
Evidence is in `.local/network/protected-context-producer-readable-v1/evidence.json` and `audit.json` in the same directory.
No original or reconstructed function ran, and no shared project was built or linked.

The proof uses ordinary x86 ABI and canonical global records disjoint from the private stack.
Debug uses standard compiler stack-check and pure address helpers.
Caller cleanup occurs before the two tail stores; native cleanup follows those stores.
The two-word lock entry packet matches; physical stack residence and alignment are not identical.
Private-stack aliases, fault timing, asynchronous interference, incidental registers and flags, and backend behavior remain unqualified.
Existing pool, context, mask, and lock ownership remain unchanged.


### Protected context cleanup

`context_protected_destroy.cpp` now uses C++ for `005C21B0..005C245A`.
The complete existing body contains 683 bytes and 236 instructions.
LLVM also prints 15 separate LOCK-prefix rows for those instructions.
This conversion adds no recovered function or storage owner.
The private helper has no native-function credit.

The cleanup walks 44 contexts in reverse order.
For each context, it captures and returns cell pointers at protected-record offsets `8`, `0`, and `4`.
Each pointer read occurs after the preceding cell return completes.
It then destroys the lock at protected-record offset `12`.
The final native countdown leaves complete EAX zero, which the corrected declaration now returns.

Each cell return preserves its own signed minimum-score scan and acquisition retry loop.
The scan starts with score `0x600` and accepts only a strict signed improvement.
It reads the score again after that comparison succeeds.
The retry uses signed division for the next bucket index.
Live bucket bases and counts retain their native read positions.
Acquisition tests the current atomic increment result for zero.
The cleanup reads the old head, stores the cell as head, and reads the old count.
It then links the cell, stores the incremented count, and atomically releases the captured bucket.
This order differs from the separate free-cell provider.

Private evidence is in `.local/network/protected-context-destroy-readable-v1`.
The raw executable-byte scan found no direct near transfers to the cleanup.
The sole absolute address word is the exit-registration operand at `005C21A1`.
The actual cleanup and exit-registration units compile with `/W4 /WX` in Debug and Release.
Both exit objects bind the corrected canonical symbol.
`static_check.py` checks the complete native bytes and pinned emitted instructions.
It also checks all three native inline algorithms after private-slot and relative-branch normalization.
Static arithmetic checks cover 262,144 atomic boundary values and signed remainder boundaries.

The proof covers normal successful x86 calls and individual atomic operations.
It does not qualify full concurrency, backend lock destruction, computed indirect callers, or division-fault behavior.
Private helper frames, pending arguments, incidental registers, flags, and fault context remain outside the proof.
No original or recovered function ran. No shared project build ran.


### Protected storage lazy startup

`context_protected_pool_startup.cpp` now uses C++ for `004F67D0..004F68B1`.
The complete existing body contains 226 bytes and 62 instructions.
It adds no recovered function or storage owner.
The existing void declaration stays unchanged.

A nonzero ready BYTE returns without pool initialization.
Otherwise, the body stores cell width four, the backing pointer, and bucket count five, in that order.
Each bucket receives lock `-1`, head zero, and count zero, in that order.
The body reloads the bucket base before each store and reloads the count before each signed loop decision.
It then captures the width and uses signed division to calculate the wrapping end address.
The cell loop links 1,521 DWORD cells across five buckets.
Each iteration reloads the head base, insertion base, count base, width, and bucket count at their native positions.
The ready BYTE is set before the clock call.
Only the low clock DWORD is stored in the mask.

Private evidence is in `.local/network/protected-storage-startup-readable-v1`.
The raw executable-byte scan found eight direct calls and no absolute pointer words.
Every retained continuation reaches `004F6900` without an EAX, AX, AL, or AH read.
That allocator overwrites EAX at `004F6906` before its first EAX read.
Thus, those callers do not consume this void provider's incidental EAX residue.
The already-ready path's complete EAX value remains unqualified.

The actual startup and context-record caller compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks the full native span, actual objects, canonical caller binding, and residue contexts.
`trace.py` compares ordered native and emitted memory accesses with an opaque clock summary.
Nine cases per configuration cover ready values zero, one, and `0xFE`, with three clock words.
Each initialization trace matches all 15,253 public-memory and call events, plus final storage, ready, and mask values.

The proof uses normal successful x86 call rules and excludes external concurrent mutation.
Private frames, incidental registers, flags, faults, and computed indirect callers remain outside the proof.
No original or recovered function ran. No shared project build ran.


### Protected integer-cell relocation

`context_protected_relocate.cpp` now uses C++ for `0051C5D0..0051C849`.
The complete existing body contains 634 bytes and 195 instructions.
LLVM also prints eight separate LOCK-prefix rows for those instructions.
This conversion adds no recovered function or storage owner.
The canonical pointer-return declaration stays unchanged.

The body retains its own lazy pool initialization and key-refill call.
It reads the old-cell pointer from the actual public argument home after that call.
It then captures the old DWORD value before any allocation or release operation.
The inline allocator keeps its own bucket scans, three head reads on success, and late base/count reads.
The release scan keeps signed strict score comparisons, a second score read, and signed retry division.
Each atomic address is written to and read from the actual incoming argument home.

The release path links the old cell before storing it as the bucket head.
Its head, count, and release addresses retain their separate native base reads.
The final atomic release occurs before the captured value is written into the replacement cell.
The complete replacement pointer returns in EAX, and the function removes four argument bytes.
An empty inline allocation still reaches that final replacement write.
Its fault behavior is outside the normal-call proof.

Private evidence is in `.local/network/protected-cell-relocation-readable-v1`.
The raw executable-byte scan found 63 direct calls and no absolute pointer words.
Every retained continuation immediately stores complete EAX into record offset zero, four, or eight.
Nine linear native regions anchored at catalog entries confirm all call instruction alignments.
Some caller function bounds are absent from the catalog and remain unqualified.
The existing pointer-return symbols in C++, headers, and MASM stay unchanged.

The actual provider and context-receive caller compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks the full native bytes, actual objects, fresh emitted code, and canonical caller bindings.
The ordered static CFG traces match 290 cases per configuration.
Cases include lazy key callbacks, public-home replacement, busy or empty first buckets, score ties, negative scores, and acquisition retries.
They also include scheduled bucket-base changes, late count changes, old/new cell aliases, and different captured DWORD values.
Public-home effects, atomic events, memory order, returned pointer, and returned value match in those cases.

The trace uses opaque key-refill and address-helper summaries with normal successful x86 call rules.
Scheduled atomic cases check read positions; they do not prove whole-system concurrency or backend behavior.
Private frames, pending aliases, incidental registers, flags, fault context, and computed indirect callers remain outside the proof.
No original or recovered function ran. No shared project build ran.

## Readable protected-value XOR

The existing `xor_bytes_00425e80` now uses C++ in `context_protected_xor.cpp`.
Its complete Main span `00425E80..00425ED7` contains 88 bytes and 42 instructions.
It captures the actual right, left, count, and output homes in native order before any copied store.
A signed count comparison selects the original DWORD path; high-bit counts retain the byte-only path.
Each loop reads left, reads right, then writes output at the native width.
Unaligned and overlapping copies remain sequential, and all cursor arithmetic wraps as DWORD arithmetic.

The declaration now returns the complete native end pointer: captured output plus count modulo `2^32` when execution completes.
Argument cleanup remains 16 bytes.
The current provider and established session XOR clone have identical 266-byte emitted bodies in both configurations.
The two original 88-byte native bodies also match exactly.
The clone remains a separate existing provider.

Two MASM files now reference the corrected pointer-return symbol directly.
The core file has 30 corrected call bindings; the graphics file has one.
Their executable bytes and other bindings match private baseline assemblies.
No adapter or new owner is added.
All twelve real current C++ caller units compile against the corrected symbol in both configurations.

Private evidence is in `.local/network/protected-xor-readable-v1`.
It includes 38 private compilations, full native and actual bodies, caller objects, and baseline comparisons.
C++ compilations use `/W4 /WX`; one existing local-shadow warning is suppressed only for the unchanged recorded-model startup caller.
The ordered static checker covers 426 complete cases and three high-count prefixes per configuration.
It checks zero length, mixed widths, overlaps, unaligned storage, public-home overwrites, and wrapped addresses.
The all-count return argument uses the exact loop recurrence; high-count prefixes do not claim completed huge copies.

The native scan records 108 direct transfers, twenty retained caller rows, and no absolute pointer-word references.
Twenty catalog-anchored linear regions verify those call decodings and retain every continuation.
Missing caller bounds in extended regions remain unqualified.
This converts one complete existing body and adds no function, caller, or data owner credit.

The proof requires normal MSVC x86 ABI and valid public memory disjoint from private frames.
Fault context, asynchronous observation, concurrency, private aliases, incidental registers, and unseen callers remain unqualified.
No original or recovered function ran. No shared project build, link, or upload ran.

### Protected float store: 0051C3F0

Recovered the complete 476-byte store in `context_protected_store_float.cpp` as readable C++. The return remains double in ST0 with RET4. The code preserves the cached input pointer, live argument-home reuse, callback reads and relocation publication order. Both actual objects use one late FLD DWORD after unlocking.

Two narrow fault-loop fixes test the captured low clock result: `005C269C..005C26A9` and `005CDD0F..005CDD1C`. These fixes add no complete-body recovery credit. Their previous C++ loops reread the public fault global.

Private evidence: `.local/network/protected-float-store-readable-v1/`. The complete 476-byte baseline matches native bytes after symbol relocation. Debug/Release objects contain 774/480 bytes. Ordered static checks pass 3,072 cases per configuration. All 45 scanned native calls discard ST0; their continuation paths do not explicitly consume inherited EAX before replacement or an ordinary ABI boundary. Nine catalog-anchored regions and seven actual caller units per configuration retain the genuine double contract.

There are 34 final private objects and 36 performed compiler invocations, including two caller refreshes. The scoped CMake policy is IA32/precise with a frame pointer. Other floating policies remain unchanged. No target execution, shared build, link or upload occurred.

The return uses the same FLD32 primitive on the same late bits. Numeric and exception-class claims assume an empty x87 stack, masked exceptions and no pending unmasked exception. Private frames, complete FPU status, faults, asynchronous state, allocation failure and concurrency remain outside this proof. The packet records the full scope and caller-boundary limits.

### Protocol reader values: 00651630, 00651640, 00651650

Converted three complete wrappers in `protocol_buffer_reader_frames.cpp` to readable C++: 10, 11 and 10 native bytes. Each calls the genuine byte-taking provider, then performs one volatile BYTE, WORD or DWORD read. Byte and word returns preserve the pointer's upper 24 or 16 bits. The existing DWORD declarations remain unchanged.

Private evidence: `.local/network/protocol-reader-values-readable-v1/`. Baseline objects match all 31 native bytes. Other functions in the actual unit retain identical code and relocations. The complete retained take provider also matches its 252 native bytes. Debug emits 54/56/37 bytes; Release emits 20/21/10 bytes.

Eight final private objects cover provider, baseline and two real caller units. The final commands retain the existing frame-pointer and function-section policy. There were 18 compiler attempts, including warning-only failures and initial objects before explicit policy alignment. No source policy or CMake change was required.

Static per-bit checks prove the full result for every pointer and loaded-data bit. They also check original ECX/EDX forwarding, the size packet and the post-call read width. All 381 scanned native direct sites decode in 41 catalog-anchored regions. Eight actual caller bindings per configuration retain the canonical declarations.

The proof assumes ordinary successful x86 calls and valid memory. Private frames, fault timing, exception context, concurrency and asynchronous state remain outside its scope. The retained take provider keeps its genuine exception implementation. No game or recovered function ran. No shared build, link or upload occurred.

### Protocol stream growth: 00658D10

Converted the complete 91-byte growth provider to readable C++ in `protocol_stream_frames.cpp`. It captures requested size before capacity. After allocation, it reads the live count and source. It copies sequential DWORDs, then BYTEs, with unsigned address wrap. Forward overlap keeps its native behavior.

The code reads the old allocation after copying. After deletion, it reloads the actual public size home. It publishes allocation, data pointer and capacity in that order. The complete DWORD return uses this late size; the no-growth path returns the initial requested size.

Private evidence: `.local/network/protocol-stream-grow-readable-v1/`. Baseline objects match all 91 bytes and 38 native instructions. Actual Debug/Release bodies contain 314/143 bytes. Other functions in the edited unit retain identical code and relocations. Genuine ensure48/append59 and allocator29/delete18 dependencies match their native spans.

Ten private compilations pass. Ordered static checks pass 719 cases per configuration, including overlap, callback changes, public-home overwrite and wrapped addresses. An unsigned count decomposition and per-iteration argument cover the complete copy loops. Eight raw native transfers decode in six catalog-anchored regions.

The proof assumes normal successful x86 calls, clear DF and valid memory. Incidental ECX/EDX/flags, private frames, pending allocator-packet residence, alignment identity, faults, concurrency and asynchronous state are excluded. No header, CMake or floating policy changed. No game or recovered function ran. No shared build, link or upload occurred.

### Protocol stream append: 00658DB0

Converted the complete 59-byte append provider to readable C++ in `protocol_stream_frames.cpp`. It captures count before ensuring capacity. After that call, it reads data, length and the actual source-pointer home in native order. Sequential DWORD and BYTE copies preserve forward overlap and unsigned address wrap.

After copying, it reloads length, adds the cached count and publishes the full DWORD result. EAX and RET8 retain the existing contract. Copies can overwrite either argument home or the length field without losing the required captures and reloads.

Private evidence: `.local/network/protocol-stream-append-readable-v1/`. Both baselines match all 59 bytes and 27 native instructions. Debug/Release bodies contain 259/94 bytes. Thirteen other functions retain identical code and relocations, including the recovered growth provider. Genuine ensure and scalar-write wrappers retain their native bindings.

Ten private compilations pass under the existing source policy. Ordered static checks pass 1,446 cases per configuration. A count decomposition and per-step argument cover the complete copy loops. Thirty-six raw native calls decode in twenty-four catalog-anchored regions. Six actual caller bindings per configuration retain the canonical declaration. Five unbound private PDB files were removed from this packet.

The scope assumes normal successful flat x86 calls, clear DF and valid memory. Incidental registers/flags, private frames, pending packets, faults, timing, concurrency and asynchronous state remain excluded. This conversion keeps the existing headers and compiler policies. No original or recovered function ran. No shared build, archive, link, upload or commit occurred.

### Scalar stream writers: 00658E40, 00658E70, 00658E80, 00658EA0

Converted three 15-byte scalar writers and the complete 59-byte width dispatcher to readable C++. Each scalar writer passes its actual incoming value-home address to the recovered append provider. One, two or four bytes remain available for reading after capacity growth. Full EAX results and RET4 remain intact.

The dispatcher captures the full selector DWORD before masking its low byte. Supported widths one, two and four then read the value home and call the genuine scalar writer. The two-byte branch also forwards that value in EDX. Unsupported widths read no value and return the low byte minus four with DWORD wrapping and RET8.

Private evidence: `.local/network/protocol-stream-scalars-readable-v1/`. Baselines match all 104 native bytes. Debug emits 44/44/44/190 bytes and Release emits 21/21/21/98 bytes. Ten other unit bodies keep identical code and relocations, including append and growth.

Static checks pass 240 cases per scalar and 2,768 dispatcher cases per configuration. All 256 low selectors are covered, along with full return values, callback packets and live source-home mutations. Twenty compiler invocations produced ten final objects after correcting a narrowed Release selector read. Five unbound private PDB files were removed from this packet.

The native scan records 319 direct transfers in sixty catalog-anchored regions. Headers, root CMake policies and existing owners remain unchanged by this conversion. Ordinary successful x86 calls and valid memory are assumed. Private frames, pending packets, incidental registers/flags, faults, timing and concurrency remain excluded.

### Protocol string writer at 00658EE0

The complete Main function `00658EE0..00658F14` now uses readable C++ in `protocol_stream_frames.cpp`. This converts one existing 53-byte body and adds no owner. The writer captures the selector home before the string home, then reads the first length DWORD.

The genuine width dispatcher publishes that length. The writer then reloads length and data from the captured string pointer. A null data pointer selects the existing fallback at `006FC5F8`. The genuine append provider returns the complete DWORD result, with RET8.

Six private Debug and Release compilations pass. Both baseline bodies match all 53 native bytes after canonical relocation. Actual bodies contain 139 and 68 bytes. Thirteen other unit bodies and the complete retained caller preserve their code and relocations. All 57 native direct call sites decode from 21 catalog anchors.

Static comparison passes 2,208 cases per configuration, including callback mutations, public-home aliases, null data and raw DWORD values. Native append inherits different incidental EDX bits, but its genuine ensure provider overwrites EDX before functional use. Private frames, pending packets, alignment, faults, concurrency and backend closure remain outside the proof. Evidence is in `.local/network/protocol-stream-string-readable-v1/evidence.json`. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol result constructors at 0064DEF0 and 0064DFA0

Two complete Main constructors now use readable C++ in `protocol_stream_result_frames.cpp`. Their spans are `0064DEF0..0064DF7F` and `0064DFA0..0064DFCD`, with 144 and 46 bytes. This adds two existing conversions and no owner. The base constructor preserves raw mode bytes, public input order and field publication order.

Copy mode captures length before allocation and reloads source after publishing data and length. It preserves forward DWORD copies followed by BYTE copies. The owned wrapper preserves home capture order, wrapping data arithmetic and its observed EDX packet. Both constructors return the complete original receiver with RET12.

Native unwind metadata leads through `006DEB60` to the table-only cleanup at `0062BF40`. An active scope guard restores the same base table during unwinding, then disarms on normal completion. Both compiled configurations have one unwind state and no catch handlers. Private registration layouts, structured faults and exception runtime internals remain unqualified.

Ten private compilations produced eight final Debug and Release objects. Baseline constructors match all 190 native bytes. Four sibling bodies and the complete retained caller preserve their code and relocations. Static comparison passes 3,850 base cases and 256 owned cases per configuration. The native audit binds 28 direct transfers across 21 catalog entries.

Evidence is in `.local/network/protocol-result-constructors-readable-v1/evidence.json`. The proof uses normal ABI and genuine allocator and exception runtime contracts. Private frames, pending packets, alignment, faults, concurrency and backend closure remain outside the proof. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol result lifetime at 0064DF80 and related entries

Four complete lifetime methods now use readable C++ in `protocol_stream_result_frames.cpp`. Their spans are `0064DF80..0064DF9C`, `0064DFF0..0064E013`, `0064DFD0..0064DFED`, and `0064DE40..0064DE5D`. This adds 125 native bytes and four existing conversions. The two constructors and their three private compiler helpers preserve their code and relocations.

The base destructor preserves its full raw EAX result from the genuine 18-byte free helper. A local typed view is incompatible with the shared void declaration and pins the verified MSVC x86 call boundary. Compiler, flags, helper or backend changes require that proof again. The owned destructor clears data after releasing its captured allocation, then returns the base null-free result zero.

Deleting wrappers read the actual flag BYTE after destruction and return the complete receiver with RET4. The lifetime methods add no catches or unwind cleanup. Eight private Debug and Release compilations pass. All 125 native baseline bytes match after canonical relocation. The whole current stream caller remains unchanged.

Static comparison passes 3,072 cases per method and configuration, including raw returns, late flag mutations, public-home aliases and exceptional prefixes. The audit binds three internal direct transfers and two original deleting-table pointer cells. Backend closure, private frames, pending packets, alignment, faults and concurrency remain unqualified. Evidence is in `.local/network/protocol-result-lifetime-readable-v1/evidence.json`. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol stream result finalizer at 00659070

The complete Main function `00659070..0065919E` now uses readable C++ in `protocol_stream_frames.cpp`. This converts 303 native bytes and one existing body, without a new owner. Prefix handling preserves raw BYTE, WORD and DWORD stores. The long width-two sentinel store precedes its include-flag read.

The actual second public home first supplies the mode BYTE, then receives the allocator result DWORD. Owned mode captures the original allocation before detaching stream storage. Genuine result constructors receive the captured prefix data and length. A nonnull result receives the real atomic import call. The function reloads the first home, publishes the result and returns that complete output pointer with RET8.

Both native unwind states free the late allocation DWORD from the second public home. One C++ scope guard preserves that action with no catch interception. It arms after allocation publication, disarms after normal output publication, and uses `noexcept(false)`. Secondary exceptions and runtime internals remain unqualified.

Fourteen private compilations produced twelve final Debug and Release objects. All 303 baseline bytes match native after canonical relocation. Actual bodies contain 646 and 372 bytes. Thirteen neighboring providers and the complete result and worker units preserve code and relocations. Static comparison passes 6,096 cases per configuration and the audit binds 58 native direct sites.

Evidence is in `.local/network/protocol-stream-finalize-readable-v1/evidence.json`. Existing backend contracts, private frames, pending packets, faults, asynchronous state and concurrency remain outside the proof. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol stream lifetime at 00658C00 and related entries

Four complete stream lifetime methods now use readable C++ in `protocol_stream_frames.cpp`. Their spans are `00658C00..00658C0C`, `00658C10..00658C3B`, `00658C60..00658C70`, and `00658C40..00658C5D`. This converts 104 native bytes and four existing bodies, without a new owner.

Construction captures the second home BYTE before clearing ownership and data. It reads the first home BYTE afterward, then publishes include, table and width before the genuine reset. Raw BYTE values and the full receiver return remain intact. Detach clears ownership before data and invokes the same reset.

Destruction captures allocation before publishing the table and returns the genuine free helper's full EAX. Its local typed view pins the verified MSVC x86 call despite the shared void declaration. Compiler, flags, helper or backend changes require renewed emitted proof. The deleting wrapper reads the actual flag BYTE after destruction and returns the full receiver with RET4.

Eight private Debug and Release compilations pass. All 104 baseline bytes match native after canonical relocation. Thirteen neighboring bodies, existing finalizer unwind metadata and the complete worker caller preserve code and relocations. Static comparison passes 2,464 cases per body and configuration, including late home mutations and exceptional prefixes. The audit binds 354 native direct transfers and the original deleting-table entry.

Evidence is in `.local/network/protocol-stream-lifetime-readable-v1/evidence.json`. The converted methods add no catches or cleanup actions. Reset call alignment differs from native and receives no identity claim. Backend closure, private frames, pending packets, incidental registers, faults, exception context and concurrency remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol cipher block at 0069F100

The complete Main provider `0069F100..0069F1DE` now uses readable C++ in `protocol_cipher_key_frames.cpp`. This converts 223 native bytes and one existing body, without a new owner. It preserves sixteen integer rounds and raw DWORD wrapping.

The original input homes become live right and left scratch words. Each half-round retains its native BYTE reads and asymmetric table access order. Both output homes are captured before the ordered DWORD stores. The final left word returns in full EAX with RET16. No callback, catch handler or cleanup action is added.

Six private Debug and Release compilations pass. Both baseline bodies match all 223 native bytes after canonical relocation. Actual bodies contain 601 and 299 bytes. The genuine 763-byte key initializer and the complete worker unit preserve code and relocations. Its five native block calls retain the canonical return declaration.

Static comparison passes 512 cases per configuration, including public-home aliases, table overlap, buffer overlap and wrapping addresses. All 69 native instructions and every functional emitted instruction are reached. Evidence is in `.local/network/protocol-cipher-block-readable-v1/evidence.json`. Private frames, pending packets, incidental registers, faults, asynchronous state, concurrency and dynamic closure remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Protocol key initializer at 0069EE00

The complete Main provider `0069EE00..0069F0FA` now uses readable C++ in `protocol_cipher_key_frames.cpp`. This converts 763 native bytes and one existing body, without a new owner. The initial signed length gate, forward seed copies and per-byte original-home reloads remain intact.

Expansion calls the genuine cipher block 521 times and preserves the ordered key snapshot. The function reloads length before publishing ready, then retains the native string reference, capacity, reset, growth and copy paths. Copies remain forward BYTE operations with late input and data reloads. Failure returns full DWORD zero, while success preserves native upper24 bits and AL1 with RET8.

Twelve private compilations pass, including the actual string, free and error providers. Both initializer baselines match all 763 native bytes. Actual bodies contain 1,455 and 683 bytes. The accepted cipher block and complete worker unit preserve code and relocations. The converted initializer adds no catch, unwind cleanup or noexcept promise.

Static checks cover six invalid lengths and two complete valid expansions per configuration. Twenty-three exact continuation fixtures separately check late string states, overlapping copies, raw returns and exceptional prefixes. A reference-read probe checks a defensive branch without claiming physical path reachability or asynchronous behavior. All 244 native instructions are represented across these checks. The audit binds eight native direct sites.

Evidence is in `.local/network/protocol-key-initialize-readable-v1/evidence.json`. The raw free return uses the existing pinned MSVC x86 typed view and requires renewed proof after compiler or helper changes. Existing backend contracts, private frames, pending packets, faults, secondary exceptions, concurrency and dynamic closure remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Session send availability at 005C2E40

The complete Main provider `005C2E40..005C2E94` now uses readable C++ in `session_queue_send.cpp`. This converts 85 native bytes and one existing body, without a new owner. It captures context before the state call and reads the pending DWORD afterward.

Capacity, packet slots, ring usage and reserved slots retain their native call order and captured values. Used and reserved add with DWORD wrapping before the signed comparison. The selected subtraction also wraps and preserves every EAX bit, including possible negative signed results. Rejected gates return full zero with plain RET.

Fourteen private Debug and Release compilations pass, including all four named external caller units and the current runtime bridge. Both baselines match all 85 native bytes. Actual bodies contain 184 and 91 bytes. The 165-byte enqueue sibling preserves code and relocations. The native audit binds eighteen direct sites in eight retained regions.

Static comparison passes 4,860 cases per configuration, including late callback mutations and 324 exceptional prefixes. All 38 native instructions and every actual functional instruction are represented. Debug retains its standard balanced-stack RTC hook, whose implementation and failure path remain unqualified. Evidence is in `.local/network/session-send-available-readable-v1/evidence.json`.

Existing helper contracts, runtime bridge internals, private frames, pending packets, faults, asynchronous state, concurrency and dynamic closure remain outside the proof. Opaque helper probes do not establish physical backend reachability. No target code ran, and no shared build, link, upload or commit occurred.

### Receive-queue usage at 005C2EA0

The complete Main provider `005C2EA0..005C2EB1` now uses readable C++ in `session_queue_receive.cpp`. This converts eighteen native bytes and one existing body, without a new owner. The original context home is read once and receives exactly one wrapping context plus 11F9 publication.

The real original and current ring-used paths read descriptor capacity, tail and head in order. Their signed comparison and DWORD wrapping preserve the complete EAX result. Formal argument-value transport is normalized only after asserting the identical published ring pointer. Descriptor reads remain exact even when the descriptor head overlaps the original home.

Physical argument residence and formal-read counts receive no identity claim. These backend paths expose no private argument address and contain no application callback or descriptor mutation after capture. This qualification does not extend to mutable-home tails such as `ensure_protocol_stream_00658ca0`. Debug uses the ordinary balanced-stack RTC hook contract, without a runtime implementation or failure-path claim.

Sixteen private compilations produced twelve final objects, two archived superseded providers and two private parameter candidates. Both native baselines match all eighteen bytes. Final bodies contain 54 and 23 bytes. Three native siblings and ten original supporting snapshots remain unchanged. The audit binds twelve direct sites in three retained regions.

Static comparison passes 1,080 cases per configuration with complete original and actual backend graphs and a scalar answer. Evidence is in `.local/network/session-receive-used-readable-v1/evidence.json`. Private frames, pending packets, faults, asynchronous state, concurrency, loader interposition and dynamic closure remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Session-result grid queries at 00539D90 and 00539DB0

The complete Main methods `00539D90..00539DAD` and `00539DB0..00539DC1` now use readable C++ in `session_results_table_methods.cpp`. This converts two existing bodies and 48 native bytes, without new bodies or owners. Both methods retain their existing pointer-return declarations.

The indexed query reads the actual index home after the callback at table offset 0x34. A match returns the captured receiver plus 10332 with DWORD wrapping. A mismatch returns full zero and RET4. The current query captures the receiver table once before its first call. After that callback, it reads offset 0x2C from that captured table and forwards the complete index and pointer result.

Both genuine result tables publish these methods and the existing session-index callback. Its native phase query overwrites incoming EAX before use, then the index provider loads its result. The known second callback also overwrites incoming EAX before use. Unknown dynamic callbacks retain ordinary calling-convention assumptions, without inherited-register or private-packet guarantees.

Eight private compilations produced six C++ objects and two table objects, with no failed or superseded attempts. Both baselines match all 48 native bytes. Actual method sizes are 108 and 126 bytes in Debug, and 36 and 22 bytes in Release. Fifteen sibling bodies retain their code and relocations. Both complete 23-slot tables match native words after canonical symbol binding.

Static comparison passes 720 cases per method and configuration, with a separate scalar oracle and complete functional instruction coverage. Abstract callback mutations check late homes, receiver-table replacement, captured-table cell changes, overlapping public words and complete pointer returns. These mutations do not claim reachability through the fixed session-index callback. Four native pointer cells provide integration evidence, without direct native call sites or named C++ callers.

Evidence is in `.local/network/session-result-grid-readable-v1/evidence.json`. Debug RTC hooks use the normal balanced-stack contract, without an implementation or failure-path claim. Private frames, pending packets, physical argument residence, faults, asynchronous state, concurrency and unknown computed consumers remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Session-result context flags at 00539DD0

The complete Main method `00539DD0..00539DFD` now uses readable C++ in `session_results_table_methods.cpp`. This converts one existing body and 46 native bytes, without new bodies or owners. Its declaration now returns a pointer instead of void. Three decorated assembly references use the corrected symbol directly.

The method reads the original index home once before any byte store. Receiver and index add with DWORD wrapping. Nine byte stores start at offset 0x29276 and advance by 0x30. Stores at offsets 0x29426 and 0x290C6 follow in that order. The complete EAX result is the wrapped receiver plus index plus 0x29426, with RET4.

Six private compilations produced four C++ objects and two table objects, with no failed or superseded attempts. Both baselines match all 46 native bytes. Actual bodies contain 98 Debug bytes and 46 Release bytes. Sixteen sibling bodies retain their code and relocations. This includes both unchanged five-byte forwarding tails and the accepted grid methods.

Both existing readonly 23-slot result tables retain every native word after canonical symbol binding. Their slot four publishes the corrected provider. Slots five and six retain the original forwarding tails, which preserve the receiver and original index home. Six original pointer cells connect these three entries, without direct native calls or named C++ callers. No extra tail or table recovery credit follows.

Static comparison passes 288 cases per configuration with a separate eleven-store scalar oracle. Cases include high-bit indices, wrapped addresses and each store overlapping each byte of the original index home. Every native and actual functional instruction is represented. Recursive source and header hashes match before and after compilation. The changed method contains no call, callback, cleanup guard or catch.

Evidence is in `.local/network/session-result-clear-flags-readable-v1/evidence.json`. Private frames, incidental registers and flags, faults, unwind context, asynchronous state, concurrency and unknown computed consumers remain unqualified. Synthetic wrapped addresses establish access order without physical mapping credit. No target code ran, and no shared build, link, upload or commit occurred.

### Session-result archive transfer at 005BFCA0

The complete Main method `005BFCA0..005BFD45` now uses readable C++ in `session_result_archive.cpp`. This converts one existing body and 166 native bytes, without a new owner or header change. It captures the archive home once before all five transfer calls. Each full DWORD result gates the next fixed range. Failure releases the captured receiver before acquiring the background service.

The publication value is selected before acquire and remains live until the real setter. Success publishes the original receiver, while failure publishes null. The complete return is zero or one with RET4. Acquire itself does not read or address the older pending word. The setter reads its formal pointer once before the public store.

Ordinary setter value transport crosses different private packets. Physical packet residence and alignment receive no identity claim. The allocator also receives a private output-cell address. Native acquire seeds that cell from ECX, while the current getter initializes it to zero. This proof assumes successful allocation publishes the cell and excludes backend observations of private addresses or prior contents.

Debug acquire passes its frame base to the existing runtime guard helper. The pinned metadata describes one four-byte local and two negative guard locations. The retained helper's normal path reads those guards, not the older pending word. Guard corruption, runtime reporting and failure paths remain unqualified. No padding, adapter, catch or cleanup guard was added.

Sixteen private compilations produced twelve C++ objects and four assembly objects, with no failed or superseded attempts. Both baselines match all 166 native bytes. Actual bodies contain 286 Debug bytes and 247 Release bytes. Two sibling bodies retain their code and relocations. The existing three-slot readonly table and 24-byte name match native data.

Both six-byte import jumps match native after binding their original import slots. The real constructor publishes this table, and the compiled RTS driver retains its virtual callback packets. All 741 driver opcode bytes match outside relocations, and nineteen address-based targets match. Three string-copy aliases remain unqualified. These dependencies receive no new recovery credit.

Coupled static checks pass 900 completed cases and 612 null-service prefixes per configuration. Each prefix stops before the attempted store at address 0x37 and makes no completion or fault-context claim. Every reachable transfer, acquire, initializer, setter and selected bridge instruction is represented. One dead Debug alignment instruction is excluded. A separate scalar oracle checks ordered public effects and the full return.

Evidence is in `.local/network/session-result-archive-transfer-readable-v1/evidence.json`. Archive, release and allocator backends remain opaque ordinary API boundaries. Backend validity, private frames, pending packets, incidental registers, faults, unwind context, asynchronous state, concurrency and dynamic consumers remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Recorded grid chunk at 005446F0

The complete Main provider `005446F0..0054478D` now uses readable C++ in `recording_grid_archive_frames.cpp`. This converts one existing body and 158 native bytes, without new bodies, owners or declarations. Its four original argument homes remain output cells. The file value and initial row width are captured before the header call.

Header outputs use homes zero, one and two. The integer read then overwrites home three with the row index. Payload, index and current descriptor count are read before the wrapped payload subtraction is published to home two. That store precedes the signed index gate. Negative indices retain the native signed behavior.

The read size uses the signed minimum of remaining payload and captured row width. Fresh stride and base fields determine the destination with DWORD wrapping. After the read callback, home two is read again for the signed seek gate. Callback mutations and descriptor aliases remain observable. Every completed return is the full DWORD zero or one with RET16.

Fourteen private compilations produced twelve C++ objects and two assembly objects, without failed, superseded or probe attempts. Both baselines match all 158 native bytes after original import binding. Actual providers contain 360 bytes in each configuration. Four sibling bodies and the genuine 30-byte callback wrapper retain their code and relocations. Recursive repository include hashes match before and after compilation.

The existing RTS peek, header, parser and dispatcher bodies match their native bytes. Their five-word callback packets reach the retained wrapper. The native table cell at `0074C860` also points to that wrapper. Its table has an existing source declaration, without a recovered storage definition. No table owner, dependency or final-link credit follows.

The existing seek provider contains 101 compiled bytes against 114 native bytes. Its 29 nonpadding instructions match after branch and encoding normalization. This is an instruction-graph claim, without byte identity. Original Main import tails and current direct RTS calls establish logical API identity only. Backend state, import interposition and physical argument residence remain unqualified.

Static comparison passes 13,920 completed cases per configuration, with a separate scalar oracle. Every native and actual provider instruction is represented. Cases cover signed extremes, wrapped arithmetic, descriptor aliases and callback changes to public homes. All four original home addresses and public effects remain strict. Backend summaries do not establish complete file or parser behavior.

Evidence is in `.local/network/recorded-grid-chunk-readable-v1/evidence.json`. The proof uses the pinned x86 compiler and original-home intrinsic, without a portable frame-layout claim. Private frames, incidental registers, faults, unwinding context, asynchronous state, concurrency and unknown computed consumers remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

### Recorded grid read at 005445E0

The complete Main provider `005445E0..00544660` now uses readable C++ in `recording_grid_archive_frames.cpp`. This converts one existing body and 129 native bytes, without new bodies, owners or declarations. It resets the grid before reading the original input home. The captured file-cell pointer remains fixed, while its file word is read twice on the successful path.

The private peek cells retain the identifier, size and flags offsets. Successful peek projections publish the identifier before its comparison. Clear precedes the second file-word read and the parser call. Successful parsing triggers recompute. Every path then reads the original output home late and stores a complete DWORD zero or one.

The canonical interface remains void, without incidental EAX equality. Both known unit callers retain native bytes. The direct wrapper overwrites EAX from its output cell. The action uses the genuine void scheduler callback contract. Its synchronous route reaches the wrapper overwrite, while queued service reaches a concrete full EAX definition.

A raw scan also finds the native call at `00504138`. Its continuation immediately replaces EAX from a stack cell. Only this bounded context is recorded, without complete caller recovery credit. Known Debug and Release scheduler continuations are checked through real instructions. Calls alone never count as register definitions.

Eighteen private compilations produced sixteen C++ objects and two assembly objects, without failed, superseded or probe attempts. Both baselines match all 129 native bytes after original import binding. Actual providers contain 237 bytes in each configuration. Four siblings remain unchanged, including the accepted 158-byte chunk reader. Existing peek, parser and dispatcher bodies match complete native bytes.

The private array retains the compiler's security-cookie check. Existing Debug and Release cookie objects supply the normal success path. The proof requires stable cookie state and bounded output writes. Corruption, reporting, private frame observations and failure paths remain unqualified. No compiler flags were relaxed, and no runtime object was extracted.

Static comparison passes 3,024 completed cases per configuration, with a separate scalar oracle. Every native and actual provider instruction is represented. Cases mutate public homes, the captured file cell and output aliases at each dependency call. Private output-base addresses and old contents are excluded from the ordinary API projection. All original application home and file-cell effects remain strict.

Evidence is in `.local/network/recorded-grid-read-readable-v1/evidence.json`. Dependencies remain opaque normal API projections, without new helper or backend recovery credit. The borrowed native parser table still has no recovered source storage owner. Private packets, faults, unwind context, asynchronous state, concurrency and unknown computed consumers remain unqualified. No target code ran, and no shared build, link, upload or commit occurred.

## Recorded grid dispatch pair

Main `00544670..005446C8` and `005446D0..005446E4` contain 110 bytes and 38 instructions. Both complete bodies now use readable C++ in the existing archive unit. The wrapper returns its complete output DWORD with RET4. The action retains its void interface and cdecl return. No body, owner or backend was added.

The foreground path forwards the actual original input-home address. The background path captures that home's value after the background predicate. Its private packet contains output, captured input and captured receiver in three adjacent DWORDs. The action reads its second home before its first home, then reads input before receiver. It passes the exact output pointer in EDX and on the stack.

Both actual configurations contain a 150-byte wrapper and a 90-byte action. Eighteen C++ and two assembly compiles succeeded once each. All twenty objects remain final, with no failed or superseded compiles. Recursive repository headers match before and after compilation. Three sibling bodies and the genuine 77-byte caller remain unchanged.

The decoded graphs match a separate scalar schedule for 672 completed cases per configuration. Every new native and current instruction is reached. The accepted read body supplies an opaque output-publication contract without new dependency credit. The normal request projection executes the actual action graph once. Scheduler global pointer bits, thread topology and physical private packets remain unqualified.

The foreground dummy EDX differs only where the complete genuine body cannot observe it. Native reset overwrites EDX first, and the current body never reads or exposes its initial EDX spill. Concrete scheduler continuations close incidental action EAX, without claiming arbitrary callback closure. Stable cookie success and balanced-stack runtime checks remain assumptions. Faults, private frames, asynchronous effects and backend equivalence remain outside this proof.

Evidence is in `.local/network/recorded-grid-dispatch-readable-v1/evidence.json`. No original or recovered function ran. No project build, archive, link, upload or commit occurred.

## Context packet enqueue

Main `005C2EC0..005C2F64` contains 165 bytes and 62 instructions. The complete existing provider now uses readable C++ in `session_queue_send.cpp`. Its void interface and cdecl return remain unchanged. No provider, helper or storage owner was added.

The initial signed count gate precedes the context-home read. Each iteration reloads the packet-base home before wrapped index arithmetic. Type 32 reads its extra count before the capacity call. It rereads the packet WORD after the optional ring write before advancing the index. Other types retain two separate type calls, and every iteration ends with a fresh count-home read.

Both actual configurations contain 309 bytes and 102 instructions. Twenty private C++ compiles succeeded, retaining eighteen final objects and two initial provider snapshots. The initial comment omitted the final RET from its stated span. Correcting that comment changed neither provider bytes nor relocation identities. Recursive repository headers remain unchanged across compilation.

The instruction model passes 10,290 completed cases per configuration. Two large-count prefixes stop after 96 public events without completion credit. Every native and current root instruction is reached. All direct root home and WORD reads remain ordered public events. Packet-type, capacity and ring-write dependencies use explicit ordinary API summaries without new backend credit.

The raw scan finds thirteen native calls and no target pointer words. Concrete caller paths either overwrite full EAX or return through three known void providers. Calls alone are not register kills. Four genuine caller units contain six Debug and eight Release canonical bindings. Existing Release inlining accounts for the extra bindings.

The original ring import resolves RTS `ringbufWrite` at `10012C20`. The current source bridge reaches the existing provider through a different call graph. Debug packet-type code also uses memcpy and runtime checks. Physical dependency read widths, private frames, import topology, faults, asynchronous effects and backend equivalence remain unqualified. Evidence is in `.local/network/session-enqueue-readable-v1/evidence.json`.

## Client model list removal

Main `00563730..005637D8` contains 169 bytes and 57 instructions. The complete existing function now uses readable C++ in `recording_model_list.cpp`. Its definition moved from the existing restore unit to share the established cleanup helper. The canonical void interface remains unchanged. No function, storage owner or backend was added.

The code retains the first link while it updates the list head. Neighbor stores use fresh link reads in their native order. Encoded links zero and four keep their distinct native normalization paths. The counter read precedes publication into the actual original argument home. The counter store and final link clear follow that publication before cleanup receives the same home address.

Both baseline objects match all 169 native bytes. The current function contains 486 Debug bytes and 445 Release bytes. Seven existing model-list bodies and six restore bodies retain their code and relocation identities. The genuine 164-byte reset caller remains native-exact. Five native caller continuations reach full EAX definitions before using discarded cleanup residue.

Eighteen private C++ compiles succeeded, retaining fourteen final objects and four initial snapshots. The destination unit has no extra frame-pointer or function-section flags in CMake. Four selective compiles removed those private template flags without changing source or CMake. Repository source and header hashes remain unchanged across that refresh. All unneeded private PDBs were removed.

The model passes 5,880 completed cases per configuration and reaches every root instruction. It compares ordered public homes, links, head, counter and final public bytes against a separate scalar schedule. Cleanup remains an unchanged ordinary in-place dependency without new helper or backend credit. Its private frames, arbitrary callbacks, incidental registers and physical packet residence remain unqualified. Evidence is in `.local/network/client-model-unlink-readable-v1/evidence.json`.

### Client and recorded model reset providers

`reset_client_model_005631c0` now uses readable C++ for Main `005631C0..00563263`, 164 bytes.
`reset_recorded_model_005aa3c0` now uses readable C++ for Main `005AA3C0..005AA411`, 82 bytes.
Both bodies remain in `recording_configuration_restore_frames.cpp` with their existing void declarations.
Each captures its original index home once and retains that value across helper calls.
The active BYTE store precedes packet reset, and the client reset preserves every raw DWORD store in native order.
The value `3F800000` remains an integer bit pattern without floating-point conversion.

The native reset helper captures its model home and reads the flag BYTE before callbacks.
The literal flag value passes through the ordinary function argument contract.
This proof does not equate physical pending argument storage or extra formal read counts.
Four unchanged native helpers retain all 356 bytes and their symbolic bindings.
The model-list unit retains the accepted unlink bodies without changes.
Existing client storage symbols remain borrowed address anchors without new owner or placement claims.

The sole native caller is the unchanged 692-byte driver refresh body, with calls at `005741CD` and `005741DC`.
The current caller preserves its native bytes and bindings.
All three continuation paths replace EAX before use, including the path through the genuine model-interface getter.
Ordinary calls are not treated as register definitions.
The reset epilogues forward the final helper EAX, but no original-versus-current helper return identity is assumed.
The public return contract remains void.

Private evidence is in `.local/network/client-recorded-reset-readable-v1`.
Ten successful private C++ compilations produced ten final objects without failed or superseded objects.
Recursive local source and header hashes match before and after compilation.
Each configuration passes 864 cases per body against native instructions and an independent scalar schedule.
Every native and current root instruction is reached, including callback mutations of public homes and fields.
No target execution, project build, link, archive, upload, or new runtime extraction occurred.

Named helper effects remain opaque ABI contracts without backend reachability credit.
Mapped public storage must remain separate from private frames and pending argument packets.
Faults, unwind state, incidental registers, asynchronous writes, concurrency, and arbitrary dynamic consumers remain outside this proof.

### Model packet reset and reference setter

`reset_model_packet_00563080` now uses readable C++ for Main `00563080..005630FA`, 123 bytes.
`set_model_reference_00563070` now uses readable C++ for Main `00563070..0056307E`, 15 bytes.
Both complete bodies remain in `recording_configuration_restore_frames.cpp` without header, owner, or compiler-policy changes.
The reset reads the original flag BYTE before the model DWORD home.
It retains that captured model across constructor and writer calls.
The setter returns its full original pointer, even when its zero store overlaps the original home.

Packet lookup precedes the first model-identity read and constructor call.
A second identity read precedes the zero stores at offsets `148F`, `1487`, and `148B`, in that order.
The selected-model call follows those stores.
Only a matching identity permits the fresh render-pointer read and conditional writer call.
The writer receives the captured render pointer and a fresh packet lookup result.
Constructor and writer behavior remain genuine opaque ABI boundaries without new floating-point or backend recovery credit.

Seven native reset calls and two native setter calls have no associated entry words or exports.
Five reset sites and one setter site have catalog function anchors.
The other contexts provide bounded consumer evidence without invented source providers.
Eleven native and current reset continuation routes replace EAX before use.
The empty native cleanup path is followed through recorded reset to its real caller.
No ordinary call is treated as a register definition, and the reset declaration remains void.

The complete native setter and packet getter read only their own first homes without callbacks or address escapes.
The proof normalizes their ordinary private argument values, including pending literal and render words.
It does not equate physical argument residence or formal read counts.
Original root-home reads, public fields, callback packets, and global read epochs remain ordered observable accesses.
Four sibling bodies and the accepted model-list and model-helper units retain their code and relocation bindings.

Private evidence is in `.local/network/model-packet-reset-readable-v1`.
Twelve successful private C++ compilations produced twelve final objects without failed, superseded, or probe objects.
Actual reset and setter sizes are 220 and 52 bytes in both configurations.
Each configuration passes 1,088 reset cases and 18 setter cases against native instructions and separate scalar schedules.
All 40 native and 84 current root instructions are reached.
Recursive source and header hashes match before and after compilation.

No target execution, project build, link, archive, upload, or runtime extraction occurred.
The mapped observed cells must remain separate from private frames and pending argument storage.
Faults, unwind context, asynchronous writes, concurrency, and unknown callback register observers remain outside this proof.

ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¯ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â»ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¿
### Background model reset and recorded-model lookup

`reset_background_model_interfaces_005392c0` now uses readable C++ for Main `005392C0..0053937C`, 189 bytes.
`recorded_model_at_005aa360` now uses readable C++ for Main `005AA360..005AA37C`, 29 bytes.
Both complete bodies remain in `recording_configuration_restore_frames.cpp`, which now has no assembly bodies.
No header, storage owner, or CMake rule changes.
The cleanup checks phase before capturing the original index home.
It calls the first object getter before capturing that index and retains the captured value afterward.

The cleanup calls seven single interfaces, two player interfaces, two named interfaces, and 26 record interfaces, in native order.
Each call invokes a genuine getter and then reads the receiver table and target at byte offset `0x14`.
Every callback receives the captured stack index, full EAX and ECX receiver values, and captured EDX table pointer.
The source uses a local fastcall binary view, verified against both actual x86 objects.
This view has no portable calling-convention or future compiler guarantee.

The lookup reads its original DWORD home once and performs no public write.
Its consumed factor `695 * index` produces the full pointer and the native ECX value.
A private volatile factor produces the required natural compiler stack slot and return register values.
A symbolic proof covers every DWORD input and preserves EDX and all nonvolatile registers.
All 37 native consumers replace the changed arithmetic flags before observing them.
The audit retains the registered callback escape and partial-CL path, which are safe because full ECX remains identical.

Two earlier getter forms wrote the original argument home and were rejected.
Those writes are not normalized, and all four rejected objects remain private evidence.
Twenty-four successful private C++ compilations produced sixteen final objects and eight probe objects.
No failed compilation, superseded object, or new runtime extraction occurred.
The two actual body sizes are 222 and 29 bytes in both configurations.
Four existing sibling bodies retain their code and relocation bindings.

Private evidence is in `.local/network/background-model-reset-readable-v1`.
The cleanup passes 1,024 completed cases and 592 callback-entry prefixes per configuration against native instructions and a separate scalar schedule.
Every cleanup instruction is reached, and all callback targets, receiver registers, table words, and index values remain strict.
The getter proof covers all input words separately.
The final actual code and relocations match the modeled successful probes.
Prefixes do not claim completed calls or exception-unwind equivalence.

Ten genuine getter contracts are compiled and checked without new recovery credit.
The phase getter remains its genuine borrowed native boundary.
Dynamic object and table words remain live inputs without invented table owners or physical-object reachability claims.

The cleanup declaration remains void. The all-zero native cleanup defines EAX at `005633D8` before its final test and return. Nonempty paths reach the holder definition at `004ED0C0`. Both current continuations replace EAX before use.
No ordinary call is treated as a register definition.

Source-local optimization settings preserve the observed binary packets and reset after each function.
Recursive local source and header hashes match before and after final compilation.
Private frame residence and callback alignment beyond the ordinary x86 ABI are not equated.
Backend internals, faults, unwind context, asynchronous mutation, concurrency, and unknown register observers remain outside this proof.
No target execution, project build, configure, link, archive, upload, or commit occurred.

### Socket close and captured state pointer

The socket close methods at `005C5680` and `005C56F0` now use readable C++ in `socket_lifecycle_close.cpp`.
Their complete native bodies contain 112 and 89 bytes.
The existing state setter at `005C6B70` also receives a 21-byte fidelity correction in `socket_state.cpp`.
The primary-context query at `005C2D50` also receives a 15-byte correction.
No function body or storage owner is added.

Both close methods capture the original socket home once.
Ordinary close maps the native close status to state zero or four, then reloads the detail pointer after the state callback.
Forced close retains its initial detail pointer, clears both fields, reports when required, and sets state zero last.
The handle and index stores remain DWORD operations at offsets eight and `E8`, in that order.
The mode and logging gates retain their ordered BYTE reads and short circuit.

The previous state setter reread the detail pointer after its state store.
An overlapping store could change the pointer used for the phase store.
The corrected setter captures the object home, state home, and detail pointer before either store.
It returns the complete captured pointer through the corrected `SocketData*` declaration.
Both actual configurations also preserve native ECX, EDX, nonvolatile registers, and flags.

Local optimizer settings and disabled runtime checks apply only to the two corrected call-free leaves.
Both settings reset immediately after each corrected leaf.
The actual setter contains 26 Debug bytes and 22 Release bytes, without calls or extra public accesses.
Two sibling methods remain unchanged.
The complete public schedule and pointer result hold when either store overlaps an original home or the object pointer field.

The primary-context query now tests the complete unaligned DWORD at offset one, including states above 255.
It uses the existing direct array owner and returns its full base pointer or zero.
Both actual configurations match all 15 native bytes after canonical binding.
Six sibling methods retain their code and relocations.
The existing state-256 assertion now expects the base pointer, without a test execution claim.

The two close declarations remain void.
Seven native continuation paths reach concrete full EAX definitions through their genuine context handlers, communication ticks, and registered task callbacks.
Six compiled context call continuations retain the corresponding void boundary or define EAX before use.
The five task registration words place the second primary tick at offset `40`, followed by the query callback.
No ordinary call is assumed to define a register.

Private evidence is in `.local/network/socket-close-readable-v1`.
The close proof compares 2,430 synthetic cases and 192 genuine-setter compositions per method and configuration.
The setter proof covers 2,445 cases per configuration and all input words through its ordered capture and store proof.
Every native and current instruction is reached.
Native assembly baselines and the complete 20-word socket table match their original bytes after canonical binding.

Fifty-three private compilations comprise 50 successes and three retained failures before object production.
Forty final objects and ten historical objects are retained.
The failures concern existing support warnings, with scoped private warning controls on unchanged support units.
All named setter consumers are compiled against the corrected declaration.

Earlier unrelated support objects retain their exact historical header witness and an explicit unused-declaration proof.
No historical object is relabeled as compiled against the new header.
The native socket import thunk remains an original API boundary, without replacement backend or final symbol-resolution credit.

Private frames and call packets need ordinary ABI transport and remain disjoint from observed public cells.
The proof does not equate their physical addresses or stronger alignment.
Exceptions, memory faults, asynchronous mutation, concurrency, arbitrary replacement callbacks, and unknown register observers remain outside the proof.
No target execution, configure, project build, archive, link, upload, or commit occurred.

### Socket begin, progress, and list lifetime

The complete socket begin and progress bodies now use readable C++ at `005C55C0` and `005C5410`.
They contain 178 and 55 native bytes.
The existing list methods at `005C6D40` and `005C6ED0` receive complete 131-byte and 74-byte fidelity corrections.
No function body or storage owner is added.

Begin captures its original object home once and holds the detail pointer obtained after the first state call.
The logging BYTE is read before the EC-field DWORD clear, so overlapping storage keeps its native effect.
Failure retains the error, state-four, and report order.
The other path clears EC, sets phase one, and reports.

Progress returns the complete native zero-or-one EAX word through its corrected `uint32_t` declaration.
Only its table initializer uses the existing Boolean callback view, with one pointer argument and the guaranteed AL value.
The table retains all twenty native words and its original layout.
This view is checked for the pinned MSVC x86 object policy, without a portable function-type or future compiler guarantee.

Open-list captures its original address home once and retains both descriptor-count reads, including the empty path.
Both list methods use DWORD address arithmetic without an eight-entry clamp.
They read cleanup import targets freshly through the complete eleven-byte close helper.
That helper forwards only its first formal word to the one-word socket API.
The extra native entry-address word remains private and unobserved, without packet-residence identity.

Close-list reads its original home only when the initial signed count is positive.
The volatile read remains even though its private cursor value is not observed by the close helper.
Each iteration stores the invalid handle before reading the global count again.
It clears the global count after capturing the last value and returns that complete DWORD, including negative bit patterns.
The declaration and sole assembly caller use the corrected return symbol.

Local optimization controls apply only to the two corrected list methods and reset after each function.
Other helper bodies retain their code and relocations.
The progress helper contracts normalize only private argument-value transport before any callback or store.
Public descriptor reads, root homes, fields, globals, import reads, and observed return words remain strict.

Private evidence is in `.local/network/socket-begin-progress-readable-v1`.
The root matrix includes 3,720 begin cases and 2,016 progress cases per stream.
It retires 744 constructed begin cases that overlap descendant private frames, with their earlier results retained as history.
A separate shared-memory composition covers 2,880 complete begin-to-open-list cases per stream.
The open and close list matrices cover 4,800 and 280 complete cases per stream, with one high-count prefix each.
Every selected native and current instruction is reached.

Forty successful private compilations produced twenty-eight final objects and twelve historical objects.
No failed compilation, private probe, new runtime extraction, target execution, configure, shared build, archive, link, upload, or commit occurred.
Old header and source witnesses preserve every compilation contract without retrospective claims.
The original import and current imported symbol establish API identity, without final linkage, backend, or component-topology equivalence.
Private frames, stronger alignment, faults, unwind context, asynchronous mutation, concurrency, and unknown register observers remain outside the proof.

### Socket pool acquisition and release

The complete pool bodies at `005C6CA0` and `005C53B0` now use readable C++.
They contain 69 and 47 native bytes.
Acquisition reads up to 42 activity BYTEs in order and publishes one captured data pointer into the matching object.
It returns that complete object pointer without changing its activity BYTE.
Release captures its original object home and data pointer before clearing the activity BYTE.

Release tests the active-pool result before the list-open result and closes the list only when both gates permit it.
It retains the captured data pointer across those calls, including callback mutations of the original home or pointer field.
Local optimization controls prevent a Release tail call from adding a public argument-home store.
The earlier source and both earlier objects remain private evidence.
No declaration, storage owner, or CMake policy changes.

Private evidence is in `.local/network/socket-pool-lifetime-readable-v1`.
Five instruction streams compare 129 acquisition cases and 320 release cases each.
The handshake supplement corrects five negative-count release compositions while retaining the other 315 release cases.
Every native instruction and every reachable current instruction is entered, with one unreachable Debug jump proved separately.
Thirty-four successful private compilations produced thirty final objects and four historical objects.
No target execution, configure, shared build, archive, link, upload, or commit occurred.

Both native acquisition callers consume full EAX and replace the arithmetic flags before branching.
Known success paths define ECX and EDX in the genuine packet helper before use.
Known failure paths can forward incidental register values through declared callback boundaries, so those values remain outside the proof.
The release visitor reaches a concrete full EAX definition before its next query consumes a result.
Public homes, field accesses, and declared values remain strict, while private frames and hidden register observers remain unqualified.

### Socket handshake lookup and queue

The complete handshake lookup and queue bodies now use readable C++ at `005C7050` and `005C7330`.
They contain 95 and 83 native bytes.
The lookup captures length before address and keeps the ordered activity, mode, signed-state, and signed-phase gates across 42 records.
It compares each stored BYTE before the corresponding incoming BYTE, with no fixed address-length clamp.
A zero length matches an eligible record without reading its address bytes.

The queue retains the signed count-below-four gate, including negative DWORD patterns.
It uses modular DWORD addresses and writes the captured socket index first.
It reads the first address DWORD before publishing the incremented count, then performs the four ordered address stores.
The source retains forward-copy overlap effects and returns the complete native DWORD one.
No header, storage owner, or CMake policy changes.

Private evidence is in `.local/network/socket-handshake-decisions-readable-v1`.
Five instruction streams match separate scalar schedules for 1,080 lookup cases and 288 queue cases each.
Two large lookup lengths have entered 180-event read prefixes without completed-return credit.
Every native and current instruction is reached.
Twenty-two private C++ compilations passed, with twenty-two final objects and no historical or probe objects.

The supplement also corrects a prior composition summary for the existing fourteen-byte list query.
The genuine query tests whether the signed count is positive, rather than whether its bits are nonzero.
The immutable earlier packet mislabeled five negative-count compositions, while its production code and opaque-gate comparisons remain correct.
New traces correct those five layouts and add ten negative boundary cases across five streams.
The complete query body also proves zero for every negative DWORD.
This correction adds no recovered function or native-byte credit.

The lookup keeps its declared Boolean AL result, and its sole native caller tests AL after stack cleanup.
The queue returns full EAX, while concrete caller instructions replace the arithmetic flags before their next decisions.
Incidental upper EAX, ECX, EDX, hidden observers, and wider caller-return closure remain unqualified.
The byte comparison requires the ordinary clear direction flag.
Private frame identity, fault context, asynchronous mutation, concurrency, and unknown backend observers remain outside the proof.
No target execution, configure, project build, archive, link, upload, or commit occurred.

### Socket adapter lookup

Main 005C5130..005C51D3 is now readable C++ in the existing address lookup unit.
The complete native function contains 164 bytes and 72 instructions.
The declaration still returns a Boolean in AL.
The source captures the original address word before reading its DWORD family.
IPv4 reads the signed count once, then compares each stored DWORD before the incoming DWORD.
Zero and negative counts skip all records.

IPX also captures its signed count once.
For a positive count, it publishes address plus four into the original address argument home.
It reloads that home before each record and compares five ordered WORD pairs.
Each pair reads the stored word before the incoming word and stops at the first mismatch.
The output pointer comes from its original home after the scan.
The output receives the first matching index or a complete zero DWORD.

Raw address arithmetic preserves DWORD wrapping and does not clamp either count to the declared array extent.
Positive loop indices cannot exceed the captured signed count, so their increments cannot overflow a signed DWORD.
Native repeated WORD comparisons require the ordinary clear direction flag.
The source reuses the existing field accessor and data owners.
Headers, CMake rules, and owner extents remain unchanged.

Twelve private compiler attempts produced twelve final objects without failures, archives, or probes.
The selected source has no per-source frame or function-section override in CMake.
Both complete assembly baselines match all 164 native bytes.
The current receive caller matches all 1,917 native bytes after canonical bindings.
The current client unit matches its accepted earlier compiled code and relocations.
Six owned Debug PDB files were removed after their hashes were recorded.

The static model compares five instruction streams with a separate scalar schedule.
Each stream completes 2,048 fixtures and enters two 160-event prefixes for very large positive counts.
Those prefixes do not claim completed long scans.
All 72 native, 168 Debug, and 63 reachable Release instructions are entered.
Two unreferenced Release accessor copies receive no coverage credit.
Fixtures include negative counts, duplicate matches, ordered mismatches, unaligned words, wrapping addresses, and original-home aliases.

Both known native call sites clean their arguments and test AL before taking a branch.
This proves the Boolean consumer gate and replaces incoming arithmetic flags through actual instructions.
It does not prove equality of upper EAX bits, incidental volatile registers, or hidden callback inputs.
Normal Debug stack checks use the retained balanced-stack success witness.
Private frames, control-word corruption, memory faults, asynchronous mutation, and concurrent accesses remain outside the comparison.
No original or recovered function ran.

Two initial model attempts failed during proof authoring.
One lacked private initialization support, and one placed a global count inside saved registers.
The rejected layouts remain recorded and receive no completion credit.
The production source and objects did not change after their first compilation.
Evidence is in `.local/network/socket-adapter-lookup-readable-v1/evidence.json`.

### Socket object factory

Main 005C51F0..005C53A9 is now readable C++ in the existing socket factory unit.
The complete native function contains 442 bytes and 129 instructions.
It clears the captured output before reading the original configuration home.
A negative signed count fails, but zero entries still permit object acquisition.
Positive counts inspect every family without an eight-entry clamp.
Availability checks use the actual low-byte result from the genuine providers.

After acquisition, the source captures the data pointer and retains each ordered initialization store.
It calls the real packet-count provider with count 17.
It then preserves the BYTE, WORD, and DWORD configuration reads and each packet bit-field update.
The original configuration home is read again immediately before the last packet updates and forward copy.
The copy performs exactly 37 sequential DWORD read and write pairs.
It copies 148 bytes, rather than the complete 152-byte declared address list.

The real state setter receives the acquired object and zero.
The factory then reloads the object's data pointer before clearing twelve DWORD fields.
It captures the original output home after the first eight zero stores.
The ninth zero store precedes output publication, and three more zero stores follow it.
Both return paths preserve the complete DWORD result of zero or one.
No header, CMake rule, data owner, or helper implementation changed.

Twenty-two private compiler attempts produced twenty-two final objects without failures, archives, or probes.
Both complete factory assembly baselines match all 442 native bytes.
The genuine availability providers and existing dispatch and configuration data match their native bindings.
The original 72-byte transport selector uses a jump table, while its current 79-byte source uses conditional branches.
The factory path publishes the same updated configuration home and forwards the complete result through the same target.
The higher caller's current compiled DWORD capture and zero test are also bound.

The static proof completes 1,036 cases in each of five instruction streams against a separate scalar schedule.
Three large-count cases enter 160-event prefixes and receive no completion credit.
Two of those cases obtain their large count through a public-home alias after the initial output store.
The composed native, Debug, and Release graphs enter 182, 471, and 178 reachable instructions respectively.
A structurally unreachable Debug acquisition jump and unused Release accessor copies receive no coverage credit.
The fixtures include negative counts, all-busy pools, overlapping forward copies, late-home changes, and packet-field mutations.

The packet-count call remains an explicit ordinary callee boundary.
Its actual Debug implementation includes existing CRT copying and runtime checks.
The proof uses shared logical effects and synthetic mutations without claiming that backend's native access widths or runtime behavior.
Other availability, acquisition, and state-setter instruction graphs are interpreted directly.
Existing helper arguments are compared as transported values, without equating their physical private homes or read counts.
Normal Debug stack checks use the retained balanced-stack success witness.

The native repeated copy requires the ordinary clear direction flag.
Complete outer and nested return-address words, nonvolatile registers, and balanced stacks are checked.
Public memory must remain disjoint from the selected and opaque callee private control storage.
Incidental volatile registers, final status flags, hidden observers, faults, and concurrent mutation remain outside the equivalence claim.
No original or recovered function ran.
Evidence is in `.local/network/socket-factory-readable-v1/evidence.json`.

### Native socket address decoding

Main 005C84B0..005C8521 is now readable C++ in the existing socket address decoder.
The complete native function contains 114 bytes and 39 instructions.
It captures the original source home once and accepts null without reading source fields.
A single WORD family read selects IPv4 family two or IPX family six.
Other families perform no output capture or public store.
The genuine declaration remains void.

Both supported paths call the real host-order port conversion before capturing the original output home.
IPv4 captures the source address DWORD before storing the port WORD and zero family DWORD.
It then calls the real host-order address conversion and stores that returned DWORD.
IPX stores the port before capturing its source network and node DWORDs.
It stores the family and network before reading the final source WORD.
The node DWORD and final WORD stores retain that exact overlap-sensitive order.

The two existing six-byte import thunks still load their import cell on each call.
The original image imports `ntohs` and `ntohl` from WSOCK32.
Current object symbols bind the same API names and declare four-byte stack argument cleanup.
The short conversion uses the meaningful low argument WORD and AX result.
Native upper argument padding, hidden backend observers, final DLL topology, and actual import placement are not equated.
The proof does not claim a recovered Windows socket backend.

Twelve private compiler attempts produced twelve final objects without failures, archives, or probes.
Both assembly baselines match all 114 native bytes.
The complete current receive caller and formatter match their 1,917-byte and 157-byte native bodies after canonical bindings.
The sole known caller replaces EDX immediately and defines arithmetic flags before the formatter call.
That formatter captures a nonnull caller buffer and replaces EAX before reading its incoming value.
Each formatter family path also replaces ECX before use.

The static model completes 5,239 fixtures in each of five instruction streams without incomplete prefixes.
It enters all 41 native, 176 Debug, and 45 reachable Release graph instructions, including both import thunks.
Two unreferenced Release accessor copies receive no coverage credit.
A separate scalar schedule checks each public read, store, API argument, and fresh import-cell load.
Fixtures include unaligned data, wrapped addresses, overlapping fields, original-home aliases, and synthetic source or import-cell mutations.
The callback effects test ordering without claiming real backend reachability.

Explicit examples retain current EAX differences from native void residue.
No return value is invented to hide those differences.
Complete outer and nested return-address words, nonvolatile registers, and balanced stacks are checked.
Public caller buffers and the original argument homes remain visible.
Data must remain disjoint from selected callee spills, saved control cells, and opaque backend private storage.
Faults, hidden observers, asynchronous changes, concurrent access, and runtime failure behavior remain outside the proof.

The selected units keep their existing default compiler flags.
A later CMake change adds core startup source and floating-point options for core and graphics files.
The exact old project witness and new project hash are bound with an unchanged networking flag projection.
No networking recompilation was needed for that metadata update.
Six owned Debug PDB files were removed after their hashes were recorded.
Evidence is in `.local/network/socket-address-decode-readable-v1/evidence.json`.

### Native socket address text formatting

The complete function at `005C8410..005C84AC` now uses C++ in `socket_address_format.cpp`.
It contains 157 native bytes and retains its `void` interface.
The current body contains 344 Debug bytes or 199 Release bytes.
The Debug object also retains 45 bytes of separate runtime-check metadata.
No header, data owner, compiler property, or helper function changed.

The function captures the source home once and reads its DWORD family once.
The IPv4 path reads the network DWORD, port WORD, then bytes at offsets six, five, and seven.
It captures the output home after those reads and passes five complete integer values to the formatter.
The IPX path formats two private strings before reading the port and output home.
Null or unsupported sources publish one zero byte through the late output home.

The proof composes the genuine native and current IPX, hexadecimal-byte, and hexadecimal-digit instruction graphs.
It compares the private string contents at the ordinary fixed-format string boundary.
It does not require identical private buffer addresses or identical backend frames.
The 82-byte formatted-output front end and the sole 1,917-byte native caller match their original code after canonical bindings.
Both format strings retain their original bytes.

The proof keeps both format strings fixed to their recorded bytes.
It excludes valid output-format aliases and mutated `%p` formats that can expose private buffer addresses.

Five instruction streams and a separate scalar schedule agree on 762 completed cases per stream.
All 59 native, 118 Debug, and 76 Release root instructions are reached.
Helper failure branches remain outside coverage because fixed byte counts and byte nibbles cannot enter them.
Synthetic IPX-return effects test late home and port reads without claiming that those effects occur in the real helper.
Four Debug buffer guards and complete return words remain intact.

The known caller invokes the phase setter before it can use the formatter's incoming EAX or ECX values.
Concrete setter instructions replace those registers, and the caller later replaces arithmetic flags.
Broader volatile-register outputs remain subject to the declared interface, including the Release setter's unchanged EDX.
No call instruction is treated as a register kill.

Fourteen private compilations passed and leave fourteen final objects, with no failed, historical, or probe objects.
Existing runtime objects support normal cookie and stack-check assumptions without new extraction or recovery credit.
Public storage must remain disjoint from live private frames, complete return words, and both writable format strings.
Faults, asynchronous changes, unwinding, runtime failure, hidden private observers, and complete integration remain unqualified.
No original or recovered function ran.
Evidence: `.local/network/socket-address-format-readable-v1/evidence.json`.

### Native socket header negotiation

Two complete functions now use C++ in `socket_dispatch_headers.cpp`.
The export method spans `005C54E0..005C5507`, with 40 native bytes.
The import method spans `005C5510..005C559F`, with 144 native bytes.
Both retain their existing `void` declarations and dispatch slots eight and nine.
No header, data owner, compiler property, or helper function changed.

The export captures both original argument homes before reading the detail pointer.
It copies four DWORDs forward, with each store before the next read.
Overlapping input and output ranges therefore retain native propagation.
All address calculations retain DWORD wrapping.

The import reads the packet WORD before its current interval BYTE.
It reads the minimum interval BYTE only when the interval differs.
An accepted interval changes only bits eight through eleven of the destination WORD.
The later packet capacity WORD is read after that possible update.
Current and maximum capacities use complete DWORD reads before their low halves are compared.
The maximum read and capacity WORD store retain their original conditional gates.

The first Release object narrowed those two DWORD reads to WORD reads.
That source and both initial provider objects remain archived.
Two captured volatile DWORD locals restore the native read widths without changing compiler options.
Only the two provider objects needed a selective refresh.
A retained counterexample distinguishes the rejected read events from the native events.

Five instruction streams and a separate scalar schedule agree on 4,261 completed cases per function.
All 54 native, 118 Debug, and 56 Release selected instructions are reached.
The import also preserves all six arithmetic flags from its final capacity comparison.
No scalar return is invented for either method.
Known caller gates are bound without treating a call as a register kill.
A void tail can still forward incidental EAX, so complete volatile-register output identity remains unqualified.

The complete existing 80-byte dispatch record matches every native word after canonical symbol binding.
Four real consumer units provide current call evidence without whole-body native-equivalence claims.
The genuine version-string provider supplies a separate concrete EAX definition for one export continuation.
Those dependencies receive no additional recovery credit.

Eighteen private compilations passed, leaving sixteen final objects and two historical objects.
Nine owned Debug PDB versions were removed from eight distinct paths after their hashes were recorded.
The packet binds exact historical inputs and current quoted-header closures separately.
Public storage must remain disjoint from live private frames and complete return words.
Faults, asynchronous changes, unwinding, hidden register observers, and complete integration remain unqualified.
No original or recovered function ran.

Evidence: `.local/network/socket-header-negotiation-readable-v1/evidence.json`.

## Native socket handshake polling

The complete poll method at `005C6F30..005C704D` now uses C++ in `socket_handshake_poll.cpp`.
Its 286 native bytes contain 76 instructions.
The existing Boolean return and all declarations remain unchanged.
No new helper, data owner, header, or compiler property was added.

The entry gate retains the signed-positive count check.
The first clock result precedes the last-interrupt read.
The initial index and count retain their capture order.
Socket descriptor addresses use DWORD wrapping without an eight-element bound.
Each selected socket remains captured across callbacks.

The ioctl output and received packet use separate private storage.
The receive call and CRC check share the packet start.
Capacity and address-size accesses retain their callback order.
An unrecognized accepted address returns before loop-state publication.
Continuing paths reread index and count, increment with wrapping, then publish the index.
Completion publishes a fresh clock result before clearing the index.

The first source incorrectly shared the ioctl output with the packet.
The instruction model found the pending-push displacement difference.
That source and both initial provider objects remain archived.
Twenty-two private compilations passed, leaving twenty current objects and two historical objects.
No unrelated object needed a refresh.

Five instruction streams and a separate scalar schedule agree on 1,972 completed cases per stream.
All native and current selected instructions are reached.
The genuine count gate is composed directly.
Other genuine dependencies use ordinary callback summaries with explicit synthetic mutations.
Both API adapters fetch their current import cell on every call.
Logical API binding does not establish complete backend or final-image equivalence.

Both complete native caller bodies remain exact after canonical relocation binding.
All three polling call sites immediately test AL.
Incidental upper EAX, ECX, EDX, and void-tail outputs remain unqualified.
No call is treated as a generic register kill.
The proof excludes public storage from the selected live frame and complete return word.
Faults, escaped private pointers, asynchronous changes, runtime failures, and unwinding remain unqualified.

Ten final Debug PDB files were hashed before removal.
One superseded PDB version was overwritten before hashing and remains explicitly unretained.
No original or recovered function ran.

Evidence: `.local/network/socket-handshake-poll-readable-v1/evidence.json`.

## Native socket handshake advancement

The complete stage at `005C70B0..005C732E` now uses C++ in `socket_handshake_advance.cpp`.
The connected port-token method at `005C6B30..005C6B4A` now uses C++ in `socket_tick_tokens.cpp`.
Together, they contain 666 native bytes.
Both retain their original full DWORD return contracts.
No header, owner, compiler property, or CMake entry changed.

The stage captures the socket index before scanning the existing pool.
It captures the original object home after that scan.
Record addresses and signed limit checks retain DWORD wrapping.
Socket creation retains each family, mode, and detail-pointer reload.
Failure paths retain their original cleanup gates and fresh handle reads.

Socket options overwrite the actual original argument home with one.
Both option calls receive that same public home address.
Callback changes to that word remain visible to the second call.
The nonblocking calls share a separate private DWORD.
Only that private pointer role is normalized in the model.
All seven API adapters fetch their current import on every call.

The final address copy retains forward DWORD writes before its BYTE tail.
The socket index is captured between those two copy phases.
Overlap therefore retains native propagation and index timing.
Successful completion publishes the captured index and returns one.
Failure and queued paths return the complete DWORD zero.

The port-token audit found a connected high-word discrepancy.
The native AX-only getter preserves the incoming index high half.
The current typed getter clears that half, although its AX value is correct.
The new token method reconstructs the consumed native carrier before the wrapped addition.
Negative and distant object addresses therefore retain their complete native token.
The getter receives no full-word recovery credit.

The stage preserves the full token argument passed to the genuine `htons` thunk.
A local x86 function view retains that DWORD packet and consumes only returned AX.
This compiler-bound view adds no adapter or backend recovery claim.
The ordinary API contract still observes the low sixteen input bits.
All five native token consumers and the sole stage caller are recorded.
No call is treated as a generic register kill.

Thirty-two private compilations passed, leaving thirty current objects and two historical token objects.
The native stage and token witnesses match their complete original bodies.
The existing index method and two complete caller bodies remain unchanged.
The stage model covers 639 completed cases and two entered long-copy prefixes per stream.
The token model covers 2,664 completed cases per stream.
Each model uses five instruction streams and a separate scalar schedule.

All native and reachable current selected instructions are reached.
Six additional Debug jumps have no incoming path and remain separately recorded.
The long-copy prefixes receive no completion credit.
Opaque callback effects remain synthetic schedules rather than backend reachability claims.
Private frame observers, faults, asynchronous changes, runtime failures, and unwinding remain unqualified.
No original or recovered function ran.

Fifteen current Debug PDB files were hashed before removal.
One additional version was hashed before its path was reused.
All sixteen recorded versions across fifteen paths are now absent.

Evidence: `.local/network/socket-handshake-advance-readable-v1/evidence.json`.

## Native socket handshake sender

The complete method at `005C61A0..005C6333` now uses C++ in `socket_tick_sender.cpp`.
Its 404 native bytes contain 131 instructions.
The original void return and all declarations remain unchanged.
No new helper, owner, header, or compiler property was added.

The method captures its original object argument before the phase query.
It accepts only phases one and two.
Mode is captured before the countdown read, wrapped decrement, and public store.
A nonnegative decremented word stops the send path.
Readiness callbacks cannot change the captured mode choice.
The packet output pointer is captured after readiness.

The client identity uses a forward BYTE copy through its first zero BYTE.
It keeps the native fixed send length of 25, regardless of copied string length.
The formatted path passes the public output, live format pointer, low token word, and public server identity.
Its scan includes the terminating BYTE in the send length.
All pointer additions and scan counts retain DWORD wrapping.
The method rereads the send table after copying or scanning.

A successful low-BYTE send result permits a fresh detail-pointer read.
The method then reads the interval BYTE, keeps its low four bits, and publishes a DWORD.
The complete existing dispatch record still binds all twenty words.
Readiness and send slots retain their genuine targets.
Known input definitions are recorded without treating a call as a register kill.

Five instruction streams and a separate scalar schedule agree on 1,050 completed cases each.
Two entered 200-event copy and scan prefixes receive no completion credit.
All native and Debug selected instructions are reached.
Release reaches 78 of 79 instructions.
The remaining jump handles exhaustion after FFFFFFFF nonzero BYTE reads.
A separate loop invariant proves that retained exit without seeded counters or invented test completions.

The genuine first-tick caller still matches all 201 native bytes.
Two known context dispatch paths replace EAX before a status decision.
The caller proof does not establish universal volatile-register identity or complete dynamic reachability.
No scalar value is invented for the void method.

Both format cells and both identity arrays remain writable.
Formatting effects are opaque callback projections, not a numerical formatter reconstruction.
Private pending-argument residence and escaped variable-argument observers remain unqualified.
The earlier address formatter's fixed-content and disjoint-output limits remain unchanged.
Faults, asynchronous changes, runtime failures, unwind behavior, and hidden observers remain unqualified.

Twenty-eight private compilations passed, leaving twenty-eight current objects.
There were no failed compilations, historical objects, or private probes.
Fourteen owned Debug PDB versions were hashed before removal from fourteen paths.
No original or recovered function ran.

Evidence: `.local/network/socket-send-phase-readable-v1/evidence.json`.

### Native socket tick coordinators

`socket_first_tick_005c60d0` covers Main `005C60D0..005C6198`, with 201 native bytes.
`socket_second_tick_005c6340` covers Main `005C6340..005C639A`, with 91 native bytes.
Both complete functions now use readable C++ in their existing files.
Both declarations retain the original `void` contract.
This packet adds no function, helper, storage owner, header, or build rule.

The first tick captures the object and data before it reads the mode byte.
A positive signed pending count starts the raw address loop.
Each iteration formats the low port word, scans the reply bytes, appends a CRC, and sends the packet.
The socket index and handle reads follow the returned length read.
The next count read occurs after the send call.
The function clears the count, updates the captured data countdown, and reads the original object home again only before its sender call.

The second tick captures the object once and retains its data across callbacks.
It calls the clock before it reads the previous interrupt value.
Its predicate and polling gates use only AL.
The queue loop can continue without a finite bound.
A fresh clock result precedes interrupt publication and the captured data phase read.
The receiver call uses the original captured object.

The private reply and length pointers have logical argument roles in the comparison.
Their numerical stack addresses are not equal across implementations.
The writable format bytes remain the recorded `%d:FULL` string, and compatible output plus CRC must fit the 32-byte reply.
Escaped private pointers, changed format observers, deeper helper frames, and exceptional returns remain outside this proof.
Public argument homes, descriptor fields, mutable counts, and callback writes retain their actual order.
The send helper reads its genuine import cell again for each call.

Five instruction graphs and a separate scalar description complete 528 first-tick cases and 464 second-tick cases each.
They also enter 32 pending-loop prefixes and 16 polling-loop prefixes each.
Each prefix stops after 200 events and receives no return credit.
All 99 native, 186 Debug, and 109 Release instructions are entered.
The private control exclusions include every return-word byte and the actual deepest call entry.
The original argument home remains observable.

All 22 private compiler invocations succeed, with 20 current objects and two rejected historical objects.
The rejected Debug object reread its argument home after callbacks.
An explicit consumed capture corrects that read, and a retained counterexample rejects the old object.
Sixteen unchanged support objects receive no new compilation credit.
Eleven compiler PDB versions across ten paths are hashed and removed.
No target, project, archive, or linked image is built or run.

The complete 80-byte dispatch table still binds the two tick slots.
Four known context routes replace EAX before their status decisions, without a generic call-as-kill assumption.
General volatile registers, returned flags, dynamic consumers, faults, concurrency, and physical private frames remain unqualified.
Evidence is in `.local/network/socket-tick-pair-readable-v1/evidence.json`.
### Worker channel availability at 006234D0 and 006234F0

The 27-byte enabled query and 257-byte remaining query now use readable C++ in the existing worker status unit. They preserve AL-only gates, signed DWORD tests, and complete DWORD returns. The manager read precedes the cached decrement import. Normal releases retain that target, while unwind cleanup reads the import afresh.

The held reference is published after increment returns. The temporary output is then read again before its release. A local guard preserves the native held-reference unwind action without a catch. It becomes inactive before normal held release. Native state one is never published, so the source adds no temporary unwind guard.

Ten CPP and two MASM private compiles passed with the current source policies. Each provider matches 932 completed cases and 40 exception projections per decoded stream. Separate native and current guard graphs match 932 cases each. Exception projections assume ordinary C++ dispatch, nonthrowing Win32 imports, and one successful cleanup. They do not prove runtime dispatch, secondary exceptions, private frame identity, or hidden register observers.

The complete worker caller, acquisition helper, ready helpers, clock, and unchanged siblings have native byte and operand evidence. No helper, backend, owner, or new body receives recovery credit. The borrowed manager cell remains unowned. Evidence is in `.local/network/worker-channel-availability-readable-v1`.

### Socket receive and CRC word at 005C63A0 and 005C5A00

The complete 1,917-byte receive function now uses readable C++ in its existing unit. The existing 222-byte CRC reader now returns its genuine DWORD result. Success retains the updated cycle-high word with AL one. Failure retains the updated rejection-high word with AL zero. Three production predicates and four test assertions select AL explicitly.

Receive preserves phase dispatch, late original argument reads, address copies, and configuration publications. The CRC upper 16 bits remain in digit accumulation and the full DWORD htons packet. The API result is consumed through AX. Both configuration branches read their limit before publishing A6. Earlier objects with the reversed order remain as rejected witnesses.

Five receive instruction graphs each match 551 completed cases and five entered prefixes against a separate scalar description. All native and Release root instructions are entered. All Debug root instructions are also entered. The separate CRC proof matches 579 completed cases and five entered prefixes in each of five graphs. Prefixes receive no return or runtime exception credit.

Native CRC table storage is writable, while the existing constexpr table remains read-only. Its polynomial summary requires unchanged recorded table contents. Mutable table behavior and output aliases into the table remain unqualified. Error format cells are also writable. Formatting assumes their recorded percent-d contents and disjoint output cells.

Thirty-five private compiler attempts produce 28 current objects and six historical objects. One attempt fails before object production. All 101 source property blocks are checked, and selected unit flags remain unchanged. Seventeen successful Debug PDB versions across fourteen paths are hashed and removed. No target, project, archive, or linked image is built or run.

The sole receiver caller forwards incidental EAX through the second tick. Two canonical context routes replace it before status decisions through concrete current definitions. No call is treated as a register kill. Ordinary API summaries do not prove backend reachability, hidden register observers, private address identity, faults, or concurrency. Evidence is in `.local/network/socket-receive-phase-readable-v1/evidence.json`.

### Ring copy and transfer bodies at 10012E50, 10012C20, and 10012C80

Three existing C++ providers now preserve the complete 313-byte native ring-transfer group. The remaining forward-copy assembly fragment is removed. Copy reads and updates its original count home after every segment. Later segments reload all five native argument homes in order. Read and write preserve their distinct descriptor captures and late input or output homes.

Copies remain forward DWORD operations followed by BYTE operations, including overlap. Address arithmetic wraps as DWORDs. Signed repeated subtraction retains negative indices and nonpositive capacities. No clamp, progress guard, or memory-copy substitution is added. An old count-four copy leaves its count home unchanged, while native and current code publish zero.

Each of five decoded streams matches 745 completed copy cases, 429 read cases, and 402 write cases against a separate scalar description. They also enter 84 copy prefixes, 116 read prefixes, and 143 write prefixes each. All 142 native, 359 Debug, and 183 Release root instructions are entered. Prefixes receive no completion, fault, exception, or termination credit.

Standalone copy homes remain public. Composed private argument packets match by role and full value within the measured 168-byte private and control domain. Physical private addresses and private observers remain unqualified. DF must be clear. Void return contracts remain unchanged, and unresolved volatile-register or flag consumers remain explicit frontiers.

Thirty-one private compiler attempts produce 30 final objects and one baseline-label rejection before object production. The rejected source, log, command, input map, and PDB hash remain retained. Fifteen other functions retain identical code and relocation maps in each configuration. All 101 source property blocks are checked. Sixteen observed PDB versions across fifteen paths are hashed and removed.

Original import thunks and current source bridges have logical target bindings. No complete DLL, final export placement, mutable-import behavior, or physical import-topology equivalence is claimed. No target or test is run, and no project, archive, or linked image is built. Evidence is in `.local/network/rts-ring-transfer-readable-v1/evidence.json`.

## Worker-channel pump in C++

The complete worker pump at `00626030..0062627E` now uses C++ in its existing unit. It retains the signed 64-record gate and ordered record updates. Both copies preserve forward DWORD and BYTE accesses, including overlap behavior.

Two scope guards implement the original unwind actions without catches. Replacement cleanup reads the current acquired slot. Reply cleanup stays armed during its normal release and reads the current slot during unwinding. Each nonnull release reads the current atomic-import target.

Private Debug and Release objects bind the genuine acquisition, replacement, decoder, and view providers. The decoder remains assembly with its original typed-exception frontier. The proof adds no backend, storage-owner, final-link, or exception-runtime credit.

Finite instruction comparisons include normal returns and selected escaping cleanup actions. Large copies and private collisions retain entered-prefix limits. Physical frames, arbitrary hidden-register observers, secondary-exception handling, and void EAX residues remain qualified.

The packet is `.local/network/worker-channel-pump-readable-v1/evidence.json`. It records all private compiler attempts, current objects, native addresses, cleanup metadata, and observed PDB versions.

## Worker payload handler in C++

The complete handler at `0066C7B0..0066C93C` now uses C++ in its existing protocol unit. The greeting and reply siblings keep their complete code and relocation maps. No header, data owner, or build rule changes.

The original reader argument home becomes the output-reference slot. Normal and exceptional cleanup preserve its required reloads. The second argument stays late until successful key initialization. Ordered BYTE comparisons retain first-mismatch and zero-count behavior.

The handler preserves full DWORD status returns and the AL-only key gate. One unwind guard adds no catch and no new `noexcept` promise. The decoder remains assembly with its genuine typed-exception frontier. The 1,101-byte decode dependency remains unrecovered.

Static comparisons cover normal returns, selected cleanup actions, and entered-prefix limits. Private frames, hidden callback registers, backend reachability, and exception-runtime behavior remain qualified. The packet is `.local/network/worker-payload-readable-v1/evidence.json`.

## Worker tree constructors in C++

Four complete constructors now have readable definitions in the existing protocol unit. Their native spans start at `0066F490`, `0066F500`, `0066F630`, and `0066F6A0`. Each span has 106 bytes. Pointer-home captures, pointed BYTE reads, node publications, and fresh DWORD reloads preserve native order. Only `0066F500` allocates 48-byte nodes. The other three allocate 24-byte nodes.

The constructors preserve full receiver returns and add no cleanup or null guard. Static comparisons include the genuine 29-byte allocator and explicit opaque allocation effects. Each of five instruction graphs and a scalar schedule passes 636 returns and 540 entered prefixes. Private frames, physical output-pointer residence, arbitrary backend behavior, faults, and exception-runtime behavior remain qualified.

The greeting remains native because its actual private input bytes lack preceding definitions. No fabricated initialization or partial greeting recovery is claimed. The packet records 12 successful compiler invocations, ten current objects, and two rejected initial objects. It also records all six hashed PDB versions and the node-size correction. Evidence is in `.local/network/worker-tree-constructors-readable-v1/evidence.json`.

## Worker packet copy constructor in C++

The complete constructor at `0066A5E0..0066A856` now has a readable definition in the existing protocol unit. Its five forward copy runs retain paired DWORD accesses and overlap behavior. String flags, padding, and later members keep their native publication order. The original source argument home becomes a length cell. Its post-reserve reload remains at the original public address.

One unwind guard restores the native first-string cleanup action without adding a catch. Full receiver returns and RET4 remain intact. Five instruction streams and a scalar schedule each pass 105 returns, 19 cleanup projections, and 23 entered prefixes. Native cold branches, unused emitted helpers, physical frames, hidden registers, opaque backends, and fault behavior keep explicit limits.

The two native callers construct directly into the pending packet at this function's entry ESP plus eight. Their true output address is preserved. The greeting's undefined private inputs and the earlier null-route EDX frontier remain unresolved. No fabricated initialization, partial reply conversion, or dependency credit is added. Evidence is in `.local/network/worker-packet-copy-readable-v1/evidence.json`.

## Packet consumer constructor at 00665CB0

The complete 624-byte constructor now has readable C++ in the existing protocol unit.
It keeps the by-value packet at its original address and returns the full receiver pointer.
Its last argument supplies a flag byte, then receives the payload pointer.
Cleanup reads that same pointer home again when required.
The four native cleanup states retain their original order without a catch handler.
Normal release keeps the original field-write schedule.

The static proof compares five instruction streams with a separate scalar schedule.
Each stream has 62 returns, 41 cleanup projections, and nine entered prefixes.
The cleanup projections require ordinary exception dispatch and the stated API effects.
Private frames, secondary exception behavior, hidden register observers, and deeper backends remain outside the proof.
The initial tail-copy ordering defect and both superseded objects remain in private history.
No complete reply or greeting recovery is claimed.

Evidence: `.local/network/worker-packet-consumer-readable-v1/evidence.json`.

## Protocol reply at 0066C490

The complete 800-byte reply now has readable C++ in the existing protocol unit.
It preserves both original argument slots, full status results, and all six cleanup states.
The first slot becomes a live reference output, and cleanup reloads it when required.
The code adds no catch handler or padding initialization.
The packet ledger proves publication of every structurally consumed byte before the consumer call.

The proof has 141 ordinary model returns, one logical-only return, thirteen cleanup projections, and thirteen entered prefixes per stream.
The logical-only return earns no native return equivalence credit.
Private frames, hidden observers, indirect invalid buffers, deeper backends, and operating-system exception dispatch remain qualified.
The greeting and typed decoder frontiers remain native.

Evidence: `.local/network/worker-reply-readable-v1/evidence.json`.
## Protected lock wrappers in C++

The existing lock lifetime unit now uses direct C++ calls instead of naked inline assembly.
`initialize_protected_lock_005f5870` covers the native twelve bytes at `0x005F5870..0x005F587B`.
`destroy_protected_lock_005f5880` covers the native twelve bytes at `0x005F5880..0x005F588B`.
Both functions pass the first argument to one Windows API and return without stack cleanup.
The native imports at `0x006E92EC` and `0x006E92F0` identify `InitializeCriticalSection` and `DeleteCriticalSection`.
The C++ functions retain their void results and cdecl declarations.

The retained native text contains twenty-one direct references to initialization and forty-four to destruction.
Existing source callers and declarations remain unchanged, including callers that pass an unused second cdecl argument.
Private Debug and Release objects compile successfully.
Each body calls its expected stdcall import. Debug also adds compiler checks for stack balance.
The compiler emits a caller-owned return in both configurations.

This evidence does not prove private stack layout, caller-saved register values, API fault behavior, or indirect calls.
No component build, linker, original executable, or original DLL ran.
Evidence: `.local/network/protected-lock-readable-v1/evidence.json`.

## Protected-context shutdown registration in C++

The existing `register_protected_context_exit_005c21a0` now uses a direct C++ call.
Main `005C21A0..005C21AB` contains its complete twelve-byte body.
The function registers `destroy_protected_contexts_005c21b0` with the recovered CRT provider `register_exit_006c4f40`.
The callback address remains unchanged through the existing void callback type.
The code does not add a host CRT call or a new callback adapter.
Its existing void declaration and startup caller remain unchanged.

Static image evidence confirms the CRT slot at `0071E48C` points to startup at `005C2050`.
That startup calls context initialization at `005C2060` and then transfers to the registration function.
Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
Both objects retain the callback relocation, the CRT call relocation, stack balance, and the provider result in EAX.
After relocation, the Release body matches all twelve native bytes.
Debug adds a frame pointer and uses an ADD instruction to discard the callback argument.

Private evidence remains in `.local/network/protected-exit-readable-v1`.
It includes the source and compiler hashes, object hashes, native and compiled disassembly, and static comparison results.
Both new object files were removed after their hashes and disassembly were recorded.
The proof treats the CRT provider and cleanup body as opaque dependencies.
It does not prove callback execution, faults, exception contexts, or private stack identity.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable socket-object index calculation

`socket_object_index_005c6b50` now uses C++ signed division in its existing source unit.
Main `005C6B50..005C6B6C` contains its complete 29-byte body.
The function subtracts the socket storage address with unsigned DWORD arithmetic.
It then treats the wrapped difference as signed and divides by twelve with truncation toward zero.
This preserves negative offsets and misaligned addresses without a pointer-subtraction assumption.
It adds no pool bounds or alignment guard.
The existing declaration, port-token caller, and build entries remain unchanged.

The native sequence multiplies by `0x2AAAAAAB`, shifts the high product, and corrects negative rounding.
A private arithmetic proof uses twelve remainder intervals for each sign.
The intervals cover every signed DWORD difference, including both signed limits.
The proof bounds the multiplier error for every quotient in each interval.
This proves the native rounding rule matches signed division by twelve.

Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
Debug emits signed IDIV by twelve.
Release emits the multiply-and-shift form with the correct storage relocation.
The static comparison contains 10,240 emitted-body fixtures across both configurations and four relocated storage addresses.
The fixtures cover signed boundaries, remainder boundaries, pool indices, negative differences, and pointer wrap.
Both emitted bodies retain the signed result, stack balance, and frame pointer.
The existing socket-token check source remains unchanged and was not run.

Private evidence remains in `.local/network/socket-index-readable-v1`.
It contains the retained before-source, native and compiled disassembly, compiler commands, hashes, arithmetic proof, and comparison results.
Both new object files were removed after their hashes and disassembly were recorded.
The arithmetic proof covers all signed differences, but the emitted-body comparisons use finite fixtures.
Faults, flags, private stack aliases, caller-saved register residue, and asynchronous effects remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable socket-pool predicates

Both existing socket-pool scans now use C++ in the same source unit.
Main `005C6CF0..005C6D1E` contains the complete 47-byte state-1 predicate.
Main `005C6D20..005C6D3B` contains the complete 28-byte active-socket predicate.
Their bool declarations, callers, storage owner, and build entries remain unchanged.
These functions already had recovery credit.

The state-1 scan reads the active byte, mode byte, and state DWORD in that order.
A failed earlier condition suppresses each later read for that slot.
The active-socket scan reads only the active byte.
Both scans visit the first slot before the signed address comparison.
The C++ versions retain the modular address increment, signed bound, and early return.
They add no fixed-count replacement, pointer guard, or state write.

Private evidence remains in `.local/network/socket-pool-predicates-readable-v1`.
Fresh LLVM disassembly matches all 75 native bytes in the original image.
Native callers at `005C53BF` and `005C6360` consume the result with `TEST AL,AL`.
The current C++ callers also use the existing bool declarations.
The high EAX bits remain outside this verified return contract.

Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
The byte-memory comparison contains 2,768 native-versus-compiled cases.
The fixtures place successful matches at every slot and include absent flags, absent modes, and other states.
Four storage addresses cover ordinary placement, zero, signed-bound crossing, and address wrap.
Every selected native and compiled instruction enters the comparison.
Public access sequences, unchanged bytes, AL results, stack balance, and nonvolatile registers match.
The existing socket-pool check source remains unchanged and was not run.
Both new object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The comparison keeps public byte memory separate from the private stack.
High EAX bits, other caller-saved residue, flags, faults, exceptions, asynchronous effects, and complete socket integration remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Worker channel status chain

Main `00665820..00665848` checks channel readiness in 41 bytes.
Main `00665880..006658B1` computes remaining time in 50 bytes.
Relative expiry at `006657E0..006657F9` has 26 bytes.
The byte predicate at `006A0690..006A0696` has seven bytes.
Lower expiry at `0065F430..0065F45F` has 48 bytes.
These five existing functions now use C++ in the existing status unit.

Readiness retains its complete zero-or-one DWORD result.
Remaining time retains its complete wrapped DWORD result.
The three byte-result functions promise only AL.
The two corrected declarations no longer promise incidental upper EAX bits.
Known callers inspect AL or capture the complete time result.
The native sibling at `00665800` remains unchanged and receives no recovery credit.

Relative expiry publishes its adjusted offset in the original argument home.
The later deadline check reads that same home after the clock callback.
A private implementation receives the genuine home address.
It does not replace the home with a copied formal value.
The native and compiled access schedules include callback mutations and descriptor aliases.

Eight private Debug and Release object compilations passed.
The static comparison has 602 fixtures per function in five separate instruction streams.
Each stream has 2796 returns and 214 entered prefixes across the five functions.
A separate scalar schedule checks their public accesses and meaningful results.
All selected native and compiled root instructions enter the comparison.
The unchanged 220-byte clock is a genuine opaque dependency.

Private-frame collisions, unpublished reads, and clock exceptions receive only entered-prefix credit.
Physical private frames, hidden observers, faults, volatile register residues, and universal flags remain unqualified.
The evidence does not qualify clock backend behavior or final linked placement.
No original, recovered, or test target ran.
Evidence remains in `.local/network/worker-channel-status-chain-readable-v1`.

## Readable socket dispatch getters

Ten existing socket dispatch functions now use C++ in the same source unit.
Their declarations, table entries, callers, and build entries remain unchanged.

| Native entry | Final byte | Bytes | Result |
| --- | --- | --- | --- |
| `005C53F0` | `005C53F6` | 7 | First float parameter |
| `005C5400` | `005C5406` | 7 | Second float parameter |
| `005C5450` | `005C5459` | 10 | Socket state |
| `005C5460` | `005C5472` | 19 | Send capacity |
| `005C5480` | `005C5490` | 17 | Receive size |
| `005C54A0` | `005C54B0` | 17 | Send interval |
| `005C54C0` | `005C54D5` | 22 | Receive interval |
| `005C55A0` | `005C55AC` | 13 | Send buffer |
| `005C55B0` | `005C55BC` | 13 | Receive buffer |
| `005C5750` | `005C5762` | 19 | Readiness in AL |

Both float functions retain the native constant load into ST0.
The integer functions capture the detail pointer once and retain the native field widths.
Send capacity reads a DWORD before the low-word mask.
A volatile local preserves that full read in the compiled Release body.
Receive size reads a word, send interval reads a byte, and receive interval reads a word.
Both buffer functions add the same `0x127` offset with DWORD wrap.
Readiness compares the signed cooldown against zero and returns the result in AL.
The code adds no pointer guard, state write, or alternative buffer.
These functions already had recovery credit.

Private evidence remains in `.local/network/socket-dispatch-getters-readable-v1`.
Fresh LLVM disassembly matches all 144 native bytes in the original image.
The static comparison also confirms all ten addresses in the native table at `00753118`.
Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The current compilations use the project Windows definitions, `/Oy-`, and `/Od` or `/O2`, without runtime instrumentation.

The byte-memory comparison contains 20,800 integer cases.
Five detail addresses cover ordinary, unaligned, zero, overlapping, and wrapped placement.
The values cover all repeated-byte patterns, signed limits, and mixed header words.
Every selected integer instruction enters the comparison.
Public read widths and sequences, unchanged data bytes, integer results, stack balance, and nonvolatile registers match.
Readiness comparisons qualify only AL.
Four separate float contracts confirm one native FLD instruction and the correct constant relocation, with no additional float operation.
The existing socket dispatch check source remains unchanged and was not run.
Both current object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The comparison separates public data from stack frames and incoming argument homes.
The Release capacity function reuses its dead argument home for the volatile local.
Argument-home contents and private stack identity remain unqualified.
High EAX bits for readiness, flags, faults, exceptional x87 state, asynchronous effects, and complete socket integration also remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable context receive-queue wrappers

Three existing receive-queue wrappers now use C++ in their original source unit.
Their declarations, callers, queue bindings, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `read_context_received_005c2f70` | `005C2F70..005C2F8C` | 29 |
| `context_receive_head_005c2f90` | `005C2F90..005C2FA8` | 25 |
| `clear_context_received_005c2fb0` | `005C2FB0..005C2FCC` | 29 |

The read wrapper captures all three argument values before the queue call.
It passes the output pointer, count, and wrapped ring address in the native order.
The head wrapper reads its output argument home after the head callback, then publishes the returned pointer.
The clear wrapper captures the context before the used-count callback and retains that context afterward.
It forwards every used-count result, including zero and negative words, without a new guard.
These functions already had recovery credit.

Private evidence remains in `.local/network/session-receive-wrappers-readable-v1`.
Fresh LLVM disassembly matches all 83 converted native bytes in the original image.
The static comparison also composes the unchanged eighteen-byte native used-count provider and its current C++ body.
That dependency receives no new recovery credit.

Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The current compilations use the project Windows definitions, `/Oy-`, and `/Od` or `/O2`, without runtime instrumentation.
The static comparison contains 360 callback-flow cases across the two configurations.
The fixtures cover wrapped contexts, signed count limits, zero counts, callback register changes, and selected incoming-home mutations.
Every selected wrapper and composed used-count instruction enters the comparison.
The queue targets, argument words, callback order, output writes, stack balance, and nonvolatile registers match.
The used-count source body remains unchanged.
Both current object files were removed after their hashes and disassembly were recorded.

The queue callbacks remain opaque typed boundaries.
Their bindings still target the original RTS interfaces and do not qualify as recovered queue providers.
Release forwards the read through a tail call that reuses its incoming argument homes.
Release clear retains the pending argument word, but Debug uses a different temporary stack arrangement.
Incoming-home contents, private stack identity, and pending-word residence remain unqualified.
The model does not prove genuine queue internals, arbitrary callback observers, void-return EAX, faults, exceptions, asynchronous effects, or complete session integration.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable socket availability and list predicates

Three existing predicates now use C++ in their two original source units.
Their declarations, callers, global fields, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `ipv4_available_005c7d30` | `005C7D30..005C7D53` | 36 |
| `ipx_available_005c7e70` | `005C7E70..005C7E93` | 36 |
| `socket_list_open_005c6ec0` | `005C6EC0..005C6ECD` | 14 |

Each availability function reads the network-started byte before the family-ready byte.
It reads the family count only after both flags pass.
A signed positive count returns the complete integer one.
Every other path returns the complete integer zero.
The list predicate reads its signed count once and returns the positive comparison in AL.
The code adds no startup call, count normalization, retry, or state write.
These functions already had recovery credit.

Private evidence remains in `.local/network/socket-availability-readable-v1`.
Fresh LLVM disassembly matches all 86 native bytes in the original image.
Four private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.

The byte-memory comparison contains 396 native-versus-compiled cases.
The fixtures include zero and nonzero byte flags, negative counts, zero counts, positive counts, and both signed limits.
Every selected native and compiled instruction enters the comparison.
The public read sequence matches the separate scalar condition, including suppressed reads after a failed flag.
The resulting integer words, list AL result, unchanged global bytes, stack balance, and nonvolatile registers match.
All four executable-section direct-call candidates for the list predicate immediately use `TEST AL,AL`.
The existing availability and lifecycle check sources remain unchanged and were not run.
All four current object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The list predicate does not qualify high EAX bits.
Other caller-saved residue, flags, faults, exceptions, asynchronous effects, and complete socket startup remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable context socket and report interfaces

Two existing context interface functions now use C++ in their original source units.
Their declarations, callers, and build entries remain unchanged.
`context_socket_005c2e30` covers all eight native bytes at `005C2E30..005C2E37`.
`read_context_report_005c2fd0` covers all 31 native bytes at `005C2FD0..005C2FEE`.
These functions already had recovery credit.

The socket getter reads the unaligned DWORD at context offset nine and returns the complete pointer word.
Its address calculation retains DWORD wrap and adds no null guard.
The report wrapper captures capacity, output, and context in the native order.
It passes the actual incoming capacity home as the queue's type-output pointer.
It also forwards that pointer in EDX, as the native call does.
The separately captured capacity remains the signed size argument, even when the callback changes the original home.
The message queue receives the wrapped context offset `0x86`.

Private evidence remains in `.local/network/context-interface-readable-v1`.
Fresh LLVM disassembly matches all 39 native bytes in the original image.
Four private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use the project Windows definitions, `/Oy-`, and `/Od` or `/O2`, without runtime instrumentation.
The static comparison contains 606 cases across both configurations.
Every selected native and compiled instruction enters the comparison.
The getter cases retain its read width, address, and pointer result.
The report cases retain incoming-home read order, callback arguments, EDX, output writes, AL, stack balance, and nonvolatile registers.
They include output buffers that alias the published capacity home.
The check also confirms that the callback's separate size argument does not occupy that home.
All four current object files were removed after their hashes and disassembly were recorded.

The message queue remains an opaque typed callback boundary.
Its original RTS binding does not qualify as a recovered queue provider.
The byte-memory model does not establish host mapping, fault behavior, or actual queue execution.
High EAX bits for the report, private frame identity, exceptions, asynchronous effects, and complete session integration remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.
