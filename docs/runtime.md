# Runtime bindings

`src/runtime/rts.h` declares native exports from the local `rts.dll`.
`src/runtime/rts_bindings.cpp` connects recovered address-named calls to those exports.
The original executable import thunks and DLL export table supply the evidence.
These bindings do not count as new recovered function bodies.

## Main allocator import boundary repair

Main `005CFCE4..005CFCE9` contains `FF25E4966E00`, a six-byte jump through import slot `006E96E4`.
The named RTS import is `?_memAlloc@@YA?AW4success@@PAPAXK@Z`, with hint 150.
Its RTS export has ordinal 151 and address `1000C530`. It is not a forwarder.
The boundary retains two argument words and the complete 32-bit status result.

Four scoped pragmas now make the existing C++ definition emit that jump in both normal library builds.
The previous Debug body contained 40 code bytes and eight padding bytes, including two runtime-check calls.
The previous Release body contained ten bytes, including an EBP frame before the jump.
The repaired bodies contain six bytes, with ten separate padding bytes in Debug.
Native slot binding reproduces all six original bytes. The source signature, import name, callers, and target membership remain unchanged.

Both normal builds pass with zero warnings and errors.
Each complete object retains 44 other code streams with identical bytes, padding, flags, and relocation targets.
Each archive retains one allocator provider, 1,690 exact other member payloads, and eleven exact assembler payloads.
The checker permits only timestamp differences in those eleven members. This build changes none of their timestamps.
Other functions retain their runtime-check data. This repair does not qualify those functions or their callers.

The checker retains every metadata difference. Debug changes `.debug$S`, `.debug$T`, and `.chks64`.
Release changes `.chks64` and adds one 16-byte `.debug$F` record for the allocator.
The SDK `FPO_DATA` layout decodes that record as start zero, length six, zero local words, two argument words, and zero flags.
Other non-code sections remain exact after relocation-identity comparison.
This bounded metadata review does not prove complete CodeView or original metadata semantics.

The first checker stops on path casing. Its successor stops on an incorrect zero-argument frame-record expectation.
The corrected reader retains both failed checks and changes neither compiled code nor input file identities.
No compiler or build retry follows these reader corrections.
The final static receipt is `.local/core/main-allocator-shared-v1/whole-unit-comparison-03.json`.
Its SHA-256 is `aeac41057f31e7127cdbdebb5c714ebb70a480b17c31dec77462b707fdc3a860`.
All 196 fixed inputs match before and after the check.

The post-build snapshot retains 3,754 files and 186,298,743 bytes. All 7,508 source/copy byte identities match.
Its receipt SHA-256 is `22df4604f12ac4901bc004c103bcca2e40346384dd6cd98284419598045cbbc3`.
This snapshot does not prove complete external-write coverage.
Final import binding, allocator composition with BGCar, and drop-in compatibility remain unqualified.
The total stays 3,911 bodies. No original component or recovered runtime runs.

## Existing runtime import bindings

`tools/make-rts-import-library.ps1` reads named exports with LLVM and creates a Win32 import library.
The generated files stay in `.local/runtime`.
No original DLL loads during this command.

The file-open thunk at `0x005CFD0E` calls `libfileOpenRead`, not plain `fileOpenRead`.
The archive behavior remains in the original runtime.
The directory-search cleanup at `0x005CFD32` returns no value.
The version thunk at `0x005CFD92` returns `productVersionString`.
The timestamp thunk returns both words of the original 64-bit value.
The game seed explicitly uses only its low word.
The scheduler uses the complete timestamp.
The filename and PIFF container imports also passed the link-only symbol check.
The file field readers and scheduler callback replacements passed the same check.
The four-byte native device object stores an implementation pointer, not a Windows device handle.
Its constructor, destructor, open, close, and control methods passed the import symbol check.
The Windows version and image file imports also passed that check.
No device access or original library code ran.
The BMP byte, word, and seek imports passed the same link-only check.
The private `_fileReadUint32` and `_fileReadInt32` names retain their original underscores.
The ring-buffer exports and `PersistentObject::release` also passed the link-only symbol check.
Static call sites supply their argument and calling conventions.
The packet read, tail, available-space, and write exports passed the same symbol check.
The product version parser and major/minor getters also passed that check.
The four archive transfer methods passed a link-only check against their exact decorated exports.
These methods transfer bytes, persistent objects, strings, and pointers.
The check did not run native archive code.
The unsigned `fileSize` export passed the same link-only symbol check.
The current-position export and existing home-directory export passed the same link-only check.
They retain the native unsigned-long position and const character-pointer return types.
The directory push/pop exports and failed-load callback getter passed the same link-only symbol check.
The callback getter uses the actual `eFailedLoadReturnFlags` return type and one integer argument.
The message-queue initializer and four-argument `ringbufInit` export passed the same link-only symbol check.
Original DLL instructions prove the ring-buffer initializer's four stack arguments and unchanged caller cleanup.
The wave loader interprets its returned bits as a signed count before it allocates the input block.
The four Main profile bindings now select existing recovered RTS providers through exact symbol aliases.
They retain the existing native-layout object addresses and add no forwarding bodies or replacement profile objects.
The constructor, initializer, uninitializer, and destructor add no recovered-body count.
Other RTS imports remain genuine imports. The full native profile registry still requires unresolved pool storage.

The Main startup and shutdown bindings now use exact aliases to the recovered `rtsBegin` and `rtsEnd` providers.
Both bindings retain the native cdecl stack slots and DWORD return layout.
The startup alias retains all bits in the third argument slot.
The two removed forwarding functions were uncounted bindings. Their removal adds no recovered body.
Other native startup dependencies and unproven storage extents remain unresolved.

The compiled binding object linked against the generated import library on October 13, 2026.
This link-only check proves that the declared symbol names exist.
It does not prove runtime behavior or full object-layout compatibility.
The check executable did not run.
The focused recovery executables contain no original DLL imports.

The full runtime library still needs source recovery.

The session callers reuse the actual ring-buffer exports through the canonical runtime bindings.
The message reader uses the exact `?read@messageQueue@@QAE_NPAKPADH@Z` export.
Its declaration retains the unsigned-long output pointer, character buffer, signed capacity, and native member calling convention.
The complete binding object and the new read declaration pass the local link-only check.
These import bridges add no recovered-body count and provide no replacement queue implementation.
The check executable did not run, and no original DLL loaded.

The graphics caller now uses the exact native `fileShortName` export with a const character-pointer return.
Its `PapyFile*` argument and decorated name pass the local link-only check.
No original runtime code or native file operation runs for this check.

The track startup uses the exact native `fileSetFailedLoadCallback` export and its original callback enum type.
Its decorated export passes the local link-only probe. That executable remains unexecuted.
The bridge at `0x005CFF24` retains the original six-byte jump through import entry `0x006E950C`.

The socket close bridge at `0x006C3776` retains the original six-byte import jump.
The original `wsock32.dll` import at `0x006E9404` uses ordinal three.
The installed 32-bit Windows module forwards that ordinal to the actual WinSock2 `closesocket` provider.
The source retains the native socket argument and `__stdcall` convention.
Neither bridge adds a recovered-body count or supplies a substitute implementation.
The byte and target comparison is `.local/core/application-startup/check-import-bridges.ps1`.

The existing CPU-counter binding now resides in `src/runtime/cpu_counter.cpp`.
This separation prevents a counter call from pulling unrelated original DLL imports into a focused check.
The binding retains its existing `__rdtsc()` implementation and 64-bit return value.
It is not the recovered Main import jump or the complete RTS provider.
The original game bridge at `0x005CFCFC` jumps through import entry `0x006E96D4`.
The original RTS export at `0x10012F00` contains 27 bytes and one `RDTSC` instruction.
It returns the timestamp in EDX:EAX without serialization or a context switch.
The separation and caller updates add no recovered-body count.

A later isolated Main-boundary probe emits the native six-byte import jump in both configurations after slot binding.
Its Debug object also adds RTC initialization and shutdown entries with two undefined runtime-check providers.
Release has no RTC contribution. The complete objects therefore remain private, without a metadata waiver or shared provider switch.
The inspection report SHA-256 is `2fc7f0fe46ca484bb9d7605bba397478a2579420afcf2186a5c311177ac5d645`.
Root matched 22 retained artifacts, 77 selected inputs, and both physical code spans before this note.
The linker-stub selection option, final import mapping, and focused-check compatibility remain separate work.
No original component or recovered runtime runs.

A later ordinary C++ forwarding candidate matches the complete six-byte Main boundary in both isolated configurations.
It removes the earlier Debug RTC lifecycle contributions without assembly or changed command flags.
Both complete objects contain one import-slot relocation and no frame, helper, executable padding, or private storage.
The broad runtime header still contributes two unrelated linker aliases for directory and Windows-version helpers.
The candidate therefore remains private, without a shared provider switch or recovered-body count.

Its complete inspection remains in `.local/network/main-timestamp-readable-v1/inspection.json`.
The SHA-256 is `316a40effae99b3ee85b1beace1b5e393239717e10f960f050610864d6a2695f`.
Before this note, independent inspection matched all 68 recorded inputs. Four individual static LLVM reads return zero.
The next source boundary needs narrow import declarations and explicit component-specific selection, without changing focused-check import policy.

Final linking, original metadata semantics, import mapping, and the complete RTS provider remain unqualified.
No original component or recovered runtime runs.

## Main-only timestamp object target

`src/runtime/main_cpu_counter.cpp` now supplies the Main boundary through opt-in object target `nr2003_main_timestamp_boundary`.
Its narrow import header declares only the existing C function. It adds no storage, linker alias, fallback, or assembly.
Both actual CMake target builds pass in a fresh private build directory.
Each complete object contains six code bytes, `FF2500000000`, and one DIR32 relocation at offset two to `__imp__rdtsc`.
Binding that operand to original slot `006E96D4` reproduces Main `005CFCFC..005CFD01`, `FF25D4966E00`.

Neither object contains a private frame, helper, executable padding, writable state, or RTC contribution.
Their directives contain only the selected MSVC runtime and OLDNAMES libraries. Both unrelated runtime-header aliases are absent.
The emitted jump preserves the native register, flag, stack, and import-slot access sequence before provider entry.
Metadata semantics, actual slot contents, final import mapping, and the complete RTS provider remain unqualified.

Generated project checks retain one boundary source and exclude the target from the default, recovered-archive, and focused-check dependency graphs.
The Visual Studio object-target archives each contain one member equal to the inspected standalone object.
Both existing recovered archives remain byte-identical. Their intrinsic provider selection does not change.
The future Main source set must select this boundary instead of that intrinsic, without relying on archive extraction order.
This change does not provide a replacement executable or add recovered-body credit.

Evidence remains in `.local/main-timestamp-target-v1`.
The object inspection SHA-256 is `04513ee428682b6181a1d75af8162b92752c047729fcd6eb9e8d608d697f55ec`.
The selection and archive inspection SHA-256 is `bb2852602e2cbcfe9d685c4b078d9422272cd16776b687a7f3718ec55979bce3`.
Before this note, independent inspection matched all 71 object-check inputs. Four individual static LLVM reads returned zero.

The first XML reader failure remains retained, followed by a reference-item correction without a build retry.
No original component or recovered runtime runs.

### Link-only timestamp import probe

Both target objects also link with the generated RTS import library in separate private, no-entry DLL probes.
No recovered archive or intrinsic object enters either link.
Each map selects the canonical boundary at `00401000` from its explicit object and a library import thunk at `00401006`.
Both six-byte jumps address IAT cell `00402000`, whose sole named import is `rts.dll!rdtsc`.
The static original export relation matches RTS name `rdtsc`, ordinal 316, and address `10012F00`.
The probes therefore contain twelve declared executable-content bytes, not only the boundary's first six bytes.

Each probe records both absolute operands as HIGHLOW relocations, at RVAs `1002` and `1008`.
Static checks cover both complete PE files, raw padding, maps, descriptors, lookup tables, import-address tables, and name records.
Both links and four LLVM reads return zero. Neither DLL loads or runs.
The probe's absent entry point and suppressed default runtime libraries do not establish a final Main startup policy.

Evidence remains in `.local/main-timestamp-link-v1/qualification.json`.
Its SHA-256 is `71d7de4d8d7ad26cd81038ef910f766ca404f064d583c96aeb18863bdc8ec5c1`.
Independent inspection matches all ten original and sixteen additional input identities.
This qualifies only the isolated static import probe, not final Main linking, loader selection, original metadata semantics, or complete RTS behavior.
The existing recovered archives remain byte-identical, and the recovery count stays unchanged.

## Main-only loading-head object target

`src/runtime/main_loading_head.cpp` now supplies Main boundary `005CFCEA..005CFCEF` through opt-in target `nr2003_main_loading_head_boundary`.
Both actual Debug and Release target builds pass with zero warnings and errors.
Each object contains only the six-byte jump `FF2500000000`, with one DIR32 relocation at offset two.
The relocation targets the neutral import slot `__imp__root_loading_head_import`.
One exact alternate-name directive maps that slot to `__imp_?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`.
Binding the operand to original Main IAT address `006E96E0` reproduces `FF25E0966E00`.

The jump adds no return slot, frame, helper, executable padding, writable owner, or RTC contribution.
It preserves registers, flags, and the stack before provider entry.
Debug retains seven CodeView relocations, and Release retains one associative debug relocation.
Complete physical-object coverage, exact code and directives, and bounded metadata-shape checks pass.
Debug paths, section lengths, and relocation offsets remain distinct from the private prototype's records.
No whole-debug-record or original metadata-semantics claim follows.

Generated project checks retain one boundary source and exclude the target from all other generated dependency graphs.
Each Visual Studio object-target archive contains one member equal to the actual standalone object.
The existing recovered archives remain byte-identical. Their unresolved Main reference and focused-check links do not change.
The source allocates no import slot or shared head storage and bypasses no DLL boundary.
Its `void**` machine return shape does not prove the original `PersistentLoadingInfo**` C++ type identity or lifetime.

Evidence remains in `.local/main-loading-head-target-v1/qualification-01.json`.
Its SHA-256 is `d8b3f7a65b1a3652aeae8e3cfacbfe2c3468cd41e0817c94e2ca37d0b591d376`.
Independent inspection matches all 64 fixed inputs before and after the check.
Final import selection, Main source-set composition, original mapping, RTS export publication, and complete component behavior remain unqualified.
The recovery total stays 3,911 bodies. No original component or recovered runtime runs.

### Link-only loading-head import probe

Both normal target objects link with the generated RTS import library in separate private, no-entry DLL probes.
Each map selects the canonical boundary from `main_loading_head.obj` at `00401000`.
The library adds a second six-byte jump at `00401006`.
Both jumps address IAT cell `00402000` for the sole named import `rts.dll!?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`.
The neutral and decorated import-slot labels share that cell. They do not define separate storage.
Import hint zero remains distinct from the static RTS export ordinal 224 at `10001AC0`.

All twelve executable-content bytes and both HIGHLOW fixups at RVAs `1002` and `1008` pass static checks.
Each 2,560-byte PE contains 1,024 header bytes and three contiguous 512-byte raw sections, without gaps or overlay.
Declared section contents contain twelve code bytes, 350 read-only bytes, and twelve relocation bytes.
Separate zero raw tails contain 500, 162, and 500 bytes. These lengths do not prove loader mapping of those tails.
The checks retain import descriptors, lookup tables, name records, maps, and complete metadata hashes.
Original metadata semantics remain unqualified.

Both links and four static LLVM commands return zero. No probe or original provider loads or runs.
The no-entry and suppressed-default-library probe does not establish final Main initialization or runtime policy.
Evidence remains in `.local/main-loading-head-link-v1/qualification.json`.
Its SHA-256 is `d758eed8e262aaa0e15e2411fb621885f7ed4115372722474ed0aaae4cccca05`.
Independent inspection matches all 32 current probe input and artifact identities.
This isolated import result does not qualify final Main composition, actual loader selection, shared-state ownership, or complete RTS behavior.
The recovered archives and function count remain unchanged.

## Socket datagram bridge

The socket datagram bridge at `0x006C37A0` retains the original six-byte import jump through `0x006E9428`.
The original `wsock32.dll` import uses ordinal twenty, which the installed 32-bit provider forwards to `WS2_32.sendto`.
The source retains the six arguments and original `__stdcall` convention through the native `sendto` import.
The byte and symbol comparison is `.local/core/application-startup/check-import-bridges.ps1`.
This bridge adds no recovered-body count. No datagram operation ran.

## Additional native socket imports

Eleven original six-byte import jumps now bind to their actual Windows providers.
The import-slot and ordinal checks also correct two earlier declaration errors without changing the original caller instructions.

| Bridge | Original import slot | Original ordinal | Native target |
| --- | --- | --- | --- |
| `0x006C377C` | `0x006E9410` | 12 | `ioctlsocket` |
| `0x006C3782` | `0x006E9414` | 2 | `bind` |
| `0x006C3788` | `0x006E9418` | 21 | `setsockopt` |
| `0x006C378E` | `0x006E941C` | 23 | `socket` |
| `0x006C3794` | `0x006E9420` | 111 | `WSAGetLastError` |
| `0x006C37AC` | `0x006E9430` | 112 | `WSASetLastError` |
| `0x006C37B2` | `0x006E9454` | 17 | `recvfrom` |
| `0x006C37C4` | `0x006E946C` | 14 | `ntohl` |
| `0x006C37CA` | `0x006E9468` | 9 | `htons` |
| `0x006C37D0` | `0x006E9464` | 4 | `connect` |
| `0x006C37D6` | `0x006E9460` | 8 | `htonl` |

The original module imports all eleven targets from `wsock32.dll` by ordinal.
The installed 32-bit module forwards nine targets to WinSock2.
Its `setsockopt` and `recvfrom` exports retain compatibility wrappers, not direct forwarders.
The generated import library preserves their original module and ordinals through unique source symbol names.
The source does not replace those compatibility wrappers with WinSock2 calls.

The complete bridges match 66 original bytes, eleven import slots, eleven ordinals, and eleven native relocation targets.
The evidence is `.local/core/application-startup/check-import-bridges.ps1` and `check-socket-import-link.ps1`.
The link-only probe contains the two original compatibility imports and nine proven native forwarders.
The probe did not run. No socket operation or original game DLL ran.
These bridges add no recovered-body count.

The address decoder also uses the original bridge at `0x006C37BE`, through import slot `0x006E9470`.
Its original `wsock32.dll` ordinal fifteen forwards to the native WinSock2 `ntohs` provider.
The source retains the six-byte import jump, unsigned-short result, and one-argument `__stdcall` convention.
The byte, slot, ordinal, and native-symbol proof is `.local/core/application-startup/check-import-bridges.ps1`.
The focused address fixture uses that actual byte-order conversion without a socket operation.
This bridge adds no recovered-body count.
