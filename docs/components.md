# Component replacement status

The final target covers all original game components, not only the recovered static library.
No component currently qualifies as a source-built drop-in replacement.

## Local component inventory

The static inventory contains 27 bundled EXE/DLL candidates with 1,314 export records.
All candidates use the 32-bit x86 PE format.
The inventory contains 3,621 ordinary imports and seven delay imports.
These counts describe the local files. They do not prove that every candidate belongs to the original release.

| Candidate files | Export records |
| --- | ---: |
| `NR2003.exe`, `server.exe` | 287 each |
| `config.exe` | 18 |
| `rts.dll` | 333 |
| `rend_ogl.dll`, `rend_dxg.dll` | 41 each |
| `rendserv.dll` | 50 |
| `binkw32.dll` | 81 |
| `ogg.dll`, `vorbis.dll`, `vorbisfile.dll` | 43, 29, 25 |
| `SierraPt.dll` | 32 |
| `psapi.dll` | 19 |
| `dxcompiler.dll`, `dxil.dll` | 2 each |
| Eight `paintkit` DLLs | 3 each |
| `PapyRes.dll`, `oggenc.exe`, `SierraUp.exe`, `validate.exe` | 0 |

The eight paintkit files are `convert.dll`, `filetool.dll`, `play50.dll`, `script.dll`, `soundext.dll`, `spriteeng.dll`, `sprstuff.dll`, and `vectorgfx.dll`.
Zero exports do not remove a component from the replacement target.
Resources, entry points, dynamic loading, and other behavior still require evidence.
Third-party names do not establish provenance or authorize an exclusion.

The static boundary inventory matches 579 imports to bundled export records without a missing export.
This match proves name or ordinal availability only, not the Windows loader's actual module selection or compatible behavior.
Another 116 external import descriptors remain unqualified.

## Current build and remaining requirements

`CMakeLists.txt` defines `nr2003_recovered` as a static library, plus two focused check executables.
All three stay outside the default build. Current recovery does not build these historical targets.

The generated Ninja default graph has no build dependencies.
This graph check forces toolchain metadata and does not qualify compiler setup or any replacement component.

Its first configuration attempt fails after compiler identification. One host identification object remains as evidence.
The second configuration generates the graph without project compilation or linking.
Both attempts invoke host linker argument probes. No original or recovered game code runs.
Evidence remains in `.local/core/component-build-default-v1/evidence.json`.

It also defines opt-in Main timestamp and loading-head boundaries as separate object targets, without consumer links.
The renderer now has its own [loading-head object target](graphics.md#renderer-loading-head-object-target), also without consumer links.
Separate renderer targets also supply the [Archive close and free-table import jumps](graphics.md#archive-free-table-object-target).
These targets do not recover their RTS providers or produce a replacement renderer DLL.
The build does not define replacement targets for the original EXE/DLL files.
The library still exposes the original RTS import library as a link dependency.
Recovered function counts therefore do not measure component replacement readiness.

The [current-allocation getter](physics.md#current-allocation-export) now supplies the exact RTS export body at `1000AF60`, ordinal 241.
Its normal objects reuse the existing counter owner without a host query or duplicate storage.
The current static-library target still does not publish that export in a replacement RTS DLL.

Each component needs evidence for its complete code, state, initialization, shutdown, and dependency paths.
Its exports must retain the required names, ordinals, calling conventions, and data layouts.
Its behavior must retain the existing asset formats, configuration, file formats, and network protocols that it uses.
The complete game also needs evidence across component boundaries.
No static inventory or focused check establishes runtime compatibility.

The [recording backlink leaf](networking.md#recording-backlink-leaf) now matches its complete native body and two data bindings in both normal builds.
Its real consumers include the deactivation route through `005BB2F0`, `005024A0`, and `00502690`.
The base reuses its existing source owner, but end-address storage remains undefined.
Complete recording callers, storage initialization, shutdown, and final component links remain unqualified.
This leaf does not qualify Main or another component as a drop-in replacement.

The private inventory remains in `.local/drop-in-components`.
The current interface report SHA-256 is `68a99e1453cf17c4ded729b799b82e298fed6d6965aa69e5c5c6320fb9f0953e`.
The boundary report SHA-256 is `2531285f7396afa7e6187b10d3002ab8e68c3d5a30f0fe00e34ea226b888a9a0`.
Original binaries, assets, and extracted payloads remain local and untracked.

## Timestamp component boundary

The record writer calls Main address `005CFCFC`, which jumps through import slot `006E96D4` to `rts.dll!rdtsc`.
The RTS export uses ordinal 316 and native address `10012F00`.
The two counter helpers in the recovered archive instead contain intrinsic bodies: seven Debug bytes and three Release bytes, without that import dependency.
Neither helper supplies the complete Main boundary or 27-byte RTS provider.
Changing only a source callee name does not repair the component mapping.

The generated import library supplies the required symbols, but the current focused checks deliberately exclude original game DLL imports.
Actual protected-value and timing consumers reference the core counter. The CRC fixture also references the network counter.
A global import-tail replacement can therefore change those check dependencies.
The eventual Main binding needs a component-specific target and compatible check links, not an unproved fallback.
No current target, counter body, or recovery count changes from this audit.

Evidence remains in `.local/network/record-bank-timestamp-boundary-v1`.
The report SHA-256 is `09dd238dcae88040507b5642c00b12f664e2ac83d54f8b438fa5d37bc7c7747c`.
Independent inspection matched 62 retained artifacts and the captures' 28 and 22 input identities before this note.
This note changes the captured status document only. Historical expectations remain unchanged.
No compiler, linker, original component, or recovered runtime runs for this audit.

Later private timestamp-object evidence appears in [Runtime](runtime.md) and [Physics](physics.md#private-rts-timestamp-boundary).
The Main jump matches after slot binding, but its Debug object adds RTC lifecycle entries.
The RTS candidate retains ten mapped operations with a shorter load encoding, without byte identity or final export qualification.
Neither private result changes the current shared providers or component status.

A later ordinary C++ Main candidate matches the jump without RTC contributions, but its broad header adds unrelated linker aliases.
The new `nr2003_main_timestamp_boundary` object target uses a narrow import header and removes those unrelated aliases.
Its actual Debug and Release objects match the complete native jump after slot binding.
It stays outside the default build, recovered archive, and focused-check links. The archive's intrinsic providers remain unchanged.
The [runtime note](runtime.md#main-only-timestamp-object-target) records the target evidence and remaining final-link requirements.

## Shared loading-head state

Six components import RTS getter `10001AC0`, ordinal 224, which returns address `1002FD8C` rather than its stored value.
They are config.exe, NR2003.exe, rend_dxg.dll, rend_ogl.dll, rendserv.dll, and server.exe.
The six retained 34-byte constructor bodies publish each receiver through that head before they link the old head into the receiver.

The head, sixteen normal callback slots, and callback count occupy an observed 72-byte zeroed image window.
Abort removal at `10002CE0` has no index guard. At count zero, it compares its argument with the head.
A match decrements count to -1. The next abort addition at `10002CC0` can write its callback through the head address.
That addition checks only a signed upper bound. Further negative indices can reach bytes before the observed window.
This is conditional native-state reasoning, not an executed test or proof of a normal startup path.

An independent head allocation or invented 72-byte aggregate does not preserve the unqualified shared mapping.
A C++ address-return body instead declares an undefined, unsized anchor without allocating storage.
Both normal library builds now match its complete six native instruction bytes after binding the single address relocation.
The body has one archive provider, no helper, no private frame, and no additional executable bytes.
Its storage ownership, export binding, final address mapping, and complete state lifetime remain unqualified.
The ownership report remains in `.local/core/persistent-loading-head-owner-v1`.
Its SHA-256 is `a9364450cbcf9dc54e3d0b9257e498e1dbd0c2ec628d6578fc166b2e7645b2ba`.
Root matched 84 artifacts and 24 inputs, then independently derived the physical 72-byte window from the original PE headers.
The later body qualification remains in `.local/core/loading-head-shared-v1/qualification-01.json`.
Its SHA-256 is `64057d9803c1682df2fb6662e88a255280af035651c1b83dd7c375c4b2b23945`.
No shared state owner or replacement component enters the build.

The [BGCar startup-route evidence](core.md#bgcar-loading-registration-startup-route) connects one Main registration cell to its original entry path.
That inline registration links the old head before publication, unlike the six retained generic constructors.
Earlier callbacks can change the table or prevent traversal. The static route does not qualify startup, storage ownership, or component replacement.
The initializer and jump wrapper now enter both normal recovered archives with exact native-bound function bytes and unique providers.
Their four dependency views remain undefined. No new Main import binding, CRT table owner, or replacement image follows from that adoption.
The [Main-only loading-head target](runtime.md#main-only-loading-head-object-target) now supplies the separate import boundary outside the archive and focused checks.
Its six native-bound bytes and exact import-slot alias pass both normal object checks.
Isolated no-entry link probes also select the correct named RTS import and account for the additional library jump.
Final Main composition, its complete import map, actual loader selection, and shared-state ownership remain separate gates.

The separate renderer target supplies thunk `10057D14..10057D19`, not its calling constructor or a replacement DLL.
Its normal objects retain the exact import-slot alias without a state owner or a direct RTS source call.
Final renderer composition, alias selection, constructor binding, and shared-state ownership remain unqualified.
Later [link-only renderer probes](graphics.md#link-only-renderer-import-selection) select the exact named RTS import through the neutral alias.
That isolated result does not qualify final renderer composition, constructor binding, actual loader selection, or shared-state ownership.

## Physical-memory component boundary

Main thunk `005CFD6E` jumps through import slot `006E9688` to `rts.dll!?memTotalPhysical@@YAKXZ`.
The original RTS export uses ordinal 245 and native address `1000C510`.
The [recovered provider](physics.md#physical-memory-export) retains the exact six-byte load-and-return body through its existing scalar owner in both normal archives.
The new body does not supply a recovered Main thunk or publish the export in a replacement DLL.
Final state placement, initialization, import resolution, and complete RTS replacement remain unqualified.

## Menu-to-gameplay boundary

The menu updater's native tail jump at `005FB69A` reaches missing provider `0061D820`.
Both inspected normal archives contain the unresolved reference, without a source provider.
The [dependency evidence](menus.md#missing-gameplay-advance-provider) records sixteen call stages, missing state ownership, and native return-stack requirements.
An ordinary replacement callback does not close this boundary. Complete Main composition remains unqualified.

## OpenGL renderer gaps

A bounded source review maps all 41 renderer exports to 39 distinct native addresses.
Twenty-two export records now have adopted source bodies.
Sixteen records map to fourteen exact Debug and Release leaf bodies with unique archive providers.
One export has an unqualified private draft. The remaining eighteen lack adopted renderer definitions in this review.
All 41 lack publication in a replacement DLL. The two shared native targets still require all four original export names and ordinals.

Renderer `ParseString`, ordinal 18, still lacks its own adopted body.
Its [forty-byte classifier dependency](graphics.md#native-whitespace-classifier-bridge) now has an exact native ABI implementation and one provider in each normal archive.
This internal dependency adds no published export or complete renderer qualification.

The next dispatch dependency is the undefined renderer interface table at `100659F8`.
Its constructor publishes that anchor, and actual game callers dispatch through the interface.
Table bounds, every target, and target interfaces require evidence before a source definition enters the build.
Initializer arrays, TLS actions, other table owners, dependencies, resources, and complete loader behavior also remain open.

The private map remains in `.local/graphics/renderer-drop-in-gap-report-v1/exports.tsv`.
Its SHA-256 is `70301c584d05501fe868fc3d3473d3fbd7f0530dfdd04f24ec755dc85b05bb87`.
That historical map predates the ten profile leaf additions.
Their current qualification SHA-256 is `f87745707596ee84e87debb2ba279b7494dce272755b5b306fb6fbd0e3974c21`.

A later read-only Ghidra census completes the fixed 600-byte window, but its wrapper fails the exact unchanged-identity gate.
Four project index timestamps and the saved Java-home timestamp change. All observed file memberships, sizes, and hashes remain equal.
The census retains separate four-byte pointer items, not an original table type or length. The table extent remains unproved.

Main's positively consumed slot `038` still targets missing method `100147F4`, with eight stack words and native `RET 20`.
Its [four-byte window-cell dependency](graphics.md#renderer-window-cell-owner) now has one zero-initialized source owner in both normal archives.
This data addition does not qualify the method, all consumers, state lifetime, or final renderer mapping.
The failed receipt and census remain in `.local/graphics/renderer-final-table-closure-v1` without a retry or expectation refresh.

## CPU capability exports

The [RTS capability getters](physics.md#cpu-capability-exports) now supply exact source bodies for `mmxOk`, `sseOk`, and `sse2Ok`.
Their original export ordinals are 310, 330, and 329. Each reuses its existing volatile-byte owner.
The Main MMX import bridge remains unchanged and still requires its actual import binding.
The source providers do not publish these exports in a replacement DLL.
Complete CPU initialization, state placement, loader behavior, and component compatibility remain unqualified.

## Product-version exports

The [mini and micro queries](networking.md#mini-and-micro-version-exports) now supply exact source bodies for RTS ordinals 259 and 258.
Both preserve their original exported C++ names and reuse the existing four-DWORD version owner.
The library additions do not publish these exports in a replacement DLL.
Complete initialization, array lifetime, final mapping, and component compatibility remain unqualified.

## Track-section and initialized track-path qualification

The shared library now includes forty complete track-section bodies and two native density initializer entries.
The existing RTS direct-file tail also retains its original five-byte frame-free jump.
Normal byte, provider, callback, x87, file, and cleanup checks pass under the declared initialized fixture prerequisites.
They add no module replacement target or new data owner.
That checkpoint's 169-object transport component had 1,038 unresolved symbols in both configurations.
It remains unlinked, and no component qualifies as a drop-in replacement.
Evidence and limits are in `.local/core/track-section-normal-v1`.

## Lap-time and session transfer qualification

The accepted shared batch adds 138 complete native bodies and no storage owners or import cells. Both common builds and the import-gated Debug checker pass. Menus pass 1,153 normal groups per configuration. The session transfer packet passes 160 differential pairs and 49,504 assertions per configuration. Independent normal reviews pass.

The current 169-object transport component has 1,060 unresolved names. One handler resolves, while 23 genuine data dependencies become visible. It remains unlinked. Full cold startup, remote receiving, source-built replacement modules, and cross-component compatibility remain open.

Evidence and historical document mappings are in `.local/core/lap-time-session-shared-v1`.
