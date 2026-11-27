# Core game menus

## Shared vector transforms in C++

Main `005F6D20` and `005F6DC0` now use readable C++ in their existing source units.
Their complete native spans contain 281 bytes and 109 instructions.
The voice wrapper captures its public words in output, input, matrix order.
The listener wrapper captures input, output, matrix order.
Only exact output/input equality selects each native alias route. Partial overlaps retain sequential reads and stores.

The voice alias kernel computes Y, Z, then X with extended x87 intermediates.
It retains all three results until the final X, Y, Z stores.
Both compiled configurations match its complete 28-operation floating-point sequence and peak of four stack values.
The direct voice and listener routes use one shared scalar helper, without intermediate spills or additional FLOAT stores.
The checks retain every operand role, ordered addition, input read, and output-store epoch.
The helper receives no recovered-function credit.

Canonical declarations now return the complete native EAX word.
Voice returns its captured input address on both paths.
Listener returns that address on its direct path and the first raw copied word on its exact-alias path.
The listener alias path retains three forward DWORD copies after the three scratch results.
The core frame caller now uses the canonical return directly.

Fourteen provider and caller source units compile in both private configurations, for 28 compilations.
Both providers require the recorded IA32 and floating-point settings.
The unchanged assertion fixture suppresses its existing unused-variable warning under `NDEBUG` during the stricter private compilation.
Independent source and emitted-code review passes within its recorded scope.
No original or recovered function runs. Earlier assembly execution results do not qualify these C++ bodies.

Arithmetic admission requires an empty x87 stack and masked floating-point exceptions.
Private frames, scratch addresses, fault context, floating-point metadata, and full runtime behavior remain unqualified.
Evidence: `.local/menus/shared-vector-readable-v1/result.json` and `physics-independent-review.json` in that directory.

## View-resource value setter

Main `006138C0..006138C9` adds one complete ten-byte body in `view_resource_notify.cpp`.
The receiver enters in ECX. The method captures its public DWORD, stores it at receiver offset `4B`, and returns that DWORD.
The native return removes four stack bytes. The C++ declaration uses the existing fastcall receiver pattern with an unused EDX parameter.
The direct caller at `00613760..0061376E` adds fifteen native bytes. It supplies zero and obtains its receiver from `006137B0..006137B3`.
That four-byte getter reads the pointer at receiver offset four. All three providers use readable C++ in the existing source file.
The later disposal batch supplies the native caller at `00614680`, which calls the clear method during resource disposal.
The private Debug and Release compiles preserve the zero argument before the getter call, then call the actual setter.
The optimized getter matches all four native bytes. Debug frames and unused EDX arguments differ from the native caller.
These checks do not prove private-stack, incidental-register, flag, or invalid-pointer fault identity. This batch claims no data owner.
Fresh LLVM listings remain in `.local/menus/view-resource-value-006138c0-v1`.
No original executable or DLL runs. Runtime compatibility remains unproved.

## Linked view-resource disposal

Main `00614680..0061469C` and `005FC980..005FC9A1` add two complete bodies with 63 native bytes and 23 instructions.
Both use readable C++ in `view_resource_notify.cpp` and compose the actual value-clear and base-disposal providers.
Disposal captures the child at receiver offset `47` before it publishes the table address `006FA3C0`.
It clears the captured child's linked value when that child exists, then disposes the original receiver.
The deleting wrapper calls disposal before it reads the public flag BYTE. Bit zero requests the actual memory-free provider.
It retains the original receiver through disposal and free, returns that receiver, and removes the flag word from the public stack.

The disposal batch initially borrows the table without owner credit. The table recovery below supplies its complete definition.
Fresh native listings, exact byte assertions, and emitted-code checks remain in `.local/menus/linked-view-resource-disposal-v1`.
Private Debug and Release compiles pass with warnings as errors. Static checks retain the child capture, table publication, call order, and late flag read.
Private frames, incidental registers, flags, and invalid-pointer fault identity remain unproved. No original or recovered executable runs.

## Nine-image view disposal

Main `00614A30..00614B47` and `00614F90..00614FB1` add two complete bodies with 314 native bytes.
The existing `profile_nine_image.cpp` now contains both construction and disposal paths.
Disposal captures the first bitmap before table publication, then reads each later bitmap cell after the previous release.
It releases five bitmap cells, followed by nine resource cells, in native order. Null cells receive no release call.
Each resource capture precedes the actual manager query and release method. The method then reaches the genuine linked-view disposal provider.
The deleting wrapper reads the public flag BYTE after disposal. Bit zero requests memory release, and the wrapper returns the original receiver.

Private Debug and Release compiles pass with warnings as errors. Static checks compare complete native bytes, all fourteen field offsets, and all 24 direct transfers.
The emitted code retains the release groups and provider order. Evidence remains in `.local/menus/nine-image-disposal-v1`.
The compiler pushes each resource argument after the manager query. The native code keeps that argument pending during the query.
The manager takes no arguments, so captured values compose. Pending-stack alias identity remains unproved.
Private frames, incidental registers, flags, and invalid-pointer fault identity also remain unproved.
The nine-image table remains a borrowed view without new owner credit. No original or recovered executable runs.

## Linked and cached view tables

The linked table at `006FA3C0..006FA43F` and cached table at `006F8E90..006F8F0F` add two complete readonly owners.
Each owner contains 32 function pointers. Their total payload contains 256 bytes.
The independently referenced nine-image table starts at `006FA440`. The independently referenced multiline-sprite table starts at `006F8F10`.
These starts bound the two preceding owners. All 64 native cells bind their actual canonical providers in `view_tables.cpp`.
The linked disposal now publishes defined storage. Existing mode-zero cache construction and virtual deletion also reach a defined table.

Nine complete native bodies add 62 instruction bytes. Deleting entry `00614F20..00614F41` retains its separate native address and late delete-flag read.
The eight remaining leaves are `005FC910`, `005FC920`, `00614F10`, `005FC930`, `005FC940`, `005FC950`, `005FC960`, and `005FC970`.
Their actual native bodies return Boolean values or remove unused argument words. These bodies are genuine native leaves, without replacement behavior.
The readable C++ signatures retain the public stack cleanup and typed Boolean results.

Private Debug and Release compiles pass with warnings as errors. Both configurations pass all 64 ordered table-relocation checks.
Release output matches every native byte of all eight leaves. Debug incidental upper EAX bytes, flags, and private frames remain unproved.
The static receipt records the complete native table cells, body bytes, provider names, and hashes.
Evidence remains in `.local/menus/linked-cached-view-tables-v1`. No original or recovered executable runs.
The nine-image table and its draw provider remain unresolved. These checks do not prove a complete resource or virtual runtime graph.

## Readable base-resource disposal

The existing providers at `00615080..006150A8`, `00613950..00613971`, and `00616F30..00616F51` now use readable C++.
These three complete spans contain 109 native bytes. The conversion adds no function or data-owner credit.
The linked and nine-image disposal chains already call this canonical base provider.
Base disposal captures the registry before table publication. A successful membership query causes a fresh registry read before removal.
The final store clears only the live BYTE at offset `3E`, after all registry work.
Both deleting entries retain their original receiver, read the public flag BYTE after disposal, and return the receiver after optional memory release.

Private Debug and Release compiles pass with warnings as errors. Emitted-code checks retain capture, publication, query, reload, removal, and final clear order.
Both deleting entries retain the late BYTE read and four-byte public stack cleanup.
Exact native bytes and check receipts remain in `.local/menus/view-base-disposal-readable-v1`.
Private frames and incidental registers or flags remain unproved. No original or recovered executable runs.

## Readable resource order and visibility

The existing order, hide, and show providers now use readable C++ in `view_resource_methods.cpp`.
Their complete spans are `006151B0..006151D6`, `006151E0..006151F4`, and `00615200..00615210`.
These spans contain 77 native bytes and 34 instructions. The conversion adds no function or data-owner credit.
All three providers remain canonical targets of the linked and cached tables.

Order captures the requested value before invalidation. It reads the current registry after that callback, then stores the captured order before sorting.
Hide calls the current invalidation method before clearing the visibility BYTE.
Show captures the current table, sets the visibility BYTE, then reads that captured table's invalidation method.
These different callback and store epochs remain explicit in the source.

Private Debug and Release compiles pass with warnings as errors. Emitted checks retain the stated memory and callback order in both configurations.
The order method retains four-byte public stack cleanup. The optimized show path retains its indirect tail transfer.
Exact native bytes and receipts remain in `.local/menus/view-resource-state-readable-v1`.
The checks qualify typed void behavior and named memory epochs. Physical incidental EAX values, flags, callback volatile registers, and private frames remain unproved.
No original or recovered executable runs.

## Readable resource position and size

The existing providers at `006150D0..0061513C` and `00615140..006151A0` now use readable C++ in `view_resource_methods.cpp`.
The complete spans contain 206 native bytes and 90 instructions. This conversion adds no function or data-owner credit.
The source reuses the existing volatile field helper. All coordinate arithmetic uses wrapping DWORD operations.
Unchanged width or horizontal position gates the second comparison. Changed geometry reaches the actual invalidation method before and after its stores.

Move captures both public coordinates before the first callback. Separate capture storage prevents optimized code from reading changed public arguments afterward.
After invalidation, move reloads the origin and bounds, then stores left, top, right, and bottom in native order.
The bottom read follows the right store. The final callback reads the current table.
Resize reloads left and top after invalidation. Signed nonpositive dimensions produce zero extents.
Resize captures the final table before the bottom store, then reads its method pointer after that store.

Private Debug and Release compiles pass with warnings as errors. Both emitted bodies retain two virtual callbacks and eight-byte public stack cleanup.
Static checks cover complete native bytes, post-callback field order, signed clamps, table capture, and public-coordinate reads.
The optimized move reads both public coordinates before the callback and reads only the private captures afterward.
Evidence remains in `.local/menus/view-resource-geometry-readable-v1`. No original or recovered executable runs.
The checks qualify typed void behavior and named memory epochs. Private capture storage, incidental registers, flags, and fault-stack identity remain unproved.

## Readable child-resource geometry

Four existing providers now use readable C++ in `view_resource_methods.cpp`.
Their complete spans are `00613880..0061388E`, `00613890..006138B5`, `006138D0..006138F3`, and `00615220..00615229`.
These spans contain 99 native bytes and 43 instructions. The conversion adds no function or data-owner credit.
The actual child table already binds these providers.

Move captures both coordinates before any registry work. It moves the child registry before the base resource.
Resize captures both dimensions, resizes the base resource, then reads the current child registry before its resize call.
Neither path adds a null-child guard. Separate capture storage prevents later reads from changed public coordinate words.
Draw captures the child registry and retains its null gate. It ignores both public words and removes them on return.
Attachment stores the full registry pointer at offset `3F` and removes its public word.

Private Debug and Release compiles pass with warnings as errors. Both configurations retain provider order and public stack cleanup.
Optimized stack checks retain both public-coordinate snapshots across the first callback. The attachment body matches all ten native bytes in Release.
Exact native spans and receipts remain in `.local/menus/view-child-geometry-readable-v1`.
The checks qualify typed void behavior and named memory epochs. Private captures, incidental registers, flags, drawing, and fault-stack identity remain unproved.
No original or recovered executable runs.

## Readable child invalidation

The existing provider at `00613930..00613940` now uses readable C++ in `view_resource_methods.cpp`.
Its complete body contains seventeen native bytes and six instructions. The conversion adds no function or data-owner credit.
It calls the actual resource invalidator, reads the current child at offset `47`, then reaches the actual primary invalidator.
The function-type cast retains the child in ECX under the inspected MSVC x86 ABI.
The primary provider at `00611930..0061193C` ignores that receiver and clears the actual primary registry flag.

Private Debug and Release compiles pass with warnings as errors. Emitted checks retain provider order, the late child read, and zero public stack words.
The optimized body retains the native tail transfer. Its extra EDX clear precedes a provider that does not read incoming EDX.
`view_resource_methods.cpp` now contains no assembly body. The obsolete assembly requirement guard is removed.
Exact native spans and receipts remain in `.local/menus/child-invalidation-readable-v1`.
Private frames, incidental registers or flags, and fault-stack identity remain unproved. No original or recovered executable runs.

## Readable resource initializer

The existing wrapper at `00613840..0061387B` now uses readable C++ in `view_resource_initialize.cpp`.
Its complete span contains sixty native bytes and 22 instructions. The conversion adds no function or data-owner credit.
The wrapper passes four coordinates and two zero origins to the actual base initializer.
After that call, it reads both current public pointer words before either receiver store.
It stores the captured child at offset `47`, the captured value at `4B`, and the actual resource table last.
It returns the original receiver and removes all six public words.

Private Debug and Release compiles pass with warnings as errors. Emitted checks retain both late public-pointer reads, store order, receiver return, and 24-byte cleanup.
The optimized stack check resolves coordinate inputs to entry offsets `4`, `8`, `12`, and `16` before the base call.
It resolves both pointer reads to entry offsets `20` and `24` after that call.
Evidence remains in `.local/menus/view-resource-initializer-readable-v1`. The base conversion below supplies its readable dependency.
Private frames, pending argument construction, incidental registers, flags, and fault-stack identity remain unproved.
No original or recovered executable runs.

## Readable base-resource initialization

The existing provider at `00614FD0..00615076` now uses readable C++ in `view_resource_initialize.cpp`.
Its complete span contains 167 native bytes and 57 instructions. The conversion adds no function or data-owner credit.
The source reads the actual volatile public words among the packed receiver stores.
Five initial DWORD clears precede width capture. The remaining initial fields and table precede the height read.
Signed nonpositive dimensions become one. Unsigned DWORD arithmetic preserves wrapping coordinate subtraction and extent addition.
The source reads both origins before the left and top stores. It then reads public origin Y again before the right and bottom stores.
The final packed clears precede the actual invalidation call. The method returns its captured receiver and removes six public words.

Private Debug and Release compiles pass with warnings as errors. Both emitted bodies match the complete native sequence of seven public reads and 24 receiver stores.
The bounded trace resolves entry-relative addresses and BYTE or DWORD widths. Debug field calls use the actual helper's address-return contract.
The trace also retains final invalidation, full receiver return, and 24-byte cleanup. Root source review finds no defect in the clamps or read/store sequence.
Exact native bytes, memory traces, and receipts remain in `.local/menus/view-base-initializer-readable-v1`.
The source unit now contains no assembly body, and the obsolete assembly requirement guard is removed.
The trace does not prove arbitrary arithmetic values or execute any provider. Private stack aliases, incidental registers, flags, and fault-stack identity remain unproved.
No original or recovered executable runs.

## Readable view-object disposal

The existing providers at `006135C0..00613610` and `00613900..00613921` now use readable C++ in their existing source units.
Their complete spans contain 115 native bytes and 41 instructions. The conversion adds no function or data-owner credit.
Disposal captures the parent before publishing the actual object table. A matching parent backlink receives a null pointer.
It then reads the current child, calls the actual deleting method at table slot one, and clears the child field after that call.
The child registry receives a separate late capture. That capture survives the actual registry getter before removal and the final registry-field clear.

The deleting wrapper reads its public flag BYTE after disposal. Bit zero requests the actual memory-free provider, and the wrapper returns its captured receiver.
Private Debug and Release compiles pass with warnings as errors. Emitted checks retain the stated captures, provider order, packed pointer stores, and four-byte public cleanup.
Exact native spans and receipts remain in `.local/menus/view-object-disposal-readable-v1`. Both source units now contain no assembly body.
The checks qualify typed provider behavior and named field epochs. Callback volatile registers, incidental disposal EAX or flags, private frames, and fault-stack identity remain unproved.
No original or recovered executable runs.

The caller-result audit scans every raw executable-section byte for E8 or E9 transfers to disposal and its two tail predecessors.
It finds direct sites `00613903` and `005FB87E`, then follows the latter through `005FC7A3`, `00619DC6`, and `0061A5A3`.
All three ordinary callers overwrite EAX with their captured receiver at `0061391C`, `005FC7BC`, or `0061A5BC`.
No preceding caller instruction reads EAX, AX, AL, or AH. Both tail predecessors forward to that checked closure.
Fresh complete caller listings and `caller-audit.json` remain in the same disposal packet. Its main static receipt binds the audit by hash.
Computed indirect calls and external callers remain outside this bounded result audit. No production source change or execution belongs to this audit.

## Readable view-object initialization

The existing provider at `006134B0..006135BF` now uses readable C++ in `view_object_initialize.cpp`.
Its complete body contains 272 native bytes and 102 instructions. The conversion adds no function or data-owner credit.
It captures the header before the initial packed stores. Missing dimensions retain both registry queries, rectangle scratch writes, and header updates.
The allocation output remains adjacent to four rectangle words in a twenty-byte private record.
The source captures coordinates before child creation and allocation. Both later callbacks therefore retain those coordinate values.

The actual public argument word first contains the header, then receives the new child registry.
The allocator path reads that word again before resource initialization. The final registry-flag gate reads it again after the actual child query.
Later header flags, parent pointers, child-table reads, and receiver stores retain their native order.
Allocation failure still reaches the native later null-child dereference. The source adds no guard that changes that path.
The method returns its captured receiver and removes one public word.

Private Debug and Release compiles pass with warnings as errors. Both emitted bodies retain the public read/write/read/read sequence and named provider order.
The bounded stack trace resolves every public event to entry offset four. Release checks also retain the late parent, table, flag, and coordinate stores.
Exact native spans and receipts remain in `.local/menus/view-object-initializer-readable-v1`. The existing source unit now contains no assembly body.
These checks do not execute predicates or prove arbitrary machine values. Private scratch and pending-stack aliases, compiler cookie checks, callback registers, and fault-stack identity remain unproved.
No original or recovered executable runs.

## Readable view-object move and enable commands

Three existing providers now use readable C++ in `view_object_dispatch.cpp`.
Their complete spans are `00613670..00613692`, `006136B0..006136CD`, and `006136D0..006136ED`.
The source also corrects the declared return words of existing tails `005FB890..005FB894` and `005FB8A0..005FB8A4`.
These five spans contain 105 native bytes and 43 instructions. The changes add no function or data-owner credit.

Move reads X and Y, stores X at offset `E`, then reads Y and X again before storing the second Y at offset `12`.
The child move receives the second X and first Y. These different epochs retain overlapping coordinate inputs.
Enable and disable capture BYTE `16` before the BYTE `9` store and current-child read.
Child slot three receives minus ten for a nonzero captured flag. Otherwise enable supplies six, and disable supplies five.
Each method returns the actual child callback DWORD. Both cached tails now return that word explicitly through their corrected declarations.

Raw E8/E9 scans find only the two cached tails as direct transfers to these providers. Five native table cells corroborate their actual bindings.
Both headers and the actual canonical table relocations use the full return type. The source scan finds no affected MASM symbol consumer.
Private Debug, Release, and Debug with runtime checks compile all three affected source units with warnings as errors.
Emitted checks retain callback arguments, coordinate epochs, packed store order, public cleanup, and the full callback word through return.
Static inspection of the actual MSVC `__RTC_CheckEsp` member proves that its returning paths preserve EAX.

Exact native spans, caller scans, table relocations, and receipts remain in `.local/menus/view-object-dispatch-readable-v1`.
These checks prove the callback-word carrier. The child providers' own incidental return contracts remain outside this proof.
Private frames, callback volatile-register inputs, flags, computed indirect consumers, and fault-stack identity remain unproved.
No original or recovered executable runs.

## Foreground overlay restoration

The complete method at `006104D0` adds 58 native bytes, 16 instructions, and seven fixed address fields.
It restores the overlay once, calls the genuine registry invalidator, and returns the final registry pointer in EAX.
Two separate one-byte states at `007564D0` and `007564D1` start at one.
These ranges do not establish a larger object's size.

It composes with the complete core view reset at `00619970`.
That reset captures the depth before the window callback, clears the active byte, and restores the captured depth.
Private Debug and Release checks pass 384 comparisons each, including callback mutations and registry switches.
The fixture compares all 18,692 state bytes, full EAX, stack balance, and preserved registers in process.
Successful per-case raw projections were not retained.
An internal stdcall fixture helper fixes caller stack coordinates without masking state or changing production logic.

Normal archive transfer and independent review pass. Cold allocation and complete registry startup remain unqualified.
Evidence: `.local/core/physical-tree-and-view-shared-v1` and `.local/core/foreground-reset-stdcall-runtime-v1`.

## Lap-time class, events, reports, and CRT dependencies

The accepted class annex adds 94 complete Main bodies: 15,093 native bytes and 5,439 instructions. Ninety exact instruction bodies cover 15,043 bytes. Four readable bodies cover 50 native bytes. No data owner or import cell receives credit. The inherited getter at `004E2500` reads `receiver+4`; the rejected candidate and its wrong `+0xC` expectation remain historical evidence.

Normal Debug and Release checks pass 1,153 groups each with 341 actual production object origins. Actual class tables, tree methods, text methods, memory providers, formatting, and RTS file writes compose. Cases cover initialization, prefix cleanup, navigation, session events, populated row updates, snapshots, and reports. Four complete native controls derive their fields from fresh PE instructions. Linked body, archive membership, import, logical extent, and native operand checks pass before execution. Independent private and normal reviews pass.

Main and RTS DATA images remain fixture inputs with no ownership or startup credit. Original text ranges are inaccessible. Missing dialog construction, font drawing, arbitrary fatal paths, and whole-process startup remain unqualified. Readable contracts preserve declared returns, ordered memory effects, public argument words, and x87 state; incidental volatile registers remain outside that interface.

Evidence: `.local/menus/lap-time-class-readable-correction-v1`, `.local/menus/lap-time-class-normal-v1`, and `.local/core/lap-time-class-normal-review-v1`. Earlier document versions retain their exact hashes through the shared aggregate's historical document map.

## Lap-time menu initialization, updates, and localization

Sixteen complete Main bodies add 2,321 bytes and 820 instructions. Thirteen instruction bodies preserve 2,202 native bytes with 100 named operands. Three readable bodies cover 119 native bytes. No data owner or import cell receives credit. `functions.json` records every complete address range.

Initialization publishes five lookup results in native order and retains earlier results when a later lookup fails. The updater captures its loop bound and list epochs separately. Numeric formatting precedes the row-value capture. Text callbacks precede the fresh threshold and style reads. Reset captures the list after clearing and repeatedly removes its first row.

Duration and speed formatting retain x87 operations, pending arguments, and wrapping integer results. Localization reaches the actual byte loader, bounded widening, and CRT formatting providers. The three Windows resource APIs are fixture controls. Their original output cells, argument addresses, captured values, and late capacity reads remain observable. Resource failure leaves the caller's wide output unchanged; message failure clears the captured output.

The bounded widener captures separate cursors and preserves its original argument words. It reads the next byte before the current output store. Its raw return is the source cursor. Function-only optimization control prevents public argument reuse. Arbitrary aliases into added private C++ storage remain outside runtime qualification; performance is unmeasured.

Private Debug and Release checks pass 754 completed groups each under twelve x87 control words. They use 174 actual runtime origins through 176 object pieces. The selected component contains 160 actual origins. Debug has 435 audit records; Release has 338. Audit records include static alternatives and do not represent executed origins.

Archive membership, selected payloads, named bindings, reachable direct targets, and system imports are checked before execution. Executables, maps, run logs, and producer inputs are pinned. The whole unchanged CRT string object retains its shared branch tail. An earlier clipped selection failure remains separate historical evidence. No original executable was run.

Checks cover failed initialization, signed bounds, allocation failures, partial publication, pending argument aliases, callback changes, and actual title updates. Lowest memory dispatch, adversarial observers, and Windows resource APIs are explicit controls. Fonts use an initialized empty context. Full menu tables, assets, cold resource loading, rendering, asynchronous changes, and arbitrary invalid-pointer faults remain unqualified. Existing views receive no new ownership claim.

Production is frozen in `source-freeze.json`. `CMake-fragment.txt` adds three source files with `/Oy-`. Shared checks remain pending. Normal commands are `check.py --shared`, `static_check.py --shared`, `owner_audit.py --shared`, and `provider_proof.py --shared`.

Evidence: `.local/menus/lap-time-menu-closure-v1`.

## Lap-time list clear and style commands

Four complete Main commands add 199 bytes and 86 instructions. Their addresses are `0048CDE0`, `0048CE20`, `0048CE50`, and `0048CE80`. Retained callers connect these commands to the lap-time list. No data owner or import cell receives credit.

Clearing one row captures its list and signed row index before the count query. Both cell updates use those captured values. Clearing all rows reads the current list and count after each row. Callback changes can therefore stop or redirect the loop. Style commands keep their captured list across the count query and reach the actual style providers.

Native instruction boundaries preserve the nested cell and allocator packets. A one-row entry at S reaches cell replacement at S minus 80. The replacement output remains at S minus 76. Raw EAX values remain branch dependent. The original two wide-space values stay separate external views.

Private Debug and Release checks pass 287 completed cases each. Thirteen runtime origins compose the actual count, style, cell, text, tree, memory, and registry providers. Eighteen audit records include five original objects used for selection. Archive and system-import gates run before execution. Source and fixture builds have no warnings.

The checks cover signed row limits, null lists, style modes, allocation failures, partial publication, and callback changes to the list and public row. The lowest memory dispatcher and observer are fixture controls. Direct custom heap and cold registry allocation fail if entered. Existing readable providers receive provenance checks without full native-byte equivalence claims. Larger lap-time menu callers and asynchronous changes remain unqualified. Shared checks remain pending.

Evidence: `.local/menus/menu-column-commands-v1`. Normal commands: `check.py --shared`, `static_check.py --shared`, `owner_audit.py --shared`, and `provider_proof.py --shared`.

## Column style records

Three complete Main functions add 498 bytes and 185 instructions. Addresses `00608840`, `00607F90`, and `00608050` retain complete native instruction bodies. Native menu callers apply row styles through the outer method. No table, data owner, or import cell receives credit.

The outer method publishes two eight-byte style records in its original 16-byte stack area. The mode selects a leading value or two indexed flag bytes. The original indexed writes have no added bounds guard. The child and second index are read again after the row update. Callback changes can therefore redirect the column update and replace its pending record.

Each lower method compares a leading DWORD and four individual bytes. It captures the leading value before comparison. It also writes the destination-minus-source difference into its public record-pointer word. A source that aliases this word observes that write. Copying captures the second DWORD before the first destination store. Changed records invalidate only when the late signed index lies in the current visible interval.

Private Debug and Release checks pass 1,907 completed cases each. Two null-child failure checks cover prefixes only. Four runtime origins compose the actual mode query, invalidation chain, and initialized registry. Five audit records include the original object used for selection. Archive and system-import gates run before execution.

The fixture checks individual byte changes, overlapping copies, public argument aliases, and callback changes to the next child and index. Completed indexed-write cases use selectors from minus four through three. Cold allocation fails if entered. One adversarial virtual observer remains a fixture control. No asynchronous-write behavior or complete menu backend receives credit. Shared checks remain pending.

Evidence: `.local/menus/layout-column-style-v1`. Normal commands: `check.py --shared`, `static_check.py --shared`, `owner_audit.py --shared`, and `provider_proof.py --shared`.

## Column hover and hit testing

Five complete Main functions add 479 bytes and 177 instructions. Addresses `00608980`, `00608A10`, `006085F0`, `00608610`, and `006094D0` retain complete native instruction bodies. No data owner or import cell receives credit. Native stack words and callback tails require these instruction boundaries.

Hover updates capture the child for each coordinate separately. The row callback can replace the child before column testing. Each changed value reaches the current table after the corresponding field stores. Clear-hover uses the captured slot pointer and preserves its original callback tail. Raw EAX values remain branch dependent.

Column testing uses signed inclusive bounds and the original alignment arithmetic. Centered odd widths retain their narrower native range. Unknown alignment values retain the native zero-to-zero range. Row testing keeps signed division, including its two fault conditions. Tree output can replace its own public pointer word without changing the returned pointer.

Private Debug and Release checks pass 18,648 completed cases each across 12 floating-point controls. Two separate divide-fault checks cover prefixes only. Seven runtime origins compose the actual manager, coordinate scaling, integer conversion, tree, and guard providers. Ten audit records include the three source objects used for selection. Archive and system-import gates run before execution.

Cold manager services fail if entered. Final observer callbacks and borrowed control storage are fixture controls. Existing readable providers receive provenance checks without native-byte equivalence claims. No table extent, asynchronous input behavior, or additional backend receives credit. Shared archive checks remain pending.

Evidence: `.local/menus/layout-column-hover-v1`. Normal commands: `check.py --shared`, `static_check.py --shared`, `owner_audit.py --shared`, and `provider_proof.py --shared`.

## Column selection and visibility closure

Five complete Main functions add 348 bytes and 126 instructions. Four instruction boundaries preserve 327 native bytes. The enabled-child query accounts for 21 native bytes and uses readable C++. No data owner or import cell receives credit.

The setter captures its child before the count query. It captures the row and column before it clears the old highlight. Callback changes to those public inputs do not replace these captured values. It publishes the new row before the new column, then applies the new highlight. The original low flag byte is read afterward. A changed selection then reaches the actual range and selection notifications.

The flag can request visibility even when selection does not change. Signed negative rows retain the native behavior. Rows at or beyond the current count do not replace selection. Visibility can still use the existing selection afterward. No new index guard changes those branches.

The setter's changed byte occupies original S-1. The late flag remains at S+12. Native instruction boundaries preserve these words and every pending highlight, visibility, and notification packet. Callback changes to saved scratch can suppress later notification. Raw EAX results retain the native partial-byte updates. No boolean normalization replaces them.

The query stores the selected row through its first output. Only afterward does it load the original second output pointer. That pointer can therefore change through the first store. The selected column is also read after that store. Null second outputs retain the native return path. The enabled-child query performs three ordered volatile reads with a null-child branch.

The visibility method uses signed comparisons and wrapping DWORD arithmetic. An outside row clears the scroll remainder before it publishes the new first row. The current table then receives invalidation. An already visible row retains the native raw result and does not invalidate. The genuine one-byte notification hook only returns. It claims no observer backend.

| Main address | Complete bytes | Method |
|---|---:|---|
|00608BA0|190|Set selection and request visibility|
|00608B70|44|Write selection outputs in native order|
|00608520|92|Bring a row into view|
|00608C60|21|Read the current child's selection mode|
|00608D70|1|Return without changing EAX|

Private Debug and Release each pass 1370 groups. Seven runtime origins compose actual highlight, count, tree, scroll-range, selection, and propagation providers. Twelve audit records include five unchanged selected-provider origins. Invalidation and final recipient callbacks are explicit controls. Every other table slot fails if entered. No original image executes.

Cases check captured child and input values, late flags, changed tables, and public output-pointer aliases. They also check saved-byte changes, full EAX results, signed limits, wrapping arithmetic, and all direct return paths. Actual notifications follow fresh child and parent views. The existing readable tree minimum receives no native-byte equivalence claim. Five other provider spans match their complete native bytes. Two original virtual words remain borrowed table views.

Complete native bounds, named COFF bindings, and every stack join pass. Both immutable archives contain no prior alias for the five new addresses. Original screen callers 0045A520 and 0046CFD0 supply retained call evidence. No enclosing screen or table receives credit. Normal qualification awaits common integration.

The tests cover valid ordinary memory and the named callback aliases. They do not establish arbitrary hardware-fault behavior or asynchronous changes. The readable guard makes no claim for incidental ECX, EDX, or private compiler frames. Full control construction, real rendering, and final observer implementations remain unproved.

## Column byte-text entry closure

Two complete Main bodies add 184 bytes and 54 instructions. Entry 00608EA0 contains 88 bytes and returns with RET12. Entry 00608F00 contains 96 bytes and returns with RET16. Both assembly boundaries preserve complete native bytes and named calls. No owner or import cell receives credit.

Both entries call the actual stack probe with size 4096. The temporary starts at original entry S-4096. They capture the receiver, then clear the first temporary word. A nonnull, nonempty byte string reaches the actual widening provider. Null or empty input still forwards the empty temporary to the landed cell writer.

The default entry reloads the original row and column after conversion. The explicit-style entry also reloads its original style word. Pending arguments retain their native order and addresses. The landed default writer enters at S-4116. The explicit writer enters at S-4120. Both entries preserve the lower writer's complete EAX result.

The widening provider reads unsigned bytes and writes zero-extended words. It has no bound check. This packet adds no bound, truncation, or exception. Oversized strings can overwrite the original frame. Their full fault behavior remains unqualified.

Private Debug and Release each pass 148 groups. Seven runtime origins compose the actual probe, widening, text, tree lookup, cell writers, and Main/RTS allocation path. Nine audit records include two unchanged selected-provider origins. Free, invalidation, and the lowest memory dispatcher are explicit controls. Other allocation callbacks fail if entered. No original image executes.

Cases check null and empty input, high bytes, full EAX allocation status, and unchanged text. They also check negative and end indices, callback changes, late text reads, and original public argument aliases. Input can alias the native temporary before its initial clear. A 2047-character input fills the exact temporary extent without crossing it. Raw return words and two invalidation epochs are checked.

Complete native bytes, named COFF bindings, and every stack join pass. The existing 47-byte stack probe also matches native bytes. The corrected widening provider also preserves its complete 38 native bytes. The RTS allocator preserves its published output through its existing transport. Additional helper-private frames receive no native-frame claim. Both immutable baseline archives contain no prior alias for either new address.

Original screen callers 004396F0 and 00459E00 supply retained call evidence. Neither screen body receives credit here. No table, string, enclosing state, or temporary buffer becomes a data owner. Normal qualification awaits common integration. Full construction, arbitrary invalid memory, asynchronous changes, and rendered output remain unproved.

The existing widening provider receives a zero-credit correction at 005FAA60. Its 38 bytes and 14 instructions capture both public argument words in registers. Old Debug code changed those homes during conversion. Valid input can alias the pending output word. The immutable old executable demonstrates the wrong third output byte before this correction.

At entry S=00110FFC, the temporary starts at B=0010FFFC. Widening enters at W=0010FFEC. Input W+4 addresses the pending output word, whose initial bytes are FC FF 10 00. Native output is 00FC, 00FF, 0010, 0000. Old Debug output contains 0011 instead of 0010. The exact native reconstruction and corrected provider pass both entry variants in both configurations.

The original 148 groups still pass after correction. Two additional groups check that pending-word alias. A separate regression composes five actual BFF origins for glyph lookup, byte width, and byte position. All six Debug neighboring functions retain identical bytes and relocations. Four Release neighbors also remain identical. Two unchanged-source Release consumers now call the corrected provider instead of inlining the old loop.

## Column-row insertion closure

Three complete Main bodies add 547 bytes and 204 instructions. All three assembly boundaries preserve complete native bytes. They retain the allocation outputs, iterator output and pending state record at their native homes. No table, string, state owner or import cell receives new credit.

The outer entry reads the current child cell. A null child returns with the native slot-pointer value. A present child receives the actual append call. The outer method then tail-calls the landed notification method with its original receiver. The original argument and return frame remains intact through this tail.

The column walker captures each column count before growth. Spare capacity appends a null cell without allocation. Otherwise, growth uses the captured capacity plus increment. A zero allocator status leaves that column unchanged. A nonzero full EAX status publishes capacity before copying existing pointers. Negative nonzero status words follow that same native success path.

Copying reads the current old base during each iteration. The method frees the current old base before it publishes the saved new pointer. It then appends a null pointer and increments the captured count. Every visited column invalidates, including a failed growth. Successor links are read after that callback. Earlier successful columns remain changed when a later column fails.

The final row-state append runs after the column loop. It grows and copies eight-byte records when required. Each old record copies one DWORD and then four ordered bytes. A failed allocation publishes the old end through the original output pointer and leaves the state count unchanged. It does not undo column changes. A successful path reads the public input pointer after freeing the old array.

The input record uses ordered word reads around its destination stores. Overlap can therefore change the second input word after the first store. The count is published before the final output pointer is sampled and written. Allocation and free callbacks can change these original homes. No copied helper argument or invented rollback changes those effects.

| Main address | Complete bytes | Method |
|---|---:|---|
|00608F60|30|Append through the current child and notify|
|00607B00|296|Append a null cell across the column tree|
|006093E0|221|Grow, copy and append an eight-byte row state|

At outer entry S, the column append enters at A=S-8. Its iterator output is A-16. Column growth publishes its allocation output at A-20 and allocator public home at A-44. The operation packet begins at A-76. The final state helper enters at T=A-40. Its output allocation word is T-4, public allocator home is T-28, and operation packet begins at T-60.

The pending row-state result pointer refers to A-12. The pending input record refers to A-8. State free uses argument T-24 and packet T-56. Column free uses argument A-40 and packet A-72. The source-built RTS allocator preserves the original published homes through its existing transport. Its additional compiler-private helper frames receive no native-frame claim.

Original Main IAT cells 006E96E4 and 006E96F4 name the real RTS allocation and free exports. They resolve to 1000C530 and 1000C5B0. The fixture composes the unchanged Main trampolines and actual RTS providers. It also composes the actual tree minima, landed removal and selection methods, and observer forwarding. Selected bytes, named bindings and local-label coordinates remain unchanged. Shared compiler helpers retain one equivalent canonical definition.

Private Debug and Release each pass 319 groups. Ten runtime origins compose the actual graph. Fifteen audit records include five unchanged complete selection origins. The normal driver checks ten complete archive origins before selection, linking or execution. Receipts pin the executed file, map, imports and run log. The import check runs before each reconstructed executable.

The cases cover all sixteen column and state failure masks with full EAX status words. They check spare and grown capacity, copy order, partial publication, changed bases, changed output homes and changed tree links. Other cases check late input pointers, forward overlap, notifications and append followed by actual row removal. Successful null outputs with zero old count retain the native count-one publication. No new null guard is added.

Three controlled reconstructed faults check successful null outputs with positive old counts. They observe writes at addresses four or eight. They also check capacity, count, base and free effects before the fault. These cases do not establish arbitrary hardware-fault identity. No original executable runs.

The lowest memory dispatcher, invalidation and final observer callbacks are explicit test controls. Direct custom-heap and memory-operation callbacks fail if entered. Real allocation and free providers execute above those boundaries. Real rendering, operating-system allocation, additional asynchronous changes and full enclosing control construction remain unproved. Normal results remain pending until both common builds complete.


## Outer column-row removal closure

Eleven complete Main bodies add 860 bytes and 342 instructions. Nine assembly boundaries preserve 826 native bytes. Two readable getters account for 34 native bytes. Each getter performs three ordered volatile loads. The visible-count getter retains its native null-child branch. Neither getter adds a callback or a public stack argument.

The outer remover adjusts selection before it removes the row. A row before selection decrements selection. A row after selection clears selection to minus one. An equal row repeatedly lowers selection until it is below the current count minus one. Empty counts retain the original unusual negative result. No extra index guard changes this arithmetic.

The method captures the child-slot address before it clears the old highlight. It reads that cell again after the callback. It then captures the new child for removal and the new highlight. Later count, visible-count and scroll queries read the current outer child cell. The original public row remains captured even when a callback changes its home. Selection publication follows the highlight callback.

The highlight methods capture their style values before the first callback. They read the public column word after that callback. Row and column state use signed index tests and eight-byte strides. Each requested nonnegative side invalidates even when its cursor reaches the end. Fresh arrays, counts and tables follow the native read order. The clear method stores two zero words.

The first-row setter composes the actual row-count query. Its second clamp branch rereads the visible count and row count. A negative clamped value becomes zero. A changed value clears the scroll remainder and invalidates. The return changes only AL after that callback. An unchanged value also preserves the native high bytes of EAX.

The range writer captures the visible count before it calls the actual row-count query. It computes a wrapping difference and clamps signed nonpositive results to zero. It then reads the public output pointer and stores zero followed by the result. Output aliases can change receiver fields only after those captured reads. The first-row wrapper retains a true tail into the setter.

The notification method publishes an eight-byte range buffer at its original N-8 address. Its slot-84 child entry is N-20. It copies the returned upper word before the lower word. Actual range forwarding then runs before a fresh slot-80 query. Actual selection forwarding, propagation, kind classification and child selection run afterward. No replacement observer implementation enters production.

| Main address | Complete bytes | Method |
|---|---:|---|
|00608F80|199|Adjust selection and remove the row|
|00607D00|195|Apply row and column highlight|
|00607DD0|142|Clear row and column highlight|
|00607AC0|61|Read the first column row count|
|006090A0|20|Forward the outer row-count query|
|006090C0|22|Read the visible-row count|
|00608CA0|65|Publish range and selection notifications|
|006088E0|13|Tail into the actual first-row setter|
|00607920|84|Clamp and set the first row|
|00608930|12|Read the first row|
|00608940|47|Publish the scroll range|

The original table at 006F9988 supplies three sampled virtual words at offsets 74, 80 and 84. They name 006088E0, 00608930 and 00608940. The table remains an unsized native view. No table, string, object state or import cell receives ownership credit. Fresh caller evidence retains an actual direct call from the 0048A940 path.

At outer entry S, the landed row remover enters at S-24. Its column-cell remover enters at S-52. The actual Main and RTS free argument is S-68, and the operation packet is S-100. The lowest dispatcher enters at S-116. The landed iterator output is S-28. The standalone count query retains its own C-4 output word.

Private Debug and Release each pass 404 groups. Eight runtime origins compose the new methods and actual removal, tree, free and observer providers. Thirteen audit records include five unchanged complete selection origins. Selected bytes, named bindings and local-label coordinates remain unchanged. Shared compiler helpers use one canonical definition only when complete bytes and bindings match. These helpers receive no native function credit.

Cases check selection adjustment, empty counts, signed indices, highlight modes, changed public words, changed child cells and fresh tables. They check range-buffer addresses, output aliases, wrapping arithmetic and full EAX with partial AL changes. Actual parent propagation visits a sibling through the real kind classifier and first-row setter. Other cases check rejection returns and late parent state changes. All import checks run before execution.

The lowest memory dispatcher, invalidation and final observer callbacks are explicit test controls. Direct custom-heap and operation callbacks fail if entered. Actual Main and RTS free providers execute through unchanged selected origins. Compiler-private aliases beyond the readable getter boundary remain unproved. Real rendering, operating-system memory release and hardware fault identity remain outside this qualification.

Normal results remain pending until both common builds complete. The normal driver checks eight complete canonical archive origins before selecting functions, linking or execution. Receipts pin the executed file, map, imports and run log. No original executable runs. Production sources remain frozen.


## Column-row removal closure

Three complete Main bodies add 353 bytes and 149 instructions. All three assembly boundaries preserve complete native bytes. They retain the published iterator word and the two nested free packets. No table, string or state owner is added.

The cell remover captures the requested row before either free call. Zero and negative indices select the first cell. A positive index stops at the captured end. An end selection performs no free or compaction. A selected record supplies its captured text pointer, then the captured record pointer, to two separate free calls.

After the calls, the method reads the current count and array. It retains the previously selected cursor. Forward copies compact later pointers and decrement the live count. The last pointer slot is not cleared. Changes during free callbacks remain visible at the original read points. No invented repair reconciles a changed array with the captured cursor.

The outer method captures the original public row before column callbacks. Actual tree minimum and successor providers visit each column. Each column receives that captured row even if a callback changes the public word. The method then reads the current row-state array and count. It copies each later eight-byte record forward, with a four-byte store followed by four ordered byte stores.

The final invalidation uses the current control table. Its full EAX result remains the outer return value. The sentinel writer stores tree+4 through the original output pointer and returns that pointer. The actual enclosing caller at 00608F80 calls the new row remover. Its complete 199-byte span supplies caller evidence but receives no recovery credit.

| Main address | Complete bytes | Method |
|---|---:|---|
|006074F0|136|Free and remove one column cell|
|00607C30|205|Remove a row across columns and row states|
|00609500|12|Publish the embedded tree sentinel|

The outer iterator output is the original S-4 word. Its child removal entry is S-28. At child entry R, each free entry is R-20. The free argument is R-16, the dispatch packet is R-48, and the lowest dispatch entry is R-64. The outer path therefore reaches S-92. Complete native and emitted graphs check all 149 instructions, stack joins and RET4 boundaries.

Original Main IAT cell 006E96F4 names rts.dll export ?_memFree@@YAXPAX@Z. That real export resolves to 1000C5B0. The fixture composes the unchanged canonical Main trampoline and complete 130-byte RTS free provider. It also composes actual tree minimum 0045B2B0 and successor 0045B280. Selected functions retain their complete generated bytes, named bindings and original local-label coordinates.

Private Debug and Release each pass 96 groups. Four runtime origins comprise the new methods, actual tree methods and two selected free origins. Six audit records include both unchanged complete selection origins. Cases check empty trees, signed indices, null records, free ordering, public row changes, changed arrays, changed counts and changed tree links. Other cases check balanced trees, partial callback state, fresh row-state arrays and fresh invalidation tables.

The lowest memory dispatcher and invalidation callback are explicit test controls. The dispatcher captures its three pending words before compiler code can reuse public argument homes. The direct custom-heap tail and memory-operation callback fail if entered. Actual Main and RTS free providers execute; no production free provider is replaced. The import gate runs before each reconstructed executable.

Normal results remain pending until both common builds complete. The normal driver checks four complete canonical archive origins before linking or execution. Receipts pin the executable, map, imports and run log. No original executable runs. Real operating-system memory release, extra asynchronous mutations, malformed-pointer fault identity and the complete enclosing control remain unproved.


## Column-cell update closure

Six complete Main bodies add 544 bytes and 211 instructions. Four assembly boundaries preserve 431 native bytes. Two readable lookups account for the remaining 113 native bytes. Their memory effects follow sequential volatile reads. Added compiler-private frame aliases and incidental volatile-register values remain outside the readable contract.

The outer methods use the actual control-cell pointer at offset 1B6. The default entry passes style four through a new four-word packet. The explicit entry retains the original four public words through its tail. A null child returns with the native EAX value. Neither path adds a success value or a new null-pointer guard.

The update method performs a signed tree lookup before it reads the row cell. Tree lookup publishes its result into the original public column word at S+8. An existing cell with equal text and an equal style returns without invalidation or allocation. Otherwise, two separate invalidation calls surround replacement. The second call reads the current table. Public row, text and style words are sampled at their original native points.

Replacement captures the selected vector cell before it frees the old text and record. It reads the public text word after those frees. Both allocator outputs reuse the original public row word at replacementS+4. The first allocator public packet begins at S-20; the second begins at S-24. Their lowest operation words are S-64 and S-68. The actual Main-to-RTS allocation path preserves these coordinates.

A failed first allocation leaves the selected vector cell null. A failed second allocation leaves the new record published with a null text pointer. The method still reads and stores the late style word after that second failure. Styles zero through three remain unchanged; other signed values store four. Native EAX returns remain unchanged. No invented rollback frees the partially published record.

The cell lookup retains signed index checks and wrapping four-byte address arithmetic. Invalid indices select the current end and return null. Tree lookup captures the wanted key only when the root exists. It uses signed ordering and rereads the candidate key before publication. An empty tree does not read the key pointer. Its missing-key result is the actual embedded sentinel at tree+4.

| Main address | Complete bytes | Method |
|---|---:|---|
|00608E50|37|Update with default style|
|00608E80|20|Forward explicit update packet|
|00607A10|161|Compare and update cell|
|006074C0|46|Read cell by signed index|
|006073E0|213|Replace text and style record|
|00609510|67|Find signed tree key|

Private Debug and Release each pass 155 groups. Four runtime origins supply the new methods, actual text methods, the actual RTS allocator and the selected Main allocation boundary. Five audit records include the unchanged complete binding origin. Cases check null children, unchanged text, signed indices, public-home aliases, callback changes, allocation failures and partial publication. The import gate runs before execution. Retained private executable and log hashes were added without repeating the cases.

The static check covers all six complete native spans, named bindings and 211 control-flow instructions. Fresh caller windows show actual three-word and four-word calls. The emitted lookup and address-helper graphs have balanced stacks and the correct return cleanup. Only generated address helpers and the known Debug CRT stack check are permitted callees there. Each helper receives zero native body credit. Normal archive results remain pending until the common build completes.

The normal driver checks all four canonical archive origins before linking or execution. It checks the full binding origin before selection. Each normal receipt pins the executed executable and run log. No table, string, allocator state or enclosing object receives ownership credit. Existing canonical providers remain unchanged.

Memory dispatch, memory free and invalidation use explicit fixture controls. These controls do not replace production providers. The actual text length, copy and equality functions run in the fixture. Missing constructors, complete table extents, real rendering, additional aliases and hardware fault identity remain unproved. No original executable or original asset runs.


## Scroll-group interface closure

Nine complete Main bodies add 298 bytes and 109 instructions. Eight assembly boundaries preserve 284 native bytes. The fourteen-byte selection-output wrapper uses readable C++. It composes the existing callback-free selection getter, then stores its full signed result. Ordinary Win32 volatile-register changes remain permitted.

Range propagation captures the original lower and upper words before it calls the actual multiline provider. That provider retains its own three pending public words. Afterward, the new method uses the captured difference but reads the current child count and active flag. It skips the first child during enable and disable passes. Each later callback uses the current cell and table. The final collapsed flag follows the original ordered stores.

The configuration method passes the current first child and two zero words through slot 90. Observer forwarding compares the captured source with the current file-list child. It selects event AAA4000 or AAA4001 from the signed delta. The callback receives the original group, event and delta packet. Unmatched events return the native receiver value.

Suppression guards preserve EAX high bytes and change only AL before their native tails. The unused one-word action is the original RET4 body. Deletion calls the actual group and base disposers before it reads the public delete flag. The flag can change during a resource callback. The actual event-tree release runs before the optional group free.

| Main address | Complete bytes | Method |
|---|---:|---|
|00607360|34|Dispose and optionally free group|
|006072A0|24|Configure current first child|
|00607350|5|Forward selection through existing setter|
|00607160|14|Read selection and publish output|
|00607210|16|Guard clear-state operation|
|00607250|16|Guard enable-state operation|
|00607120|55|Forward signed child event|
|00607340|3|Native unused RET4 action|
|00607170|131|Propagate range and update child states|

The existing providers at 006070A0 and 006070B0 receive no new credit or duplicate definition. The existing two-slot link owner at 006F9874 remains unchanged. Two complete read-only table owners add exactly 156 bytes. The primary table at 006F9880 contains 37 function pointers. The temporary base at 006F9914 contains two purecall pointers. Separate constructor writes identify both bases.

The completed concrete secondary table has the same two-method interface as the temporary base. The following zero word at 006F991C remains excluded. The next distinct primary table begins at 006F9920. The preceding zero word at 006F987C also remains excluded. The original image has stripped relocations, so native evidence uses fixed absolute words. Generated objects contain all 39 exact DIR32 bindings with read-only permissions.

Private Debug and Release checks pass 231 groups each. Thirteen runtime origins compose the actual selection, range, classifier, state and disposal providers. Twenty audit records include seven unchanged selection origins. Cases check pending and original argument aliases, captured ranges, fresh counts, fresh flags, changed cells, partial returns and late delete flags. A negative case checks the native null-child enable fault. The import gate runs before each reconstructed executable.

The static check covers all nine complete native spans and 109 control-flow instructions.
It checks every named binding and unique canonical table provider.
Selected functions keep their complete generated bytes and bindings.
Local labels keep their original COFF section coordinates and relative offsets, including storage classes three and six.

Canonical baseline scans find no conflicting owner.
Normal Debug and Release each pass 231 groups through thirteen runtime origins and twenty audit records.
All nine methods and both table owners pass current archive checks.
The readable Debug wrapper adds the exact CRT stack-check sequence after its output store.

Its balanced path preserves EAX and returns normally.
Release retains the same nineteen-byte wrapper as the private build.
No original native-frame credit is assigned to the CRT check.

Observer callbacks, resource-manager lookup, resource release and memory free use explicit fixture controls. The unresolved control-base table has only a test identity. no production owner is invented. Unentered canonical methods fail immediately in the fixture. These checks do not establish real rendering, complete startup, extra private-frame aliases or hardware fault identity. No original executable runs.

## File-list interface closure

Eight complete Main bodies add 146 bytes and 50 instructions. Seven assembly boundaries preserve 134 native bytes. The twelve-byte first-row getter uses three ordered volatile loads in readable C++. It has no callback or public stack argument. Its contract permits ordinary Win32 volatile-register changes.

The view binder captures the original public view before registration. It reads the current row cell after registration, calls the captured row table, and stores the captured view afterward. The first-row writer captures the table before its field store and retains the callback result. Range publication captures both row values before reading its output pointer. It performs wrapping subtraction and a signed positive clamp before two ordered stores.

The state getter changes only AL. The link method preserves EAX and sets the native snapshot flag. The unused two-word action is the original RET8 body. The unsupported one-word action clears only AL. These native bodies do not supply a rendering backend.

| Main address | Complete bytes | Method |
|---|---:|---|
|00606070|49|Bind view and register allocation|
|00606920|23|Write first row and invalidate|
|00606960|12|Read first row|
|00606970|42|Publish row range|
|006072F0|7|Read state byte with EAX residue|
|00607300|5|Set linked snapshot flag|
|00606950|3|Native unused RET8 action|
|00605F70|5|Native unsupported AL-zero action|

Six read-only owners cover exactly 276 bytes. Five complete tables contain 68 named function pointers. Their addresses are 006F9768, 006F97DC, 006F97E0, 006F9870, and 006F9874. Their slot counts are 28, one, 36, one, and two. The independently addressed scalar at 006F97D8 contains exactly 17.0f. Separate constructor writes prove the one-slot base and two-slot scroll-link table boundaries.

The original Main image has stripped relocations. Native table evidence consists of fixed-image absolute words, not HIGHLOW records. Both generated data objects contain all 68 exact DIR32 target bindings and the scalar payload. Zero words at 006F9764 and 006F987C remain excluded. The next distinct scroll-group table begins at 006F9880. The canonical archive scan checks 2,310 immutable baseline members and finds no owner conflict.

Private Debug and Release checks pass 1,231 groups each. Nine runtime origins compose actual view binding, registration, allocation events, row ordering, and Main-to-RTS allocation. Eleven audit records include both unchanged selection origins. The import gate runs before execution. Cases check failed allocations, callback rewrites, fresh child cells, public output aliases, wrapping ranges, and partial EAX returns.

The static check covers all native spans, control-flow instructions, named bindings, and unique canonical providers for every table cell. Selected generated functions retain their complete bytes and external bindings. Compiler-private labels retain their original section coordinates and relative offsets.

Normal Debug and Release checks also pass all 1,231 groups, nine runtime origins, and eleven audit records. Both current archives contain the unique providers and six intended owners. The normal archive scan checks 2,319 actual members with no conflicting owner. Independent graphics reviews pass against both immutable baseline archives and both current archives.

Unentered canonical table methods fail immediately in this test fixture. Registry sorting, lower memory dispatch, and invalidation callbacks use explicit controls. The selected paths do not exercise every table target. Additional private-frame aliases, hardware fault frames, real rendering, and whole-game linkage remain unproved. No original executable runs.

## File-list visibility animation and child clipping

Two complete Main functions add 710 bytes and 211 instructions.
`00606A30` supplies the 616-byte visibility animation method. `00605D60` supplies its 94-byte child clipping provider.
Original file-list table word `006F9840` identifies the animation method.
Both methods retain assembly because public scratch words, pending callback arguments, partial returns, and x87 operations are observable.
See the file-list interface closure for the complete table owner.

Animation captures its view before observer calls but reads the current row cell and observer at their native points.
It captures the unsigned tick count, caps it at 72, and reuses the original public word as byte and coordinate scratch.
The observer flag packet retains native EAX high bytes.
Completion clears clipping before movement.

intermediate movement publishes the original four-word clip packet.
The clipping provider captures its array end but reads current cells and rectangle words between ordered stores.
Its flag store precedes rectangle reads, including overlapping source and destination cases.

Four read-only scalar owners add exactly 16 bytes at `006F9754`, `006F9758`, `006F975C`, and `006F9760`.
Every physical address occurrence is a direct four-byte x87 operand, with no address escape or interior reference.
Both compiled data objects contain the exact original payloads and read-only permissions.
Canonical archive scans find no conflicting owner.

they include the intended new definitions after the shared build.
The neighboring zero word, padding, and tables receive no owner credit.
The existing physics constant at `006E97D8` supplies the actual value one.

Private and normal Debug and Release checks pass 2,964 groups per configuration under 12 x87 controls.
Six actual runtime origins compose animation, clipping, scalar data, ftol, movement, the physics constant, and the selected group dispatcher.
Seven audit records include the unchanged full dispatcher origin and its selected generated functions.
Cases check raw EAX, public scratch, captured views, fresh row cells, observer changes, clipping overlaps, and partial state changes.

The actual dispatcher reads the changed public tick word for its second child while it retains the captured child count.
Full native caller spans show AL aggregation.
the new methods also preserve the complete native EAX result.

The byte audit checks both complete bodies, every named binding, all 211 control-flow instructions, and the unchanged dispatcher selection.
The import gate runs before each reconstructed executable.
receipts pin the consumed objects and executable inputs.
Current normal archives contain the unique new providers and the four exact scalar definitions.

Observer and invalidation callbacks remain explicit test-only controls.
no original executable runs.
Additional aliases, hardware fault-stack identity, rendered output, and whole-game linkage remain unproved.
## Row-list drawing and viewport query

Two complete Main functions cover 1,111 bytes and 369 instructions.
`006050D0` supplies the 1,079-byte row drawing method.
`005D43A0` supplies the 32-byte viewport query through renderer slot 54.
Original row-table word `006F97BC` identifies the drawing method.
Both bodies use assembly because callbacks can reach their native published frame words.

The drawing method publishes four viewport outputs at S-60, S-64, S-68, and S-72.
Its viewport getter enters at S-128 and copies the original four public pointers before the renderer callback.
The method preserves native x87 operations, integer wrapping, clipping, and pending fill and color packets.
It captures the text-array end but reads current row cells, selection, row height, and icon resources at their native points.
The selected-row path clips its fill, while the normal path sends text through the actual font providers.
Icon paths preserve the pending width argument and later viewport restoration words.

Private Debug and Release checks pass 8,100 groups per configuration under 12 x87 control settings.
The composition uses 17 actual source objects, including all ten existing direct providers.
Actual glyph lookup, text drawing, color copying, bitmap scaling, viewport, fill, manager, and CRT math providers run in these checks.
Cases check empty and clipped lists, selection, scrolling, scales, callback changes, published pointer aliases, and raw query returns.
A reconstructed native reference checks callback traces and final state; it is test-only code.
The full-byte audit checks every named binding and reaches all 369 instructions.

Renderer virtual calls, unused resource services, allocation, and exceptional math remain explicit test-only boundaries.
Unentered function controls fail immediately; unused borrowed data receives no owner credit.
The fixture permits only system and CRT imports, checked before execution.
The four-byte scrollbar scalar at `006F97D8` and the enclosing row table remain unowned views.
Actual rendering output, exceptional inputs, additional aliases, and full game integration remain unproved.

Normal Debug and Release each pass 8,100 groups against seventeen exact current archive origins.
The full-byte, binding, native-frame, and zero-owner checks pass. Rendering output remains unproved.

## Row visibility propagation

Two complete Main functions cover 166 bytes and 64 instructions.
`00604FD0` hides a row list and its captured child range.
`00605000` shows a row list, positions its selected child, and can tail-call that child.
Original table words at `006F977C` and `006F9780` identify these methods.
The enclosing table remains an unsized view, and no storage receives owner credit.

Hiding calls the actual base provider before it captures the array and end.
Each iteration reads the current cell and child table, while the captured end remains unchanged.
Showing calls the actual base provider before it reads the signed selection index.
It captures the selected cell, sends wrapping coordinates, then reads that same cell again after the position callback.
The fresh child count controls the final tail call through the fresh child table.
Raw EAX and the original tail stack remain intact.

Private Debug and Release checks pass 130 groups per configuration.
These include 105 prior constructor and insertion groups, plus 25 visibility groups.
The composition uses 19 actual runtime objects and one additional canonical allocator origin for static checks.
Cases check callback changes to arrays, counts, selected cells, tables, flags, and coordinates.
The position callback enters at S-24; the final child tail enters at the original S.
The full-byte audit checks both bodies, named bindings, and all 64 control-flow instructions.

Immutable baseline archives contain neither new provider.
The fixture uses actual base show, hide, row construction, allocation, registry, and insertion providers.
Resource, virtual, and memory callbacks remain explicit test-only boundaries; unentered reused methods fail immediately.
The fixture permits only system and CRT imports.
Drawing, complete table ownership, additional aliases, and full game integration remain unproved.

Normal Debug and Release checks pass 130 groups through nineteen runtime origins and twenty audited object records.
All 166 native bytes and named bindings match the current archive objects.

## Wide row insertion and file-list refresh

Six complete Main functions cover 694 bytes and 246 instructions.
The 587-byte append body is `00605640`; `00606460` supplies its 56-byte file-list forwarder.
The two 17-byte iterator-end writers are `00607390` and `006073B0`.
`006073D0` is the native three-byte RET8, and `005FBCA0` supplies the 14-byte layout-refresh bridge.
Fresh caller spans show real menu paths reaching the wide file-list forwarder.

The append method captures the original text pointer, copies its current words, and grows both native arrays in forward order.
The initial text-allocation output occupies S-12; that word later stores the constructed child.
Vector growth and child allocation reuse the public text word at S+4.
The initial allocator packet starts at S-32; later packets start at S-36, with nested row allocation reaching S-128.
The parent order callback retains the captured child table, while later array publication reads the current public and saved words.

Failed text-array growth keeps the original text count but can still create and append a child.
Failed child-array growth leaves that count unchanged but still binds and hides the constructed child.
The iterator-end writers return normally; they do not throw exceptions.
The native RET8 does not destroy old elements, and no replacement cleanup is added.
A successful null vector can retain a count with no base, or cause the native access fault when a nonzero destination is reached.

Private Debug and Release checks pass 105 groups through 18 actual runtime objects per configuration.
The audit also checks the canonical Main allocator origin, for 19 object records.
These comprise 69 prior groups and 36 insertion groups through actual strings, row construction, sizing, order, hide, registry, allocation, and position providers.
Cases check raw allocation status, partial growth, forward overlap, changed public text, captured tables, late saved children, and the native access fault.
Every emitted byte and named binding matches its complete native span; the frame ledger reaches all 246 instructions.
Both immutable baseline archives lack all six new providers.

The two identical end-writer bodies remain separate physical entries in one non-COMDAT section; the fragment requires `/Gy-`.
No storage receives owner credit, and enclosing tables remain borrowed views.
Resource and virtual callbacks, memory dispatch, and release services remain explicit test-only boundaries; unentered reused methods fail immediately.
The fixture permits only system and CRT imports, and the layout-refresh composition checks an empty real record list.
Complete asset loading, callback behavior, additional frame aliases, and full game integration remain unproved.

Normal Debug and Release checks pass the same 105 groups through 18 runtime objects and 19 audit records per configuration.
Both current archives contain all six providers; the two 17-byte writers remain separate non-COMDAT entries.
The owner check finds no new storage definitions.

## Recursive row hit and hover

Two complete Main functions cover 534 bytes and 192 instructions.
`00605A80` supplies the 242-byte hit query, and `00605C30` supplies the 292-byte hover and edge-scroll method.
The recovered input dispatcher calls the actual row slots at offsets 68 and 6C.
Original table words at `006F97D0` and `006F97D4` identify these methods; the enclosing table remains unowned.

Both methods capture coordinates before the recursive child callback.
Changes to their public coordinate words do not replace those captures.
The hit method reads the current popup index after a successful child result and returns its captured depth plus one with native wrapping.
Its fallback checks current bounds, applies signed row division, and rejects populated child rows before selecting through `00605A30`.

Hover captures its initial visibility decision and reads current bounds and row metrics after the child callback.
It retains signed division, wrapping arithmetic, edge direction, and native scroll-rate calculation before calling the existing popup provider at `00605B80`.
The inactive path changes only AL; skipped outer bounds retain the native raw result, including a preceding child callback result.
Complete assembly retains public callback words, captured registers, recursive packets, and both RET8 boundaries.
No new storage receives owner credit.

Private Debug and Release checks pass 253 groups through four actual runtime objects per configuration.
Actual input, selection, popup, and child-selection providers participate in the fixture.
Cases check coordinate captures, fresh callback state, recursive depth, bounds, scroll edges, partial returns, and signed division faults.
Every emitted byte and named binding matches its complete native span; the frame ledger reaches all 192 instructions.
Both immutable baseline archives lack the new providers.

Zero row height still causes the native division fault; no replacement result or validation is added.
Virtual callbacks and borrowed table identities remain explicit test-only boundaries, and unentered reused methods fail immediately.
An import gate permits only system and CRT modules before fixture execution.
Complete table extents, external callback behavior, fault-stack identity, and full game integration remain unproved.

Normal Debug and Release checks pass 253 groups through four actual runtime objects per configuration.
The current archive audit checks all 534 native bytes, named bindings, and unique providers for both functions.
The independent graphics review passes both configurations with no concrete mismatch.

## Kind-16 file-list construction

The complete constructor at `00605DC0` covers 422 bytes and 115 instructions.
The actual kind-16 factory calls it, and its child uses the recovered row-list constructor at `00604B10`.
It creates both observer arrays, the embedded link, and the owned row-list child.
No new storage receives owner credit; all three table addresses remain genuine unsized views.

The original public S+4 word first holds the cursor and then receives the child allocation result.
The constructor reads the current cursor after both observer allocations and captures its record before child allocation.
Its 20-byte style packet occupies S-20 through S-4 and remains visible to the child constructor.
The outer allocator argument packet starts at S-44; the nested row allocator starts at S-92 and reaches S-136.
Complete assembly retains these public and published words, pending arguments, captured registers, and raw allocation results.

After child construction, the order callback runs before identity, ownership, and link publication.
The constructor keeps its captured child while it reloads the current embedded child-slot pointer after that callback.
Allocation failures preserve the native partial state, and a successful null child allocation skips construction.
A null font still reaches the native divide-by-zero fault; no replacement success or cleanup is added.

Private Debug and Release checks pass 106 groups through 13 actual runtime objects per configuration.
The audit includes the canonical Main allocator origin, for 14 object records.
These comprise 69 prior groups and 37 constructor groups through actual base, row-list, order, sizing, registry, and Main/RTS allocation providers.
Cases check full EAX status, cursor replacement, captured records, changed public output words, style-packet changes, and fresh final child slots.
Every emitted byte and named binding matches the full native span; the frame ledger reaches all 115 instructions and its RET4.
Both immutable baseline archives lack the new provider.

Resource, virtual-table, memory-dispatch, and release callbacks remain explicit test-only boundaries.
Unentered reused methods fail immediately, and an import gate permits only system and CRT modules before fixture execution.
Complete table extents, real asset loading, added private-frame aliases, and full game integration remain unproved.

Normal Debug and Release each pass 8,100 groups against seventeen exact current archive origins.
The full-byte, binding, native-frame, and zero-owner checks pass. Rendering output remains unproved.

## Recursive row-list construction and lifetime

Three complete Main functions cover 725 bytes and 230 instructions.
`00604B10` initializes the recursive row list in 387 bytes.
`00604CA0` releases its resources, text rows, and child lists in 304 bytes.
`006072C0` supplies the complete 34-byte deleting destructor.
The actual child-creation caller at `0060575A` calls this constructor, and the table word at `006F976C` names its deleting destructor.

The constructor retains captured height, late public width and style reads, overlapping style-copy order, and fresh orientation reads.
Its allocator output pointers address the actual fields at object+7B and object+BB.
The pending allocator words start at constructor S-24; the lowest dispatcher word is S-68.
Font and arrow names occupy native S-20 before each resource-manager callback.
The native code leaves both arrow fields unchanged unless the initial post-font orientation equals one.

Disposal captures the text range, reads each current text cell, and then repeatedly removes the first child.
It reloads child count and base after callbacks and retains the native forward-copy direction.
The deleting destructor reads its public flag after disposal and returns the original object.
Complete assembly bodies retain these public and pending words, saved registers, raw results, and the native base-disposal tail.
No new storage receives owner credit; the table and both arrow names remain genuine unsized views.

Private Debug and Release checks pass 69 groups through nine actual runtime objects per configuration.
The audit also checks the canonical Main allocator origin, for ten object records.
Actual base, sizing, registry-removal, and Main/RTS allocation providers participate in the fixture.
Cases check allocation failure and full EAX status, public-word changes, overlapping style copies, captured ranges, fresh child state, and late delete flags.
Every complete emitted body and named binding matches its native span; the frame ledger reaches all 230 instructions.
Both immutable baseline archives lack the three new providers.

The native constructor divides by zero when its font result is null; the reconstructed fixture checks that fault without substituting success.
Resource-manager, font, bitmap, virtual-table, memory-dispatch, and release callbacks remain explicit test-only boundaries.
Unentered reused methods fail immediately, and the executable import gate permits only system and CRT modules.
Complete resource loading, enclosing tables, faults outside the checked case, and full game integration remain unproved.

Normal Debug and Release each pass 8,100 groups against seventeen exact current archive origins.
The full-byte, binding, native-frame, and zero-owner checks pass. Rendering output remains unproved.

## File-list input and scrolling

Six complete Main functions cover 1,143 bytes and 419 instructions.
The addresses are `006060B0`, `00604EF0`, `00605080`, `00605B80`, `00605F80`, and `00606940`.
The complete input dispatcher covers 611 bytes through its final return at `00606312`.
It handles mouse flags, tick events, and all native key branches.
The other methods supply recursive scrolling, popup selection, range observers, and the actual scroll forwarder.

The dispatcher captures its event pointer and reads packet fields at their original callback epochs.
Later changes to the public pointer word do not replace that captured pointer.
Initial mouse decisions use captured flags; later decisions read the current packet flags and coordinates.
Popup selection captures its original row before callbacks, captures the hide range, and reads the current child cell.
The range dispatcher reads its observer range after the parent callback and retains the captured end during notification.

Recursive tick processing retains child order, signed counter comparisons, wrapping arithmetic, and partial AL results.
The scroll method retains signed bounds and callback results above AL.
Complete assembly bodies retain public words, pending virtual arguments, saved registers, and raw results without moved helper frames.
The fixture checks the first mouse callback argument at native S-20.
No new storage receives owner credit, and the surrounding control tables remain native views.

Private Debug and Release checks pass 411 groups with 49 actual runtime objects per configuration.
The audit includes one canonical allocator origin object, for 50 object records.
These include 325 prior groups and 86 input groups.
Cases cover key branches, mouse flags, recursive ticks, signed overflow, captured rows, changed public words, current cells, and actual range observers.
Every complete emitted body and named relocation target matches its native span.
The frame ledger covers all 419 instructions, stack joins, and native return and tail paths.

The immutable baseline contains existing source, object, and library copies.
Both baseline archives lack providers for all six new addresses; no existing correction receives new body credit.
The executable import gate permits only system and CRT modules before execution.
Virtual input callbacks, borrowed tables, and lower allocation and release services remain explicit test-only boundaries.
Added private frame aliases and complete game integration remain unproved.

Normal Debug and Release checks pass 411 groups through 49 runtime objects per configuration.
The current archive audit checks 50 object records, all 1,143 bytes and named bindings, and unique providers for all six bodies.
The independent graphics review also passes both configurations with no concrete mismatch.


## File-list lifetime and sizing

Seven complete Main functions cover 742 bytes and 264 instructions.
The addresses are `00604DD0`, `00605510`, `005FECF0`, `00606320`, `006063B0`, `00607040`, and `00607310`.
Both immutable baseline libraries lack code providers for all seven addresses.
These are new bodies; existing registry, font, selection, observer, and base-disposal providers receive no new credit.
No new storage receives owner credit; tables `006F97E0` and `006F97DC` remain unsized native views.

Row cleanup retains the current element cell across callbacks and reads the current count and array boundary before each forward copy.
Registry removal precedes a fresh child-cell read and virtual deletion.
Sizing captures the original dimensions and text range, measures through the real font provider, and retains signed wrapping arithmetic.
The sizing callback receives its original pending words, and the final notification reads the current link before its native tail call.
Complete assembly bodies retain these stack coordinates and raw register results without moved helper frames.

Disposal reads the ownership byte before it changes the tables.
It releases the owned child, then the current selection array, then the current range array, before base disposal.
A callback can change the later array pointer and prevent that cleanup branch.
The deleting destructor reads its public flag after disposal; callbacks can change that flag before the final free.
Null arrays retain their existing count and capacity fields, as in the original code.

Private Debug and Release checks pass 325 groups with 48 actual runtime objects per configuration.
The audit includes one canonical allocator origin object, for 49 object records.
These include 279 prior groups and 46 lifetime and sizing groups.
Cases cover live counts, changed cells, fresh array pointers, real registry removal, font measurement, pending sizing words, tail-entry coordinates, and public delete flags.
Every complete emitted body and named relocation target matches its native span.
The frame ledger covers all 264 instructions, stack joins, and native return and tail paths.

The immutable baseline contains existing source, object, and library copies.
The executable import gate permits only system and CRT modules before execution.
Controlled callbacks, release operations, borrowed tables, and the lower allocator dispatcher remain explicit test-only boundaries.
Added private frame aliases and complete game integration remain unproved.

Normal Debug and Release checks pass the same 325 groups through 48 runtime objects per configuration.
The current archive audit checks 49 object records, all 742 bytes and named bindings, and unique providers for all seven bodies.
The independent physics review also passes both configurations with no concrete mismatch.


## File-list observer arrays

Four complete Main functions cover 658 bytes and 220 instructions.
Registration methods `00606530` and `00606610` grow the range and selection observer arrays.
Removal methods `006066F0` and `00606770` remove the first matching pointer with a forward copy.
The actual selection dispatcher `00605FD0` consumes the second array.
No new storage receives owner credit.

Registration captures the original count, publishes capacity before release, and reads the current source pointer during each copied word.
It reads the public observer word after allocation and release callbacks.
The new pointer is published from the current allocator output word after release.
Complete assembly bodies retain partial EAX results and overlapping forward-copy behavior.
They also retain the native success path with a null output; no added guard changes that path.

The allocator output remains at native S-4, and the Main allocation argument packet starts at S-24.
The lowest native RTS dispatcher word remains at S-68.
The composition uses the actual canonical Main allocation tail and RTS allocation dispatcher.
The selected Main body and relocation remain unchanged from the canonical object.
The test controls the lower dispatcher and release boundary; it does not replace production providers.

Private Debug and Release checks pass 279 groups with 38 actual runtime objects per configuration.
The audit also includes the canonical allocator origin object, for 39 object records.
These include 218 prior groups and 61 observer-array groups.
Cases cover allocation failure, high status bits, late public reads, current source pointers, changed output words, and actual notification after registration.
Every complete emitted body and named relocation target matches its original native span.
The frame ledger covers all 220 instructions, stack joins, and native RET4 exits.

The immutable baseline contains existing source, object, and library copies.
The executable import gate permits only system and CRT modules before execution.
Borrowed tables, controlled callbacks, and the lower allocation dispatcher remain explicit test-only boundaries.
Added private frame aliases and complete game integration remain unproved.
Normal Debug and Release checks pass 279 groups per configuration against exact current archive members.


## File-list selection

Five complete Main functions cover 419 bytes and 149 instructions.
The addresses are `00605A30`, `00605FD0`, `00606020`, `00606850`, and `006070B0`.
The scroll-group forwarder uses its current list control and retains the public selection word at S+4.
The packed setter selects the parent row before it reads the current row array and child cell.
It captures both row components before callbacks; later changes to the public word do not change the captured child row.

The row selector retains signed bounds, wrapping DWORD arithmetic, callback results above AL, and partial failure results.
The refresh method publishes its eight-byte output at native S-8 and reads the current table again before the selection query.
The observer method retains its pending event value at native S-12.
It reads the observer range after the parent callback, captures the end, and reads each current observer cell.
Complete assembly bodies retain these register results and exposed stack addresses without moved helper frames.

The ledger is `native-proof.json`; `frame-ledger.json` covers every instruction and stack join.
The immutable baseline contains existing source, object, and library copies.
The composition uses the actual existing selection getter, selection table, and multiline range and selection providers.
No new storage receives owner credit; unresolved scroll tables remain unsized views.

Private and normal Debug and Release checks pass 218 groups with 35 actual provider objects per configuration.
These include 185 prior groups and 33 selection groups.
Cases cover signed and packed rows, current row storage, public argument mutation, captured observer ranges, and both published stack addresses.
Every complete emitted body and named relocation target matches the original native span.
The executable import gate permits only system and CRT modules before execution.
All 35 normal provider objects match their current archive members. Native byte and binding checks pass.

Controlled virtual callbacks and borrowed data remain explicit test-only boundaries.
Added private frame aliases and complete game integration remain unproved.


## Scroll notifications

Five complete Main functions cover 232 bytes and 84 instructions.
The addresses are `00606CA0`, `00606CF0`, `00607050`, `00607220`, and `00607260`.
The complete assembly bodies retain partial EAX results, native tail calls, and the pending first-child word.
The caller passes an embedded receiver at group offset `9C5` to both notification methods.
The native ledger is `native-proof.json`; `baseline-inputs.json` pins immutable source, object, and library copies.

The enable path activates the parent, enables the group, and focuses the first child before it reads the child count.
The disable path clears the group before it reads that count and refreshes the parent after the child loop.
Each loop captures its iteration count and reads each current child cell.
The alternate enable path reads the current first child after the control callback.
The focus helper publishes the first-child word at its native entry stack offset S-4.

Private and normal Debug and Release checks pass 185 groups with 31 actual provider objects per configuration.
These include 163 prior groups and 22 notification groups.
Cases cover partial returns, signed counts, count changes, fresh child cells, parent null paths, and the native pending focus word.
The composition uses the actual existing group-state and parent-refresh providers.
The executable import gate permits only system and CRT modules before execution.

No new storage receives owner credit.
The table at `006F9874` remains an unsized native view because its complete interface extent is not proved.
The primary and base tables also remain views.
Controlled child callbacks, event registration, and borrowed data remain explicit test-only boundaries.
Added private frame aliases and complete game integration remain unproved.
All 31 normal provider objects match their current archive members. Native byte and binding checks pass.


## Explicit scroll-group construction and child attachment

Two source files recover two complete Main bodies: 310 bytes and 97 instructions.
The readable constructor `00606EF0` covers 103 native bytes. The complete attachment method `00606F60` covers 207 native bytes.
Fresh native calls link both methods to chat setup `004640D0`: two constructor calls and eight attachment calls.

The ledger is `.local/menus/layout-scroll-values-v1/native-proof.json`.
No new storage receives owner credit. Existing scroll-group tables remain genuine unsized views.

The attachment method retains the original child argument at S+4 and its pending binding word at S-20.
It captures the step before callbacks and retains the original child when callbacks change those words.
Later event bindings and slider attachment read the current list pointer.
The complete assembly body retains partial EAX results and clears only AL before return.
A moved helper frame would change the pending argument address.
The native null-child path still reaches classification without a guard; this packet adds no failure handling.

Private Debug and Release fixtures pass 163 groups with 29 actual provider objects per configuration.
These include 124 prior groups and 39 new constructor and attachment groups.
Cases cover step defaults, signed wrapping, changed public and pending words, changed child kinds, current lists, and register results.
They compose actual group initialization, classification, child append, step changes, event binding, resource names, state changes, and disposal.
The emitted attachment body matches all 207 bytes after nine checked address bindings.
Complete native control-flow checks cover stack joins and return cleanup for both bodies.

Immutable copies retain the preceding scroll-group sources, six related objects per configuration, and both archives before source changes.
The build fragment lists the two new source files.

Normal Debug and Release fixtures pass all 163 groups with 29 actual provider objects per configuration.
Both archive audits check current member payloads, unique providers, all native spans, and the complete 207-byte assembly body.
They also check all nine address bindings, native stack joins, caller evidence, and unchanged preceding source and baseline copies.

Child creation, event registration, borrowed data views, locale state, and observers remain explicit fixture boundaries.
Unentered canonical methods fail immediately if a case reaches them. Original components never run.
Private-frame aliases, null-pointer fault identity, complete chat setup, full table ownership, and game integration remain unproved.

## Scroll-group construction and allocator output

The kind-15 scroll-group chain adds three complete bodies: 466 bytes and 131 instructions.
The readable constructor `00606D40` covers 432 native bytes.
Two short assembly methods cover slider step `005FECE0` and list attachment `006063E0`, retaining their register results.
The ledger is `.local/menus/layout-scroll-group-v1/native-proof.json`.
No new storage receives owner credit. Three unsized table declarations remain genuine native views.

Construction captures the receiver, depth, first slider, and child before callbacks.
After each child completes, it reads the actual public cursor word again before advancing to the next record.
Step changes use the current group step and the captured record kind.
Event bindings read the current list before the second registration and again before slider attachment.
Final flag writes follow those callbacks.

Private Debug and Release fixtures pass 124 groups with 27 actual provider objects per configuration.
These include 97 prior groups and 27 new scroll-group groups.
They compose actual group initialization, classification, child binding, step setters, event binding, resource names, state changes, and disposal.
Cases cover creation failure, changed public cursors, late step changes, signed depths, changed list receivers, and raw register results.
Static checks cover all complete spans, both exact assembly methods, native stack joins, and current provider references.

Normal Debug and Release scroll-group fixtures pass all 124 groups with 27 actual provider objects per configuration.
Both archive checks cover 28 objects, including the existing factory caller checked without execution.
They check current member payloads, unique providers, the complete native ledger, and both exact assembly methods.

The existing allocator `0045BAA0` also receives a zero-credit correction: its complete 43-byte body now retains the native output at entry ESP minus four.
Its pending Main allocation arguments start at entry ESP minus twelve. The native dispatcher packet extends to entry ESP minus 56.
Immutable copies retain the preceding source, header, objects, and libraries.
The correction ledger is `.local/menus/resource-allocator-public-home-v1/native-proof.json`.
All five existing data payloads remain unchanged.

Private Debug and Release allocator fixtures pass 288 groups through the actual Main tail and RTS allocation provider.
They cover direct, dispatched, and disabled allocation; full status words; missing outputs; and aliases of the public size and output words.
Copied manager-cleanup and command-registry fixtures also pass with the corrected actual allocator.
The emitted member matches all 43 native bytes after its single checked address binding.

Normal Debug and Release allocator fixtures pass all 288 groups with the actual Main tail and RTS provider.
Both affected regressions pass against current archive members.
The audit checks all 43 native bytes, the other four unchanged function bodies, and all five unchanged data payloads.

Generic child creation, event registration, borrowed views, locale state, lower heap allocation, and dispatch controls remain explicit fixture boundaries.
Original components never run. Complete scroll-group tables, private-frame aliases, native fault identity, and full-game linkage remain unproved.

## Explicit-value repeat-button construction

One source file recovers the complete constructor `005FF0B0`: 763 bytes and 245 instructions.
Four native calls from chat setup `004640D0` use this constructor for scroll buttons.
It reuses the existing repeat-button table and providers. No new storage receives owner credit.
The ledger is `.local/menus/layout-repeat-values-v1/native-proof.json`.

The assembly body retains all 14 public argument words and all pending argument addresses.
It caches three later resources in the original name, kind, and flag words.
The sixth public word holds each bitmap pointer and then the published allocation output.
Later name loads and final coordinates read the current public words after callbacks.
The first resource remains captured across later loads. Failure cleanup reads the current cached resource words.

Private Debug and Release fixtures pass 400 groups with 36 actual provider objects per configuration.
They include 329 prior groups and 71 new constructor groups.
Cases cover all resource combinations, allocation failure, missing outputs, default steps, changed names, cached pointers, coordinates, and saved registers.
They compose the actual value base, sprite constructor, bitmap dimensions, drawing, conversion, activation, and notification providers.
The full emitted body matches all 763 native bytes after 36 checked address bindings.
A complete 245-instruction control-flow ledger checks pending words, stack joins, return depth, and the native 56-byte argument cleanup.

Immutable copies retain the preceding Debug and Release archives and all three repeat-button objects before source changes.
Both final archive checks pass 400 groups with 36 actual objects. The shared build includes the new constructor.
No existing source or CMake file changes in this packet.

Allocation, bitmap loading, bitmap methods, and observers remain explicit fixture boundaries.
Unentered canonical methods fail immediately if a case reaches them. Original components never run.
Added private-frame aliases, complete chat setup, component linkage, and full-game behavior remain unproved.

## Numeric repeat group

Three source files recover nine complete Main bodies: 486 bytes and 163 instructions.
They close kind-14 construction `005FF710`, label updates, child binding, step direction, enable and disable tails, and lifetime.
The ledger is `.local/menus/layout-repeat-group-v1/native-proof.json`.
The unused rounding method `005FF8C0` remains outside this recovery.

Two readable bodies cover 212 native bytes. Seven exact assembly entries cover 274 native bytes.
Construction changes its actual public cursor word into the signed group ID and reads that word again after callbacks.
It retains the captured cursor and child while later calls read the current record pointer.
The formatter retains the native 80-byte text buffer and pending arguments.

The child binder retains partial EAX returns. Deletion reads the actual caller flag after base disposal.

One complete read-only table owns 148 bytes at `006F9330`.
All 37 slots bind genuine canonical providers.
The preceding owned table ends at its start. An independent following table starts after the excluded zero word at `006F93C4`.
The full original text scan finds one direct publication.
The ownership scan checks 2,154 normal Debug objects and finds no conflicting or enclosing owner.

The numeric format at `00755E74` remains a borrowed native view.

Private Debug and Release fixtures pass 97 groups with 25 actual provider objects per configuration.
They compose actual group initialization, child classification, binding, state changes, disposal, the format engine, and integer formatting helpers.
Cases cover creation failure, changed records, signed group IDs, callback changes to the public word, step wrapping, formatting, and late deletion flags.
The formatter callback receives the native buffer address. The actual RET 16 entry leaves EAX and EDX unchanged.

Native and emitted checks cover all spans, seven exact assembly bodies, return cleanup, and all table relocations.
Normal Debug and Release fixtures pass all 97 groups with 25 actual provider objects per configuration.
Both archive checks cover 26 objects, including the existing factory caller checked without execution.
They check current member payloads, unique providers, all 37 table targets, and all seven exact assembly bodies.
The final ownership scan checks 2,166 current normal Debug objects and finds only the intended table.

Generic child creation, borrowed data views, locale state, and observers remain controlled fixture boundaries.
Unentered canonical methods fail immediately if a case reaches them. Original components never run.
The original empty geometry entry provides no drawing behavior.
Private-frame aliases, exceptional division behavior in existing providers, full component linkage, and full-game behavior remain unproved.

## Repeat-button construction, state, and events

Three source files recover 20 complete Main bodies: 1,711 bytes and 535 instructions.
They close kind-13 construction `005FED90`, sprite construction `005FED20`, sizing, drawing, value changes, repeated input, and lifetime.
The ledger is `.local/menus/layout-repeat-button-v1/native-proof.json`.
That earlier batch excluded the separate 763-byte alternate constructor `005FF0B0`. The later recovery above supplies it.

Four readable bodies cover 473 native bytes. Sixteen exact assembly entries cover 1,238 native bytes, including the complete 795-byte factory.
The factory retains its exposed 16-byte frame, public height word, cached resource words, and saved register words.
Nested allocation and bitmap calls publish their actual native argument addresses relative to that frame.
Callbacks can change the public height, cached resources, and saved registers before later native reads.
A conventional helper would move these published argument addresses.

State changes retain partial EAX results and the captured receiver, table, and slot address across invalidation.
Events capture flags before callbacks and read current sound fields afterward.
Disposal reads each current resource after earlier release callbacks and reads the child before deletion.
The internal four-cell switch data at `005FF5F4` receives no owner credit.

Two complete read-only tables own 248 bytes: 26 sprite slots at `006F9238` and 36 control slots at `006F92A0`.
All 62 slots bind genuine canonical providers.
Adjacent tables, independent constructors, and four direct text references establish their complete extents.
The preceding zero word receives no owner credit.
The initial ownership scan checks 2,135 normal Debug objects and finds no conflicting or enclosing owner.

Private Debug and Release fixtures pass 329 groups with 35 actual provider objects per configuration.
These include 190 prior slider groups and 139 repeat-button groups.
Cases cover resource failures, callback changes, exact nested argument addresses, saved register aliases, raw returns, state changes, and deletion.
They compose actual slider bases, event allocation, bitmap dimensions, scaled drawing, conversion, activation, and notifications.
Native and emitted checks cover all spans, return cleanup, all 16 exact assembly bodies, and all 62 table targets.

Normal Debug and Release fixtures pass all 329 groups with 35 actual provider objects per configuration.
Both archive checks cover 36 objects, including the existing factory caller checked without execution.
They check current member payloads, unique providers, all 62 table targets, and all 16 exact assembly bodies.
The final ownership scan checks 2,154 current normal Debug objects and finds only the two intended tables.

Original components never run. Resource loading, allocation, bitmap methods, and observers remain explicit fixture boundaries.
The sound call binds its genuine provider but does not execute in this fixture.
Existing native empty bitmap services provide no working surface backend.
Private-frame aliases, division faults, full component linkage, and full-game behavior remain unproved.

## Slider factory, interaction, and tables

Five source files recover 36 complete Main bodies: 3,222 bytes and 1,142 instructions.
They close kind-12 construction `005FE3F0`, sprite construction `005FDF70`, sizing, drawing, lifetime, and slider interaction.
The event path includes drag capture, hit tests, value conversion, keyboard changes, parent notifications, and activation.
The full ledger is `.local/menus/layout-slider-v1/native-proof.json`.

Six readable bodies cover 1,313 native bytes. Thirty exact ABI entries cover the remaining 1,909 bytes.
Those entries retain native public words, pending arguments, partial EAX returns, signed division, and the exposed drawing packet.
Construction retains the actual caller allocation word and the captured record and orientation across callbacks.

Sprite loading reads current name arguments and retains the current first resource across later dimension callbacks.
Disposal captures the bitmap or ownership byte before publishing its table, matching native access order.
Events capture flags before callbacks and read current coordinates for later calls.
Conversion retains DWORD wrapping, signed division, clamping, and native rounding order.

Two complete read-only tables own 252 bytes: 26 sprite slots at `006F9138` and 37 control slots at `006F91A0`.
All 63 targets bind genuine canonical providers. Independent adjacent tables and constructors establish the complete extents.
The full original text scan finds five direct references. The two adjacent zero words receive no owner credit.
The initial ownership scan checks 2,123 existing normal Debug objects and finds no conflicting or enclosing owner.

Private Debug and Release fixtures pass 190 groups with 30 actual provider objects per configuration.
They compose actual bases, bitmap dimensions, scaled drawing, color construction, floating-point conversion, activation, and notifications.
Cases cover failed and missing resources, public arguments, changed names, callback pointer changes, signed wrapping, drag flags, and late deletion.
Missing bitmap resources retain the original base readiness flag. No extra failure handling changes that native behavior.
Native and emitted audits pass all spans, table relocations, return cleanup, and all 30 exact ABI entries.

Normal Debug and Release fixtures pass all 190 groups with 30 actual provider objects per configuration.
Both archive checks cover 31 actual objects, including the existing factory caller checked without execution.
They check current member payloads, unique providers, all 63 table targets, and all 30 exact ABI entries.
The final ownership scan checks 2,135 current normal Debug objects and finds only the two intended tables.
Original components never run.

The newly recovered bitmap resize `0061AA00` and release `0061AA10` services are actual one-byte RET bodies.
They provide no working surface backend. Resource loading, memory, bitmap methods, and observers remain controlled fixture boundaries.
Private-frame aliases, division faults, component linkage, and full-game behavior remain unproved.

## Three-child selection group

Three source files recover 15 complete Main bodies: 1,103 bytes and 333 instructions.
They close kind-17 construction `0061B270`, event dispatch `0061B540`, opening, closing, child binding, and lifetime.
Six required file-list helpers supply text binding, selection, focus, state clearing, and parent refresh.
The full ledger is `.local/menus/layout-selection-group-v1/native-proof.json`.

Construction retains the captured cursor and child record across factory callbacks, ordered bindings, and partial child publication.
It captures the first record byte before clearing the two later child fields, including when that record aliases those fields.
Events read the actual sender after readiness and capture the value before text lookup and callbacks.
Later calls read current parents, child pointers, and tables.
Twelve exact ABI bodies retain native partial EAX returns, caller words, tail calls, and the 20-byte focus packet.
That packet retains its unwritten middle word. Its child receiver remains captured across parent callbacks and pointer conversion.
Deletion reads the actual caller flag byte after group disposal.
The one-byte empty entry uses an explicit opcode because MSVC otherwise emits a three-byte RET 0.

One complete read-only table owns 128 bytes at `006FA9F0`.
All 32 slots bind genuine canonical providers.
The preceding observer owner, excluded zero word, and following independent bitmap-resource owner establish its boundaries.
The full original text operand scan finds only the constructor reference. Padding receives no owner credit.

Private Debug and Release fixtures pass 33 new groups and 49 prior radio-group groups with 24 actual provider objects.
They compose actual group initialization, event binding, button state, text lookup, disposal, and pointer conversion providers.
Cases cover failed and changed child creation, public arguments, changed senders, captured values, fresh parents, and late deletion flags.
Native and emitted audits pass for all spans, 12 exact ABI bodies, the full table, and return cleanup.
The initial owner scan checks 2,107 normal Debug objects and finds no conflicting owner.
Normal Debug and Release fixtures pass all 82 groups with 24 actual provider objects.
Both archive audits verify 25 actual members, all 32 table targets, and 12 exact ABI bodies.
The final owner scan checks 2,123 current normal Debug objects and finds only the intended table.
The record factory, allocator, manager singleton, external child resources, and callbacks retain explicit fixture boundaries.
Unentered canonical targets fail immediately. Original components never run.
Extra private frames, complete component linkage, and full-game behavior remain unproved.

## Bitmap and text sprite table closure

Two source files recover 11 complete Main bodies: 430 bytes and 155 instructions.
They close disposal `0060A7E0`, drawing `0060A810`, position `0060D050`, readiness, ordering, visibility, and deletion.
The full ledger is `.local/menus/layout-composite-sprite-table-v1/native-proof.json`.
These providers complete the existing kind-2 bitmap and layered-text control chain.

Calls retain the captured outer receiver and arguments while reading current embedded tables after callbacks.
Position forwarding captures the text table, pushes Y, then reads the current X offset.
Seven exact ABI bodies retain native tails, pending words, and full or partial EAX returns.
Readiness consumes AL and returns zero or one. Deletion reads the caller flag byte after actual layered and view disposal.

One complete read-only table owns 104 bytes at `006F9C28`.
All 26 slots bind genuine canonical providers.
The preceding radio owner, following tiled constructor, and independently owned tiled table establish both boundaries.
The full original text operand scan finds only its constructor and destructor references. No padding receives owner credit.

Private Debug and Release checks pass 90 groups.
The main fixture composes 23 actual objects and passes 53 prior kind-2 groups plus 36 new groups.
A separate stack-alias probe reuses two actual objects and checks the pending Y word against the current X offset.
Its bounds callback is controlled; the main fixture composes the actual bounds provider.
Native and emitted audits pass for all spans, seven exact bodies, and 26 table relocations.
Normal Debug and Release fixtures pass all 90 groups against current shared objects.
Archive audits verify 23 actual members, seven exact bodies, and all 26 canonical table targets per configuration.
The final owner scan checks 2,094 normal Debug objects and finds only the intended 104-byte owner.
Original components never run. The bitmap table remains a genuine external view, and native empty backend limits remain unchanged.
Complete application linkage, private C++ frames, and full-game behavior remain unproved.

## Radio and group controls

Four source files recover 18 complete Main bodies: 1,150 bytes and 395 instructions.
They close kind-18 construction `0060A520`, radio events, selection, child binding, group bounds, and three deleting providers.
The full address ledger is `.local/menus/layout-radio-group-v1/native-proof.json`.

Construction retains the original cursor, mutable public depth word, signed depth checks, and child publication order.
Events retain the captured count, current sender word, current child array, and current parent table.
Registration retains the incoming raw return, public allocation output, captured binding pointer, and ordered overlapping field writes.
Bounds retain signed comparisons, AL-only readiness, current child tables, four captured first-rectangle words, and fallback behavior.
Deletion reads the caller flag after disposal. Nine exact ABI bodies retain partial returns and pending argument words.

Three complete read-only tables own 376 bytes at `006F9AA8`, `006F9B28`, and `006F9BA8`.
Their 94 target cells bind genuine canonical providers. Following constructors and excluded trailing zeros establish their boundaries.
Two loader-zero owners add the 16-byte bounds rectangle at `00F727FC` and guard byte at `00F7280C`.
All original text references, four explicit coordinate accesses, the preceding owner, and the following independent byte bound these owners.

Private Debug and Release fixtures pass 49 groups with 18 actual provider objects.
Native and emitted audits pass for complete spans, nine exact ABI bodies, and all 94 table relocations.
Normal Debug and Release fixtures and audits pass against current archive members.
The owner scan checks 2,063 normal Debug objects and finds only the five intended owners.
The fixture controls allocation, child creation, exit registration, manager services, and external callbacks.
The normal audit also checks the existing factory's actual constructor binding and unique archive providers.
Original components never run. Full application linkage and full-game behavior remain unproved.

## Scaled bitmap observer control

Five source files recover 17 complete Main bodies: 1,477 bytes and 510 instructions.
They close kind-21 factory constructor `0061ACA0`, observer replacement `0061AEE0`, event dispatcher `0061AF40`, activation, and lifetime.
Five direct wrappers supply allocation registration and current-view routing.
The complete ledger is `.local/menus/layout-bitmap-observer-v1/native-proof.json`.

Event processing retains the captured event, mutable coordinate pair, and actual public flag word.
Each callback reads the current observer and table. Later flag checks use the current public word.
Observer replacement reads its public argument after detach callbacks. Deletion reads the caller flag byte after disposal.
Construction retains the public cursor word as the file-open and allocator output, pending color, captured bitmap, and wrapping scale products.

Existing allocation registration `0060F540` now returns its native node pointer or null on every path.
This 91-byte provider correction adds no body credit.
Two complete read-only tables add 220 bytes at `006FA910` and `006FA978`.
Following constructors establish their boundaries; the trailing zero at `006FA9EC` is excluded.

Private Debug and Release fixtures pass 73 groups with 18 actual provider objects.
Native and emitted audits pass for complete spans, public arguments, all 55 table relocations, and 12 exact ABI bodies.
Normal Debug and Release fixtures and audits also pass against current archive members.
The audit checks the existing factory's actual constructor binding and all 55 unique table providers.
The owner scan checks 2,040 normal Debug objects and finds only the two intended owners.
File and memory services, the manager getter, and external observers retain explicit fixture boundaries.
The actual surface loader returns zero. Sprite drawing contains only RET 8; no working surface backend is supplied.
The constructor's later allocation path remains in source and emitted code, but these native services cannot reach it.
Original components never run. Full application linkage, private stack frames, and full-game behavior remain unproved.

## Kind-3 tiled text button factory and drawing

Five source files recover 19 complete Main bodies: 2,732 bytes and 917 instructions.
They close factory `0060C6E0`, surface loading `0060C930`, state changes `0060CD60`, and both control and sprite lifetimes.
The chain includes sprite construction `0060AA60`, text changes `0060A9B0`, drawing `0060AB30`, and scaled blit `0061A920`.
The complete address ledger is `.local/menus/layout_tiled_button-v1/native-proof.json`.

The native surface allocator returns zero without writing its output. Three related native services contain one RET each.
The loader still reports success for a nonempty first bitmap name and retains the first resource when surface allocation fails.
Static analysis shows a null-bitmap construction path if sprite allocation succeeds without a callback changing the first surface.
The source preserves these original limits and all caller paths. It supplies no replacement surface backend.

The source retains caller-word rewrites, overlapping path and translation buffers, fresh saved-button reads, and selected-state captures.
State invalidation receives the current full mode in EAX and current table in EDX.
Drawing retains pending packets and exact x87 operations with existing conversion and color providers.
The tiler retains the native caller-word dimension stores and its unchanged X value across rows.
Deletion reads the public flag after disposal callbacks.

Two complete read-only tables add 240 bytes: 34 pointers at `006F9F20` and 26 pointers at `006F9C90`.
Following constructors prove their boundaries. All sixty targets have unique canonical providers in both normal archives.
The owner scan checks 2,011 normal Debug objects and finds only these two owners.
Suffix storage remains genuine native views.

Private and normal Debug and Release fixtures pass 51 new groups plus the prior 53-group composite regression.
The fixture links 27 actual provider objects. System import checks precede execution.
Audits pass for complete spans, public arguments, return cleanup, eight exact ABI bodies, table relocations, and exact current archive members.
Explicit C3 emission preserves four tiny native return spans where MSVC otherwise emits RET 0.
Receipts are `shared-result.json`, `fixture-result.json`, and `owner-overlap-audit.json` in the same packet.
Lower memory, resource, translation, dimension, font-draw, and manager services retain controlled fixture boundaries.
No original component runs. Complete application linkage and full-game behavior remain unproved.

## Composite bitmap button construction and state

Four source files recover 14 complete Main bodies: 2,356 native bytes and 791 instructions.
The chain includes factory `0060BFD0`, builder `0060C190`, disposal `0060C3B0`, and state changes `0060C4E0`.
It includes sprite construction `0060A760`, bitmap replacement `0060A840`, and bounds merging `0060A920`.
Seven complete wrappers and accessors close the remaining direct calls and table targets.
The full address ledger is `.local/menus/layout-composite-button/native-proof.json`.

The factory and builder retain actual caller words through resource and parser callbacks.
State changes retain captured receivers and flags, then read the current public mode and invalidation target.
Bounds merging retains the bitmap rectangle across the text callback, then reads the current text rectangle.
Disposal reads ownership after font releases. Deletion reads the caller flag after disposal.
Four narrow assembly leaves preserve native pending arguments, partial returns, and tail calls.

The new read-only table owns exactly `006F9E90..006F9F1B`: 35 pointers and 140 bytes.
All targets have actual canonical providers. The trailing zero at `006F9F1C` is excluded.
The next table and its constructor prove the upper boundary.
The overlap scan checks 1,989 normal Debug objects and finds no conflicting address-named data owner.
The later bitmap and text sprite table closure supplies the complete owner at `006F9C28`.

Private and normal Debug and Release fixtures pass 53 groups with 19 actual provider objects.
Import checks precede reconstructed fixture execution.
Static checks pass for complete native spans, stack cleanup, public arguments, four exact ABI leaves, and all table relocations.
Both archives contain the exact current objects and unique providers.
Receipts are `shared-result.json`, `fixture-result.json`, and `owner-overlap-audit.json` in `.local/menus/layout-composite-button`.
Memory, resource loading, parsing, and unowned virtual tables retain explicit fixture boundaries.
Original components never run. Full application linkage and full-game behavior remain unproved.

## Resource manager cleanup

Two source files add five complete Main bodies, with 614 native bytes.
They supply the resource-manager cleanup used by session window failure paths and shutdown.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `00612AD0..00612AD4` | Forward to singleton cleanup | 5 |
| `00611DF0..00611E16` | Dispose and free the captured manager | 39 |
| `00611E50..00611F4B` | Dispose the manager's resources and trees | 252 |
| `00613370..0061340E` | Clear pointer-tree nodes | 159 |
| `00613410..006134AE` | Clear name-tree nodes | 159 |

The manager sweep uses signed positive counts and captures each resource before node removal and free callbacks.
It reads the current count after resource destruction.
After the sweep, it clears the remaining name tree before the pointer tree.
The singleton retains its captured manager through destruction and free, then clears the current global.

Recursive cleanup visits the left child, reads the current right child, then clears the left field before right recursion.
Each path retains separate allocator guards and checks the guard again after name free.
Node free precedes the current count read and modular decrement.
Existing state owners and providers supply the dependencies. No new storage owner or substitute provider is added.

Evidence remains in `.local/core/resource-manager-cleanup-v1`.
Native checks cover complete spans, direct calls, local branches, and the forwarding jump.
Focused Debug and Release fixtures use the actual five implementations and existing tree removal, successor, rotation, and allocator code.
Cases cover null nodes, negative counts, changed children and counts, guard changes, release order, and captured singleton identity.
An independent review against all five native listings found no issue.

Both normal-object configurations also pass.
Archive checks find unique current bodies, exact current members, six existing cleanup providers, and three existing state owners.

Memory free, exit registration, and native state use explicit fixtures.
Existing provider bodies retain their own fidelity limits.
Original components never run. Complete links, private stack aliases, native fault registers, and full-game compatibility remain unproved.

## Diagnostic text provider boundaries

The diagnostic text path now has concrete conditional bindings for two nested callbacks.
Original table cell `006FA530` points to invalidation target `006150B0`.
Cell `006FA5B8` points to auto-size target `00615520`.
Those bindings depend on each fresh receiver-table read. They do not establish immutable tables or complete callback behavior.

The private review is `.local/menus/diagnostic-text-provider-assessment-v1/ASSESSMENT.md`.
Its SHA-256 is `3f3432d48d565914bc142e9195eae5a9bef7000ae532ab2702fe32e8d032dba5`.
The review also matches the retained widening bytes and actual call at `00615425`.
Canonical widening source still lacks a current emitted-body comparison for partial-register, memory-order, alias, and fault requirements.
The next substantive callback boundary is auto-size `00615520`, including font measurement and its current sizing slots.

The separate auto-size review now matches its 175 original bytes and all 85 retained instructions.
It identifies current slot 24h through cell `006FA54C` as resize `00615140`, and slot 1Ch through `006FA544` as movement `006150D0`.
The measurement packet retains upper EAX bits after SETZ AL, rather than a normalized Boolean DWORD.
The body also retains wrapping height arithmetic, a fresh mode read after resize, and three distinct movement-call packets.
Resize now has a bounded current-object comparison. Its nested invalidation calls remain a separate composition boundary.
No compiler run, source variant, implementation count, or component qualification changes.

### Current resize bytes and remaining callbacks

Both current `resize_view_resource_00615140` bodies match all 97 native bytes, without relocations inside the selected intervals.
Root and independent review bind each current object to its unique member in the accepted baseline archive.
The private note is `.local/menus/resize-00615140-callback-boundary-v1/BOUNDARY.md`.
Its SHA-256 is `4b7834784106bd1ab94a0ebc8aaa2fc6c1d797bbd173acb7a384de5fb6ebfaa4`.

The first invalidation callback precedes signed clamping and fresh coordinate reads.
The second table-pointer read precedes the bottom-coordinate store, while its later CALL still samples the actual slot target.
Those two callback packets retain different registers and flag sources.
The registry getter `00610890` and invalidation chain still need transitive provider and state-lifetime evidence.
The current resize source uses naked assembly. Its byte match does not establish an assembly-free implementation or complete menu compatibility.
No source count or component qualification changes.

### Registry getter provider gap

The current registry getter changes the native entry stack in both configurations before its first global read.
Debug introduces a frame and scratch area. Release introduces a frame and inlines the initializer.
The small primary and rectangle invalidation wrappers match native bytes outside their genuine call relocations.
Their byte matches do not qualify the substituted getter or its owned globals.

The assessment is `.local/menus/registry-getter-provider-assessment-v1/ASSESSMENT.md`.
Its SHA-256 is `dff392694408a031e8b5d5b5fd913d989351ec1a7803589611d0394637e889e5`.
The next bounded native contract covers the 61-byte getter, 157-byte initializer, and actual invalidation packets.
No compiler, source variant, runtime execution, inventory change, or complete menu qualification follows.

### Native registry allocation and publication

Four fixed windows now cover the complete getter, initializer, and two invalidation wrappers: 239 bytes and 87 instructions.
The first allocator packet precedes eight remaining registry stores. The second packet precedes three descriptor stores.
Those stores can affect pending argument and saved words through aliases.
After providers return, actual registers govern descriptor comparison, global publication, and the returned receiver.
Source-level null checks and cached pointers do not establish those physical states.

The receipt is `.local/menus/registry-getter-native-v1/llvm-01/result.json`.
Its SHA-256 is `69a3f4dfaa476fc0f5b6d28a61ba78e228f64a3ea13c6cd3d2ea79e46f47e026`.
Root and independent review match 27 unchanged inputs, eighteen outputs, six direct calls, and six closed branches.
The adjacent native contract retains distinct publication and epilogue paths.
Allocator behavior and registry ownership remain unresolved. No source variant, inventory credit, or drop-in menu qualification follows.

### Genuine registry allocator binding

Original thunk `005CFCE4` jumps through Main IAT cell `006E96E4`.
Its named import binds RTS `_memAlloc` at `1000C530`, export ordinal 151, under normal import resolution.
The allocator reads mutable predicate and dispatcher slots. Initial default targets do not prove their values at the menu calls.
Its direct route also depends on deeper heap providers or the Windows allocator.
The observed binding does not prove arbitrary saved-word preservation or a menu-reachable alias failure.

The note is `.local/menus/registry-allocator-binding-v1/PROVIDER.md`.
Its SHA-256 is `c09b22749c477b218b0bdea703aad5c32c978d9d41f943fc4ad3ff9c2b105289`.
The read-only review matches the original import/export binding and fifteen retained native RTS spans.
Callback publication and backend effects remain actual provider boundaries. No source variant or complete menu qualification follows.

### Current heap coordinator mismatch

The retained heap coordinator `1000B5E0` has 291 checked bytes and 94 instructions.
It clears and reuses its public size word at entry ESP+8 for helper outputs.
Its partially written mode DWORD and actual saved-word continuations remain separate requirements.

Both current objects instead begin with an EBP frame and pass private address entry ESP-12 to the genuine large allocator.
Native passes its public word at entry ESP+8.
Debug also fills a private scratch area before its public size read.
These measured entry and argument-address differences do not depend on an invented menu-reachable alias witness.

The report is `.local/menus/registry-allocator-backend-current-comparison-v1/REPORT.md`.
Its SHA-256 is `3521164da92a47350d75268280b89847fece95b35e2a80d33b33193394ffa254`.
The adjacent inspection receipt has SHA-256 `edac19f0191313f8a35d422b31e67720e4ed3df96d23e4a50f8b7fdf83012ef6`.
Root checks all nineteen current input identities and complete physical bytes for eight objects.
The genuine helper relocations and archive bindings do not close complete allocator or menu equivalence.
No decoder, compiler, source change, or implementation credit follows.

### Heap public-word source requirement

The next source hypothesis reuses the actual public size word for both large-allocation and region outputs.
It does not introduce another private pointer or storage owner.
The native mode packet remains unresolved: one byte changes before the caller pushes the complete DWORD with its other bytes intact.
A zero-extended mode value does not preserve that packet.

The genuine region consumer `1000B2B0..1000B3EE` has 318 checked bytes and 118 retained rows.
It reads the mode byte after allocation failure and again after the size-class call and optional REP STOSD.
Those byte reads do not waive the caller's full-DWORD packet requirement.
The retained REP has no CLD. Its actual direction-dependent writes remain part of the boundary.

The proposal is `.local/menus/registry-allocator-backend-source-hypothesis-v1/PROPOSAL.md`.
Its SHA-256 is `90665243065f14f948d5d5b8caa1a01a30ce920aed55081fecd781e408169667`.
Root separately matches all 318 bytes and 118 rows against the current original image.
No complete candidate, compiler trial, implementation credit, or menu qualification follows.

### Native block-helper continuations

Three allocator helpers now have 191 checked bytes and 76 retained rows.
The complete size-class leaf `1000B3F0` leaves EDX unchanged, so the caller's aligned request survives that actual call.
This fact does not rely on a calling-convention assumption.

Block helper `1000BE80` reads size before its first save and calls split provider `1000B930`.
Its tag operation changes only AL before the full tag store. Its final flags come from the count INC.
First-block helper `1000BE10` reloads its output address after the nested allocation and stores actual ESI.
It then derives its return from actual ESI, not a constant success value.
The current source's literal one still needs the missing provider-preservation evidence.

The report is `.local/menus/registry-block-provider-boundary-v1/REPORT.md`.
Its SHA-256 is `c7b71027056a1fc76940f53ec6c486209d44a3b2a27f79ee416488886a0e1aff`.
Root separately matches all three byte intervals and retained rows against the original image.
The later split-provider contract closes that immediate native boundary without source credit.

### Native split-provider saved words

Split provider `1000B930..1000BA9C` contains 364 checked bytes and 137 retained instructions.
Both calls reach the complete size-class leaf `1000B3F0`, which preserves actual EDX.
The body reloads its saved receiver after bucket stores and reads tags again after footer stores.
Its byte operations retain the untouched EAX bytes. Its return pops actual saved words before RET 8.

The contract is `.local/menus/registry-split-provider-native-v1/NATIVE-CONTRACT.md`.
Its SHA-256 is `db14e5d4956c0b02623a483bab14331259a24af5f92f49e1bfdbf902c6d55dab`.
Root separately matches every original byte and all 137 retained rows.
These concrete stores replace an unknown-provider concern, but they do not prove saved-word exclusions for every alias.
The coordinator's partially written mode DWORD remains unresolved. No source trial or complete allocator qualification follows.

### Native free-block search and concrete output word

Search `1000B560..1000B5D2` contains 114 checked bytes and 51 retained instructions.
Its eight conditional branches remain inside the body. Its sole CALL reaches the complete native size-class leaf.
The helper reads the flags byte before argument cleanup and reads the output address only after a sufficient candidate.
Class minus one selects receiver offset `15h`, without a provider index guard.

The retained 36-byte coordinator packet passes its actual public word at entry ESP plus eight as the search output.
That word lies forty bytes above search entry ESP, separate from its four saved words and helper packet.
This concrete native call therefore excludes an output-store overlap with those saves, without an assumed calling-convention rule.
The coordinator reloads that published receiver before the block-allocation call.

The assessment is `.local/menus/registry-free-search-native-v1/ASSESSMENT.md`.
Its SHA-256 is `8ebf3fdfee89b837c4a61f9cfd092274cdc30fd80a28406e3aa34756276b9687`.
Root separately matches both original intervals and retained rows, then reads the caller's saves and argument pushes.
The initial caller inspection ended inside a jump. The separate corrected read records that error without changing an old phase.
Readable-source emission, the split receiver reload, and the new-region partial mode word remain unresolved.
No source variant, compiler run, function credit, or complete allocator qualification follows.

### New-region mode word and direct consumers

The retained provider `1000B2B0`, caller interval `1000B64A..1000B6BF`, and helper `1000CB00` contain 449 checked bytes and 164 instructions.
The caller reads a full partially written mode DWORD and pushes it into the actual provider packet.
The complete region provider directly reads only its low byte, separately on failure and late success routes.
That local width fact does not remove the earlier DWORD read, its residual bytes, or its fault boundary.

The provider's remaining bucket clear uses REP STOSD through ES with the actual direction flag.
Its late byte and output reads follow the clear. The current forward C++ loop does not establish those effects.
The original helper import identifies `KERNEL32.dll!GlobalAlloc`, name hint 385, not the initial diagnostic's guessed hint 389.

The contract is `.local/menus/registry-region-mode-consumer-v1/CONTRACT.md`.
Its SHA-256 is `a1cd2eca73a412e1c29f243cfa9360f7b718eb7f9bd461370c74937550f8e3e1`.
The adjacent independent review agrees, with SHA-256 `a1b9ddf2fa3a1565013343f25b8e271c895f4ed15f10a5202aa42a25acea5b21`.
No safe truncation, source implementation, compiler trial, or function credit follows.

### Shared RTS free export and dispatch words

The free export reached by DirectX and menu paths has two native fragments, totaling 124 bytes and 33 instructions.
The six bytes between those fragments remain outside this body claim.
Three live predicate slots select direct release, dispatch, or the unavailable route before any local public-word read.
The unavailable route samples the missing-provider DWORD before its optional store of one.

The dispatch route builds seven actual stack words and passes both its captured pointer and the original public-word address.
Its dispatcher enters 44 bytes below export entry ESP. The continuation adds forty before its actual RET.
Initial callback-slot values do not prove permanent runtime targets or preserved saved words.

The contract is `.local/graphics/rts-free-boundary-native-v1/CONTRACT.md`.
Its SHA-256 is `3694a31571630675e68baf2808be23823a6288240bc74b79f22e7590865dc11a`.
The adjacent independent review agrees, with SHA-256 `006372d88b699cb641d58d9f5a9ddf2e4b6736873475c8fa0ec344fb4a87eae4`.
No source implementation, dynamic-provider closure, or component replacement follows.

### First readable size-class proposal

The next private source selects the complete thirty-byte size-class leaf `1000B3F0..1000B40E`.
It uses an unsigned shift loop, a signed index starting at minus one, and the native cap.
Its header includes the genuine shared declaration instead of another State transport.
The proposal retains unchanged EDX, ECX zero, the initial public-read fault state, and path-specific return flags as unproved compiler requirements.

The proposal is `.local/menus/size-class-1000b3f0-readable-v1/PROPOSAL.md`.
Its SHA-256 is `f9313be1cd3218e5e956e1c648488be0d4ace1da238268cb9ed9439cb9fc548e`.
Root reads the complete source, header, native obligations, and shared-caller effects.
Eventual adoption must replace the existing public definition and remove its unused helper, not add a duplicate provider.
The proposal alone grants no canonical edit or implementation credit.

### First size-class compiler trial

Both first fixed compiler runs succeed, but each emits 33 bytes instead of thirty.
The emitted loop uses EAX for the remainder and ECX for the index, then caps the result through CMOVL.
Native code returns ECX zero. The emitted body retains the uncapped index in ECX.
Its zero-remainder route also returns comparison flags instead of native shift flags.
The ordinary numeric result agrees, but those native boundary requirements fail.

The compiler receipt is `.local/menus/size-class-1000b3f0-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `8aabbaf31c55b7b49ea6a760aba9936176aa5f5a6455c919145eeae078ef6194`.
The complete inspection is `.local/menus/size-class-1000b3f0-compile-v1/inspection-01.json`.
Its SHA-256 is `09681ef74f6bf34e53af447dbf731bc5a0d709ec5e31c49cd1ea3af40b7d8777`.
Root checks all 323 current inspection records and both complete physical objects.
Debug contains 17,174 bytes, and Release contains 1,753 bytes. Each object retains nine physical regions and thirteen symbol slots.
The genuine shared header adds six existing alternate-name directives. Neither object adds a code relocation or undefined dependency.
The adjacent independent `FIRST-RESULT-REVIEW.md` agrees and distinguishes matching facts from the failed ECX and zero-route flag requirements.
Its SHA-256 is `9476fa3e99497542e6a184f57d58e45e6f0c1e8fd69ac6dbc2f4fbd98acaa5ed`.
No source variant, normal adoption, runtime execution, or implementation credit follows.

## Record multiline native contracts and source limits

The complete constructor at `005FF710..005FF7BC` has 173 bytes and 57 instructions.
Its first fixed C++ pair compiles, but the complete objects fail the native comparison.
Debug contains a 291-byte primary body and five eleven-byte helpers. Release contains a 161-byte primary body and the same helpers.
The emitted prologues add saved-register writes before the cursor read and clear EDX before the base call.
Both public-depth stores still address S+4 under ordinary cleanup. That match is not a rejection reason.
The full rejection receipt is `.local/menus/record-multiline-constructor-005ff710-compile-v1/inspection-01.json`.
Its SHA-256 is `a88739a62d444d75d08d5d74b30ef8dc88334eb31c2b821cac6dc724d82b32c7`.
All 103 input identities match, with 196 structural controls per configuration. Independent review agrees.

The child-registration contract at `005FF850..005FF876` retains 39 bytes, fifteen rows, both direct calls, and 51 structural controls.
Its receipt SHA-256 is `eaf31fa68cf1273429b549ffe5a9a4469322f5c0083025d589b39b4effacec1b`.
The first private source remains uncompiled: its explicit zero EDX arguments do not establish the native call boundaries.
The pending argument push precedes the native association store. Its alias and fault effects remain required.

The child-binding contract at `005FF880..005FF8BB` retains sixty bytes, 25 rows, three calls, three branches, and 76 structural controls.
Its receipt SHA-256 is `1b61ced32c169492587f2b6022bfb992c82c27a18caaa1815d8be6d41986aa31`.
Success replaces only AL after the first POP. Upper EAX and flags retain their route-specific sources.
Provider `005FF4F0..005FF526` now has a complete native contract, but no source implementation.
Its 55 bytes contain sixteen instructions, three branches, two RET 4 instructions, and no calls.
The late public-word read follows the selected record and mode reads. EDX retains its path-specific value.
The positive route preserves the mode TEST flags. The negative route uses wrapped NEG and its arithmetic flags.
The destination store can change the actual return word before RET reads it.
The receipt is `.local/menus/record-multiline-child-value-005ff4f0-frontier-v1/audit-01.json`.
Its SHA-256 is `62181828e763898c360fe424d77b4e740c7fd528b71faec03c2dc5f0b20a8885`.
Root checked all 45 input identities, sixteen original instruction rows, three caller witnesses, and 72 changed-input controls.
The 768 finite scalar cases check formulas, not x86 execution, memory faults, or source equivalence.
The first readable hypothesis compiles in both configurations, but each emitted body replaces the native register loads with memory comparisons.
Those comparisons lose the required EDX sample and change EAX at later argument-read faults.
The late S+4 read, frame-free body, and negative NEG still match. The hypothesis remains rejected and unadopted.
Its compiler receipt SHA-256 is `2901b37800c4d4507a2a11d39ff2b0b53bf9fe0ce357a881674696f87a0edd68`.
The complete-object rejection receipt SHA-256 is `1d01b3fc8f411b1bd323d4eede57d6600b01db2b77e0f90f1717f6d29b4d7e5c`.
It retains 94 input records, both complete objects, fourteen actual instruction rows, and 77 changed-input controls per configuration.
Both provider audits retain 21 unchanged input identities and pass independent review.
Their receipts remain under the matching private `record-multiline-child-*` directories.
No compiler retry, canonical adoption, provider-composition proof, runtime execution, or recovered-function credit follows.

## Value-text capture

The next missing value-text provider at `005FF7E0..005FF84F` now has a complete 112-byte instruction capture.
Its 34 rows retain four conditional branches, the genuine formatter call, and the late indirect text call.
The capture receipt SHA-256 is `d6a3092175cea874516a988a96cc27de5b082e47cd77766478fa2cc11df19fd5`.
The full native contract now retains 34 unchanged input records and 151 changed-input controls.
Its receipt SHA-256 is `b5e82734fdf0c68412a668942924535a5e2f545e75c6ecb8ca19b9af0c397df6`.
Root and independent review agree with the ordered clamp accesses and actual post-provider stack state.
The callback receives a freshly computed buffer address. Its cleanup and register effects remain unqualified.
The source implementation remains pending. No recovered-function credit follows from this native contract.

The observed kind-five construction path supplies byte-text callback `00615400` through slot `6C`.
That callback uses widening provider `005FAA60`, then reads its current table for the wide-text callback at slot `68`.
The table bindings remain conditional on the actual receiver and later memory contents.

The new widening capture contains 38 bytes and fourteen instructions, with no subcall or private frame.
It samples both pointer arguments before its first output store. Each WORD store precedes the next fresh source-byte read.
It preserves upper EAX bits and clears only the path-specific low bits. The terminal TEST supplies the final arithmetic flags.
ESI remains unchanged within widening. Its plain RET leaves public argument cleanup to the caller.
Output aliases can still change receiver tables, saved words, and the actual return word.

The capture is `.local/menus/font-byte-widen-005faa60-frontier-v1/llvm-01/result.json`.
Its SHA-256 is `2cd5774f7a6314cd8ad031f318b2a82d54f8b47c20c068b5e044e9dffd7c0775`.
Independent review checks all 22 inputs, six outputs, and the complete original instruction rows.
The adjacent `NATIVE-CONTRACT.md` records the narrower composition result without changing earlier reports.
No source change, new compiler trial, general callback contract, or function credit follows.

## Shared memory-provider correction

The existing menu free bridge at `005CFCCC` now retains its genuine import tail.
The allocator correction preserves the raw callback registers that later destruction paths consume.
The paired proof covers the selected archive caller, not every menu caller.
Seven proposed group-destruction bodies remain unimplemented and uncounted.
The menu total remains 970 bodies. [Physics](physics.md#raw-register-transport-correction) records the evidence and remaining limits.

## Recovered function

`src/menus/menu_flag.cpp` recovers the behavior of the function at `NR2003.exe` address `0x00489120`.
The executable has image base `0x00400000`.
The function has file offset `0x00089120`.
Its five bytes are `C6 41 59 01 C3`.
The first instruction writes `1` to the byte at `ECX + 0x59`.
The second instruction returns to the caller.

The source function accepts the object address as an explicit argument.
The original function receives this address in the `ECX` register.
The caller must provide writable memory through byte offset `0x59`.
The source does not add a null check because the original function has no null check.
The purpose of this byte remains unknown.
The function name records the operation and the binary address.

The check calls the source function and compares each byte in a synthetic object.
This check proves that the source writes the selected byte and preserves the other bytes.
It does not prove compatibility with the complete game.

## Binary evidence

The SHA-256 of `NR2003.exe` is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.
LLVM `llvm-objdump` produced the instruction listing through static analysis.
No original executable ran.

The function at `0x00488B60` references these strings:

| Instruction address | String address | String |
| --- | --- | --- |
| `0x00488B65` | `0x0073BDA4` | `background` |
| `0x00488B84` | `0x0073BDB0` | `grpActiveSeries` |
| `0x00488B96` | `0x0073BDC0` | `txtActiveSeries` |

The function at `0x00488A60` calls this initializer at `0x00488A8C`.
The constructor at `0x004889F0` sets the object table pointer to `0x006F0D70`.
The table entry at `0x006F0DD8` points to the method at `0x004895F0`.
This method returns the descriptor address `0x0073BCF8`.
The descriptor stores the address of `mainmenu.win` at offset `0x00`.
It stores the address of `mainmenu.lyt` at offset `0x0C`.
The table entry at `0x006F0DA4` points to the method at `0x00488D00`.
The method at `0x00488D00` calls the recovered setter at `0x00488D55` and `0x00488D71`.
The dispatch method at `0x00489130` calls the setter at `0x004892FF`.
These methods share the object byte at offset `0x59`.
These references connect the setter to the main menu region.
They do not establish the original class name or the meaning of the byte.

The executable contains `mainmenu.win` at `0x0073BCD8` and `mainmenu.lyt` at `0x0073BCE8`.
The layout archive contains the `mainmenu.lyt` directory name at file offset `0x336`.
Archive contents remain in `NR_stock`.

## Series selection bodies

`src/menus/series_selection.cpp` recovers three main-menu method bodies.
These methods retain the original x86 `__thiscall` convention.
The object address enters through `ECX`.
The selector removes its four-byte index argument from the stack.
The static library can contain these bodies before all dependencies have source implementations.
An executable that calls these methods still needs the unresolved dependencies in the resource manager and profile routine.

| Address | Source method | Instruction evidence |
| --- | --- | --- |
| `0x00489400` | `previous_series_00489400` | Reads `[ECX + 0x55]`, rejects `-1`, calls the count getter twice, divides with signed `IDIV`, then calls `0x00489460`. |
| `0x00489430` | `next_series_00489430` | Reads `[ECX + 0x55]`, rejects `-1`, adds one, divides with signed `IDIV`, then calls `0x00489460`. |
| `0x00489460` | `select_series_00489460` | Compares `[ECX + 0x55]`, changes the profile series, updates the text and background, then stores the index. |

The previous method wraps with `(count - 1 + current) % count`.
The next method wraps with `(current + 1) % count`.
The source preserves 32-bit addition and signed division.
The original methods do not guard against a zero count.
The caller must satisfy the original division conditions.

The selector skips its profile, text, and background calls if the index already matches the object field.
It stores the index after the optional calls.
The text call uses the original table entry at offset `0x6C`.
The background call uses the original table entry at offset `0x80`.
These calls dispatch through object tables, as the original instructions do.

`MainMenu` retains the observed object fields through offset `0x59`.
The source does not infer the contents of the base object or its later fields.
The existing byte setter writes the `byte_59` field at offset `0x59`.
The complete purpose and lifecycle of this byte remain unknown.
The text wrapper stores a pointer to the target pointer at offset `0x1AE`.
Compile-time assertions check these offsets in the required 32-bit build.

| Original address | Dependency | Evidence |
| --- | --- | --- |
| `0x00611DB0` | `resource_manager_00611db0` | Returns the manager in `EAX`. The selector moves `EAX` to `ECX` before both resource calls. |
| `0x00612950` | `ResourceManager::release_00612950` | Receives the manager in `ECX` and the old resource on the stack at `0x004894C7`. |
| `0x00612160` | `ResourceManager::load_00612160` | Receives the manager in `ECX`, followed by the directory and filename on the stack at `0x00489546`. |
| `0x008C5C58` | `path_initial_byte_008c5c58` | Supplies the first byte of the cleared path buffer at `0x004894D3`. |

The path buffer contains `0x404` bytes.
The original formatting call at `0x0048952D` uses `%s\\%s` with the series root and directory.
The filename at `0x0073BDF8` is `mainback.stp`.
The source retains the original unbounded formatting operation.
The caller must provide strings that fit the path buffer.

The decompiler incorrectly described `0x00611DB0` as a function with no return value.
The instruction listing shows the manager result in `EAX` on each return path.
The source declaration uses that result and preserves the call order.
The profile change body now exists in `src/core/profile_series.cpp`.
It calls the recovered series selection body and shared state.
Its car, category, and filesystem dependencies still require source.
The resource methods now have source bodies.
No synthetic callback replaces an original dependency.
No original game executable ran.

## Resource manager bodies

The menu selector now shares `ResourceManager` from `src/menus/resource_manager.h`.
The manager contains two trees that retain the original node layout.
The first tree orders resources by their pointer values.
The second tree orders resources by their path strings.
The source keeps the original allocator and file calls as unresolved dependencies.

| Address | Source body | Evidence |
| --- | --- | --- |
| `0x00611DB0` | `resource_manager_00611db0` | Reads the singleton at `0x00F72930`, allocates `0x28` bytes on first access, and returns the initialized pointer. |
| `0x00611E20` | `ResourceManager::initialize_00611e20` | Clears two counts and two node sentinels. Each sentinel points to itself through its parent field. |
| `0x00612160` | `ResourceManager::load_00612160` | Finds cached paths, loads resources by extension, inserts both tree entries, and retains the resource. |
| `0x00612950` | `ResourceManager::release_00612950` | Finds the resource pointer, decreases its count, removes both index entries at zero, and calls table entry `0x08`. |
| `0x00612AE0` | `ResourceKey::initialize_00612ae0` | Stores the resource pointer, allocates the string plus one byte, and copies the string. |
| `0x00612B40` | `ResourceKey::dispose_00612b40` | Frees a non-null name pointer without clearing the stored pointer. |
| `0x00612C10` | `ResourceKey::less_00612c10` | Compares unsigned string bytes and returns whether the first name precedes the second name. |
| `0x00612CB0` | `ResourceTree::end_00612cb0` | Writes the sentinel address (`ECX + 4`) to the result pointer. |
| `0x00612EE0` | `ResourceTree::end_00612ee0` | Writes the sentinel address (`ECX + 4`) to the result pointer. |

The manager size is `0x28` bytes.
Each tree has a four-byte count and a `0x10`-byte sentinel.
Each allocated node has that same base and an eight-byte key.
The key holds a name pointer and a resource pointer.
The resource stores its table at offset `0`, its reference count at offset `4`, and its type at offset `8`.
Compile-time assertions check these layouts.

The load method rejects null or empty directory and filename strings.
It joins them with `/` in a 256-byte path buffer.
It calls the original character conversion routine at `0x006C6254` for each byte.
It uses the final period to select the extension.
The extension table at `0x007565CC` identifies `.stp`, `.bmp`, `.bff`, and `.wav`.
The first two extensions select type `1`. The other extensions select types `2` and `3`.

The load method first searches the path tree.
If the resource exists, the method increases its reference count and returns it.
Otherwise, the method changes the current directory through the original file calls.
It allocates `0x10` bytes for types `1` and `3`, or `0x35` bytes for type `2`.
It calls table entry `0x04` to read the file and table entry `0x00` to check the resource.
It closes the file before the resource check.

The normal load path creates the name entry before the pointer entry.
The repeated balance blocks at `0x00612565` and `0x006126DF` share one source helper.
That helper preserves the original node colors and calls the original rotation routines.
It is a source expression of those inline blocks, without a separate recovered binary function.
The source retains the original partial insertion behavior on allocation failure.

If the first file open fails, the method can load `invisibl.stp` for type `1`.
The byte at `0x00F72934` controls this path.
This path calls the original insertion routines at `0x00612EF0` and `0x00612CC0`.
It retains the original reference count and key disposal order.
The manager accessor and both resource methods passed separate MSVC Win32 compilation.
No runtime check substitutes an allocator, file service, tree operation, or resource object.

The remaining resource dependencies include these original routines and data:

| Addresses | Dependency |
| --- | --- |
| `0x005CFCE4`, `0x005CFCCC` | The `_memAlloc` and `_memFree` imports from `rts.dll`. |
| `0x005CFD08`, `0x005CFD0E`, `0x005CFD14`, `0x005CFD1A` | File close, file open, current directory, and home directory imports from `rts.dll`. |
| `0x006C6254` | The original character conversion routine. |
| `0x006C4F40` | The original exit registration routine for node allocators. |
| `0x0061B6B0`, `0x005F9FA0`, `0x005FA0C0` | Bitmap reading, BFF reading, and BFF disposal. |
| `0x006C4AC0`, `0x004ED370`, `0x00F72934` | The pure virtual error routine, the wave creator, and the missing bitmap flag. |

The original path operations do not enforce the buffer limit.
The source preserves those operations and their caller requirements.
The allocator label at `0x0073473C` contains `Node`.
The source now defines the original table entries, with declarations for the resource methods that remain incomplete.

## Native resource tree algorithms

The resource tree now has source for its rotations, constructors, insertion, and removal.
The source preserves its four-word base node and its original red (`1`) and black (`0`) colors.
The insertion source keeps the original allocator calls and copies each key string.
The pure tree algorithms require no replacement allocator or file service.

| Program | Address | Source body | Evidence |
| --- | --- | --- | --- |
| `NR2003.exe` | `0x0045B1F0` | `initialize_node_base_0045b1f0` | Clears the color and all three link pointers. |
| `NR2003.exe` | `0x0045BAD0` | `rotate_left_0045bad0` | Promotes the right child, reparents its left child, and replaces the original parent link. |
| `NR2003.exe` | `0x0045BB10` | `rotate_right_0045bb10` | Promotes the left child, reparents its right child, and replaces the original parent link. |
| `NR2003.exe` | `0x00612B50` | `ResourceKey::initialize_00612b50` | Stores the resource pointer and allocates a copy of the input name. |
| `NR2003.exe` | `0x00612BB0` | `ResourceKey::initialize_00612bb0` | Stores the resource pointer and allocates a copy of the input name. |
| `NR2003.exe` | `0x00612CC0` | `ResourceTree::insert_pointer_00612cc0` | Allocates a node, copies its key, orders by unsigned resource pointers, balances the tree, and writes the result. |
| `NR2003.exe` | `0x00612EF0` | `ResourceTree::insert_name_00612ef0` | Allocates a node, copies its key, orders by name, balances the tree, and writes the result. |
| `NR2003.exe` | `0x00613130` | `ResourceNode::initialize_00613130` | Clears the base and allocates a copy of the source key name. |
| `NR2003.exe` | `0x006131B0` | `ResourceNode::initialize_006131b0` | Clears the base and allocates a copy of the source key name. |
| `NR2003.exe` | `0x00613230` | `ResourceKey::copy_00613230` | Copies the resource pointer and allocates a copy of the source name. |
| `NR2003.exe` | `0x00613290` | `ResourceKey::copy_00613290` | Copies the resource pointer and allocates a copy of the source name. |
| `rts.dll` | `0x100024C0` | `successor_100024c0` | Returns the leftmost node in the right subtree, or the next ancestor through parent links. |
| `rts.dll` | `0x10012870` | `ResourceNodeBase::delete_fixup_10012870` | Repairs node colors and links after removal of a black node. |
| `rts.dll` | `0x10012AF0` | `ResourceNodeBase::remove_005cfe04` | Removes the node, transfers its successor if necessary, and repairs the tree with a temporary leaf. |

`NR2003.exe` calls `RBNodeBase::Remove` through the import thunk at `0x005CFE04`.
The imported export has ordinal `102` and name `?Remove@RBNodeBase@@QAEXPAV1@@Z`.
Its native source body comes from `rts.dll`, at `0x10012AF0`.
The source name records the calling executable address.
The SHA-256 of `rts.dll` is `2e75405b927c9c34f21f489d5250cef0098f0b64ba9a5d137f9eedff1127c623`.

The decompiler incorrectly described the successor at `0x100024C0` as a function with no return value.
The instruction listing returns the successor pointer in `EAX`.
The source retains that pointer and the original `ECX` argument.
The removal and repair methods retain `__thiscall` and their original node layouts.
The repair source expresses the original inline rotations through the recovered rotation functions.
Those rotations contain no allocation or file calls.

The insertion methods return the sentinel if node allocation fails.
They retain equal-key insertion on the right side.
They preserve the original behavior if the allocation for a copied name fails.
The shared balance helper expresses the repeated original inline blocks.
It has no independent binary function address.

The focused check calls the recovered rotations, successor, and removal methods.
It checks both parent sides for the rotations.
It removes all nodes from two seven-node fixtures with different removal orders.
It also calls the shared balance block after each insertion in one fixture.
After each change, it checks parent links, node order, red children, black path lengths, and the number of remaining nodes.
The Win32 check passed without calls to the original executables, allocator imports, or file imports.

Key construction and both insertion methods passed MSVC Win32 compilation.
Their allocation paths still need the original memory service and exit registration routine.
The focused check does not claim complete coverage of every valid tree or every allocation failure.

## Allocator access and resource objects

`src/menus/resource_allocator.cpp` defines the node allocator accessors and their original guard bytes.
The accessors return the original singleton storage locations in the source address map.
The source preserves the observed allocator offset of `0x18` inside each storage object.
The contents of the preceding bytes remain unknown.
The allocation method does not read its object address.

| Address | Source body | Evidence |
| --- | --- | --- |
| `0x006132F0` | `pointer_node_allocator_006132f0` | Tests bit `1` at `0x00FAE779`, registers `0x00613360` once, and returns `0x00FAE760`. |
| `0x00613320` | `name_node_allocator_00613320` | Tests bit `1` at `0x00FAE739`, registers `0x00613350` once, and returns `0x00FAE740`. |
| `0x00613350` | `cleanup_name_allocator_00613350` | Contains the single byte `C3`, which returns without any operation. |
| `0x00613360` | `cleanup_pointer_allocator_00613360` | Contains the single byte `C3`, which returns without any operation. |
| `0x0045BAA0` | `ResourceNodeAllocator::allocate_0045baa0` | Initializes a null pointer, calls `_memAlloc`, returns null on failure, and removes twelve argument bytes. |

The empty cleanup functions recover the actual return instructions.
They are not replacements for missing destructor bodies.
The guard changes before the exit registration call.
The source preserves this order even if the registration routine fails.
The original registration routine at `0x006C4F40` still needs source.
The source does not replace it with registration from another runtime.

`src/menus/resource_objects.cpp` contains the base, bitmap, and BFF constructors.
The bitmap object occupies `0x10` bytes.
The BFF object occupies `0x35` bytes and has its tree at offset `0x1C`.
The BFF bitmap pointer is at offset `0x30`, and its validity byte is at offset `0x34`.
The BFF constructor preserves the unknown bytes from offset `0x0C` through offset `0x1B`.

| Address | Source body | Evidence |
| --- | --- | --- |
| `0x00611D90` | `initialize_resource_00611d90` | Sets the base table and clears the reference count and type. |
| `0x0061B660` | `initialize_bitmap_0061b660` | Calls the base constructor, sets the bitmap table, and clears the pointer at offset `0x0C`. |
| `0x005F9F70` | `initialize_bff_005f9f70` | Calls the base constructor, initializes the tree sentinel, sets the BFF table, and clears its bitmap and validity fields. |
| `0x0061B7F0` | `valid_bitmap_0061b7f0` | Returns whether the pointer at offset `0x0C` is non-null. |
| `0x005FAB10` | `valid_bff_005fab10` | Returns the byte at offset `0x34` without a conversion. |
| `0x00612C60` | `valid_wave_00612c60` | Returns whether the pointer at offset `0x0C` is non-null. |
| `0x0061B680` | `dispose_bitmap_0061b680` | Releases the bitmap through table offset `0x04`, clears its pointer, and sets the base table. |
| `0x005FAB50` | `destroy_base_005fab50` | Sets the base table and frees the object if argument bit `1` is set. |
| `0x0061B800` | `destroy_bitmap_0061b800` | Disposes the bitmap and frees the non-null object if argument bit `1` is set. |
| `0x005FAB20` | `destroy_bff_005fab20` | Calls the original BFF disposal routine and frees the non-null object if argument bit `1` is set. |
| `0x00612C70` | `destroy_wave_00612c70` | Destroys the wave through table offset `0`, sets the base table, and frees the object if argument bit `1` is set. |
| `0x00619C90` | `read_wave_00619c90` | Rejects a null file and stores the result of `0x004ED370(file, 1.0f, 0, -1)` at offset `0x0C`. |

The free source functions retain `ECX` for the object address.
For methods with stack arguments, the source has an unused `EDX` parameter under `__fastcall`.
This parameter leaves the file or flag argument on the original stack slot.
The original methods receive the same object and stack arguments through `__thiscall`.
The source keeps their stack cleanup sizes.

`src/menus/resource_tables.cpp` defines the three observed entries in each resource table.
The source uses the original functions and their genuine unresolved declarations.
It does not introduce replacement table methods.

| Table address | Offset `0x00` | Offset `0x04` | Offset `0x08` |
| --- | --- | --- | --- |
| `0x006F8DA4` | `0x006C4AC0` | `0x006C4AC0` | `0x005FAB50` |
| `0x006FAA70` | `0x0061B7F0` | `0x0061B6B0` | `0x0061B800` |
| `0x006F8D98` | `0x005FAB10` | `0x005F9FA0` | `0x005FAB20` |
| `0x006FA01C` | `0x00612C60` | `0x00619C90` | `0x00612C70` |

Static reads of the original executable establish every table entry.
The selected Ghidra exports establish the missing method boundaries and argument locations.
The new allocator, object, and table sources passed MSVC Win32 compilation.
The resource read routines and their native dependencies remain incomplete.
No original executable or DLL ran.

## Bitmap input and BFF cleanup

This batch adds thirteen bodies in `resource_read.cpp`, `bff_tree.cpp`, and `bff_cleanup.cpp`.
The selected exports in `.local/selected` and direct executable disassembly supply the instruction evidence.

| Address | Behavior |
| --- | --- |
| `0x0061B6B0` | Reads the filename, converts its characters, chooses STP or BMP input, and binds the image. |
| `0x005F9FA0` | Parses a BFF container or removes all nodes after failure. |
| `0x005F9AD0` | Reads and checks the BFF header chunk before its native header reader. |
| `0x005F9B20` | Calls the native BFF bitmap reader. |
| `0x005F9B30` | Reads and checks the glyph chunk before its native glyph reader. |
| `0x0045B280` | Returns the next tree node. |
| `0x0045B2B0`, `0x004712E0` | Return the leftmost node through two original entry points. |
| `0x005FAB70` | Writes the BFF tree sentinel to the iterator output. |
| `0x005FABD0` | Deletes nodes recursively and decrements the count. |
| `0x005FA0C0` | Frees each node payload, releases the bitmap, then deletes the tree. |
| `0x005FACB0` | Registers allocator cleanup and returns the original allocator storage. |
| `0x005FACE0` | Returns without further work, as the original single-byte body does. |

The BFF parser table at `0x00755E2C` has three eight-byte entries.
The source retains the original identifiers and callback order.
The entries select header `0x50464844`, glyphs `0x50464744`, and bitmap `0x53544D50`.
The parser uses native runtime imports, not a replacement container reader.

The tree node spans `0x2C` bytes and contains its payload pointer at offset `0x24`.
The allocator guard occupies offset `0x2D` of storage at `0x00FAE8E0`.
The source retains both original exit-registration attempts in the recursive deletion path.
The resource reader returns a Boolean in `AL`, the low byte of `EAX`.
Its source declaration no longer claims a complete 32-bit return value.

The focused check covers tree minimum, successor, and sentinel behavior.
The cleanup and file readers have compilation and static evidence only.
The filename conversion retains the original fixed-buffer behavior without an inferred length limit.
The BFF reader retains the original unchecked chunk-header result and failure cleanup sequence.
Native image creation, binding, BFF header and glyph readers, and exit registration still need source.

## Remaining work

The initializer at `0x00488B60` returns failure if any of the three control lookups fail.
The methods at `0x00489400` and `0x00489430` select the previous and next series.
These methods call the count function at `0x0056C030` and the selection function at `0x00489460`.
Their source bodies now compile, but their profile and resource dependencies remain unresolved.
The layout archive format and the menu event identifiers also remain incomplete.

`PapyRes.dll` has no exports.
Its resource section has `562584` bytes.
Its imports contain runtime support from `KERNEL32.dll`.
This evidence supports a resource role but does not prove the purpose of every function.

## BFF header, glyph, and bitmap input

This batch adds eight original function bodies and increases the menu source count to 65.
The instruction evidence is `.local/menus/bff-input`.
The source files are `bff_input.cpp`, `bff_input_primitives.cpp`, and `bff_input.h`.

| Address | Recovered behavior |
| --- | --- |
| `0x005F9EB0` | Reads three 16-bit header values into 32-bit object fields at offsets `0x0C`, `0x10`, and `0x14`. |
| `0x005F9C50` | Reads the glyph count and records, allocates nodes, and inserts each node into the font tree. |
| `0x005F9F30` | Reads an STP image and binds it to the BFF bitmap field at offset `0x30`. |
| `0x005F9B80` | Clears two glyph floats, the pair count, and the pair pointer. |
| `0x005F9BB0` | Reads one glyph and allocates six bytes for each pair record. |
| `0x005FAC60` | Clears the node links and copies its 28-byte key and glyph value. |
| `0x005FAC90` | Compares two unsigned 16-bit glyph keys. |
| `0x005D3980` | Calls the renderer bitmap method and releases one input image reference. |

A glyph contains 26 bytes.
Its pair pointer starts at glyph offset `0x12`.
Its index starts at glyph offset `0x16`.
The tree value contains a two-byte key before the glyph.
The complete node contains 44 bytes, and its pair pointer starts at node offset `0x24`.
Compile-time assertions check these original offsets.

The glyph initializer preserves the character, three signed metrics, and index.
The glyph reader calls the native runtime file methods in their original order.
It preserves the original unchecked results for all seven scalar reads and the final pair-data read.
Only an allocation failure returns zero from this reader.
The header reader returns zero after the first failed scalar read.
It preserves each earlier header field that it already stored.

The glyph list reader preserves the original unchecked glyph-count read.
It assigns the input order to each glyph index.
It inserts equal keys through the right tree branch.
It uses the existing recovered rotation functions and shared balance code for the same insertion sequence.
After each iteration, it reads the glyph count from the object again.
For a node allocation failure, it returns the tree sentinel to the unused local iterator and continues.
The source preserves the original loss of the pair allocation on this branch.
It does not add a cleanup operation absent from the instructions.

The bitmap bind function reads the renderer pointer at `0x00F5E874`.
For a null renderer, it returns false without a reference change.
For a renderer, it calls the method at virtual table offset `0x114` with the output pointer and input image.
Then it decreases the input image reference count with 32-bit wraparound.
For a resulting signed count less than one, it calls the image destructor with flag one.
The function returns true only for renderer result one.
The source preserves the actual renderer pointer as shared state and creates no replacement renderer.

The original BFF member functions use `ECX` for the object pointer and remove their stack arguments before return.
The source uses `__fastcall` declarations with an unused `EDX` argument for functions with stack arguments.
The glyph key comparison also preserves its ignored comparator object and two stack key pointers.
The native file methods retain their original DLL import names and C calling convention.

| Instruction address | Evidence |
| --- | --- |
| `0x005F9EBE` | Reads the first header word with native `fileReadUint16`. |
| `0x005F9EDB` | Stores the first header value at object offset `0x0C`. |
| `0x005F9F15` | Stores the third header value at object offset `0x14`. |
| `0x005F9C7D` | Stores the glyph count at object offset `0x18`. |
| `0x005F9CCE` | Copies the glyph character into the node key. |
| `0x005F9CEB` | Allocates a `0x2C`-byte node through the original allocator. |
| `0x005F9D30` | Compares the new key with an existing node key. |
| `0x005F9E85` | Reads the object glyph count again before the next iteration. |
| `0x005F9C39` | Reads the allocated pair bytes without a result check. |
| `0x005FAC7D` | Copies seven 32-bit words into the node value. |
| `0x005FAC9B` | Compares both key words as unsigned values. |
| `0x005F9F53` | Calls the bitmap bind function after a successful STP read. |
| `0x005D399B` | Calls the renderer method at virtual table offset `0x114`. |
| `0x005D39A9` | Stores the decreased image reference count. |
| `0x005D39B6` | Calls the image destructor for a nonpositive count. |

The focused assertion check covers partial glyph initialization, complete node-value copies, and key comparison boundaries.
It uses synthetic memory and the three pure source bodies.
It does not call a file import, renderer method, or original game function.
The native file readers and tree input path have compilation checks and static evidence only.
The STP reader, renderer initialization, and complete font load still need recovery.

## BFF glyph lookup

`bff_lookup.cpp` adds three original bodies. The menu count is now 68.
The direct disassembly and initial Ghidra exports establish their argument and return layouts.

| Address | Behavior |
| --- | --- |
| `0x005FAB80` | Finds an exact unsigned 16-bit key and returns the iterator output address. |
| `0x005FA1A0` | Copies a glyph, with the original default-character fallback. |
| `0x005FA180` | Returns the copied glyph index. |

The glyph copy retains all 26 original bytes.
The requested character uses its low 16 bits.
The fallback character comes from object offset `0x14`.
The original sentinel helper at `0x005FAB70` also returns its iterator output address in `EAX`.
Its corrected declaration preserves this return value for the new callers.

The focused check covers all three search branches, missing keys, default-character fallback, and character truncation.
The check also covers the original empty-tree copy with padded synthetic memory.
When both keys are absent, the original copies bytes beyond the sentinel and can exceed the allocated object.
The source retains this behavior. It does not invent a replacement glyph.
No file or renderer import enters this check.

## Font metrics and text positions

`bff_metrics.cpp` adds seven original bodies. The menu count is now 75.
The initial Ghidra exports and direct executable disassembly supply the evidence.

| Address | Behavior |
| --- | --- |
| `0x005FA480` | Returns the glyph advance with the original quarter-step conversion. |
| `0x005FA4C0` | Sign-extends a byte character before the glyph lookup. |
| `0x005FA4D0` | Measures a word string, including kerning, length limits, and optional bitmap extent. |
| `0x005FA620` | Finds the nearest text position with the original x87 comparisons. |
| `0x005FA760` | Widens a byte string and finds its text position. |
| `0x005FA7B0` | Widens a byte string and measures it. |
| `0x005FAA60` | Converts each unsigned byte to one 16-bit character. |

The floating-point bodies retain the original x87 stack operations, intermediate stores, and comparison branches.
They call the recovered conversion at `0x006C5018`, not a replacement rounding function.
The original multiplier at `0x006E9804` contains float `4.0`.
The conversion truncates this product before the signed division and remainder adjustment.
It is not equivalent to a general ceiling operation.
The byte wrappers retain the original 4096-word stack buffer without an inferred input limit.

The focused check uses the actual glyph lookup and x87 conversion bodies.
It covers duplicate kerning matches, null text, limits, byte widening, signed characters, position boundaries, negative advances, and NaN.
The optional bitmap virtual call has static evidence only. The check does not replace the bitmap object.
The font draw methods have static source recovery below.

## View-manager primitives

`view_primitives.cpp` adds six original bodies. The menu count is now 81.
Direct executable disassembly confirms the packed 58-byte layout and each return convention.

| Address | Behavior |
| --- | --- |
| `0x0060EC90` | Initializes every field and returns the object address. |
| `0x0060EED0` | Returns the ready byte without Boolean normalization. |
| `0x0060EEE0` | Sets the dirty byte to one. |
| `0x0060EEF0` | Does nothing and removes one stack argument. |
| `0x0060EF00` | Returns the first 32-bit field. |
| `0x0060EF10` | Returns the global byte at `0x00F72884`. |

The empty method is an original `ret 4` instruction, not an invented implementation.
The focused check compares all initialized bytes and adjacent guard bytes.
It also covers full-width returns, non-Boolean byte values, dirty marking, and the unchanged no-op object.
No allocator or renderer replacement enters this check.

## View selection and resource rotation

`view_selection.cpp` adds three original bodies. The menu count is now 84.
Direct disassembly supplies the function boundaries, stack arguments, list writes, and virtual-call slots.

| Address | Behavior |
| --- | --- |
| `0x0060F730` | Keeps the current resource or calls the activation method. |
| `0x0060F750` | Moves a matching resource node to the tail, then activates the head. |
| `0x0060F7F0` | Deactivates the old resource and moves the new resource to the head. |

The activation method writes the current-resource pointer before it searches the list.
It does not restore that pointer when the search fails.
The rotation method retains the original unchecked head dereference.
The fixture covers head, middle, tail, single-node, and missing-node rotation paths.
It also covers the unchanged-selection path and failed activation without a virtual call.
The fixture uses inert identity addresses, not replacement resource objects or virtual tables.

## View lifecycle and release

The lifecycle, cleanup, release, and notification files add six original bodies.
The menu count is now 90.
The initial Ghidra exports, direct disassembly, and original data bytes supply the evidence.

| Address | Behavior |
| --- | --- |
| `0x0060EBC0` | Allocates and initializes the shared 58-byte view manager. |
| `0x0060EC50` | Disposes and frees the shared manager when it exists. |
| `0x0060EB30` | Calls the manager getter twice, then releases a resource. |
| `0x0060ECE0` | Releases resource payloads, allocation payloads, and list nodes. |
| `0x0060FAB0` | Removes a resource and its allocations, then calls its release method. |
| `0x00613740` | Removes the resource identity from the view registry. |

The original selector at `0x007564D8` starts at `-1`.
The shared manager at `0x00F728A0` starts at zero.
The first field at offset four now has its observed pointer type.
The release method returns a local success byte at `0x0060FC06`.
Ghidra incorrectly describes this byte as the high byte of an unrelated register.

The destructor caches its first resource node and does not reload that node after release.
This behavior can read a freed node. The source retains the original loop.
An allocation node with a null payload ends payload cleanup before the remaining node cleanup.
The source retains that behavior and does not free unseen payloads.
The shared list helper preserves node order, cursor updates, and native memory release.
It is not an additional recovered function.

These bodies compile in the shared Win32 library.
Their allocator, virtual-call, and destructor paths did not run.
The view-registry getter at `0x00610890` and removal method at `0x00610F50` remain real unresolved dependencies.

## View registry

The registry files add five original bodies. The menu count is now 95.
These bodies resolve both dependencies from the notification method above.
The initial exports and direct disassembly supply the evidence.

| Address | Behavior |
| --- | --- |
| `0x00610890` | Allocates and initializes the shared registry on first use. |
| `0x00610B90` | Initializes its counters and creates its separate four-entry array descriptor. |
| `0x00610F50` | Removes matching entries from three lists and calls resource slot `0x5C`. |
| `0x00611050` | Searches the first list for a resource address. |
| `0x00611080` | Clears the flag at offset `0x241F`. |

The packed registry occupies `0x2428` bytes.
It contains three arrays of 768 pointers, each followed by a signed count.
The arrays start at `0x11`, `0xC15`, and `0x1819`.
Initialization leaves their contents, byte `0x241E`, and word `0x2420` untouched.
The registry and array descriptor globals start at zero in the original data tail.

Removal retains the original unchecked counts and wrapping decrements.
It shifts matching entries without clearing the last slot.
The third list uses the resource identity at unaligned offset `0x43` after the virtual call.
The focused fixture covers empty and missing removal, positive lookup, and adjacent flag bytes.
It does not replace the virtual resource method or native allocator.
The shared build and both focused checks passed.
The allocation and matching-removal paths retain static evidence only.

## Font drawing

`bff_draw.cpp` adds two original bodies. The menu count is now 97.
Direct executable disassembly supplies the complete function boundaries and instruction sequences.

| Address | Behavior |
| --- | --- |
| `0x005FA2B0` | Draws one glyph with signed integer coordinates, view scales, and a packed color. |
| `0x005FA340` | Draws a word string with glyph spacing, kerning, and shared view scales. |

Both methods retain the original x87 operations and intermediate float stores.
They call the actual view-manager getter twice and use bitmap virtual slot eight.
They reuse the color-copy body at `0x00446E70` and the existing glyph lookup methods.
The string method retains its current-glyph gate before it searches the previous glyph's kerning pairs.
It applies every matching pair and preserves the original first-character spacing branch.
No null check, fallback glyph, or replacement bitmap enters the source.

`tools/menus/check-bff-draw.ps1` compares the compiled object with the original local executable.
It checks all 443 instruction bytes, except the ten relocated call offsets.
For each relocation, it checks the original target against the recovered symbol address.
Both bodies pass this static comparison in the shared MSVC Win32 Debug build.
The renderer calls did not run. Complete rendering compatibility remains unverified.

## Font vertical metrics

`bff_vertical.cpp` adds four original bodies. The menu count is now 101.
Direct executable disassembly supplies the function boundaries and instruction sequences.

| Address | Behavior |
| --- | --- |
| `0x005FA810` | Returns the maximum signed glyph metric at offset `0x0C` for a word string. |
| `0x005FA870` | Converts a byte string to words, then calls `0x005FA810`. |
| `0x005FA8C0` | Returns the maximum signed glyph metric at offset `0x0E` for a word string. |
| `0x005FA920` | Converts a byte string to words, then calls `0x005FA8C0`. |

Each word method initializes the maximum to `-32768`.
It calls the recovered glyph-copy method at `0x005FA1A0` for each character.
The comparison uses signed 16-bit values. The return extends the selected value to signed 32 bits.
The existing glyph lookup supplies the original fallback behavior.

For a null or empty string, `0x005FA810` returns the complete 32-bit field at font offset `0x0C`.
For a null or empty string, `0x005FA8C0` returns the complete 32-bit field at font offset `0x10`.
These defaults do not have the 16-bit range limit of the glyph metrics.
The metric names record their offsets because their typographic meaning remains unproven.

The byte methods reuse `widen_font_bytes_005faa60` with the original 4096-word stack buffer.
The conversion extends each byte with zeros and preserves the original unchecked string length.
An input with more than 4095 characters can exceed this buffer.
No renderer or substitute glyph lookup enters these fixtures.
The focused fixture covers null and empty strings, signed maxima, character order, fallback lookup, and unsigned byte conversion.
It also covers the signed minimum and font defaults outside the glyph range.

The shared MSVC Win32 build and focused checks passed.
Static object comparison covers all 190 instruction bytes in the two word methods.
It excludes the two relocated call offsets and checks their original targets against the recovered symbols.
The byte wrappers compile and pass the focused fixture. Their instruction encodings differ from the original compiler output.
No original executable or game DLL ran.

## Mono 5500 voice factory and table

The wave factory selects this variant for `0x1588`, which is 5512 samples per second.
The descriptive `5500` names do not replace this original rate.

| Original address | Bytes | Recovered body |
| --- | ---: | --- |
| `0x004F1CC0` | 73 | `initialize_wave_voice_004f1cc0` |
| `0x004F1D10` | 11 | `dispose_mono_5500_voice_004f1d10` |
| `0x004F1D20` | 123 | `clone_mono_5500_voice_004f1d20` |
| `0x004F1DA0` | 23 | `allocate_wave_voice_004f1da0` |
| `0x004F1DC0` | 18 | `free_wave_voice_004f1dc0` |
| `0x004F1DE0` | 31 | `mono_5500_voice_length_004f1de0` |
| `0x004F1E00` | 330 | `read_mono_5500_voice_004f1e00` |
| `0x004F1F50` | 191 | `skip_mono_5500_voice_004f1f50` |
| `0x004F2010` | 62 | `seek_mono_5500_voice_004f2010` |
| `0x004F2050` | 56 | `mono_5500_voice_position_004f2050` |
| `0x004F2090` | 32 | `destroy_mono_5500_voice_004f2090` |

These eleven complete bodies cover 950 original instruction bytes.
Ten bodies use readable C++ with a small x87 conversion block in the seek method.
The position method returns the unrounded x87 quotient without a float memory store.
Its machine-specific return prevents an ordinary C++ float return from changing the result.

The constructor calls the actual buffer-copy and PCM constructor bodies and consumes the incoming buffer reference.
The clone retains the original field copies, buffer-reference increment, and final table installation.
The allocator and deallocator reuse the actual pool at `0x00A57430` and ignore their size arguments.
The disposer retains the actual PCM provider cleanup, including its native provider paths.
No replacement allocator or provider supplies these bodies.

The read method expands each source byte into four signed 16-bit output samples.
Its phase increment wraps to eight bits before the mask and cursor increment.
The first segment loads the phase before the output store and writes the phase after that store.
The complete-cycle and remainder loops retain the phase locally until their final phase store.
The cursor check uses equality, not a range bound, and invalid phases remain unchecked.
The skip method retains the same phase and unsigned loop-count rules.

The length method retains 32-bit scaling wrap and the original unlimited-loop result of `-1`.
The seek method retains unsigned 64-bit input conversion, the real floating-point conversion intrinsic, and the original pointer offset of seven.
It does not reset the phase.
The position method retains the signed byte-offset and signed size division.

The read-only table at `0x006F3B08` contains thirteen exact pointers in 52 bytes.
Seven pointers target this variant, and six pointers reuse the proven shared methods.
The complete table retains the actual destructor, clone, read, skip, reset, seek, position, and query methods.
No clipped table replaces the original owner.

Ghidra exports remain in `.local/menus/mono-5500`.
The script `.local/menus/mono-5500-static.ps1` checks complete original spans, unique source bodies, compiled stack cleanup, and all thirteen table relocations.
It also checks seventeen original phase, output, and seek anchors and the genuine shared dependency bindings.
The current primary Debug objects pass these checks without a C++ instruction-identity claim.
Private optimized disassembly retains byte phase accesses, word output stores, and the alias-sensitive phase reloads.

The focused check calls the real read, skip, length, seek, position, and cursor-reset bodies with ordinary PCM data.
It covers partial reads, fourfold expansion, full loops, phase wrap, output aliases, length wrap, and the original seek offset.
It leaves the unused table field zero and supplies no substitute table or provider.
The Debug checks pass, and the Release archive compiles.
The 5500 constructor and native provider, DirectSound, and Vorbis paths remain unexecuted.

## Sound startup and bank lifetime

This batch adds ten complete bodies, for a menu total of 240.
The source retains the actual startup calls from `GameMain` and their cleanup order.

| Original address | Bytes | Behavior |
|---|---:|---|
| `0x00556D40` | 69 | Enter the home directory, initialize sound flags, and conditionally start audio and sound banks. |
| `0x00556D90` | 15 | Stop sound dispatch, release sound banks, and jump to audio cleanup. |
| `0x0057DD30` | 6 | Return the original success value of one. |
| `0x0057DD40` | 1 | Retain the original empty cleanup body. |
| `0x00557400` | 124 | Initialize both arrays of twenty sound flags and their exact overrides. |
| `0x00556A50` | 341 | Load 41 sound resources, load four tire banks, and load the engine bank. |
| `0x00556BB0` | 387 | Release the sound resources, destroy bank resources, and release the original sample buffers. |
| `0x005568F0` | 79 | Construct five banks with 32 samples each and initialize their pointer arrays. |
| `0x00556990` | 133 | Initialize the engine samples, count, and pointer array. |
| `0x005578D0` | 110 | Initialize one original `0xBD`-byte sample object. |

The five-bank constructor proves the bank count and the `0x1880`-byte record stride.
Its owner spans `0x00BF9810` through `0x00C0128F` and ends at the sound flags.
The engine constructor and bank reader at `0x004EA2D0` prove the engine record at `0x00BF7268`.
The bank reader accesses the final version field at offset `0x187C`.
The source keeps these bank records as exact byte spans without an invented object layout.

The flags share one 160-byte owner at `0x00C01290`.
This owner preserves the original producer's subtraction of `0x50` between the two arrays.
The cleanup loop proves five resource pointers at `0x00C0150C` through `0x00C0151F`.
All four zero-storage owners total 37,812 bytes and match the original virtual-zero section.
These owners represent the original initial state, not initialized or synthetic sound banks.

The four tire filenames retain their actual table at `0x0074D0DC` and their exact pointer targets.
The six string owners contain 81 original bytes.
The filename table contains 16 bytes and four pointer relocations.
The loader retains its sound-resource rollback and the original partial-cleanup behavior after a sample-load failure.
It also retains success after missing sound files and the engine count clear after a missing engine file.

The original instruction and decompiler exports remain in `.local/menus/startup`.
The script `.local/menus/startup-static.ps1` matches all 1,265 instruction bytes and all 74 relocated targets.
It also requires a relocation for each original absolute-address operand.
The data scripts match the exact zero spans, raw strings, and filename pointer targets.
The five implementation files pass standalone MSVC Win32 compilation with `/W4`.
All three scripts also pass against the current primary Debug objects in `build/nr2003_recovered.dir/Debug`.

The shared Debug builds, both focused checks, and the Release library build pass.
The expanded import check and all six SafeSEH checks also pass.

The source reuses the existing graphics-owned RTS import jumps for directory, file, and memory calls.
The vector constructor at `0x00401FC0` and the sample table at `0x006EC874` remain genuine unresolved declarations.
Audio device, resource, sample, dispatch, and bank-resource dependencies also remain unresolved.
The source supplies no substitute audio device, file reader, allocator, sample constructor, or virtual method.
Bank construction, file access, audio playback, and cleanup remain unexecuted.
No original executable or game DLL ran.

## Wave factory

`wave_factory.cpp` adds two complete original bodies.
The factory at `0x004ED370` occupies 776 bytes.
The compressed-input helper at `0x004EDD70` occupies 38 bytes.
Direct executable disassembly supplies their function boundaries, branch targets, and call signatures.

The factory reads the file through `0x004EDC80` and parses WAVE input through `0x004EDDA0`.
Its fourth argument supplies the input byte count.
Its second argument supplies the scale. Its third argument supplies a 32-bit value to the voice constructor.
The factory preserves this value as a stack argument. It does not treat this value as a pointer.

The PCM branch requires format tag one and selects these original allocation and construction methods:

| Channels | Sample rate | Sample bits | Allocation | Constructor |
| --- | --- | --- | --- | --- |
| 1 | 5512 | 8 | `0x004F1DA0` | `0x004F1CC0` |
| 1 | 11025 | 8 | `0x004F2190` | `0x004F20B0` |
| 1 | 22050 | 8 | `0x004F1A60` | `0x004F1980` |
| 1 | 22050 | 16 | `0x004F1710` | `0x004F1600` |
| 2 | 22050 | 16 | `0x004F1370` | `0x004F1260` |

If WAVE parsing fails, the factory allocates and initializes a compressed-input state.
This branch accepts one channel at 22050 samples per second.
It uses the allocation method at `0x004F10E0` and the constructor at `0x004F0FA0`.
Rejected compressed input calls `0x004F0EF0`, releases the retained block, and returns the state through `0x004F0DA0`.
Both branches preserve the original buffer reference counts and cleanup paths.

The helper at `0x004EDD70` copies the input buffer through `0x004EE190`.
It passes that four-byte buffer by value to the member method at `0x004F0DC0`.
This method receives its object in `ECX` and removes twelve bytes of stack arguments.
The helper returns success when the decoder returns zero in `AL`.

The PCM constructors also receive their object in `ECX` and remove twelve bytes of stack arguments.
Their input buffer passes by value. It is not a pointer to a temporary buffer.
The source retains the original instructions because Ghidra misidentifies several arguments and intermediate register values.
The factory still has unresolved voice constructors, Vorbis calls, and compressed voice methods.
These declarations do not supply replacement implementations.

The shared MSVC Win32 library build passed.
Static object comparison covers all 814 instruction bytes and checks all 29 relocated call targets.
Four accumulator comparison instructions retain their original byte encodings through `_emit`.
The factory paths did not run because their voice and decoder dependencies remain incomplete.

## Wave input and memory streams

The wave-input files add ten original bodies. With the factory above, the menu count is now 113.
The initial Ghidra exports and direct executable disassembly supply the evidence.

| Address | Behavior |
| --- | --- |
| `0x004EDC80` | Reads a requested byte count or the whole file into a retained block. |
| `0x004EDDA0` | Opens the memory stream, reads format and sample data, and closes the stream. |
| `0x004EDE40` | Opens the existing block through the Windows memory-stream handler. |
| `0x004EDEA0` | Finds the WAVE and format chunks and copies the 18-byte format record. |
| `0x004EDFF0` | Finds the data chunk and assigns its retained sample block. |
| `0x004EE100` | Closes a non-null stream handle and clears its address. |
| `0x004EE120` | Copies a buffer address and increments its reference count. |
| `0x004EE190` | Copies the compressed-input buffer with the same reference operation. |
| `0x004EE1B0` | Assigns a block address and increments its reference count. |
| `0x004EE1D0` | Initializes the eight-byte block header and fills its payload. |

The block header contains a 32-bit reference count and signed byte count.
The payload starts at offset eight. The buffer wrapper contains one pointer.
The reference operations retain ordinary, wrapping increments and decrements, not atomic operations.
Ghidra incorrectly describes the file byte count as a pointer and the temporary format block as a chunk record.
The source uses the actual block layout and native `fileSize` return type.
Format allocation retains the original minimum of 18 bytes and unchecked chunk-size arithmetic.
The four buffer primitives match all 114 original instruction bytes without relocations.
Support helpers for allocation, assignment, and release do not add recovered-body counts.

The focused check covers payload fills, untouched bytes, pointer returns, null buffers, reference wrap, and adjacent guards.
It also opens a synthetic block through Windows `WINMM.dll`, reads its bytes, and closes the actual memory handle.
This check uses no replacement allocator, file, or game DLL.
The shared Win32 build and both focused checks passed.
The native file, allocation, and chunk-reading paths did not run.

## Shared locale and exit calls

The resource loader and bitmap reader now call the canonical core lowercase function.
Resource and BFF allocators now call the existing recovered exit-registration method.
These changes remove duplicate declarations without adding wrapper bodies or changing recovered-body counts.
The native locale mapping and original exit-array heap and lock paths remain incomplete.

## Mono PCM voice construction

The voice files add five original bodies. The menu count is now 118.
These bodies recover the allocation and constructor chain for one channel, 11025 samples per second, and eight-bit PCM input.

| Address | Behavior |
| --- | --- |
| `0x004F2190` | Removes the first free voice from the shared pool or returns null at the pool end. |
| `0x004F20B0` | Calls the common PCM constructor and assigns the selected format table. |
| `0x004EDB70` | Retains the sample buffer and initializes the PCM fields. |
| `0x004ECF90` | Assigns the base table and argument, then calls the scale setter. |
| `0x004ECFC0` | Stores the bounded scale and ten times its square root. |

The packed voice occupies `0x2E` bytes. The sample buffer starts at offset `0x10`.
The common constructor initializes both data pointers to the payload address.
It leaves the field at offset `0x1C` untouched and stores only the low byte of its final argument at offset `0x2D`.
The caller supplies the buffer by value. Its copy and cleanup retain the original reference counts.

The scale setter retains the original x87 comparisons, square root, and float stores.
Ordinary input values below zero become zero. Ordinary input values above one become one.
Negative zero retains its sign. NaN input retains NaN output.
The original float constants at `0x006EA454`, `0x006E97D8`, and `0x006F39EC` contain zero, one, and ten.

The shared pool pointer at `0x00A57430` starts at zero in the original executable data tail.
The allocation method ignores its size argument and assumes that startup initialized this pointer.
Its two pool fields hold the first free address and the end address.
The fixture uses synthetic links to check ordered removal and exhaustion through the actual recovered allocation method.
It does not initialize a replacement voice pool or audio device for the game.

The source now defines the original tables at `0x006F3938`, `0x006F39F4`, and `0x006F3B3C`.
Some dispatch methods and the startup registration wrappers remain incomplete.
The constructor bodies retain static evidence only until these dependencies exist.

MSVC Win32 object compilation and the focused fixture passed.
The scale fixture covers the range limits, square root, signed zero, infinities, NaN, and untouched fields.
Static object comparison covers all 329 instruction bytes in these five bodies.
It checks six original call targets and eleven original constant, pool, and table addresses.
The constructor paths did not run. No original executable or game DLL ran.

## Shared voice pool

The pool files add three original bodies. The menu count is now 121.
The initializer at `0x004ED270` creates the original free list in the static pool storage.
The binder at `0x004ED2F0` assigns the shared pool pointer.
The free method at `0x004F21B0` appends a voice after the current end entry.

The descriptor starts at `0x00A57438`. The entry storage starts at `0x00A5744C`.
The storage occupies `0x11400` bytes with a stride of `0x2E` bytes.
It contains 1536 links. The last link acts as the end entry, so initialization permits 1535 allocations.
Each free operation turns the former end entry into the next available entry.
The freed voice becomes the new end entry. This operation does not clear the freed voice.
The recovered allocator returns null when the first address equals the end address.

The source preserves the descriptor fields and the full static storage extent.
The pool occupies the zero-filled part of the original data section.
The fixture runs the actual initializer, binder, allocator, and free method.
It checks every initial link, complete exhaustion, and the end-entry transition after one free operation.
The MSVC Win32 compile and focused fixture passed.
Static object comparison matches all 105 instruction bytes and twelve original data targets, including their address offsets.
The startup registration wrappers and audio-device paths remain incomplete.

## Voice tables and lifetime

The lifetime and primitive files add twelve original bodies. The menu count is now 133.
The table definitions add no function count.

| Address | Behavior |
| --- | --- |
| `0x004ECF10` | Assigns the base table and frees the object when flag bit zero is set. |
| `0x004EDBD0` | Releases attached objects, compressed state, and the retained sample block. |
| `0x004EE160` | Calls common cleanup and conditionally frees the PCM object. |
| `0x004F2100` | Assigns the mono table and transfers control to common cleanup. |
| `0x004F2470` | Calls mono cleanup and conditionally returns the voice to the shared pool. |
| `0x004F0DA0` | Appends compressed state to its original pool. |
| `0x004EDC60` | Clears the phase byte and assigns both data pointers to the sample payload. |
| `0x004ECEE0` | Returns the original float constant one. |
| `0x004ECEF0` | Returns false. |
| `0x004ECF00` | Returns true. |
| `0x004EE140` | Returns the original integer constant one. |
| `0x004EE150` | Returns the original integer constant one. |

The base table has eleven entries at `0x006F3938`.
The PCM table has thirteen entries at `0x006F39F4`.
The mono table has thirteen entries at `0x006F3B3C`.
Each table retains its original order and the original pure-call entries at `0x006C4AC0`.
The compiled table relocations match all 37 original function addresses.

Common cleanup releases the object at offset `0x1C` through virtual slot eight when that object exists.
Otherwise, it releases and returns the compressed state at offset `0x20`.
It deletes the object at offset `0x24` through its original virtual method.
It decrements the sample reference count and clears the sample pointer before it assigns the base table.
These branches retain their original unchecked object assumptions.
The compressed-pool pointer at `0x00ACC8AC` starts at zero. Its initialization remains incomplete.

The six mono processing methods now have complete source bodies.
Their addresses are `0x004F2110`, `0x004F21D0`, `0x004F21F0`, `0x004F2330`, `0x004F23F0`, and `0x004F2430`.
The selected Ghidra exports and direct instructions establish their object receivers and stack cleanup.
The read method removes twelve bytes of stack arguments, including its unused third argument.
No replacement methods enter the tables.

The shared MSVC Win32 build and both focused checks passed.
The primitive fixture checks actual constant-return functions, cursor reset, null-block address arithmetic, and untouched fields.
The pool fixture now restores the complete storage and its pointer after its checks.
Static object comparison covers all 299 instruction bytes, eight call targets, one transfer target, and six data targets.
The lifetime paths did not run. No original executable or game DLL ran.

## Mono voice processing

The clone and processing files add six original bodies. The menu count is now 139.
These bodies resolve all six processing entries in the mono table at `0x006F3B3C`.
The selected Ghidra exports and direct executable instructions supply the evidence.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F2110` | 123 | Allocates a clone, copies the full voice state, and retains the sample block. |
| `0x004F21D0` | 29 | Returns twice the sample byte count, or `-1` for a looping voice. |
| `0x004F21F0` | 313 | Converts unsigned bytes to signed 16-bit samples and emits each byte twice. |
| `0x004F2330` | 177 | Advances the same sample cursor and phase without output. |
| `0x004F23F0` | 62 | Multiplies the unsigned byte count by the requested fraction and assigns the cursor. |
| `0x004F2430` | 56 | Returns the signed cursor offset divided by the signed sample byte count. |

The read method shifts each input byte eight bits and changes bit `0x8000`.
The phase byte at offset `0x28` controls the repeated sample and persists across calls.
Read and skip stop at the sample end for a voice without a loop.
For a looping voice, these methods repeat complete cycles and retain the partial-cycle phase.
An empty input produces no samples, including in loop mode.
The methods retain the original comparison with the exact end address and unchecked pointer arithmetic.

The clone copies the state at offsets `0x04` through `0x2D` and assigns the real mono table.
It increments the sample reference count once. It returns null when the original pool has no available entry.
Its allocator and both table references match their original addresses.
The clone path did not run because its table dependency chain contains original runtime imports.

The seek method retains the original x87 multiply and the recovered integer conversion at `0x006C5018`.
It adds seven to the block address, so fraction zero selects the byte before the payload.
It does not clear the phase byte or clamp the requested fraction.
The position method divides by the sample size without a zero-size check.
Four stack instructions retain their original explicit zero displacement through `_emit`.

The focused fixture uses the real voice layout and a guarded sample block.
It calls the actual length, read, skip, seek, position, and cursor-reset bodies.
It checks partial reads, sample repetition, loop boundaries, phase persistence, empty input, and the original seek offset.
It supplies no allocator, dispatch table, callback, constructor, or memory-release replacement.
The shared MSVC Win32 build and both focused checks passed.
Import inspection showed Windows and development runtime DLLs only before the checks ran.
Static comparison matches all 760 instruction bytes, both original call targets, and both original table targets.
No original executable or game DLL ran.

## Compressed state and primitive callbacks

The compressed state files add five original bodies. The menu count is now 144.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F0D40` | 3 | Returns zero from the input-close callback. |
| `0x004F0D50` | 11 | Returns the low 32 bits of the input byte offset. |
| `0x004F0D60` | 31 | Clears the input pointer, byte offset, output byte count, and valid byte. |
| `0x004F0D80` | 23 | Removes a state from the original compressed pool. |
| `0x004F0F90` | 1 | Returns from the original block disposal body without changes. |

The packed state occupies `0x2ED` bytes. Its native decoder area starts at offset four and occupies `0x2D0` bytes.
The source leaves those decoder bytes opaque. It does not replace the Vorbis implementation.
The information pointer starts at `0x2D4`. The signed 64-bit input offset starts at `0x2E0`.
The valid byte starts at `0x2EC`.
The initializer preserves all bytes outside the input pointer and the final thirteen bytes.

The allocator uses the original pointer at `0x00ACC8AC` and assumes that its pool exists.
It ignores the size argument and returns null when the first address equals the end address.
The compressed pool startup and backing storage remain incomplete. The allocator path did not run.

The focused fixture calls the actual initializer, tell callback, close callback, and block disposal body.
It checks untouched bytes, the exact initialization range, low-word truncation, and the original constant and return-only bodies.
The MSVC Win32 compile and focused fixture passed.
Import inspection showed `KERNEL32.dll` only before the standalone fixture ran.
The fixture supplies no replacement decoder, callback, pool, or memory helper.
The original block disposal byte is `C3`. Its `_emit` retains this byte because MSVC otherwise emits a three-byte return.

## Compressed input callbacks and decoder

The callback and decoder files add four original bodies. The menu count is now 148.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F0BA0` | 233 | Copies complete input items and advances the signed 64-bit input offset. |
| `0x004F0C90` | 167 | Applies an input seek and rejects offsets outside the sample block. |
| `0x004F0DC0` | 224 | Opens Vorbis input with the actual callbacks and stores format information. |
| `0x004F0EF0` | 24 | Calls the native clear method and clears the valid byte. |

The read callback divides the remaining byte count by the requested item size.
It limits the result to the requested item count and copies that number of complete items.
It retains the original reference operations, signed division, copy instructions, and unchecked item-size division.
The shared signed-division method at `0x006C6B50` now has its complete core source body.
Its 170 original instruction bytes match without relocation masks.
The callback uses its original sixteen-byte callee-cleanup convention.

The seek callback accepts origins zero, one, and two.
Origin zero uses the requested offset. Origin one adds the offset to the current input position.
Origin two subtracts the offset from the sample byte count.
This subtraction preserves the original behavior.
The callback rejects unsupported origins, negative results, results beyond the block, and empty blocks.

The decoder passes the four actual callback addresses in a sixteen-byte record by value.
It preserves the input references and returns zero on success or one on failure.
It stores the low sixteen bits of the channel count and the complete 32-bit sample rate.
It stores only the low 32 bits of the native 64-bit sample total.
The clear method always calls the native clear function before it clears the valid byte.

The original executable imports these calls from `vorbisfile.dll`:

| Original thunk | Import address | Native function |
| --- | --- | --- |
| `0x006BEFAC` | `0x006E9730` | `ov_open_callbacks` |
| `0x006BEFA6` | `0x006E972C` | `ov_info` |
| `0x006BEFA0` | `0x006E9740` | `ov_pcm_total` |
| `0x006BEFB8` | `0x006E9738` | `ov_clear` |

These native methods remain real unresolved declarations. They have no replacement implementation.
The read, seek, decode, and clear paths did not run because their dependency chains contain original runtime imports.
The selected Ghidra exports remain in `.local/menus/compressed-wave`.
All nine compressed bodies compile with MSVC Win32.
Static comparison matches their 717 instruction bytes, twelve original call targets, four callback targets, and the compressed-pool target.
The independent primitive fixture passed after its import inspection.
No original executable or game DLL ran.

## Mono 22050 Hz eight-bit PCM construction and cleanup

This batch adds six original bodies. The menu count is now 154.
The factory selects this branch for one channel, 22050 samples per second, and eight-bit PCM input.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F1980` | 73 | Calls the original common PCM constructor and installs the selected format table. |
| `0x004F1A60` | 23 | Removes an object from the original shared voice pool. |
| `0x004F1A80` | 18 | Returns an object through the original shared pool's end pointer. |
| `0x004F19D0` | 11 | Installs the selected format table and jumps to common PCM cleanup. |
| `0x004F1CA0` | 32 | Calls cleanup and conditionally returns the 46-byte object to its pool. |
| `0x004F1AA0` | 25 | Returns the original sample-byte count, zero for null input, or minus one for looping input. |

The existing decompiler evidence covers the constructor and allocator in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all six complete bodies.
The static comparison script is `.local/menus/mono-22050-static.ps1`.
The recorded results and original table entries are `.local/menus/mono-22050-evidence.json`.
Comparison matches all 182 instruction bytes and all ten relocated targets.
Only relocated address bytes require masks. The method bodies have no approximation or substituted audio logic.

The constructor receives the actual voice object in `ECX` and removes twelve bytes of stack arguments.
Its retained input buffer passes by value through the existing four-byte wrapper.
It preserves the common constructor call, temporary reference decrement, and conditional native memory release.
The destructor tests bit zero of its original flag before the pool-return call.
It returns the original object pointer and removes four bytes of stack arguments.
The cleanup body keeps the original tail jump, not an extra cleanup callback.

The format table at `0x006F3AD4` contains thirteen entries.
The source preserves each actual target, including the existing cursor-reset body and common primitive methods.
The next section records the full clone, sample-read, skip, seek, and position methods at those addresses.
The source does not replace native Vorbis functions.

The allocator and pool-return body use the existing pointer at `0x00A57430`.
They ignore the size argument and preserve the original unchecked pool assumption.
The allocator returns null when the first pointer equals the end pointer.
The pool-return body appends the object through the old end pointer before future allocation can reuse that entry.
The source does not allocate a second pool or add a fallback heap.

The length method returns the block's signed byte count without scaling or clamping.
It tests the looping byte before the input pointer, so looping null input still returns minus one.
The independent fixture covers positive, zero, and negative sizes, null input, nonzero loop flags, and unchanged record bytes.
It retains the original reference count and calls no constructor, table method, memory-release helper, or audio callback.

The existing pool fixture now alternates the old and new allocation bodies across the actual 1536-entry backing region.
It covers exhaustion and rotation through both actual pool-return bodies.
The fixture preserves and restores the original pool pointer and backing region.
It supplies no substitute pool, constructor, callback, or allocator.
All six new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused checks passed after the real-pool fixture update.
Import inspection showed Windows and development runtime DLLs only before those checks ran.
The constructor and cleanup paths did not run because their dependency graph still includes original runtime methods.
No original executable or game DLL ran.

## Mono 22050 Hz PCM playback methods

This batch adds five original bodies. The menu count is now 159.
The existing length method does not add another body to this count.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F19E0` | 123 | Clones the original fields and retains the sample block through the existing voice pool. |
| `0x004F1AC0` | 211 | Converts unsigned eight-bit samples to signed sixteen-bit output and advances the original input pointer. |
| `0x004F1BA0` | 123 | Advances the original pointer with the original limit or looping remainder. |
| `0x004F1C20` | 62 | Applies the original x87 seek calculation and byte-pointer offset. |
| `0x004F1C60` | 56 | Returns the original x87 ratio of byte position to sample-byte count. |

Direct LLVM instruction inspection covers each complete body.
The static comparison script is `.local/menus/mono-22050-playback-static.ps1`.
The recorded results are `.local/menus/mono-22050-playback-evidence.json`.
Comparison matches all 575 instruction bytes and all four relocated targets.
The position body preserves four explicit zero-displacement stack instructions through `_emit`.
The source does not use a replacement resampler, playback model, or audio callback.

The clone uses the original allocator at `0x004F1A60` and returns null on allocation failure.
It installs the original base table before copying the retained input and remaining fields.
It increments the existing sample-block reference count without adding an atomic operation.
It installs the selected format table at `0x006F3AD4` after the field copies.
The clone path did not run during checks.

The read method converts each source byte once through the original `0x80` XOR and high-byte placement.
It does not repeat each sample as the 11025 Hz method does.
It preserves the exact end-pointer comparison, looping flag, complete-loop copy path, and final partial-loop path.
Within the voice, it updates only the original data pointer and returns the number of output samples.
Its third stack argument remains unused, with twelve-byte callee cleanup.

The nonlooping skip method returns the available byte count when the request exceeds the remaining input.
The looping skip method returns the requested count and advances through the original unsigned division remainder.
For looping empty input, the original divisor is zero.
The source retains that unchecked division without a new guard. This unsafe path did not run.

The seek method uses the existing full x87 conversion body at `0x006C5018`.
It multiplies the input byte count by the supplied position and preserves the original truncation.
It sets the pointer to the block address plus that integer result plus seven.
Thus, position zero sets the pointer one byte before the payload. The source does not add clamping.
The position method retains its signed x87 numerator and signed integer divisor.

The independent fixture supplies only a guarded sample block and the actual voice layout.
It calls the real read, skip, seek, position, and existing cursor-reset bodies.
It covers conversion bytes, untouched output guards, partial reads, loop boundaries, skip limits, empty reads, and original seek offsets.
It checks that the sample-block reference count remains unchanged.
It supplies no allocator, table, constructor, cleanup helper, native decoder, or replacement callback.

All three new implementation and check files pass MSVC Win32 compilation checks.
The shared Win32 build and both focused assertion checks pass.
Import inspection finds only Windows and development DLLs in those check executables.
No original executable or game DLL ran.

## Mono 22050 Hz sixteen-bit PCM construction and cleanup

This batch adds six original bodies. The menu count is now 165.
The factory selects this branch for one channel, 22050 samples per second, and sixteen-bit PCM input.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `0x004F1600` | 73 | Calls the existing common PCM constructor and installs the original sixteen-bit format table. |
| `0x004F1710` | 23 | Removes a voice from the existing shared pool. |
| `0x004F1730` | 18 | Returns a voice through the existing pool's end pointer. |
| `0x004F1650` | 11 | Installs the original format table and jumps to common PCM cleanup. |
| `0x004F1960` | 32 | Calls cleanup and conditionally returns the 46-byte object to the shared pool. |
| `0x004F16E0` | 35 | Returns half the signed sample-byte count, zero for null input, or minus one for looping input. |

The existing constructor and allocator exports remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all six complete bodies.
The static comparison script is `.local/menus/mono-22050-16-static.ps1`.
The recorded bounds, results, and original table entries are `.local/menus/mono-22050-16-evidence.json`.
Comparison matches all 192 instruction bytes and all ten relocated targets.
The source does not add a substitute PCM voice, allocator, pool, or native decoder.

The constructor preserves its `ECX` receiver, twelve-byte stack cleanup, and four-byte input buffer by value.
It uses the existing retained-buffer copy, common PCM constructor, and original conditional memory-release method.
The disposal body preserves its tail jump to `0x004EDBD0`.
The scalar destructor preserves the original flag-bit test and four-byte stack cleanup.
Its pool-return call receives the original 46-byte size argument.

The actual format table at `0x006F3AA0` contains thirteen entries.
Its shared cursor-reset and primitive entries retain their existing real methods.
The next playback batch supplies clone `0x004F1660`, read `0x004F1750`, skip `0x004F1850`, seek `0x004F18E0`, and position `0x004F1920`.
Those complete bodies use the original playback arithmetic without a native Vorbis substitute.

The allocator and return body reuse the actual pool pointer at `0x00A57430`.
They retain the original ignored size argument, unchecked pool assumption, exhaustion result, and end-pointer writes.
The existing real-pool fixture now uses all three recovered format allocators during the 1536-entry scan.
It covers exhaustion and rotation through the new return body alongside the two existing return bodies.
It preserves and restores the actual pool pointer and complete backing storage.
It supplies no replacement pool, constructor, table, callback, or allocation helper.

The length method retains `CDQ`, subtraction, and arithmetic shift to divide the signed byte count by two toward zero.
Odd positive and negative byte counts retain their original results without clamping.
The looping byte takes priority over the input pointer, so looping null input still returns minus one.
The isolated fixture covers both integer extremes, positive and negative odd counts, zero, null input, and nonzero loop flags.
It checks unchanged voice bytes and the original reference count.

All six new implementation and check files and the updated pool fixture pass MSVC Win32 compilation checks.
The shared Win32 build and both focused checks pass with the updated actual-pool and half-length fixtures.
Import inspection finds only Windows and development DLLs in those check executables.
The constructor and cleanup paths did not run because their dependency graph still includes original runtime methods.
No original executable or game DLL ran.

## Mono 22050 Hz 16-bit playback methods

This batch adds five complete bodies. The menus total is 170.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x004F1660` | 123 | Clone the voice through the existing actual pool and retain its input reference. |
| `0x004F1750` | 248 | Copy 16-bit samples and repeat complete input blocks when the loop byte is nonzero. |
| `0x004F1850` | 136 | Advance the sample cursor with the original finite or looping arithmetic. |
| `0x004F18E0` | 64 | Set the cursor from the original float fraction and aligned byte offset. |
| `0x004F1920` | 56 | Return the cursor fraction through the original x87 division. |

Direct LLVM instruction inspection covers all five complete bodies.
The static comparison script is `.local/menus/mono-22050-16-playback-static.ps1`.
It matches all 627 instruction bytes and all four relocated targets.
The clone retains the actual allocator at `0x004F1710` and both original table identities.
It copies the original 46-byte record fields and increments the existing input reference only when that pointer is nonnull.
Allocation failure returns null without a replacement object or allocator.

The read method copies sample bytes without conversion or a volume transformation.
It preserves the signed half-length calculation, unsigned comparisons, and original repeated block copies.
The final stack argument remains ignored as in the original body.
The skip method retains the original unsigned remainder for looping input.
Empty looping skip retains its original division by zero and does not run in the fixture.

The seek method retains the x87 float multiplication and the existing conversion body at `0x006C5018`.
It clears the low offset bit, then stores the original cursor two bytes before the calculated sample position.
The position method divides the signed cursor byte offset by the original input byte count.
It retains four explicit zero displacements from the original machine instructions.
No new range guard or empty-input position result changes these methods.

The isolated fixture uses the existing voice and input record layouts with guarded sample storage.
It covers finite and looping reads, partial reads, zero reads, finite skip, looping skip, seek, and position.
It checks output guards, the input guard, and the unchanged input reference count.
It runs no constructor, clone, native allocator, native queue, or voice-table method.
All three new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 Debug build and both focused checks pass with the playback fixture.
Import inspection finds no original game DLLs in those check executables.
No original executable, game DLL, or native worker ran.

## View resource registration

This batch adds four complete bodies. The menus total is 174.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x00610E50` | 249 | Insert a resource in the primary array, update the secondary array, and notify the actual resource. |
| `0x00610DA0` | 115 | Bind a resource identity and deduplicate the registry's identity array. |
| `0x00610E20` | 39 | Bind a resource after successful registration. |
| `0x00613710` | 35 | Attach the resource at object offset four through the existing registry getter. |

The original decompiler files are in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all four complete spans.
The script `.local/menus/registry-registration-static.ps1` matches all 438 instruction bytes and all five direct relocated targets.
The source uses the existing registry layout and getter without new global state or substitute resources.
All entries retain the original `ECX` object argument, stack cleanup, and low-byte result.

The insertion body returns success for an existing pointer before its capacity check.
It rejects a missing pointer only when the primary count equals 768.
The original body does not reject all larger counts.
Insertion compares the actual virtual ordering values as signed integers and preserves the order of resources with equal values.
It retains both ordering-value reads for each comparison and the original backward pointer shift.

The primary array starts at `0x11`, with its count at `0xC11`.
The secondary array starts at `0xC15`, with its count at `0x1815`.
The insertion body calls virtual slots 17 and 18 through the original short-circuit path.
A true result appends the actual resource to the secondary array without a new capacity guard.
It then calls virtual slot 23 with the registry pointer and clears the resource field at `0x43`.

Both binding bodies store the supplied identity at resource offset `0x43`, then call virtual slot two.
The identity-binding body rereads that field after the call, so the callback can change the identity.
It calls the identity's actual virtual slot 23 and appends a true, nonduplicate identity.
The identity array starts at `0x1819`, with its count at `0x2419`.
The source preserves the original missing identity-capacity guard.
Both binding bodies return the insertion result rather than the identity predicate result.

The attach body retains both calls to the existing registry getter at `0x00610890`.
It passes the actual resource at object offset four and the original object as the identity.
It returns false when the first registry result is null.
It does not construct a resource, registry, or replacement callback.

The isolated fixture uses pointer-identity tokens only on paths that run no virtual callback.
It covers duplicate pointers, duplicate null pointers, duplicate full arrays, and rejection of a missing pointer at capacity.
It also covers both binding failure paths and checks unchanged registry bytes.
No fixture supplies a virtual table, callback, or simulated resource object.
All four new implementation and check files pass MSVC Win32 compilation checks.
The shared MSVC Win32 build and both focused checks pass with the registration guard fixture.
Import inspection finds no original game DLLs in the check executables.
Sorted insertion, successful binding, identity callbacks, and the attach caller remain unexecuted.
No original executable, original game DLL, or native worker ran.


## View geometry and child creation

This batch adds four complete menu bodies. The menus total is 178.
The required surface getter adds one graphics body, not a fifth menu body.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x00610A70` | 147 | Store the original rectangle with its span correction and aspect clamp. |
| `0x00610B10` | 117 | Refresh child geometry and obtain actual renderer dimensions when the receiver requires them. |
| `0x00610C30` | 185 | Initialize a child registry and compare its rectangle with the actual primary registry. |
| `0x006108D0` | 230 | Allocate and initialize a child, grow the actual registry array, and append the child. |

Direct LLVM instruction inspection covers each complete body.
The creation body starts at `0x006108D0`. The initial decompiler export at `0x006108DE` starts at an interior label.
The script `.local/menus/registry-geometry-static.ps1` matches 679 menu instruction bytes and 14 relocated menu targets.
It also matches the six-byte graphics getter at `0x005D35F0` and its one relocated target.
The combined comparison covers 685 instruction bytes and 15 targets.
The getter reads the existing canonical surface pointer at `0x00F5E85C` without a duplicate data owner or substitute renderer.

The original aspect constant at `0x006F8E34` is `1.34f`, with bits `0x3FAB851F`.
The separate data script `.local/menus/registry-geometry-data-static.ps1` matches all four constant bytes.
The rectangle body computes signed spans through the original wrapping subtraction.
An odd horizontal span adds one to both spans before the x87 ratio comparison.
The clamp uses the original wrapping integer shift and division by three, not multiplication by the float threshold.
The body retains the odd-span correction and stores the original top and bottom values.
It adds no zero-height guard or modern rectangle normalization.

Refresh visits children only when the receiver equals the actual primary registry and the registry array exists.
It captures the original begin and end pointers and retains recursive calls through those actual child pointers.
A nonzero flag at `0x10` obtains the real surface and calls its height entry before its width entry.
Those calls retain their original virtual slots, object register, and result order.
Refresh sets a zero-origin rectangle from the dimensions, then clears the byte at `0x241E`.
It does not construct a virtual surface object or replace the dimension callbacks.

Child initialization converts the supplied dimensions to inclusive end coordinates before the rectangle call.
It clears the flag at `0x10`, then sets that flag only when all four coordinates equal the actual primary rectangle.
It sets `0x241D`, clears all three registry counts, and clears `0x2424`.
It preserves the untouched array contents and other fields rather than adding a full-record initialization.
The primary getter result receives no new null guard.

Creation first returns null when the canonical registry array is absent.
It uses the actual allocator binding for the `0x2428`-byte child and calls the complete child initializer.
The original signed capacity comparison, growth arithmetic, pointer copies, and old-buffer free remain intact.
A failed growth allocation returns the initialized child without a new cleanup or array append.
The body preserves its original allocation-result checks and incoming stack-word overwrite.
It does not use a host allocator, replacement array, or substitute child object.

The isolated fixture runs only the complete rectangle body and reads the exact constant.
It covers an unchanged narrow rectangle, the float threshold, clamped even and odd spans, offsets, and signed negative spans.
It checks all registry bytes and surrounding guards, then restores the complete 108-byte native x87 state.
No fixture supplies a virtual table, renderer callback, allocator, or synthetic runtime object.
All seven new implementation and check files pass MSVC Win32 compilation checks.
The integrated rectangle fixture and both focused checks pass after import inspection.
Those check executables contain no original game DLL imports.
Child creation, child initialization, recursive refresh, renderer callbacks, and the surface getter remain unexecuted.
No original executable, original game DLL, or native worker ran.

## Registry destruction chain

This batch adds three complete bodies. The menus total is 181.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x006109C0` | 115 | Remove a child pointer from the actual registry array, dispose the child, and free it. |
| `0x00610A40` | 39 | Dispose and free the primary registry, then clear its canonical pointer. |
| `0x00610CF0` | 172 | Dispose the primary registry's child array through the original recursive calls and memory service. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers each complete span, including the child-removal branch after its first return.
The script `.local/menus/registry-dispose-static.ps1` matches all 326 instruction bytes and all 15 relocated targets.
The source retains the existing canonical registry pointers and the real memory-service binding at `0x005CFCCC`.
It adds no substitute allocator, registry array, resource callback, or global state.

Child removal retains its null-array and null-child guards.
It compares child pointers, shifts the actual array, decreases the count, and then calls disposal before the free.
A missing nonnull child retains the original unchecked shift from beyond the array's end.
The source does not change this invalid-input behavior.

Disposal returns immediately unless its receiver equals the actual primary registry pointer.
For the primary receiver, it removes array entries, calls disposal recursively, and frees each selected pointer through the original memory service.
The original body shifts the first array entry before it reads that entry for disposal.
This order can select a different child and later free the same pointer again.
The source preserves this order and does not claim safe cleanup for every child array.

Disposal frees a nonnull backing array, clears its pointer and the count and capacity fields, then frees the array record.
It clears the canonical array pointer after the final free.
Primary cleanup clears the canonical primary pointer only after disposal and the primary-object free.
The source preserves the original signed count comparisons and conditional field writes.

All three implementation files pass standalone MSVC Win32 compilation with `/W4`.
The shared Debug build and both existing focused checks pass after the original-DLL import gate.
The shared Release library build also passes.
Full-span static comparison supplies the focused check for this chain.
The destruction paths remain unexecuted because they require the original memory service and retain the observed cleanup hazards.
No original executable or game DLL ran.

## View-object disposal and dispatch

This batch adds nine complete bodies. The menus total is 190.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x006135C0` | 81 | Install the original table, clear an owner backlink, destroy a resource, and remove a child registry. |
| `0x00613900` | 34 | Call disposal, conditionally free the receiver, and return its address. |
| `0x00613620` | 8 | Call the receiver's table entry at `0x20`, then return one in `AL`. |
| `0x00613630` | 5 | Jump through the receiver's table entry at `0x1C`. |
| `0x00613640` | 25 | Notify the resource through entry `0x14`, then notify a nonnull owner through entry `0x08`. |
| `0x00613660` | 8 | Jump through the resource's table entry at `0x18`. |
| `0x00613670` | 35 | Copy two position words and call the resource's table entry at `0x1C`. |
| `0x006136B0` | 30 | Set byte `0x09` and send code six or minus ten through resource entry `0x0C`. |
| `0x006136D0` | 30 | Clear byte `0x09` and send code five or minus ten through resource entry `0x0C`. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM instruction inspection covers all nine complete spans, including their indirect tail jumps and second return paths.
Methods `0x00613660` and `0x00613670` have no existing decompiler export.
The script `.local/menus/view-object-static.ps1` matches all 256 instruction bytes and all five relocated targets.
The recorded results remain in `.local/menus/view-object-evidence.json`.
All three implementation files pass standalone MSVC Win32 compilation with `/W4`.

Disposal clears the owner's field at `0x47` only when that field points to its receiver.
It calls a nonnull resource's actual destructor entry with flag one, then clears the resource pointer at `0x04`.
It retains the registry getter call before the existing child-removal body at `0x006109C0`.
It clears the child pointer at `0x17` only after that body returns.
The scalar destructor calls disposal before its receiver-null and flag-bit checks.
It retains the real memory-service binding and the four-byte stack cleanup.

The dispatch bodies retain the original receiver registers, virtual offsets, calls, and tail jumps.
Position copying rereads the input words before the resource call, as the original instructions do.
Both code-dispatch bodies select minus ten when byte `0x16` is nonzero.
The activation result changes only `AL`, without a new full-register Boolean conversion.
The source does not add resource-null checks or replacement virtual callbacks.

The table address `0x006FA028` remains a canonical unresolved declaration without a guessed size or substitute entries.
No new global storage or host allocator replaces this table or the actual child registry.
Full-span static comparison supplies the focused check for these callback-dependent bodies.
The runtime paths remain unexecuted because the original table, resource callbacks, and memory service remain incomplete.
The source retains the original registry-cleanup hazards.
No original executable or game DLL ran.

The shared Debug build and both existing focused checks pass after the original-DLL import gate.
The SafeSEH check and shared Release library build also pass.
These checks do not run the new virtual dispatch or destruction paths.

## View-object construction and invalidation

This batch adds seven complete bodies. The menus total is 197.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x006134B0` | 272 | Initialize the view object, create its child registry, and allocate its actual resource. |
| `0x00613840` | 60 | Initialize the resource base and store its child registry and owner. |
| `0x00614FD0` | 167 | Initialize the base fields and inclusive rectangle with the original dimension clamp. |
| `0x006150B0` | 26 | Invalidate the primary registry through the resource's original flag and registry guards. |
| `0x006136F0` | 1 | Return without a state change through the original one-byte `RET`. |
| `0x00611940` | 8 | Call primary invalidation and discard the original rectangle argument. |
| `0x00611930` | 13 | Obtain the actual primary registry and clear its byte at `0x241E`. |

The original decompiler files remain in `.local/main/exports/NR2003.exe/functions`.
The five construction-chain exports also remain in `.local/menus/view-construction`.
Direct LLVM instruction inspection supplies the complete spans for both registry invalidation bodies.
The script `.local/menus/view-construction-static.ps1` matches all 547 instruction bytes and all 15 relocated targets.
All three implementation files pass standalone MSVC Win32 compilation with `/W4`.

The view constructor obtains dimensions from the actual primary registry when either supplied dimension equals zero.
It retains all three registry-getter calls, inclusive span arithmetic, and the original stores to the supplied description.
It creates the actual child before the `0x4F`-byte resource allocation through the existing memory service.
It retains the resource initialization, actual virtual predicate at `0x28`, and child byte at `0x241D`.
It calls the genuine one-byte return body before its final flag writes.

The original failed-allocation path sets the resource pointer to zero, then dereferences that pointer.
The source preserves this behavior without a new null guard or substitute resource.
The base constructor clamps each signed dimension to at least one before its wrapping inclusive-coordinate arithmetic.
It retains the original field writes and untouched bytes, rather than clearing a guessed record size.
The derived constructor installs its original table only after the complete base constructor returns.

Resource invalidation reads the flag at `0x18` before the registry pointer at `0x3F`.
Its rectangle wrapper discards the supplied rectangle without a new geometry operation.
Primary invalidation retains the actual getter and its unchecked returned-pointer dereference.
The source uses the existing canonical registry owners and adds no global state.

Tables `0x006FA028`, `0x006FA058`, and `0x006FA4C0` remain canonical unresolved declarations without guessed lengths or substitute entries.
The allocator, table callbacks, and view construction paths remain unexecuted.
Full-span static comparison supplies the focused check for these dependency-bound bodies.
No original executable, original game DLL, host allocator, or replacement callback ran.


## Canonical view tables and required methods

This batch adds 33 complete bodies. The menus total is 230.
It also supplies three actual read-only tables, not replacement callbacks.

| Original address | Bytes | Role |
| --- | --- | --- |
| `0x005FC770` | 3 | Return one in `AL`. |
| `0x005FC780` | 1 | Return without a state change. |
| `0x006136A0` | 8 | Return `0xF00E` and discard one stack word. |
| `0x005FC7D0` | 4 | Read the ordering word at `0x2E`. |
| `0x005FC7E0` | 5 | Jump through table entry `0x1C`. |
| `0x005FC7F0` | 4 | Read byte `0x3E`. |
| `0x005FC800` | 3 | Return one in `AL`. |
| `0x005FC810` | 3 | Return without a state change. Discard 9 stack words. |
| `0x005FC820` | 1 | Return without a state change. |
| `0x005FC830` | 5 | Clear `AL` and return. Discard 1 stack words. |
| `0x005FC840` | 3 | Return without a state change. Discard 17 stack words. |
| `0x005FC850` | 1 | Return without a state change. |
| `0x005FC860` | 5 | Clear `AL` and return. Discard 1 stack words. |
| `0x005FC870` | 3 | Clear `AL` and return. |
| `0x005FC880` | 3 | Clear `AL` and return. |
| `0x005FC890` | 3 | Return without a state change. Discard 1 stack words. |
| `0x005FC8A0` | 3 | Return without a state change. Discard 1 stack words. |
| `0x005FC8B0` | 55 | Retain the visible flag and inclusive signed point bounds. |
| `0x005FC8F0` | 3 | Clear `AL` and return. |
| `0x005FC900` | 3 | Clear `AL` and return. |
| `0x00615080` | 41 | Install the base table and remove a registered resource before the final flag clear. |
| `0x00613950` | 34 | Dispose the derived resource and conditionally free its receiver. |
| `0x00616F30` | 34 | Dispose the base resource and conditionally free its receiver. |
| `0x00613930` | 17 | Invalidate the resource, then jump to primary invalidation. |
| `0x006151B0` | 39 | Invalidate and store a changed ordering value, then call the real registry sort. |
| `0x006151E0` | 21 | Invalidate a visible resource before the visibility clear. |
| `0x00615200` | 17 | Set visibility before the original invalidation callback. |
| `0x006150D0` | 109 | Invalidate before and after a changed position and retain the inclusive spans. |
| `0x00615140` | 97 | Invalidate before and after a changed size and retain the original minimum-span correction. |
| `0x00615220` | 10 | Store the actual registry pointer at `0x3F`. |
| `0x00613880` | 15 | Call the actual child registry draw body when the child exists. |
| `0x00613890` | 38 | Move the actual child registry before the base resource. |
| `0x006138D0` | 36 | Resize the base resource before the actual child registry. |

The original decompiler and instruction exports remain in `.local/menus/view-tables`.
Direct LLVM instruction inspection covers every complete span, including the second return in the point predicate.
The script `.local/menus/view-tables-static.ps1` matches all 627 instruction bytes and all 15 relocated body targets.
All three new implementation files pass standalone MSVC Win32 compilation with `/W4`.

The view table at `0x006FA028` contains 12 entries and ends at the derived resource table at `0x006FA058`.
The derived table contains 28 entries and ends at `0x006FA0C8`, the table installed by constructor `0x00613980`.
The base table at `0x006FA4C0` contains 26 entries and ends at `0x006FA528`.
Constructor `0x00615260` installs that next table through its store at `0x0061529E`.
Those adjacent constructors supply boundary evidence, not additional recovered-body counts.

The script `.local/menus/view-tables-data-static.ps1` matches all 264 read-only bytes through all 66 exact pointer relocations.
The tables use their actual method symbols and the existing pure-call symbol at `0x006C4AC0`.
The existing constructors and disposal body now reference these canonical owners without duplicate storage.
These owners replace the prior unresolved table declarations.
The original empty methods retain their distinct addresses, return registers, and stack cleanup.
They are actual table dependencies rather than substitute implementations.

Base disposal retains its actual registry predicate and resource-removal calls before the byte at `0x3E` becomes zero.
Both scalar destructors retain disposal before their receiver-null and flag-bit checks.
Movement retains both virtual invalidation calls and rereads the offset fields after the first callback.
Resize retains its signed span comparison, minimum-span correction, and second invalidation call.
The point predicate preserves its flag guard and inclusive signed bounds, without a new rectangle normalization.

The derived invalidator loads its child pointer before the actual primary-invalidation tail jump.
The original primary invalidator ignores that receiver and obtains the canonical primary registry instead.
The source retains this distinction and does not invent child-specific invalidation behavior.
The derived move and resize bodies retain their original child-before-base and base-before-child order.

Registry draw `0x006112A0` remains a genuine unresolved declaration.
The later registry sort recovery supplies `0x006115E0` and its actual unused stack argument.
The later registry recovery supplies move `0x00611760` and resize `0x00611820` through their canonical bindings.
The source supplies no host allocator, synthetic resource, or replacement registry callback.
Full-span and data comparison supply the focused checks for this batch.
Runtime table dispatch, geometry callbacks, resource destruction, and allocation remain unexecuted.
The existing allocation-failure and registry-cleanup hazards remain unchanged.
No original executable or game DLL ran.

## Sound bank readers and decoder selection

This batch adds nine complete bodies, for a menu total of 249.
These bodies connect bank construction and loading to the existing wave factory.
The implementation uses readable C++, not assembly bodies.

| Original address | Original bytes | Behavior |
|---|---:|---|
| `0x00401FC0` | 42 | Call the actual constructor for each record and retain the signed count guard. |
| `0x004EA2D0` | 269 | Initialize bank pointers, read the version and bank fields, and read the original sample count. |
| `0x004EA030` | 31 | Destroy an existing sample resource through its real virtual method, then clear its pointer. |
| `0x004EA050` | 60 | Load a missing sample resource and return the original pointer predicate. |
| `0x004EA090` | 144 | Read the sample fields and both original buffer pairs. |
| `0x004E9F30` | 36 | Read two adjacent buffers in their original order. |
| `0x004E9E80` | 58 | Read the decoder kind, select its object, and call the actual virtual file reader. |
| `0x004E9D10` | 336 | Free the prior decoder and retain every original selection case and failure path. |
| `0x004ED320` | 75 | Open a nonempty filename, call the existing wave factory, close the file, and return its resource. |

The vector constructor retains the real `__thiscall` receiver and the original sixteen-byte stack cleanup.
The bank reader retains the original `0x1880`-byte bank layout and `0xBD`-byte sample stride.
The sample reader retains both buffer pairs and their ordering at offsets `0x70` and `0x40`.
The filename opener forwards the full third DWORD to `create_wave_004ed370`.
The source adds no second wave factory or replacement file reader.

Packed field views describe only the original record spans.
Compile-time assertions cover the record sizes and the critical field offsets.
Unknown bytes remain unknown and do not receive synthetic initialization.
The decoder allocation sizes remain `0x20`, `0x86D`, `0x859`, and four bytes.
The source retains the null checks, field stores, callback addresses, and table addresses.

The original selector occupies 336 instruction bytes.
Its original switch table at `0x004E9E60` contains five entries and 20 pointer bytes.
The unsigned comparison against four proves the original table bound.
The translation uses an ordinary C++ switch for the four allocation cases and the default path.
Private case addresses are not additional recovered-body counts.

The next batch supplies actual decoder pointer prefixes and six complete callbacks.
The section below records their proven layouts, dependencies, and remaining limits.

The LLVM instruction exports and prior assembly evidence remain in `.local/menus/audio-readers`.
The original Ghidra function list independently records all nine body boundaries.
These original spans total 1,051 instruction bytes.
The script `.local/menus/audio-readers-cpp-trace.ps1` checks source call order, branches, field operations, and original boundary evidence.
A full source readback review covers the same state and call transitions.
The C++ translation does not claim compiled byte equivalence.

Standalone MSVC Win32 compilation with `/W4` passes.
The focused vector check passes for zero and both tested negative-count encodings.
It uses no constructor callback and leaves the storage guards unchanged.
The focused executable has no original game DLL import.
Positive-count constructor dispatch remains unrun because its genuine callback graph is incomplete.

The bank reader retains its unchecked sample count and ignored file-read status values.
The source adds no new validation that changes the original file behavior.
Decoder allocation, file access, virtual dispatch, and audio playback remain unexecuted.
No original executable or game DLL ran.

## Sound curve methods and callback tables

This batch adds 48 complete C++ bodies, for a menu total of 297.
The bodies comprise 41 distinct table methods, six cache callbacks, and one extent-search helper.
The original spans contain 3,215 instruction bytes.
The original empty and constant methods retain their distinct callable identities.

| Original address | Original bytes | Recovered name |
|---|---:|---|
| `0x004E9130` | 67 | `evaluate_bezier_first_004e9130` |
| `0x004E9180` | 115 | `evaluate_bezier_cached_004e9180` |
| `0x004E9200` | 79 | `evaluate_bezier_last_004e9200` |
| `0x004E9250` | 364 | `evaluate_bezier_curve_004e9250` |
| `0x004E93C0` | 180 | `initialize_bezier_curve_004e93c0` |
| `0x004E9480` | 92 | `read_bezier_curve_004e9480` |
| `0x004E94E0` | 22 | `write_bezier_curve_004e94e0` |
| `0x004E9500` | 14 | `evaluate_exponential_boundary_004e9500` |
| `0x004E9510` | 33 | `evaluate_exponential_first_004e9510` |
| `0x004E9540` | 36 | `evaluate_exponential_cached_004e9540` |
| `0x004E9570` | 505 | `evaluate_exponential_curve_004e9570` |
| `0x004E9770` | 376 | `exponential_curve_extent_004e9770` |
| `0x004E98F0` | 614 | `initialize_exponential_curve_004e98f0` |
| `0x004E9B60` | 77 | `read_exponential_curve_004e9b60` |
| `0x004E9BB0` | 22 | `write_exponential_curve_004e9bb0` |
| `0x004E9BD0` | 68 | `evaluate_linear_curve_004e9bd0` |
| `0x004E9C20` | 40 | `initialize_linear_curve_004e9c20` |
| `0x004E9C50` | 32 | `read_linear_curve_004e9c50` |
| `0x004E9C70` | 22 | `write_linear_curve_004e9c70` |
| `0x004EA4B0` | 30 | `copy_parameters_bezier_curve_004ea4b0` |
| `0x004EA4D0` | 76 | `set_parameters_bezier_curve_004ea4d0` |
| `0x004EA520` | 26 | `bounds_bezier_curve_004ea520` |
| `0x004EA540` | 4 | `scale_bezier_curve_004ea540` |
| `0x004EA550` | 3 | `flag_bezier_curve_004ea550` |
| `0x004EA560` | 5 | `set_flag_bezier_curve_004ea560` |
| `0x004EA570` | 3 | `extra_bezier_curve_004ea570` |
| `0x004EA580` | 30 | `copy_parameters_exponential_curve_004ea580` |
| `0x004EA5A0` | 32 | `set_parameters_exponential_curve_004ea5a0` |
| `0x004EA5C0` | 45 | `bounds_exponential_curve_004ea5c0` |
| `0x004EA5F0` | 4 | `scale_exponential_curve_004ea5f0` |
| `0x004EA600` | 3 | `flag_exponential_curve_004ea600` |
| `0x004EA610` | 5 | `set_flag_exponential_curve_004ea610` |
| `0x004EA620` | 3 | `extra_exponential_curve_004ea620` |
| `0x004EA630` | 30 | `copy_parameters_linear_curve_004ea630` |
| `0x004EA650` | 32 | `set_parameters_linear_curve_004ea650` |
| `0x004EA670` | 45 | `bounds_linear_curve_004ea670` |
| `0x004EA6A0` | 4 | `scale_linear_curve_004ea6a0` |
| `0x004EA6B0` | 1 | `initialize_neutral_curve_004ea6b0` |
| `0x004EA6C0` | 16 | `evaluate_neutral_curve_004ea6c0` |
| `0x004EA6D0` | 3 | `read_neutral_curve_004ea6d0` |
| `0x004EA6E0` | 3 | `write_neutral_curve_004ea6e0` |
| `0x004EA6F0` | 13 | `copy_parameters_neutral_curve_004ea6f0` |
| `0x004EA700` | 3 | `set_parameters_neutral_curve_004ea700` |
| `0x004EA710` | 20 | `bounds_neutral_curve_004ea710` |
| `0x004EA730` | 7 | `scale_neutral_curve_004ea730` |
| `0x004EA740` | 3 | `flag_neutral_curve_004ea740` |
| `0x004EA750` | 5 | `set_flag_neutral_curve_004ea750` |
| `0x004EA760` | 3 | `extra_neutral_curve_004ea760` |

The five definitions contain 49 actual original pointer words, or 196 bytes.
Their known prefixes contain 11, eight, 11, 11, and eight entries, respectively.
These prefixes start at `0x006F3838`, `0x006F3864`, `0x006F3884`, `0x006F38B0`, and `0x006F38DC`.
The public declarations retain unknown array bounds.
These definitions do not prove the maximum virtual capacity of each class.

The curve wrapper at `0x004E9EF9` consumes eight entries through offset `0x1C`.
The three additional derived entries contain proven original targets, but no identified curve caller consumes these entries.
The next table owner at `0x006F38FC` corroborates the observed prefix boundary.
Constructor `0x004EA810` installs that owner through its store at `0x004EA827`.
The abstract prefix uses eight references to the existing genuine pure-call body at `0x006C4AC0`.
No placeholder method or invented table tail replaces an original pointer.

The packed curve records retain sizes `0x20`, `0x859`, and `0x86D`.
The Bezier initializer calls the actual evaluator 256 times and copies the last sample into the extra slot.
The exponential initializer calls the actual evaluator for two 128-sample caches.
It retains the original sign changes, boundary stores, extra sample calculation, and initialization order.
The extent search retains its unbounded refinement loop.

The Bezier file reader retains both reads into the same 48-byte record.
The readers and writers retain ignored status values and use the canonical native file bindings.
The linear evaluator clamps negative and unordered results.
The uncached Bezier evaluator clamps only negative stored-float results and preserves NaN and negative zero.
The cached exponential evaluator retains its unchecked index logic and the original invalid callback hazard for unordered fractions.

The original pow entry at `0x006C5C40` consumes operands from the x87 floating-point stack.
The exponential evaluator supplies both operands directly without a double spill or host pow replacement.
The base literal is exactly `2.7182818286`, not the usual mathematical constant.
The callbacks reuse the recovered modf body and the actual floating-point conversion bridge.

Evaluator `0x004E9570` retains x87 arithmetic and the original floating-point status masks.
Its first comparison retains the unrounded negative half-width.
Later comparisons use the stored float half-width.
Its cached fraction remains in an x87 register across the integral conversion.
Its uncached path retains the exponent and pow result in x87 registers until the final float store.
The plateau paths copy the center output bits without a floating-point conversion, as the original MOV instructions do.

The read-only owners at `0x006F3828` and `0x006F3830` contain the eight-byte base and four-byte sample scale.
The evaluator reuses the canonical half-width constant at `0x006EA44C` and zero constant at `0x006EA4B0`.
The Bezier owners at `0x006F3814`, `0x006F3818`, and `0x006F3820` contain the slope scale, sample scale, and sample step.
The exponential owners at `0x006EA4A8`, `0x006EFDF0`, and `0x006F3834` contain minus one, the span limit, and the sample step.
The script `.local/menus/sound-curve-precision-static.ps1` checks all eight compiled owners against 44 original read-only bytes.

The Bezier evaluator at `0x004E9250` retains both original parameter clamps and the x87 status masks.
Its polynomial terms remain in x87 registers until the original float stores.
The three Bezier callbacks retain x87 extrapolation and interpolation arithmetic.
The cached callback retains its fraction across the integral conversion without a double spill.
Initializer `0x004E93C0` retains the sample loop, raw extra-sample copy, cached flag order, and four x87 slope stores.
The precision script also checks that these five compiled bodies contain no SSE arithmetic or comparisons.

The extent search at `0x004E9770` retains all 376 original instruction bytes as its static evidence.
It retains the original threshold masks, convergence comparison, float step stores, and callback-table load order.
Its refinement loop remains unbounded, including the original unordered-input behavior.
Initializer `0x004E98F0` retains all 614 original instruction bytes as its static evidence.
Its initial first output remains in an x87 register across the sign changes and temporary last-output store.
Its reciprocal branches retain the extent or span in an x87 register until the original float store.
The fallback reciprocal stores retain the original immediate bits `0x497423F0` without an invented constant owner.
The initializer retains both sample loops, multiplication by minus one, raw field copies, saved-field restoration, and cached flag order.
The precision script checks all ten repaired curve bodies for SSE arithmetic and comparisons.

Callbacks `0x004E9510` and `0x004E9540` retain their original 33-byte and 36-byte instruction spans as static evidence.
Their x87 kernels retain each subtraction, multiplication, reload, and final store in the original order.
The first callback retains the reverse subtraction rather than an algebraic replacement.
Both callbacks retain the unchecked sample index and leave the point input untouched.
The precision script also checks their compiled x87 operation order against the original exports.

Ghidra and LLVM exports remain in `.local/menus/decoder-closure`.
The helper export at `0x004E9770` has an inaccurate decompiler result, so the full LLVM instruction span supplies its evidence.
The source readback covers original branch predicates, store order, virtual calls, cache loops, and ignored file status values.
The script `.local/menus/sound-curve-source-static.ps1` checks all 48 instruction spans and unique C++ definitions.
The script `.local/menus/sound-curve-table-static.ps1` checks all 49 read-only pointer relocations against the original image.
It also checks original literal bytes, including both sample reciprocals and the fallback reciprocal.

The focused check calls six real callbacks and the real linear initializer and evaluator.
It also compares uncached and cached Bezier results across SSE rounding modes through the real callbacks.
The Bezier checks retain three x87 control words and restore the full x87 and SSE state.
The exponential callback checks cover three x87 control words, different SSE rounding modes, sample-output aliasing, and signaling-NaN status.
They call the real callbacks without a substitute table or provider and restore the full floating-point state.
The separate initializer check retains the canonical table, all cache samples, slope checks, and extra-sample checks.
That check compiles in the archive but remains unexecuted because the complete table has unresolved native dependencies.
The exponential initializer check also remains compile-only and retains the full canonical table.
It covers both sign paths, all cache bytes, range pointers, saved fields, extra samples, and x87 control words across SSE rounding modes.
The power check also calls the repaired exponential evaluator, including uncached, cached, boundary, and first-sample paths.
It keeps different x87 and SSE rounding modes and checks the original raw signaling-NaN plateau copy.
It covers interpolation, boundaries, extrapolation, remap flags, equal endpoints, NaN clamping, and constant bit encodings.
It supplies no substitute table, allocator, file provider, or callback.
The shared Debug archive and both focused executables compile successfully.
Both focused executables pass and contain no original game DLL import.
The current primary Debug table object passes all 49 exact relocation checks and the original literal checks.
Its path is `build/nr2003_recovered.dir/Debug/sound_curve_tables.obj`.
Other curve bodies do not claim runtime equivalence to extended-precision x87 intermediates.
Native file access, full Bezier and exponential initialization, and audio playback remain unexecuted.
No original executable or game DLL ran.

## Compressed playback methods

Eight complete bodies add 468 original instruction bytes. The menu count is now 316.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F0EA0` | `reset_compressed_decoder` | 41 |
| `0x004F0ED0` | `seek_compressed_decoder` | 32 |
| `0x004F0F10` | `read_compressed_decoder` | 119 |
| `0x004F10C0` | `compressed_voice_length` | 28 |
| `0x004F1120` | `read_compressed_voice` | 32 |
| `0x004F1140` | `skip_compressed_voice` | 92 |
| `0x004F11A0` | `seek_compressed_voice` | 58 |
| `0x004F11E0` | `compressed_voice_position` | 66 |

The source names describe behavior. Each source symbol also contains its original address.
The Ghidra instruction listings remain in `.local/menus/compressed-playback`.
The complete listings supply the branch, field, argument, and native-call evidence.
Table references at `0x006F3A40`, `0x006F3A44`, `0x006F3A48`, `0x006F3A50`, and `0x006F3A54` identify the five voice methods.
This batch adds no replacement table, allocator, callback, or audio provider.

The decoder methods reuse the actual packed `CompressedWaveState` layout.
The voice methods use the state pointer at offset `0x20` and loop byte at offset `0x2D`.
The read wrapper removes twelve argument bytes, including its unused third argument.
It returns the native byte count shifted right by one.

For valid state, the decoder read calls the native function at least once.
It retains wrapping 32-bit channel multiplication, output addressing, and count arithmetic.
The loop continues only when the remaining count is positive as a signed 32-bit value.
It reloads the stored output count after the native calls, then adds the produced bytes.
It does not add a count guard or clamp a native overread.
Reset clears the output count after native seek. Seek leaves that count unchanged.
Skip retains unsigned wrapping and the original unchecked remainder operation for looping voices.

Fractional seek retains the original x87 multiplication and integral conversion without an intermediate float store.
Position returns its unrounded x87 quotient in `ST0`, the floating-point result register.
Its numerator is the unsigned output count. Its signed denominator retains the wrapping expression `total * 2 - 2`.
Zero denominators and wrapped counts retain the original behavior.
The null-state path reuses the canonical zero owner at `0x006EA454`.

The script `.local/menus/compressed-playback-static.ps1` checks all eight complete original spans and their unique source definitions.
It compares every LLVM instruction byte with the original image and checks each original direct-call target.
It checks each current compiled function owner, its register-based calling convention, and its stack cleanup.
It also checks the original table pointers, zero bytes, native thunks, import slots, and import names.
It also checks 124 compiled bytes for the two assembly bodies against the original image.
Both primary Debug and Release objects pass those byte checks, including two call relocations and one constant relocation.
The remaining six readable C++ bodies use instruction-level source readback, not a compiled byte-equivalence claim.

The genuine native declarations remain `ov_pcm_seek` and `ov_read` from `vorbisfile.dll`.
Their original thunks are `0x006BEFB2` and `0x006BEFBE`; their import slots are `0x006E9734` and `0x006E973C`.
These dependencies remain unresolved in this source batch and unexecuted.

The independent fixture calls only the real length and position methods with the actual layouts.
It checks null state, loop mode, high counts, wrapped denominators, infinity, NaN, and signed zero.
It compares the full 80-bit result across three x87 precision settings and two SSE rounding settings.
It restores the complete x87 and SSE state and checks that the decoder state remains unchanged.
The shared Debug checks pass after an import check excludes original game DLLs.
The primary Debug and Release archives compile successfully.
Native decoder read, reset, seek, and voice playback remain unexecuted.

## Compressed voice construction and pool startup

Eleven complete bodies add 314 original instruction bytes. The menu count is now 327.
The separate five-byte binding thunk adds no function to this count.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F0FA0` | `initialize_compressed_voice` | 47 |
| `0x004F0FD0` | `dispose_compressed_voice` | 75 |
| `0x004F10E0` | `allocate_wave_voice` | 23 |
| `0x004F1100` | `free_wave_voice` | 18 |
| `0x004F1230` | `destroy_compressed_voice` | 32 |
| `0x004F1250` | `initialize_empty_wave_buffer` | 9 |
| `0x004F0B10` | `initialize_compressed_pool` | 76 |
| `0x004F0B90` | `bind_compressed_pool` | 11 |
| `0x004F0B60` | `register_compressed_pool_exit` | 12 |
| `0x004F0B70` | `finalize_compressed_pool` | 1 |
| `0x004F0B00` | `start_compressed_pool` | 10 |
| `0x004F0B80` | `start_compressed_pool_binding` (thunk) | 5 |

The constructor uses the real empty buffer constructor and canonical PCM constructor, then installs the compressed table and state pointer.
Disposal releases the state input reference, clears that input, returns the state to its pool, and clears the voice state pointer.
Then disposal calls canonical PCM disposal. The original does not call `ov_clear` on this path.
The deleting destructor retains flag bit zero and returns the voice to the canonical voice pool.
The finalizer contains only an original return instruction. It does not free or close anything.
The registration body uses the recovered game CRT exit registration, not the host CRT.

The complete read-only table at `0x006F3A38` contains thirteen pointers and occupies 52 bytes.
The next table starts at `0x006F3A6C`.
The table reuses the existing playback methods and canonical PCM reset, status, and unit methods.
Its clone slot remains the genuine unresolved function at `0x004F1020`. This batch supplies no replacement clone.

The canonical storage owner at `0x00AC6AF8` occupies `0x5DB4` bytes of original zero-initialized storage.
Its descriptor occupies twenty bytes. Its thirty-two packed state entries each occupy 749 bytes.
The original producer stores byte extent `0x5DA0` and stride `0x2ED`, then stops at address `0x00ACC8AC`.
Initialization changes only the descriptor and four-byte links. It leaves all other entry bytes unchanged.
The final entry contains a null link and acts as the tail sentinel.
The existing allocator permits thirty-one allocations before the head reaches that sentinel.
Return appends through the old tail. It does not clear the returned entry link.
Binding uses the existing canonical pool pointer at `0x00ACC8AC`.
Original initializer entries at `0x0071CE2C` and `0x0071CE30` point to the startup body and binding thunk.

Ghidra instruction listings remain in `.local/menus/compressed-lifetime`.
The script `.local/menus/compressed-lifetime-static.ps1` passes against both primary Debug and Release objects.
It checks all twelve raw spans, source definitions, compiled owners, calling conventions, stack cleanup, and genuine dependency targets.
It also checks all thirteen table relocations, read-only protection, initializer pointers, and original and compiled storage extents.
Instruction-level source readback supplies behavior evidence. These readable C++ bodies do not claim compiled byte equivalence.

The independent fixture calls the real pool initializer, binder, allocator, and return method.
It checks every entry link, every untouched entry byte, exhaustion, and the original tail-sentinel behavior.
It restores the complete storage owner and original pool pointer.
The shared Debug checks pass after an import check excludes original game DLLs.
The primary Debug and Release archives compile successfully.
Construction, disposal, table dispatch, clone, exit registration, and native decoding remain unexecuted.
This batch adds no substitute allocator, callback, table slot, or native audio provider.

## Compressed clone and state producer

Three complete bodies add 371 original instruction bytes. The menu count is now 330.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F1020` | `clone_compressed_voice` | 158 |
| `0x004ED690` | `rebuild_compressed_voice_state` | 209 |
| `0x004ED680` | `compressed_voice_state` | 4 |

The clone now supplies the real function for the existing table slot at `0x006F3A3C`.
It uses the canonical voice pool and copies the original fields with their byte, word, and doubleword widths.
It increments the shared input reference and retains both original table stores.
Then it clears the copied state pointer and calls the actual state producer.

If allocation returns null, the original still writes zero to address `0x20` and calls the producer with a null receiver.
The source retains that unchecked store. It does not add an early return.

The producer reads the source state before it changes the destination.
It releases the old destination input reference, clears that input, and returns the old state to the canonical pool.
Then it allocates and initializes a real 749-byte state and stores its pointer in the destination.

It reads the source state again after allocation. This second read retains the original behavior when source and destination refer to one voice.
The producer increments the input reference, calls the real compressed-read helper, ignores its status, and releases the temporary reference.
Its channel output uses the lower word of an initialized doubleword. Its rate output uses a full doubleword.
The source retains the actual new state across the second accessor call, rather than the inaccurate decompiler register result.

The batch reuses the existing 46-byte voice layout, 749-byte state layout, thirteen-slot compressed table, base table, and both actual pools.
It adds no data owner, allocator, callback, or native decoder provider.
The complete instruction listings remain in `.local/menus/compressed-lifetime`.
The script `.local/menus/compressed-clone-static.ps1` supplies the full-span, owner, calling-convention, dependency, and canonical-table checks.
Both primary Debug and Release objects pass these checks, including the actual native DLL names, import slots, and thunks.
Both primary archives compile successfully.
Release retains the unchecked clone store and the second source read after allocation, including the inlined producer path.

The genuine RTS memory import and Vorbis imports remain explicit dependencies.
Instruction-level source readback supplies behavior evidence. The readable C++ bodies do not claim compiled byte equivalence.
The clone and producer remain unexecuted. This batch supplies no substitute native fixture.

## Audio root and device startup

Thirteen complete bodies add 606 original instruction bytes. The menu count is now 343.
The separate five-byte pool-binding thunk adds no function to this count.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EE810` | `begin_audio_device` | 253 |
| `0x004F3360` | `initialize_audio_root` | 60 |
| `0x004F33A0` | `dispose_audio_root` | 7 |
| `0x004F33B0` | `allocate_audio_root` | 23 |
| `0x004F33D0` | `free_audio_root` | 18 |
| `0x004F33F0` | `set_audio_root_gain` | 66 |
| `0x004F3440` | `set_audio_root_offset` | 37 |
| `0x004F3810` | `destroy_audio_root` | 32 |
| `0x004F32D0` | `initialize_audio_root_pool` | 76 |
| `0x004F3350` | `bind_audio_root_pool` | 11 |
| `0x004F32C0` | `start_audio_root_pool` | 10 |
| `0x004F3320` | `register_audio_root_pool_exit` | 12 |
| `0x004F3330` | `finalize_audio_root_pool` | 1 |
| `0x004F3340` | `start_audio_root_pool_binding` (thunk) | 5 |

The recovered main startup body at `0x00556D40` calls the actual device startup at `0x004EE810`.
Device startup retains the temporary and global root references, including the original virtual deletion paths.
Mode one calls factory `0x004F4C80`, mode two calls `0x004F3CA0`, and mode three calls `0x004F4400`.
Mode zero can succeed without a backend. An unsupported mode retains the original failure path.

If a backend already exists, startup clears the channel count and started flag, then returns zero without a new factory call.
These backend factories remain genuine declarations. This batch supplies no substitute device or playback provider.

The root constructor supplies the actual twenty-four-byte layout and initializes all six fields.
The field names describe their current source use. The instruction offsets supply the layout evidence.
Later caller and consumer evidence identifies offset eight as a nullable listener pointer, not an audio mode.
The gain field at offset `0x0C` retains the original zero-to-one clamp.
The offset field at `0x10` retains the original lower clamp.

Both setters retain the x87 status tests and raw input copies, including signaling NaN bits and signed zero.
Their compiled instruction spans match all 103 original bytes, with three relocations to the canonical zero and one owners.

The complete read-only table at `0x006F3C40` contains one destructor pointer and occupies four bytes.
The next four bytes are padding, not another table slot.
The destructor retains flag bit zero and returns the root to the actual pool.

The storage at `0x00ACC8B8` contains a twenty-byte descriptor and eight twenty-four-byte entries, for 212 bytes total.
The producer links entries from `0x00ACC8CC` to the exclusive end at `0x00ACC98C`.
It changes only the descriptor and four-byte entry links. All other entry bytes remain unchanged.
The final entry acts as the tail sentinel, so the pool permits seven allocations before exhaustion.
Return changes the old tail link and tail pointer without clearing the returned root.

The storage, pool pointer, current root, channel count, started byte, backend pointer, and two mode owners occupy 237 original zero-initialized bytes.
The initializer entries at `0x0071CE34` and `0x0071CE38` point to the actual startup body and binding thunk.
Exit registration uses the canonical game CRT registration body. The original finalizer contains only a return instruction.

Ghidra listings remain in `.local/menus/audio-root-startup`.
The script `.local/menus/audio-root-static.ps1` passes against current primary Debug and Release objects.
It checks all fourteen full raw spans, compiled owners, calling conventions, stack cleanup, dependency targets, and mode-to-factory bindings.
It also checks the exact x87 bytes, full table relocation, complete storage extent, original zero-initialized owners, and initializer pointers.
The readable C++ bodies use instruction-level source readback, not a compiled byte-equivalence claim.

The independent fixture calls the real pool methods, constructor, clamps, and complete-table destructor dispatch.
It checks every untouched entry byte, exhaustion, lower and upper clamps, raw signaling NaN bits, destructor flags, and tail behavior.
It restores the complete storage, pool pointer, and x87 state.
The primary Debug and Release archives compile successfully.
Both shared Debug checks pass after an import check excludes original game DLLs.
Device startup, native backend factories, and exit registration remain unexecuted.

## Mode-two audio backend

Sixteen complete bodies add 1,058 original instruction bytes. The menu count is now 359.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F3CA0` | `create_audio_backend` | 114 |
| `0x004F3C30` | `initialize_backend_two_pool` | 76 |
| `0x004F3C20` | `start_backend_two_pool` | 10 |
| `0x004F3C80` | `register_backend_two_pool_exit` | 12 |
| `0x004F3C90` | `finalize_backend_two_pool` | 1 |
| `0x004F3D70` | `allocate_backend_two` | 27 |
| `0x004F3D90` | `free_backend_two` | 18 |
| `0x004F3D20` | `release_backend_two` | 54 |
| `0x004F3D60` | `dispose_backend_two` | 11 |
| `0x004F4250` | `destroy_backend_two` | 32 |
| `0x006C3970` | `initialize_audio_backend_base` | 9 |
| `0x006C3980` | `dispose_audio_backend_base` | 7 |
| `0x006C3990` | `destroy_audio_backend_base` | 30 |
| `0x004F3FA0` | `open_backend_two` | 419 |
| `0x004F4150` | `close_backend_two` | 87 |
| `0x004F41B0` | `set_backend_two_format` | 151 |

The factory supplies the real mode-two target from device startup.
It retains the shared reference count, native-open arguments, allocation-failure cleanup, base constructor, and derived table store.
Release closes native resources only when the receiver matches the current backend and the reference count reaches zero.
It reloads the current object after shutdown, calls the real deleting-destructor slot, and clears the singleton pointer.
The base deleting destructor retains the genuine guarded delete dependency at `0x00401CF0`.

The object contains one four-byte table pointer. Its reference count remains a separate global owner.
The complete mode-two table at `0x006F3C70` and base table at `0x006FF9B4` each contain five slots and occupy twenty bytes.
The three remaining mode-two methods at `0x004F3DB0`, `0x004F3E10`, and `0x004F3F90` remain genuine declarations.
The base table retains its four real pure-call entries and deleting destructor. Neither table contains a substitute slot.

The pool owner at `0x00ACC98C` occupies twenty-eight bytes: a twenty-byte descriptor and two four-byte entries.
The final entry acts as the tail sentinel, so the allocator permits one allocation before exhaustion.
Return appends through the old tail and does not clear the returned entry.
The pool and five separate native-state owners occupy 48 original zero-initialized bytes.
The initializer entry at `0x0071CE3C` points to the actual pool startup body.

Native open uses the Windows SDK DirectSound interfaces and the original COM call slots.
COM is the Windows interface-call convention used by these native objects.
The source retains capability flags, cooperative level, primary-buffer flags, format setup, playback, and sample-rate defaults.
The format helper retains sixteen-bit input truncation, signed division by eight, block-alignment truncation, and wrapping average-byte arithmetic.
Open ignores format failure and listener-query failure, as the original does.
It retains the unchecked listener call at slot `0x3C`, which supplies `SetRolloffFactor(0.5f, 0)`.

The actual listener identifier at `0x006FB200` occupies sixteen bytes and matches the original image.
The source asserts native structure extents: 96-byte `DSCAPS`, 36-byte `DSBUFFERDESC`, and eighteen-byte `WAVEFORMATEX`.
The native creation dependency at `0x0061BB40` is a 223-byte game wrapper, not an import thunk.
The declaration retains its three stack arguments and twelve-byte stack cleanup.

The wrapper uses COM and vendor queries before its DirectSound fallback. The source does not replace this path with a host call.
The rate-limit dependency at `0x006C3B10` also remains genuine and unresolved.

Shutdown retains listener release, primary-buffer stop and release, device release, and pointer-clearing order.
Current Debug and Release disassembly retains the listener reload after its query and the primary-pointer reload after stop.
Ghidra listings remain in `.local/menus/audio-backend-two`.
The script `.local/menus/audio-backend-two-static.ps1` passes against both current primary configurations.
It checks all sixteen raw spans, source and compiled owners, calling conventions, stack cleanup, dependencies, and native COM slots.
It also checks all ten table relocations, all identifier bytes, complete storage extents, original protection, initializer binding, and native provider metadata.

Instruction-level source readback supplies behavior evidence. The readable C++ bodies do not claim compiled byte equivalence.
The independent fixture calls only the real pool initializer, allocator, and return method, then restores all twenty-eight storage bytes.
It supplies no backend object, table, native constructor, or COM provider substitute.

Both primary archives compile successfully. Both shared Debug checks pass after an import check excludes original game DLLs.
Native open, factory, lifetime, table dispatch, format setup, and exit registration remain unexecuted.

## Mode-two dispatch and native creation

Nine complete bodies add 811 original instruction bytes. The menu count is now 368.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F3DB0` | `create_backend_two_buffer` | 82 |
| `0x004F3E10` | `update_backend_two_listener` | 379 |
| `0x004F3F90` | `commit_backend_two_listener` | 16 |
| `0x0061BB40` | `create_direct_sound` | 223 |
| `0x006C3B10` | `set_audio_rate_limits` | 20 |
| `0x00401CF0` | `delete_no_track_object` | 18 |
| `0x0061BB20` | `initialize_audio_com` | 9 |
| `0x004EFD80` | `current_listener_mode` | 6 |
| `0x006C3B70` | `convert_audio_volume` | 58 |

These bodies supply the three remaining mode-two table methods and the native creation dependencies from the preceding section.
The source reuses both complete five-slot tables and all canonical backend owners.
The buffer method retains the real allocator and constructor declarations at `0x004F42B0` and `0x004F4270`.
It reads the unaligned DWORD at offset `0x27`, then uses the actual deleting-destructor slot after native-buffer failure.
The listener retains the real vector-transform dependency at `0x005F6DC0`.
These three dependencies remain unresolved, not substitute providers.

The listener retains raw DWORD argument reads, x87 negations, single-precision output stores, and native receiver/table capture order.
Mode two captures the third position DWORD before its nine-DWORD matrix copy, then stores that captured value afterward.
The source polls the canonical mode getter three times and reloads the native listener between calls.
The volume path retains its unordered comparison behavior and cached primary table across the volume converter.
It reloads the primary receiver after conversion and acknowledges the saved volume bits even after native call failure.

The real snapshot at `0x00F9DDBC` occupies 48 zero-initialized bytes: nine matrix DWORDs and three position DWORDs.
Five mutable scalar owners occupy twenty bytes at `0x00748430`, `0x00748504`, `0x00748508`, `0x0075CA34`, and `0x0075CA38`.
Three native identifiers occupy sixteen bytes each at `0x006FC530`, `0x006FB220`, and `0x006FC550`.
Two volume constants occupy eight bytes each at `0x006F3C68` and `0x006EE688`.
These owners total 132 bytes. Their extents follow actual reads and writes, not nearby addresses.

The creation wrapper retains COM initialization, vendor queries, unsigned capability comparison, device initialization, and fallback behavior.
It retains the twenty-byte vendor capability structure, ignored vendor-call results, and original reference ownership.
The six-byte fallback at `0x0061B830` is genuine import glue and adds zero recovered bodies.
Original IAT entries `0x006E94CC`, `0x006E94D0`, and `0x006E9030` bind `CoInitialize`, `CoCreateInstance`, and `DirectSoundCreate`.
The source uses the installed Windows SDK `ole32` and `dsound` import libraries. It does not bypass the game wrapper.

Ghidra listings remain in `.local/menus/audio-backend-dispatch`.
The script `.local/menus/audio-dispatch-static.ps1` passes against current primary Debug and Release objects.
It checks all full raw spans, unique source/compiled owners, calling conventions, stack cleanup, genuine dependencies, and exact data bytes/protection.
It also checks both canonical tables, original IAT names, installed SDK providers, and compiled listener argument/capture order.
The volume kernel matches all 58 original bytes after three genuine relocation fields, including the canonical `ftol` call.
The readable C++ bodies use instruction-level source and compiled readback, not a byte-equivalence claim.

Debug retains nine four-byte CRT `memcpy` calls for raw float-bit copies. Release uses DWORD and `MOVSS` copies instead.
Neither configuration replaces x87 arithmetic with SSE arithmetic or introduces an audio provider substitute.
Both primary archives compile successfully. Both shared Debug checks pass after an import check excludes original game DLLs.
The independent volume fixture passes 33 cases across three x87 precision settings and restores the complete x87 state.
Six SafeSEH entries also pass the shared check.
Native creation, listener dispatch, buffer construction, and shutdown remain unexecuted.

## Packed audio-buffer construction and lifetime

Nineteen complete bodies add 1,327 original instruction bytes. The menu count is now 387.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F4270` | `initialize_backend_two_buffer` | 57 |
| `0x004F42B0` | `allocate_backend_two_buffer` | 23 |
| `0x005F6DC0` | `transform_listener_vector` | 121 |
| `0x006C3EE0` | `initialize_native_audio_buffer` | 123 |
| `0x006C45F0` | `initialize_audio_buffer_base` | 59 |
| `0x006C3CA0` | `open_native_audio_buffer` | 575 |
| `0x006C3C10` | `initialize_audio_buffer_pool` | 76 |
| `0x006C3C00` | `start_audio_buffer_pool` | 10 |
| `0x006C3C60` | `register_audio_buffer_pool_exit` | 12 |
| `0x006C3C70` | `finalize_audio_buffer_pool` | 1 |
| `0x006C3C90` | `bind_audio_buffer_pool` | 11 |
| `0x004F42D0` | `free_backend_two_buffer` | 18 |
| `0x004F4360` | `destroy_backend_two_buffer` | 32 |
| `0x006C3F60` | `dispose_native_audio_buffer` | 70 |
| `0x006C4630` | `dispose_audio_buffer_base` | 29 |
| `0x006C45D0` | `destroy_native_audio_buffer` | 32 |
| `0x006C4960` | `destroy_audio_buffer_base` | 30 |
| `0x006C3FD0` | `free_native_audio_buffer` | 18 |
| `0x004ED030` | `zero_audio_words` | 30 |

These bodies close the buffer allocator, constructor, failure cleanup, and listener transform from the preceding section.
The packed buffer occupies 79 bytes. The native constructor writes its final byte at offset `0x4E`.
The factory requests `0x4F` bytes, and the actual pool producer uses a 79-byte stride.
The layout retains unaligned native pointers, byte flags, the sixteen-bit channel count, and all unknown DWORD fields.
The constructors retain the byte truncation, mode correction, table stores, and native-open call order.

The complete tables at `0x006F3C88`, `0x006FF9D0`, and `0x006FFA20` each contain nineteen slots and occupy 76 bytes.
The source retains all 57 actual targets, including genuine unresolved methods and eleven original pure-call entries in the abstract table.
It does not include the separate five-slot backend table at `0x006F3CD4` in the buffer table.
The constructor and final floating-return methods supply table-boundary evidence.
No table contains a substitute method or dummy slot.

The pool owner at `0x00F9DDF8` occupies 5,076 bytes: a twenty-byte descriptor and 64 packed entries.
The producer starts the entries at `0x00F9DE0C` and stops at `0x00F9F1CC`.
The final entry acts as the tail sentinel. The allocator therefore permits 63 allocations before exhaustion.
Return appends through the old tail and retains the other 75 bytes of each entry.
The separate pool pointer at `0x00F9DDF0` occupies four zero-initialized bytes.

Startup entries at `0x0071E7A4` and `0x0071E7A8` select the actual pool initializer chain and binding thunk.
The five-byte binding thunk at `0x006C3C80` adds zero recovered bodies.
The source retains the original exit registration and one-byte no-operation finalizer.
Native disposal releases the buffer, spatial interface, and property interface in order.
It clears the first two fields, retains the property field, then decrements the real voice reference count.
The deleting destructors retain their original flag tests and pool-return or guarded-delete targets.

Native open retains the actual eighteen-byte wave format and 36-byte buffer descriptor.
It uses the canonical task-rate body at `0x005F7C50` and retains wrapping DWORD arithmetic before unsigned division.
It retains byte-controlled channel selection, native creation, float virtual arguments, lock/restore/retry, output block order, interface query, and playback.
The sixteen-byte spatial identifier at `0x006FB1F0` matches the original image.
The pool, pointer, tables, and identifier total 5,324 data bytes.
All native providers remain the actual Windows SDK interfaces.

The zero helper doubles its word count with DWORD wrap, then writes complete DWORDs and the byte remainder.
Native open supplies half of each lock-block byte count, as the original does.
The vector kernel retains all x87 multiply/add operations, their order, and direct single-precision output stores.
Only exact output/input equality selects its temporary vector. Partial overlap retains the original in-place behavior.
The source retains the original four-byte `LEA` encoding inside the 121-byte kernel.
Ghidra listings and proof scripts remain in `.local/menus/audio-buffer` and `.local/menus/audio-buffer-static.ps1`.

The static proof passes against current primary Debug and Release objects and archives.
It checks every full raw span, unique archive/source/compiled owner, calling convention, stack cleanup, and actual dependency.
It checks all 57 table relocations, real float/byte return signatures, exact identifier bytes, full storage extent, protection, and startup bindings.
The vector kernel matches all 121 original bytes with no relocation fields.
The readable C++ bodies use instruction-level source and compiled readback, not a byte-equivalence claim.

Volatile constructor writes retain separate byte stores and the original sixteen-bit channel store.
Release can inline the genuine helpers without removal of their intermediate table stores.
Its constructor sequence retains the abstract table, native table, native-open call, then derived table.
Both configurations retain the native lock receiver across restore/retry and the original output block order.

The independent fixture uses only the real pool, zero helper, and vector kernel.
It checks untouched entry bytes, exhaustion, tail append, zero-fill guards, wrapping counts, and exact and partial vector aliasing.
It restores the complete pool, separate pointer, and x87 state.
The fixture passes after an import check excludes original game DLLs.
It includes 63 allocations, tail return paths, two zero-fill paths, and nine vector calls across three x87 precision settings.
Both primary archives compile successfully.
Native construction, table dispatch, interface release, and exit registration remain unexecuted.

## Audio-buffer voice and scalar methods

Fourteen complete bodies add 434 original instruction bytes. The menu count is now 401.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x006C4650` | `attach_audio_buffer_voice` | 65 |
| `0x006C46A0` | `detach_audio_buffer_voice` | 34 |
| `0x004F42F0` | `audio_buffer_voice_slot` | 4 |
| `0x004F4300` | `mark_audio_buffer` | 5 |
| `0x004F4310` | `audio_buffer_ready` | 3 |
| `0x004F4320` | `accept_audio_buffer_gain` | 5 |
| `0x006C4940` | `restore_audio_buffer_base` | 1 |
| `0x006C4950` | `audio_buffer_base_rate` | 4 |
| `0x006C3FF0` | `set_audio_buffer_volume` | 45 |
| `0x006C4020` | `set_audio_buffer_rate` | 45 |
| `0x006C4050` | `set_audio_buffer_pan` | 45 |
| `0x006C3B30` | `convert_audio_rate` | 57 |
| `0x006C3BB0` | `convert_audio_pan` | 80 |
| `0x004F4330` | `audio_buffer_relative_rate` | 41 |

These bodies supply the actual voice and scalar slots in all applicable complete buffer tables.
They reuse the existing 79-byte layout and canonical table owners.
The constant-return methods and one-byte no-operation method match actual original bodies, not substitute implementations.
The voice-slot method returns the address at offset four. The mark method writes only the byte at offset `0x1C`.
The base-rate method returns the actual field at offset `0x0C` through the x87 floating-return register.

Attach calls the actual detach slot first, then reloads the current voice before it captures the incoming voice.
It retains the pointer comparison, wrapping reference decrement, real deleting-destructor call, replacement store, and incoming reference increment.
Detach retains the same reference decrement and deleting-destructor path, then clears the voice field after the callback.
The source does not supply a voice object or callback substitute.

Each scalar method captures its native receiver and table before the actual converter call.
It uses that captured table and receiver afterward, including the original `SetVolume`, `SetFrequency`, and `SetPan` slots.
The methods retain the signed native-status comparison and byte return value. A null native receiver retains the original success result.
Compiled Debug uses signed branches and byte stores for the result. Release uses the sign-bit shift and exclusive-or equivalent.
Neither configuration changes production code only to retain the original result instruction.

The rate helper retains its one-value sentinel, x87 multiplication, canonical `ftol` call, and unsigned limits.
The pan helper retains both x87 comparisons, unordered behavior, signed clamps, and the actual conversion order.
The relative-rate helper retains signed DWORD interpretation after rate conversion and its x87 floating return without an extra output store.
The three kernels occupy 178 original bytes and contain twelve genuine relocation fields.
Their bodies match every other original byte, including the original zero-displacement stack encodings.

Three complete read-only owners add twelve bytes.
The owner at `0x006FF9C8` contains the raw float bits `0x46AC4400`, the original 22,050 rate scale.
The owners at `0x006F5214` and `0x006F39F0` contain raw float bits `0x461C4000` and `0x383E37C6`.
The source reuses the canonical physics owners at `0x006E9808`, `0x006EA4B0`, and `0x006E97D8`.
It also reuses the canonical rate limits and core `ftol` body. It introduces no host math substitute.

The script `.local/menus/audio-buffer-scalar-static.ps1` passes against both current primary configurations.
It checks all fourteen full raw spans, unique source/compiled/archive owners, calling conventions, stack cleanup, and genuine dependencies.
It also checks complete table targets, exact constant bytes and protection, the three exact kernels, and actual native slot signatures.
Compiled readback retains the native receiver/table across conversion and the voice reload after detach, before incoming capture.
The readable C++ bodies use source and compiled instruction readback, not a byte-equivalence claim.

The independent fixture uses only real leaves and math helpers, with DWORD guards around the actual buffer layout.
It checks untouched bytes, raw expected scalar values, signed zero, signaling NaN, infinity, sentinel behavior, and clamp behavior.
It restores both rate limits and the complete x87 state.
The shared Debug recovery and pixel checks pass after the original-DLL import checks on October 15, 2026.
Both primary library builds and all six actual linked SafeSEH entries pass.
Voice callbacks, native scalar calls, and table dispatch remain unexecuted.

## Audio-buffer spatial methods and restore

Six complete bodies add 420 original instruction bytes. The menu count is now 407.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x006C4080` | `set_audio_buffer_position` | 145 |
| `0x006C4120` | `set_audio_buffer_velocity` | 103 |
| `0x006C4190` | `set_audio_buffer_distance` | 34 |
| `0x006C41C0` | `disable_audio_buffer_spatial` | 18 |
| `0x006C41E0` | `enable_audio_buffer_spatial` | 18 |
| `0x006C4200` | `restore_native_audio_buffer` | 102 |

These methods supply six actual slots in the existing complete buffer tables. They add no data owners or substitute interfaces.
Each spatial method captures the actual receiver once. Position and velocity retain that receiver across the mode and vector calls.

Mode two subtracts the listener position before the position transform. Velocity uses the matrix without that subtraction.
Position uses the exact-alias path of the canonical vector kernel. Velocity uses a separate output buffer.

The methods pass coordinates as negative Y, Z, X. The other two coordinates retain their raw DWORD values.
Small x87 sections retain the original subtraction stores, sign change, rounding, and signaling-NaN behavior.
The methods use actual spatial slots 19 and 20, with deferred application value one.

The distance method uses slot 17. The mode methods use slot 18 with disabled value two or normal value zero.
The three status methods retain the signed native-status comparison and byte result. A null receiver retains the original success result.

Restore first checks the actual dirty byte. It releases the native buffer, clears that field, then reloads and releases the spatial buffer.
It reopens the actual buffer with the mono flag from the channel count. It does not release the separate property interface.
Restore captures volume and the table before it clears the dirty byte and calls volume slot eight.
If the reloaded mode is not two, restore captures pan and reloads the table before it calls slot ten.

The source keeps these callback and reload boundaries. It adds no failure guard or replacement native provider.

The script `.local/menus/audio-buffer-spatial-static.ps1` passes against both current primary configurations.
It checks six full original raw spans, unique source/compiled/archive owners, stack cleanup, typed signatures, and canonical dependencies.
It also checks all existing complete table targets, compiled spatial slots, signed byte results, and the x87 operations.
Release instruction readback retains the captured receiver and the release, reopen, dirty-clear, callback, and table-reload sequence.
Readable C++ uses source and compiled instruction readback, not a byte-equivalence claim.
Native spatial calls and restore remain unexecuted. No mock interface fixture supplies those paths.

## Audio-buffer playback process

Two complete bodies add 872 original instruction bytes. The menu count is now 409.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x006C4270` | `process_native_audio_buffer` | 857 |
| `0x004F0A90` | `audio_voice_ready` | 15 |

The process method supplies the actual playback slot in both complete native buffer tables.
The voice query loads the real source pointer at offset eight. A null source returns byte value one.
Otherwise, the query dispatches the actual source slot ten. It does not supply a replacement source or callback.

The process method retains the stop request, play and write cursor query, first-cursor alignment, and unsigned wrap arithmetic.
The unmarked path computes both the minimum lead and the rate-scaled target. The marked path checks the actual voice query again.
Its ready-voice path uses unsigned division. Its other path uses the original rate-scaled target and clears the mark afterward.

The source retains the original signed comparison of the final aligned request. It adds no clamp or zero-rate guard.

Small x87 sections retain the minimum product and the wrapped DWORD target product.
The target product enters x87 as a zero-extended 64-bit integer. Both paths store their product as a float before the rate query.
Each division loads the actual signed rate through x87, then calls the canonical `ftol` body.
The source retains captured channels across those calls. It uses no host floating-point conversion substitute.

The complete read-only owner at `0x006FFA1C` adds four bytes. Its raw float bits `0x472C4400` represent 44,100.

The method locks the actual native buffer and retains the lost-buffer restore and retry branch.
It reloads the receiver before restore, retry, and unlock. This method differs from the constructor, which retains a captured lock receiver.
The two-region loop calls real source slot three unless the voice suppression byte is nonzero or the source is null.
It retains the captured channel count, mono argument, wrapping remainder arithmetic, zero-fill helper, and cursor update after each real region.
The method captures one receiver for the final status query and possible play call. It retains the final unsigned cursor remainder.
The return value reflects the reloaded voice and source pointer, not a substitute playback result.

The script `.local/menus/audio-buffer-process-static.ps1` checks full original raw spans, typed signatures, unique owners, and canonical dependencies.
It passes against both current primary configurations and archives.
It also checks the complete constant, the x87 operations, source-reader loop, and native receiver boundaries.
The readable orchestration uses source and compiled instruction readback, not a byte-equivalence claim.
Native playback, reader callbacks, and voice dispatch remain unexecuted. No mock provider fixture supplies these paths.

## Audio-buffer voice update

The complete body at `0x006C46D0` adds 609 original instruction bytes. The menu count is now 410.
It supplies `update_audio_buffer_voice` in all three existing complete buffer tables.
The source retains the actual scalar, spatial, and playback callbacks. It adds no replacement voice or callback provider.

The complete channel-gain owner at `0x00A57330` contains 64 floats in 256 bytes of zero-filled storage.
The native producer at `0x00443FC0` clears exactly 64 DWORDs at `0x00444046`, then sets element zero to one.
That producer also writes element 63 at `0x00A5742C`. These instructions prove the complete extent, not an adjacent address.

The new data owner retains the original zero-filled state. It does not add an automatic channel initializer.
The larger native producer remains unrecovered and does not increase the function count.

Three other complete owners add nine bytes. The fade byte at `0x00748428` retains its original value one.
The profile constructor at `0x00559EE0` binds that actual byte address for the existing configuration system.
The threshold at `0x006F3E30` retains raw float bits `0x3F7D70A4`. The step at `0x006EA4CC` retains `0x3DCCCCCD`.

The update method reuses the canonical physics zero and one owners. It adds no duplicate owners for those constants.

The source retains the initial channel-product calculation even for modes that discard that result.
Its volume stays in x87 extended precision through the optional cubic fade and final comparison.
The rounded scalar argument does not replace that live value. The blend step also retains its original float store before the clamp comparison.

The source retains all 52 floating-point instructions in their original order. Integer status masks retain unequal, unordered, and strict-less branches.
The callback and state code uses readable C++. Small x87 sections preserve the original arithmetic, stores, comparisons, and floating return.

Scalar callbacks update cached fields only after a nonzero byte result. The rate callback reloads the table before the floating-return callback.
That floating return stores directly into the actual-rate field. The gain path reloads the voice after earlier callbacks.

The position path retains the override pointer, suppression byte, fallback pointer, and separate table reloads for enable, position, and velocity.
It reloads the voice and source again before the distance callback. The distance value retains its original x87 load and float store.
The final path checks the process byte, looping byte, and actual zero comparison before the volume callback and success-only cache clear.

The script `.local/menus/audio-buffer-update-static.ps1` passes against both current primary configurations and archives.
It checks the full 609-byte original body, the full producer evidence, all four complete data owners, and exact protection and bytes.
All 216 Ghidra instruction boundaries and lengths match the raw LLVM sequence.
It also checks the complete ordered x87 instruction sequence, calling convention, unique source/compiled/archive owner, and canonical dependencies.

Compiled scalar arguments and cache copies use bit-preserving moves. They introduce no additional x87 load or store that can quiet signaling NaNs.
Release instruction readback retains the actual slots, callback results, table reloads, source reloads, floating-return store, and playback-to-mute tail.
The readable orchestration uses instruction readback, not a whole-body byte-equivalence claim. Native callbacks and the complete update graph remain unexecuted.

## Audio-root voice gain and spatial fields

Two complete bodies add 707 original instruction bytes. The menu count is now 412.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F34E0` | `update_audio_root_voice` | 66 |
| `0x004F3530` | `update_audio_root_spatial_voice` | 641 |

Both methods use the existing complete channel-gain owner at `0x00A57330`.
The scalar method retains the voice gain flag, actual root gain, channel product, unity rate, and zero pan.
Its seven x87 instructions retain both original float stores and the multiply order.

The spatial method captures the initial listener, base-volume address, and separate position and velocity pointers.
Each pointer retains the actual override and suppression checks. The source pointer retains its second load after the nonzero check.
The normalization keeps the extended X and Z differences, rounded Y difference, square-root order, threshold comparison, and original float stores.
It calls the existing matrix kernel with the actual listener matrix at offset `0x58`.
The directional path calls the canonical x87 power body, not a host math substitute.

The attenuation remains in x87 while the method reloads the voice handle. The final volume uses the captured initial base-volume address.
The rate calculation retains both velocity projections and their original division order.

The pan calculation uses the rounded distance and transformed X and Y coordinates.
The vector output overwrites the original Y-difference slot. The pan path reads that transformed Y value, not the earlier difference.
The original instructions restore four saved registers before this calculation. The adjusted stack operands retain those output values.
The readable source retains all 106 floating-point instructions in their original order.

At `0x004F3619`, two prior pushes make `[ESP+0x38]` select the original frame offset `0x30`.
Vector output Y therefore overwrites offset `0x34`, which held the first Y difference.
After four pops, reads at `0x004F376A` and `0x004F376E` select output Y and X.
The compiled check maps pan loads to output offsets four and zero. Opcode order alone does not prove operand identity.

Six complete read-only owners add 36 bytes.
The float owners at `0x006EA4A4`, `0x006F1624`, and `0x006F3C50` retain bits `0x3C23D70A`, `0x41F00000`, and `0x43AE0000`.
The double owners at `0x006F3C48`, `0x006F3C58`, and `0x006F3C60` retain their full original eight-byte values.
The source reuses the canonical physics zero and one, existing distance threshold, and core threshold at `0x006E9824`.
It adds no substitute provider or automatic initializer. The complete channel producer at `0x00443FC0` remains unrecovered.

New evidence corrects the old root field name at offset eight from `mode` to `listener`.
The dispatcher at `0x004F3494` checks this pointer before the spatial method.
The constructor bridge at `0x006C4990` forwards its first argument to the root constructor unchanged.
The caller at `0x00569354` forms an object address plus `0x0C`, then pushes that address at `0x00569358`.

The default device path passes a null pointer. This chain proves a nullable pointer, not an integer mode or a full pose-object extent.

The field and constructor declaration now use `const float*`. The twenty-four-byte layout and original four-byte argument remain unchanged.
The existing root fixture now passes a real listener array. It no longer describes integer value 53 as a mode.
The source does not change the separate audio-buffer mode field.

The script `.local/menus/audio-root-spatial-static.ps1` checks both full raw spans and all 204 Ghidra instruction boundaries and lengths.
It passes against both current primary configurations and archives, including the corrected output-alias check.
It also checks the ordered x87 instructions, typed receiver and handle arguments, four-byte cleanup, canonical dependencies, and unique compiled/archive owners.
The six scalar owners retain exact original bytes, complete extents, and read-only protection.
Separate complete raw spans support the listener constructor and caller chain. Those supporting bodies do not increase the recovered count.

Four compiler alignment bytes between scalar owners do not increase the recovered data count.

The focused fixture uses the actual dispatcher, both actual methods, ordinary guarded buffers, the existing vector kernel, and the canonical power body.
It checks scalar gain branches, zero and nonzero distance, attenuation, velocity ratio, unity power, direction floor, and untouched voice bytes.
The rotated-listener case checks that transformed Y produces a finite negative pan instead of zero.
The fixture makes 26 dispatcher calls, including 24 math cases across three x87 precision settings, a null voice, and a group mismatch.
It restores all channel values and the complete x87 state.
It returns a failure with a specific stderr message instead of a modal assertion.

Native interfaces, startup, and exceptional math paths remain unchecked. The nonzero pan case checks its sign and finiteness, not exact output bits.
The shared Debug recovery and pixel checks pass after the original-DLL import gates.
All six linked SafeSEH entries pass.

## Audio-root creation, registration, and lifetime

Twelve complete bodies add 695 original instruction bytes. The menu count is now 424.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F3470` | `dispatch_audio_root_voice_004f3470` | 112 |
| `0x004F3C00` | `audio_root_groups_match_004f3c00` | 29 |
| `0x006C4990` | `create_audio_root_reference_006c4990` | 105 |
| `0x004EEAC0` | `register_audio_root_004eeac0` | 94 |
| `0x004EFFA0` | `allocate_audio_root_node_004effa0` | 18 |
| `0x004F0060` | `initialize_audio_root_reference_004f0060` | 20 |
| `0x004EE3B0` | `initialize_audio_root_lists_004ee3b0` | 157 |
| `0x004EE3A0` | `start_audio_root_lists_004ee3a0` | 10 |
| `0x004EE450` | `register_audio_root_lists_exit_004ee450` | 12 |
| `0x004EE460` | `dispose_audio_root_lists_004ee460` | 121 |
| `0x004F00B0` | `finalize_audio_root_nodes_004f00b0` | 1 |
| `0x004C0E30` | `release_audio_reference_004c0e30` | 16 |

The native finalizer contains only `RET` (`C3`). Its empty source body preserves this proven behavior, not an unresolved operation.
The Release compiler emits `RET 0` (`C2 00 00`), with the same zero stack cleanup. This difference is not a byte-equivalence claim.

Four complete writable owners add 172 bytes.
The producer proves three sixteen-byte lists at `0x00A6BF88`, not six lists inferred from adjacent storage.
The pool at `0x00FA5CC0` contains eight twelve-byte nodes and a sixteen-byte descriptor, for 112 bytes.
The once byte at `0x00FA5CAC` starts at zero. The eleven-byte label at `0x00740780` retains `List node.` and its terminator.

The startup slot at `0x0071CE04` supplies supporting evidence only. The source adds no partial startup table or automatic initializer.

Creation uses the existing root allocator and constructor, then retains each original reference-count store before registration.
Registration captures the pool and tail, copies the actual root reference, and links the node in the original order.
Disposal visits the three lists in reverse order. It retains neighbor reloads and reloads the pool after the actual release callback.
The dispatcher retains the captured voice, full-width group comparison, listener and override checks, and actual scalar or spatial calls.
Its mismatch path clears only the two original voice fields. Its null-voice path does not read the root.

The registry fixture uses the exact preinitialized pool state from the recovered native producer.
Its once flag skips pool initialization and exit registration, but the actual initializer still initializes all three lists.
It creates seven roots through real providers, checks root-pool exhaustion, disposes the lists, and releases the remaining root references.
The node pool has eight usable nodes, unlike the existing root pool with seven usable roots.
The fixture restores all pool, list, root, channel, and x87 state, including failure paths. It uses no substitute allocator or callback.

The script `.local/menus/audio-root-registry-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 695 raw bytes and all 257 Ghidra instruction boundaries and lengths against LLVM.
It also checks typed calling conventions, stack cleanup, canonical providers, unique owners, state order, and all 172 data bytes.
The shared gated Debug recovery and pixel checks pass with the registry fixture and 26 dispatcher calls. All six linked SafeSEH entries pass.

The native startup and exit-registration branches remain unexecuted. At this checkpoint, the channel initializer at `0x00443FC0` remains an unresolved dependency.
These results do not establish complete audio startup or native-interface runtime behavior.

## Audio startup configuration and channel records

Twenty-five complete bodies add 1,181 original instruction bytes. The menu count is now 449.
This graph closes all direct providers of the actual startup configuration body at `0x00443FC0`.

| Address | Original bytes | Operation |
| --- | ---: | --- |
| `0x00443FC0` | 246 | Apply the actual audio options and channel gains. |
| `0x00443D40` | 27 | Read and correct the device option. |
| `0x00443D80` | 27 | Read and correct the channel-mode option. |
| `0x00443DC0` | 33 | Read and correct the volume option. |
| `0x00443E10` | 41 | Read a channel volume and clamp the result. |
| `0x00443E70` | 37 | Read and correct the voice-count option. |
| `0x00443ED0` | 36 | Read and correct the selection option. |
| `0x00443F30` | 25 | Read and correct the flag option. |
| `0x00443F90` | 33 | Map the device selection. |
| `0x00557210` | 66 | Map and apply the requested device mode. |
| `0x00557270` | 49 | Map and apply the channel mode. |
| `0x005572C0` | 100 | Calculate capacity and register four actual channels. |
| `0x00557340` | 13 | Forward the raw volume argument. |
| `0x004531F0` | 13 | Forward the first flag argument. |
| `0x00453200` | 13 | Forward the second flag argument. |
| `0x00453210` | 32 | Clamp and store the selection. |
| `0x004EF760` | 32 | Clamp and store the requested mode. |
| `0x004EFD10` | 32 | Clamp and store the channel mode. |
| `0x004EFC60` | 46 | Clamp capacity and reset the channel count. |
| `0x004EF940` | 145 | Register the actual channel fields. |
| `0x004EF9E0` | 34 | Register and store the special channel index. |
| `0x006C4AA0` | 13 | Forward the raw volume argument to its control. |
| `0x004548D0` | 10 | Store the actual low flag byte. |
| `0x004548E0` | 10 | Store the other low flag byte. |
| `0x004F37C0` | 68 | Clamp volume with the original x87 comparisons and raw final copy. |

Twenty-six complete data owners add 13,686 bytes.
The full channel owner at `0x00A68880` contains 256 packed records of 53 bytes, for 13,568 bytes.
The supporting producer at `0x004EE4F0` supplies the literal count and stride. It initializes both lists and the DWORD at record offset `0x30`.
The actual registrar checks the count against 256 and writes the terminal byte at offset `0x34`.
These producer and consumer operands prove the extent, not the address of adjacent storage.

The remaining owners preserve six option DWORDs, eight separate volume DWORDs, seven relative-volume floats, and the complete scale at `0x006F4A2C`.
They also preserve capacity, buffer override, two channel handles, the special channel index, channel mode, selection, and two flag bytes.
The source reuses the existing requested mode, channel count, channel gains, master volume, percentage scale, zero, one, and floating-point conversion provider.
It adds no duplicate owner or automatic initializer.

The eight volume DWORDs retain their native four-byte spacing. They do not form a newly inferred array owner.
The getter reads `0x0072D858` for index eight. Otherwise, it uses the original wrapped address calculation from `0x0072D83C`.
Indices seven and eight therefore select the same DWORD. The source adds no index guard and claims no storage extent for invalid indices.

The registrar writes the first field before its optional Windows-version call.
It reloads the channel count after that actual imported call, then selects the record for the remaining stores.
The source retains the buffer override, wrapped multiplication, full-width results, low-byte flag stores, and original store order.
The four channel registrations retain their actual arguments and handle stores.

Small assembly sections retain the original floating-point operations, raw argument copies, and tail-call boundaries.
The capacity calculation calls the canonical x87 conversion body. The gain products retain extended precision until each original float store.
The seven relative multipliers apply to channel indices zero through six. The separate final product writes channel 63.
The master-volume control retains its original NaN comparisons and raw final DWORD copy.

The script `.local/menus/audio-startup-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 1,181 raw bytes and all 367 Ghidra instruction boundaries and lengths against LLVM.
The supporting producer adds 246 raw bytes and 65 instruction boundaries to the evidence, not the recovered count.
The proof also checks complete data bytes, protection, layout, calling conventions, canonical providers, exact assembly sections, and compiled store order.
Both configurations retain the eight separate volume scalars in one ordinary writable section with native four-byte spacing.

The startup owners remain in the archive. The current Debug executable does not include this graph, so linked startup placement remains unexercised.
The existing gated Debug recovery and pixel checks pass. All six linked SafeSEH entries pass.

The native channel-list producer at `0x004EE4F0` remains supporting static evidence, not a recovered or replacement initializer.
No fixture supplies synthetic channel lists, devices, allocators, or Windows-version callbacks.
The actual startup graph and imported Windows-version branch remain unexecuted. These changes do not establish complete game startup or hardware behavior.

## Audio channel-list startup and lifetime

Ten complete bodies add 561 original instruction bytes. The menu count is now 459.
This graph recovers the previously supporting channel-list initializer, its startup and exit registration, and all disposal providers.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EE4E0` | `start_audio_channel_lists_004ee4e0` | 10 |
| `0x004EE4F0` | `initialize_audio_channel_lists_004ee4f0` | 246 |
| `0x004EE5F0` | `register_audio_channel_lists_exit_004ee5f0` | 12 |
| `0x004EE600` | `dispose_audio_channel_lists_004ee600` | 199 |
| `0x004F00A0` | `finalize_audio_channel_nodes_004f00a0` | 1 |
| `0x004F00D0` | `finalize_audio_channel_queue_004f00d0` | 1 |
| `0x004F00E0` | `initialize_audio_channel_queue_004f00e0` | 51 |
| `0x004EFD90` | `previous_audio_channel_node_004efd90` | 4 |
| `0x004F0040` | `release_audio_channel_reference_004f0040` | 22 |
| `0x004EFF70` | `return_audio_channel_node_004eff70` | 15 |

Four complete writable, zero-filled owners add 13,118 bytes.
The owner at `0x00FA2960` contains 64 twelve-byte nodes and a sixteen-byte descriptor, for 784 bytes.
Its producer stores `0x300` bytes and a twelve-byte stride, then terminates the final node before `0x00FA2C60`.
The owner at `0x00FA2C80` contains 1,026 twelve-byte nodes and a twenty-byte descriptor, for 12,332 bytes.
Its producer stores `0x3018` bytes and a twelve-byte stride. Its descriptor starts at `0x00FA5C98` and ends at `0x00FA5CAC`.

The separate once bytes at `0x00FA2959` and `0x00FA2C70` complete the owner total.
The initializers preserve other flag bits and retain the actual stride captures and reloads.
They initialize both lists in each of the existing 256 channel records. They leave the other channel fields and payload bytes untouched.
The native startup slot at `0x0071CE08` supplies a reference only. The source adds no partial startup table or automatic initializer.

The queue initializer retains separate head, tail, begin, byte count, and stride fields.
The queue return helper captures the old tail, stores the new tail, then links the old tail to the returned node.
It does not push the node onto a free-list head or clear additional fields.
Both finalizers preserve their proven one-byte native `RET` behavior. Their empty bodies are not unresolved stubs.
The compiler can emit an equivalent `RET 0` with zero stack cleanup.

Disposal visits all 256 records in reverse order. It processes each pending list before the active list.
The pending path captures the previous node, unlinks the current node, and releases its actual nullable payload reference.
It reloads the pool after that callback, returns the node through the actual queue helper, and decrements the reloaded count.
The active path retains both neighbor reloads, the captured count, and the original pool-head order.
It does not release active-node payloads, because the native body does not perform that operation.

Release compilation inlines the small disposal helpers and the queue initializer.
The private proof maps the compiled operands to the original list, pool, reference-count, and node fields.
It retains the standalone helper owners and checks the actual callback, subsequent pool reload, and ordered queue-tail stores.
Instruction order alone does not prove these field relationships.

The script `.local/menus/audio-channel-lifetime-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 561 raw bytes and all 191 Ghidra instruction boundaries and lengths against LLVM.
It also checks calling conventions, stack cleanup, canonical providers, unique owners, complete pool layouts, and zero-filled storage protection and extents.
The previous startup and audio proofs remain part of this proof chain.

The source retains the native unchecked behavior for corrupt list state and invalid pool descriptors.
No fixture supplies synthetic lists, pool links, payload callbacks, or exit registration.
This batch does not recover the actual voice allocation and channel reconciliation graph. Native startup, callbacks, and hardware behavior remain unexecuted.

## Audio voice allocation and channel reconciliation

Five complete bodies add 686 original instruction bytes. The menu count is now 464.
This graph supplies actual target distribution, buffer allocation, excess-buffer removal, and channel reconciliation.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EFA10` | `distribute_audio_channel_targets_004efa10` | 134 |
| `0x004EFAA0` | `allocate_audio_channel_buffer_004efaa0` | 270 |
| `0x004EFBB0` | `trim_audio_channel_buffers_004efbb0` | 166 |
| `0x004EFC90` | `reconcile_audio_channel_buffers_004efc90` | 98 |
| `0x004EFFC0` | `allocate_audio_channel_node_004effc0` | 18 |

Ghidra previously combined the trim helper and reconciliation entry into one noncontiguous body.
The native helper has its own stack frame and return. The reconciliation entry restores its stack before the tail call at `0x004EFCED`.
The corrected boundaries separate 166 helper bytes from 98 entry bytes. No recovered byte appears in both bodies.

Two complete writable owners add five bytes.
The byte at `0x0074842A` starts at one. The float at `0x00748438` retains raw bits `0x40400000`, which represent three.
The supporting profile constructor at `0x004EF8D0` binds that actual float address.
The source reuses the complete channel records, node pool, label, backend pointer, capacity, count, special channel, listener mode, and zero owner.

Target distribution retains the captured count and capacity, reverse record order, minimum request, and original signed comparisons.
All additions, differences, and address calculations retain native 32-bit wrap behavior.
The final adjustment supplies unused capacity to the first record. The source adds no count clamp or invalid-state correction.

Allocation selects the first channel with fewer active buffers than its target.
The read-ahead comparison retains the original x87 negative and unordered branches. Its keep branch reloads the raw scalar bits after the comparison.
The second stack argument retains the upper 24 bits from the buffer-byte field and the actual low flag byte.
The final argument uses only its proven low byte in a four-byte stack slot. The source makes no claim about its unspecified upper bits.

Complete raw factory, constructor, and buffer-open bodies support that final low-byte contract for all three native backends.
These supporting bodies do not add recovered functions or replacement backend providers.
The actual creation call retains its captured receiver and table. The mark call retains the original clear-before-call order.
After those callbacks, allocation reads the pool before the tail and retains the original node insertion order.

The source retains insertion of a node with a null buffer after native creation failure.
It also retains the native leak when buffer creation succeeds but the node pool has no free node.
Neither path adds a replacement buffer, release callback, or synthetic node.

Trimming retains the special-channel condition and captured tail across the actual deleting callback.
It reloads the count, both neighbors, and pool before the original unlink and free-head stores.
Reconciliation retains the initial active-count sum, backend-null capacity reset, and signed capacity comparisons.
The growth loop counts allocation attempts, not successful creations. It reloads capacity after each attempt.

The script `.local/menus/audio-reconcile-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 686 raw bytes and all 248 Ghidra instruction boundaries and lengths against LLVM.
Another 397 supporting instructions cover the profile binding and complete native consumers of the final callback argument.
The proof also checks complete data bytes, protection, typed calling conventions, stack cleanup, unique owners, x87 order, and compiled operand maps.
The readable orchestration uses source and compiled instruction evidence, not a whole-body byte-equivalence claim.

The complete allocation graph, native callbacks, and device behavior remain unexecuted.
No fixture supplies synthetic lists, backends, allocators, or replacement callbacks. The backend sections record the separate native implementations.

## Mode-one audio backend

Twenty complete bodies add 1,619 original instruction bytes. The menu count is now 484.
This graph supplies the actual mode-one backend factory, complete tables, device open and close paths, listener updates, and buffer creation and lifetime.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F4C00` | `start_backend_one_pool_004f4c00` | 10 |
| `0x004F4C10` | `initialize_backend_one_pool_004f4c10` | 76 |
| `0x004F4C60` | `register_backend_one_pool_exit_004f4c60` | 12 |
| `0x004F4C70` | `finalize_backend_one_pool_004f4c70` | 1 |
| `0x004F4C80` | `create_audio_backend_004f4c80` | 114 |
| `0x004F4D00` | `release_backend_one_004f4d00` | 54 |
| `0x004F4D40` | `dispose_backend_one_004f4d40` | 11 |
| `0x004F4D50` | `allocate_backend_one_004f4d50` | 27 |
| `0x004F4D70` | `free_backend_one_004f4d70` | 18 |
| `0x004F4D90` | `create_backend_one_buffer_004f4d90` | 82 |
| `0x004F4DF0` | `update_backend_one_listener_004f4df0` | 379 |
| `0x004F4F70` | `commit_backend_one_listener_004f4f70` | 16 |
| `0x004F4F80` | `open_backend_one_004f4f80` | 419 |
| `0x004F5130` | `close_backend_one_004f5130` | 87 |
| `0x004F5190` | `set_backend_one_format_004f5190` | 151 |
| `0x004F5230` | `destroy_backend_one_004f5230` | 32 |
| `0x004F5250` | `initialize_backend_one_buffer_004f5250` | 57 |
| `0x004F5290` | `allocate_backend_one_buffer_004f5290` | 23 |
| `0x004F52B0` | `free_backend_one_buffer_004f52b0` | 18 |
| `0x004F52D0` | `destroy_backend_one_buffer_004f52d0` | 32 |

Nine complete owners add 148 bytes.
The object pool at `0x00ACC9EC` contains a twenty-byte descriptor and two four-byte entries, for 28 bytes.
The native producer proves the eight-byte entry span and four-byte stride. Its allocator retains the final entry as a sentinel.
The sound, primary buffer, listener, current backend, and reference count occupy separate DWORD owners at `0x00ACCA08` through `0x00ACCA18`.
The applied-volume owner at `0x00748510` retains float bits `0x3F800000`.

The complete backend table at `0x006F3D34` contains five slots in twenty bytes.
The complete buffer table at `0x006F3D48` contains nineteen slots in 76 bytes.
The new buffer table supplies its actual deleting method and reuses all eighteen inherited providers.
Neither table creates additional recovered copies of those providers.
The native startup slot at `0x0071CE44` supplies a reference only, not a partial table owner or automatic initializer.

Buffer allocation and return use the existing complete pool at `0x00F9DDF0`. This graph adds no second buffer pool or replacement allocator.
The constructor retains all six raw DWORD arguments, then uses the canonical native constructor and its proven low-byte arguments.
Buffer creation retains the actual native-pointer DWORD check and deleting callback after native creation failure.
The backend finalizer preserves its proven one-byte `RET` behavior. It is not an unresolved stub.

Device creation uses the actual canonical provider at `0x0061B830`, not the mode-two factory or a substitute backend.
Open retains the native signed HRESULT checks, capability flag, cooperative level, primary descriptor, format call, and play call.
It retains the original publication order, default sample-rate limits, interface query, and unchecked listener call after that query.
Close captures each receiver, reloads the primary receiver after stop, and retains the original release and clear order.

Listener updates retain the separate mode queries, shared matrix, raw pose copies, axis changes, and native receiver reloads.
The volume path retains its live x87 comparison, original parity condition, captured table, reloaded receiver, and raw applied-volume copy.
The graph adds no host math substitute, replacement native interface, or runtime fixture.
Device startup, native callbacks, and hardware behavior remain unexecuted. The next section records the separate mode-three recovery.

The script `.local/menus/audio-backend-one-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 1,619 original bytes and all 538 Ghidra instruction boundaries and lengths against LLVM.
The proof checks typed calling conventions, stack cleanup, canonical providers, complete tables, owner extents, protection, initial bytes, and unique archive definitions.
Four zero alignment bytes after the current backend table do not increase its native owner size.

The listener proof maps both exclusive native velocity loads to the current common load from the selected vector's Y component.
It checks the transformed-output offset, compiled load operands, and remaining ordered x87 operations.
Manual readback also checks raw argument copies, captured tables, receiver reloads, native SDK paths, and applied-volume stores.
These checks establish control-flow and operand correspondence, not whole-body instruction equivalence.

## Mode-three audio backend

Twenty-two complete bodies add 2,031 original instruction bytes. The menu count is now 506.
This graph supplies the remaining backend factory, device lifetime, listener updates, native buffer creation, and actual property methods.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F4380` | `start_backend_three_pool_004f4380` | 10 |
| `0x004F4390` | `initialize_backend_three_pool_004f4390` | 76 |
| `0x004F43E0` | `register_backend_three_pool_exit_004f43e0` | 12 |
| `0x004F43F0` | `finalize_backend_three_pool_004f43f0` | 1 |
| `0x004F4400` | `create_audio_backend_004f4400` | 114 |
| `0x004F4480` | `release_backend_three_004f4480` | 54 |
| `0x004F44C0` | `dispose_backend_three_004f44c0` | 11 |
| `0x004F44D0` | `allocate_backend_three_004f44d0` | 27 |
| `0x004F44F0` | `free_backend_three_004f44f0` | 18 |
| `0x004F4510` | `create_backend_three_buffer_004f4510` | 82 |
| `0x004F4570` | `update_backend_three_listener_004f4570` | 379 |
| `0x004F46F0` | `commit_backend_three_listener_004f46f0` | 16 |
| `0x004F4700` | `open_backend_three_004f4700` | 494 |
| `0x004F48F0` | `close_backend_three_004f48f0` | 92 |
| `0x004F4950` | `set_backend_three_format_004f4950` | 151 |
| `0x004F49F0` | `destroy_backend_three_004f49f0` | 32 |
| `0x004F4A10` | `initialize_backend_three_buffer_004f4a10` | 141 |
| `0x004F4AA0` | `allocate_backend_three_buffer_004f4aa0` | 23 |
| `0x004F4AC0` | `free_backend_three_buffer_004f4ac0` | 18 |
| `0x004F4AE0` | `set_backend_three_gain_004f4ae0` | 79 |
| `0x004F4B30` | `prepare_backend_three_properties_004f4b30` | 169 |
| `0x004F4BE0` | `destroy_backend_three_buffer_004f4be0` | 32 |

Fifteen complete owners add 232 bytes.
The native producer at `0x004F4390` proves the 28-byte pool at `0x00ACC9BC`, including its twenty-byte descriptor and eight-byte entry span.
The allocator retains the final four-byte entry as a sentinel.
Five separate DWORD owners at `0x00ACC9D8` through `0x00ACC9E8` hold the sound, primary buffer, listener, current backend, and reference count.
The applied-volume float at `0x0074850C` retains bits `0x3F800000` and its native writable protection.

The readonly backend table at `0x006F3CD4` contains five slots in twenty bytes.
The readonly buffer table at `0x006F3CE8` contains nineteen slots in 76 bytes.
The buffer table supplies its actual deleting method and two property overrides. It reuses the other sixteen canonical providers.
The startup slot at `0x0071CE40` supplies a reference only, not a partial table owner or automatic initializer.
The finalizer retains its proven one-byte `RET` behavior.

Five complete readonly GUID owners occupy sixteen bytes each at `0x006FAAA0`, `0x006FAAB0`, `0x006FAAE0`, `0x006FB1B0`, and `0x006FB240`.
Native COM calls consume these complete interface, class, and property identifiers.
The readonly float at `0x006ED6E4` retains bits `0xC61C4000` for the actual gain scale.
The existing sound and listener identifiers, shared matrix, unit float, integer conversion, and complete buffer pool remain canonical providers.

Open retains both actual class identifiers, the original COM calls, and the exact zero-result condition for device initialization.
It passes the actual twenty-byte legacy descriptor, not the larger current SDK descriptor.
The source retains the ignored format result, original publication order, default sample-rate limits, and unchecked listener call after its interface query.
Failure paths retain their actual releases and incomplete COM balance. Close retains the original release order and final `CoUninitialize` call.

The buffer constructor captures the native pointer before the derived-table store, then uses the actual interface query and property-support call.
Its support flag retains the signed result condition and mask `0x02`.
The gain method retains the live x87 calculation, canonical integer conversion, captured property receiver, and actual property write.
The preparation method retains its original property calls, receiver reloads, ignored results, and release behavior.
It returns the actual low-byte success value for a nonnull native buffer, including interface-query failure.

Listener updates retain the native axis operands, separate mode queries, raw pose copies, receiver reloads, and live x87 volume comparison.
Buffer creation retains all six raw DWORD arguments, the proven low-byte constructor inputs, and the native failure callback.
No fixture supplies a synthetic device, callback, allocator, table, or storage owner.
The original executable, startup initializers, native callbacks, and hardware behavior remain unexecuted.

The script `.local/menus/audio-backend-three-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 2,031 original bytes and all 685 Ghidra instruction boundaries and lengths against LLVM.
The proof checks complete owner bytes, native protection, table providers, address uniqueness, typed calling conventions, stack cleanup, and canonical archive definitions.
It also checks ordered x87 operations and compiled operands for the legacy descriptor, HRESULT branches, raw float arguments, property payloads, and receiver reloads.
The listener proof retains the explicit transformed-output map for its two exclusive native velocity loads.
These static checks do not establish startup or device runtime closure.

## Startup sound resources

Two complete bodies add 516 original instruction bytes. The menu count is now 508.
The loader at `0x00593AD0` occupies 481 bytes. The release method at `0x00593CC0` occupies 35 bytes.
They connect the existing startup bank loop to the actual sample-resource factory and deleting callback.

The loader's sole native caller iterates through indices zero through forty.
The native release loop starts at forty and includes zero.
These complete consumers prove the 41-entry descriptor table and 41 resource pointers, not an inferred span between nearby objects.
The readonly table at `0x006F6B28` contains 41 packed nine-byte descriptors, for 369 bytes.
Each descriptor retains its filename pointer, one-byte option, and unaligned four-byte scale bits.

The writable zero-storage array at `0x00D8C358` contains 41 pointers, for 164 bytes.
The writable DWORD at `0x00D8C3FC` retains the actual variant input and its zero initial state.
The native profile binding at `0x00593A60` supports that DWORD owner but remains separate recovery work.
Forty complete writable filename strings add 328 bytes. Nine complete writable directory, suffix, variant, and fallback strings add 55 bytes.
All 52 complete owners total 920 bytes and retain their native protection.

Descriptor eleven points to the actual empty-name target at `0x00D8C400`.
The full reference audit does not prove that target's complete storage extent.
It remains an unsized external declaration, without an initializer or substitute string owner.
The adjacent profile-description target at `0x00D8C401` supplies no additional owner or inferred bound.
This unresolved storage boundary prevents a startup runtime-closure claim.

The loader preserves unchecked wrapped index arithmetic and success after an empty filename clears its resource slot.
It uses the canonical home-directory, directory-change, bounded-copy, and sample-resource providers.
Indices twenty through thirty-one retain their actual variant selection and fallback filename.
The scale reaches the factory as unchanged float bits. The option uses the original zero-extended byte in a four-byte argument slot.

Direct factory success clears the resource's DWORD reference count at offset four.
Fallback success does not perform that clear. The source retains this native difference.
Release retains the captured resource and deleting callback before it clears the array slot.
The graph supplies no replacement file reader, allocator, device, callback, or runtime fixture.
File access, bank construction, and playback remain unexecuted.

The DirectSound provider at `0x0061B830` already retains its complete six-byte native import jump through `0x006E9030`.
The import binds `dsound.dll!DirectSoundCreate`. It has no separate game-owned module loader or procedure table to recover.
This batch does not add another provider, module owner, or function count for that existing boundary.

The script `.local/menus/audio-resource-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 516 original bytes and all 156 Ghidra instruction boundaries and lengths against LLVM.
It also checks complete native callers, table relocations, literal bytes, owner extents, protection, address uniqueness, typed calling conventions, and compiled operand maps.
Both compiled factory paths preserve the raw scale bits and zero-extended option byte.
The compiled release path retains the captured receiver and callback-before-clear order.
The proof does not replace the unresolved empty-name owner or establish startup runtime closure.

## Sound variant profile producer

Four complete bodies add 99 original instruction bytes. The menu count is now 512.
This graph supplies the actual profile producer and lifetime for the existing sound-variant DWORD input.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x00593A50` | `start_sound_variant_profile_00593a50` | 10 |
| `0x00593A60` | `initialize_sound_variant_profile_00593a60` | 67 |
| `0x00593AB0` | `register_sound_variant_profile_exit_00593ab0` | 12 |
| `0x00593AC0` | `destroy_sound_variant_profile_00593ac0` | 10 |

Three complete owners add 71 bytes.
The profile at `0x00D8C328` uses the canonical 46-byte `SeriesIntegerProfile` layout and its native zero-storage state.
The complete base constructor writes through offset `0x21`. The derived producer stores the destination, default DWORD, and current DWORD at offsets `0x22`, `0x26`, and `0x2A`.
These producers prove the complete object extent, not an inferred gap before the next owner.

The writable key at `0x00750B74` contains nineteen bytes for `interpolationValue`, including its terminator.
The writable section at `0x00750B88` contains six bytes for `Sound`, including its terminator.

Initialization calls the actual native profile constructor before it reads the existing variant DWORD at `0x00D8C3FC`.
It captures that DWORD once, then stores the destination pointer and both unchanged value snapshots.
The canonical thirteen-slot integer-profile table at `0x006EC710` replaces the base table last.
This graph adds no duplicate table or variant-value owner.

The startup method returns the actual exit-registration status.
The exit callback calls the actual profile destructor. Its source is not a no-operation replacement.
The original startup slot at `0x0071DDCC` supplies a reference only, not an automatic initializer or partial table owner.
The graph adds no fixture or simulated profile registration.

The description target at `0x00D8C401` remains a genuine unsized external declaration without a guessed extent or initializer.
The empty filename target at `0x00D8C400` remains unchanged and unresolved.
Profile registration, file access, startup, and the larger bank-resource class graph remain unexecuted.

The script `.local/menus/audio-variant-profile-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 99 original bytes and all 22 Ghidra instruction boundaries and lengths against LLVM.
It also checks complete data bytes, protection, owner extents, address uniqueness, calling conventions, and compiled field-store order.
The canonical integer-profile table retains all thirteen native targets through static readonly relocations and actual typed linker aliases.
The supporting native base constructor proves the complete 34-byte base layout and its six stack arguments.
These static checks do not establish startup runtime closure.

## Sound bank pool startup and lifetime

Ten complete bodies add 197 original instruction bytes. The menu count is now 522.
This graph supplies the native pool for both bank-construction paths at `0x004EA990`.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EA770` | `start_sound_bank_pool_004ea770` | 10 |
| `0x004EA780` | `initialize_sound_bank_pool_004ea780` | 76 |
| `0x004EA7D0` | `register_sound_bank_pool_exit_004ea7d0` | 12 |
| `0x004EA7E0` | `finalize_sound_bank_pool_004ea7e0` | 1 |
| `0x004EA7F0` | `start_sound_bank_pool_binding_004ea7f0` | 5 |
| `0x004EA800` | `bind_sound_bank_pool_004ea800` | 11 |
| `0x004ECBC0` | `allocate_sound_bank_zero_004ecbc0` | 23 |
| `0x004ECBE0` | `free_sound_bank_zero_004ecbe0` | 18 |
| `0x004ECE40` | `allocate_sound_bank_one_004ece40` | 23 |
| `0x004ECE60` | `free_sound_bank_one_004ece60` | 18 |

Three complete writable zero-storage owners add 640,160 bytes.
The five-DWORD descriptor at `0x009AF310` occupies twenty bytes.
The entries at `0x009AF324` contain 322 complete slots of `0x7C4` bytes, for 640,136 bytes.
The bound descriptor pointer at `0x00A4B7AC` occupies four bytes.
The producer's stride and terminal comparison prove the full slot count. Adjacency alone does not define these owners.

Initialization writes every slot's next pointer and makes the final pointer null.
It retains the native stride reload after each pointer store and the final read of the descriptor's begin pointer.
Allocation captures the descriptor, first pointer, and last pointer before it compares the two pointers.
The final slot remains a sentinel, so the initial pool supplies 321 allocations, not 322.
Free writes the descriptor's last pointer before it links the captured old tail. It does not add a null-pointer store.

Both native allocation callers supply an unused full-DWORD size argument.
Both native deleting callers supply the entry pointer and a size DWORD, then clear eight argument bytes from the stack.
The recovered declarations retain these argument contracts and the original caller-owned stack cleanup.
The startup wrapper returns the actual exit-registration status.
The empty exit callback preserves the complete native one-byte `RET` body, not a substitute for unknown cleanup.

The original startup slots supply references only. This graph adds no automatic initializer or partial startup-table owner.
Bank constructors, deleting methods, file access, and actual startup remain unexecuted.
The graph adds no allocator substitute, synthetic list, device provider, or runtime fixture.

The script `.local/menus/audio-bank-pool-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 197 original bytes and all 59 Ghidra instruction boundaries and lengths against LLVM.
It also checks complete owner extents, native protection, address uniqueness, calling conventions, compiled pointer operations, and archive definitions.
The full native factory and both deleting callers supply the supporting size-argument evidence.
Release retains the final slot address in a register, with the same result as the native final-stride subtraction.
Its callback's `RET 0` preserves the native `RET` stack behavior without an added cleanup action.

## Sound bank factory and class lifetime

Twelve complete bodies add 1,680 original instruction bytes. The menu count is now 534.
This graph supplies the actual bank factory, both constructors, and their direct lifetime providers.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EA810` | `initialize_sound_bank_base_004ea810` | 267 |
| `0x004EA920` | `destroy_sound_bank_resource_004ea920` | 98 |
| `0x004EA990` | `create_sound_bank_resource_004ea990` | 85 |
| `0x004EC250` | `classify_sound_bank_route_004ec250` | 68 |
| `0x004EC2A0` | `finish_sound_bank_base_004ec2a0` | 15 |
| `0x004EC2B0` | `initialize_sound_bank_zero_004ec2b0` | 637 |
| `0x004ECC20` | `initialize_sound_bank_one_004ecc20` | 313 |
| `0x004ECEA0` | `sound_bank_unit_scale_004ecea0` | 7 |
| `0x004ECEB0` | `delete_sound_bank_base_004eceb0` | 34 |
| `0x004ECF30` | `delete_sound_bank_zero_004ecf30` | 35 |
| `0x004ECF60` | `delete_sound_bank_one_004ecf60` | 35 |
| `0x004F0270` | `unlink_sound_bank_resource_004f0270` | 86 |

This graph adds no data owners.
It reuses the complete native bank pool and the canonical voice constructor, voice table, memory-release provider, and unit-float constant.
The shared header `sound_bank_layout.h` retains the reader's exact packed bank, sample, and buffer layouts.
The resource layout retains its proven `0x7C4`-byte allocation extent without a replacement initializer for untouched fields.

The factory selects only the native zero and one paths. Unsupported kinds and failed allocations return null.
An absent clone result does not cancel construction or add a failure branch.

Class zero reads `value_a4` after the clone callback. Class one checks that field before the callback.
Class zero captures the second-pass kind before both route-predicate calls.
Both constructors retain unchecked sample counts and wrapped bucket-address arithmetic.

The route predicate returns the original DWORD, not a Boolean approximation.
Its result retains the upper twenty-four bits of the last sample value and the native low-byte comparison result.
Both constructors test only that low byte.
The terminal output method stores the exact unit-float DWORD and returns a full zero DWORD with twenty-four bytes of stack cleanup.
The scale method retains the native single-precision x87 load from the canonical readonly constant at `0x006E97D8`.

Destruction captures the parent before it installs the base table.
It retains the native parent-delete or unlink branch, then releases each captured child before it clears that child slot.
It restores the canonical voice table last.
The unlink method retains the actual list at offset eight and the count at offset `0x18`, without a guessed parent capacity.
Its wrapped byte count controls the forward DWORD copy, including zero-word overflow cases.
The deleting wrappers inspect the native flag byte, use the actual memory-release or pool provider, and return the captured receiver.

This factory batch initially retained three unsized external table views.
The next bank-control batch proves their complete readonly extents and supplies the actual table owners.
Five playback methods remain unresolved.
No bank constructor, file access, original executable, original DLL, or startup fixture runs during this recovery.

The script `.local/menus/audio-bank-class-static.ps1` passes with `-Configuration Debug` and `-Configuration Release` against current primary objects and archives.
It checks all 1,680 original bytes and all 517 Ghidra instruction boundaries and lengths against LLVM.
It also checks typed calling conventions, stack cleanup, callback receivers, field reloads, bucket-address equations, x87 width, and unique archive definitions.
The reader regression compares the shared layouts and unchanged bodies with checkpoint `3b565d1390f6a139ef7a0dec8a1344e9b5bdfc2f`.
It retains the reader's complete compiled switch cases and suffix data, without a first-label cutoff.
These checks do not replace unresolved playback methods or establish startup runtime closure.

### Shared parent append boundary

The [paired parent-record capture](networking.md#native-parent-record-allocation-and-append) now checks the complete 26-byte append target `004F0250`.
The existing raw parent accesses supply layout context without a new owner or bounded array type.
Its signed count guard accepts negative values, and its indexed store precedes a fresh count read.
The checked RET-four closes the selected child's ordinary public cleanup, but memory aliases still affect the actual return word.

The private source-readiness note is `.local/menus/shared-parent-append-readiness-v1/SOURCE-READINESS.md`.
Its SHA-256 is `50e4aa71f53bcaa222199cc6d51eb7b4d1775a52a427e27b000bb80c8d889fd6`.
Independent readiness review supports the first raw-layout C++ hypothesis, not a recovered source implementation.
Exact public-home timing, register residue, comparison carry, fault states, and aliases remain required compiler gates.
No source count, canonical declaration, caller, or build configuration changes.

The [allocator and constructor capture](networking.md#native-parent-record-allocator-and-constructor) adds 69 original bytes and 22 checked instructions.
Constructor RET-four closes the allocation wrapper's ordinary nonzero cleanup without protecting actual return words from aliases.
Its table-last stores and unwritten homes remain separate from the existing sound-bank resource layout.
No new parent-record owner, source signature, implementation, or recovery credit follows.

The [table target and direct providers](networking.md#native-parent-table-target-and-direct-providers) now add 84 checked bytes and thirty instructions.
The wrapper reads its flag byte after detach and uses explicit cleanup after the pool provider's bare return.
Detach retains signed-positive iteration without an inferred four-child bound.
The first actual result passes root and independent byte, graph, identity, and terminal checks.
No readable implementation or menu replacement qualifies from this capture alone.

### First parent-pool publisher source proposal

The private candidate expresses accepted publisher `004F01C0` as one volatile assignment with two undefined address anchors.
It reuses the existing separate-pool publisher pattern without a storage definition, new owner, assembly body, or source interface expansion.
The folder is `.local/menus/parent-record-pool-publish-readable-v1`.
Root and independent source-readiness review support a first fixed compiler check, not source qualification.
The independent review has SHA-256 `fca22652722c54bd04f6ed71b8bda3986864416fce52b4626eec7c5ac08d6a0f`.

The first fixed Debug/Release pair now compiles successfully, with one eleven-byte executable section in each object.
Both genuine DIR32 records bind the undefined parent slot and header at offsets two and six, with zero addends.
The receipt is `.local/menus/parent-record-pool-publish-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `28b7e3e4c07a790a7131503168996d04071e009d7f394174869561767edae82b`.
Root checks 145 unchanged driver records, fourteen outputs, eight packet records, exact commands, environment projection, and zero terminals.

Independent first-result review agrees with the complete code and genuine relocations and retains both whole objects without metadata normalization.
Its SHA-256 is `0a4d42d48d0d22550fbd95c8dd07395855a05326f6e7781a8e522cb15da256ef`.
No canonical source, CMake item, caller, recovery count, or component qualification changes.

### Private parent-publisher object qualification

The first complete-object inspection passes for both private configurations.
The receipt is `.local/menus/parent-record-pool-publish-compile-v1/inspection-v1/inspection-01.json`.
Its SHA-256 is `86f707c726711083d14e3267aed8d42413d49d031499b7885737b5a3e236bb56`.
All 173 current full-identity records agree, including the actual manifest.
Root independently reparses both complete objects and reproduces all 57 rejection controls per configuration.

Each object retains ten contiguous physical regions, five sections, fifteen physical symbol slots, all metadata, and the genuine parent relocations.
No timestamp, checksum, auxiliary record, symbol, string, or relocation receives normalization.
Independent actual inspection review agrees with those complete objects, identities, native bindings, and ordered control lists.
Its SHA-256 is `38477952efee1ab0407e44cecc1d52f7262c2af6aba5c5276c83d7f658a97e96`.
The result qualifies the bounded private pair, not normal adoption, storage ownership, complete metadata semantics, final binding, or a drop-in component.

### First shared-parent append source proposal rejected

The first private readable hypothesis compiles in both fixed configurations without diagnostics.
The compiler receipt has SHA-256 `ffed1bf93643bf05be6d9c4895f543a04435b0454e165ef63cd12b3a0df92cdb`.
The raw whole-object observation is `.local/menus/shared-parent-append-compile-v1/inspection-01.json`.
Its SHA-256 is `b869545be059c1165b90fb3e2fc5b728a00f9f2dff2eadbf82e1bfe779abbd57`.
All 519 observer identities remain current, and both complete objects reparse through the existing pure readers.

Each public body contains 31 bytes and eleven instructions, versus native 26 bytes and nine instructions.
Both fail the unchanged register and fault-state gate.
The emitted code holds the initial count in EDX and the public word in EAX, opposite the native indexed-store packet.
Its skip route loses incoming EDX, and its append route retains the initial count instead of the public word in EDX.
The extra skip MOV and separate RET also fail the complete native byte gate.

Ordinary counts, ordered stores, the late public-home read, fresh count reread, INC flags, comparison carry, ECX, and RET-four agree.
Neither body adds a frame, save, helper, or stack write.
Those matches do not repair the rejecting register residues or intermediate fault states.
Root, author review, and independent review retain the complete eleven-row partition and both whole objects.
No source variant, compiler retry, canonical adoption, inventory credit, or complete replacement follows.

## Sound bank control and virtual tables

Fifteen complete bodies add 1,167 original instruction bytes. The menu count is now 549.
This graph supplies child control, bucket selection, cloning, and metric methods for the actual bank classes.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EB160` | `reset_sound_bank_children_004eb160` | 43 |
| `0x004EB190` | `sound_bank_sentinel_004eb190` | 4 |
| `0x004EB1A0` | `select_sound_bank_buckets_004eb1a0` | 192 |
| `0x004EB470` | `sound_bank_active_004eb470` | 77 |
| `0x004EB4C0` | `sound_bank_enabled_004eb4c0` | 3 |
| `0x004EC020` | `forward_sound_bank_value_004ec020` | 327 |
| `0x004EC170` | `sound_bank_child_metric_004ec170` | 220 |
| `0x004ECC00` | `clone_sound_bank_zero_004ecc00` | 19 |
| `0x004ECB70` | `sound_bank_zero_rate_004ecb70` | 38 |
| `0x004ECBA0` | `sound_bank_zero_blend_004ecba0` | 25 |
| `0x004EC610` | `sound_bank_zero_metric_004ec610` | 47 |
| `0x004ECE80` | `clone_sound_bank_one_004ece80` | 19 |
| `0x004ECDB0` | `sound_bank_one_rate_004ecdb0` | 41 |
| `0x004ECDE0` | `sound_bank_one_blend_004ecde0` | 93 |
| `0x004F03D0` | `sound_bank_parent_metric_004f03d0` | 19 |

Three complete readonly owners add 180 bytes. Each table contains fifteen actual method pointers.

| Address | Whole owner | Bytes |
| --- | --- | ---: |
| `0x006F38FC` | `sound_bank_base_table_006f38fc[15]` | 60 |
| `0x006F396C` | `sound_bank_zero_table_006f396c[15]` | 60 |
| `0x006F39B0` | `sound_bank_one_table_006f39b0[15]` | 60 |

The constructors establish the three table identities.
Calls at `0x004EB932` and `0x004EC8FE` dispatch through slot fourteen with six stack arguments.
Independent next objects establish exact ends: the canonical wave table, an eight-byte double, and a four-byte float.
The double consumers are `0x004EC7B3` and `0x004ECA76`. The float consumer is `0x004ECFDC`.
Thus, adjacency alone does not define these table bounds.

All forty-five entries use actual native targets and static method relocations.
The current table section is readonly, with no executable code, zero-storage owner, or dynamic initializer.
The source reuses canonical methods and constants without duplicate address owners.
The table entries reuse the canonical pure-call provider from the graphics lifetime graph.

The sentinel returns a full `0xFFFFFFFF` DWORD. The active and enabled methods return only the native low byte.
The selector retains both flag-byte reads and all twelve count-before-pointer stores.
Forwarding retains unchecked indices, raw DWORD arguments, captured child receivers, and second-bucket reads after the first callbacks.
Both clone methods capture the key before the bank pointer, then call the actual factory.

The metric methods retain native x87 instructions where C++ can change extended precision or tail-return behavior.
Their checks compare every compiled instruction, operand, branch destination, and canonical relocation with the native body.
The blend method retains its non-popping float store and its live extended return value on the direct-return branches.
Its parent branch instead uses the rounded float local, as the native body requires.
The status-word branches retain native negative and unordered behavior.

This stage retained five undefined playback methods: `0x004EB260`, `0x004EBE10`, `0x004EC530`, `0x004EC640`, and `0x004ECD60`.
The next control batch supplies the first two methods and their actual transition dependencies.
This batch adds no guessed scratch owner, MMX approximation, fake callback, startup call, or runtime fixture.
No original executable or DLL runs. Actual bank playback and startup remain unexecuted.

The private script `.local/menus/audio-bank-virtuals-static.ps1` passes both primary configurations with `-Configuration Debug` and `-Configuration Release`.
It checks all 1,167 original bytes and all 383 Ghidra instruction boundaries and lengths against LLVM.
It also checks current calling conventions, argument cleanup, full table storage, static relocations, operand order, x87 widths, and unique archive definitions.
Both current configurations retain all thirty-six x87 operations.
The inherited checks retain the complete factory, pool, shared layout, and unchanged-reader evidence.

## Sound bank weight and finish control

Six complete bodies add 2,031 original instruction bytes. The menu count is now 555.
This graph connects bank weights and finish handling to the actual curve and parent-transition providers.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EB260` | `update_sound_bank_weights_004eb260` | 524 |
| `0x004EBE10` | `finish_sound_bank_voice_004ebe10` | 522 |
| `0x004E9CE0` | `evaluate_sound_buffer_curve_004e9ce0` | 44 |
| `0x004EEBF0` | `sound_bank_time_004eebf0` | 7 |
| `0x004F02D0` | `transition_sound_bank_parent_004f02d0` | 239 |
| `0x004EAEA0` | `transition_sound_bank_children_004eaea0` | 695 |

One complete readonly scalar adds four bytes at `0x006EA480`.
The native float addition at `0x004EB40A` proves its width. Its raw bits are `0x3727C5AC`.
The code reuses the canonical interrupt counter, unit and zero floats, zero double, and half double.
It adds no duplicate owner for those providers.

Weight updates retain the native signed tick difference, thirteen-byte channel stride, and unchecked sample indices.
The non-popping float stores retain the live extended x87 values for the next comparisons and additions.
Both curve callbacks retain their low-byte results and the actual point-output stack locations.
The code reloads the selected sample after the callbacks and reads the live bucket count at each loop boundary.
Normalization retains its native float store before the second loop.

The curve bridge forwards all three original stack arguments through the actual decoder table.
Its absent-decoder path writes the exact unit-float DWORD and returns only a zero low byte.
The time getter loads the native eight-byte timestamp through a genuine unsized external view at `0x00A6C238`.
This load does not prove a complete clock owner or supply a replacement timestamp initializer.

Finish handling captures the parent before any child callback.
Mode zero retains the first count across the second-bucket callbacks. Mode one reloads its first count after those callbacks.
The callback compares the full returned DWORD with the original argument.
Mode two reads each child before the corresponding sample field and retains the unchecked native loop count.
The unmatched owned-parent path retains the flag clear, double timestamp store, and actual state-transition call.

Parent transitions retain the original timestamp comparisons, unordered branches, state stores, and child callback order.
Explicit case branches replace only the private four-entry jump table at `0x004F03C0`.
The proof checks all four original targets and the complete unsigned case partition. This replacement adds no table owner.
Child transitions capture each destination table before the source metric callback and its live extended subtraction from one.
They retain the original receiver captures, bucket-boundary reloads, and absence of added null guards.

This control stage retained the unresolved playback methods at `0x004EC530`, `0x004EC640`, and `0x004ECD60`.
The next PCM batch supplies those bodies and their actual mixer and import providers.
This batch adds no guessed scratch owner, approximate mixer, fake clock, replacement callback, or runtime fixture.
No original executable or DLL runs. Actual playback and startup remain unexecuted.

The private raw script `.local/menus/audio-bank-playback-raw.ps1` checks all 2,031 bytes and all 623 Ghidra boundaries and lengths against LLVM.
The current proof `.local/menus/audio-bank-playback-static.ps1` passes with `-Configuration Debug` and `-Configuration Release`.
It includes the complete earlier table, factory, pool, layout, and reader checks.
It checks current instruction operands, calling conventions, stack cleanup, captures, scalar storage, native constants, and archive definitions.

The original graph contains sixty-six x87 operations. Both current configurations contain sixty-five.
The finish method shares one timestamp-store block across two modes, instead of two exclusive native blocks.
Every executed path still rounds once to a double, then copies the raw bits without another conversion.

## Sound bank PCM playback graph

Thirteen complete bodies add 3,942 original instruction bytes. The menu count is now 568.
This graph supplies the three remaining bank playback methods, their shared mixers, six PCM leaves, and the actual capability-import bridge.
PCM means pulse-code modulation, the native integer sample format. MMX names the processor instructions that handle packed samples.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EC530` | `process_sound_bank_zero_004ec530` | 221 |
| `0x004EC640` | `render_sound_bank_zero_004ec640` | 654 |
| `0x004ECD60` | `process_sound_bank_one_004ecd60` | 74 |
| `0x004EB4D0` | `mix_sound_bank_primary_004eb4d0` | 1,168 |
| `0x004EC8D0` | `mix_sound_bank_zero_phase_004ec8d0` | 150 |
| `0x004EC970` | `mix_sound_bank_one_phase_004ec970` | 505 |
| `0x004EB960` | `copy_sound_pcm_004eb960` | 172 |
| `0x004EBA10` | `copy_sound_pcm_stereo_mono_004eba10` | 205 |
| `0x004EBAE0` | `copy_sound_pcm_mono_stereo_004ebae0` | 74 |
| `0x004EBB30` | `add_sound_pcm_004ebb30` | 269 |
| `0x004EBC40` | `add_sound_pcm_stereo_mono_004ebc40` | 370 |
| `0x004EBDC0` | `add_sound_pcm_mono_stereo_004ebdc0` | 74 |
| `0x005CFEA6` | `sound_mmx_available_005cfea6` | 6 |

This batch adds zero data owners.
Five readonly views retain the actual scalar references, without inferred object bounds or replacement literals.

| Native address | Referenced bytes | Raw bits |
| --- | ---: | --- |
| `0x006EA504` | 4 | `0x3F19999A` |
| `0x006F3964` | 4 | `0x40200001` |
| `0x006F3968` | 4 | `0x46FFFE00` |
| `0x006F39A8` | 8 | `0x3FEFFF2E48E8A71E` |
| `0x006EF6D8` | 8 | `0x3F1A36E2EB1C432D` |

These spans establish the referenced bits and native readonly protection, not complete owner extents.
The scratch anchors at `0x00997C10`, `0x009A3790`, and `0x00A4B7B0` also remain genuine unsized undefined views.
No inferred 48,000-byte arrays, partial storage owners, or substitute initializers enter the source.
The clock retains its earlier unsized external view.

Both C++ process wrappers retain the native unsigned 12,000-frame limit and full options DWORD.
Mode zero reloads the parent after its first mixer call and retains wrapped output-address and remaining-count arithmetic.
The owned-parent path reloads the parent before it writes the two actual result counters.
The class-one wrapper returns the requested frame count, not a substitute mixer result.

The shared mixers retain native x87 precision, float-store boundaries, callback receiver captures, and table reloads.
Their original low-byte tests and full-register argument pushes remain unchanged.
The code retains raw forward copies and zero stores, rather than host memory helpers with different overlap behavior.
Every native instruction block retains code after earlier returns, including all late failure paths.

The six PCM leaves retain actual fixed-point conversion, signed shifts, packed products, saturation, and wrapped word additions.
They reuse the canonical `ftol_006c5018` provider and preserve the native `EMMS` instructions.
The code also retains the original tail-path register behavior, including MMX register reuse that appears inconsistent with the main loop.
It does not initialize extra vector registers, repair those paths, or replace them with an approximate scalar algorithm.

The capability bridge retains the actual `rts.dll` import named `mmxOk` at import slot `0x006E953C`.
Static evidence from the DLL's complete getter at `0x10012F40` proves its low-byte return and caller-owned argument cleanup.
The bridge adds no host processor query, cached feature flag, or replacement provider.
The original DLL does not run during this recovery.

The private raw proof `.local/menus/audio-bank-pcm-raw.ps1` checks all 3,942 bytes and all 1,346 Ghidra boundaries and lengths against LLVM.
The current proof `.local/menus/audio-bank-pcm-static.ps1` passes with `-Configuration Debug` and `-Configuration Release`.
It includes the earlier bank control, table, factory, pool, layout, and reader checks.
It checks full native instruction operands, MMX registers, x87 widths, canonical targets, stack cleanup, wrapper captures, and unique archive definitions.
Both current configurations retain all seventy-three x87 operations and all ninety MMX operations.

This batch adds no playback fixture, fake callback, scratch allocation, or original executable run.
The complete method bodies do not establish runtime playback or startup closure while their native storage views remain unresolved.

## Audio tick and channel processing

Twenty-eight complete bodies add 4,437 original instruction bytes. The menu count is now 596.
The graph connects the native audio tick to backend changes, channel processing, priority lists, and voice updates.
It reuses the recovered backend factories, buffer methods, root dispatcher, channel records, and reference providers.
This batch adds no data owners.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EF3F0` | `update_audio_tick_004ef3f0` | 644 |
| `0x004EED60` | `process_audio_channels_004eed60` | 1,672 |
| `0x004EF780` | `update_audio_backend_mode_004ef780` | 176 |
| `0x004EFD30` | `update_audio_channel_mode_004efd30` | 69 |
| `0x00483BE0` | `retain_audio_voice_reference_00483be0` | 10 |
| `0x004F0000` | `assign_audio_voice_reference_004f0000` | 51 |
| `0x004EFFE0` | `initialize_audio_voice_reference_004effe0` | 18 |
| `0x004F0080` | `release_audio_root_reference_004f0080` | 22 |
| `0x004F0120` | `retain_audio_root_reference_004f0120` | 10 |
| `0x004F3B30` | `store_audio_priority_cursor_004f3b30` | 9 |
| `0x004F3BE0` | `initialize_audio_priority_reference_004f3be0` | 20 |
| `0x004EFEA0` | `active_audio_list_begin_004efea0` | 12 |
| `0x004EFEB0` | `pending_audio_list_begin_004efeb0` | 12 |
| `0x004EFEC0` | `registered_audio_list_begin_004efec0` | 12 |
| `0x004EFF30` | `registered_audio_root_begin_004eff30` | 12 |
| `0x004EFF40` | `initialize_registered_audio_node_004eff40` | 34 |
| `0x004EFED0` | `insert_registered_audio_voice_004efed0` | 93 |
| `0x004F3830` | `limit_audio_priority_list_004f3830` | 108 |
| `0x004F3AB0` | `remove_audio_priority_voice_004f3ab0` | 123 |
| `0x004F3B40` | `erase_audio_priority_node_004f3b40` | 114 |
| `0x004F3BC0` | `allocate_audio_priority_node_004f3bc0` | 21 |
| `0x004F38A0` | `insert_audio_priority_voice_004f38a0` | 527 |
| `0x004F0810` | `audio_voice_time_active_004f0810` | 38 |
| `0x004F0840` | `advance_audio_voice_time_004f0840` | 84 |
| `0x004F08A0` | `apply_audio_voice_root_004f08a0` | 118 |
| `0x004F0980` | `update_audio_voice_position_004f0980` | 253 |
| `0x004F0A80` | `audio_voice_special_004f0a80` | 15 |
| `0x005F6D20` | `transform_audio_voice_vector_005f6d20` | 160 |

The tick retains the native integer division `1 / task_rate` before its double-precision clock store.
It does not replace this operation with a floating-point reciprocal or suppress its native divide error.
The code retains selected-root captures, reference changes, callback receiver reloads, and backend call order.
The three canonical root lists remain the existing 48-byte owner.

Nineteen integer, reference, list, and mode bodies use C++.
Incoming references survive old-object destruction before the destination store and new-object reference increase.
Priority removal captures its search value once and retains the native node-link reloads.
The limit loop retains its unusual repeated captured-node behavior and signed comparisons.
The pool operations retain their distinct offsets, null results, and queue store order.

Nine bodies retain native instruction blocks for precise x87, callback, or register-result behavior.
These blocks preserve all 143 x87 operations, extended intermediates, explicit stores, and unordered comparison branches.
The vector provider retains both alias paths and its original operation order.
Voice position updates retain the forward 22-DWORD copies and actual transform provider.
The special-voice query retains its indirect tail and low-byte result without an invented full-register result guarantee.

The clock at `0x00A6C238` remains an unsized undefined view despite its now-recovered producer.
The separate registration lists at `0x00A6BFB8` do not reuse an unrelated per-channel pool owner.
The tick batch retained undefined queue anchors at `0x00A6BF80`, `0x00A6BF84`, `0x00A6C1F0`, and `0x00A6C1F4`.
Other new state views retain native writable protection without inferred storage bounds or initial values.
The following startup batch supplies independently proven owners and recovers the three supporting producers.

Two readonly scalar views preserve exact native access spans, not complete storage-owner claims.
The eight-byte access at `0x006ECFD0` has raw bits `0x4024000000000000`.
The four-byte access at `0x006F3A2C` has raw bits `0xBF800000`.
The code uses these native views and canonical constants without replacement literals.

The private proof `.local/menus/audio-tick-static.ps1` checks all 4,437 bytes and 1,502 Ghidra instruction boundaries and lengths against LLVM.
Both private configurations pass with `-Configuration Debug -Private` and `-Configuration Release -Private`.
Both primary configurations also pass without `-Private`, including unique archive definitions for all twenty-eight bodies.
The exact instruction checks retain all operands, registers, internal branches, external targets, and relocation addends for the nine native blocks.
The C++ checks include complete disassembly readback, call conventions, stack cleanup, reference captures, and list store order.

The proof also includes the earlier PCM and playback checks.

This batch adds no runtime fixture, synthetic queue, callback replacement, device provider, or original executable run.
The complete code graph does not establish startup or playback closure while native state owners and runtime callbacks remain unresolved.

## Audio registration startup and lifetime

Thirteen complete bodies add 583 original instruction bytes and 185 native instructions. The menu count is now 609.
This graph supplies the actual startup and exit paths for the tick's registration lists and two reference rings.
It adds nine complete writable owners with 13,393 bytes.
All thirteen bodies use C++ and reuse the canonical exit registrar and reference-release provider.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EE260` | `start_audio_registration_lists_004ee260` | 10 |
| `0x004EE270` | `initialize_audio_registration_lists_004ee270` | 157 |
| `0x004EE310` | `register_audio_registration_lists_exit_004ee310` | 12 |
| `0x004EE320` | `dispose_audio_registration_lists_004ee320` | 123 |
| `0x004F00C0` | `finalize_audio_registration_nodes_004f00c0` | 1 |
| `0x004EE6D0` | `start_audio_registration_ring_004ee6d0` | 10 |
| `0x004EE6E0` | `initialize_audio_registration_ring_004ee6e0` | 75 |
| `0x004EE730` | `register_audio_registration_ring_exit_004ee730` | 12 |
| `0x004EE740` | `dispose_audio_registration_ring_004ee740` | 43 |
| `0x004EE770` | `start_audio_completed_ring_004ee770` | 10 |
| `0x004EE780` | `initialize_audio_completed_ring_004ee780` | 75 |
| `0x004EE7D0` | `register_audio_completed_ring_exit_004ee7d0` | 12 |
| `0x004EE7E0` | `dispose_audio_completed_ring_004ee7e0` | 43 |

| Native address | Complete owner | Bytes |
| --- | --- | ---: |
| `0x00A6BFB8` | Three registration lists | 48 |
| `0x00FA5D40` | 1,024 twelve-byte nodes and four pool fields | 12,304 |
| `0x00FA5D30` | Pool once flag | 1 |
| `0x00A6BFF0` | 64 registration ring nodes | 512 |
| `0x00A6BD80` | 64 completed ring nodes | 512 |
| `0x00A6BF80` | Completed ring head pointer | 4 |
| `0x00A6BF84` | Completed ring tail pointer | 4 |
| `0x00A6C1F0` | Registration ring head pointer | 4 |
| `0x00A6C1F4` | Registration ring tail pointer | 4 |

The list producer initializes exactly three 16-byte lists.
The reverse list destructor and channel processor at `0x004EED60` independently retain the same three-list extent.
These registration lists remain distinct from the existing three root lists at `0x00A6BF88`.
The code adds no fourth list or combined owner from neighboring addresses.

The shared pool producer writes a 12,288-byte node span, a twelve-byte stride, and the actual head and begin fields.
Its loop stops at the head field at pool offset `0x3000` and terminates the final node link.
The consumers independently use that offset through each list's stored pool pointer.
The once flag retains its byte width and original bit-preserving update.
The native finalizer at `0x004F00C0` contains one `RET`, so its empty C++ body is not a substitute stub.

Each ring producer clears exactly 64 eight-byte entries, writes 63 forward links, and links the final entry to the first.
The corresponding destructor independently visits all 64 payload slots in reverse order.
The head and tail remain separate pointer owners, not fields in an inferred adjacent aggregate.
Both producers publish the tail before the head.
The destructors retain reference changes and receiver captures without clearing payload slots or cursor owners.

The list destructor captures the preceding node before its callback.
It retains the original link reloads, post-callback pool read, free-list stores, and final live count decrement.
The initializer retains the once-byte capture before the list stores and registers the exit callback before it publishes the pool pointer.
The entry wrappers retain the actual exit-registration result.
Compiler inlining does not create additional recovered bodies.

Native section evidence proves writable, nonexecuting storage and zero initial bytes or loader-zero storage for every complete owner.
The current data object uses ordinary uninitialized storage without a dynamic initializer or overlapping owners.
Its seven alignment bytes do not increase the recovered owner count or byte total.
Only the five proven tick views change to typed declarations.
The clock and other unresolved state views retain their existing unsized declarations.

The private proof `.local/menus/audio-global-startup-static.ps1` checks all 583 bytes, 185 instruction boundaries, complete owner extents, and native storage protection.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.
The current checks include complete disassembly readback, compiled operand maps, call conventions, reference captures, pool reloads, and destructor order.
The primary proof also checks unique archive definitions and the complete affected tick proof chain.
The native one-byte `RET`, compiler `RET 0`, and Debug stack-frame form retain the same empty finalizer behavior.

This batch adds no startup fixture, synthetic list, allocator replacement, callback substitute, or original executable run.
These complete owners close the registration storage gap, not the remaining device, clock-owner, or application-startup boundaries.

## Audio registration, queue drain, and device shutdown

Thirteen complete bodies add 1,434 original instruction bytes and 525 native instructions. The menu count is now 622.
This graph connects voice registration, completed-reference cleanup, device shutdown, and the current root's startup and exit paths.
All thirteen bodies use C++ and reuse the existing providers and storage owners.
This batch adds no data owner or inferred storage extent.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004EE910` | `audio_device_started_004ee910` | 6 |
| `0x004EE920` | `end_audio_device_004ee920` | 403 |
| `0x004EEB20` | `register_audio_voice_004eeb20` | 206 |
| `0x004EEC20` | `prune_registered_audio_voices_004eec20` | 313 |
| `0x004EF680` | `drain_completed_audio_ring_004ef680` | 148 |
| `0x004EF720` | `audio_queues_pending_004ef720` | 51 |
| `0x004EFDA0` | `erase_registered_audio_node_004efda0` | 116 |
| `0x004EFE20` | `erase_registered_audio_root_004efe20` | 114 |
| `0x004EFF80` | `allocate_registered_audio_node_004eff80` | 18 |
| `0x004EE210` | `start_current_audio_root_004ee210` | 10 |
| `0x004EE220` | `initialize_current_audio_root_004ee220` | 11 |
| `0x004EE230` | `register_current_audio_root_exit_004ee230` | 12 |
| `0x004EE240` | `dispose_current_audio_root_004ee240` | 26 |

The native shutdown caller at `0x00556D9A` retains the existing `end_audio_device_004ee920` name.
The registration caller at `0x004ED14E` passes a reference slot and an unchecked DWORD group.
The foreground branch captures the destination and input before its destructor call.
Only that destructor branch reloads the registration cursor.
The pool branch retains the native null returns, link stores, and live count update.
The allocator removes an existing free node and does not allocate replacement storage.

The pruning caller at `0x00573CF2` uses all three registration lists.
Its complete body includes the native blocks after the first return at `0x004EEC90`.
It retains the signed reference condition and the predicate's low-byte result.
The completed-ring branch reloads the input payload after the old payload's destructor.
The removal path retains both final iterator loads, not only the captured preceding node.

The erase methods capture the old count and preceding node before the callback.
They reload the pool after the callback and publish the free-list head before the node's next link.
The pruning path instead writes the next link before the head and decrements the live count last.
The registration and root pools retain their distinct head offsets, `0x3000` and `0x60`.
The active-channel pool retains its separate `0x300` head offset.

The drain callers at `0x0060F134` and `0x0060F15D` use the real completed ring.
The drain captures the incoming reference before it releases the old retained reference.
It clears the captured ring node before it reloads the global tail.
The pending getter preserves the original full-DWORD zero-or-one result.
The started getter preserves its byte return contract.

Shutdown drains each registration list and root list, then the registration ring and active channels.
It destroys active buffers without a reference decrement and retains the unchecked 53-byte channel stride.
It resets channel capacity before it calls the actual backend destructor.
It captures the current root before it clears the backend pointer.
It releases the root, clears the started byte, and releases the final retained reference in native order.

The current-root startup entry appears in the native initializer table at `0x0071CDFC`.
Its initializer clears the existing root pointer without a release call.
Its exit method decrements the captured root's reference count without clearing the pointer.
The wrappers retain the real exit registrar and its return value.
This reference proves no new initializer-table owner.

The private proof `.local/menus/audio-device-lifetime-static.ps1` checks every native byte, instruction boundary, and instruction length.
It checks current call conventions, stack cleanup, return widths, canonical providers, complete disassembly, and compiled operand maps.
Debug runtime-check descriptors receive explicit structural checks before their exclusion from instruction checks.
The proof does not discard arbitrary code after a return.
The primary mode also checks archive uniqueness and the affected startup, owner, and tick proof chain.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.

This batch adds no runtime fixture, synthetic list, replacement callback, allocator, device provider, or original executable run.
The native clock owner, remaining device startup, and application startup remain separate unresolved boundaries.

## Sound-dispatch startup and callback voice

Eighteen complete bodies add 680 original instruction bytes and 254 native instructions. The menu count is now 640.
This graph supplies the real sound-dispatch startup and shutdown calls from the existing application audio entry points.
It also supplies the callback voice's complete constructor, clone, lifetime, pool methods, and remaining virtual methods.

Seventeen bodies use C++. One seven-byte method retains the exact native x87 load.
This batch adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x00453070` | `begin_sound_dispatch_00453070` | 5 |
| `0x00453090` | `end_sound_dispatch_00453090` | 5 |
| `0x004530B0` | `initialize_sound_dispatch_004530b0` | 44 |
| `0x004530E0` | `update_sound_dispatch_004530e0` | 35 |
| `0x00453110` | `dispose_sound_dispatch_00453110` | 54 |
| `0x004EDB40` | `create_callback_voice_004edb40` | 40 |
| `0x004F3070` | `initialize_callback_voice_004f3070` | 56 |
| `0x004F30B0` | `dispose_callback_voice_004f30b0` | 36 |
| `0x004F30E0` | `clone_callback_voice_004f30e0` | 154 |
| `0x004F3180` | `clone_callback_voice_source_004f3180` | 31 |
| `0x004F31A0` | `callback_voice_duration_004f31a0` | 79 |
| `0x004F31F0` | `allocate_callback_voice_004f31f0` | 23 |
| `0x004F3210` | `free_callback_voice_004f3210` | 18 |
| `0x004F3230` | `read_callback_voice_004f3230` | 34 |
| `0x004F3260` | `seek_callback_voice_004f3260` | 24 |
| `0x004F3280` | `callback_voice_noop_004f3280` | 3 |
| `0x004F3290` | `callback_voice_zero_004f3290` | 7 |
| `0x004F32A0` | `destroy_callback_voice_004f32a0` | 32 |

The startup bridge at `0x00453070` calls the real initializer, not a replacement device factory.
The initializer passes all four original DWORD arguments, including the ignored final argument.
It publishes the actual factory result and sets the running byte even after allocation failure.
The update bridge retains the original flag conditions, source receiver, and callback argument `0x1E78`.
Shutdown captures the live source after the voice destructor, then clears the voice pointer before the source's stop call.
It clears the running byte only on that original shutdown branch.

The voice reuses the canonical 46-byte `WaveVoice` layout and the existing pool at `0x00A57430`.
Its constructor passes the scale as raw DWORD bits to the canonical PCM constructor.
No compiler floating-point reload changes those bits.
The destructor captures the source before the table store, calls its actual release method, clears the source field, and calls the PCM destructor.
The deleting method retains the original low-byte flag and the real pool release order.

The clone retains all original DWORD, WORD, and BYTE loads and stores.
It copies float fields as raw DWORDs, without an x87 conversion.
It increments the actual input block's reference count and reloads the source field after the final table store.
The native allocation-failure path still calls the source-clone method with a null destination receiver.
The code adds no guard or replacement allocation for that path.

The duration method captures the source and output receivers before its callbacks.
It uses only the low byte of the first query, then retains full-DWORD callback results, wrapped multiplication, and unsigned division.
It reloads each receiver's table before the next call and adds no divisor guard.
The read and seek methods retain their distinct source-field read order, original stack arguments, and full-EAX forwarding results.
The no-op at `0x004F3280` is the complete native `RET 4`, not an unresolved stub.
The zero method uses the existing readonly scalar at `0x006EA454` with its original single-precision x87 load.

The observed table at `0x006F3C0C` contains thirteen actual target pointers before the existing root table at `0x006F3C40`.
Every observed target resolves to one canonical recovered body.
This observation does not establish a new complete table owner.
The table remains an undefined, unsized readonly view.
The dispatch flag, source pointer, source state, voice pointer, and running byte also remain undefined, unsized views.
No storage extent comes from an operand width or neighboring address.

The private proof `.local/menus/audio-dispatch-startup-static.ps1` checks every native byte and every Ghidra/LLVM instruction boundary and length.
It checks complete current bodies, typed call conventions, stack cleanup, canonical providers, packed copies, callback widths, receiver captures, and compiled operands.
It checks the single x87 operation and rejects compiler floating-point copies in the integer paths.
It also checks the thirteen observed table targets and the native protection of each unresolved view.
The primary mode adds archive uniqueness and the affected audio startup, device, and tick proof chain.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.

This batch adds no runtime fixture, synthetic source, replacement callback, pool substitute, or original executable run.
The later RTS recovery supplies the real source-object constructor.
The unresolved storage owners and application startup remain runtime boundaries.

## Streaming source and enabled-profile startup

Ten complete entry points add 163 original instruction bytes and 38 native instructions. The menu count is now 650.
Eight bodies supply the actual streaming source and enabled-profile startup and exit paths.
Two six-byte bodies retain the real RTS constructor and destructor import jumps.
This batch adds no storage owner or synthetic class layout.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x00452EF0` | `start_streaming_profile_00452ef0` | 10 |
| `0x00452F00` | `initialize_streaming_profile_00452f00` | 67 |
| `0x00452F50` | `register_streaming_profile_exit_00452f50` | 12 |
| `0x00452F60` | `dispose_streaming_profile_00452f60` | 10 |
| `0x00452F70` | `start_streaming_source_00452f70` | 10 |
| `0x00452F80` | `initialize_streaming_source_00452f80` | 20 |
| `0x00452FA0` | `register_streaming_source_exit_00452fa0` | 12 |
| `0x00452FB0` | `dispose_streaming_source_00452fb0` | 10 |
| `0x005CFDF8` | `construct_buffered_stream_source_005cfdf8` | 6 |
| `0x005CFDFE` | `destroy_buffered_stream_source_005cfdfe` | 6 |

The native initializer table references the profile and source entries at `0x0071BDE4` and `0x0071BDE8`.
These references create no new initializer-table owner.
Both entry wrappers retain the actual exit registrar's integer result.
The source initializer passes `0x281C`, false, and false to the real constructor with the existing source address as receiver.
The exit path calls the real imported destructor on that same address.

The two import entries retain the actual `cBufferedMultiStreamingReadFromFile` constructor and virtual-destructor identities from `rts.dll`.
Their native IAT slots are `0x006E962C` and `0x006E9628`.
The original entries contain only the corresponding indirect jumps.
The later RTS recovery binds these names directly to the actual constructor and destructor.
The bindings add no local IAT storage, replacement streaming provider, or guessed class size.

Ghidra includes the destructor import tail in a noncontiguous body for `0x00452FB0`.
The proof retains that complete export and checks its two local instructions and the separate import instruction.
The ten-byte exit and six-byte import entry account for each original byte once.
No code disappears from the byte or instruction totals.

The profile producer reuses the canonical 40-byte `ProfileSingleValueBool` layout and existing table at `0x006ED680`.
It calls the canonical profile constructor before it captures the enabled byte.
It stores the destination pointer at offset `0x22`, then the original byte at offsets `0x26` and `0x27`.
The table store remains last.
The byte values retain their original bits, without Boolean normalization.
The exit method uses the canonical profile destructor.

The source state at `0x008A2F60` and profile state at `0x008A3940` remain undefined, unsized views.
The enabled byte and three profile text targets also retain their undefined, unsized declarations.
Use of an existing typed layout does not define complete storage for a new owner.
The producer adds no guessed initializer or storage extent.

The private proof `.local/menus/audio-dispatch-source-static.ps1` checks every native byte and Ghidra/LLVM instruction boundary and length.
It checks typed call conventions, exact import names, IAT slots, real import-library symbols, compiler directives, byte stores, and source publication order.
It checks the original six-byte import jumps, current canonical bindings, and absence of replacement IAT storage.
The primary mode also checks unique archive definitions and the full affected audio proof chain.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.

This batch adds no runtime fixture, original executable run, source-object substitute, or RTS implementation model.
The undefined storage owners and application startup remain runtime boundaries.

## RTS seek argument repair

The existing bodies at `10006900` and `10005AF0` now retain their actual public argument frames.
This correction adds no recovered function or data owner. The menu total remains 965 bodies.

The native dispatcher uses one 24-byte record: a result DWORD followed by five argument DWORDs.
The previous source used separate variables. Its Release object placed the arguments eight bytes after the result, instead of four.
Its file address also pointed to a compiler shadow, not the actual incoming word.
The corrected record has explicit size and offset assertions. The readable slow helper passes both actual incoming-word addresses.

A twenty-byte entry capsule retains the public packet across the direct predicate and both tail paths.
The direct virtual-call body retains all fifteen native bytes, including the original callback packet and full EAX result.
The slow path retains operation `1A`, low-byte predicate comparisons, the unavailable callback, and the volatile result reload.
Declarations, callers, and canonical providers remain unchanged.

Private evidence remains in `.local/physics/rts-public-write-audit`, including the complete native bodies, mismatch report, freeze, and routed regression checker.
Both shared configurations pass eight decoded comparisons with actual predicate mutations, incoming-word aliases, packet adjacency, and raw DWORD results.
The routed streaming regression retains all 38 native bodies, 2,498 bytes, and 907 instructions, with the actual shared objects and archive.
It replaces only the old inline seek-shape guard with exact entry bytes, typed targets, complete helper checks, and the eight comparisons.
The original checker and its helper files remain unchanged.

Both shared builds, two unique canonical archive providers, import-gated Debug checks, all six SafeSEH entries, and the privacy check pass.
Opaque dispatch and file methods remain bounded callback fixtures. General frame aliases, faults, and runtime equivalence remain unproven.
No original executable, DLL, or provider runs.

## RTS streaming source implementation

Thirty-eight complete bodies add 2,498 original instruction bytes and 907 native instructions. The menu count is now 688.
These bodies supply the actual streaming source, buffer references, pool operations, segment callbacks, and file-seek dispatch.
This batch adds no storage owner.
The two earlier Main import entries retain their existing counts.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x10005AF0` | `seek_stream_file_direct_10005af0` | 15 |
| `0x10006900` | `seek_stream_file_10006900` | 105 |
| `0x10013400` | `retain_stream_buffer_ref_10013400` | 4 |
| `0x10013410` | `release_stream_buffer_ref_10013410` | 43 |
| `0x10013440` | `query_stream_buffer_ref_10013440` | 21 |
| `0x10013460` | `mark_stream_buffer_ref_10013460` | 5 |
| `0x10013B70` | `rts_initializer_10013b70` | 5 |
| `0x10013B80` | `bind_stream_source_pool_10013b80` | 11 |
| `0x10013B90` | `construct_stream_source_10013b90` | 143 |
| `0x10013C20` | `destroy_stream_source_10013c20` | 11 |
| `0x10013C30` | `stream_source_busy_10013c30` | 14 |
| `0x10013C40` | `allocate_stream_source_10013c40` | 20 |
| `0x10013C60` | `free_stream_source_10013c60` | 16 |
| `0x10013C70` | `advance_stream_segment_10013c70` | 78 |
| `0x10013CC0` | `prepare_stream_segments_10013cc0` | 150 |
| `0x10013D60` | `copy_stream_pending_10013d60` | 32 |
| `0x10013D80` | `set_stream_callback_10013d80` | 13 |
| `0x10013D90` | `read_stream_segment_10013d90` | 190 |
| `0x10013E50` | `pump_stream_source_10013e50` | 740 |
| `0x10014140` | `pump_stream_capacity_10014140` | 10 |
| `0x10014150` | `read_stream_source_10014150` | 389 |
| `0x100142E0` | `clone_stream_source_100142e0` | 122 |
| `0x10014360` | `retain_stream_source_10014360` | 4 |
| `0x10014370` | `release_stream_source_10014370` | 19 |
| `0x10014390` | `dispose_stream_source_10014390` | 12 |
| `0x100143A0` | `reset_stream_source_100143a0` | 8 |
| `0x100143B0` | `set_stream_file_100143b0` | 10 |
| `0x100143C0` | `set_stream_offset_100143c0` | 10 |
| `0x100143D0` | `set_stream_segment_bytes_100143d0` | 10 |
| `0x100143E0` | `get_stream_offset_100143e0` | 4 |
| `0x100143F0` | `set_stream_total_100143f0` | 14 |
| `0x10014400` | `get_stream_segment_bytes_10014400` | 4 |
| `0x10014410` | `get_stream_total_10014410` | 4 |
| `0x10014420` | `retain_stream_buffer_10014420` | 25 |
| `0x10014440` | `set_stream_buffer_10014440` | 79 |
| `0x10014490` | `close_stream_source_10014490` | 119 |
| `0x10014510` | `stream_source_prepared_10014510` | 4 |
| `0x10014540` | `delete_stream_source_10014540` | 35 |

The constructor retains every original BYTE and DWORD store, including unaligned fields and the late table store.
The clone retains the allocation-failure branch and original callback order.
The destructor calls the actual close method after its table store.
The deleting method uses the original low-byte flag and pool-release size `0x9D8`.
This size comes from the native allocation and deletion calls, not a synthetic class layout.

The retain methods preserve one unprefixed memory `INC` each.
The release methods retain signed reference-count comparisons after wrapped DWORD subtraction.
The close method captures the original file, buffer, and reference receivers.
It reloads the reference table before the second callback and clears the reference only after both callbacks.
The pool methods retain the actual linked-list loads and publication order.

The segment preparation method retains signed bounds, callback return widths, and live count reloads.
The segment reader preserves the exact-one comparison on its first path and nonzero comparisons on its split path.
Its zero fills retain forward DWORD stores before the final BYTE stores.
The pending-block copy retains 306 forward DWORD copies, without an overlap-changing host copy.
The seek dispatcher retains operation `0x1A`, addresses of the actual argument slots, and exact-one provider predicates.

Most methods use readable C++ with volatile native-width field access.
The pump and ring reader retain their complete native register contracts in two necessary assembly bodies.
Their proofs compare every opcode, register, operand, and branch target.
The small retain fragments preserve the native memory operation without a lock prefix or split load and store.

The earlier Main constructor and destructor names now select the unique recovered RTS providers through linker aliases.
The constructor binding preserves the receiver, twelve stack bytes, and original low-byte arguments.
No forwarding body or additional function count accompanies these bindings.
The native IAT slots and import identities remain evidence for the original six-byte entries.

The source table at `0x10025498` contains 23 observed virtual targets.
Every target resolves to an actual recovered body.
The later [streaming table and pool recovery](core.md#streaming-voice-tables-and-pool-startup) supplies all three exact table owners and both pool owners.
The full native initializer proves sixteen slots and the backing storage extent.
The earlier unowned views are no longer needed.

The private proof `.local/menus/rts-streaming-source-static.ps1` checks all original bytes and every Ghidra/LLVM instruction boundary and length.
It checks current body completeness, exact calling conventions, stack cleanup, canonical providers, field widths, callback captures, and compiled operands.
It checks the two complete register-contract bodies and both single memory increments.
It checks all 23 observed source-table targets against the original image, Ghidra export, and recovered providers.
The shared mode also checks unique archive bodies and the affected Main audio startup, device, and tick proof chain.
At the initial checkpoint, private and shared Debug and Release proofs passed with matching `/Oy-` flags.

This batch adds no runtime fixture, host stream replacement, heap substitute, synthetic callback, or original executable run.
The undefined storage owners and application startup remain runtime boundaries.

### Four control-body corrections, October 16, 2026

The canonical source now corrects `10014360`, `10013D60`, `10013D80`, and `100143F0` without changing declarations or adding owners.
Both normal library builds pass without warnings or errors. Eight emitted entries match the original 4/32/13/14-byte streams exactly.
Each full symbol has one physical provider in its canonical archive. The existing type assertions bind the unchanged production header.
The retain body preserves EAX and the native INC flags. The pending copy preserves saved registers, DF behavior, and REP access order.
Both setters capture the public word before receiver-relative stores. Small assembly bodies preserve these observable details without compiler-generated prologues.
All unrelated control functions remain source-identical. These corrections add no recovered bodies.

The evidence remains in `.local/menus/group-destruction/root-control-adoption-v1/run-01`.
Its retained source, objects, archives, project, build records, and exact-byte report identify this checkpoint.
The whole-object audit stops at the unrecognized metadata record `0x1111`.
A versioned three-guard correction preserves the historical streaming checks, but its actual run stops at the existing `seek_stream_file_slow` provider.
Neither failure grants full integration credit. Constructor, clone, pool, complete metadata, and full provider behavior still require proof.

The later composed check first stops because its inherited seek check selects a stale private codec object.
A separate shared-selection correction now passes Debug and Release through all 38 streaming bodies and the complete Main audio proof chain.
Each configuration checks 2,498 native bytes, 907 instructions, and eight seek comparisons against its normal shared objects.
Independent inspection checks both terminal receipts, 33 source bindings per configuration, and the unchanged canonical build snapshot.
The retained reports are in `run-01/composed-02` under the same evidence directory. Earlier failures remain intact.

Separate private-object evidence remains in `.local/menus/group-destruction/rts-seven-object-structure-v2/runs/root-01`.
Its eight-object structural audit passes after a narrow correction binds the pool stub's exact RET 0 bytes.
Independent inspection checks 533 unchanged inputs, 8,820 code-section bytes, 3,235 rows, 154 spans, and 273 padding rows.
It also checks 304 edges, 239 executable relocation fields, seventeen register-relative metadata records, and 38 transport bodies.
This result covers the private draft objects, not canonical whole-object metadata or native/source behavior equivalence.
Helper continuations, fresh register capture, physical frame aliases, constructor order, clone callbacks, and complete provider behavior remain open.
The remaining constructor, clone, and pool corrections stay private. No recovered-body count changes and no original binary runs.

## Stereo PCM voice at 22,050 Hz

Twelve complete bodies add 851 original instruction bytes and 325 native instructions. The menu count is now 700.
These bodies supply the actual two-channel, 16-bit voice selected by the existing wave factory at 22,050 Hz.
The constructor and allocator close the last undefined native voice providers in that factory.
This batch adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x004F1260` | `initialize_wave_voice_004f1260` | 73 |
| `0x004F12B0` | `dispose_stereo_22050_16_voice_004f12b0` | 11 |
| `0x004F12C0` | `clone_stereo_22050_16_voice_004f12c0` | 123 |
| `0x004F1340` | `stereo_22050_16_voice_length_004f1340` | 43 |
| `0x004F1370` | `allocate_wave_voice_004f1370` | 23 |
| `0x004F1390` | `free_wave_voice_004f1390` | 18 |
| `0x004F13B0` | `read_stereo_22050_16_voice_004f13b0` | 265 |
| `0x004F14C0` | `skip_stereo_22050_16_voice_004f14c0` | 140 |
| `0x004F1550` | `seek_stereo_22050_16_voice_004f1550` | 64 |
| `0x004F1590` | `stereo_22050_16_voice_position_004f1590` | 56 |
| `0x004F15D0` | `stereo_22050_16_voice_format_004f15d0` | 3 |
| `0x004F15E0` | `destroy_stereo_22050_16_voice_004f15e0` | 32 |

The source reuses the canonical 46-byte `WaveVoice` layout and existing voice pool at `0x00A57430`.
The allocator captures the original first and last nodes before its comparison.
The release method publishes the new last node before the old last node receives its link.
No host allocator or replacement pool accompanies these methods.

The constructor captures the repeat argument before the canonical buffer copy.
It forwards the scale as raw DWORD bits to the canonical PCM constructor.
After that call, it captures the original input block before the table store.
It decrements that block's reference count, then reloads the count before the conditional free.
The clone retains the original packed DWORD, WORD, and BYTE copy order.
Its reference increment remains one unprefixed memory `INC`.

The length method retains signed division by four and the original repeat sentinel.
The reader captures the size, block, and cursor before its forward DWORD copies.
Its available-frame calculation retains an arithmetic shift followed by a logical shift.
The copy count retains the original 32-bit multiplication wrap.
The repeat path retains the full-block loop, final partial copy, late cursor store, and full-DWORD result.
No host copy routine changes the original overlap behavior.

The skip method retains two separate input-size captures.
Its repeat path uses halfword offsets and multiplication by two, despite the four-byte frames in its nonrepeat path.
The source preserves this native formula and its unguarded unsigned division.
The seek method retains the actual cursor formula `block + 4 + (ftol_result & 0xFFFFFFFC)`.
It does not replace the native `+4` with the input-data offset `+8`.
The position method retains signed integer operands and the live x87 return value.

Ten methods use readable C++.
The seek and position methods retain two necessary complete x87 bodies without an intermediate float spill.
The four x87 instructions retain their original widths, stack operations, and conversion provider.
The format method returns the original low byte `1`.

The observed table at `0x006F3A6C` contains thirteen actual virtual targets.
Eight targets select new bodies, and five targets reuse existing PCM or base methods.
The table remains an undefined, unsized readonly view without an invented storage extent.
The batch defines no table copy or additional pool storage.

The private proof `.local/menus/stereo-voice-static.ps1` checks every original byte and every Ghidra/LLVM instruction boundary and length.
It checks all twelve current bodies, exact calling conventions, stack cleanup, canonical references, and the eight native direct edges.
It checks readable source order and compiled operands in Debug and Release.
It compares every opcode, register, operand, and branch in both complete x87 bodies.
The shared mode checks unique archive definitions and one actual provider for each observed table target.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.

This batch adds no runtime fixture, synthetic wave buffer, replacement callback, host stream, or original executable run.
The undefined table owner, other unresolved storage owners, and application startup remain runtime boundaries.

## Registry update and geometry providers

Five complete bodies add 846 original instruction bytes and 299 native instructions. The menu count is now 705.
These bodies supply the actual registry clock, recursive resource updates, movement, and size changes.
The movement and size methods close two existing boundaries in the recovered view-resource methods.
This batch adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x00611090` | `update_registry_clock_00611090` | 76 |
| `0x006110E0` | `update_registry_secondary_006110e0` | 298 |
| `0x00611210` | `update_registry_identities_00611210` | 130 |
| `0x00611760` | `move_view_registry_00611760` | 189 |
| `0x00611820` | `resize_view_registry_00611820` | 153 |

The source reuses the canonical packed `ViewRegistry` and `ViewRegistryArray` layouts.
The clock uses the actual interrupt-count provider at `0x005F7CD0`.
Its first path sets the ready byte before that call, then stores the timestamp and zero delta.
Its later path captures the previous timestamp after the clock call and retains wrapped DWORD subtraction.

The secondary update retains two separate count captures and two forward passes.
Each pass reads the canonical task flag at `0x00F728FC` for each resource.
The query callbacks share one captured probe receiver.
Before the work callbacks, the method reloads the actual resource slot.
Each work callback reloads that receiver's table.
The second pass retains the activity-byte condition and raw low-byte result aggregation.

The secondary update captures elapsed time after the first pass and before the second pass.
Its first recursive child receives that captured value.
Later recursive children receive the original argument's value after its native reload.
The initial argument retains its first BYTE read and later full-DWORD reads before recursive calls.
The identity update retains its separately captured elapsed value and actual virtual slot `24`.
Neither method normalizes callback results into Boolean values before byte aggregation.

Both recursive methods capture the child-array pointer before the recursion gate clears.
They capture the values pointer and end address before the child loop.
They retain those bounds across child callbacks and restore the gate to `1` after the loop.
The two gates at `0x0075651D` and `0x0075651E` remain undefined, unsized writable views.
The task flag reuses its existing core storage owner without a duplicate menu view.
The source adds no bounds guard or alternate callback collection.

Both geometry methods capture the original rectangle before the first invalidation branch.
Each branch retains the original two calls to the registry getter.
The movement method captures its incoming coordinates after the first invalidation.
It retains the original width and height with wrapped DWORD arithmetic.
The size method reloads the saved left and top coordinates after that invalidation.
Its right and bottom coordinates retain the inclusive `-1` adjustment.

Both geometry methods call the canonical rectangle setter at `0x00610A70`.
Before that call, move updates the saved rectangle in this order: top, left, right, bottom.
Resize updates the saved right and bottom before that call.
The second invalidation branch uses the updated saved rectangle.
The native move stores occur at `0x006117D7`, `0x006117E2`, `0x006117E6`, and `0x006117ED` after the stack adjustment.
The native resize stores occur at `0x0061187A` and `0x00611885` after the stack adjustment.
All five bodies use readable C++ without assembly.

The private proof `.local/menus/registry-update-static.ps1` checks every original byte and every Ghidra/LLVM instruction boundary and length.
It checks all five current bodies, exact calling conventions, stack cleanup, and canonical references.
It retains evidence for eighteen native direct calls and nine virtual calls.
It checks all nine callback slots, callback captures, recursion gates, argument timing, saved rectangles, and compiled operands in both configurations.
The shared mode checks unique archive bodies and exact bindings from the existing view-resource callers.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.
The existing geometry and view-table proofs also pass against both current shared object sets.

The later tree recovery supplies the sort body. Registry draw remains unrecovered.
This batch adds no runtime fixture, replacement registry, synthetic callback, or original executable run.
The unresolved storage owners and application startup remain runtime boundaries.

## Registry resource sort and tree providers

Seven complete bodies add 1,307 original instruction bytes and 468 native instructions. The menu count is now 712.
These bodies close the existing sort call from the recovered view-resource method.
The source uses readable C++ and adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x006115E0` | `sort_registry_resources_006115e0` | 344 |
| `0x00611990` | `erase_registry_sort_node_00611990` | 139 |
| `0x00611A20` | `registry_sort_allocator_00611a20` | 41 |
| `0x00611A50` | `cleanup_registry_sort_allocator_00611a50` | 1 |
| `0x00611A60` | `find_registry_sort_node_00611a60` | 137 |
| `0x00611AF0` | `insert_registry_sort_node_00611af0` | 578 |
| `0x00611D40` | `registry_sort_less_00611d40` | 67 |

The sort body captures the first resource count before the order callbacks.
It reads each actual resource pointer before virtual slot `4` supplies its order.
It then increments the native sequence DWORD and forms the three-word key.
Lookup and insertion retain unsigned order, sequence, and pointer comparisons.
Insertion retains the original left and right rotations, repeated pointer loads, color changes, and root publication.
The second traversal retains the live signed count comparison after each resource store and successor step.

The source reuses the canonical node base, allocator, node initializer, minimum-node providers, free function, and exit-registration provider.
Allocation retains the actual `0x1C` size, count `1`, `Node` argument, and allocator receiver offset `0x1C`.
The allocator state at `0x00FAE780` remains an undefined, unsized view.
Its guard at `0x00FAE79D` and the sequence at `0x00F72904` also remain undefined, unsized views.
The cleanup callback at `0x00611A50` contains only the original return.

Recursive cleanup captures the right child before it clears the left pointer.
It retains both entry receivers in a contiguous volatile record before recursive calls, exit registration, and the node free.
It captures the guard before it clears the right pointer.
It retains both conditional exit registrations before the node free and count decrement.
The sort body retains both allocator calls before the final root free.
Its actual unused stack argument retains the original four-byte return cleanup.

Insertion captures the tree receiver before its allocator calls.
It reloads the incoming key after node initialization and before each comparator call.
Lookup and insertion capture each result pointer once before the result store and return.

The native allocation-failure behavior remains unchanged.
The original sort can traverse the sentinel after insertion fails.
Its resource read at sentinel offset `0x10` then reads the incoming return-address DWORD.
The native frame places the sentinel at entry stack offset `-0x10` after the prologue.

The bounded source record contains the tree and that adjacent word, without an arbitrary C++ out-of-bounds read.
The source captures `_ReturnAddress()` before callbacks and selects that word only when traversal reaches the sentinel.
This mapping retains the invalid resource value instead of a replacement resource or an allocation-failure guard.

Fresh Ghidra exports and data references remain in `.local/menus/registry-sort`.
The proof `.local/menus/registry-sort-static.ps1` checks all 1,307 original bytes and all 468 instruction boundaries and lengths.
It checks every current body, exact calling conventions, stack cleanup, canonical references, and all nineteen direct calls.
It checks the actual virtual slot, allocation arguments, unsigned comparisons, tree updates, callback captures, and bounded failure mapping.
Both compiled configurations capture the return word from `[EBP+4]` before callbacks and retain the sentinel selection.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.
The existing registry-update and view-table proofs also pass against both current shared object sets.

Registry draw remains an unrecovered boundary. Its export adds no recovered-function count.
This batch adds no runtime fixture, replacement tree, synthetic resource, or original executable run.
The undefined storage owners and application startup remain runtime boundaries.

## Registry renderer and color providers

Six complete bodies add 310 original instruction bytes and 100 native instructions. The menu count is now 718.
These bodies supply five renderer bridges and the color constructor from the full registry-draw dependency graph.
The source uses readable C++ and adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x005D4430` | `begin_registry_renderer_005d4430` | 22 |
| `0x005D43C0` | `set_registry_renderer_bounds_005d43c0` | 77 |
| `0x005D4380` | `set_registry_renderer_viewport_005d4380` | 32 |
| `0x005D4340` | `draw_registry_renderer_text_005d4340` | 55 |
| `0x005D4100` | `present_registry_renderer_005d4100` | 95 |
| `0x0047AA90` | `construct_registry_color_0047aa90` | 29 |

The renderer bridges reuse the canonical renderer pointer at `0x00F5E874` without a duplicate owner.
Their actual callback offsets are `0x14`, `0x0C`, `0x50`, `0x8C`, and `0x48`.
Each bridge retains its native argument-read order and callback receiver.
The bounds bridge captures its incoming left coordinate and width before the callback.
It retains both values in a contiguous volatile record for the later signed comparisons and wrapped right-bound addition.

The text bridge captures the callback table before the canonical color copy at `0x00446E70`.
It supplies the original incoming color word as the copy source.
Its destination is a negative two-word packet, distinct from the incoming color and final argument words.
The second packet word retains the original final argument.
After the copy, the bridge captures text, vertical position, and horizontal position, then reloads the canonical renderer pointer.
The callback uses the captured table and the reloaded receiver with all five original argument words.

The present bridge retains the bounds product, wrapped addition, and signed containment comparisons.
Its conditional flag store changes only the low incoming byte and retains the upper twenty-four bits.
It resets both bounds before the late argument reads and actual presentation callback.
The color constructor captures the destination, blue byte, and green byte before the first output store.
It then captures the red byte and retains the four ordered byte stores and original destination return.
The source adds no color clamp or normalized Boolean flag.

Six native bounds fields remain undefined, unsized views at their actual addresses.
These addresses are `0x00F5E860`, `0x00F5E864`, `0x00F5E86C`, `0x00F5E870`, `0x00754638`, and `0x0075463C`.
The source assigns no replacement extent or storage owner to these views.

Fresh Ghidra exports remain in `.local/menus/registry-draw`.
The proof `.local/menus/registry-renderer-static.ps1` checks all 310 original bytes and all 100 instruction boundaries and lengths.
It checks six complete current bodies, exact calling conventions, return cleanup, canonical references, and writable native views.
It checks the color-copy call, all five virtual targets, full callback arguments, capture order, byte stores, and negative packet locations.
Private and shared Debug and Release proofs pass with matching `/Oy-` flags.

The private section-aware proof `.local/menus/registry-renderer-regressions.ps1` checks 474 existing instruction bytes and ten canonical calls.
It checks both BFF draw bodies and the canonical color-copy body against current shared Debug and Release objects.
The older BFF script combines separate Release code sections, so its Release result does not supply this evidence.
The existing registry-sort, registry-update, and view-table proofs also pass against both current shared object sets.

The full registry draw at `0x006112A0` remains unrecovered and adds no function count in this batch.
Its remaining boundaries include the original ceiling provider and three complete view-finalization or timing graphs.
Its initial raw argument word and later frame aliases also need exact recovery.
The fresh exports for these boundaries supply evidence only.
This batch adds no partial draw body, synthetic renderer, replacement callback, or original executable run.

## Complete registry draw and finalizers

Eight complete menu bodies add 1,799 original bytes and 587 native instructions. The menu count is now 726.
Two canonical core dependencies add 213 bytes and 96 instructions.
Together, these ten bodies cover 2,012 bytes, 683 instructions, 47 direct calls, and ten virtual calls.
The source adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x006112A0` | `draw_view_registry_006112a0` | 817 |
| `0x00610480` | `registry_overlay_disabled_00610480` | 14 |
| `0x00610780` | `registry_view_offset_00610780` | 4 |
| `0x006105B0` | `finish_registry_overlay_006105b0` | 143 |
| `0x00610640` | `finish_registry_load_00610640` | 316 |
| `0x0060FCB0` | `advance_registry_timing_0060fcb0` | 234 |
| `0x005D4180` | `fill_registry_renderer_005d4180` | 254 |
| `0x005D4410` | `query_registry_renderer_005d4410` | 17 |
| `0x006C510E` | `core::crt_ceil_006c510e` | 207 |
| `0x005F8A20` | `core::foreground_request_mode_005f8a20` | 6 |

The draw body retains both update passes, the dirty-byte gate, child invalidation, resource traversal, and the complete primary-view tail.
It captures the original rectangle, two scales, offset, and screen rectangle before renderer callbacks.
Both compiled configurations retain these negative frame values across callbacks.
The resource receiver reload occurs after the viewport callback. Its draw callback receives the original left and top values.

The first update argument retains the native scratch-word behavior.
An assembly block initializes only its low byte. A later block captures the full word before the secondary update.
This retains the actual upper frame bytes without an uninitialized C++ read or a normalized replacement word.
The four numeric stages retain signed integer loads, wrapped dimensions, original scale operands, and x87 conversions.
The height and width stages call the canonical ceiling provider before the canonical ST0-to-integer provider.
The vertical and horizontal stages call the integer provider directly, without a double spill.

The console path reads one byte from each two-byte cell.
Its query retains the original implicit receiver in ECX and passes no stack argument.
It retains 80 columns, 25 rows, an 81-byte text buffer, the non-space gate, and nine-pixel row increments.
Its color and final argument occupy a contiguous two-word packet.
The primary-view tail retains both finalizers, four presentation-color byte stores, presentation, timing, and the final dirty-byte store.

The fill bridge retains its two-word query record and the four saved rectangle words.
The output callback receives pointers in the original horizontal, vertical, width, and height order.
The restore callback reloads these same words after the fill callback.
The source reads the incoming color word from `[EBP+18h]` at its late native point.
This small assembly block prevents MSVC from copying that word before the query callbacks.
All private and shared builds must retain `/Oy-` for this frame access.

The overlay finalizer captures its callback table before the color constructor and reloads its receiver afterward.
The offset getter reads only manager field `0x26`. The staged height float is not its formal argument.
The load finalizer retains a contiguous five-word record: color, vertical scale, horizontal scale, vertical position, and horizontal position.
The fill callback receives the color address. Later reads use the adjacent words after that callback.
Both compiled configurations retain these frame aliases and the later scale and position reloads.

The timing body retains signed 64-bit integer loads and wrapped timestamp subtraction.
Its elapsed sample rounds to float before the CPU-rate call.
The later ratio stays in an x87 register until the sum and ring-element stores.
It retains both status-word masks, the original thresholds, twelve-sample rollover, and the `1000.0f` fallback.
The source adds no ring-index clamp, timing substitute, or SSE arithmetic.

The ceiling provider retains the original x87 control word and input-bit classification.
It reuses the canonical classifier, rounding provider, error handlers, control helper, and `1.0` owner.
Its comparison retains the C3 unordered path and the original precision-mask gate.
The task-mode getter reuses the canonical volatile owner at `0x00755A1C`.
Sixteen new references remain undefined, unsized views. No synthetic table, timing-state extent, or replacement constant owns these addresses.

Fresh complete exports remain in `.local/menus/registry-finalizers`.
The proof `.local/menus/registry-finalizers-static.ps1` checks every original byte and every instruction boundary and length.
It checks all current bodies, calling conventions, return cleanup, canonical providers, direct calls, and virtual-call counts.
It checks exact x87 streams for the draw and both overlay finalizers.
Its timing checks retain every x87 operation and the live-ratio sequence.
It also checks partial-byte scratch initialization, full-word capture, negative frame captures, callback arguments, and post-callback reloads.
Private Debug and Release proofs pass with matching `/Oy-` flags.

The final shared Debug and Release proofs pass against the current objects and archives.
All six proof pairs reach terminal success:

- `.local/menus/registry-finalizers-static.ps1`
- `.local/menus/registry-renderer-static.ps1`
- `.local/menus/registry-renderer-regressions.ps1`
- `.local/menus/registry-sort-static.ps1`
- `.local/menus/registry-update-static.ps1`
- `.local/menus/view-tables-static.ps1`

The first five scripts use `-Configuration Debug` and `-Configuration Release`.
The view-table script uses `-ObjectRoot build/nr2003_recovered.dir/Debug` and the corresponding Release directory.
The section-aware renderer regression proof covers the legacy Release BFF checker limitation described in the preceding section.
No result claims that the older section-offset parser passes in Release.
The original game executable was not run. Undefined data owners, the console provider, and application startup remain runtime boundaries.

## View event, resource registration, and draw step

Nine complete bodies add 1,418 original bytes and 562 native instructions. The menu count is now 735.
Their native graph contains 30 direct calls, twelve callbacks, and one `Sleep` import call.
The source adds no storage owner.

| Address | Source name | Original bytes |
| --- | --- | ---: |
| `0x0060F380` | `dispatch_view_event_0060f380` | 421 |
| `0x0060F540` | `add_view_allocation_event_0060f540` | 91 |
| `0x0060F5A0` | `remove_view_allocation_event_0060f5a0` | 193 |
| `0x0060F670` | `advance_view_resources_0060f670` | 75 |
| `0x0060F6C0` | `advance_view_draw_0060f6c0` | 107 |
| `0x0060F910` | `register_view_resource_0060f910` | 409 |
| `0x00611740` | `hit_registry_object_00611740` | 30 |
| `0x006118C0` | `hit_registry_resource_006118c0` | 91 |
| `0x00613700` | `finish_view_callback_00613700` | 1 |

The event dispatcher retains all four native switch cases and the default return.
The four original target words at `0x0060F528..0x0060F537` are switch metadata, not additional recovered instruction bytes or a new data owner.
The dispatcher retains the live resource and allocation cursors after callbacks.
It retains the `0xF00D` stop gate, `0xF00E` fallback gate, callback modes, event-word changes, and current-resource routing.
Negative frame records retain the receiver, event pointer, resource, and original event code across callbacks.
The source captures the mode byte before the event-word clear and reloads the current resource afterward.
The shared hit route supplies each original route without duplicate source bodies.

The hit traversal captures its count and vertical argument before callbacks.
Each iteration reloads the actual incoming horizontal word from `[EBP+8]`.
The selected resource and all callback arguments stay in negative frame words, distinct from both incoming arguments.
The traversal retains the last resource whose callback returns a nonzero low byte.
The object bridge reads its pointer from the original unaligned resource field at offset `0x43`.
The hit traversal remains outside its caller, so an inline expansion cannot change the physical argument frame.

The allocation-event constructor retains both eight-byte allocations and their original output locations.
Its second output replaces the actual incoming resource word at `[EBP+8]`.
If that allocation fails, the first allocation remains leaked, as in the original body.
The removal and registration paths retain head removal, interior removal, live cursor updates, and allocation-record disposal.
Registration captures its incoming resource only after the allocator call.
It retains attachment, selection, the readiness callback, failure notification, current-resource reset, and fallback selection.
The original repeated test of the same register includes an unreachable null-selection branch. Its removal changes no reachable native path.

The resource-advance body retains the optional hook, resource callback, and live cursor reload.
The callback-exit body is the complete original single `RET`, not a replacement stub.
Its source occupies a separate translation unit from its callers, so both configurations retain the original direct calls.
The draw step retains two enabled-byte reads, active-byte writes, the signed countdown gate, and the special count of ten.
It reloads the countdown after callbacks and performs the original register decrement before the global store.
It then calls the canonical full draw body. The disabled path retains the twenty-millisecond `Sleep` argument.
Three state addresses remain undefined, unsized views: `0x00F72869`, `0x00F7286A`, and `0x00F7286C`.

Three texture references had different opaque `PapyFile` type names from their existing providers.
An explicit `menus::PapyFile` forward declaration in `renderer_texture_descriptor.h` gives all three references their canonical type.
The existing target bodies remain at `0x005E9740`, `0x005E9A00`, and `0x005EA190`.
The fix retains the original pointer, register, and stack arguments. It adds no linker alias, function body, or recovered-function count.
The private proof checks the actual caller relocations and one existing owner for each canonical target.

Fresh complete exports remain in `.local/menus/view-event-graph`.
The proof `.local/menus/view-event-static.ps1` checks every original byte and every instruction address and length.
It checks nine complete current bodies, calling conventions, stack cleanup, canonical providers, and the exact native graph counts.
It checks the original switch targets and each compiled switch target before it separates code, switch metadata, and compiler stack descriptors.
It checks source order, frame captures, incoming-word aliases, callback arguments, failure behavior, and canonical texture binding names.
Private Debug and Release proofs pass with matching `/Oy-` flags.
The shared event proofs pass in Debug and Release against the final objects and archives.
All six affected regression pairs also reach terminal success:

- `.local/menus/registry-finalizers-static.ps1`
- `.local/menus/registry-renderer-static.ps1`
- `.local/menus/registry-renderer-regressions.ps1`
- `.local/menus/registry-sort-static.ps1`
- `.local/menus/registry-update-static.ps1`
- `.local/menus/view-tables-static.ps1`

The event proof and first five regression scripts use `-Configuration Debug` and `-Configuration Release`.
The view-table script uses `-ObjectRoot build/nr2003_recovered.dir/Debug` and the corresponding Release directory.
The section-aware BFF regression proof retains the preceding legacy Release parser caveat.
No original executable or new event, resource, draw, or wait path ran during these checks.

## View-manager pump, input, and task-state profile

Twenty-three complete menu bodies add 1,779 original bytes and 614 native instructions. The menu count is now 758.
The canonical task-mode setter adds one core body, ten bytes, and three instructions.
The combined native graph contains eighty direct calls and ten indirect calls. One indirect call uses the `SendMessageA` import.
The source adds no storage owner.

| Complete native bounds | Source name | Bytes |
| --- | --- | ---: |
| `0060EFC0..0060F17E` | `pump_view_manager_0060efc0` | 447 |
| `0060F180..0060F21E` | `preprocess_view_event_0060f180` | 159 |
| `0060F220..0060F287` | `wait_view_close_0060f220` | 104 |
| `0060F290..0060F374` | `drag_view_object_0060f290` | 229 |
| `00613800..0061381D` | `query_view_drag_00613800` | 30 |
| `00613820..0061383D` | `query_view_close_00613820` | 30 |
| `0060EA60..0060EA7F` | `move_view_object_0060ea60` | 32 |
| `0060FC60..0060FC70` | `move_view_object_bridge_0060fc60` | 17 |
| `00619AB0..00619AE9` | `scaled_pointer_x_00619ab0` | 58 |
| `00619AF0..00619B1D` | `scaled_pointer_y_00619af0` | 46 |
| `0061A750..0061A7A7` | `poll_view_event_0061a750` | 88 |
| `0061A6D0..0061A74E` | `emit_view_ticks_0061a6d0` | 127 |
| `005D0FE0..005D0FE3` | `input_pointer_x_005d0fe0` | 4 |
| `005D0FF0..005D0FF3` | `input_pointer_y_005d0ff0` | 4 |
| `005FB040..005FB045` | `get_application_view_005fb040` | 6 |
| `005FB5B0..005FB62D` | `acquire_view_profile_005fb5b0` | 126 |
| `005FB630..005FB647` | `update_acquired_view_005fb630` | 24 |
| `005FB650..005FB678` | `release_view_profile_005fb650` | 41 |
| `005FB680..005FB69F` | `advance_active_view_005fb680` | 32 |
| `00610550..0061059A` | `select_view_overlay_00610550` | 75 |
| `006105A0..006105A9` | `defer_view_overlay_006105a0` | 10 |
| `006199A0..006199D2` | `enter_foreground_view_006199a0` | 51 |
| `006199E0..00619A06` | `leave_foreground_view_006199e0` | 39 |
| `005F8A30..005F8A39` | `core::set_foreground_request_mode_005f8a30` | 10 |

The complete pump retains event polling, press preprocessing, event dispatch, profile exchange, draw steps, foreground service, and the final audio drain.
It captures the dirty byte twice. Each snapshot survives all intervening callbacks before its original gate.
The selector uses wrapped register arithmetic followed by a store. It does not use a memory increment or decrement.
The final audio gate uses only the low byte from each audio result.
The pump retains the original resource and application-view reloads. It also retains the pending-selector clear after the overlay callback.

The press path retains the hit route, modal-resource gate, close query, and drag query.
Both wait loops retain their original event flags and draw order.
The drag path reads its incoming resource only after both initial coordinate calls.
It calls each coordinate provider twice during a move and retains the original wrapped differences.
The native reload at `0060F343` occurs before the caller removes both movement arguments.
Its effective stack location contains the saved original manager, not the second point word.
The source retains that captured manager across the movement callback.

The movement wrapper reads both incoming words after its first manager callback and captures them before its second manager callback.
The event poll reloads its actual incoming output word after each ring callback.
The tick emitter retains signed count gates, the limit of thirty-two, and the sequence increment before the availability call.
Only the first three words of its five-word packet receive defined values.
Inline assembly retains the final two words as raw compiled-frame bytes. Debug instrumentation can fill these bytes with its normal stack pattern.
No zero-filled packet replaces the native partial initialization.

The profile exchange reuses the canonical task-state providers.
The source reloads the active profile after acquisition and retains signed-high and unsigned-low maximum comparisons.
Its x87 block retains signed 64-bit input, both double accumulators, the decay multiplication, and the single memory `INC`.
The pointer-coordinate bodies retain raw float captures, signed integer `FILD`, single-precision multiplication, and the canonical x87 conversion provider.
The overlay selector retains the early guard, staged message argument, late guard, and canonical window and registry providers.
The foreground wrappers retain the captured depth across callbacks and the original flag/depth store order.

The gameplay call at `0061D820` remains an actual unresolved dependency in `core/game_server.h`.
Its complete 285-byte export is evidence only. This batch does not count or replace that gameplay body.
The task-mode setter reuses the existing owner at `00755A1C`.
Eleven other addresses remain undefined, unsized views in `view_manager_pump.h`. No guessed object or ring extent becomes storage.

Fresh complete exports remain in `.local/menus/view-manager-pump`.
The private compile script is `.local/menus/view-manager-pump-compile.cmd`.
The proof is `.local/menus/view-manager-pump-static.ps1 -Configuration Debug -Private`, with the corresponding Release configuration.
Both private proof runs reached terminal success.
The proof checks every original byte, every instruction boundary, complete current bodies, canonical references, calling conventions, and stack cleanup.
It checks each ordered direct or tail provider and each complete x87 stream.
Its frame checks cover negative captures, actual incoming arguments, dirty snapshots, the raw packet tail, and the pending-argument stack depth.
The shared pump proofs also reached terminal success in Debug and Release against the final objects and archives.
All six affected regression pairs reached terminal success:

- `.local/menus/view-event-static.ps1`
- `.local/menus/registry-finalizers-static.ps1`
- `.local/menus/registry-renderer-static.ps1`
- `.local/menus/registry-renderer-regressions.ps1`
- `.local/menus/registry-update-static.ps1`
- `.local/menus/view-tables-static.ps1`

The pump proof and first five regression scripts use `-Configuration Debug` and `-Configuration Release` without `-Private`.
The view-table script uses `-ObjectRoot build/nr2003_recovered.dir/Debug` and the corresponding Release directory.
The section-aware BFF proof retains the earlier Release parser limitation. No result claims that the legacy parser passes.
No original executable or new pump, wait, input, profile, or gameplay path ran.

## Application-view activation and renderer-mode selection

Twenty complete menu bodies add 1,514 original bytes and 518 native instructions. The menu count is now 778.
Their native graph contains thirty-one direct calls and twenty-four indirect calls, plus the original tail transfers.
The source adds no storage owner.

| Complete native bounds | Source name | Bytes |
| --- | --- | ---: |
| `005FB070..005FB272` | `activate_application_view_005fb070` | 515 |
| `005FB280..005FB2B0` | `deactivate_application_view_005fb280` | 49 |
| `005D35A0..005D35EA` | `query_renderer_modes_005d35a0` | 75 |
| `005D3600..005D36B9` | `select_renderer_mode_005d3600` | 186 |
| `0060EDD0..0060EEC5` | `select_view_mode_0060edd0` | 248 |
| `00619A30..00619A53` | `set_foreground_rectangle_00619a30` | 36 |
| `005D10B0..005D10F3` | `set_input_rectangle_005d10b0` | 68 |
| `005FAFA0..005FAFC3` | `push_application_view_005fafa0` | 36 |
| `005FAFD0..005FAFFA` | `replace_application_view_005fafd0` | 43 |
| `005FB000..005FB016` | `pop_application_view_005fb000` | 23 |
| `005FB020..005FB038` | `clear_application_view_005fb020` | 25 |
| `005FB050..005FB05D` | `set_previous_application_view_005fb050` | 14 |
| `0060E930..0060E945` | `request_view_exit_0060e930` | 22 |
| `0060E910..0060E925` | `run_view_manager_0060e910` | 22 |
| `005FB6A0..005FB6DA` | `run_application_views_005fb6a0` | 59 |
| `005FB6E0..005FB6F4` | `route_application_event_005fb6e0` | 21 |
| `005FBA00..005FBA15` | `clear_application_registry_flag_005fba00` | 22 |
| `0060E850..0060E865` | `set_view_resource_hook_0060e850` | 22 |
| `0060E890..0060E8A5` | `set_view_event_hook_0060e890` | 22 |
| `0060E2A0..0060E2A5` | `application_fullscreen_0060e2a0` | 6 |

The activation body retains the application-mode gate, readiness callback, resource backlink, viewport query, and optional renderer-mode change.
Its five output pointers refer to the original fields of one contiguous 32-byte packet.
The source retains all callback changes to that packet and stages three mode arguments before the manager callback.
It reloads the renderer surface after a mode change and retains unsigned dimension conversion through signed 64-bit `FILD` inputs.
The aspect branch retains the x87 comparison status, both conversion calls, wrapped difference, and signed half calculation.
The original height remains in `ST0` at the branch join. Both paths retain the original scale and reciprocal stores.

The mode query retains the cached auxiliary object, low-byte refresh flag, release callback, global clear, and renderer query.
It reads its actual incoming output pointer after callbacks. A failed renderer query does not replace that output.
The mode search captures its width and format only after the first count callback.
It reloads its actual incoming height after each candidate-height callback.
Its count comparison remains unsigned, and each iteration reloads the callback-mutable mode-list pointer and count.
The successful path retains the current-surface shortcut, mode selection, foreground rectangle, and registry refresh.

Renderer selection retains the context gates, incoming-mode capture, selection callback, height query, and width query.
The store at `005D364E` replaces the actual incoming mode word with the queried width.
The subsequent `FILD` reads that same positive frame word. The floating-point status remains in a separate negative frame word.
The source retains wrapped multiplication by four, signed division by three, signed half calculation, and the native hardware `IDIV`.
Divide-by-zero and signed-overflow faults remain possible. The source does not replace them with an error return.
The context store remains after that division.

The foreground rectangle retains a separate argument frame for the input setter.
The input setter reads its vertical incoming words only after the horizontal stores.
It retains both signed-extent branches, wrapped endpoint arithmetic, and the original store order.
Application push, replace, pop, and clear operations retain previous-view routing, mode writes, and the canonical exit request.
The session loop retains the callback result comparison against one and the application-view reload after each callback.
The event and hook wrappers retain their actual incoming-word timing.

The new bodies reuse the canonical renderer objects, surface getter, registry methods, task-state view, and float constants.
Only three new addresses remain undefined, unsized views: `00F727B4`, `00F72871`, and `006F85D0`.
The source creates no duplicate renderer owner, guessed table extent, gameplay body, or replacement callback.
The unrelated eleven-byte destructor export remains evidence only and does not enter this count.

Fresh complete exports remain in `.local/menus/application-view-session`.
The compile script is `.local/menus/application-view-session-compile.cmd`.
The proof `.local/menus/application-view-session-static.ps1` uses `-Configuration Debug -Private` and the corresponding Release configuration.
Both private runs reached terminal success with matching `/Oy-` flags.
The proof checks every original byte, instruction boundary, current body, calling convention, stack cleanup, and ordered direct or tail provider.
It checks the packet addresses, staged arguments, native incoming-word alias, negative captures, live count, and late height read.
It compares the complete x87 instruction stream and each instruction's stack depth across all reachable branches.
The branch joins retain their original depths, and every return has a balanced x87 stack.
The integer proof uses bounded algebra for all signed 32-bit thirds and halves. It also checks 100,522 boundary and sample words.
The shared session proofs reached terminal success in Debug and Release against the final objects and archives.
All seven affected regression pairs also reached terminal success:

- `.local/menus/view-manager-pump-static.ps1`
- `.local/menus/view-event-static.ps1`
- `.local/menus/registry-finalizers-static.ps1`
- `.local/menus/registry-renderer-static.ps1`
- `.local/menus/registry-renderer-regressions.ps1`
- `.local/menus/registry-update-static.ps1`
- `.local/menus/view-tables-static.ps1`

The session proof and first six regression scripts use `-Configuration Debug` and `-Configuration Release` without `-Private`.
The view-table script uses `-ObjectRoot build/nr2003_recovered.dir/Debug` and the corresponding Release directory.
The section-aware BFF proof retains the earlier Release parser limitation. No result claims that the legacy parser passes.
No original executable or new activation, renderer-mode, input, session, or gameplay path ran.

## Application-profile prepare, session, and resource cache

Twenty-seven complete menu bodies add 2,472 original bytes and 900 native instructions. The menu count is now 805.
Their native graph contains eighty-seven direct calls and ten indirect calls, plus the original tail transfers.
The source adds no storage owner.

| Complete native bounds | Source name | Bytes |
| --- | --- | ---: |
| `005FAE60..005FAE6A` | `dispose_application_profile_005fae60` | 11 |
| `005FAE70..005FAE8D` | `unload_application_profile_005fae70` | 30 |
| `005FAE90..005FAEB4` | `load_application_profile_005fae90` | 37 |
| `005FAEC0..005FAF12` | `prepare_application_profile_005faec0` | 83 |
| `005FAF20..005FAF4E` | `finish_application_profile_005faf20` | 47 |
| `005FAF50..005FAF9B` | `run_application_profile_005faf50` | 76 |
| `005FB380..005FB39C` | `initialize_application_profile_005fb380` | 29 |
| `005FB750..005FB771` | `destroy_application_profile_005fb750` | 34 |
| `005FC5A0..005FC711` | `load_profile_cache_005fc5a0` | 370 |
| `005FC720..005FC764` | `unload_profile_cache_005fc720` | 69 |
| `00619CF0..00619D4F` | `create_profile_session_00619cf0` | 96 |
| `00619D50..00619D7D` | `run_profile_session_00619d50` | 46 |
| `00619D80..00619DB9` | `initialize_profile_session_00619d80` | 58 |
| `005FB780..005FB825` | `initialize_cached_view_005fb780` | 166 |
| `0060EB00..0060EB21` | `register_profile_session_0060eb00` | 34 |
| `0060E8B0..0060E8C2` | `enter_profile_session_0060e8b0` | 19 |
| `0060E8D0..0060E8E2` | `leave_profile_session_0060e8d0` | 19 |
| `005D0050..005D0059` | `clear_profile_input_005d0050` | 10 |
| `005D0030..005D0048` | `drain_profile_input_005d0030` | 25 |
| `005CFFF0..005D0020` | `clear_profile_input_state_005cfff0` | 49 |
| `0061A8C0..0061A8CB` | `bitmap_width_0061a8c0` | 12 |
| `0061A8D0..0061A8DB` | `bitmap_height_0061a8d0` | 12 |
| `0061AA20..0061AA2F` | `store_profile_bitmap_0061aa20` | 16 |
| `0061AA50..0061AA50` | `release_profile_bitmap_0061aa50` | 1 |
| `00611F50..00612036` | `load_bitmap_name_00611f50` | 231 |
| `006146A0..00614741` | `load_profile_image_006146a0` | 162 |
| `00614750..00614A29` | `initialize_nine_image_view_00614750` | 730 |

The profile lifecycle retains cache loading, readiness flags, resource activation, modal sessions, and cleanup after callbacks.
The session constructors retain the original field stores and both allocation-failure paths.
The cached-view constructor reloads its actual incoming cache word only after successful outer allocation and the second allocator callback.
The deleting destructor reads its incoming flags byte after the destructor callback.
The registration wrapper captures its resource between two manager callbacks.

The cache loader writes the file-open result into its actual incoming cache argument word.
A separate negative-frame capture retains the original cache pointer. Later file operations reload the actual incoming file word.
The loader retains the exact 140-byte read, terminator store, mode branches, and resource constructors.
Unsupported modes return failure but retain the loaded header. Constructor allocation failure can still return success with a null resource.
A failed read frees the header, clears the cache after that callback, and closes the file.
The unload path retains the bitmap release, deleting callback, header release, and final cache clear.

The complete nine-image constructor loads every suffix from zero through eight before its readiness gate.
Two result bytes replace only the low bytes of the actual incoming words. Their upper bytes remain unchanged.
Later scratch stores replace the first incoming word with a resource pointer and the second with six height results.
The source reloads those actual words after callbacks. It retains all eighteen height calls, captured raw pointers, and comparison order.
A failed comparison clears the readiness byte but does not skip later comparisons.
The one-byte body at `0061AA50` is the complete native return instruction, not a replacement stub.

The single-name bitmap loader retains its 256-byte local buffer and the original unchecked writes.
It converts each unsigned input byte with the canonical lowercase provider and rescans the live input length after each callback.
It retains the last-period rule, five-byte extension copy, type gate, and release of a resource with the wrong type.
The image helper retains its signed suffix byte, unchecked 32-byte format buffer, late raw-output read, and six-word bitmap packet.
The source does not repair the native buffer-overflow behavior.

The input helper retains the two masks and the exact 256-word key range.
The queue wrapper reuses the canonical RTS providers. The session wrappers reuse the canonical view manager and pump.
All allocator, file, formatting, lowercase, resource-manager, base-constructor, and resource-order calls use existing canonical providers.
The five method tables remain undefined, unsized views. This batch does not claim a table owner or count its unrecovered entries.
The larger gameplay graph at `0061D820` remains evidence only. This batch adds no gameplay proxy or partial gameplay body.

Fresh complete exports remain in `.local/menus/application-profile`.
The compile script is `.local/menus/application-profile-compile.cmd`.
The proof `.local/menus/application-profile-static.ps1` uses `-Configuration Debug -Private` and the corresponding Release configuration.
Both final private proof runs reached terminal success with matching `/Oy-` flags.
The proof checks every native byte, instruction boundary, current body, calling convention, cleanup, and canonical provider.
It checks each ordered direct or tail graph except the cache loader, whose compiler layout needs a provider multiset and branch maps.
The fidelity proof checks the cache branches, negative captures, late incoming reads, and each intended positive-word write.
Its native control-flow analysis includes pending cdecl arguments when it computes incoming-word aliases.
The static provenance proof compares all nine image packets and all eighteen height arguments with their native callback read epochs.
It also checks the original manager capture across lowercase, load, and release callbacks.
The shared profile proofs reached terminal success in Debug and Release against the final objects and archives.
All eight affected regression pairs also reached terminal success:

- `.local/menus/application-view-session-static.ps1`
- `.local/menus/view-manager-pump-static.ps1`
- `.local/menus/view-event-static.ps1`
- `.local/menus/registry-finalizers-static.ps1`
- `.local/menus/registry-renderer-static.ps1`
- `.local/menus/registry-renderer-regressions.ps1`
- `.local/menus/registry-update-static.ps1`
- `.local/menus/view-tables-static.ps1`

The profile proof and first seven regression scripts use `-Configuration Debug` and `-Configuration Release` without `-Private`.
The view-table script uses `-ObjectRoot build/nr2003_recovered.dir/Debug` and the corresponding Release directory.
The section-aware BFF proof retains the earlier Release parser limitation. No result claims that the legacy parser passes.
No original executable or new profile, cache, session, input, or gameplay path ran.

## Profile-session events, tooltip processing, and child traversal

Twenty-nine complete menu bodies add 2,264 original bytes and 942 native instructions. The menu count is now 834.
Their native graph contains thirty-three direct calls and thirty-eight indirect calls, plus the original tail transfers.
The source adds no storage owner.

| Complete native bounds | Source name | Bytes |
| --- | --- | ---: |
| `00619F20..0061A0F6` | `dispatch_profile_session_00619f20` | 471 |
| `0061A100..0061A2BB` | `preprocess_profile_session_0061a100` | 444 |
| `0061A2C0..0061A326` | `hit_profile_tooltip_0061a2c0` | 103 |
| `0061A390..0061A3D6` | `previous_profile_focus_0061a390` | 71 |
| `0061A3E0..0061A414` | `first_profile_focus_0061a3e0` | 53 |
| `0061A420..0061A487` | `next_profile_focus_0061a420` | 104 |
| `0061A490..0061A4C0` | `last_profile_focus_0061a490` | 49 |
| `0061A4D0..0061A506` | `hit_profile_child_0061a4d0` | 55 |
| `006137C0..006137E5` | `hit_view_child_006137c0` | 38 |
| `0060E9A0..0060E9B7` | `profile_event_flag_0060e9a0` | 24 |
| `00619E90..00619EBC` | `set_profile_hover_00619e90` | 45 |
| `00619EC0..00619EED` | `set_profile_focus_00619ec0` | 46 |
| `00619EF0..00619F19` | `update_profile_hover_00619ef0` | 42 |
| `0061A330..0061A357` | `select_profile_point_0061a330` | 40 |
| `00619DD0..00619DE4` | `enter_profile_focus_00619dd0` | 21 |
| `00619DF0..00619E11` | `leave_profile_focus_00619df0` | 34 |
| `005FB890..005FB894` | `enable_cached_view_005fb890` | 5 |
| `005FB8A0..005FB8A4` | `disable_cached_view_005fb8a0` | 5 |
| `00619E20..00619E5F` | `register_profile_child_00619e20` | 64 |
| `005FBAD0..005FBBC6` | `add_cached_view_child_005fbad0` | 247 |
| `00613780..00613787` | `bind_view_identity_00613780` | 8 |
| `00619E60..00619E8C` | `remove_profile_child_00619e60` | 45 |
| `005FBC00..005FBC7E` | `remove_cached_view_child_005fbc00` | 127 |
| `00613790..00613797` | `unbind_view_identity_00613790` | 8 |
| `006137A0..006137A4` | `unbind_view_identity_bridge_006137a0` | 5 |
| `00609D20..00609D34` | `clear_view_parent_00609d20` | 21 |
| `005FC530..005FC540` | `notify_cached_child_removed_005fc530` | 17 |
| `0060EAE0..0060EAFF` | `remove_profile_allocation_0060eae0` | 32 |
| `005FBBD0..005FBBF7` | `delete_cached_view_child_005fbbd0` | 40 |

The dispatch body retains handler interception, tooltip processing, readiness gates, keyboard routing, pointer routing, and child-event forwarding.
It captures the original event pointer before callbacks and uses its actual incoming argument word for the child-list end.
The child loop reloads that end after callbacks. Pointer branches retain wrapped coordinate subtraction, live event flags, and late focus reads.
The hover and focus methods retain their original notification order and captured incoming child values.

Tooltip processing retains the delayed counter, wrapped task-rate comparison, pointer snapshots, and the original show and hide callbacks.
Its event argument word later stores the pointer-event flags. Both later flag branches read that actual word after callbacks.
The show packet preserves the actual post-callback `ECX` upper bytes and replaces only `CL` with the live flag byte.
It passes all four full argument words. The source does not replace this raw word with a normalized Boolean value.
The reverse hit search captures X before callbacks and reads the actual incoming Y only after the rectangle callback and left gate.
A successful hit returns a fresh list-cell read, not the earlier child capture.

The child registration method retains duplicate detection, notifications, registry binding, list growth, copying, and append order.
The allocator writes its result into the actual incoming child argument word. A separate negative capture retains the original child.
The copy loop and post-free buffer store reload that incoming allocation word. Allocation failure still returns success without appending a child.
The removal method retains registry unbinding, parent clearing, list shifting, and the original incoming-child reload after a shift.
The session-removal wrapper restores the original frame and jumps directly to the canonical removal body.
An ordinary call with a new argument copy cannot preserve that alias.

Ghidra combines the removal body and wrapper into one discontiguous function. The proof counts their separate 127-byte and 45-byte ranges once.
The small ABI shell saves and restores `EBX`, `ESI`, `EDI`, and `EBP`, and restores the original receiver before its tail jump.
The pointer wrapper stages Y on the actual outgoing stack before the X callback in both configurations.
The allocation-event wrapper stages both arguments before its second manager callback.

The focus search starts at the matching cell, not its successor. The previous-focus loop can therefore repeat a child without progress.
The source retains this native behavior. It does not add an advance, bounds repair, or termination substitute.
The source reuses canonical registry, manager, pointer, task-rate, allocator, and release providers.
View activation and layout parsing remain unresolved workflow boundaries. This batch does not claim a complete startup or gameplay path.
No new table extent, data owner, replacement callback, or partial body enters the count.

Fresh complete evidence remains in `.local/menus/profile-workflow`.
The compile script is `.local/menus/profile-workflow-compile.cmd`.
The proof `.local/menus/profile-workflow-static.ps1` uses `-Configuration Debug -Private` and the corresponding Release configuration.
Both final private proof runs reached terminal success with matching `/Oy-` flags.
The proof checks every original byte, instruction boundary, complete current body, calling convention, cleanup, and canonical provider.
It checks ordered direct-provider graphs, with branch maps for the two dispatch bodies whose compiled block order differs.
The focused checks cover all thirty-eight native virtual slots and argument counts, with complete native and compiled stack control-flow graphs.
Release combines two equivalent pointer-event callbacks into one block. The proof records that one-site merge explicitly.
Frame checks cover negative captures, actual incoming words, partial-byte packet construction, staged arguments, and the shared tail frame.
Readable branch maps retain callback capture and reload order, including late rectangle coordinates and current list-cell reads.
Shared workflow proofs and all nine affected regression pairs reached terminal success in Debug and Release against the final menu-only archives.
The regression pairs cover application-profile, activation/session, pump, event, finalizers, renderer, section-aware BFF, registry update, and view-table owners.
The legacy Release BFF parser limitation remains unchanged. These bounded static checks do not prove general integer or runtime equivalence.
No original executable or new session, input, tooltip, activation, layout, or gameplay path ran.

## Cached-view activation and binary layouts

This batch adds twenty-two complete bodies, with 3,940 native bytes and 1,328 instructions.
They contain 107 direct calls and sixteen indirect calls. The menu total becomes 856 bodies.

| Native start | Source body | Bytes |
| --- | --- | ---: |
| `005FB830` | `dispose_cached_view_005fb830` | 83 |
| `005FB8E0` | `activate_cached_view_005fb8e0` | 273 |
| `005FBA20` | `deactivate_cached_view_005fba20` | 176 |
| `005FC7A0` | `destroy_cached_view_005fc7a0` | 34 |
| `00619DC0` | `dispose_profile_session_00619dc0` | 11 |
| `0061A5A0` | `destroy_profile_session_0061a5a0` | 34 |
| `00613770` | `bind_cached_view_00613770` | 15 |
| `006137F0` | `cached_view_rectangle_006137f0` | 7 |
| `0060DCF0` | `instantiate_layout_0060dcf0` | 277 |
| `0060DE10` | `load_view_layout_0060de10` | 325 |
| `0060DF60` | `release_layout_resources_0060df60` | 87 |
| `0060DFC0` | `free_view_layout_0060dfc0` | 34 |
| `0060DFF0` | `dispatch_layout_event_0060dff0` | 116 |
| `0060E070` | `find_layout_record_0060e070` | 61 |
| `0060E1C0` | `bind_layout_events_0060e1c0` | 42 |
| `0060D4D0` | `position_layout_0060d4d0` | 414 |
| `00609FB0` | `move_layout_resource_00609fb0` | 45 |
| `0060E0B0` | `bind_layout_event_0060e0b0` | 135 |
| `0060E1F0` | `insert_layout_event_0060e1f0` | 81 |
| `0060E250` | `find_layout_event_0060e250` | 35 |
| `005FADC0` | `invoke_layout_handler_005fadc0` | 125 |
| `0060D680` | `create_layout_resource_0060d680` | 1530 |

Activation retains identity binding, cached-resource loading, callbacks, event binding, registry updates, and foreground transitions.
The binary loader checks the sixteen-byte header, version eight, and 1,137-byte records.
Its file output replaces the actual incoming filename word. Binding allocation likewise replaces its actual incoming argument word.
Event callbacks receive the original incoming event-word address, not a copied local.
The source retains native early leaks, dangling failed-read output, failed-load activation flags, equal-key tree replacement, and reverse resource teardown.

The factory retains all twenty-seven selector entries, including five failure cases, allocation sizes, constructor targets, and result stores.
Case four keeps four raw color DWORDs pending across later parser calls.
Case eight keeps its raw color, sixteen-byte rectangle, and text packets.
The rectangle and text buffers are separate after accounting for four pending arguments at `0060DB51`.
Their effective addresses are entry `ESP` minus `2010h` and `2000h`, respectively.
The actual constructors, color parser, rectangle adapter, and text services remain audited unresolved dependencies, without replacement implementations or body counts.

Evidence remains in `.local/menus/profile-layout` and `.local/core/track-frame`.
Complete source and native instruction review passes. Private Debug and Release compilation and whole-function checks pass.
The checks cover every native byte, instruction boundary, complete COFF body, calling convention, cleanup, and provider.
They cover all twenty-seven compiled selector paths, exact color packets, sixteen callback slots and arities, complete stack control-flow graphs, and incoming-word aliases.
Existing resource tables, catalog, and directory views remain undefined and unsized. No new data owner enters the count.
These bounded static checks do not prove general integer or runtime equivalence. No original executable or new layout path runs.
Shared Debug and Release builds and whole-function proofs pass, with one exact archive definition for each recovered body.
The ten scoped workflow, profile, activation, registry, renderer, and view-table regression pairs pass in both configurations.

### Layout controls, sprites, and text services

This batch adds 21 complete bodies. The menu total becomes 877.
The native bodies contain 3,436 bytes and 1,137 instructions.
They contain 71 direct calls and 11 indirect calls. This batch adds no native data owners.

| Address | Bytes | Function |
|---|---:|---|
| `0x00609880` | 615 | Common layout base |
| `0x0061ABF0` | 39 | Button base |
| `0x0060AC10` | 143 | Button list |
| `0x0060B460` | 469 | Button control |
| `0x00613BB0` | 163 | Text control |
| `0x00613E10` | 143 | Rectangle control |
| `0x00613F50` | 293 | Bitmap control |
| `0x006143C0` | 105 | Empty control |
| `0x00613D00` | 50 | Text color |
| `0x00609C90` | 23 | Identity enable |
| `0x00615260` | 160 | Text sprite |
| `0x00615640` | 74 | Rectangle sprite |
| `0x00615880` | 186 | Bitmap sprite |
| `0x00615940` | 180 | Scaled bitmap sprite |
| `0x00613980` | 60 | Empty sprite |
| `0x00612040` | 150 | Font load |
| `0x005F9730` | 225 | Text translation |
| `0x005FA970` | 83 | Color parse |
| `0x00486B00` | 32 | Rectangle initialization |
| `0x006153B0` | 68 | Text identifier |
| `0x00615520` | 175 | Text automatic size |

The source uses six new translation units and `layout_controls.h`.
The existing factory uses the canonical declarations from this header. Its body does not change.
Factory selectors 0, 5, 6, 9, 11, and 25 reach these complete control and sprite constructors.
The source reuses the canonical resource manager, bitmap dimensions, BFF width, string copy, scanner, and application-instance providers.
The new table and string references remain unsized external declarations. This batch does not define their storage.

The source retains the actual incoming cursor, source, and X-word aliases.
It retains the native argument words across singleton, bitmap-dimension, and application-instance callbacks.
The rectangle stores retain their original input-read order. The color parser retains the original result after a failed scan.
The button retains its original allocation and resource-failure behavior.
The text constructor retains its late argument reads and four byte stores into the incoming X word.

The automatic-size entry retains the original EAX upper 24 bits. Its worker replaces only AL before the full DWORD argument reaches BFF width.
The setter returns the full EAX word from translation or its virtual callback.
The constructor saves this result across both resize gates, then restores it before automatic sizing.

The identity-enable body retains the complete 23-byte virtual tail jump.
The source retains both ordered x87 streams and the original signed half-width calculation.
The text translator retains its 0x1100-byte scratch buffer and original fallback behavior.

The private evidence is in `.local/menus/layout-controls`.
The complete button stream is also in `.local/core/track-frame/0060b460.asm`.
The proof covers every native byte and instruction boundary against the original PE image and complete Ghidra streams.
The COFF checks cover exact function names, calling conventions, return cleanup, canonical references, and current object timestamps.
The checks include the complete readable worker behind the automatic-size entry shell. This worker does not add another recovered-body count.
The checks cover nine virtual-call packets, two Win32 imports, stack depths, negative captures, and actual incoming-word writes.

The static paths cover 35 count/mode gates and 150 width/mode/pointer combinations.
An additional 180 instruction comparisons cover the composed setter return, callback packet, constructor gates, and raw EAX restoration.
Three changed compiled capture, callback, and restoration instructions fail these comparisons in both configurations.
These bounded checks do not prove general integer or runtime equivalence.

The final private Debug and Release compiles returned exit code zero.
Both private proof runs returned exit code zero with all 21 bodies present.
The proof commands are `.local/menus/layout-controls-static.ps1 -Configuration Debug -Private` and the corresponding Release command.
Shared Debug and Release builds and all 21 complete-body proofs pass, with one exact archive definition for each body.
The profile-layout, application-profile, and section-aware BFF and color-copy regression pairs also pass.

No original executable or new UI path ran.
Other factory constructors and text service `0x005FCF60` remain unresolved.
This batch does not claim a complete startup or gameplay workflow.

## Text-sprite lifecycle and callbacks

Nineteen complete bodies add 824 native bytes and 324 instructions. The menus total becomes 896 bodies.
The native streams contain twenty-one direct calls and twelve indirect calls.

| Address | Function | Bytes |
| --- | --- | ---: |
| `005FA9D0` | Wide-text length | 22 |
| `005FA9F0` | Wide-text copy | 40 |
| `005FAA90` | Wide-text equality | 80 |
| `005FDB50` | Draw origin | 4 |
| `006029C0` | Font top | 4 |
| `006029F0` | Read text origin | 21 |
| `00602A10` | Set text origin | 17 |
| `00602A30` | Move text origin | 42 |
| `00602A60` | Set text width | 10 |
| `00602A70` | Text-ready predicate | 11 |
| `00615300` | Dispose text sprite | 53 |
| `00615340` | Draw text sprite | 107 |
| `00615400` | Set byte text | 67 |
| `00615450` | Replace wide text | 154 |
| `006154F0` | Set font | 43 |
| `006155D0` | Wide-text fit predicate | 36 |
| `00615600` | Formatted integer fit | 57 |
| `00616F60` | Set text color | 22 |
| `00616F80` | Deleting text destructor | 34 |

These bodies close the genuine text-sprite callbacks used by the preceding setter and constructor.
The original dispatch entries and direct calls establish each provider. No partial table view becomes a storage owner.
Text replacement retains the original text pointer while allocation writes through its actual incoming word.
Its native failure mask, callback order, table reloads, pending length argument, and complete EAX results remain intact.
The wide-text comparison retains upper return bits on early paths. The copy retains ordered reads, forward overlap, and its end-pointer result.
Negative stack captures prevent compiler cursor and temporary reuse of the original incoming words.

Drawing retains pending text and color words across origin and font calls, late coordinate reads, and the final BFF packet.
Font, color, origin, fit, and deletion methods retain callback changes and their native cleanup widths.
The existing 175-byte automatic-size body at `00615520` receives an outgoing EAX correction, without another body count.
Its no-font path returns incoming EAX. Other paths return the final move callback result or the wrapped mode difference.
The wide formatter at `006C5990` remains an ABI-only declaration, not a recovered body.
All new format and table views remain undefined and unsized. No new data owner enters the count.

Private evidence remains in `.local/menus/text-sprite-methods`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, typed-interface, provider, and branch checks pass.
The checks cover all nineteen incoming-word contracts, twelve indirect packets, and pending aliases.
Each configuration passes 389 bounded comparisons across replacement, automatic sizing, move callbacks, equality, overlapping copies, font changes, and fit predicates.
Three changed decoded compiled instructions fail these comparisons.
The preceding twenty-one-body regression pair also passes, including 180 composed setter and constructor cases and three mutation checks.
These checks do not prove general integer equivalence, arbitrary physical stack aliases, or runtime equivalence.
No original binary, UI provider, model callback, or new runtime fixture runs.

## Session-ready byte getter

The foreground wait callback at `0057E0E0` calls the missing provider `004888F0` before its window callback.
The complete provider occupies `004888F0..0048891C` (45 bytes, twelve instructions).
It loads the player profile through `00444BB0`, with the existing name at `0073B6B0`.
It writes the zero-result flag to `0073B6AA` before the next call.
It then reads the session flag through `0043F840` and writes its zero-result flag to `0073B6AB`.
The return value is the address `008C5BD0`, not the pointer stored at that address.
These descriptive names are local names. The exports do not establish original source names.

Only the complete leaf `0043F840..0043F845` enters canonical source in `src/menus/session_ready.cpp`.
It reads one byte at `00894E26` into AL and returns, without assembly or a replacement provider.
Its storage view remains undefined and unsized. No new storage owner enters the build.

The private evidence is `.local/menus/foreground-window`.
Its static checker matches all 51 original bytes and the six-byte compiled leaf outside its genuine address relocation.
The optimized x86 compilation succeeds. The foreground body emits 42 bytes instead of 45.
Its second result uses a direct memory SETZ, and its return-address load precedes that store.
This difference leaves the original ECX result and the fault-stage EAX value unproved.
The full foreground proposal remains private and does not enter canonical source or the recovered-body count.
The foreground provider remains unresolved. Its profile loader and actual storage owners remain open boundaries.
Both normal Debug and Release objects now match the six native bytes after the genuine storage relocation.
The shared-object check is `.local/menus/foreground-window/session_ready_static.py`.
Its receipt is the adjacent `session-ready-shared-result.json`.
No original executable or new runtime fixture runs.

## Player-profile target reset

The complete player loader occupies `00444BB0..00444FBF`: 1,040 bytes and 325 instructions.
The private native read covers every byte through the final RET, without padding or an omitted tail.
The loader calls `0045AB30` before it clears car selections or registers profile values.
It then handles player-directory access, profile loading, name comparison, series selection, and two car-load attempts.
The shared early-failure path restores profile defaults and clears the car selections.
All returning paths call `0045AB20`, `0043F1C0`, `00441E50`, `00443180`, and the existing audio provider `00443FC0`.
The full loader remains unresolved. Its original REP operations, live registration flags, repeated provider reads, and cleanup order remain required.

Two small reset dependencies now have readable C++ source in `src/menus/player_target_reset.cpp`.
Entry `0045AB30..0045AB39` loads bank address `008B1C00` into ECX and tail-jumps to `00458970`.
Entry `00458A70..00458A7F` calls resource release `00458F70`, restores the captured bank, and tail-jumps to row release `00458AE0`.
The source reuses the existing `track_target_bank_008b1c00` symbol. Its complete storage extent remains undefined.
The release recovery below closes the three deeper declarations without substitute implementations.
These descriptive function names are local names, not recovered source symbols.

Private evidence remains in `.local/menus/player-profile-reset`.
The Debug and Release compiler trials match all 26 original instruction bytes after four genuine relocations.
The checks retain actual call and jump targets, the sole saved register, unchanged EDX, and tail-call cleanup.
The Debug object also contains six INT3 alignment bytes between the bodies. Those bytes are outside both function intervals.
Both normal Debug and Release object pairs now match the 26 original bytes after genuine relocations.
The shared checker is `.local/menus/player-profile-reset/static_check.py --shared`, with receipt `shared-result.json` in the same directory.
No original executable or runtime fixture runs. No full loader or storage-owner credit follows.

## Player-target release dependencies

Five complete native bodies now have readable source in `src/menus/player_target_release.cpp`.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `00458970..0045898B` | Save a dirty bank, release its contents, and clear its path | 28 |
| `00458F70..00459059` | Release the resources in each row | 234 |
| `00458AE0..00458B10` | Free the row allocations | 49 |
| `00459600..00459621` | Count valid classes | 34 |
| `00459630..00459646` | Classify an index | 23 |

Reset calls the genuine save provider `004589F0` only when byte four is nonzero.
It continues after a failed save. It clears byte five after both release stages.
Both release stages traverse the row slots at bank offset `55h` in reverse order.
Resource release processes two groups. Each class contains three pointer pairs at stride `54h`.
Each pair releases its second pointer before its first pointer. Each pointer store follows its actual destructor callback.
The code reads the row slot again between groups and before the final header cleanup.
Header cleanup retains its captured row while it releases offsets `50h`, `28h`, and zero.
Row release calls the existing native memory-free binding before it clears each slot.
The source retains wrapping counter arithmetic and the native signed check after the initial decrement.

The original classifier reads no bank state and accepts indices zero through three.
The original count calls that classifier for exactly those four fixed indices. Its exact numeric result is four.
The source uses this result directly, without another provider or a guessed class table.
Seven retained direct count calls replace the arithmetic flags before a conditional branch.
All three retained classifier calls consume AL. One caller also uses EDX immediately after its AL check.
Both normal build objects preserve ECX and EDX in the classifier.
Both normal count bodies contain only `MOV EAX,4` and `RET`, so they preserve the other registers.
This evidence supports the observed caller contracts. It does not establish identical physical stack writes or exception stages.

Private evidence remains in `.local/menus/player-target-release`.
The static checker verifies complete decoding of all 368 native bytes.
It checks the helper contracts in the actual Debug and Release objects and the original direct callers.
Its shared receipt is `shared-result.json`.
One test-only fixture runs the reconstructed code with controlled providers and storage.
The fixture passes in Debug and Release after the final source change.
It covers empty and negative counts, null rows, failed saves, reverse order, callback changes, captured rows, and stores after callbacks.
Its source and results remain private. No original game code, asset, or module runs.

The next section closes the dirty-save declaration at `004589F0`.
Virtual destructor targets, the allocator backend, and the complete bank owner remain open boundaries.
These checks do not prove arbitrary memory aliases, physical frame identity, or complete player-loader compatibility.

## Dirty-bank profile save

The complete Main provider `004589F0..00458A4E` contains 95 bytes and 44 instructions.
Its readable C++ source is `src/menus/player_target_save.cpp`.
The reset body calls it only for a dirty bank. That caller ignores its return value before the release stages.

Native REPNE SCASB scans the path at bank offset five with an initial count of `FFFFFFFFh`.
The scan retains the actual direction flag. It does not contain CLD.
The source captures that flag with the compiler intrinsic `__readeflags` and retains each byte read through a volatile pointer.
An empty path returns zero before any provider call. The complete scan remains present for a nonempty path.

The provider changes to the home directory, then changes to the bank path.
Each directory result must equal one. Other nonzero values still fail.
Only after both calls does it read the filename pointer at `00734384`.
It passes file ID `1Eh` and that pointer to the existing profile-save import.
Only a save result of one triggers the dirty-byte clear at bank offset four.
Failure returns zero without that clear. Changes from earlier providers remain visible.
The source adds no directory restoration, rollback, null-pointer substitution, or substitute persistence provider.

The filename cell initially points to `00734374`, the original `playrecs.ini` string.
Its canonical declaration is an undefined, unsized pointer view. It does not establish a storage owner or an immutable pointer.
Main thunk `005CFD44` jumps through IAT cell `006E96A4`.
The actual import names `ProfileManager::Save`, with hint 113. RTS export ordinal 114 binds that name to `10010E30`.
The Main import boundary remains intact. The next section recovers the RTS serializer; complete component replacement remains separate work.

Private evidence remains in `.local/menus/player-target-save`.
The static check covers the complete native body, original import/export binding, compiled provider-call order, late filename read, and direction capture.
Both private compiler configurations succeed.
One test-only reconstructed fixture passes in Debug and Release without original game code or real file writes.
It covers empty paths, exact success values, failed saves, callback changes, late filename replacement, and null filename pointers.
A guard-page case requires the complete forward scan to fault before any provider call.
A second case requires a backward scan to reach its terminator without a read of the inaccessible forward page.
Both normal Debug and Release objects also pass the static check and the same reconstructed fixture.
These checks do not prove arbitrary stack aliases, identical fault registers, or complete filesystem and profile-save behavior.

## RTS profile persistence

Three complete bodies add 953 native bytes and 323 instructions.
The source files are `src/menus/rts_profile_save.cpp` and `src/menus/rts_profile_serialize.cpp`.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `10010E30..10010E6A` | `ProfileManager::Save` | 59 |
| `10011AF0..10011E36` | Serialize the selected profile file | 839 |
| `100065C0..100065F6` | Format and write a file buffer | 55 |

Save reuses its filename word as the file output slot, retains late identifier and file reads, and closes after serializer failure.
The serializer retains native node order, fresh virtual-table reads, separate text buffers, captured modes, late fields, and wrapping padding arithmetic.
Mode zero still calls the text provider. Mode one omits only its value text.
Output errors do not change serialization success. The close result does not replace the serializer result.

A null value tree leaves the section unchanged and can stall forever. The source retains this native behavior.
The formatter retains its 1,024-byte buffer and passes a negative formatting result as the original unsigned write length.
Seven format strings remain undefined, unsized views. No new data-owner bytes enter the count.
The Main import remains unchanged. A replacement RTS component, its exports, and complete data ownership remain open work.

Private evidence remains in `.local/menus/rts-profile-save`.
The checks cover all native spans, local branches, six virtual slots, string views, and unique normal archive membership.
Both normal archives bind eleven actual supporting providers and the genuine next-node alias to `100024C0`.
Fixtures link the three actual Debug or Release objects and pass callback, mode, traversal, late-read, error, and padding cases.
The receipts are `shared-result.json`, `provider-bindings.json`, and `fixture-result.json`.
The test-only providers and storage do not run original game code or write real files.
These bounded checks do not establish arbitrary frame identity, every callback, or complete component compatibility.

## Private queue-item dispatch check

Main `0064C690..0064C6C6` contains 55 bytes and 22 instructions.
Known direct calls reach it from `0064C7A0` and `0064CDF1` within the queue-service graph.
The body calls virtual slot one before it samples state at receiver offset `34h`.
Only state `100000` reaches the later schedule read at offset `2Ch`.
Zero calls the real setter at `0064C420`. Other values except `FFFFFFFF` call the real cdecl scheduler at `0065ED40`.
These providers remain unrecovered, not synthetic callbacks or lock models.

One ordinary C++ candidate compiles once in Debug and Release. Both complete objects contain the same 62-byte instruction stream.
The native virtual call receives EAX equal to the table address.
The candidate instead loads the callback address into EAX before the call. This changes the actual callback input.
On the `FFFFFFFF` return route, the candidate adds `OR EAX,-1` after the equality comparison.
The native comparison leaves ZF set and SF clear. The candidate's OR leaves ZF clear and SF set.
The unchanged native-body check rejects both objects. No source variant or shared-build change follows.

The native capture remains in `.local/menus/queue-item-dispatch-0064c690-v1/capture-01.json`.
Its SHA-256 is `1f4d2fb2db3b8de2f126ccf61adcf57e7412cffbb3972ee977572ef1e32f4fee`.
The full-object receipt is the adjacent `inspection-01.json`, with SHA-256 `e22696d709d042bec34cc6a3d21ff3e9434740be552754d947d5672f34c7fb36`.
It retains 55 unchanged input identities, fourteen compiler outputs, both complete physical objects, symbols, auxiliary records, strings, and metadata.
The native positive control passes. Changed-opcode, changed-provider, and extra-code controls fail.
Complete metadata semantics, storage ownership, full callers, provider behavior, and drop-in compatibility remain unqualified.
No recovery credit, original execution, or recovered execution follows from this private check.

## Service owner and embedded worker

The queue scheduler's real owner slot is Main DWORD `00F9CF4C`, not a new menu-specific singleton.
Initializer `0065E4E0` publishes its receiver at `0065E587` before the final interface and flag stores.
Activation sets receiver BYTE `+A0` before its setup providers. Shutdown clears that byte before its actual stop and drain graph.

Destructor `0065E810` clears the global at `0065E85F`, after interface release and socket cleanup but before the remaining member destruction.
The observed clear has no current-owner identity guard.
An independent Boolean owner or a guarded clear does not preserve this ordering.

Core construction calls `0065E5C0`, which reaches that publisher, then stores the returned object into distinct slot `00F9CD58`.
The slots refer to the same object on this successful path, not through a permanent storage alias.
A fallback allocation reaches the same publisher through `0065EDE0` and `0065E760`.
The slot lies beyond the PE section's bytes stored in the file.
These observations do not establish a complete source owner or object lifetime.

Complete ledgers cover selector `0065EBA0` and its five catalog consumers, including scheduler `0065ED40`.
The selector replaces only AL with receiver BYTE `+A0` on a nonnull owner path. It retains the pointer's upper EAX bits.
The consumers perform separate later owner reads. They do not share an interchangeable cached-pointer or normalized-Boolean contract.

The original table prefix at `006FCC00` links owner member `+C4` to uncataloged loop `0065F000` through slot `10h`.
That complete 31-byte loop caches the global owner once, separately from its incoming member receiver.
It calls the real service with duration twenty and second argument zero, then rereads the member's stop byte at `+04`.
The stop helper writes that same byte, at owner offset `C8h`, before its virtual stop call.

The loop retains the service's upper EAX bits and replaces only AL with the terminating stop byte.
Its final flags come from TEST AL. A generic fresh-owner loop or zero-duration-only service model changes this consumer.

Evidence remains in `.local/menus/service-owner-00f9cf4c-v1`.
The base capture SHA-256 is `42b124210fce8b7cb6f3bf797715a246bd58b149c0dbc1fbd8e326ff7e2e2a69`.
The worker capture SHA-256 is `b98c3733a7aa03e2d370e0f212593796f4244f2406585b2342449baf7c364eda`.
Independent inspection matches 33 base inputs and eighteen worker inputs across 42 distinct paths.

It also matches all 251 ledger bytes, 86 instruction rows, 25 supporting raw spans, store landmarks, transfer operands, and table prefixes.
The larger lifecycle and worker bodies retain raw evidence without complete instruction qualification.
The literal scan does not exclude computed-address references. Seven table words do not establish a complete table extent.
No compiler, source owner, recovery credit, original component, or recovered runtime follows from this trace.

## Worker join boundary

The source now supplies Main `006592D0..006592DC`, the complete thirteen-byte worker join method.
Both private and normal Debug and Release objects match all five native instructions and the genuine import binding.
The sole DIR32 operand at offset eight names `__imp__WaitForSingleObject@8`.
Original IAT `006E92A0` names `kernel32.dll!WaitForSingleObject`.
The complete twenty-nine-byte dispatcher `006562F0..0065630C` reaches this method through original table slot `006FCC04`.

The method loads the actual handle at receiver `+14` before either argument push.
It passes that handle and `FFFFFFFF` to the real wait provider, then returns its full DWORD result.
The native sequence retains relative stack writes, provider-entry registers, arithmetic flags, imported CALL, and plain RET.
The partial handle view defines no worker owner, table, event model, or replacement wait provider.
Actual wait behavior, provider faults, and possible nonreturn remain genuine provider boundaries.

The private receipt is `.local/menus/worker-join-006592d0-v1/inspection-01.json`.
Its SHA-256 is `fb1c271cb35d79b77203e9b5322c22d4ee95674674d21b80a24e236f05e59db4`.
It retains 68 unchanged input identities, both complete physical objects, and positive and negative controls.
The normal receipt is `.local/menus/worker-join-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `8bf826bc760c113b444b6a8e0fe9c840011675d4e5f86c0c265291b2df2695c1`.
It retains 221 unchanged input identities and both complete normal objects, including symbols, auxiliary records, strings, and metadata.

Each archive grows from 1,713 to 1,714 members, with one method provider and no wait-slot owner.
All 1,702 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project and filter change only through the new source entry.
The protected checks retain 109 historical files and four explicit Main output-root counts.

The existing normal build defines `WIN32_LEAN_AND_MEAN`, which excludes the private headers' two UUID library directives.
The check retains that exact directive difference and its auxiliary length and checksum fields separately.
The normal object contains only the configured CRT and OLDNAMES defaults.
Complete metadata semantics, archive-index semantics, and complete external-write coverage remain unqualified.

The pre-edit snapshot retains 3,977 files. Independent inspection matches all 7,954 source and copy identities before the edit.
The menu total becomes 973 bodies. The project total becomes 3,929.

Final code mapping, absolute return addresses, complete worker lifetime, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Worker stop-event boundary

The source now supplies Main `006562D0..006562DA`, the complete eleven-byte event method at table slot `006FCC18`.
Both private and normal Debug and Release objects match all four native instructions and the real import binding.
The sole DIR32 operand at offset six names `__imp__SetEvent@4`.
Original IAT `006E91E4` names `kernel32.dll!SetEvent`.
The partial event view defines no handle owner, event model, or replacement import.

The method reads receiver HANDLE `+0C` before any argument push and returns the provider's full BOOL integer.
Its sequence retains provider-entry EAX, ECX, EDX, arithmetic flags, relative stack writes, imported CALL, and plain RET.
The actual event effects, faults, and possible nonreturn remain genuine provider boundaries.

The complete 38-byte dispatcher `006562A0..006562C5` writes stop BYTE `+04` before its virtual slot-18 call.
It reads its public argument only after that call, then optionally joins the worker.
The complete 118-byte shutdown caller clears owner BYTE `+A0` before three distinct stop calls.
Only its owner-`+C4` receiver has the established `006FCC00` table on the inspected paths.
The other receiver paths remain separate, not inferred aliases.

The private receipt is `.local/menus/worker-stop-event-006562d0-v1/inspection-01.json`.
Its SHA-256 is `7adc9cec0c887671b29d2acf18ac721657d7993344be263803b48bfef7234626`.
It retains 65 unchanged inputs, complete objects, native caller ledgers, constructor landmarks, and positive and negative controls.
The normal receipt is `.local/menus/worker-stop-event-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `f82733f6ac483bf7bf86c8cb51347fb76945dacf271e30cde8d0ba9350442e2c`.
It retains 224 unchanged input identities and complete physical objects, symbols, auxiliary records, strings, metadata, and bindings.

Each archive grows from 1,714 to 1,715 members, with one event-method provider and no event-slot owner.
All 1,703 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The protected checks retain 111 historical files, including both worker-join objects, and four explicit Main output-root counts.
The project and filter change only through the new source entry.

The existing lean-header definition excludes the private headers' two UUID directives, as in the preceding worker-join check.
Only that exact directive difference and its auxiliary length and checksum fields receive separate treatment.
Complete metadata semantics, archive-index semantics, and complete external-write coverage remain unqualified.

The pre-edit snapshot retains 3,979 files. Independent inspection matches all 7,958 source and copy identities before the edit.
The menu total becomes 974 bodies. The project total becomes 3,930.

Final code mapping, absolute return addresses, complete owner and event lifetime, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Worker start and priority instruction evidence

Two bounded static reads match 167 original bytes and 66 decoded instructions.
They cover `00659280..006592C5` and `00659300..00659360`.
The separate manual ledger also covers the twenty-byte start dispatcher, totaling 187 bytes and 74 instructions.
Original table slots `006FCC00` and `006FCC0C` establish the inspected start and priority entries.
Both owner-constructor member and table-store landmarks also match.

Start stores the creation result without a null-HANDLE guard.
Its captured priority selects whether priority and resume calls follow, not whether creation succeeds.
The virtual priority call receives the table in EDX, the creation result in EAX, and the receiver in ECX.
The later ResumeThread call uses a fresh HANDLE-field read after that callback.
Final POP ECX reads the mutable private thread-ID output word, not a guaranteed restored receiver.

The original twenty-byte priority jump table maps selectors zero through four to priorities two, one, zero, minus one, and minus two.
The unsigned default branch enters PUSH EAX at `00659355` after skipping the final case's MOV of minus two.
It therefore calls the actual SetThreadPriority provider with zero, including for negative signed selectors.
The imported provider and route-specific arithmetic flags remain actual boundaries.

All inspected conditional branches and priority-table targets land on captured instruction starts.
This establishes the named instruction ranges and their own computed branch targets, not a complete function-body union or catalog extent.
It does not prove every incoming entry, indirect caller, callback, or external callee.
Alignment and jump-table data remain separate from decoded instructions.

The receipt is `.local/menus/worker-start-priority-frontier-v1/llvm-01/result.json`.
Its SHA-256 is `1e516939b2636a04ee02c5761de081377a48cba3bbf57aff5b2ea34408d0a01f`.
Independent checks match all 26 current input identities, ten output identities, decoded rows, manual rows, and original table bytes.
The original private report and manual capture remain unchanged.

Complete callback `006591F0`, CRT creation `006CA8DE`, trampoline `006CA949`, and exit `006CA9E5` instruction contracts remain open.
Exception paths, thread-HANDLE lifetime, final mapping, and drop-in compatibility remain unqualified.
This evidence adds no source candidate or recovered-function credit.
No additional decoder, compiler, Ghidra process, original component, or recovered runtime runs during this review.

## Worker callback and CRT range correction

The original four reads and three supplemental reads now match 447 native bytes and 168 decoded instructions.
The supplement adds forty-nine bytes and twenty-two instructions without changing the earlier receipt or pre-supplement contract.
The combined contiguous partitions contain 134 callback bytes, 107 creation bytes, 156 trampoline bytes, and fifty exit bytes.
These partitions do not establish complete disjoint function-body unions or every incoming entry.

The catalog's 118-byte callback extent stops before its ordinary epilogue.
The sixteen-byte continuation restores FS, saved registers, and the frame before RET four at `00659273`.
The trampoline's 125-byte extent excludes exception entries `006CA9C6` and `006CA9DA`.
Their thirty-one captured bytes call actual CRT filter `006D0598` and exit provider `006C7AD0`.
Both original exception tables now point to captured instruction starts, not to qualified exception-dispatch semantics.

The exit range reaches actual `kernel32.dll!ExitThread` through IAT `006E9114`.
The following POP ESI and RET at `006CAA15..006CAA16` describe physical continuation only if that genuine nonreturning provider returns.
They do not authorize a returning replacement or prove that the normal path reaches RET.
The actual exit code is reread from its public stack word after callbacks and CRT context cleanup.

Independent checks match all twenty original input identities, forty-five supplemental input identities, raw outputs, and every decoded byte against the original PE.
The combined receipt retains 62 unchanged distinct inputs, both exception tables, and five genuine kernel32 import bindings.
It is `.local/menus/worker-callback-crt-frontier-v1/combined-review-01.json`.
Its SHA-256 is `c61515a593c9bcdce524dab5f878b76e1b5cd1348729869fb192b933a7c579ac`.
The supplemental receipt SHA-256 is `a8abfdabf514e2f092962ba4d26d840b1aeb23c35eec3f404ca41bf796715510`.

Worker filter `00656FD0`, handler `006CA5D0`, CRT filter `006D0598`, and exit `006C7AD0` remain genuine provider boundaries.
CRT context helpers, TLS and callback-slot ownership, exception behavior, thread-HANDLE lifetime, and final mapping remain unqualified.
This evidence adds no source candidate or recovered-function credit.
No additional decoder, compiler, original component, or recovered runtime runs during this review.

## Worker filter and existing canonical handler

Handler `006CA5D0..006CA68C` already has canonical source in `src/core/crt_seh_handler.cpp` and SafeSEH registration.
It is not a new missing menu stub or a replacement SEH model.
Its retained listing covers all 189 bytes and 73 instructions.
Both current handler objects match that native code with four exact call bindings to the existing unwind and notification providers.
This static check adds no handler recovery credit or new build result.

The worker filter `00656FD0..00656FDF` now has sixteen decoded bytes and six instructions.
It pushes its actual public pointer and calls `00656FE0` before caller cleanup and XOR EAX,EAX.
Its zero result does not replace that genuine callee, its side effects, faults, or possible nonreturn.
The handler's actual frame writes connect the worker's `[EBP-14h]` read to its record-and-context pointer pair.
For an intact frame and table with ordinary diagnostic return, the canonical handler follows the zero-filter and previous-minus-one route to result one.
This is conditional continue-search evidence, not complete OS exception-dispatch qualification.

The decoder receipt SHA-256 is `ee358468a1483427fe274eb540ceeb138ef6b10b08721f3c1cbb415e2a2929d3`.
Independent checks match all 28 input identities, six output identities, filter instructions, handler listing, both current objects, and scope-frame linkage.
The review is `.local/menus/worker-filter-handler-frontier-v1/review-01.json`.
Its SHA-256 is `9209410d8ae8cabfbde34e18fbde9fc4e74a3c63afcfe7454a744b0fd5eca40b`.

The complete `00656FE0` body, diagnostic exception behavior, final mapping, and worker lifetime remain unqualified.
No source candidate, generic thread or SEH fixture, decoder rerun, compiler, recovered runtime, or commit belongs to this review.

### Actual worker diagnostic instruction coverage

Four further static reads retain diagnostic entry `00656FE0..006573D1`, two exception-cleanup entries, and its installed handler thunk.
The main span contains 1,010 bytes and 297 instructions. All 26 ordinary branch targets match captured instruction starts.
All main instruction starts are reachable in the ordinary graph, with calls treated as returning.
Thirty direct calls reach fourteen distinct targets. Ten indirect calls remain genuine provider boundaries.
The sole ordinary RET occurs at `006573D1`, before fourteen NOP bytes.
This boundary comes from the actual epilogue, not the next catalog entry.

The installed thunk is `006DF196..006DF19F`, not the worker caller's canonical handler `006CA5D0`.
It loads `007091DC` into EAX and tail-jumps to actual language-handler boundary `006C7DC8`.
The retained metadata points to cleanup entries `006DF180..006DF18A` and `006DF18B..006DF195`.
They form receivers from the original exception frame and tail-jump to `006577E0` and `006598A0`, respectively.
Complete metadata semantics and those provider bodies remain unqualified.

The capture receipt is `.local/menus/worker-diagnostic-00656fe0-v1/llvm-01/result.json`.
Its SHA-256 is `9b73941bcfa2a0ffeba249ad2c9d6faca119f82a50a69e81c63e5dc870dd4717`.
Independent checks match all eighteen input identities, 1,042 original bytes, and 303 instruction rows across the four reads.
The later pure audit also checks all eighteen output identities, the ordinary graph, metadata bytes, and five actual Windows import bindings.
Its receipt is `.local/menus/worker-diagnostic-00656fe0-v1/audit-01.json`, SHA-256 `6ed713904d8ffc496626a8b20a53717170fcc6de57469bd5aa86bfd2e0e38506`.
Ordinary branch closure does not prove complete exception execution, callback behavior, storage ownership, or drop-in compatibility.
No source candidate, compiler, normal build, runtime execution, or recovery credit follows.

### Private diagnostic configuration getter check

The diagnostic calls getter `00656FA0..00656FA5` at `00657014`.
Its six native bytes move address `00F9CEB8` into EAX, then return without a data load.
The subsequent diagnostic reads use offsets eight and four from that returned address.
Those reads do not establish the complete configuration layout or its owner.

One fixed private Debug and Release pair succeeds. Both complete bodies match the six native bytes after address binding.
DIR32 at offset one names the undefined, unsized byte-array view with a zero addend.
Each object contains one public getter, one undefined view, and no extra helper or storage owner.

The complete-object receipt is `.local/menus/diagnostic-configuration-00656fa0-v1/inspection-01.json`.
Its SHA-256 is `d1bd563ff24e0b307dd5368081049a6fa2b6a2210baa30721c9470f608ed3531`.
It retains 77 evidence inputs, a positive control, 21 rejected mutations, and both complete physical objects.
Independent reconstruction matches all ten physical regions in each object.
Main has no base-relocation directory. Native preferred-address bytes and the candidate's COFF relocation remain distinct checks.
No canonical adoption or recovery credit follows. Normal integration, complete metadata semantics, storage lifetime, and final component mapping remain unqualified.

### Diagnostic configuration getter normal adoption

The canonical source now supplies `diagnostic_configuration_00656fa0` for the complete six-byte native body.
It returns the address of the undefined view at `00F9CEB8`, without a pointer load or storage definition.
The source changes only its quoted header name from the private candidate. The header remains byte-identical.

Both fixed normal library builds pass without warnings or errors.
Both complete bodies match all native bytes after DIR32 binding at offset one, with a zero addend.
Each object contains the sole public getter and one undefined configuration view, without a helper or state owner.
The complete Debug and Release objects contain 1,658 and 877 bytes.
Independent reconstruction matches all ten physical regions of each object.
The unchanged house policy permits only debug and checksum metadata differences from the private objects.

The normal receipt is `.local/menus/diagnostic-configuration-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `f3ee7fe160ed728a70a6b464d8cbbd7238f5f7c87777a01cae4dbfdd5b44f063`.
Independent inspection matches all 256 current evidence inputs.
Each archive grows from 1,718 to 1,719 members, with exactly one getter provider and no configuration-view definition.
All 1,707 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The generated project pair changes only through the new source item.

The protected checks retain 119 historical files and four explicit Main output-root counts.
The fresh `root-16` snapshot retains 3,987 files. Root independently matches all 7,974 source/copy identities before the edit.
Its receipt SHA-256 is `c2ed07f2c293c339506210ebe251d5b3eb0f3c405b5f2823d4471d7ec2028b75`.
The menu total becomes 975 bodies. The project total becomes 3,934.

Complete metadata semantics, external-write coverage, archive-index semantics, configuration ownership, final component mapping, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

### Diagnostic configuration initializer contract

The original initializer `00656DB0..00656DCC` contains 29 bytes and nine instructions.
It saves ECX, copies its high byte through `[ESP+3]`, and stores that byte at `00F9CEB8` before clearing EAX.
Three ordered DWORD stores then clear `00F9CEBC`, `00F9CEC0`, and `00F9CEC4`.
Bytes `00F9CEB9..00F9CEBB` remain untouched. The initializer restores ECX and returns EAX zero with the XOR flags.
These stores do not establish a zero-initialized configuration owner.

The twelve-byte wrapper `00656DD0..00656DDB` pushes callback `00656DE0` and calls genuine registration provider `006C4F40`.
Its `POP ECX` removes the callback argument and leaves that callback address in ECX.
It preserves the provider's EAX result and flags. The callback starts with opcode `A1`, not an empty RET.
Only that first callback byte enters this packet. Its complete body remains unqualified.

The pure manual ledger checks all 41 original bytes, thirteen instructions, eleven current inputs, and seventeen rejected mutations.
Its receipt is `.local/menus/diagnostic-configuration-init-frontier-v1/capture-01.json`.
Its SHA-256 is `7a542022136bc2ec6368946f4e6db21d4aa5a3b1e0a35acdda1575adeb9176ac`.
The retained catalog has no direct incoming caller for either entry, and the original file has no raw DWORD entry-address literal.
Those bounded checks do not prove a complete reference set, startup reachability, CRT reachability, or storage ownership.
No compiler, decoder, source implementation, runtime execution, or recovery credit follows.

### Diagnostic configuration exit contract

The selected callback `00656DE0..00656E1E` contains 63 bytes and seventeen instructions.
The actual registration operand identifies its entry. All local branches remain inside the selected entry-to-RET span.
The callback captures DWORD `00F9CEBC` once and skips release when that value is zero.
Otherwise, it reads the preceding byte and selects that byte's address.

A nonzero byte causes a decrement and byte write. A zero byte calls actual cdecl provider `00401CF0` with that address.
The existing provider name is `delete_no_track_object_00401cf0`. This contract does not requalify its allocator dependency.

Three late, ordered DWORD stores clear `00F9CEBC`, `00F9CEC0`, and `00F9CEC4` after the optional release.
The first flag and its padding remain untouched. Plain RET removes only the incoming return word.
The null route retains the TEST flags. The byte-update route retains DEC CL flags with CF zero.
The delete route retains provider register results and the final ADD ESP,4 flags.
Native instruction order retains the memory and stack fault boundaries.

The pure manual ledger matches sixteen current inputs, all original bytes, three local branches, and the genuine delete target.
All seventeen instruction mutations fail. No decoder, compiler, or runtime runs.
The receipt is `.local/menus/diagnostic-configuration-exit-frontier-v1/capture-01.json`.
Its SHA-256 is `10afd0ae28842ef046159510edd02b06dd502eb91221dc27c90bb2a8a3ea678d`.
The selected span does not establish a catalog extent, startup reachability, complete configuration type, or storage owner.
No recovered implementation or function credit follows.

### Private diagnostic exit check

The first actual compiler pair uses the unchanged source and existing Win32 definitions in the context checked at capture.
The earlier unrun packet retains its historical CMake identity. Exact baseline bytes prove the single networking-source addition for that transition.
Both compiles pass, but each body contains 64 bytes instead of native 63 bytes.
The native body uses EAX for the pointer and CL for the preceding byte. The actual body uses ECX and AL instead.

The native null route returns EAX zero and incoming ECX. The candidate returns incoming EAX and ECX zero.
The byte-update route and delete-provider entry also expose different pointer and byte registers.
The ordinary defined null-route and byte-update flags match. Matching flags do not repair the register and byte differences.

Both bodies retain the preceding-byte read before pointer decrement, the real delete argument, and the three late immediate zero stores.
Both leave the first flag and its padding untouched.

The complete-object receipt is `.local/menus/diagnostic-configuration-exit-context-v2/inspection-01.json`.
Its SHA-256 is `37f8b92be4f84162188e0fe2e1175411c3110984e448059033effd641cb01a1d`.
It retains 271 input identities and both complete objects, with ten physical regions per object.
Of these identities, 270 still match. The CMake identity is historical after two later networking-source additions.
The native positive fixture passes. Eighteen mutation controls fail per configuration.
Metadata remains intact, including existing UUID library directives, without a new metadata exception.

No source variant, compiler retry, canonical implementation, normal build, runtime execution, or recovery credit follows.

### Native diagnostic scratch cleanup

The complete native body at `006598A0..006598BB` contains 28 bytes and twelve instructions.
This cleanup differs from the rejected configuration exit at `00656DE0`.
The pure audit checks its original bytes, catalog extent, actual delete binding, metadata, and retained unwind witness.
Its receipt is `.local/menus/diagnostic-scratch-cleanup-006598a0-frontier-v1/audit-01.json`.
Its SHA-256 is `6d5c2079b3d55a57204ecd0fd67c9e4e4f7f0a92af8941f98902e63639753f72`.
All sixteen input identities match, and sixteen mutation controls fail.

Cleanup entry `006DF18B` forms ECX from incoming EBP minus `2798h`, then jumps to this body without another return-address push.
The body saves ESI, captures the receiver, and reads its pointer at offset four.
It calls genuine `delete_no_track_object_00401cf0` unconditionally, without a local null check.
The provider enters with ESP twelve bytes less than entry ESP and receives the incoming arithmetic flags.

After the provider returns, three ordered DWORD stores clear receiver offsets four, eight, and twelve.
Those stores occur with ESP four bytes less than entry ESP. They can overwrite provider changes or alias released storage.
The first DWORD remains untouched. Physical EAX returns zero, with the final XOR flags and a plain RET.
The native body does not establish a receiver owner, complete caller set, or full exception-handler protocol.
No source implementation, decoder read, compiler run, normal build, runtime execution, or function credit follows.

### Private diagnostic scratch cleanup check

The first readable proposal compiles once in Debug and Release through the unchanged genuine delete declaration.
Both bodies contain 40 bytes rather than the native 28 bytes.
The initial save, receiver read, argument, real delete binding, provider stack depth, and incoming flags match.
All three late zero values and their field order also match.

The native XOR clears EAX before all three stores.
The emitted body uses immediate zeros for the first two stores, then clears EAX before the third store.
A fault at either earlier store therefore retains provider EAX and ADD ESP,4 flags instead of native zero and XOR flags.
The final EAX zero and defined XOR flags match. Those matches do not repair the earlier fault states or longer instruction body.

The receipt is `.local/menus/diagnostic-scratch-cleanup-006598a0-compile-v1/inspection-01.json`.
Its SHA-256 is `d1baf7c9bad0d7b10992c44999473dc4d39e9fcc29437756c117f666f1fc357b`.
It retains 256 input identities and both complete objects, with ten physical regions each.
Of these identities, 255 remain current. The old CMake identity remains in the later getter-adoption baseline without a pin refresh.
The Debug object contains 30,976 bytes. The Release object contains 1,023 bytes.
Eighteen body controls and eight physical-object controls reject changes per configuration.
No source variant, compiler retry, canonical cleanup, normal build, runtime execution, or function credit follows.

The separate [volume getter](physics.md#volume-getter-normal-adoption) passes both normal object and archive gates.
That audio body changes the menu total to 976. It does not qualify this rejected cleanup or complete diagnostic lifetime.

### Native diagnostic file cleanup

The complete body at `006577E0..00657801` contains 34 bytes and twelve instructions.
It captures the stream pointer before it publishes address `006FCBC4` through the receiver.
Only a nonzero captured pointer reaches genuine close provider `006C8C99`, at provider ESP S-12.
The nonzero route removes the argument before the final stream-field clear.
The null route reaches that clear without a provider call.

The null route retains EAX zero and TEST flags. The other route retains provider EAX and stack-cleanup ADD flags.
The late clear, saved-word POP, and plain RET do not normalize those results.
The retained unwind entry forms ECX from EBP minus `2770h` and jumps to this cleanup.
That witness does not qualify the complete exception protocol or diagnostic lifetime.

The receipt is `.local/menus/diagnostic-file-cleanup-006577e0-frontier-v1/audit-01.json`.
Its SHA-256 is `75dd0dfc0c6906fede55f656fd3b38639281f1747e52641118fa61c91b1d8e62`.
All 34 input identities match, and 21 changed-input controls fail.
No table owner, full receiver type, source implementation, normal build, runtime execution, or function credit follows.

### Private diagnostic file cleanup match

The first fixed Debug and Release compiler pair passes for the readable cleanup proposal.
Both complete objects retain the exact 34-byte native instruction body after the two genuine operand bindings.
DIR32 at offset eight supplies address `006FCBC4`. REL32 at offset eighteen supplies existing close provider `006C8C99`.
The table remains an undefined address-only view without a new owner.

The match retains the early stream read, conditional provider packet, late immediate clear, and plain return.
The null route retains EAX zero and TEST flags. The called route retains the real provider EAX and stack-cleanup ADD flags.
All native memory operations and their fault stages remain in their original instruction order.

The private receipt is `.local/menus/diagnostic-file-cleanup-006577e0-compile-v1/inspection-01.json`.
Its SHA-256 is `1482d1f9eaa3def772826a859669ec6bd376183fdbb1075da8e33338a46d22b0`.
Of the 280 input identities, 279 remain current after normal adoption.
The sole historical CMake identity remains in the exact pre-adoption baseline without a pin refresh.
The complete private objects contain 17,239 Debug bytes and 1,054 Release bytes.
Each object retains ten physical regions and all metadata without normalization.
Twenty-one body controls and nine physical controls reject changes per configuration.
This private match alone adds no normal-build qualification, function credit, or drop-in component claim.

### Diagnostic file cleanup normal adoption

The canonical source is `src/menus/diagnostic_file_cleanup.cpp`, with its address-only declaration in `diagnostic_file_cleanup.h`.
Both normal Win32 builds retain the exact 34-byte body at `006577E0..00657801` after both native operand bindings.
The source calls the existing genuine close provider. The table remains undefined, without new storage or a claimed original type.
Only the source item enters CMake. No compiler flag changes.

The receipt is `.local/menus/diagnostic-file-cleanup-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `3a8c542d101c9ca8d117fe290acd71320f76e32114d3d967b7f04876a58fb89c`.
All 493 input identities remain unchanged during the check.
Each complete object retains ten physical regions. The Debug object contains 17,019 bytes, and the Release object contains 1,010 bytes.
Only the existing plain debug-metadata sections differ from the private objects.
Twenty-four changed-input controls reject changes per configuration, with a separate protected-identity control.

Each archive grows from 1,726 to 1,727 members, with one unique cleanup provider and the same unique close provider.
All 1,715 old non-MASM payloads remain byte-identical. Only timestamp bytes differ in the existing eleven MASM members.
All old compiler command groups remain unchanged. The protections retain 135 objects, twelve source proofs, and twenty proof identities.
The fresh preservation receipt retains 4,003 files and checks all 8,006 source and copy identities before adoption.

The menu total becomes 977 bodies. The project total becomes 3,942.
No runtime check, final-link qualification, complete component, or drop-in compatibility claim follows.

## Queue-service provider instruction coverage

The missing provider at `0064CD10..0064CEB8` now has a complete byte-bound Ghidra export.
Both routes in service `0065EBC0` reach this 425-byte body. Zero duration skips waiting and duration checks, not dispatch or reference cleanup.
Independent checks match all 145 instruction rows against the original PE bytes.
They also resolve all 21 local branch displacements and four direct CALL targets.
The native span SHA-256 is `2d92fd311a5a4acab370947dacdcef4a1dc48ab9e96cb3a738f283873c74bfe5`.

The second public stack word is mutable state, not an immutable copied budget.
The body replaces a negative value with the queue count and later decrements positive values in that same word.
It rereads the duration after callbacks and waiting. Callback order, reference reloads, lock depth, and the exception frame remain native obligations.

The final arithmetic flags come from `ADD ESP,1Ch` at `0064CEB3`, before `RET 8`.
The four direct providers remain `00640EF0`, `0065A250`, `0064C690`, and `0064C570`. Exception handler `006DE948` also remains outside this body.

The actual Ghidra child returns zero under read-only processing without analysis.
Its script requires exact project-memory bytes, an existing complete function boundary, and unchanged program state before export.
The separate strict project-identity check fails because four index timestamps change.
All nine project files and the separate `.gpr` retain identical names, sizes, and contents.
The launcher also changes the Java-preference timestamp without changing its contents. No timestamp restoration or capture retry follows this successful export.

Two earlier launches fail in Windows shell and launcher path handling. Their logs remain separate from the successful capture and its strict observer failure.

Evidence remains in `.local/menus/gameplay-queue-provider-frontier-v1/ghidra-byte-01`.
The independent assessment SHA-256 is `d633bae069c142eea16c5355f233777362fde668290f93e54ae212307bbd8afa`.
This export supplies instruction evidence, not recovered source or a complete queue model.
No source, provider, storage owner, or recovery count changes. No original executable or recovered runtime runs.

## Private counted-reference assignment check

The queue's dependency at `00640EF0..00640F40` contains 81 bytes, 39 instructions, and five local branches.
It releases the captured old reference before it acquires the next reference and stores the next pointer.
The actual imports are `InterlockedDecrement` at `006E91F4` and `InterlockedIncrement` at `006E91F0`.
A signed-nonpositive decrement result reaches virtual slot zero with argument one after another old-pointer test.

One readable C++ candidate compiles once per configuration. Both objects contain the same 67-byte body and the correct imported atomics.
The candidate preserves release-before-acquire order, but reads the next argument before the old slot.
The native body reads the old slot first. Both old-slot reads occur twelve bytes beneath entry ESP.

The native nonnull route restores EDI before the final field store. Its store occurs eight bytes beneath entry ESP.
The candidate merges both epilogues and stores twelve bytes beneath entry ESP, including the nonnull route.
It also omits the repeated old-pointer test before the virtual call.
For a zero decrement result, this omission changes callback-entry ZF from zero to one.
These input, fault, and callback differences reject the candidate.

The ordinary null-route final flags do not supply another mismatch.
The native zero XOR and candidate zero TEST have the same defined arithmetic flags. Both leave AF undefined.

The complete-object receipt remains in `.local/menus/reference-provider-00640ef0-v1/compile-inspection-01.json`.
Its SHA-256 is `ea612f755b633a9df4b02c83220c8c9ade580dff95f9fccb0cd03f4b1d62cad6`.
Independent inspection matches its seventeen inputs, sixteen compile-input rows across fifteen paths, and fourteen retained outputs.
Fresh original-byte reads match all 39 instruction rows and five branch targets.
The unchanged native gate rejects both objects. It also rejects opcode and import-binding mutations of its native reference.
Both complete physical objects remain available. Complete metadata semantics and the compiler's complete include closure remain unqualified.

The candidate remains private and rejected. No source adoption, normal build, state owner, or recovery credit follows.
The menu total stays 972 bodies. The project total stays 3,926.
No original component or recovered runtime runs.

## Private queue-node removal check

The next queue dependency at `0065A250..0065A28D` contains 62 bytes and 26 instructions, without branches.
It unlinks the node, calls reference release `0062BF00`, then calls the existing delete provider `00401CF0`.
Only afterward does it read and decrement the receiver count, sample the public output word, and write the saved next pointer.
Its actual EAX result is the sampled output-slot pointer, despite the retained decompiler's void prototype.
Three original direct-call encodings match in queue destruction, drain, and service. This bounded evidence is not a complete caller inventory.

One readable C++ candidate compiles once per configuration. Both bodies contain 62 bytes and the correct REL32 bindings at offsets 30 and 36.
The objects retain separate link reads, post-store link reloads, the late count read, and the actual late public output-word read.
They also retain the mixed return flags: CF from stack cleanup and the other arithmetic flags from the count decrement.

However, the candidate forms the reference-slot address in ECX before its first next-field read.
The native body retains the receiver in ECX until that read completes, so the changed schedule exposes different fault state.
The candidate also writes the output before all three register pops.
Its output-store fault uses ESP twelve bytes beneath entry, instead of the native four-byte depth after two pops.
Matching size, provider offsets, logical values, and final flags do not discharge those failures.

The complete-object receipt remains in `.local/menus/queue-node-erase-0065a250-v1/compile-inspection-01.json`.
Its SHA-256 is `15995593121a7003ea60e594b0710dd776e77db254f5e444e766945ed73f8856`.
Independent inspection matches seventeen inspection inputs, 29 compile-input rows across 28 paths, and fourteen retained outputs.
The unchanged native gate rejects both candidates and rejects opcode and provider-binding mutations of its native reference.
Both complete physical objects remain available. Complete metadata semantics, source alias assumptions, and provider behavior remain unqualified.

The candidate remains private and rejected. No source adoption, normal build, recovery credit, or runtime execution follows.
The genuine 35-byte release provider at `0062BF00..0062BF22` remains unresolved.
The project total stays 3,926.

### Reference-release consumers and physical return

The complete release helper at `0062BF00..0062BF22` contains seventeen instructions and three local branches.
It captures the reference slot once, calls imported `InterlockedDecrement` at `006E91F4`, and releases only after a signed-nonpositive result.
It does not clear the reference slot. Its virtual call passes the captured object and delete flag one.

The physical EAX result depends on the route.
The null route preserves incoming EAX, the positive route returns the actual atomic result, and the virtual route retains actual callback residue.
The native repeated pointer test before the virtual call also sets callback-entry ZF to zero.
The previous assignment candidate omitted that test and changed the callback's EAX and EDX inputs.
That concrete failure supplies no new ordinary C++ route for this smaller helper.

The retained catalog has 94 consumers, but only two observed transfers are CALL instructions.
The other 92 consumers are unwind entries whose complete raw spans end with a JMP to this helper.
Independent original-byte checks match all 94 spans, both CALL targets, all 92 JMP targets, and the full helper ledger.
This bounded catalog does not establish complete indirect-entry coverage or complete caller behavior.

The capture is `.local/menus/reference-release-0062bf00-v1/capture-01.json`.
Its SHA-256 is `5b4d184778252b18639ac1947b9482974db6e49bea4081892a9d82aa82c54e7d`.
Independent inspection matches all seventeen current input pins. No new candidate, compiler attempt, source adoption, or recovery credit follows.

## Missing gameplay-advance provider

The menu updater still references missing `core::advance_game_server_view_0061d820` after two profile callbacks.
The original instruction at `005FB69A` is a tail jump, not a call, despite the retained call index's label.
Independent raw PE inspection reads `E981210200`, which resolves to `0061D820`.
The native provider therefore receives the original return word and the second callback's residual registers and flags.
Complete tail-transfer composition remains unqualified.

The retained index gives span `0061D820..0061D93C`, 285 bytes. The instruction listing contains 83 addressed rows and sixteen outgoing call stages.
At the proposal checkpoint, only target `0061F420` had an adopted source body in that search.
The other targets remain real dependencies, not replacement callbacks.
State requirements include late mode and countdown reads, callback mutations, a final receiver, and an unaligned DWORD at `00F997AD`.
The existing mode declaration does not establish its complete storage owner.

Fresh scans of the two inspected normal archives found no provider for `?advance_game_server_view_0061d820@core@nr2003@@YAXXZ`.
Each archive contains one undefined reference in `view_manager_profile.obj`.
The frozen dependency proposal is `.local/menus/gameplay-advance-provider-frontier-v1/PROPOSAL.md`.
Its SHA-256 is `addd080d5bd33bea46d4420d417356e713bfe6c79761519ff2265ff680e1b192`.
Independent inspection matched all 21 proposal input identities at that checkpoint.

The separate `root-addendum.md` records the raw tail-jump read and exact inspected archive identities without changing the frozen proposal.
Its SHA-256 is `0a1cbc31a96531d473fff4414ab9ea961072e982b676d093bce67d5e48620c0a`.
No complete raw-byte capture or provider qualification follows from this dependency review.
No source candidate, storage definition, stub, or recovery credit follows. No original component or recovered runtime runs.

The later [core pending-byte getter](core.md#game-view-pending-byte-getter) supplies direct callee `00624770` in readable C++.
It reuses the existing unresolved byte binding without a state owner. The complete `0061D820` provider and its other dependencies remain unqualified.
That body enters the core count, not the menu count.

The later [three-query batch](core.md#game-server-byte-queries) supplies direct callees `0061D940`, `0061D950`, and `00625DB0`.
Their raw-byte returns retain the native instruction streams without new state owners.
These bodies enter the core count. The gameplay-advance provider and complete tail-transfer composition remain unqualified.

## Private layout constructor check

The next constructor spans `0060BB60..0060BBDF` and contains 128 native instruction bytes.
It calls base `0060AC10`, publishes table `006F9E08`, and calls helper `0060BBE0` with thirteen stack words.
The private C++ candidate compiles once in each configuration. Both objects contain the same 130-byte body and three code relocations.
Each retains `RET 4`, two call dependencies, and the undefined table view, without extra helper bodies.

The candidate saves an additional EBX word and changes both call-entry stack positions.
It reads text, y, and x after one, two, and three pushes instead of native nine, ten, and ten.
Its helper receives EAX equal to the record address plus `305` hexadecimal, not native x.
These register, alias, and fault-stage differences reject the candidate. No source adoption or body-count change follows.

Evidence remains in `.local/menus/layout-constructor-0060bb60-compile-prep-v1/inspection-01/result.json`.
Its SHA-256 is `63223d85d5e989ee04ccabe6e1946a8ba200faa3e1461c5d0a1cf6f59aa0e4f2`.
Independent inspection matches all 76 selected inputs and both complete executable sections.
No original component or recovered runtime runs. Table ownership, helper composition, and replacement compatibility remain unqualified.

The next consumed provider at `00616B20..00616BA5` contains 134 bytes and 51 instructions, without padding.
Both exits use `RET 14` hexadecimal, which consumes five stack words.
The native font-name word stays pending across the no-argument resource-manager getter, then reaches the font loader.
The width call pushes a full DWORD after `SETE AL`, preserving the mode's upper 24 bits.
At that review, the canonical width declaration accepted a byte. The font-loader declaration still requires an explicit EDX argument.
Those interface boundaries require review before a readable body can preserve the observed packets without an invented adapter.
The private contract is `.local/menus/layout-state-00616b20-contract-v1/CONTRACT.md`.
Its SHA-256 is `e246437dc6eba30d49aa84473c63eedf8cdcd063c4db8a6f04cb71c4d786e3c5`.
Independent inspection matched all 36 contract inputs and artifacts at capture time. This evidence adds no recovered body or storage owner.

Further native reads establish the complete 58-byte singleton and 323-byte width provider.
The singleton seeds its allocator output with incoming ECX and forwards incoming EDX on its cold path.
The width provider directly reads only the mode's low byte, but a concrete mapped-frame alias still exposes its upper bytes.
With text equal to width-entry ESP plus twelve, packet `00000100` supplies character `0100`. A narrowed zero packet supplies the terminator.
This counterexample does not assert a normal stock-menu input. It prevents a general upper-byte exclusion without an alias restriction.
Font-loader instructions close bounded ordinary EDX and arithmetic-flag uses, not direction-flag, stack, or fault-state obligations.
The private conclusions are `.local/menus/layout-callee-unused-state-contract-v1/CONCLUSIONS.md`.
Their SHA-256 is `375efe4ac6d86c1685d1d37113ce6dc925400bd900c38a5083cfdbbe3f671314f`.
Independent inspection matched all 43 identities before the interface correction. Those reads did not change the canonical call declarations.

### Private BFF call-interface check

A private declaration probe widens the final `005FA4D0` parameter from a byte to a DWORD. Both isolated configurations compile.
After six exact address bindings, all 323 width bytes match the retained native body in both configurations.

All seven Debug allocations retain their bytes and call bindings, apart from the exact width-symbol rename.
Six Release allocations also match. The byte wrapper at `005FA7B0` instead grows from 125 to 127 bytes.
Its old Release object pushes the complete incoming mode word. The candidate reads one byte, zero-extends it, and then pushes it.
The candidate also stores the wide-text terminator before its mode and limit reads, unlike the old object.

These changes prevent an unchanged-wrapper claim. The old wrapper's native fidelity remains a separate question.
This probe did not change shared declarations. No body count or storage owner changes.

The complete private comparison is `.local/menus/bff-width-dword-view-inspection-prep-v1/inspection-02/result.json`.
Its SHA-256 is `0d89dcc9b023dd2141eca5eddbbac1a516c18542ed1c4bba1a6045a0a4a4da6d`.
Independent inspection matched all 111 inputs before the interface correction. The retained first observer failure concerns overlapping decode rows in Debug runtime data.
The corrected observer retains those rows and covers every raw section byte. It does not classify inline data as instructions.

No original component or recovered runtime runs.

A separate native read establishes all 88 bytes and 27 instructions at `005FA7B0..005FA807`, without padding or outside branches.
At `005FA7D3`, the wrapper reads the complete mode DWORD after the widening call returns.
At `005FA7DA`, it then reads the limit DWORD before cleanup of the pending widening arguments.
The width call at `005FA7ED` receives the complete mode word and retains the limit in EDX, not zero.
Both exits use `RET 0C`. These instructions support physical DWORD views for both width interfaces, not an original C++ type claim.

The wrapper's frame, register, and read-order differences still prevent complete native-body qualification.
The native evidence is `.local/menus/bff-byte-width-native-capture-prep-v1/capture-01/result.json`.
Its SHA-256 is `b59d1d429fe33dee5f64b802f37331e88080a55ff653832532dd894a5edca8ef`.

### BFF physical-word interfaces

The shared declarations and definitions at `005FA4D0` and `005FA7B0` now use `uint32_t` for the final stack word.
These are physical parameter views, not proven original C++ types. The change adds no assembly, adapter, owner, or recovered body.
Debug now loads and forwards all four mode bytes. Release retains all seven function allocations and call bindings, apart from two exact symbol renames.

Normal Debug and Release library builds pass. Both check executables also link, without execution.
All fourteen header consumers rebuild. Each archive retains 1,703 members in the same order, with two unique DWORD-view providers and no byte-view symbol.
Other code, data, and FPO bytes remain unchanged after the two symbol renames. The documented Debug mode-load correction is the only instruction change.

The gate records seventeen exact `.chks64` payload pairs with linker-remove flags. It accepts no new checksum differences.

Complete metadata semantics and the wrapper's native frame, EDX, security, and read-order contracts remain unqualified.
The final evidence is `.local/menus/bff-width-pair-normal-gate-v3/qualification-01/result.json`.
Its SHA-256 is `5158470bd1498f7941503c86a6a25c5a919df7acb31be16d6cbbf3ef6ef654a0`.

## Private select-group state dependencies

The constructor chain at `0060A520` reaches the state setter at `0060B1D0` and identifier getter at `00609EA0`.
Their complete native bodies contain 35 and 7 bytes, respectively.
Both private source bodies compile in Debug and Release, but neither qualifies across both configurations.
The Release getter matches all seven native bytes. Debug instead emits a 16-byte body with a field-helper call.
That helper changes ECX and arithmetic flags and adds stack writes before the object read.

The setter retains the DWORD state access, table capture, state write, actual public-word rewrite, and late slot lookup.
Its Debug body contains 85 bytes; Release contains 44 bytes.
Both call through a new packet instead of the native tail jump through `[EDX+80h]`.
The provider receives different EAX, EDX, and stack addresses. Debug also changes the provider's arithmetic flags.
Ordinary final stack cleanup does not repair those entry-state differences.
No body, storage owner, or recovery count enters the shared implementation.

Evidence remains in `.local/menus/group-select-state-candidate-v2/inspection-v1`.
The report SHA-256 is `3f855d181f02ae07060b6228b91c167b47977257e9e784170712eb46f2af9e55`.
Independent inspection matches 40 current input identities, all 46 evidence pins, and all eight physical function spans.
The extra spans include the emitted field helpers. No executable payload receives a metadata waiver.
No original component or recovered runtime runs.

### Recovered control identifier

The direct-access variant repairs the getter at `00609EA0..00609EA6` in both configurations.
The shared body resides beside the existing kind getter in `layout_multiline_base.cpp`, with its declaration in `layout_multiline.h`.
It reads the actual DWORD at receiver offset `199h` and returns that value in EAX.
Both normal builds emit exactly `8B8199010000C3`, without a helper, frame, code relocation, or extra memory access.
ECX, EDX, arithmetic flags, and return cleanup match the complete native body.

Both builds pass with zero warnings and errors. Each archive contains one getter provider.
All 134 prior function/helper bodies across sixteen changed members retain their exact bytes and relocation bindings.
All 1,683 other member payloads remain byte-identical per archive.
Debug adds five CC padding bytes before the new seven-byte body.
Release inserts the getter before the existing kind getter. Its explicit section mapping preserves the old runtime sections and symbols.
Complete old/current sections, symbols, metadata diagnostics, and bounded checksum positions remain in the private report.
Those observations do not qualify metadata semantics or final component mapping.

The menu total becomes 971 bodies. No assembly, storage, import, export, source unit, or CMake entry enters this change.
The rejected 44-byte setter candidates remain private and uncounted. The complete native tail transfer is now recovered in [Dialog state setter](#dialog-state-setter).
The complete select-group constructor chain remains unqualified.

Evidence remains in `.local/menus/layout-identifier-shared-v1`.
The qualification SHA-256 is `049e8cba8671f549b9b44bad7743ecbf1ddfa5c8abbe852ac4650c57af0409d7`.
Independent inspection matches 97 qualification inputs and all 7,048 final source/copy byte identities.
One changed getter opcode in an in-memory object copy receives rejection. No file changes or broad test claim follow from that check.
No original component or recovered runtime runs.

### Private state member probe

A later private variant uses a true `__thiscall` member instead of the free fastcall entry.
Both isolated compiler calls pass, but both bodies retain the same 44 bytes and fifteen instructions.
The convention change alone does not repair the native tail transfer.
The public-word rewrite remains present. The extra argument copy, return word, and provider-register differences remain failures.
No additional function or recovery count follows.
Evidence remains in `.local/menus/group-select-state-member-compile-prep-v1/inspection-v1`.
The report SHA-256 is `b47d00acfdfff508fbba54056ed2492839b49cf2703e933f4c9a94cee5343481`.
Independent inspection matches 59 evidence pins, 53 selected input sizes and hashes, and both complete physical bodies.

### State provider dependency boundary

An ordinary slot-read variant still emits 44 bytes and fifteen instructions in each configuration.
It moves the private argument PUSH before the public-word rewrite, which adds a fault-stage difference.
It does not repair the native tail transfer. The variant remains private and uncounted.
Evidence remains in `.local/menus/group-select-state-slot-const-compile-prep-v1/inspection-v1`.
The report SHA-256 is `466892f33f9bac6372c8c1353b75914fb8e40b0dc9e54b7fac7ad22dd4d661dc`.
Independent inspection matches 63 evidence pins, 57 selected input identities, and both complete physical bodies.

The actual state provider at `0060B8F0..0060B981` contains 146 bytes and 54 instructions.
Its construction route reaches the existing sprite invalidation, resize, and bitmap dimension providers.
Its final child slot `70h` reaches the missing relay at `00609E70..00609E77` through table word `006F9DF0`.
The eight-byte relay reads the current child pointer at offset `12h`, then tail-jumps through that receiver's actual table slot `08h`.
It does not reuse the provider's earlier sprite pointer at child offset `202h`.
Callbacks and aliases can change these pointers and tables. The construction route does not fix all dynamic targets.
The final target supplies raw EAX and flags. No constant or Boolean return replaces those effects.

Evidence remains in `.local/menus/group-select-provider-brief-v1/dependency-closure-v1.md`.
The report SHA-256 is `8728cc53cda3a311a1f5a78fc3fb009da3ee8fee47e304839a14f8c506aa337c`.
Independent inspection matches eleven selected inputs and nine original physical spans, including the complete provider and relay.
No shared source, recovery count, original runtime, or recovered runtime changes in this analysis.

### Recovered child invalidation relay

The shared relay at `00609E70..00609E77` resides beside the control identifier in `layout_multiline_base.cpp`.
Its adjacent header adds one void fastcall declaration. No assembly, new source unit, storage, import, export, or CMake entry enters this change.
Both normal builds emit exactly `8B49128B01FF6008`.
The body reads the current child pointer at offset `12h`, captures its actual table, and tail-jumps through slot `08h`.
It preserves incoming EDX, flags, nonvolatile registers, and the original stack packet.
The target receives the captured table in EAX and the current receiver in ECX.
The eventual target supplies raw return registers and flags despite the relay's void declaration.

Both library builds pass with zero warnings and errors. Each archive contains one relay provider.
All 135 prior function/helper bodies across sixteen changed members retain their bytes and relocation bindings.
All 1,683 other member payloads remain byte-identical per archive.
Debug adds nine CC bytes before the new body at code offset `1264`.
Release inserts code/frame sections `9/10` and maps the old identifier and kind sections to `11/12` and `13/14`.
The complete runtime-section, symbol, relocation, and bounded checksum comparisons retain the existing code and data.
Metadata semantics and checksum algorithms remain unqualified.

Evidence remains in `.local/menus/layout-child-relay-shared-v1`.
The qualification SHA-256 is `2a66144105468dbca5253da8b55359360a61720830de63d9c442ecd1b2a21cae`.
Independent inspection matches 97 qualification inputs and all 7,048 final source/copy byte identities.
One in-memory opcode change receives rejection without a file mutation or broad test claim.
The menu total becomes 972 bodies. The state setter and complete constructor/provider chain remain unqualified.
Table ownership, dynamic provider compatibility, final component mapping, and portable native-storage assumptions remain separate limits.
No original component or recovered runtime runs.

### Private image-selection provider

A later ordinary C++ candidate targets the actual slot80 provider at `0060B8F0..0060B981`.
Both isolated configurations compile. Each emits 155 bytes and 57 instructions, versus 146 native bytes and 54 instructions.
Selection precedence, callback order, canonical dimension bindings, and the late public-mode read match the inspected dataflow.
Complete operation equivalence still fails its proof gates, not merely a byte-count comparison.
The candidate keeps height in ESI across width, while native leaves height pending on the stack.
Its saved words, extra bitmap spill, callback-entry states, mode-read fault stage, and final ECX transport differ.
Neither the void return type nor equal final image fields waive those differences.
The candidate remains private and uncounted, with no compiler retry or source variant.

Evidence remains in `.local/menus/group-select-image-provider-candidate-v1/inspection-v1`.
The report SHA-256 is `9892fac6365492a0fe6984483579d95138352413c55d9c08dc98160f8646881a`.
Root matched 25 artifacts, 51 inputs, all ten object sections, and both complete physical code spans.
No normal build, original component, or recovered runtime runs for this probe.

## Private clone-byte joins

The actual static binding run retains eighteen conditional entry images, 28 paths, and four clone-byte paths.
It binds the five current native-prefix rows at `100142E0..100142EA` to the retained source-object paths.
Independent inspection matches all 806 current inputs, six outputs, and 114 physical producer-row occurrences in the COFF sections.
Private evidence remains in `.local/menus/group-destruction/rts-seven-native-byte-runner-prep-v1`.
The report SHA-256 is `46d77ea65f177a308ed49dfb4e38564359ea69dc12d19c8e5e05d73bb9dbe140`.

All four paired TEST relations retain only defined status mask `8C5` under an unproved read-compatibility condition.
The State.edi alias counterexample retains native BYTE `00` and source BYTE `B9`.
Undefined AF choices remain independent. Complete flags, domain assumptions, providers, and native equivalence remain unproved.
The candidates remain private and uncounted. No original runtime runs.

## Group construction and recursive registration

Five complete bodies add 425 native bytes, 135 instructions, and seven calls.
The menu total becomes 970 bodies. No data owner or imported provider enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0060A010..0060A045` | `initialize_layout_group_0060a010` | 54 |
| `0060A050..0060A0A0` | `initialize_layout_group_values_0060a050` | 81 |
| `005FDCB0..005FDCF9` | `initialize_multiline_group_005fdcb0` | 74 |
| `005FDD00..005FDD47` | `initialize_multiline_group_values_005fdd00` | 72 |
| `0060A480..0060A50F` | `initialize_layout_control_0060a480` | 144 |

The actual factory retains its existing constructor name and typed interface for selector 22.
All five entries return the captured object pointer in full EAX.
The two base group constructors clear exactly 256 DWORDs at `1AD..5AC`, then the child count and focus count.
They leave the focus array untouched. The value-based multiline constructor also leaves the `9B5` word untouched.
The record-based multiline constructor retains its ordered reads around the first derived store, including record/output aliases.

The recursive constructor captures the cursor separately from its actual incoming argument word.
Native `0060A49F` replaces that word with signed parent depth. Each later depth comparison rereads the actual word.
After factory success, registration receives the captured child's `46D` word, not a substituted current cursor record.
After registration, the constructor reloads the cursor before the next candidate.
The native byte reads precede the wrapped-pointer null tests. The source adds no depth limit, cycle guard, or bounds fallback.
The base constructors, factory, and child registration remain canonical and unchanged.

The tables at `006F9AA8`, `006F90A0`, and `006F9B28` remain undefined, unsized views.
Selected native words connect these constructed objects to the existing focus and multiline methods.
Those words do not establish full table extents, destruction, or a complete UI lifecycle.

Private evidence remains in `.local/menus/group-lifecycle`, including full native and caller exports, `evidence.md`, root review, and shared commands.
The pre-copy native audit checks all five bodies, six complete callers, both base constructors, normalized mnemonics, direct targets, and actual table words.
Both shared configurations pass all five typed interfaces, complete code/helper sections, control-flow stack joins, and every return cleanup.
Nine graph providers remain unique in their canonical archive members. No view gains a substitute owner.

Each shared configuration passes 146 composed comparisons and fifteen normally returning decoded mutations with different observations.
The actual base constructors, recursive selector-22 factory, and registration compose from the selected shared objects.
Cases include sentinel fields, changed records, changed packets, late public depth, recursive children, allocation failures, and two distinct register-seed sets.
Every native conditional branch has both outcomes. This does not claim all paths in the larger canonical providers.
The mutations alter decoded instructions, not physical PE or COFF bytes. Exceptions and interpreter limits do not count as detected mutations.

Two wrap cases supply synthetic null/high pages to reach the native gates. They do not prove runtime page readability.
Unspecified fixture bytes inside supplied windows read as zero. Dictionary writes do not establish write-fault equivalence.
Name copy, allocation, an unrelated selector-6 constructor, focus query, sound failure, compiler checks, and stack allocation retain explicit bounded provider contracts.
Successful audio, other selectors, arbitrary recursion, cyclic records, private-frame overlap, OS stack guards, faults, concurrency, and runtime equivalence remain unproven.

The prior event graph retains 612 comparisons and seventeen normally returning mutations in each shared configuration.
The prior interaction graph retains its complete section checks, 494 comparisons, and eight detected mutations in each configuration.
Their 31-provider and 28-provider archive checks pass. Both codec structural gates and the unchanged-input snapshot also pass after the build.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, UI provider, or new runtime fixture runs.

## Multiline selection, focus, and events

Twenty-nine complete Main bodies add 956 native bytes, 354 instructions, and nineteen CALL instructions.
The menu total becomes 965 bodies. This batch defines no data owner or imported provider.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005FDDC0..005FDE60` | `bind_multiline_group_child_005fddc0` | 161 |
| `005FDF00..005FDF66` | `propagate_multiline_range_005fdf00` | 103 |
| `005FF950..005FF954` | `forward_multiline_group_selection_005ff950` | 5 |
| `005FF960..005FF96E` | `read_multiline_group_selection_005ff960` | 15 |
| `005FF970..005FF976` | `multiline_group_selection_005ff970` | 7 |
| `005FF980..005FF9AC` | `clamp_multiline_group_selection_005ff980` | 45 |
| `005FF9B0..005FF9D2` | `compare_multiline_group_selection_005ff9b0` | 35 |
| `00609CB0..00609CD1` | `acquire_layout_focus_00609cb0` | 34 |
| `00609CE0..00609D09` | `release_layout_focus_00609ce0` | 42 |
| `00609D10..00609D19` | `bind_layout_event_view_00609d10` | 10 |
| `00609E20..00609E3D` | `clear_layout_control_state_00609e20` | 30 |
| `00609E40..00609E5D` | `set_layout_control_state_00609e40` | 30 |
| `0060A140..0060A168` | `clear_layout_group_state_0060a140` | 41 |
| `0060A170..0060A198` | `set_layout_group_state_0060a170` | 41 |
| `0060A1A0..0060A1C8` | `enable_layout_group_0060a1a0` | 41 |
| `0060A1D0..0060A1F8` | `disable_layout_group_0060a1d0` | 41 |
| `0060A390..0060A3BE` | `layout_group_views_bound_0060a390` | 47 |
| `0060A3C0..0060A40E` | `append_layout_group_child_0060a3c0` | 79 |
| `0060A410..0060A42C` | `layout_parent_chain_contains_0060a410` | 29 |
| `0060A430..0060A43D` | `layout_group_has_focus_children_0060a430` | 14 |
| `0060A440..0060A470` | `dispatch_layout_group_focus_0060a440` | 49 |
| `005FDAC0..005FDAC4` | `forward_multiline_selection_005fdac0` | 5 |
| `005FDAD0..005FDAE0` | `read_multiline_selection_005fdad0` | 17 |
| `005FDAF0..005FDAF7` | `fix_multiline_selection_005fdaf0` | 8 |
| `005FD880..005FD882` | `ignore_multiline_range_005fd880` | 3 |
| `005FD9E0..005FD9E7` | `enable_multiline_control_005fd9e0` | 8 |
| `005FD9F0..005FD9F7` | `disable_multiline_control_005fd9f0` | 8 |
| `005FDA20..005FDA22` | `multiline_has_focus_children_005fda20` | 3 |
| `005FDA30..005FDA34` | `multiline_focus_event_005fda30` | 5 |

The control and selection-group tables connect these bodies to the existing multiline notification and interaction graph.
The two tables use different interfaces at slots `80` and `84`. Their selected words establish no owner or table extent.
Canonical child classification and row selection remain in `layout_multiline_control.cpp`.

C++ retains captured counts, signed range updates, parent links, callback changes, and late reads of actual incoming words.
Child registration reloads counts after array stores. The focus dispatcher visits every captured child and combines the low-byte results.
Its full result retains the final callback's upper EAX bits. Empty dispatch retains incoming upper EAX and clears AL.
The child binder retains the same physical eight-byte range record across both possible queries.

Nine narrow entry capsules preserve incoming EAX and original argument addresses for readable C++ helpers.
Five exact native leaves and three true tails retain the complete original instruction behavior.
The three-byte `005FD880` body is the actual native `RET 8`, not a placeholder.
The five-byte `005FDA30` leaf clears AL, preserves upper EAX, and consumes its event word.
The actual table word at `006F8FD8` connects it to dispatcher call `0060A45E`.

Private evidence remains in `.local/menus/multiline-events`, including complete exports, caller audits, and `evidence.md`.
Native PE, Ghidra, and LLVM checks cover all body bytes and instruction boundaries.
Both shared configurations pass all typed interfaces, complete public/helper code sections, relocations, entry capsules, tails, and control-flow stack joins.
Each configuration passes 612 composed comparisons. Seventeen changed decoded instructions return normally with different observations.
These mutations do not rewrite physical COFF bytes.

The comparisons compose actual canonical classification, selection, and established interaction bodies where each concrete target applies.
They retain full EAX, saved registers, final ESP, callback packets, visible stores, and actual public argument words.
A composed dispatch case reaches the real `005FDA30` leaf after a callback changes the late event word.
Both archives contain one definition for each of 31 checked providers in its canonical member object.
The preceding interaction graph also passes its complete section checks, 494 comparisons, and eight mutations in each configuration.

Other control classes and normalization provider `006150B0` remain explicit bounded callback boundaries.
The native loops retain their lack of bounds and parent-cycle guards.
Invalid pointers, arbitrary cycles, all callback code, arbitrary compiler-frame aliases, and runtime equivalence remain unproven.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, provider, or new runtime fixture runs.

## Multiline interaction and geometry

Twenty complete bodies add 1,598 native bytes, 602 instructions, and 34 calls.
The menu total becomes 936 bodies. No new data owner or import enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005FCBB0..005FCC94` | `handle_multiline_key_005fcbb0` | 229 |
| `005FCCE0..005FCCEF` | `multiline_max_scroll_005fcce0` | 16 |
| `005FCCF0..005FCD22` | `set_multiline_scroll_005fccf0` | 51 |
| `005FCD30..005FCD83` | `scroll_multiline_backward_005fcd30` | 84 |
| `005FCD90..005FCDD5` | `scroll_multiline_forward_005fcd90` | 70 |
| `005FD600..005FD67C` | `multiline_content_rectangle_005fd600` | 125 |
| `005FD6A0..005FD6BD` | `draw_multiline_child_005fd6a0` | 30 |
| `005FD6C0..005FD80D` | `measure_multiline_text_005fd6c0` | 334 |
| `005FD810..005FD82F` | `set_multiline_child_scroll_005fd810` | 32 |
| `005FD830..005FD870` | `offset_multiline_child_scroll_005fd830` | 65 |
| `005FD890..005FD89C` | `multiline_child_selection_005fd890` | 13 |
| `005FD8A0..005FD8BE` | `multiline_scroll_range_005fd8a0` | 31 |
| `005FD8C0..005FD8DC` | `compare_multiline_row_005fd8c0` | 29 |
| `005FD8E0..005FD920` | `notify_multiline_scroll_005fd8e0` | 65 |
| `005FDA00..005FDA0D` | `multiline_state_005fda00` | 14 |
| `005FDA40..005FDAA2` | `offset_multiline_control_005fda40` | 99 |
| `005FDC00..005FDC19` | `notify_multiline_selection_005fdc00` | 26 |
| `005FDC20..005FDC43` | `notify_multiline_range_005fdc20` | 36 |
| `005FDE70..005FDEF1` | `propagate_multiline_selection_005fde70` | 130 |
| `00609EB0..00609F26` | `layout_control_rectangle_00609eb0` | 119 |

The constructor at `005FCAC0` publishes the actual control table at `006F8F78`.
Its slots connect the key handler, state query, geometry, scrolling, selection, and range functions.
Slot `54` is the state query, not the separate sprite draw interface. These observations define no table owner or extent.

C++ retains signed clamps, wrapped updates, late incoming counts, captured children, partial-AL results, and callback order.
The measurement loop retains the captured font, row list, pitch, and fixed row difference across width callbacks.
The content and offset functions retain their 32-byte and 24-byte adjacent scratch records.
Parent propagation rereads the actual sender word for each child and reads the final event value after the fixup callback.

The existing 45-byte move body at `00609FB0..00609FDC` now exposes full EAX, without another recovered-function count.
Its null-identity path returns the actual point address. Its other path returns the complete virtual callback result.
It captures the virtual table before its late point reads. The existing layout caller still ignores that result.
The new offset function propagates it instead of assuming that every slot-`6C` caller ignores EAX.

Private evidence remains in `.local/menus/multiline-interaction`, including complete exports, `audit.py`, and `evidence.md`.
Both shared configurations pass complete native and current-section byte checks, exact interfaces, cleanup, dependencies, and zero-owner checks.
Each configuration passes 494 composed comparisons. Eight decoded mutations return normally with different observations.
The affected 22-body layout checks pass all 3,940 native bytes, source-order checks, callback packets, switches, and stack joins.
Both archives retain exactly one definition for each of 28 checked canonical providers.

Font width and indirect callbacks retain explicit bounded provider assumptions. The draw adapter keeps its established void-return caller scope.
Null offset returns normalize only after the checker proves that EAX equals the actual scratch point.
Scratch checks establish adjacency and zero values at call boundaries, not every internal zero-store observation.
Every read order, arbitrary compiler-frame alias, fault timing, and runtime equivalence remain unproven.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original binary, provider, or new runtime fixture runs.

## Multiline drawing and disposal

Three complete Main bodies add 508 native bytes, 178 instructions, and sixteen calls.
The menu total becomes 916 bodies. No data owner or imported provider enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005FD470..005FD5FA` | `draw_multiline_text_005fd470` | 395 |
| `005FCA70..005FCABE` | `dispose_multiline_sprite_005fca70` | 79 |
| `005FD930..005FD951` | `destroy_multiline_sprite_005fd930` | 34 |

The actual sprite table at `006F8F10` publishes draw slot `54` at `006F8F64` and delete slot `4` at `006F8F14`.
Drawing retains the captured row list, initial font metrics, signed alignment, four color conversions, and late end-row reload.
A single 24-byte scratch record retains the adjacent color bytes and conversion word.
The conversion word later holds the first origin pointer.
The complete text and by-value color packet remain pending across the second origin call.
The font reload precedes color copying. Actual incoming x and y reads remain late.

Disposal stores the derived table before row clearing and reads the font after row clearing.
The buffer read follows font release. Three buffer fields clear only after a nonzero buffer reaches the free provider.
The deleting destructor reads the actual low flag byte after disposal and returns the captured receiver.
Existing row, color, origin, font, resource, and base providers remain canonical.
Table views remain undefined and unsized.

The draw dispatcher at `006114A8` overwrites EAX at `006114BF` before use.
The child wrapper at `005FD6A0` propagates EAX through caller `004C21D0`.
Its sole direct caller at `00446BED` jumps through `00446BF2` to `00446CEB` and overwrites EAX at `00446CEE` before use.
Disposal's sole direct caller at `005FD933` ignores EAX and later replaces it with the receiver at `005FD94C`.
Thus the established graph accepts the two void interfaces. These interfaces do not promise residual EAX to new callers.

Private evidence remains in `.local/menus/multiline-draw`, including the fresh read-only caller export and return-value audit.
Complete native PE, Ghidra, public COFF-section, typed-interface, dependency, cleanup, and source-timestamp checks pass.
Each shared configuration passes 379 bounded comparisons and rejects six decoded instruction mutations.
The comparisons compose the canonical origin, color copy, and row-clear bodies.
Both archives contain fourteen unique providers in their expected member objects.
The preceding seventeen-body multiline graph also passes 178 comparisons and three mutation checks in each shared configuration.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

The comparisons retain physical FP operands, conversion order, raw draw packets, callback changes, ordered stores, incoming words, saved registers, and cleanup.
They do not trace every memory read or prove numerical FP conversion, arbitrary frame identity, all integer states, or runtime equivalence.
Font, conversion, resource, allocator, base, and actual scroll callback `006150B0` internals remain explicit proof boundaries.
Compiler runtime sections remain outside the public-section comparison.
No original binary, provider, or new runtime fixture runs.
Shared Debug and Release builds and all nineteen body proofs pass, with the corrected automatic-size provider from each actual shared object.
The overlapping copy cases compare sixteen-write prefixes, not complete terminating copies. The source retains the native nontermination behavior.
The layout-control, profile-layout, application-profile, and section-aware BFF and color-copy regression pairs also pass.

## Multiline layout controls

Seventeen complete bodies add 1,858 native bytes and 669 instructions. The menu total becomes 913 bodies.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `005FC9B0..005FCA64` | Construct the multiline sprite | 181 |
| `005FCAC0..005FCB4F` | Construct the multiline control | 144 |
| `005FCCA0..005FCCBF` | Normalize the scroll position | 32 |
| `005FCCC0..005FCCC3` | Read the row count | 4 |
| `005FCCD0..005FCCD3` | Read the selected scroll row | 4 |
| `005FCDE0..005FCE50` | Split a wide-text row | 113 |
| `005FCE60..005FCE7D` | Restore a row delimiter | 30 |
| `005FCEE0..005FCF56` | Clear the row list | 119 |
| `005FCF60..005FCFEC` | Set the control text | 141 |
| `005FD1F0..005FD212` | Append multiline text | 35 |
| `005FD220..005FD46B` | Insert and wrap multiline text | 588 |
| `005FDB60..005FDBA8` | Construct the multiline base | 73 |
| `005FDC50..005FDC70` | Classify multiline controls | 33 |
| `005FDC90..005FDCAC` | Select a multiline child | 29 |
| `005FDD50..005FDDB4` | Select and propagate a row | 101 |
| `00609AF0..00609BCF` | Initialize base layout values | 224 |
| `00609E80..00609E86` | Read the control kind | 7 |

The existing factory at `0060D680` constructs this control for case eight. Its later text assignment enters the insertion and wrapping graph.
The factory body remains unchanged and adds no body count.
The constructor allocates through its actual tenth incoming word. The child receives the original by-value rectangle and late color and mode words.

Font failure leaves the visible-row field unchanged. Signed division retains the original fault cases.
The classifier retains its complete selector mapping and partial-byte return behavior.

Insertion retains the actual incoming text update, pending allocation arguments, late color and mode reads, forward copies, and row-counter updates.
A failed allocation can leave text truncated after a split. Failed growth retains the native leaks and logical-counter changes.
The setter compares the old scroll state, then reloads the child after callbacks.
Selection retains the original child traversal and callback packets. Clear retains ordered frees, shifting copies, and late count and list reloads.

All new table views remain undefined and unsized. No new data owner enters the count.

Private evidence remains in `.local/menus/layout-multiline` and the adjacent `layout-multiline-static.ps1` checker.
Complete source and native instruction review passes for all seventeen bodies.
Shared Debug and Release checks cover whole PE, Ghidra, COFF, typed interfaces, provider bindings, stack joins, returns, and six callback packets.
Each configuration passes 178 bounded decoded instruction comparisons and three changed-instruction checks.
The comparisons include complete insertion, append, wrapping, failure, recursion, clear, selection, constructors, and setter composition.
Separate guards cover unwanted incoming-word writes, actual allocator output words, by-value rectangles, pending packets, and signed division.

These checks use bounded provider contracts and finite memory states. They do not prove general integer equivalence, arbitrary physical frame identity, or runtime equivalence.
The pending name-copy words are dead after the canonical copy returns. Their earlier cleanup makes no arbitrary-frame claim.
Shared Debug and Release builds and complete new-body proofs pass.
The profile-layout, text-sprite, layout-control, and section-aware registry-renderer regression pairs also pass.

No original binary, UI provider, model callback, or new runtime fixture runs.

## RTS registered profile defaults

Three complete providers add 111 native bytes and 45 instructions. One native pointer-word owner adds four data bytes.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `10011E40..10011E52` | Register a defaults node | 19 |
| `10011E60..10011E9B` | Unregister a defaults node | 60 |
| `10011EA0..10011EBF` | Apply registered defaults | 32 |

Registration publishes the new head before it writes the next link. Removal leaves the removed node's link unchanged.
The reset loop captures the initial head, calls virtual slot four, then reads the current node's next link again.
Callbacks can change that link, remove the current node, or change the global head. Every completed traversal returns one.
The native loop has no cycle guard. The source retains that behavior.

Constructor `10012820` and destructor `10012840` call the list providers with the recovered calling convention.
The head at `1004CE88..1004CE8B` is one pointer word in the zero-filled tail of the native `.data` section.
The source audit found no enclosing owner. The preceding cached-section owner ends at `1004CE87`; the runtime directory starts at `1004CE90`.
All five image references have native relocations: reads at `10011E44`, `10011E60`, and `10011EA1`; writes at `10011E4A` and `10011E8E`.
`rts_profile_defaults_data.cpp` owns exactly that four-byte zero value. This ownership change adds no function count.
The Main import in `reset_session_profile_defaults_005cfdb0` remains unchanged. Source-built RTS export qualification remains open.

Evidence remains in `.local/menus/rts-profile-defaults`, with the original RTS hash and complete decoded spans.
Private Debug and Release fixtures pass list insertion, removal, missing nodes, callback link changes, head changes, and self-removal.
The fixtures execute reconstructed code with test-only nodes and the recovered head owner. No original executable or DLL runs.
Shared Debug and Release checks find each provider and the matching head owner once in the normal libraries.
Both owner objects contain exactly four zero-filled bytes, no data relocations, and no other external data definition.
Both fixtures pass against the actual normal objects, including a head-cell alias that checks registration store order.
The checks establish the listed callback and list cases. They do not establish arbitrary physical frame identity or complete component qualification.

## Session topic profile load

One complete provider, `004514D0..00451534`, adds 101 native bytes and 25 instructions. The menu count becomes 993 bodies.
The function constructs the existing packed integer profile for file zero, section `SPCC`, and key `topic_mask`, with both save modes set to two.
It reads the topic mask after construction, then writes the destination, default value, current value, and actual integer-profile table.
It gets the home directory, changes directory, loads `core.ini`, and destroys the same temporary profile.
Directory and load results do not suppress later calls. The function does not restore the previous directory.

Four native owners add 29 logical data bytes: `0073295C` has 11 bytes, `00732968` has five, `00732970` has nine, and `00898914` has four.
The first three owners contain the complete native strings. The mask starts as one zero-filled word.
Image-wide scans find one reference to each string and three mask references, with no references to string suffixes or mask interior bytes.
The source audit found no enclosing canonical owner. Description storage at `0089E3FA` remains an undefined, unsized view.
Existing profile construction, destruction, load, directory, and table providers remain unchanged.

Evidence remains in `.local/menus/session-topics`, with the original Main hash, complete decoded span, native strings, references, and zero-fill checks.
Private Debug and Release fixtures pass ordered calls, post-construction mask capture, callback changes, and ignored results of zero, one, two, and minus one.
The fixtures execute reconstructed source with test-only providers. No original executable or DLL runs.
Shared Debug and Release checks find the new function, four owners, and six existing provider bindings once in each normal library.
Both owner objects retain the native bytes and zero-filled mask. Both fixtures pass against the actual normal objects.
Description ownership and complete component qualification remain open. These checks make no arbitrary physical frame claim.

## Session renderer queries

Seven complete query providers add 98 native bytes and 21 instructions. The menu count becomes 1,000 bodies. No data owner enters the count.
The ranges are `005D3510..005D351D`, `005D3520..005D352D`, `005D3530..005D353D`, `005D3540..005D354D`, `005D3550..005D355D`, `005D3560..005D356D`, and `005D4FA0..005D4FAD`.
They use existing renderer owner `00F5E874` and slots `C8`, `CC`, `D0`, `D4`, `D8`, `DC`, and `190`, respectively.
Each call reads the current receiver and table. The source retains the native fault behavior when either required pointer is null.

The complete image scan finds eight calls, all within `00454DB0`, and no absolute function-pointer references to these wrappers.
The native caller consumes only `AL` from the two byte queries. It consumes whole words from the integer queries and `ST0` from slot `190`.
Bounded OpenGL table words and getter bodies confirm byte, integer, and x87 results. They do not prove the complete renderer table layout.

The compiler uses an extra target load before each integer tail jump. This changes incoming `EAX`, which the actual integer getters do not consume.
The byte getters retain unspecified upper bits; the native caller discards those bits.
The floating wrapper uses a normal call and return, with no floating-point instruction or intermediate floating store.
It preserves unrounded `ST0`; the source return spelling does not define the complete renderer-interface type.
The floating callback frame differs from the native tail jump. Its restored `ECX` is dead before the caller reloads the renderer.
No arbitrary callback-frame identity is claimed.

Evidence remains in `.local/menus/session-renderer-queries`, including complete native spans, caller scans, bounded backend words, and getter evidence.
Private Debug and Release fixtures pass slot selection, receiver changes, input `EDX`, flags, integer results, and integer tail-call stack checks.
The floating case retains all ten bytes of an extended value that cannot fit in a double.
The fixtures execute reconstructed code with test-only callbacks. No original executable or DLL runs.
The complete profile provider is covered in [Session system-profile preparation](#session-system-profile-preparation).
Shared Debug and Release checks pass the actual emitted patterns, renderer relocations, and unique library definitions.
Both fixtures pass against the actual normal objects. No new production state or import binding replaces the existing renderer boundary.

## Session system-profile preparation

Two complete bodies add 1,299 native bytes and 369 instructions. The menu count becomes 1,002 bodies. No data owner enters the count.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `00454DB0..004552BC` | Prepare the session system profile | 1,293 |
| `005CFD6E..005CFD73` | Import total physical memory from RTS | 6 |

The CPU rank compares the first extended value before rounding. Later comparisons read the stored float.
The source retains the native x87 arithmetic, store and clamp boundaries, two power calls, and final integer conversion.
It uses the current x87 control word. Existing power and conversion providers remain unchanged.
The memory import keeps its native RTS boundary; it does not call the source-built RTS body directly.

The function registers five speed profiles, loads their file, and unregisters them before testing the captured result.
Only result one starts speed parsing and system-profile loading. The second load registers and unregisters 25 profiles.
Only result one starts system parsing. The native parser reads five rows, each with 29 output pointers, despite registering 25 system profiles.
Scan results do not control later work. Partial scans retain the remaining table values.

The final stages retain memory adjustments, signed threshold comparisons, renderer-query order, and modular index arithmetic.
The selected row uses the speed-class field after renderer callbacks. The copy reloads the selected index after its first word.
All 29 selected words enter the output. Native constants, tables, workspaces, profile objects, and output storage remain borrowed, unsized views.
Their complete data and startup owners remain separate work.

Evidence remains in `.local/menus/session-profile`, with the original Main hash, both complete spans, local branch checks, and the memory-import binding.
The native proof covers 27 direct call sites, 45 ordered x87 instructions, and both buffer clears.
Private Debug and Release fixtures pass 2,240 bounded cases with test-only storage and provider contracts.
They cover threshold rounding, unsigned rates, memory boundaries, captured load results, ordered cleanup, partial scans, all renderer classes, and late class changes.
The fixture uses the actual reconstructed integer converter. Its power callback records inputs and returns a controlled test result.
Before execution, the import gate permits only Windows and compiler-runtime DLLs. Each receipt records the checked imports.
No original executable or DLL runs. General floating-point equivalence and arbitrary physical frame identity are not claimed.
Shared Debug and Release checks pass both unique body definitions, all 27 call sites, the 45-instruction x87 sequence, and both native buffer-clear patterns.
The memory wrapper retains the exact six-byte import form and the original RTS import symbol.
Both gated fixtures pass against the actual normal objects, including the actual reconstructed integer-conversion object.

## Session window services

Twelve complete bodies add 516 native bytes and 152 instructions. The menu count becomes 1,014 bodies. No data owner enters the count.

| Native range | Function | Bytes |
| --- | --- | ---: |
| `005D0F20..005D0FA9` | Initialize an input object | 138 |
| `005D0FC0..005D0FC8` | Clear input flags | 9 |
| `005D1170..005D1172` | Return the native preflight result | 3 |
| `005D1180..005D1188` | Read the input readiness flag | 9 |
| `00610490..006104C9` | Clear the view overlay | 58 |
| `00611980..00611984` | Forward primary-registry cleanup | 5 |
| `00612AC0..00612ACB` | Test the resource manager | 12 |
| `006197D0..0061982C` | Start foreground input | 93 |
| `00619830..00619834` | Forward input cleanup | 5 |
| `00619940..00619960` | Activate the input object | 33 |
| `0061A5D0..0061A601` | Initialize both view event rings | 50 |
| `0061A610` | End view event rings | 1 |

Input setup captures dimensions before its virtual call. It writes flags before the system-metrics call and retains flag `26` when metrics return zero.
Signed division retains truncation toward zero. Failure cleanup uses the current virtual table.
Foreground setup retains five incoming stack words, although it forwards only four. Activation restores the captured depth after callbacks, including unsigned wrap.
Overlay cleanup clears its guard after the window callback. The existing invalidator obtains the registry again.
Ring initialization retains both calls and ignores their results. The native preflight returns one; the native ring cleanup performs no work.
All storage remains borrowed. Existing resource-manager, ring, overlay, window, and registry providers retain their boundaries.

Evidence remains in `.local/menus/window-services`, including complete native spans and the original Main hash.
The proof checks the real `GetSystemMetrics` and `SendMessageA` import entries and both callee-cleaned argument sizes.
Private Debug and Release fixtures pass 192 cases with test-only callbacks and storage.
They cover callback order, changed tables and registries, late readiness, retained flags, signed dimensions, depth wrap, and all three ring packets.
Before execution, the import gate permits only Windows and compiler-runtime DLLs. Each receipt records the checked imports.
No original executable or DLL runs.

The C++ flag clearer preserves ordered stores but does not reproduce native scratch `AL` and flags. The actual window callers discard those values.
The readiness result uses only `AL`. The empty cleanup can emit `RET 0` instead of `RET`; both preserve this cdecl contract.
No arbitrary callback-frame identity is claimed.
Dialog startup and cleanup are covered in [Session window dialogs](#session-window-dialogs).
Resource cleanup is covered in [Resource manager cleanup](#resource-manager-cleanup). Complete component qualification remains open.
Shared Debug and Release checks pass all 12 unique definitions and seven existing provider bindings in the normal libraries.
Both forwarding entries retain five-byte tail jumps. The manager predicate retains the native fully normalized 12-byte form.
Both gated fixtures pass against the actual normal service objects and existing registry invalidator.
Those three services were undefined at this checkpoint; the later recovery sections cover their complete bodies.

## Session window dialogs

Twenty complete bodies add 2,610 native bytes and 913 instructions. No data owner enters the count.
Together with the five resource-manager cleanup bodies, the menu count becomes 1,039 bodies.

| Functions | Native addresses | Bytes |
| --- | --- | ---: |
| Start and end dialogs | `00603DF0`, `00603ED0` | 359 |
| Error, OK/cancel, yes/no/cancel, yes/no/delete, and cancel constructors | `00603A30`, `00603AD0`, `00603B90`, `00603C70`, `00603D50` | 904 |
| File-dialog constructor and base constructor | `00603220`, `00602E80` | 380 |
| Attach, prepare, and select dialog sessions | `0060EA40`, `0060FC20`, `0060F870` | 212 |
| Append an input listener | `00601EC0` | 210 |
| Button, action, input, title, message, and file-list lookups | `005FBDD0`, `005FBEC0`, `005FBF30`, `005FBF80`, `005FC020`, `005FC260` | 467 |
| File-name character filter | `00602FA0` | 78 |

Startup captures each constructor result before testing it. Failure cleanup orders slots `DC,D4,D8,D0,CC`; normal cleanup orders `CC,D0,D4,D8,DC,C4`.
These suffixes identify addresses within `00F72700`. Each cleanup reads the current slot and clears it after its callback.
Normal cleanup clears active slot `00F727C0` last. Startup failure retains that slot and does not clear the file-dialog slot separately.

All six constructors retain allocation failures, cache/session calls, ordered table writes, lookup short circuits, virtual readiness, and failure destruction.
The error constructor retains its final visibility call. The file constructor retains listener binding even when a prior lookup fails and leaves an input pointer.
The constructors preserve their distinct captured and reloaded session pointers. Existing cache, layout, session, allocator, and view providers remain in use.
The character filter calls the real alpha and digit providers in order. It reads the unsigned low byte and rejects an initial space.

Listener growth retains signed capacity tests, modular arithmetic, partial copy behavior, and the allocator output after the free callback.
Session attachment obtains the manager twice. Preparation tests the current resource after its callback.
The selector searches successors when available, otherwise starts at the head. It retains readiness tests, fallback selection, and cursor updates.
The recovered caller explicitly supplies the manager after selection. Native `0060FC20` instead relies on `0060F870` retaining `ECX`.
The full image has one direct call between these functions. No arbitrary register, callback-frame, or binary-patch identity is claimed.

Evidence remains in `.local/menus/window-dialogs`, with the Main hash, all complete spans, local branches, provider calls, and bounded table words.
The caller scan records 572 direct lookup calls, five listener-append calls, and the sole session-selector call.
Lookup consumers use `AL` or discard the result. Append consumers discard the result. Unspecified upper return bits remain outside these contracts.
The tables receive real owners in [Dialog virtual tables and lifetime](#dialog-virtual-tables-and-lifetime).
Cache descriptors, strings, and seven global slots receive exact owners in [Dialog cache and state owners](#dialog-cache-and-state-owners).
Private Debug and Release fixtures pass constructor failure stages, all 64 cleanup presence patterns, callback mutations, partial lookups, selection, and listener growth.
The fixtures compose the actual reconstructed CRT alpha/digit source. Each configuration checks 1,536 character cases across both locale widths.
Before execution, the import gate permits only Windows and compiler-runtime DLLs. Each receipt records the checked imports.
No original executable or DLL runs. Complete component and data qualification remain open.
Shared Debug and Release checks pass all 20 unique bodies and ten real provider bindings in the current normal libraries.
The normal constructor object binds the recovered character filter through its real function relocation.
At this checkpoint, all borrowed views remain undefined. The later table recovery adds exact owners for the virtual tables.
Both gated fixtures pass against the actual normal menu objects and the actual normal CRT alpha/digit object.

## Dialog virtual tables and lifetime

Thirty-eight complete bodies add 1,075 native bytes and 402 instructions. The menu count becomes 1,077 bodies.
Ten table owners add 340 bytes and 85 function-pointer words. No state, cache-descriptor, or string owner enters this batch.

| Functions | Native addresses | Bytes |
| --- | --- | ---: |
| Seven native no-op or false entries | `005FAE40`, `005FB700`, `005FB710`, `00436E40`, `00436E50`, `005FB720`, `00436E60` | 15 |
| Dispose the dialog base | `00602ED0` | 57 |
| Eight deleting destructors | `006046A0`, `00604720`, `006047B0`, `00604800`, `00604850`, `006048A0`, `006048F0`, `00604940` | 278 |
| Eight readiness checks | `00604690`, `00604700`, `00604790`, `006047E0`, `00604830`, `00604880`, `006048D0`, `00604920` | 210 |
| Listener destruction, cancellation, binding, and comparisons | `00438C20`, `006046E0`, `00602F60`, `006046D0`, `00604750`, `00604770` | 152 |
| Set the result, show a message, and run the dialog | `00603DE0`, `006039F0`, `00602F10` | 140 |
| Detach, notify, and select the session | `0060EA20`, `0060FC50`, `0060EB60` | 73 |
| Clear and replace message text | `005FCE80`, `005FD0A0` | 150 |

The nine constructor tables occupy `006F9608..006F9753`. Their word counts are `9,9,5,10,10,10,10,10,10`, in native address order.
The listener base table occupies `006EE8D0..006EE8D7` and contains two words.
Distinct native table starts bound adjacent owners. Float constants follow the final table and the listener base table.
No conflicting or enclosing source owner exists. Native references and every original table word remain in the evidence packet.
All 85 words bind real recovered functions, including the existing pure-call provider. Production tables contain no numeric substitute addresses.

The disposer captures its session before resetting the table. It reads the cache after session release and clears both fields after cache cleanup.
If no session exists, the disposer retains the cache field. The file destructor first resets its embedded listener table.
Deleting destructors retain flag bit zero and return the original receiver. Readiness checks retain ordered reads and return normalized words.
The seven small entries reproduce actual native no-op and false bodies. They do not replace missing behavior.
Listener comparisons pass inline bytes at offset four to the existing native string comparator.

Message display captures its control before callbacks and reads the result after the dialog loop.
Message clearing reads the child again after its rectangle callback, then retains that child through positioning and row selection.
Byte conversion uses the native 8-KiB temporary. A null text pointer performs no replacement; the source adds no new bounds check.
The dialog loop retains its captured session, virtual calls, manager lookups, input clear, exit handling, and final attachment.
Session selection defines only `AL` on its null exits. Both native callers discard the entire result before their next call.
The full image has no absolute function-pointer reference to that selector.
Cache, layout, text, view, comparison, and allocator providers retain their existing boundaries.

Evidence remains in `.local/menus/window-dialog-lifetime`, including complete spans, local branches, table extents, absolute references, and the original Main hash.
Private gated Debug and Release fixtures compose all 38 new bodies, the earlier 20 dialog bodies, and all ten actual table owners.
They pass constructor failures, readiness combinations, deleting flags, late cache changes, listener calls, and message/session callback changes.
The fixtures use test-only storage and provider contracts. The import gate permits only Windows and compiler-runtime DLLs before execution.
No original executable or DLL runs. Complete component qualification and arbitrary callback-frame identity remain open.
The next section covers descriptor, string, and dialog-state ownership.
Shared Debug and Release checks pass all 38 unique bodies, ten read-only owners, and 17 existing provider bindings.
Every owner has its exact native size and all 85 `DIR32` relocations bind the correct recovered targets.
Both normal libraries expose the corrected byte-return session selector. Its two native callers discard the result.
The earlier 20-body audit also passes with the newly owned tables.
Both gated composed fixtures pass against all current normal dialog, table, and CRT alpha/digit objects.

## Dialog cache and state owners

This batch adds 34 data owners and 439 native bytes. It adds no function body; the menu count remains 1,077 bodies.

| Owners | Native addresses | Count | Bytes |
| --- | --- | ---: | ---: |
| Complete cache descriptors | `00755F88`, `00756060`, `00756140`, `00756220`, `007562E0`, `00756354` | 6 | 168 |
| Independent dialog pointer words | `00F727C0`, `00F727C4`, `00F727CC`, `00F727D0`, `00F727D4`, `00F727D8`, `00F727DC` | 7 | 28 |
| Window/layout filenames and control names | Exact addresses and bounds in `window_dialog_data.h/.cpp` | 21 | 243 |

Each descriptor contains seven words, with three initial pointers: the window filename, event-binding table, and layout filename.
The header, records, load callback, and unload callback start as zero. Native cache loading and cleanup write the header word.
The complete cached-view constructor reads through offset `18`, including both callback fields. Adjacent native objects bound each 28-byte descriptor.
Typed descriptor declarations preserve pointer decay at all existing call sites. The native addresses and canonical identifiers remain unchanged.

The seven independent pointer owners start as zero in the original PE section's virtual tail.
Their owners contain exactly four bytes each. Address `00F727C8` remains outside this batch.
Each string includes its native NUL terminator and excludes alignment padding. Native references and initial bytes support every owner.
No guessed state block, event table, or callback implementation enters production.

The six event-binding owners and their file-dialog handlers are complete in [Dialog event bindings](#dialog-event-bindings).

Evidence remains in `.local/menus/window-dialog-data`, with original references, generic cache readers/writers, the Main hash, and all 34 native byte ranges.
The private packet also records the earlier 58 bodies before the descriptor type changes.
Gated Debug and Release fixtures pass with the actual 34 owners, ten tables, and 58 dialog bodies.
They check initial descriptor pointers and zeros, all seven initial pointer words, and constructor/lifetime composition with test-only provider contracts.
The import gate permits only Windows and compiler-runtime DLLs before execution. No original executable or DLL runs.
Shared Debug and Release checks pass all 34 unique owners, their exact initial bytes, and all 18 descriptor `DIR32` relocations.
The descriptor owner object emits no function code or dynamic initializer. Its six event-binding pointers now bind the owners below.
All earlier 58 body bytes and code relocations remain unchanged, except the six descriptor symbols' type spellings.
Both earlier native/body audits pass. Both gated composed fixtures pass with the actual current normal owner, table, dialog, and CRT objects.


## Dialog event bindings

Nine complete Main bodies add 454 native bytes. The menu count becomes 1,086 bodies.
Twenty-two data owners add 709 native bytes: six binding tables (528 bytes) and sixteen physical name strings (181 bytes).

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `006030C0..006030FC` | Copy the selected file-list text to the captured input | 61 |
| `00603160..006031BA` | Rewrite the resource prefix and enable the matching action | 91 |
| `006031C0..0060321A` | Rewrite the resource prefix and disable the matching action | 91 |
| `00609E90..00609E96` | Return the inline resource name | 7 |
| `00607030..0060703A` | Forward through the file-list child | 11 |
| `00606800..0060680C` | Forward through the row owner | 13 |
| `00605940..0060598B` | Find the indexed row text | 76 |
| `0060B400..0060B436` | Clear the disabled state and notify the current parent | 55 |
| `0060B320..0060B350` | Set the disabled state and notify the current parent | 49 |

The table spans are `00755EC8..00755F57`, `00755FE0..00756027`, `007560B8..007560FF`,
`007561A0..007561FF`, `00756268..007562C7`, and `0075630C..0075633B`.
Each table ends with a full zero record, immediately before an already-owned filename.
The 24-byte records contain the name, event, mode, function pointer, member pointer, and user word.
The sixteen active records retain 32 genuine pointer relocations and their distinct physical name owners.
The member targets are existing result setter `00603DE0` and the three new file-dialog callbacks.
No complete or partial button virtual table is added.

Selection retains both byte guards, the signed index check, and the input-table capture before the text getter.
Row lookup retains separate end captures, signed comparison, modular address arithmetic, and the final fresh end check.
Action callbacks retain the native unbounded copy into 256 bytes and the three-byte `trg` rewrite without a short-name guard.
Enable and disable retain their different state reads and read the current parent after the state callback.
Actual callback modes consume no return value; native stack cleanup is four bytes for selection and eight bytes for action callbacks.

Evidence remains in `.local/menus/window-dialog-events`.
The native audit covers all nine complete spans, direct targets, branches, data bytes, boundaries, and references.
Both current normal objects pass unique-definition, exact-owner, 32-relocation, initialization, and stack-cleanup checks.
The composed Debug and Release fixture uses the actual tables, descriptors, binder, event tree, dispatcher, lookup, and listener implementations.
It checks result values, callback argument order, row bounds, both guards, state modes, missing names, and parent changes after callbacks.
Both fixtures pass an import gate before execution. Receipts record all selected normal-object hashes.
Final common Debug and Release archives pass the refreshed native, owner, member, and interface audits.
All fourteen consumed object hashes remain unchanged; the existing fixture results therefore remain current.
The preceding 34-owner audit also passes, with all 58 earlier body bytes unchanged.

Setter `0060B1D0` is complete in [Dialog state setter](#dialog-state-setter).
Its retained native evidence includes the tail jump through slot `80h` and actual button target `0060B8F0`.
The fixture uses an explicit state-setter contract; it does not qualify that missing provider or its nested callbacks.
Private stack aliases, fault registers, complete component links, and full-game compatibility remain unproved.
No original component runs.


## Dialog button state handler

Main `0060B8F0..0060B981` adds one complete body: 146 native bytes and 54 instructions.
The menu count becomes 1,087 bodies. No data owner or partial virtual table is added.
Native cell `006F9E00` identifies this handler as the button's state callback.

The handler selects pressed, disabled, or inactive imagery, then falls back to the default image.
It captures the sprite and raw bitmap before the first invalidation.
After that callback, it captures the sizing table and stores the bitmap before reading height and width.
The size target is read from that captured table after both metric callbacks.
The second invalidation uses the sprite's current table.
Only the image-change path reads the public mode word again after those callbacks.
The final button table is captured before the mode store and its invalidation call.
Existing width and height providers `0061A8C0` and `0061A8D0` supply the direct dependencies.

Evidence remains in `.local/menus/window-dialog-state`.
The native audit checks the complete span, all local branches, both direct providers, and four concrete table cells.
Gated reconstructed Debug and Release fixtures pass 512 image-selection cases.
A mutation case changes the real public mode word, sprite pointer, bitmap, bitmap table, size target, and final button table.
It checks callback order, captured identities, late target reads, and the full stored mode word.
Both normal Debug and Release objects pass the same gated fixture.
Archive checks bind both current objects to exact archive members, retain unique real providers, and check four-byte callback cleanup.
Receipts record object hashes and imports. Final archive checks also pass after the physics-only rebuild.
All four consumed object hashes remain unchanged, so both gated fixture results remain current.

Setter `0060B1D0` is complete in [Dialog state setter](#dialog-state-setter).
Two bounded private C++ candidates still emit a nested call and a new argument packet instead of the native public-word tail jump.
Those candidates receive no production definition or function credit.
The button handler's ordinary callback behavior does not qualify all provider-entry registers, private stack aliases, fault states, or component links.
No original component runs.


## Public dialog commands

Seven complete Main bodies add 282 native bytes and 90 instructions. The menu count becomes 1,094 bodies.
Two exact label owners add seven bytes, including their terminators and excluding alignment padding.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `00603F70..00603F98` | Show the current error dialog | 41 |
| `00603FA0..00603FB2` | Forward with the physical `Ok` label | 19 |
| `00603FC0..00604009` | Call the label slot and repeat the current confirmation dialog | 74 |
| `00604010..00604022` | Forward with the physical `Yes` label | 19 |
| `00604030..0060406E` | Repeat the yes/no/cancel dialog | 63 |
| `00604070..006040AE` | Repeat the yes/no/delete dialog | 63 |
| `005FD9A0..005FD9A2` | Genuine one-argument control no-op | 3 |

Label owners are `0075639C..0075639E` (`Ok`) and `007563A0..007563A3` (`Yes`).
Existing dialog globals and message tables supply the other storage.
Concrete cell `006F9E38` binds the label slot to the recovered no-op. No button table owner or text-update behavior is invented.

The confirmation commands repeat only when the full returned word equals `AC1h`.
They refresh the dialog global on retry and restore the captured active-dialog pointer after completion.
A missing confirmation returns `ABCh`; a missing yes/no/delete dialog returns `ABDh`.
`00603FC0` reads its public message word after the label callback, then retains that value through every retry.
Its first show call also reads the dialog global again after the label callback.
The other two repeating commands retain their initial receiver for the first call.
There is no added null check after a callback changes a dialog global.

Evidence remains in `.local/menus/window-dialog-commands`.
The native audit checks all seven complete spans, branches, direct calls, label bytes, and concrete table cells.
It also retains caller `00603380`, which compares the full confirmation result against `ABEh`.
Both normal Debug and Release archives pass unique-definition, exact-member, owner, relocation, and stack-cleanup checks.
The no-op matches all three native bytes; following alignment bytes remain outside its body.
Both gated normal-object fixtures pass null defaults, exact retry status, changed receivers, nested active restoration, and both physical labels.
The public-home case changes the reconstructed caller's actual message word during the label callback.
Later show callbacks change that word again; retries still receive the captured message.
A separate case uses the actual recovered no-op. Mutable callback contracts remain test-only.

Setter `0060B1D0` is complete in [Dialog state setter](#dialog-state-setter).
Private stack aliases outside the checked public word, provider-entry registers, fault states, and complete component links remain unproved.
No original component runs.


## Kind-1 dialog control construction

Four complete Main bodies add 1,289 native bytes and 442 instructions. The menu count becomes 1,098 bodies.
This closes the existing layout factory's kind-1 constructor boundary. It adds no data owner.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `0060BB60..0060BBDF` | Construct the label button from its current layout record | 128 |
| `0060BBE0..0060BDBB` | Build its five text layers and state callbacks | 476 |
| `00616830..00616A56` | Construct the layered text sprite and arrays | 551 |
| `00616B20..00616BA5` | Load one layer font and store its geometry, metrics, and color | 134 |

Construction retains the cursor across base callbacks, then reads its current record.
The builder clamps both coordinate pairs with signed comparisons.
It replaces the public mode and identifier words with the second coordinates before later callbacks.
Parsed layer colors occupy the actual pending color arguments.
The last four parsers reuse the public second-font word, and the first final callback receives that word's address in EAX.
The font name remains a pending stack argument across the manager getter.

Sprite construction reuses one allocator output word and retains the separate public count reads.
The first count supplies the byte array and both coordinate-array sizes.
Later arrays sample the current public count separately; zeroing also reads that word during each iteration.
The six initialized arrays retain their captured pointers. The color array remains uninitialized.
A positive count with any missing initialized array reaches the native unguarded write.
A missing color array alone allows construction to return; later consumers can still fault.
No replacement failure handling or invented success flag is added.

Font metrics retain all upper mode bytes after the native low-byte Boolean replacement.
The layer method captures the Y array before storing X, reads descent after storing width, and captures colors before storing height.
The builder retains fresh callback-table and final sprite reads.

Evidence remains in `.local/menus/dialog-text-construction`.
The native audit checks all four spans, branches, direct providers, and three concrete callback cells.
Gated private Debug and Release fixtures pass the complete constructor chain with the existing text length and copy implementations.
Explicit contracts exercise public count changes, count/array aliases, size wrapping, all six unguarded allocation faults, and the uninitialized color array.
They also check pending color identity, changed pending font names, shared public parser output, coordinate clamping, and callback freshness.
Both normal Debug and Release fixtures also pass, using the three current implementation objects.
Archive checks bind all six selected object/configuration pairs to exact current members.
They confirm all four unique bodies, their stack cleanup, ten existing semantic providers, and the factory's exact constructor symbol.
This constructor batch adds no data owner. The layered table is now complete in [Layered text table and methods](#layered-text-table-and-methods).

Label table `006F9E08` is complete in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds). Layered table `006FA700` is complete in [Layered text table and methods](#layered-text-table-and-methods).
Their state and sizing targets are complete in [Layered dialog state and sizing](#layered-dialog-state-and-sizing).
Setter `0060B1D0` is complete in [Dialog state setter](#dialog-state-setter).
The fixtures do not qualify those callbacks, arbitrary private stack aliases, provider-entry registers beyond checked packets, or complete component links.
No original component runs.


## Layered dialog state and sizing

Five complete Main bodies add 702 native bytes and 265 instructions. No data owner is added.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `0060BE20..0060BF93` | Apply the label-button layer state and color | 372 |
| `00616C20..00616D16` | Grow the layered sprite and apply alignment | 247 |
| `00616BB0..00616BC8` | Set a zero layer byte to one | 25 |
| `00616BD0..00616BE8` | Clear a nonzero layer byte | 25 |
| `00616BF0..00616C10` | Replace a changed layer color | 33 |

State updates retain one captured sprite through the five flag calls.
The helpers read the current array pointer each time and read the callback table after the store.
A nonzero flag byte remains unchanged when setting it; clearing accepts any nonzero value.
Color selection tests the computed address, not the stored color value.
The handler captures bytes in native order and retains the same packed color through both color callbacks.
It reads the public mode again afterward, stores the full word, and supplies that word in EDX to the final invalidation.

Sizing captures a signed positive count and the four array pointers.
Coordinate sums wrap before signed maximum comparisons. Negative extents do not increase the initial zero maxima.
Stored extents only grow before the resize callback.
The method reads the current mode after resize and then reads that mode's coordinates and callback table.
Centered alignment divides signed width toward zero; subtraction retains native wrapping.
Other mode values make no movement call.

Evidence remains in `.local/menus/dialog-layer-state`.
The native audit checks five complete spans, all local branches, three direct helpers, and six concrete virtual cells.
Gated private Debug and Release fixtures pass 189 state/sizing combinations and focused alias cases.
They check current-table reads after stores, a changed public mode word, the final EDX packet, stable color capture, and changed sprite pointers.
Additional cases cover zero colors, signed overflow, negative dimensions, and a changed resize mode and table.
A composed case runs these five providers with all four preceding constructor bodies and the existing text length and copy implementations.
Normal Debug and Release object audits and gated composed fixtures pass.
The audits verify all five bodies, the final EDX packet, provider bindings, and exact archive members.
Receipts are `shared-result.json` and `fixture-result.json` in the evidence directory.
Together with the four streaming startup bodies recorded separately, the menu inventory reaches 1,107 bodies.

The label class table is complete in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds). The layered table is complete in [Layered text table and methods](#layered-text-table-and-methods).
Setter `0060B1D0` is complete in [Dialog state setter](#dialog-state-setter).
Private contracts do not establish arbitrary provider-entry registers, untested private stack aliases, original fault states, or complete component compatibility.
No original component runs.


## Dialog state setter

Main `0060B1D0..0060B1F2` adds one complete body: 35 bytes and nine instructions. No data owner is added.
The menu inventory reaches 1,108 bodies.

The setter reads the public mode word before the stored state at receiver offset `1AE`.
Equal values return with the original argument cleanup and comparison flags.
A changed value captures the current table before storing the state.
It rewrites the same public argument word, then jumps through table offset `80`.
The callback receives the original return address, receiver, full mode in EAX, and captured table in EDX.
A small assembly leaf preserves this contract; ordinary C++ candidates created a different call packet.

Seven native direct calls and two bounded virtual cells are recorded in `.local/menus/dialog-state-setter`.
Cells `006F9E00` and `006F9E88` select the completed bitmap and label state handlers.
These cells establish concrete targets, not enclosing table ownership.

Private Debug and Release audits match all 35 emitted bytes to the native body, with no relocations or dynamic initializer.
Gated fixtures pass the equal-path register and flag checks, stack cleanup, public-word identity, and callback result propagation.
A dispatch-cell alias checks that the state store precedes the target read.
The composed fixture retains 189 state/sizing cases, public mode mutation, final EDX, and constructor coverage.
It also runs the actual bitmap handler and dimension wrappers through this setter.
Normal Debug and Release audits match all 35 bytes and verify the unique provider and exact archive members.
Gated fixtures pass against both normal object sets. The five prior dialog audits also accept the actual setter provider.
Current receipts are `shared-result.json` and `fixture-result.json` in the evidence directory.


## Layered text table and methods

Seven complete Main bodies add 736 native bytes and 277 instructions. The menu inventory reaches 1,115 bodies.
One complete table adds 120 bytes with 30 code relocations.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `00616A60..00616B19` | Release fonts, text, arrays, and the base resource | 186 |
| `00616D20..00616DCA` | Draw enabled layers with fonts | 171 |
| `00616DD0..00616E96` | Replace wide text and refresh layer metrics | 199 |
| `00616EA0..00616EE3` | Set text from an exact successful catalog result | 68 |
| `00616EF0..00616F27` | Widen byte text and dispatch the wide setter | 56 |
| `006170D0..006170E5` | Store anchors and invoke sizing | 22 |
| `006170F0..00617111` | Dispose and optionally free the receiver | 34 |

Table `006FA700..006FA777` contains exactly 30 function pointers.
Constructor `00616830` and disposal `00616A60` install its address.
The next constructor, `00617120`, installs the separate table at `006FA778`.
All 30 targets now have complete production providers. The complete label table follows in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds).

Wide replacement retains its initial input through invalidation and frees the current text afterward.
Allocation writes the original public argument word while the length argument remains pending.
Any nonzero allocation status accepts that output; zero status masks it to null.
Metric updates retain the count and font array, but reload the font after the width store.
Sizing and final invalidation use current callback tables. Catalog results other than exactly one do not dispatch.

Drawing keeps the captured text and copied color in their actual pending argument words through the font call.
It reads coordinates in native order and reads the current count after each layer.
The native draw packet is `(x, y, color, text)`; the existing assembly provider reads these actual words.
Its header's parameter order does not describe that packet. This batch retains the actual provider and assembly call boundary.
Disposal captures its positive font count and array, retains each pending resource word through the manager getter, and frees current arrays in order.
It does not clear those array fields. The deleting destructor samples its public low flag byte after disposal.

Evidence remains in `.local/menus/layered-text-table`.
Private Debug and Release audits verify seven complete native spans and the full table's 30 code relocations.
Gated fixtures pass public-home mutation, allocation status masking, metric captures, draw packet identity, fresh tables, and ordered disposal.
They also check a dispatch-cell alias and a changed public deletion flag.
Normal Debug and Release audits verify all seven unique bodies, the complete table, and every selected archive member.
All 30 table relocations bind to unique actual production providers. Both gated normal fixtures pass without compiler warnings.
The three affected prior dialog audits and normal fixtures also pass with the complete table owner.
Current receipts are `shared-result.json` and `fixture-result.json` in the evidence directory.
Full component links remain separate qualification work.


## Control list methods

Three complete Main bodies add 342 native bytes and 113 instructions. No data owner is added.
The menu inventory reaches 1,118 bodies.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `0060D160..0060D16C` | Store the parameter word at receiver offset `1C6` | 13 |
| `0060D170..0060D241` | Grow the value array and append a public word | 210 |
| `0060D250..0060D2C6` | Remove the first matching word and shift successors forward | 119 |

Append captures the signed count and capacity. Growth comes from offset `1D2`, separate from the parameter at `1C6`.
Capacity and allocation sizes retain unsigned wrapping. Any nonzero allocation result enters the copy path.
Each copied word reads the current source-array field. Overlapping copies proceed forward, rather than using a bulk move.
Freeing the current old array precedes publishing the current allocator output.
The appended value is read from its original public word afterward. The final count uses the initial captured count.

Append returns the computed insertion address with only AL replaced by its comparison against the current end address.
An allocation failure can therefore return a nonzero full word with AL zero.
Removal captures its search count and data, then reads the current count and data for the end comparison.
It shifts successor words forward and uses the captured decrement value even if those stores change the count field.
Its native raw cursor return is retained.

Evidence remains in `.local/menus/control-list-methods`.
Nine bounded cells bind these methods in the list, bitmap-button, and label-button tables.
The complete owners follow in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds).
Private Debug and Release audits pass all three native spans and emitted return cleanup.
Gated fixtures pass 50 cases covering return words, signed counts, wrapping, overlapping copies, current-field aliases, and callback changes to public arguments.
The allocator and free callbacks also change the retained output word to check its late publication.
Normal Debug and Release object/archive audits and gated fixtures pass. Full component links remain separate qualification work.


## Control lifetime closure

Nine complete Main bodies add 626 native bytes and 191 instructions. No data owner is added.
The menu inventory reaches 1,127 bodies.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `00609BD0..00609C0A` | Free an event tree after its children | 59 |
| `00609C10..00609C2D` | Release the current tree and clear the root | 30 |
| `00609C30..00609C76` | Release base resources and the event tree | 71 |
| `0061AC20..0061AC2A` | Publish the button-base table and dispose the base | 11 |
| `0060D2D0..0060D326` | Dispose the list and optionally free its receiver | 87 |
| `0060BDC0..0060BE16` | Dispose the label child, list, and base | 87 |
| `0060D360..0060D381` | Dispose and optionally free the label receiver | 34 |
| `0060B810..0060B8E4` | Dispose owned bitmap resources, list, and base | 213 |
| `0060D330..0060D351` | Dispose and optionally free the bitmap receiver | 34 |

Tree release captures its receiver independently from the mutable public word.
It releases the left child, then reads the current right child. Both child arguments remain pending through the parent free.
It clears offsets `C`, `10`, and `14` before freeing the node.
The caller clears its current root afterward, including a root replaced during callbacks.

Base disposal retains each pending resource argument through the manager getter and release.
It clears the first resource after release, then reads the current second resource and finally disposes the event tree.
Label disposal clears its child and sprite fields only when the initial child exists.
Bitmap disposal captures its initial ownership byte; a zero byte retains the child and image fields.
Owned images are read and released in native order. Their resource fields remain uncleared.
List fields are cleared only when their current array exists, after freeing it.

All three deleting destructors read the low byte of their original public flag after disposal.
The emitted audit checks those actual argument homes, plus the tree's single initial public-node load.
Four bounded virtual cells bind the three new deleting methods and the existing layered child destructor.
Other control tables remain genuine unowned views. The three complete button tables follow in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds).

Evidence remains in `.local/menus/control-lifetime`.
Private Debug and Release audits and gated fixtures pass 218 cases without compiler warnings.
Cases cover all bitmap presence patterns, ownership bytes, pending resource changes, recursive argument windows, current pointers, and late public flags.
The composed case runs the real layered child destructor through the new label and base cleanup chain.
Normal Debug and Release object/archive audits and gated fixtures pass. Full component links remain separate qualification work.


## Control child configuration, state, and focus

Seven complete Main bodies add 454 native bytes and 166 instructions. No data owner is added.
The menu inventory reaches 1,134 bodies.

| Native span | Behavior | Bytes |
| --- | --- | --- |
| `00609D40..00609E15` | Forward order, configuration, and style to the captured child | 214 |
| `0060AD50..0060AD77` | Disable the control and reapply its saved mode | 40 |
| `0060AD80..0060ADB2` | Enable the control and reapply its saved mode | 51 |
| `0060ADC0..0060ADEF` | Bind the view and reapply the saved mode | 48 |
| `0060ADF0..0060AE2A` | Refresh the child and select the current state | 59 |
| `0060B200..0060B20D` | Acquire focus and set the local focus byte | 14 |
| `0060B210..0060B22B` | Release focus and invalidate through the captured table | 28 |

Configuration retains one child through all three callbacks and reads its current table before each call.
Its 17-word and nine-word calls preserve the native pending argument areas and read order.
Four x87 load/store pairs retain floating-point exception flags and signaling-NaN conversion.
The null-child path retains the incoming full EAX value.
Refresh reads the current mode, record, and record flag after configuration callbacks, then calls the actual state setter.

Enable and disable retain their native partial EAX results when no state callback runs.
Their different table-capture and store order remains exact. Enable and bind clear byte `8` after the state callback.
Focus acquisition supplies the original incoming EAX to the existing provider, then sets byte `9` even when the control is inactive.
Focus release retains the provider's raw result, captures the current table, clears byte `9`, and forwards through invalidation.
Small ABI leaves preserve those entry-register and pending-word contracts.

Evidence remains in `.local/menus/control-state-configuration`.
Eighteen bounded table cells bind the six shared control methods. No enclosing table owner is claimed.
Private Debug and Release audits pass all seven spans; four small bodies match native bytes apart from actual focus-call relocations.
Gated fixtures pass 42 cases without warnings, including x87 flags, raw returns, callback changes, and real focus/setter/label-state composition.
Normal Debug and Release audits and gated 42-case fixtures pass against the current objects.
The audits bind all five selected members per configuration to exact archive bytes and verify the unique actual providers.
COFF function boundaries retain local Debug assembly labels; the four exact ABI comparisons remain unchanged.
Current receipts are `shared-result.json` and `fixture-result.json` in the evidence directory.
Full component links remain separate qualification work.

## Menu resource sound and voice pool

Six source files add fourteen complete Main bodies with 737 native bytes.
They close the resource sound bridge through holder creation, voice construction, gain control, and deletion.
The existing network pool publisher and reference release remain the canonical providers.

| Native span | Body | Bytes |
| --- | --- | --- |
| `004ED0D0..004ED15D` | Create and register a voice holder | 142 |
| `004F0550..004F0559` | Initialize the pool and register its exit callback | 10 |
| `004F0560..004F05AB` | Initialize every pool link and the header | 76 |
| `004F05B0..004F05BB` | Register the exit callback | 12 |
| `004F05C0` | Native empty exit callback | 1 |
| `004F05D0..004F05D4` | Forward to the canonical pool publisher | 5 |
| `004F05F0..004F06E0` | Construct a voice and acquire its sound child | 241 |
| `004F06F0..004F070D` | Release the captured child and publish the base table | 30 |
| `004F0710..004F0726` | Remove the current free slot | 23 |
| `004F0730..004F0741` | Append a slot after the current tail | 18 |
| `004F0790..004F07D1` | Clamp gain with the actual x87 status tests | 66 |
| `004F0AB0..004F0AD2` | Dispose and conditionally recycle a voice | 35 |
| `004F0AE0..004F0AFF` | Publish the base table and conditionally free storage | 32 |
| `00619CC0..00619CED` | Play a resource sound through the actual public holder word | 46 |

The factory captures the source before it clears the output holder.
It reads the remaining arguments after allocation and retains the registration group through child callbacks.
It captures the old reference count before the output write, then performs all three modular reference stores.
The zero result calls the actual deleting virtual provider before registration.

The constructor preserves the native field order and the pending gain argument.
It reads the source argument after gain control, captures the returned child, and reads the child's table again after preparation.
The duration result overwrites public argument seven before the x87 conversion.
The bridge uses its caller's gain word as the temporary holder and forwards the actual release result.
Small assembly boundaries preserve these public argument slots and the gain routine's partial EAX behavior.
The deleting destructor reads its public flag after child cleanup. The base destructor captures the flag before its table write.

Five exact data owners add 355,364 bytes:

| Native span | Owner | Bytes |
| --- | --- | --- |
| `00A6FEE0..00AC6AF3` | Canonical network pool header and slot storage | 355,348 |
| `00AC6AF4..00AC6AF7` | Canonical network pool pointer word | 4 |
| `006F3A2C..006F3A2F` | Duration sentinel, raw `BF800000` | 4 |
| `006F3A30..006F3A33` | One-entry voice table, target `004F0AB0` | 4 |
| `006F3A34..006F3A37` | One-entry base table, target `004F0AE0` | 4 |

The pool initializer proves a 20-byte header followed by 1,024 slots with a 347-byte stride.
The last slot is the tail sentinel, so allocation supplies 1,023 slots before exhaustion.
The entire pool and pointer word occupy the original writable loader-zero section tail.
The three small owners occupy the original read-only section.
The next independent table starts at `006F3A38`, as the constructor at `004F0FA0` proves.
A full native text scan finds pool references only in the initializer, publisher, allocator, and recycler.
The source audit finds no conflicting named owner. The network aliases retain their existing symbols.
Loader-zero bytes, initialized links, and constructed voice fields remain distinct states.
No automatic startup registration map or memory backend is invented.

Evidence and checks remain in `.local/menus/menu-voice-lifecycle`.
Fresh LLVM listings cover every complete span, branch, call, and table boundary.
Private Debug and Release audits pass native span, data permission, owner size, relocation, public argument, and stack cleanup checks.
The gain and bridge bodies match native instructions after normalization of their genuine relocations.
The gated reconstructed fixture passes 32 groups in each configuration and checks all 1,024 links and 1,023 usable slots.
It composes the actual network pool publisher and reference release.
Its source, child, registrar, allocator, and exit callbacks are explicit fixture contracts.
Cases cover changed child tables, public duration writes, source/output aliasing, reference/output aliasing, wraparound, late deletion flags, and NaN payloads.
Normal Debug and Release audits pass against the current objects and exact archive members.
The normal composed fixture passes all 32 groups in each configuration after the import gate.
Archive checks confirm one definition for every new body, owner, and required canonical service.
No original executable or DLL runs.

## Button input, activation, hover, and sound

Three source files add eleven complete Main bodies, 1,392 native bytes, and 490 instructions.
They connect all three button input modes to real state, activation, sound, and observer providers.
No data owner or enclosing table receives new credit.

| Native address | Bytes | Behavior |
| --- | ---: | --- |
| `0060AE30` | 329 | Dispatch mode-zero key, pointer, and repeat events |
| `0060AF80` | 245 | Dispatch mode-one key and pointer events |
| `0060B080` | 286 | Dispatch mode-two key and pointer events |
| `0060B1A0` | 40 | Tail-dispatch through the actual public event-pointer word |
| `0060B230` | 103 | Enter hover, query capture, play sound, and select state |
| `0060B2A0` | 117 | Leave hover and apply the mode-specific state transition |
| `0060B360` | 151 | Press, notify parents, activate repeat, and visit observers |
| `0060B440` | 26 | Send the actual release packet to the current parent |
| `0061AC40` | 68 | Play activation sound, fill the output word, and notify the current parent |
| `00602A90` | 13 | Clear the actual output word and return its address |
| `005D0FD0` | 14 | Return the captured input word only when capture is active |

`button_input_dispatch.cpp` supplies the three complete mode handlers and exact tail selector.
`button_audio_activation.cpp` supplies activation, press, release, and the real default payload provider.
`button_pointer_events.cpp` supplies hover transitions and the actual foreground capture query.
The existing setter `0060B1D0`, enable method `0060B400`, sound bridge `00619CC0`, and CRT character helpers remain canonical.
The foreground receiver reuses `core::game_foreground_view_00f75168` as its existing native storage view.

Activation initializes its local output word before the sound call.
Control slot `34` receives that word's address and can change its value and the control's parent.
The method then reads the current parent and table, and sends the captured control, event `0AAA0000`, and current output value.
The output word and the parent's actual third argument remain separate storage.
The retained decompiler's apparent incoming ESI payload is incorrect. The native instructions prove the output-word copy.
The default slot provider clears that output word and returns its full address.

Press selects state before two distinct parent notifications.
It reads the parent again for the second packet, then reads the current signed repeat period.
A positive period sets a wrapping four-times countdown before activation.
It reads the direct callback after activation. Only after that callback does it capture the observer array and modular end.
Observer callbacks can change entries within that captured range. Changes to the control's array or count do not change its captured end.
The method retains its captured control and returns the actual last callback DWORD, or zero when no callback runs.

The mode handlers retain their captured pointer-event flags across callbacks.
They distinguish direct state virtual calls from the real setter and enable providers.
Alphabetic shortcuts compare the two actual lowercase results from unsigned low bytes.
Nonalphabetic shortcuts retain the full DWORD comparison. Focused Enter remains a separate accepted path.
The first lowercase argument remains pending until the second cdecl call returns.
Mode zero retains the original nonzero repeat-period test, wrapping decrement, and signed countdown comparison.
A repeat activation sets the suppression BYTE to one, then clears it to zero after the callback.
Hover paths retain their partial EAX returns and sample the current state after sound callbacks.
Four small assembly bodies preserve exact selector, hover, and release interfaces.

Evidence remains in `.local/menus/button-audio-events`.
Fresh LLVM listings cover every byte, branch, direct call, tail transfer, and return in all eleven spans.
`native-contract.json` records output words, parent packets, observer captures, partial returns, and pending lowercase arguments.
Bounded table cells corroborate the actual virtual targets.
Their complete button tables follow in [Shared button virtual tables and bounds](#shared-button-virtual-tables-and-bounds).
Private Debug and Release audits pass all stack interfaces and four exact ABI comparisons after genuine relocation normalization.
Both gated fixtures pass 121 groups with eighteen actual implementation objects.
They compose the real setter, enable method, voice factory/constructor/pool/lifetime, sound bridge, network publisher/release, and CRT alpha/lowercase/data providers.
Explicit fixture contracts supply sound children, registration, parent/state/observer callbacks, and unentered nondefault locale services.
Cases cover changed output and parent words, argument aliases, current observer entries, captured flags and ends, timer wrap, ASCII matching, sound suppression, and raw EAX.
The tests do not prove original private frame offsets, incidental registers outside the stated interfaces, or exceptional fault-stack identity.
Normal Debug and Release fixtures pass all 121 groups after their import gates.
The shared audit passes all eleven interfaces and four exact ABI comparisons against the normal objects.
All eighteen consumed objects match their exact archive members in each configuration.
The final receipts record current object and archive hashes, with one definition for each required canonical provider.
Only reconstructed fixtures execute. No original executable or DLL runs.

## Shared button virtual tables and bounds

Three source files add ten complete Main bodies, 153 native bytes, and five exact data owners with 413 payload bytes.

| Native address | Bytes | Behavior |
| --- | ---: | --- |
| `005FDAB0` | 3 | Set AL to one |
| `005FD980`, `005FD990` | 3 each | Clear AL |
| `00602A80` | 3 | Return unchanged EAX and remove one public word |
| `005FD9B0` | 13 | Fill the output word with the real default-selection address |
| `005FD9C0` | 13 | Store and return the full selection word |
| `005FD9D0` | 7 | Read the full selection word |
| `005FDA10` | 7 | Read the focus BYTE into AL |
| `00609F30` | 100 | Initialize shared bounds, query the control, and select the current child bounds |
| `00609FA0` | 1 | Run the native empty bounds finalizer |

Five short assembly interfaces retain the original partial EAX effects and unused public word.
The other providers use readable C++.
The default-selection provider captures its output pointer before writing through it.
The existing payload-clear provider `00602A90` now uses the same capture, without additional function credit.
Both return the captured address when the output aliases its own public argument word.
The default-selection address `008CE020` remains a genuine borrowed view. This batch does not invent its enclosing owner.

The complete button-list, bitmap-button, and label-button tables start at `006F9CF8`, `006F9D80`, and `006F9E08`.
Each owner contains 33 native function pointers, or 132 bytes.
All 99 ordered targets bind existing canonical providers or the complete providers above.
Their final slots differ: the real purecall service, bitmap-state provider `0060B8F0`, and label-state provider `0060BE20`.
Each following zero word lies outside the owner. The next independent constructor table starts eight-byte aligned at the following address.
No source-built provider is replaced with a generic callback.

The remaining owners are the initialization BYTE at `00F727E8` and sixteen-byte scratch rectangle at `00F727EC`.
Both occupy the original writable loader-zero tail. The intervening three bytes receive no ownership credit.
The full native text scan finds their direct references only in the bounds provider.
The actual rectangle provider `00609EB0` agrees on the four-word output extent.
The canonical data scan finds no conflicting or enclosing address-named owner.

Bounds initialization retains the other flag bits and sets bit zero before clearing the four scratch words.
It then registers the real empty finalizer. A registration failure does not stop the query.
Re-entry sees the initialized flag. The method reads the current control table after registration.
It invokes slot `64` with the shared rectangle, then reads the current child.
It returns that child's bounds at offset eight, or the shared rectangle when no child remains.
The registered finalizer leaves both owners unchanged.

Evidence remains in `.local/menus/button-shared-tables`.
Fresh LLVM listings cover all ten complete spans and exact native table words.
Private Debug and Release fixtures pass 145 groups after their runtime import gates.
They compose 25 actual objects, including prior input/audio/CRT, setter, bitmap-state, invalidation, rectangle, and new table providers.
Cases cover real table dispatch, selection words, raw EAX, public output aliases, repeated initialization, changed tables and children, re-entry, and wrapping rectangle bounds.
The prior input/audio fixture also passes all 121 groups in both configurations after the payload-clear correction.
Unentered native slots use explicit failing fixture contracts. The fixture receipt names each contract.
The native/object audit checks all 99 table relocations, five exact ABI leaves, stack cleanup, owner permissions, and zero initialization.
Normal Debug and Release fixtures, emitted-code audits, and exact current archive-member checks pass.
Original private frame identity, incidental registers outside the stated interfaces, and exceptional fault-stack identity remain unproved.
Only reconstructed fixtures execute. No original executable or DLL runs.

## Scene voice-state rotation

The shared provider `004ED230..004ED249` adds one complete Main body with 26 native bytes.
It captures the voice pointer, clears its current state byte at offset `155h`, and stores the captured byte at `156h`.
A null holder value produces no state writes.
This provider supplies the recording effect queue. It receives menus body credit and no data-owner credit.
Evidence and passing private and normal Debug/Release checks remain in `.local/network/recording-effect-queue-semantic-v1`.
Existing voice, pool, and transport limits remain explicit. No original game component runs.


Normal Debug and Release checks pass 69 groups each against nine runtime origins and ten audited origins. All three complete emitted spans and named bindings match. Independent review passes. Resource/backend controls and unowned table views remain explicit limits.

Normal Debug and Release checks pass 106 groups each through thirteen runtime origins and fourteen audited origins. The complete 422-byte constructor and its bindings match. Independent review passes. Interface tables remain unowned views.

Normal Debug and Release each pass 155 groups through four runtime origins and five audit records.
Four native frames cover 431 bytes. Two readable lookups cover 113 native bytes.
All current canonical archive members pass the gate before execution.
Memory free and invalidation remain controlled boundaries. No new storage owner receives credit.

Normal Debug and Release each pass 96 groups through four runtime origins and six audit records.
All three complete native frames pass through the actual tree and free providers.
Current archive members pass the gate before execution. Invalidation and the lowest memory dispatcher remain controlled.
No menu storage owner receives credit.

Normal Debug and Release each pass 404 groups through eight runtime origins and thirteen audit records.
Nine native frames cover 826 bytes; two readable getters cover 34 native bytes.
Actual row removal, tree, free, selection, range, and propagation providers compose.
Invalidation and the lowest memory dispatcher remain controlled. No menu storage owner receives credit.

Normal Debug and Release each pass 319 groups through ten runtime origins and fifteen audit records.
All three append frames preserve 547 native bytes and 204 instructions without new storage owners.
Actual tree, allocation, free, selection, and observer providers compose within the stated boundaries.
Failure masks, public argument aliases, overlaps, and the stated null-output faults retain their checked behavior.

Both shared configurations pass 148 base groups, two alias groups, and the focused BFF regression.
Two new bodies preserve 184 native bytes and 54 instructions.
The existing widening provider preserves all 38 native bytes after the independently reported argument-alias correction.
Two Release consumers now call that provider; their unchanged source receives no additional recovery credit.

Both shared configurations pass 1,370 groups through seven runtime origins and twelve audit records.
Five new bodies cover 348 native bytes and 126 instructions without new owners.
Four exact frames preserve 327 bytes; the enabled-child query uses readable source for 21 native bytes.
Actual selection, count, range, tree, and propagation providers compose through the stated invalidation and recipient controls.

Both shared configurations pass 18,648 groups through seven runtime origins and ten audit records.
Five new bodies preserve 479 native bytes and 177 instructions without new owners.
Actual scaling, float conversion, selection guards, tree traversal, and hover callers compose through the stated controls.
Two signed-division fault prefixes per configuration receive zero complete-operation credit.

Both shared configurations pass 1,907 expected-result groups through four actual runtime origins.
Three new style bodies preserve 498 native bytes and 185 instructions without new owners.
Two null-child fault prefixes remain separate from complete groups. The independent core review passes.

Both shared configurations pass 287 expected-result groups through thirteen actual runtime origins.
Four new lap-time column commands preserve 199 native bytes and 86 instructions without new owners.
Checks cover signed row limits, list changes, style modes and partial allocation publication.

The lowest memory dispatcher and final observer remain controls.
The independent core review passes. Full menu dispatch remains unqualified.


### Object dispatch completion

`view_object_dispatch.cpp` now uses C++ for its final four assembly bodies.
These are existing recovered bodies, not new function or storage owners.

| Native span | Bytes | Behavior |
| --- | ---: | --- |
| `00613620..00613627` | 8 | Call own slot 8, then set the result low BYTE to one. |
| `00613630..00613634` | 5 | Return own slot 7 callback word. |
| `00613640..00613658` | 25 | Call child slot 5, then read the current parent at offset `0xA`. |
| `00613660..00613667` | 8 | Return child slot 6 callback word. |

The notify body returns the child callback word when the parent is null.
Otherwise, it returns the current parent slot 2 callback word.
The child and both table reads use DWORD width. No new null guards apply.
All four declarations now return the complete native EAX word.
Activation preserves the callback upper 24 bits and forces its low BYTE to one.

The raw executable-byte scan found direct calls at `005FB94A` and `005FBA3F` only.
The first caller tests AL. The second caller immediately replaces AL with a receiver flag.
The canonical table cells are `006FA050`, `006FA054`, `006FA044`, and `006FA048`, respectively.
Notify also appears at `006F8E5C` and `006FA8CC`.
Forward also appears at `006F8E60` and `006FA8D0`.
No production MASM source names these providers.

Private evidence is in `.local/menus/view-object-forwarding-readable-v1`.
`static_check.py` checks all 46 native bytes and 21 instructions against the original PE.
It repeats the raw E8/E9 and absolute-pointer scan and checks actual caller instructions.
Actual dispatch, canonical table, and layout-lifetime units compile with `/W4 /WX` in three configurations.
These are Debug, Release, and Debug with `/RTC1`.
The emitted code checks cover callback slots, the late parent read, return words, and table relocations.
The prior dispatch packet supplies the pinned static `__RTC_CheckEsp` preservation evidence.
No original or recovered function ran. No shared project build ran.

The proof covers callback return-word transport, not each callback provider's incidental output contract.
Callback volatile-register inputs, flags, private frames, and fault-stack identity remain outside the proof.
Computed indirect consumers also remain outside the caller scan.


### Child registry initializer

`view_registry_child_initialize.cpp` now implements `00610C30..00610CE8` in C++.
The existing native body has 185 bytes and 63 instructions.
It adds no new function or storage owner.

The body clears receiver DWORDs at offsets `8`, `0`, `12`, and `4`.
It reads public words `x`, `width`, `y`, and `height` between those stores, in that order.
The rectangle setter receives `x`, `y`, `x + width - 1`, and `y + height - 1`.
Both sums wrap as DWORD values.
The body then clears receiver BYTE `0x10` and calls the primary registry getter.

The primary coordinate reads use offsets `8`, `0`, `4`, and `12`, in that order.
The child coordinate reads use offsets `0`, `4`, `8`, and `12`, in that order.
All eight DWORD reads occur before the first comparison can skip a later comparison.
If all four coordinates match, the body sets BYTE `0x10` to one.
It then sets BYTE `0x241D` to one and clears DWORDs `0xC11`, `0x1815`, `0x2419`, and `0x2424`.
The function returns the captured receiver and removes 16 argument bytes.

Private evidence is in `.local/menus/child-registry-initializer-readable-v1`.
The raw executable-byte scan found one direct call at `0061091C` and no absolute pointer words.
The complete retained creator context shows the receiver result captured in EBP and tested before registry insertion.
The actual initializer and creator compile with `/W4 /WX` in Debug and Release.
The emitted caller relocation uses the existing canonical pointer-return declaration.

`static_check.py` checks the full native byte span and both emitted bodies.
Its symbolic trace checks public reads, primary reads, receiver reads, store widths, and call order.
It also checks the four outgoing rectangle expressions as DWORD polynomials.
The four conditional flag gates receive a separate source and listing review.
This linear trace does not model conditional paths or dependency execution.

The existing x87 rectangle setter and lazy registry getter remain dependencies.
Their own behavior is not requalified by this conversion.
Private outgoing scratch, pending argument aliases, incidental registers, flags, and fault-stack identity remain outside the proof.
No original or recovered function ran. No shared project build ran.


### Child registry creator

`view_registry_child_create.cpp` now uses C++ for `006108D0..006109B5`.
The existing body has 230 bytes and 93 instructions.
This conversion adds no recovered function or storage owner.
It closes the creation path into the recovered child initializer at `00610C30`.

The creator first checks the current registry-array pointer.
The first allocation must return a nonzero DWORD status and a nonnull output pointer.
After that allocation, the creator reads public height, width, y, and x words, in that order.
It passes those captured words and the allocation to the child initializer.
A null initializer result returns immediately.

The creator then reloads the registry array and captures its count and capacity.
The resize gate compares those words as signed integers.
Capacity growth and allocation-byte arithmetic wrap as DWORD values.
For a resize, the creator zeros its public height argument and passes that same home to the allocator.
It reads that home again for each copy destination and after the optional old-buffer free.
A zero destination skips only that element store.
The old buffer base is read again for each nonzero copy destination.
The append path reloads the current values pointer and uses the captured original count.
It publishes the incremented count after the optional element store.
A resize-allocation failure returns the captured constructor result without insertion.

Private evidence is in `.local/menus/child-registry-creator-readable-v1`.
The raw executable-byte scan found one direct call at `0061352F` and no absolute pointer words.
That caller stores the complete returned pointer in its pending public home and receiver field `0x17`.
The actual creator and object-constructor caller compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks the complete native bytes, actual objects, emitted code, and canonical caller relocation.
`trace.py` compares ordered native and emitted calls, public reads, writes, and full EAX across 409 cases per configuration.
The cases include status and pointer gates, size wrap, public-home reuse, callback buffer changes, and failure returns.

The trace uses opaque allocator, constructor, and free summaries with normal successful x86 call rules.
It does not qualify backend behavior or every possible input.
The original private allocation-slot residue, pending arguments, frame aliases, flags, faults, and concurrency remain outside the proof.
Computed indirect callers also remain outside the scan.
No original or recovered function ran. No shared project build ran.


### Registry geometry refresh

`view_registry_geometry_refresh.cpp` now uses C++ for `00610B10..00610B84`.
The existing body contains 117 bytes and 50 instructions.
This conversion adds no recovered function or storage owner.

Only the current primary registry traverses the child array.
The body captures the array values pointer and its wrapping end address before recursion.
Each recursive call receives the child pointer read from the current captured-buffer slot.
Later count or values-pointer changes do not replace that captured traversal range.
After recursion, the body reads the current receiver BYTE `0x10`.

When that BYTE is nonzero, the body captures the renderer surface pointer.
It calls surface slot one for height, then reloads the surface table and calls slot zero for width.
Both dimensions receive DWORD subtraction by one before the rectangle setter call.
The setter receives zero left and top coordinates.
The final receiver BYTE `0x241E` clear occurs after that call, or directly when the dimension gate is false.
The existing x87 rectangle setter remains unchanged.

Private evidence is in `.local/menus/registry-geometry-refresh-readable-v1`.
The raw executable-byte scan found calls at `0060EEB4` and recursive site `00610B38`, with no absolute pointer words.
The external caller overwrites complete EAX with one at `0060EEBC`.
The recursive continuation does not consume child EAX residue.
It either enters another recursion that overwrites EAX, calls the surface getter, or returns that incidental residue toward the external overwrite.
The existing void declaration stays unchanged.

The actual provider and mode-selection caller compile in Debug and Release.
The provider uses `/W4 /WX` without warning suppression.
The unchanged caller also uses `/wd4100` for its existing assembly-only parameters.
`static_check.py` checks the full native span, actual objects, canonical caller binding, and residue contexts.
The ordered static CFG traces match 864 cases per configuration.
Cases include callback changes to child slots, array state, primary identity, flags, and the renderer surface table.
They also cover wrapping dimension arguments and a setter that changes the final dirty BYTE.

The trace uses opaque recursive, renderer, and setter summaries with normal successful x86 call rules.
It does not qualify dependency backends or every possible input.
Private frames, pending rectangle aliases, registers, flags, faults, concurrency, and computed indirect callers remain outside the proof.
No original or recovered function ran. No shared project build ran.


### Registry disposal

`view_registry_dispose.cpp` now uses C++ for `00610CF0..00610D9B`.
The complete existing body contains 172 bytes and 60 instructions.
This conversion adds no recovered function or storage owner.

Only the current primary registry enters array disposal.
Each pass captures the current array count and values buffer.
It compacts the buffer before reading the child from that buffer's first slot.
It publishes the decremented count before that child read.
A nonnull child receives recursive disposal and a free call.
Only after those calls does the body reload the global array pointer.
The loop continuation uses the current signed array count.

After traversal, the body captures the values buffer from the cached array.
When that buffer is nonnull, it frees the buffer and clears cached values, count, and capacity fields.
It then frees the cached array and clears the global array pointer.
The cached array remains the store target even if a free callback changes the global pointer.

Private evidence is in `.local/menus/registry-disposal-readable-v1`.
The raw executable-byte scan found three calls and no absolute pointer words.
All three continuations push a captured receiver and call `_memFree` without an explicit EAX read.
However, the real `_memFree` calls a mutable predicate before its first complete EAX overwrite.
The proof does not classify that point as an unconditional EAX kill.

`predicate_audit.py` resolves the three original RTS predicate slots and their literal writers.
The default foreground predicate sets AL to one; the default background and server predicates clear AL.
Those callbacks do not depend on incoming EAX bits.
The selected default direct-free body overwrites EAX from its stack argument at `1000C200`.

The game installs thread predicates `005F8850`, `005F8870`, and `005F8890` through the three replacement APIs.
Those providers have no incoming-EAX value dependence under the ordinary no-argument `GetCurrentThreadId` contract.
Task shutdown restores saved predicates; other replacement callbacks remain a dynamic boundary.
The existing void declaration stays unchanged within this explicit scope.

The actual provider and both direct caller units compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks the full native bytes, actual objects, fresh emitted code, caller bindings, and predicate audit.
The ordered static CFG traces match 336 cases per configuration.
Cases cover null and negative-count gates, child patterns, array replacement after child frees, and metadata changes during buffer frees.
The trace uses opaque recursive and free summaries with normal successful x86 call rules.

Saved or externally installed predicates that use extra raw register inputs remain outside the proof.
So do private frames, pending aliases, backend heap behavior, faults, flags, concurrency, and computed indirect callers.
No original or recovered function ran. No shared project build ran.


### Child registry removal

`view_registry_child_remove.cpp` now uses C++ for `006109C0..00610A32`.
The complete existing body contains 115 bytes and 52 instructions, including its branch block after the return instruction.
This conversion adds no recovered function or storage owner.

The global array gate precedes the read of the actual public child argument.
The search captures a signed count and, for positive counts, the values buffer.
A match uses that captured buffer and index.
A search miss reloads the values buffer and retains the native end position.
It does not add an early missing-child return.

The body then reloads the count and, when nonzero, the values buffer.
Forward compaction uses a captured wrapping end and publishes the decremented count afterward.
The captured child receives registry disposal and a free call.
Later callback changes to the public argument do not replace that captured child.
The existing void declaration stays unchanged.

Private evidence is in `.local/menus/child-registry-removal-readable-v1`.
The raw executable-byte scan found one direct call at `006135FF` and no absolute pointer words.
That continuation adjusts the stack, clears receiver field `0x17`, and returns without an EAX read.
The accepted outer disposal-caller closure and default/known `_memFree` predicate boundary are read-only hash references.
No old packet checker was rerun.
Their dynamic raw-register callback limits also apply here.

The actual removal and object-disposal caller compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks the complete native span, actual objects, fresh emitted code, and canonical caller binding.
The ordered static CFG traces match 320 cases per configuration.
These include 292 normal-return cases and 28 abstract finite-map boundary cases.
The cases cover first matches, duplicates, missing children, signed counts, argument capture, compaction, and call order.

The boundary cases compare the first unmapped read or write in a finite static memory map.
They do not establish an operating-system fault address or exception context.

The proof uses opaque disposal, free, and address-helper summaries with normal successful x86 call rules.
Private frames, pending aliases, arbitrary replacement predicates, backend heap behavior, flags, faults, concurrency, and computed indirect callers remain unqualified.
No original or recovered function ran. No shared project build ran.


### Primary registry cleanup

`view_registry_primary_cleanup.cpp` now uses C++ for `00610A40..00610A66`.
The complete existing body contains 39 bytes and 12 instructions.
This conversion adds no recovered function or storage owner.
It closes the primary teardown path into the converted registry disposer.

The body reads and captures the primary pointer once.
A null pointer returns without calls or stores.
Otherwise, the captured pointer receives disposal and a free call, in that order.
The final store clears the global primary pointer after both calls.
Callback replacement of the global pointer does not replace the captured free argument or prevent that clear.

Private evidence is in `.local/menus/primary-registry-cleanup-readable-v1`.
The raw executable-byte scan found fallback call `0061196B` and forwarding jump `00611980`.
The fallback clears AL before returning. Its upper EAX residue remains unqualified.
The forwarder is called at `0060E7DB`; the window continuation does not expressly read its EAX result before later void teardown calls.
No absolute pointer words were found for these entries.
The existing void declaration stays unchanged within the ordinary call scope.

The actual cleanup and forwarder unit compile with `/W4 /WX` in Debug and Release.
`static_check.py` checks native bytes, actual objects, fresh emitted code, and canonical bindings.
The ordered static CFG traces match 54 cases per configuration, including callback changes to the primary pointer.
The accepted default/known `_memFree` predicate proof is a read-only hash reference; its checker was not rerun.

Later arbitrary callback register inputs, upper return residue, private frames, pending aliases, faults, flags, concurrency, and computed indirect consumers remain unqualified.
No original or recovered function ran. No shared project build or link ran.

### Registry identity binding

`view_registry_bind.cpp` now expresses the complete `00610DA0..00610E12` body in C++.
The native body contains 115 bytes and 45 instructions.
This converts one existing provider and adds no function or storage owner.
A later conversion below covers the sibling binder at `00610E20`.

The first public argument is captured before insertion.
The second public argument is read only after insertion succeeds.
The first callback uses the captured object's table and slot `0x08`, with no public callback arguments.
The linked identity at offset `0x43` is read after that callback.
Its slot `0x5C` query uses AL, including noncanonical true byte values.
The signed identity count is captured after the query.
The scan uses that captured count; an append then reloads the live count before incrementing it.
This preserves the case where the append itself overwrites the count cell.

The genuine insertion dependency at `00610E50` returns AL zero or one.
The binder retains that AL result across callbacks and keeps `RET 8`.
Its canonical Boolean declaration stays unchanged; upper EAX residue is outside this conversion's claim.
The sole raw direct transfer to the binder is the forwarding jump at `00613783`.
That forwarding entry has three direct callers; two discard the result and one passes AL through the cached wrapper.
The cached wrapper has seven raw direct callers and retains its declared byte result.
Nine native continuation checks found no explicit upper-EAX use before an overwrite or an ordinary ABI boundary.
The real cached activation caller tests AL at `005FB8F6`.
No absolute pointer words were found for these three entries.

Private evidence is in `.local/menus/registry-identity-bind-readable-v1`.
Twelve final private objects cover actual source, assembly baseline, insertion dependency, and three caller units in Debug and Release.
Twenty compiler invocations include the earlier eight-object pass before the caller scope expanded.
The sibling's 39 bytes and relocations stay unchanged.
The baseline binder and actual insertion dependency match all 115 and 249 native bytes after relocation.
New ordered static traces pass 578 cases per configuration.
Cases cover callback changes to public arguments, late identity replacement, signed counts, duplicate scans, and the count-cell overlap.

Callback backends, private frames, pending argument aliases, upper EAX, incidental registers, flags, faults, concurrency, and computed indirect consumers remain unqualified.
No original or recovered function ran. No shared build, link, or upload ran.

### Registry resource binding

`view_registry_bind.cpp` now expresses the complete sibling body `00610E20..00610E46` in C++.
The native body contains 39 bytes and 17 instructions.
This converts one existing provider and adds no function or storage owner.
The whole unit now contains C++ bodies.

The first public argument is captured before insertion.
The second public argument is read only after insertion succeeds.
The object table pointer is captured before the DWORD store at offset `0x43`.
The slot `0x08` function pointer is read after that store, then called without public callback arguments.
This order remains valid when the stored field overlaps the function-pointer cell.
The binder keeps the insertion result in AL across the callback and retains `RET 8`.
The genuine insertion dependency returns AL zero or one.
The canonical Boolean declaration remains unchanged; upper EAX residue is unqualified.

The raw executable-byte scan found the sole direct call at `00613728` in the attach provider.
That provider forwards AL and has one raw direct caller at `0060F94A`.
Its native continuation tests AL at `0060F94F`.
Both continuation paths reach a full EAX overwrite or an ordinary call boundary without reading inherited upper EAX.
No absolute pointer words were found for the binder or attach entry.

Private evidence is in `.local/menus/registry-resource-bind-readable-v1`.
Ten final private objects cover actual source, assembly baseline, insertion dependency, attach provider, and outer caller in Debug and Release.
Fifteen compiler invocations include four earlier successful compilations and one existing unused-parameter warning failure.
The final outer-caller compilation suppresses that warning only in its private command.
The existing identity binder keeps identical bytes and relocation bindings.
The baseline binder, insertion dependency, and attach provider match all 39, 249, and 35 native bytes after relocation.
The new ordered static checker passes 96 cases per configuration.
Cases include callback changes to public homes, arbitrary callback result words, and field/function-pointer overlap.

Callback backends, private frames, pending argument aliases, upper EAX, incidental registers, flags, faults, concurrency, and computed indirect consumers remain unqualified.
No original or recovered function ran. No shared build, link, or upload ran.

### Registry resource insertion

`view_registry_insert.cpp` now expresses the complete `00610E50..00610F48` body in C++.
The native body contains 249 bytes and 91 instructions.
This converts one existing provider and adds no function or storage owner.
Earlier binder packets retain their assembly dependency snapshots.

The public resource home is captured before the signed primary count.
The duplicate scan uses those captured values and returns true when it finds the resource.
Only a count of exactly 768 rejects a missing resource.

The ordering pass captures each existing resource's full signed order before querying the candidate.
Later pairs reload the public candidate home before reading the next existing entry.
A positive-count ordering pass reloads that home again when it ends.
An empty or negative-count pass keeps the first captured resource.

The reverse shift uses the captured count and position.
Each shift reads one DWORD before writing it to the next cell.
The insertion store precedes the live primary-count read and increment.

Slot `0x44` is queried first.
Slot `0x48` is queried only when the first AL result is zero.
Both queries treat any nonzero byte as true.
The secondary append reads its count after those callbacks, stores the entry, then reloads the count before incrementing it.

The final slot `0x5C` call receives the registry as one public argument.
Only after that callback does the provider clear the resource DWORD at `0x43`.
The declared Boolean result is AL zero or one, with `RET 4`.

The raw executable-byte scan found two direct calls, at `00610DAA` and `00610E27`, and no absolute pointer words.
Both native continuations immediately capture AL in BL.
The actual C++ binders retain identical bytes and relocation bindings.

Three representative native and compiled resource tables bind the genuine order getter, two byte predicates, and registry setter.
The order getter and two predicates retain their complete native four-, three-, and three-byte bodies.
The existing C++ registry setter retains its ordinary argument, DWORD-store, and `RET 4` contract.
No new recovery credit applies to those dependencies or tables.

Private evidence is in `.local/menus/registry-resource-insert-readable-v1`.
Twelve private C++ compilations cover actual source, assembly baseline, both binders, representative tables, and known callback units in Debug and Release.
The complete baseline matches all 249 native bytes.
New ordered traces pass 1,923 cases per configuration.
Cases cover signed order boundaries, callback changes to public homes and live counts, full-capacity duplicates, and secondary-array count overlaps.

Abstract callbacks test the caller's epochs.
They do not replace genuine providers.

Private frames, pending argument aliases, upper EAX, incidental registers, flags, faults, asynchronous state, concurrency, and computed indirect consumers remain unqualified.
No original or recovered function ran. No shared build, link, upload, or commit ran.

### Registry attachment

`view_registry_attach.cpp` now expresses the complete `00613710..00613732` body in C++.
The native body contains 35 bytes and 16 instructions.
This converts one existing provider and adds no function or storage owner.
The attachment, both binders, and insertion now use C++ in their existing units.

The first registry lookup precedes any resource read.
An empty result returns AL zero.
The resource identity DWORD at offset four is captured next.
The second lookup follows that capture.
The binder receives the second manager pointer, captured identity, and original resource pointer.
The provider retains the binder's declared Boolean result.

Native code prepares the pending bind arguments before the second lookup.
The C++ prepares them after that lookup.
The genuine no-argument getter does not read caller argument words.
The binder uses its ordinary two-word stack packet and `RET 8` contract.
Private packet lifetime, alignment, and stack addresses remain unqualified.

The raw executable-byte scan found one direct call, at `0060F94A`, and no absolute pointer words.
Its native continuation tests AL at `0060F94F`.
The actual binders, insertion, and outer caller retain identical bytes and relocation bindings.
The native baseline matches all 35 bytes after relocation.
The complete genuine 61-byte getter remains available for static packet review.
No new recovery credit applies to those dependencies or the getter's existing data owners.

Private evidence is in `.local/menus/registry-attachment-readable-v1`.
Twelve private C++ compilations cover actual source, baseline, outer caller, both binders, insertion, and getter units in Debug and Release.
Only the unchanged outer caller suppresses its existing unused-parameter warning in the private command.
New ordered traces pass 108 cases per configuration.
They cover null gates, high-bit pointer words, different lookup results, identity changes between lookups, and both binder outcomes.
Opaque summaries test the caller's epochs and do not replace genuine providers.

Private frames, pending packets, upper EAX, incidental registers, faults, asynchronous state, concurrency, and unknown dynamic consumer inputs remain unqualified.
No original or recovered function ran. No shared build, link, upload, or commit ran.

### Registry invalidation chain

Three complete existing assembly bodies now use C++ in `view_resource_invalidate.cpp`.
They cover `006150B0..006150C9`, `00611940..00611947`, and `00611930..0061193C`.
The native bodies contain 47 bytes and 16 instructions in total.
The one-byte no-op sibling retains identical bytes and bindings.
This conversion adds no function or storage owner.

Resource invalidation first reads the raw visibility BYTE at offset `0x18`.
Only a nonzero byte permits the packed registry pointer read at `0x3F`.
Either failed gate returns the complete original resource pointer.
Otherwise, it forwards that captured registry and the resource rectangle address at offset eight.
The rectangle wrapper ignores both values and calls the primary invalidator.

Primary invalidation calls the genuine manager getter once.
It clears one BYTE at offset `0x241E` through the returned pointer and returns that complete pointer.
The rectangle wrapper forwards the pointer and retains `RET 4`.
The resource wrapper forwards it after successful invalidation.
No null-manager guard replaces the native store.

The original overlay restore path `006104D0` returns primary invalidation's full EAX value.
The canonical declarations now expose full pointer results across the chain.
The existing overlay restore unit now uses that declared result directly.
Its previous inline assembly result carrier is removed.
This change preserves the real scalar consumer instead of treating EAX as unused.

The raw executable-byte scan records three resource call sites, five rectangle call sites, and nine primary call or jump sites.
Each site has a native instruction listing in the packet.
Nineteen native table pointer cells refer to resource invalidation.
Nine existing symbolic table bindings compile against the corrected declaration.
The remaining native cells receive no new data owner.
No MASM source refers directly to these three symbols.

Private evidence is in `.local/menus/registry-invalidation-readable-v1`.
Thirty-eight private C++ compilations cover actual providers, baselines, existing caller units, table units, and the genuine getter in Debug and Release.
All three baselines match their complete native bytes after relocation.
Actual overlay restore instructions preserve full EAX after the final primary call or tail jump.

New ordered static traces pass 96 cases per body and configuration.
They compare raw-width reads, callback packets, public memory, complete EAX, and stack cleanup.
Cases include noncanonical visibility bytes, high pointer words, wrapping addresses, and callback changes to resource fields.
Opaque callee summaries test the caller boundaries and do not replace backend proof.

Private frames, getter scratch initialization, pending argument aliases, incidental ECX, EDX, flags, faults, concurrency, and arbitrary dynamic callback register inputs remain unqualified.
The getter's allocation backend receives no new recovery credit.
No original or recovered function ran.
No shared build, link, upload, or commit ran.

### Resource hit test

The complete existing resource hit test now uses C++ in `view_table_primitives.cpp`.
Its native span is `005FC8B0..005FC8E6`, with 55 bytes and 23 instructions.
This conversion adds no function or storage owner.
All sibling bodies retain identical bytes and relocation bindings in each configuration.

The method first reads the raw visibility BYTE at offset `0x18`.
A zero byte returns complete EAX zero without reading either coordinate home.
It then reads the original x home before the signed left boundary at offset eight.
Only a passing left boundary permits the original y home and signed top boundary read.
The right and bottom boundaries follow at `0x10` and `0x14`.
All four signed comparisons include the boundary, and the full result is DWORD zero or one.

The canonical declaration retains two coordinate words and `RET 8`.
The genuine registry hit caller `006118C0` invokes table slot 22, offset `0x58`, with those coordinates and tests AL.
Its actual C++ source compiles in both configurations.
The original executable scan found no direct near call or jump and 21 native pointer cells.
Eleven existing symbolic table bindings compile against the same declaration.
The other native pointer cells receive no new owner.

Private evidence is in `.local/menus/resource-hit-readable-v1`.
Twenty-two final private C++ objects cover the actual provider, baseline, existing table units, and genuine hit caller.
One earlier Debug caller attempt failed on its existing unused x parameter, which inline assembly reads.
Only that private caller command suppresses warning `C4100`.
The 55-byte baseline matches native bytes exactly.

New ordered static traces pass 1,200 cases per configuration.
They compare public read order, complete EAX, and stack cleanup.
Cases include signed extremes, reversed rectangles, inclusive boundaries, raw visibility bytes, wrapping addresses, and overlapping public coordinates.
Private frames, pending argument aliases, incidental registers, flags, faults, asynchronous state, concurrency, and arbitrary dynamic consumers remain unqualified.
No original or recovered function ran.
No shared build, link, upload, or commit ran.

### BFF vertical text metrics

Two complete existing vertical text metric bodies now use C++ in `bff_vertical.cpp`.
Their native spans are `005FA810..005FA86E` and `005FA8C0..005FA91E`.
Each body contains 95 bytes and 38 instructions, for 190 bytes and 76 instructions in total.
This conversion adds no function or storage owner.
No floating-point arithmetic is used by these methods.

Each method reads the original text argument home first.
Null or initially empty text returns the full default DWORD at font offset `0x0C` or `0x10`.
Nonempty text receives a second WORD read before traversal.
The signed maximum starts at negative 32768 and compares each glyph metric's low WORD.
The final result sign-extends the maximum WORD into complete EAX.
Both methods retain `RET 4`.

The genuine glyph copy receives the full native character DWORD.
Its first upper half comes from the captured text pointer.
Each later upper half comes from the previous glyph metric DWORD.
The next character WORD supplies the lower half.
The two methods read metric DWORDs at packed glyph offsets `0x0C` and `0x0E`.
This preserves the native carried bits without narrowing the call argument.

Each next text WORD is read after the glyph call and metric comparison.
The loop keeps the captured cursor even if a callee changes the original text argument home.
The two real byte-text wrappers retain identical bytes and relocation bindings in both configurations.
Native direct calls occur at `005FA89D` and `005FA94D`, with complete EAX forwarded through their return paths.
The original executable scan found no other near transfer or absolute pointer word for either method.

Private evidence is in `.local/menus/bff-vertical-readable-v1`.
Six private C++ compilations cover actual source, baseline, and the genuine current glyph provider in Debug and Release.
Both 95-byte baselines match native bytes after relocation.
New ordered static traces pass 288 cases per body and configuration.
Cases include null and empty text, signed metric extremes, changing glyph words, high character bits, and public text changes during glyph calls.
The glyph copy remains opaque and receives no new backend recovery credit.

Private frames, glyph buffer identity, pending argument aliases, incidental registers, flags, faults, asynchronous state, concurrency, and computed consumers remain unqualified.
No original or recovered function ran.
No shared build, link, upload, or commit ran.

### Column hit traversal and iterators

Three complete existing assembly bodies now use C++ in their existing column units.
Column hit testing covers `00608610..006086DC`, with 205 bytes.
Iterator begin covers `006094D0..006094FD`, with 46 bytes.
Iterator end covers `00609500..0060950B`, with 12 bytes.
The group contains 263 native bytes and 109 instructions.
It adds no function, storage owner, header change, or build rule.

Begin reads the root and follows left links before reading its actual output argument home.
It stores the leftmost node, or the tree sentinel, and returns the complete output-cell address.
End reads its actual output home first, stores the sentinel address, and returns that captured output-cell address.
Both iterator bodies retain `RET 4`.

Hit testing calls those real iterators and dereferences their returned cells in order.
It captures the end sentinel before traversal and reads each node's packed payload pointer at `0x14`.
The mode at payload offset eight selects the native bounds calculation.
Mode zero reads displacement, origin, and width in that order.
Mode one reads origin, displacement, and width.
Mode two reads width, displacement, and origin, using a signed half-width truncated toward zero.

The integer bounds retain DWORD wrapping and signed inclusive comparisons.
Other mode words retain native bounds zero through zero.
Each iteration reads the original x argument home only after calculating its bounds.
A match returns the full zero-based index.
A miss calls the genuine successor before incrementing the DWORD index and comparing the captured sentinel.
Exhaustion returns `0xFFFFFFFF`, and the method retains `RET 4`.

The original executable scan records two hit-test calls, two begin calls, and five end calls.
It finds no absolute pointer words for these methods.
All existing named source consumers compile against the unchanged declarations.
Additional native caller contexts are retained without creating missing source counterparts.
The five other bodies in the changed units retain identical bytes and relocation bindings in each configuration.

Private evidence is in `.local/menus/column-hit-readable-v1`.
Fourteen private C++ compilations cover actual providers, baselines, existing named caller units, and the genuine successor source.
All three complete baselines match native bytes after relocation.
The static checker composes the actual begin and end instruction graphs with hit testing.
It passes 2,101 hit cases and twelve cases per iterator in each configuration.
Every native instruction and every current body instruction is reached, excluding compiler alignment breakpoints.

Cases include all mode branches, signed extremes, wrapped bounds, empty trees, left-link chains, public output overlap, and late argument-home changes.
Abstract successor mutations test caller read boundaries and do not qualify the helper backend.
Private iterator cells, pending argument identity, incidental registers, flags, faults, asynchronous state, concurrency, and computed consumers remain unqualified.
No original or recovered function ran.
No shared build, link, upload, or commit ran.

### Column selection query

`query_column_hit_selection_00608580` recovers the missing complete body at `00608580..006085EC`, which contains 109 native bytes. The existing column unit owns its source. This adds one genuine source body and no storage owner.

The query reads the original Y argument before the real row division call. It then reads the first row and adds the captured quotient with DWORD wrap. It reads the original X argument before the real column query. Both calls occur before selection mode checks. Mode one compares the row, while mode two compares the row and full column.

The return word retains the column result's upper 24 bits. Its low byte becomes zero on failure or one on success. Success captures both output pointers before either DWORD store. It stores the complete row before the complete column. Both output stores can overlap public argument homes or object fields. The function removes 16 argument bytes.

The unchanged row primitive retains its native signed division and its original error path. No new divisor guard or exception handler changes that dependency. Five existing sibling bodies retain identical code and relocation bindings in both configurations.

A raw native scan finds one direct caller at `00608AB8` and no absolute pointer words. That caller tests AL at `00608ABD`. A private object contains its complete 262 native bytes and binds the canonical query declaration. This object supports static ABI review only. The caller still has no recovered production source body.

Six private C++ compilations cover the actual unit, native baseline, and original caller in Debug and Release. Ordered instruction traces pass 1,920 cases per configuration. They check full return words, late field reads, output pointer captures, overlapping stores, and argument cleanup. Abstract callee mutations test query read order. They do not replace genuine helper behavior.

Evidence is in `.local/menus/column-hit-selection-readable-v1`. The proof covers normal x86 ABI values and mapped public storage disjoint from private frames. Genuine row division and column traversal remain opaque dependencies. Private frame identity, pending packets, incidental registers and flags, fault context, asynchronous changes, concurrency, and external consumers remain unqualified.

### Control column selection query

`column_control_selection_00608B70` now uses readable C++ for its complete native span `00608B70..00608B9B`, which contains 44 bytes. It remains in the existing selection unit. This change adds no function or storage owner.

The query first calls the genuine selection-mode getter. A zero mode returns the complete zero result without reading output arguments. Otherwise, it reads the row-output pointer before the selected-row field. It then stores that row through the captured pointer. Only afterward does it reload the column-output pointer from its original argument home.

A null column-output pointer returns zero. A nonnull pointer causes a fresh selected-column read and one DWORD store. The complete return word is that captured column-output pointer. The function removes eight argument bytes. Row output can overlap the column-pointer home or selected fields, so these read epochs remain distinct.

The genuine getter replaces incoming EAX before use and has no callback. Its native prefix loads ECX from the child slot before clearing EAX. Its current C++ body remains unchanged. Four sibling bodies retain identical bytes and relocation bindings in both configurations.

The raw native scan finds no direct near calls and one pointer word at `006F9A24`. This existing native table cell points to the query. Its complete table owner and dynamic callers remain outside this packet. No source caller, table owner, or storage definition is invented.

Four private C++ compilations cover the actual unit and native baseline in Debug and Release. All four compile attempts pass and produce the final four object snapshots. Ordered traces pass 192 cases per configuration and reach every functional emitted instruction. Cases cover full mode words, null outputs, overlapping output homes, selected-field overlap, and full EAX returns.

Evidence is in `.local/menus/control-column-selection-readable-v1`. The proof covers normal x86 ABI values and mapped public storage disjoint from private frames. Abstract getter mutations test capture order without adding helper behavior credit. Private frame identity, incidental registers and flags, invalid-pointer faults, asynchronous changes, concurrency, and unclosed dynamic consumers remain unqualified. No final image placement or linkage is qualified.

### Column counts and scroll range

Three complete methods now use readable C++ in the existing row-selection unit. Row count covers `00607AC0..00607AFC`, which contains 61 bytes. Its control wrapper covers `006090A0..006090B3`, which contains twenty bytes. Scroll range covers `00608940..0060896E`, which contains 47 bytes. The group covers 128 native bytes without adding a function or storage owner.

Row count captures the root pointer before choosing the genuine minimum or end provider. A nonnull root goes through the real minimum call. An empty root goes through the real end call and reads the resulting iterator cell. A sentinel result returns the complete zero word. Otherwise, the method reads the payload pointer and returns its complete row-count DWORD.

The wrapper reads the child slot and its current child pointer. A null child returns full zero. A nonnull child goes through the row-count provider and returns its complete result. The native tail transfer and C++ call share that defined ordinary ABI result.

Scroll range captures visible rows before the genuine row-count call. Subtraction wraps as a DWORD before its signed positive test. Nonpositive differences become zero. Only afterward does the method read its original output-pointer home. It stores a zero minimum before the captured maximum and returns the complete captured output pointer. The function removes four argument bytes.

The raw native scan finds nine row-count sites and 114 wrapper sites. Their decoded immediate continuations show no inherited ECX consumer before the first branch, call, return, complete replacement, or context boundary. Native row count restores its saved receiver into ECX. The proof does not promote that private register behavior into complete later caller closure. Scroll range has no direct calls and one native pointer cell at `006F9A0C`. Complete table ownership and dynamic callers remain unqualified.

Fourteen final private C++ snapshots cover current and baseline units, genuine minimum and end providers, and all three named external caller units. Sixteen compiler attempts all pass. Two earlier current-unit snapshots remain archived after the scope expands from range alone to the connected group. Their original source and object hashes remain bound. Eight sibling bodies retain identical bytes and relocation bindings per configuration.

Ordered range traces pass 108 cases per configuration. Separate count and wrapper traces pass twenty and ten cases per configuration. Every native and functional emitted instruction in those graphs is reached. Abstract minimum results test the sentinel gate without claiming a valid-tree backend case. Native baselines match all three complete spans.

Evidence is in `.local/menus/column-scroll-range-readable-v1`. The proof covers normal x86 ABI values and mapped public storage disjoint from private frames. Genuine minimum and end providers remain opaque dependencies with private outputs. Private frame identity, pending packet aliases, incidental registers and flags, invalid-pointer faults, asynchronous changes, concurrency, and later transitive consumers remain unqualified. No final image placement or linkage is qualified.

### Column scroll notification

`notify_column_row_scroll_00608CA0` now uses readable C++ for its complete native span `00608CA0..00608CE0`, which contains 65 bytes. It stays in the existing row-selection unit. This change adds no function, declaration, or storage owner.

The method first reads field `0xA`. A zero word returns full zero without callbacks. Otherwise, it captures the current table and calls the range provider in slot `0x84`. The callback receives a private two-DWORD output area. The method uses the complete returned pointer rather than assuming that it names the supplied area.

The returned upper range word is read before the lower word. Those captured values go to the genuine range-notification provider. The method then reloads the control table and calls its current slot `0x80`. The complete returned row word goes to the genuine selection notifier. The notifier's complete EAX result becomes this method's result. The method uses a plain return.

Native cells `006F9A0C` and `006F9A08` bind the existing range and first-row methods. Both concrete providers replace incoming EAX before use. The current source retains their defined ordinary callback ABI. Arbitrarily installed callback tables receive no incidental-register input qualification. The existing table is inventoried without defining a new owner.

The raw native scan finds six direct call or tail-transfer sites and no absolute pointer words. Their bounded immediate continuations show no inherited ECX consumer. All named external caller units compile with the canonical declaration. Complete later or transitive register closure remains unqualified.

Ten private C++ compile attempts all pass and produce ten final object snapshots. They cover actual and baseline units, both external caller units, and genuine named notification providers in Debug and Release. Ten sibling bodies retain identical code and relocation bindings per configuration. Ordered traces pass 96 cases per configuration and reach every native and functional emitted instruction.

Cases cover the zero gate, supplied or alternative returned buffers, full row words, and full notification results. Abstract callback mutations replace the table before the later slot lookup. They also clear the original gate after its first test. These probes verify callback epochs without adding backend behavior credit.

Evidence is in `.local/menus/column-scroll-notify-readable-v1`. The proof covers normal x86 ABI values and mapped public storage disjoint from private frames. Private scratch identity, pending packets, incidental registers and flags, callback faults or unwind context, asynchronous changes, concurrency, and unclosed dynamic consumers remain unqualified. No final image placement or linkage is qualified.

### Column row projection

`column_row_at_y_006085F0` now uses readable C++ for its complete native span `006085F0..00608605`, which contains 22 bytes. It remains in the existing hover unit. This change adds no function, declaration, or storage owner.

The method reads its original Y argument before the origin DWORD. It subtracts the origin and three with DWORD wrapping arithmetic. The divisor DWORD is read afterward. Signed division truncates toward zero and returns the complete quotient word. The function removes four argument bytes.

Both compiled configurations retain CDQ and IDIV without an added division guard. Static traces check 894 completed returns per configuration. Another 130 cases compare emitted hardware divide-error projections for zero divisors or signed quotient overflow. Those projections do not qualify C++ abstract-language behavior or physical exception context. Every native and functional emitted instruction is reached.

A raw native scan finds two direct callers and no absolute pointer words. Both genuine source callers compile within the current unit. Hover immediately replaces EDX and ECX after the call. The hit query replaces ECX and does not consume the remainder as a value before its next ordinary column-query boundary. That existing C++ provider has an unused second-register argument. Complete dynamic or transitive incidental-register closure remains unqualified.

Four private C++ compile attempts all pass and produce four final object snapshots in Debug and Release. Five sibling bodies retain identical code and relocation bindings. The proof compares full quotient words, read order, argument cleanup, wrapping numerators, signed divisors, and overlapping argument/origin storage.

Evidence is in `.local/menus/column-row-projection-readable-v1`. Returned cases use normal x86 ABI values and valid mapped accessed fields disjoint from private frames. Private frame identity, incidental registers and flags, invalid-pointer faults, asynchronous changes, concurrency, and unclosed dynamic consumers remain unqualified.
### Column first-row setter

`set_column_first_row_00607920` now uses readable C++ in the existing row-selection unit. Its complete native span is `00607920..00607973`, which contains 84 bytes. The existing declaration retains the full unsigned return word and `RET4` cleanup.

The setter captures visible rows before the first row-count call. It then reads the requested row from the original argument home. A signed comparison can select a second count call with a fresh visible-row capture. The resulting row is clamped to zero when negative. The current first-row field is read after those calls.

An unchanged row returns the selected word with AL cleared. A changed row captures the table before writing the first row and clearing the scroll offset. It reads slot eight after those stores. The callback result retains its upper 24 bits and receives AL equal to one. The proof does not replace this result with a C++ Boolean.

The native child table at `006F9920` selects `006150B0` through slot eight. Two original table-publication contexts are retained. That invalidation provider starts with `MOV EAX,ECX`, which overwrites the incoming row value. Its actual source compiles in both configurations. Arbitrary replacement callbacks remain ordinary ABI boundaries.

Two native tails enter the setter at `0060790D` and `006088E8`. The second belongs to the unchanged 13-byte control wrapper. That wrapper retains its original-home forwarding and compiles with the converted provider. Its original table consumer is `006F99FC`. The other tail has no production-owner or compilation credit. The raw scan finds no absolute pointer words for the setter.

Eight private compilations produce eight final objects. These cover the actual unit, original baseline, connected selection unit, and genuine invalidation provider in Debug and Release. Recursive local headers were hashed before and after compilation. The hashes remain unchanged. Both baselines match all 84 native bytes. Ten sibling bodies retain identical code and relocations.

The current row-count body matches its previously accepted object in each configuration. The new root trace treats its effects as opaque. Static comparison covers 2,520 complete cases per configuration and reaches every native and emitted instruction. It compares ordered public events, final memory, and the full result with a separate scalar oracle. Abstract mutations exercise late home, visible-row, table, and first-row reads. They also exercise callback results with nonzero upper bits.

Evidence is in `.local/menus/column-first-row-readable-v1/receipt.json`. The proof uses normal x86 ABI calls and valid mapped public state disjoint from private frames. Private frames, pending packets, incidental registers, flags, faults, unwind context, asynchronous changes, and dynamic caller closure remain unqualified. No new provider owner or table owner is claimed. No target code was executed or linked.
### Ensure a visible column row

`ensure_column_row_visible_00608520` now uses readable C++ in the existing selection unit. Its complete native span is `00608520..0060857B`, which contains 92 bytes. The existing declaration retains the full unsigned result and `RET4` cleanup.

The function first captures the requested row from the original argument home. It then reads the first-row field. The visible-range test uses a signed comparison after wrapping the range-end addition. An already visible row returns the complete captured first-row word.

The update path captures visible rows before calling the genuine row-count provider. It clears the scroll offset after that call. The signed wrapped expression selects one of two first-row stores. One branch reads the table after that store. The other branch reads the table before that store. Both branches read slot eight afterward and return the complete callback word.

The known child table at `006F9920` selects invalidation provider `006150B0`. Its first instruction overwrites incoming EAX. Actual invalidation source compiles in both configurations. The row-count unit matches the previously accepted function bodies and relocations. New root traces treat row-count effects as opaque. Arbitrary replacement callbacks retain only their ordinary ABI contract.

The raw scan finds one direct call at `00608C3B` and no absolute entry words. That call belongs to the actual 190-byte control-selection setter. Its complete body matches the native image after canonical relocation. All four sibling bodies retain identical code and relocations.

Eight private compilations produce eight final objects across Debug and Release. These cover the actual provider unit, original baseline, genuine count unit, and invalidation provider. Recursive local headers were hashed before and after compilation. Their hashes remain unchanged. Both baselines match all 92 native bytes.

Static comparison covers 5,880 complete cases per configuration and reaches every native and emitted instruction. A separate scalar oracle checks ordered public events, final memory, and the full return word. Cases include signed extremes, wrapped arithmetic, callback mutations, and nonzero upper result bits. The requested row remains captured across callback mutations of its original home. The proof retains each branch's distinct table-read order.

Evidence is in `.local/menus/column-ensure-row-readable-v1/receipt.json`. The proof uses normal x86 ABI calls and valid mapped public state disjoint from private frames. Private frames, pending packets, incidental registers, flags, faults, unwind context, asynchronous changes, and dynamic caller closure remain unqualified. No new provider owner or table owner is claimed. No target code was executed or linked.
### Clear column hover state

`clear_column_hover_00608a10` now uses readable C++ in the existing hover unit. Its complete native span is `00608A10..00608A5A`, which contains 75 bytes. The existing declaration retains the complete unsigned result and plain return.

The enabled-state query runs before any hover-field read. A disabled state returns the query's zero result. Two unchanged hover fields return the complete word `FFFFFFFF`. Otherwise, the function captures its child slot and control table before clearing both control fields.

The child pointer is read after those control stores. Both child fields are then cleared in order. The callback address is read from the captured table after those stores. Its EDX input is the captured control-table pointer. The source uses an explicit fastcall argument to preserve that carrier. The complete callback result becomes the function result.

The known control table at `006F9988` selects callback `00609E70` through slot `70`. Two original table-publication contexts are retained. The genuine callback loads its parent receiver and parent table before forwarding slot eight. The static graph retains exact parent ECX, control-table EDX, and parent-table EAX values.

The callback's existing declaration remains void. Both current compiled callback bodies are native-exact eight-byte tails that forward the complete EAX result. This proof binds those emitted bodies and their compiler settings. It does not claim a typed C++ return contract under arbitrary compiler policies. No callback declaration or table owner changes.

The raw scan finds one original table word at `006F9998` and no direct near calls. Actual callback and getter units compile in both configurations. The getter unit matches its accepted function bodies and relocations. Five sibling bodies remain unchanged. The table references add no new provider or storage owner.

Eight private compilations produce eight final objects across Debug and Release. Recursive local header hashes were persisted before compilation and checked afterward. They remain unchanged. Both original baselines match all 75 native bytes.

Static comparison covers 1,728 complete cases per configuration and reaches every native, current, and composed callback instruction. A separate scalar oracle checks ordered public events, final memory, register inputs to the parent callback, and the full return. Cases include child-slot overlap, repeated field stores, query mutations, and nonzero upper return bits. Parent callback results remain opaque.

Evidence is in `.local/menus/column-hover-clear-readable-v1/receipt.json`. The proof uses normal x86 ABI calls and mapped public state disjoint from private frames. Private frames, pending packets, incidental flags, faults, unwind context, asynchronous changes, concurrency, and dynamic consumers remain unqualified. No target code was executed or linked.


### Update column hover state

`update_column_hover_00608980` now uses readable C++ in `layout_column_hover.cpp`.
The original body covers Main `00608980..00608A02`, or 131 bytes.
The disabled path returns the full mode word.
The unchanged column path returns the full column index.
The changed column path returns the full callback word.

The row stage captures its child before the pointer and projection calls.
It reads the child origin and current row after those calls.
A changed row stores the control field before the child field.
The column stage reloads the child after the row callback.
It captures that child before the pointer call and stores its column before the control column.
Both stages capture the control table before their stores and read the callback afterward.

Both callback packets carry the captured table in EDX.
The genuine eight-byte callback at `00609E70` forwards that EDX with the parent receiver and parent table.
Both compiled callback bodies remain byte exact.
Their existing void declaration supplies no general typed C++ return guarantee.
This packet pins their actual full EAX tail behavior for these compiler snapshots.

The original table cell at `006F9994` supplies the hover target.
The callback cell at `006F99F8` supplies `00609E70`.
Original stores at `00608736` and `006087CA` publish table `006F9988`.
The executable scan finds no direct near caller and one target pointer word.
This evidence adds no table or global owner.

Ten private Debug and Release compilations succeeded on their first attempts.
All ten final objects remain bound with identical recursive header hashes before and after compilation.
Both baselines match all 131 native bytes, and five sibling bodies remain unchanged.
The ordered instruction model compares 6,480 cases per configuration with a separate scalar oracle.
It reaches all 42 native instructions, all 105 Debug instructions, and all 52 Release instructions, plus the genuine callback.

The model keeps every public field read, write, callback packet, and full return word observable.
Mutation cases change the child, table, origin, and comparison fields at dependency boundaries.
Overlapping child fields retain duplicate ordered stores.
The genuine pointer, projection, and hit methods remain opaque dependencies within these root traces.
Their floating-point precision, divide faults, and backend reachability receive no new proof.

The proof assumes normal x86 calls and mapped public storage disjoint from private frames.
It does not equate physical outgoing packet residence or arbitrary dynamic callbacks.
Fault context, unwind behavior, incidental flags, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-hover-update-readable-v1/receipt.json`.
No game code runs, shared build, link, or upload is required.


### Set column row and column styles

The row and column style setters now use readable C++ in `layout_column_style.cpp`.
Their native spans are Main `00607F90..00608047` and `00608050..00608107`, or 184 bytes each.
Both declarations retain their full DWORD results and `RET 8` contracts.
The existing 130-byte style caller remains native and unchanged.
No new helper, provider, or owner is added.

Each setter first reads the original index home and vector begin.
A positive index advances toward a captured end and then remains at that end.
The code reloads the count and begin before the final end comparison.
An end cursor returns immediately.
Negative indices retain the native first-element behavior.

For a selected element, the code captures the source pointer and first source DWORD after reading the old destination DWORD.
It then overwrites the original source home with the destination-minus-source delta.
Each of four comparisons reloads that actual home before its source BYTE and destination BYTE reads.
All four comparisons occur even after an earlier mismatch.
The captured first DWORD survives any overlap with the overwritten home.

A mismatch reads the second source DWORD before either destination store.
The first destination DWORD is stored before the second.
The code then reads the first visible row and reloads the original index home.
These accesses preserve index changes caused by overlapping destination stores.
The signed visibility gates retain wrapped end-row arithmetic.

An unchanged element returns its full cursor pointer.
A changed element outside the visible range returns the full first-row word.
A visible change returns the full callback word.
The callback receives the control in ECX and the wrapped end row in EDX.
The original default callback at `006150B0` defines EAX before it can read inherited EAX.
Its current source ignores the dummy EDX argument.

The raw scan finds only calls `0060889A` and `006088B6`, with no target pointer words.
Both calls belong to the complete unchanged 130-byte style caller.
Original stores at `00607613` and `0060784E` publish table `006F9920`.
Its callback cell at `006F9928` contains `006150B0`.
This evidence does not claim a new table owner or arbitrary dynamic callback contract.

Eight private compilations succeeded, with six final objects and two archived initial provider objects.
The first source version missed the public source-home delta reuse.
The new instruction comparison detected that omission before sealing.
Both provider configurations were compiled again after the correction.
Initial source, objects, logs, and commands remain bound.
Recursive local headers retain identical hashes before and after both compile phases.

The native, emitted, and separate scalar schedules agree for 2,650 complete cases per provider and configuration.
All instructions in both native bodies and all four current bodies are reached.
Cases cover complete comparisons, wrapped vectors, signed gates, source overlap, argument-home overlap, visibility-field overlap, and control-table overlap.
Both baselines and the genuine caller match native bytes.
The current callback unit matches its accepted compiled snapshots.

Every public read, write, callback packet, full EAX result, stack balance, and nonvolatile register remains observable.
The finite graph cases use indices through six and negative signed extremes.
They do not exhaust arbitrary positive traversal counts.
Public storage must remain mapped and disjoint from private frames and outgoing argument packets.
Private scratch aliases, physical packet residence, faults, unwind contexts, incidental flags, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-vector-styles-readable-v1/receipt.json`.


### Mark column selection

`mark_column_selection_00607d00` now uses readable C++ in `layout_column_row_selection.cpp`.
The complete native body covers Main `00607D00..00607DC2`, or 195 bytes.
Its declaration keeps the full DWORD result and `RET 8`.
No helper, provider, data owner, or header change is added.

The initial mode selects a captured payload word and row flag.
Mode two produces payload `00010000`, and mode one selects row flag two.
Other row flags and all column flags use `FFFFFFFF`.
If both indices skip, the full return is zero for mode one and one for mode two.
Other modes return the wrapped mode word minus two.

The original row home is read before its vector fields.
A nonnegative index advances toward a captured end and then remains there.
The code reloads the count and begin for its final element check.
A found element receives the flag DWORD before the payload DWORD.
A nonnegative index invokes the callback even when its cursor equals the end.

The callback receives the payload in EDX after a store, or the fresh vector begin when no element was found.
It returns a full result word.
The column home is read after the row callback and any overlapping row stores.
The column phase retains the initially captured mode payload even if that callback changes the mode field.
The final return preserves the last callback result or the initial mode result.

The raw scan finds calls `00608C1B` and `00608FED`, with no target pointer words.
Their complete 190-byte setter and 199-byte row-removal caller compile unchanged and match native bytes.
Original stores at `00607613` and `0060784E` publish table `006F9920`.
Its slot at `006F9928` selects `006150B0`.
That default entry defines EAX before use, and its current source ignores the dummy register inputs.
Arbitrary replacement callbacks receive no new contract proof.

Eight private Debug and Release compilations succeeded on their first attempts.
All eight final objects remain bound, with no failed or superseded objects and no PDBs.
Recursive local headers match before and after compilation.
The root shared background-file header is outside this include closure.
Both 195-byte baselines match native bytes, and ten sibling bodies remain unchanged.
The new body occupies 533 Debug bytes and 225 Release bytes.

The native, emitted, and separate scalar schedules agree for 2,043 complete cases per configuration.
All native and current root instructions are reached.
Cases retain mode extremes, full callback words, empty vectors, saturated traversal, callback mutations, and argument-home or field overlap.
They also cover wrapped vector addresses and changes to the late column home.
The callback unit matches its accepted compiled snapshots.

All public reads, writes, callback packets, final memory, full EAX, stack balance, and nonvolatile registers remain observable.
The finite cases use indices through four and negative signed extremes.
They do not exhaust arbitrary positive traversal counts or prove genuine callback mutation reachability.
Public storage must remain mapped and disjoint from private frames and outgoing packets.
Private BYTE scratch residence, incidental flags, fault and unwind contexts, asynchronous changes, and concurrency remain outside this packet.

The adjacent clear method at `00607DD0` remains a complete native sibling.
Its both-skipped path retains entry EAX.
This packet records its two genuine callers but adds no conversion or new return-contract credit for that method.
Evidence is in `.local/menus/column-selection-mark-readable-v1/receipt.json`.
No game code runs, shared build, link, or upload is required.

### Remove a control row

`remove_column_control_row_00608F80` now uses readable C++ in `layout_column_row_selection.cpp`.
Its complete native span is `00608F80..00609046`, or 199 bytes.
A null child returns the full captured slot pointer without reading the requested argument home.
Other completed paths return the full scroll-notification result and retain `RET4`.

The method captures the selected index and requested argument before count callbacks.
Equal indices enter the native signed decrement loop with a fresh count after each decrement.
The DWORD decrement wraps, and the source adds no guard.
A greater requested index retains the native minus-one selection result.

The method captures a fresh slot address before clearing selection.
It reloads that same slot after clearing, even when clearing changes the control's slot field.
Removal and marking use the captured child, even when removal changes the slot contents.
The selection field is written after marking.
Count and visible-count reads follow that write.

The first-row setter receives the captured table in EDX and the full requested DWORD.
The method reloads the table after the getter before selecting a later setter.
Original stores at `00608736` and `006087CA` publish table `006F9988`.
Slots `006F99FC` and `006F9A08` select setter wrapper `006088E0` and getter `00608930`.
The default getter ignores incoming EAX and EDX.
These observations add no table-owner credit or arbitrary replacement-method proof.

The 142-byte clear sibling remains native and retains its existing return contract.
This caller ignores its result before the genuine removal helper defines full EAX at `00607C3A`.
The complete 205-byte removal helper and 57-byte lap-time caller match native bytes in both configurations.
Ten sibling bodies retain identical code and relocations.
The raw scan finds fourteen near-call candidates and no target pointer words or direct exports.
Ten calls have full catalog-anchored regions, while four retain bounded instruction contexts only.

Eight private compilations succeeded on their first attempts.
All eight final objects remain bound, with no failures, superseded objects, or PDBs.
Recursive local headers match before and after compilation.
The new body occupies 448 Debug bytes and 223 Release bytes.
The visible-count getter contributes its exact public pointer reads and optional field read, including its Release inline form.
This comparison does not require identical physical call placement.

Native, emitted, and separate scalar schedules agree for 4,332 completed cases per configuration.
All 77 native instructions, 150 Debug instructions, and 86 Release instructions are reached.
Two entered count-loop prefixes stop after 32 public events each.
One retains a permanently true signed gate, and one retains a very long decrement walk.
Neither prefix is a completed call or a termination proof.

All ordered public events, callback packets, final public memory, full EAX, stack balance, and nonvolatile registers remain observable.
Abstract callback mutations test capture and reload order without proving genuine backend reachability.
Mapped public storage must remain disjoint from private frames and pending argument packets.
Private scratch aliases, incidental registers and flags, faults, unwind contexts, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-control-row-remove-readable-v1/receipt.json`.
No target execution, shared build, link, or upload is required.

### Remove a row and its cells

Two connected removal bodies now use readable C++ in `layout_column_row_remove.cpp`.
`remove_column_cell_006074F0` covers `006074F0..00607577`, or 136 native bytes.
`remove_column_row_00607C30` covers `00607C30..00607CFC`, or 205 native bytes.
Both retain their full DWORD results and `RET4`.
No body, table owner, or data owner is added.

The cell method reads the original requested home before its buffer pointer.
Positive indices advance toward a captured end and then remain there.
The selected cell remains captured across the optional text free and the cell free.
The method reloads the count and buffer after both frees.
A skipped shift returns the full captured count, while a completed shift returns its final source cursor.
The final count store uses the count captured before shifting.

The row method performs the initial tree lookup before reading its requested home.
It captures that argument once for every cell-removal packet and the later row-state traversal.
Each tree node supplies its payload before cell removal, and the successor lookup follows that removal.
The row-state shift reads and writes one DWORD before four ordered BYTE copies for each record.
The native BYTE-loop counter reduces to one through four modulo 32 bits, including wrapped addresses.
The method reloads the live count after all copies before decrementing and storing it.

The final table read follows the row updates.
The method returns the full invalidation result.
Table `006F9920` selects the default invalidator `006150B0` through slot `006F9928`.
That entry starts with `MOV EAX,ECX` and does not consume incoming EDX.
Arbitrary replacement callback register inputs remain outside this proof.
The clear method at `00607DD0` remains native and receives no new contract credit.

The raw scan finds one call to each method and no target pointer words or direct exports.
Call `00607C6D` links the genuine row body to the cell body.
Call `00608FE3` links the accepted 199-byte control method to the row body.
The entire current control unit matches its accepted object code and relocations.
The end-publication sibling and genuine tree-helper bodies remain unchanged.
No extra caller conversion is claimed.

Ten private compilations succeeded on their first attempts.
All ten final objects remain bound, with no failed or superseded objects and no PDBs.
The cell body occupies 327 Debug bytes and 150 Release bytes.
The row body occupies 459 Debug bytes and 224 Release bytes.
All compilations used the prior `resource_manager.h`, whose exact hash matches both recorded compilation boundaries.
The packet preserves that historical header and binds the current header separately.

The later header change corrects only the return declaration of `initialize_node_base_0045B1F0`, with line endings normalized for comparison.
Every compiled source and recursive local header has been checked for this identifier.
Its sole occurrence is the declaration itself, with no invocation, inline reference, or `decltype` use.
The ten snapshots are not described as compilations with the current header.
No extra compilation is required for this unused declaration change.

Native, emitted, and separate scalar schedules agree for 948 completed cell cases and 956 completed row cases per configuration.
All 145 native instructions, 268 Debug instructions, and 155 Release instructions are reached.
Nine cell-shift prefixes and one row-shift prefix stop after 200 public events each.
These entered prefixes preserve long or wrapped walks without added guards, completed-call credit, or termination proof.
Cases cover callback mutations, argument-home overlap, count-field overlap, buffer-field overlap, wrapped addresses, and high-bit counts.

Ordered public events, callback packets, final memory, full EAX, stack balance, and nonvolatile registers remain observable.
Tree traversal, cell calls, frees, and invalidation use genuine dependencies with ordinary ABI summaries at each root boundary.
The separate cell proof does not claim complete backend composition or arbitrary callback mutation reachability.
Public storage must remain mapped and disjoint from private frames and pending packets.
Private scratch residence, incidental registers and flags, faults, unwind contexts, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-row-remove-readable-v1/receipt.json`.

### Append row state

`append_column_row_state_006093E0` now uses readable C++ in `layout_column_row_insert.cpp`.
Its complete native span is `006093E0..006094BC`, or 221 bytes.
The full output pointer remains the return value on success and allocation failure.
Both paths retain `RET8`.
No header, data owner, table owner, or storage extent changes.

The method captures the count and capacity before allocation.
A signed comparison selects growth, with DWORD wrapping for capacity addition and byte-size multiplication.
Allocation receives a private DWORD output initialized to zero.
The full allocation-status word selects success independently of that output pointer.
Failure reads the live buffer before the original output home and publishes the captured end pointer.

Success publishes capacity before copying existing records.
Each record reloads the allocation cell and skips its copy when that record's destination is zero.
A copied record reloads the old buffer, then reads and writes one DWORD followed by four ordered BYTE values.
The native inner counter reduces to one through four modulo 32 bits, including wrapped addresses.
The old buffer is read again before free.
The allocation cell is reloaded after free before publication to the buffer field.

The append phase captures the live buffer and computes its destination from the original count.
A zero destination skips the source argument home and both source loads.
Otherwise, the first source DWORD read and destination store precede the second source DWORD read and store.
The method writes the captured count plus one before reading the late output home.
It publishes the captured destination and returns the captured output pointer, including when that store overlaps its own argument home.

The raw scan finds one call at `00607C1D`, with no target pointer words or direct exports.
Its complete 296-byte caller remains native and unchanged in both current objects.
The 30-byte control wrapper also remains unchanged and native-exact.
Original Main import jumps and current RTS tail bridges resolve to the same named allocator and free exports.
Those are logical API bindings, without hook, byte-layout, backend, or call-topology equivalence.
No dependency conversion receives new credit.

Ten private compilations succeeded, leaving six final objects and four archived objects.
The first template added an extra frame-pointer option to the current and baseline provider units.
Four selective compilations removed that option without source or header changes.
The two runtime-binding snapshots remain retained.
All commands, logs, recursive header hashes, and superseded objects remain bound, with no failures or PDBs.
The final body occupies 454 Debug bytes and 261 Release bytes.

Native, emitted, and separate scalar schedules agree for 4,978 completed cases per configuration.
All 87 native instructions, 150 Debug instructions, and 93 Release instructions are reached.
Two entered copy prefixes stop after 200 public events each.
They preserve long walks without added guards, completed-call credit, or termination proof.
Cases include full status extremes, missing allocation writes, null destinations, wrapped addresses, callback mutations, and source or output overlap.
They also retain capacity, count, buffer, and argument-home overlap during ordered copies and publication.

All ordered public reads, writes, API values, final memory, full EAX, stack balance, and nonvolatile registers remain observable.
The private allocation cell uses logical pointer transport rather than physical frame-address identity.
Hypothetical callback mutations test live-cell reloads without proving genuine backend reachability.
Mapped public storage must remain disjoint from private frames and pending argument packets.
Private aliases, incidental registers and flags, faults, unwind contexts, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-row-state-append-readable-v1/receipt.json`.

### Append a column row

`append_column_row_00607B00` now uses readable C++ in `layout_column_row_insert.cpp`.
Its complete native span is `00607B00..00607C27`, or 296 bytes.
The sole native call is `00608F6F`, with no target pointer words or direct exports.
The 30-byte control wrapper remains native-exact and unchanged.
No header, data owner, table owner, or new body is added.

The initial tree lookup precedes traversal.
Each node supplies its payload, then the method captures the count and capacity.
Growth uses a fresh growth field and initializes one private allocation output to zero.
The full allocation-status word gates success separately from the returned pointer.
Capacity publishes before ordered DWORD copies.
Every copied element reloads the allocation cell and, for a nonzero destination, the old buffer.

The method reads the old buffer again before free.
It reloads the allocation cell after free before publishing the new buffer.
A nonzero append destination receives zero before the captured count plus one is stored.
Every node invokes invalidation, including after allocation failure.
The callback receives the captured table in EDX.
The default entry overwrites incoming EAX and does not consume incoming EDX.

Tree traversal reads the right link after invalidation.
A right subtree uses the genuine minimum helper.
Otherwise, parent and right-link reads retain the native climb order.
The source adds no tree-cycle or copy-count guard.
The final state append receives the unchanged minus-one and zero pair.
Its complete 221-byte body retains its accepted code and relocations.

The native final helper returns a DWORD equal to the original entry stack pointer minus twelve.
The C++ method reproduces that scalar value after its ordinary state call and retains a plain return.
It does not place the current output cell there or claim that the returned address is safe to dereference.
The sole wrapper discards the value before the notifier's full EAX definition at `00608CA6`.
The bound current notifier prefixes also define EAX before reading its incoming value.
Private address observers and unknown dynamic consumers remain outside this contract.

The first Release object omitted the const state initialization and reused the output address for both arguments.
The preserved regression shows that packet contained the receiver word and uninitialized scratch instead of minus one and zero.
Volatile state cells restore the required values.

Release still coalesces its private output and first state word, which the genuine helper permits.
Every state-consuming helper path reads both input DWORDs before publishing output.
Failure and null-destination paths skip input.
No path reads through the output argument before publication.

Ten private compilations succeeded, leaving eight final objects and two archived actual objects.
Only the two actual providers needed recompilation after the state correction.
All six support and baseline snapshots remain retained.
Compiler flags follow the unchanged unit policy, and recursive local headers match before and after compilation.
The final body occupies 558 Debug bytes and 318 Release bytes.
There are no failed compiler attempts or PDBs.

Native, emitted, and separate scalar schedules agree for 3,291 completed cases per configuration.
All 105 native instructions, 184 Debug instructions, and 109 Release instructions are reached.
Seventy-three entered prefixes stop after 200 public events each.
They retain long copies or altered tree walks without completed-call credit, added guards, or termination proof.
Cases cover signed count extremes, full allocation statuses, missing output writes, null destinations, wrapped addresses, callback mutations, and overlapping public fields.
A valid three-node right chain also covers the repeated parent-climb edge.

All ordered application accesses, callback packets, final public memory, full EAX, stack balance, and nonvolatile registers remain observable.
Private output and state pointers use ordinary logical buffer contracts, with no physical frame or packet identity claim.
Genuine helpers remain opaque in root traces, and synthetic mutations give no helper recovery or backend reachability credit.
Mapped public storage must remain disjoint from private frames and pending packets.
Private aliases, incidental registers and flags, faults, unwind contexts, asynchronous changes, and concurrency remain outside this packet.
Evidence is in `.local/menus/column-row-append-readable-v1/receipt.json`.

### Replace column cells

Two connected bodies now use readable C++ in `layout_column_cells.cpp`.
`replace_column_cell_006073E0` covers `006073E0..006074B4`, or 213 native bytes.
`update_column_cell_00607A10` covers `00607A10..00607AB0`, or 161 native bytes.
No body, table owner, storage owner, or CMake change is added.

Replacement reads the original row home before clamping its signed index.
It captures the buffer, selected slot, and old object before any frees.
The old object remains captured across the optional text free and object free.
The source home is read after those frees and before the selected slot is cleared.
A nonnull source requires one nonzero WORD before allocation begins.

Both allocations receive the actual original row-home address as their output cell.
The first requests eight bytes, and the second requests twice the full length plus two with DWORD wrapping.
Both reload that home even when the full allocation status is zero.
Status and output pointer remain separate gates before each masked pointer is published.
There is no substituted private output cell or Boolean pointer normalization.

The captured source pointer survives allocation callbacks and the length call.
The optional copy precedes the late style-home read.
Styles zero through three remain unchanged, and every other word maps to four.
Allocation failure retains the native slot clearing, output-home writes, and partial object publication.
No new cleanup or rollback is added.

The replacement declaration now correctly returns void and retains `RET12`.
Its sole native call at `00607A9C` is followed immediately by `00607AA1`, which defines full EAX from the receiver's table.
The current caller also defines full EAX before consuming discarded residue.
No target pointer words, exports, MASM aliases, or additional source consumers were found.
This closes the known unused result without claiming incidental free-result identity.

The update method reads its tree gate before the requested column and root payload snapshot.
Its genuine lookup publishes through the original column home, which is read again before the cell lookup.
Read-only node and cell accesses retain their exact order, including Release inlining.
Only AL controls text equality, even when the helper's incoming EAX upper bits differ.
A matched style returns its full DWORD, and missing nodes return the full sentinel address.

Updates invalidate before reloading style, source, row, and the current node payload for replacement.
The first callback receives the captured table in EDX.
After replacement, the table is read again before the final invalidation result is returned.
The update retains `RET16` and its full result contract.
The default invalidator ignores incoming EAX and EDX, without a claim for arbitrary replacement callbacks.

The original 374-byte baselines match native bytes in both configurations.
Both real wrappers remain unchanged and native-exact at 37 and 20 bytes.
Seven sibling and pure address-helper bodies retain code and relocations after only compiler namespace identifiers are normalized.
The approved header change affects exactly one return declaration.
Five foreign include closures contain only that declaration and no invocation, address, or `decltype` use.
The active graphics and physics include maps exclude this header.

Twenty private compilations succeeded, leaving ten final objects and ten archived policy snapshots.
The first template omitted default Debug runtime options and explicit Release optimization and assertion options.
All ten objects were refreshed with those defaults, without a source algorithm or header change.
Runtime checks are disabled locally only for the two new providers.
Other helpers retain normal Debug checks, and recursive local headers match across compilation.
All initial source, command, object, and model records remain bound, with no compiler failures or PDBs.

The replacement occupies 485 Debug bytes and 199 Release bytes.
The update occupies 451 Debug bytes and 254 Release bytes.
Native, current, and separate scalar schedules agree for 1,670 replacement cases and 924 update cases per configuration.
All 146 native instructions, 312 Debug instructions, and 184 Release instructions are reached.
Cases include original-home outputs, lookup publication overlapping cell slots, source and style mutations, wrapped addresses, full status extremes, and high style words.

The genuine Debug helpers use separately bound normal runtime-check paths.
Balanced-stack checks return through the retained `7501C3` prefix.
String Capture guards use retained `CCCCCCCC` checks around their eight-byte and twelve-byte private buffers.
Actual guard descriptors and saved return values remain bound.
No runtime failure, reporting path, private guard observer, new archive extraction, or final runtime-link topology is qualified.

All ordered public accesses, API packets, final public memory, update EAX, stack balance, and nonvolatile registers remain observable.
Replacement residue is excluded only after its concrete caller kill is proved.
Synthetic dependency mutations test reload order without adding helper recovery or backend reachability credit.

Original argument homes remain exact public cells.
Explicit caller buffers use their ordinary value contracts.
Hidden current or callee frames and outgoing-packet aliases remain excluded.
Incidental registers and flags, faults, unwind contexts, asynchronous changes, concurrency, and unknown predicate or callback observers remain outside this packet.
Evidence is in `.local/menus/column-cell-replace-readable-v1/receipt.json`.

### Clear column selection

`clear_column_selection_00607dd0` now uses C++ in `layout_column_row_selection.cpp`.
The complete native body covers Main `00607DD0..00607E5D`, or 142 bytes.
The header changes its return declaration to `void`.
Both genuine caller paths replace its EAX residue before use.
The native path that skips both vectors can retain incoming EAX.
The new declaration does not claim that raw register value.

The row home is read before row fields.
A positive index captures the vector end before traversal.
The final comparison reloads count and begin.
A selected record receives two separate zero DWORD stores.
The callback receives the original object and the captured table in EDX.
The column home is read after the row callback, with fresh column fields and table reads.

Native callers at `00608BFD` and `00608FD9` do not consume the clear result.
The setter always enters notification after this call, unless an earlier full EAX definition already replaces the residue.
The removal path enters the genuine row remover and its minimum helper without an incoming EAX dependency.
The default invalidator at `006150B0` first defines full EAX.
Arbitrary replacement callbacks that observe incoming EAX remain outside this proof.
No table or storage owner is added.

Fourteen private C++ compilations pass under the existing Debug and Release policies.
Twelve final objects and two superseded helper snapshots remain, with no failed compilations.
The complete 142-byte baselines match native bytes, and ten sibling bodies keep their code and bindings.
The native, emitted, and scalar models agree on 2,007 complete cases per configuration.
All 63 native instructions, 125 Debug instructions, and 60 Release instructions are reached.
The evidence is in `.local/menus/column-selection-clear-readable-v1/receipt.json`.

Five foreign source closures contain only the changed declaration, with no invocation, address, inline, or type-query use.
Those foreign objects are not described as compiled with the new header.
The cases preserve ordered public reads, stores, callback packets, final memory, ESP, and nonvolatile registers.
They do not exhaust all positive traversal counts.
Private storage aliases, outgoing packets, faults, asynchronous changes, and incidental register or flag observations remain unqualified.
No game function, executable, or recovered binary was run.

A sibling minimum correction changes the shared helper source after the initial support compilation.
Only the two helper objects are refreshed.
The complete `0045B2B0` helper body and its bindings remain unchanged.

### Set column control selection

`set_column_control_selection_00608ba0` now uses C++ in `layout_column_selection.cpp`.
The complete native setter covers Main `00608BA0..00608C5D`, or 190 bytes.
Its unsigned DWORD return declaration stays unchanged.
The source retains the count, old-row, and ensure results when native code replaces only AL.
Changed selections return the complete notifier result through the genuine one-byte return hook.
The current Debug and Release hook entries retain that full EAX value.

The full mode gate precedes argument-home reads.
The child pointer is captured before the count call.
The requested row is read after that call, and the old row precedes the column home.
Conditional old-column reads remain separate.
Clear precedes selection stores and mark.
The reveal flag is read as a late BYTE, and ensure reads the current selected row.

The connected minimum helper `bff_minimum_0045b2b0` receives a separate correction in `bff_tree.cpp`.
Its native span is `0045B2B0..0045B2C2`, or 19 bytes.
Previous Debug code read each left link twice.
The corrected C++ captures one volatile left pointer per iteration.
This repairs an existing C++ body, with no new native body, storage owner, or assembly-conversion credit.
The other three tree helper bodies keep their code and bindings.

Both corrected minimum objects contain the same 17-byte instruction sequence.
Induction proves one ordered DWORD read per link for every finite mapped chain.
EAX returns the terminal node, ECX returns zero, and EDX, EBX, ESI, EDI, and EBP stay unchanged.
The defined final TEST flags match native code.
The undefined AF flag, instruction addresses, faults, and asynchronous timing remain unqualified.
Cyclic chains retain matching entered read prefixes without a termination claim.

Ten private C++ compilations pass under the existing configuration policies.
All ten final objects remain, with no failed or superseded compilation attempts.
Two retained end-helper objects support strict composition, and two historical minimum objects support the change check.
Four setter-unit siblings and three tree siblings keep their complete code and bindings.
The 190-byte assembly baselines and private 20-byte caller block match native bytes and operands.
The private caller block adds no production caller or recovered-provider credit.

Native, current, and scalar schedules agree on 4,649 complete cases per stream.
Two cyclic minimum cases compare only entered prefixes of 64 public events.
The real getter, count, minimum, end, and return-hook instruction graphs compose with the setter.
All 112 native, 219 Debug, and 143 Release instructions are reached.
Original argument homes, callback packets, memory widths, full returns, ESP, and nonvolatile registers remain checked.
The evidence is in `.local/menus/column-control-selection-set-readable-v1/receipt.json`.

The native scan finds 43 direct setter calls and no stored entry pointers.
Some genuine callers forward full EAX directly, so narrow or void return declarations are not valid.
The register audit stops at its recorded call, return, tail, or fresh-branch boundaries.
A call is not treated as a register kill.
Private aliases, physical output locations, runtime failures, arbitrary backend observers, and later caller paths remain unqualified.
No game function or recovered binary was run.

### Set column byte text

`set_column_byte_text_default_00608ea0` replaces the complete 88-byte body at `00608EA0..00608EF7` with readable C++.
`set_column_byte_text_00608f00` replaces the complete 96-byte body at `00608F00..00608F5F` in the same source unit.
Both functions retain their full return words and their existing declarations.
No native body, data owner, or source unit is added.

Each function captures the original input pointer before it clears one WORD in a 4096-byte temporary buffer.
A nonnull pointer with a nonzero first BYTE enters the genuine byte-to-UTF16 converter at `005FAA60`.
The default function then reads the original column home before the row home.
The explicit function reads the original style home, column home, and row home in that order.
Both functions call the genuine cell wrappers and preserve the returned full word, including the null-child slot pointer.

The native baselines match all 184 original bytes after address relocation.
Fresh Debug and Release objects also contain the genuine 38-byte converter and the unchanged 37-byte and 20-byte cell wrappers.
The complete current cell unit matches its previously accepted instruction bytes and relocations.
Eight private compilation attempts succeeded on their first attempt, with eight final objects and no failed or superseded objects.
The source disables runtime instrumentation and buffer cookies only for these two functions.
No original or recovered function ran, and no project build or link occurred.

The instruction comparison checks 776 completed cases and two entered 64-event prefixes in each native, Debug, and Release stream.
All native and current instructions in both adapters and their composed helpers were reached.
The cases include every BYTE value, public input-home aliases, wrapped source addresses, null children, and the maximum bounded string length.
They compare every temporary WORD write, all 4096 logical buffer bytes, strict public events, full returns, stack cleanup, and nonvolatile registers.
The private buffer addresses can differ between streams.
No numeric buffer-address or physical packet identity is claimed.

A raw executable scan finds 65 direct call candidates and no entry-address words or exports.
Forty-nine candidates are confirmed within 18 complete native function spans from the retained catalog.
The other 16 addresses lie outside that catalog and retain explicitly bounded instruction contexts.
No recorded continuation reads inherited ECX, EDX, or status flags before its stated boundary.
Ordinary calls and returns remain boundaries, not inferred register kills.
No later or transitive caller equivalence is claimed.

The genuine cell updater remains an ordinary call boundary in this comparison.
Its native body overwrites EAX and EDX before it reads either inherited value.
The comparison preserves its receiver, row, column, style, bounded UTF16 value, and full return.
Hidden private-address observers, buffer overflow, asynchronous changes, faults, unwind contexts, runtime failures, and final import topology remain outside this evidence.
The entered prefixes retain the native loop without a new guard or an overflow-completion claim.

The private packet is `.local/menus/column-byte-text-readable-v1/receipt.json`.

### Set column style

`set_column_style_00608840` replaces the complete 130-byte body at `00608840..006088C1` with readable C++ in the existing style unit.
Its declaration still returns the full DWORD.
No source unit, native body, helper, or data owner is added.

The function initializes a logical 16-byte record with four ordered DWORD stores: minus one, zero, minus one, and zero.
The genuine selection getter supplies the mode.
Mode one updates the first record word from the original style home.
Mode two captures the full index and performs two ordered BYTE stores.
Other modes retain the initialized record.

Let S be the original entry stack pointer.
The two native BYTE targets are S minus 12 plus index and S minus 4 plus index, with 32-bit wrap.
Targets within the original logical record update the corresponding bounded object-representation byte in C++.
Other valid public targets retain their exact original-S-derived addresses.
This preserves writes to original argument homes and unrelated mapped storage without an index clamp or typed array overflow.
The C++ record does not claim to occupy the original physical stack address.

The function reads the original row home after the indexed stores and reloads the child slot before the row helper.
It then reads the original column home and reloads the slot again before the column helper.
The column home can change during the first callback.
The final result is the full column helper word or the full negative column value.

The comparison composes the complete native and current selection getter and both genuine 184-byte style helpers.
Each helper captures its source pointer, stores destination minus source in its private argument home, and reloads that difference for each BYTE comparison.
Modulo-32-bit cancellation preserves the destination address and the native four-BYTE loop bound when the private source record moves.
The evidence decodes these operations and compares strict public effects and logical record contents with a separate scalar algorithm.
Numeric private-pointer observers and pointer escape remain outside the evidence.

Eight private compilation attempts succeeded on their first attempt, with eight final objects and no failed or superseded objects.
The 130-byte native baselines match exactly after relocation in both configurations.
The actual function contains 382 Debug bytes and 184 Release bytes.
Both sibling helpers retain identical instruction bytes and relocations.
The two genuine 45-byte menu-command callers remain native-exact and preserve their full result binding.
No original or recovered function ran, and no project build or link occurred.

The final instruction comparison passes 3,240 completed cases and four entered prefixes in each native, Debug, and Release stream.
Three prefixes cover large row or column values created by public BYTE stores.
The fourth stops before a return-word overwrite in a deliberately excluded alias fixture.
All instructions in the root, getter, and paired helpers were reached.
The checks preserve original public homes, callback targets and register packets, complete return words, stack cleanup, and nonvolatile registers.

The defined domain excludes the union of original and current live private frames and the complete four-byte return word.
The decoded instruction envelope is S minus 216 through S plus 3, with no artificial padding allocation or larger hidden mask.
Two cases keep public writes below that envelope observable.
Normal Debug helper execution requires clear direction flag and the retained compiler stack-check success path.
Faults, runtime failures, unwind contexts, asynchronous changes, hidden private-address observers, and final image behavior remain unqualified.

The raw scan finds 18 direct call candidates and no entry-address words or exports.
Ten candidates have complete native function anchors, while eight retain bounded contexts outside the retained function catalog.
No recorded caller prefix consumes inherited ECX, EDX, or status flags before its stated boundary.
Ordinary calls and returns remain boundaries, with no inferred register kill or later transitive equivalence.

The private packet is `.local/menus/column-style-packet-readable-v1/receipt.json`.

### Clip row-list children

The complete function at `00605D60..00605DBD` now uses C++ in `layout_file_list_animation.cpp`.
Its native span contains 94 bytes. The 616-byte animation caller keeps its complete code and relocation map in both configurations.
No header, data owner, helper, or build setting changed.

The function captures the count, vector start, and wrapped vector end before processing children.
It reads the original rectangle argument home only when the vector is nonempty.
Each child receives its flag byte before any rectangle word is read.
Four separate rectangle reads alternate with four child stores. Public aliases can change later rectangle words or vector slots.
The captured end remains unchanged throughout the walk.

All cursor arithmetic wraps at 32 bits. The walk performs the count modulo `2^30` iterations, without an added guard or clamp.
The empty path returns the original full count. Other completed paths return the last captured child pointer as a full word.
Native and current returns preserve the defined arithmetic flags from an equal comparison.
The two genuine caller continuations retain their concrete register and return evidence.

Four private compilations passed with the existing Debug and Release policies.
The actual provider contains 206 Debug bytes and 83 Release bytes. Both assembly baselines match all 94 native bytes.
Five instruction streams and a separate scalar schedule agree on 218 completed cases each.
Two long walks retain only their first 120 public events. Three private-collision fixtures retain only their public event prefixes.

Every native and current instruction is reached. A rejected initial fixture wrote native private loop storage and remains recorded.
Valid public accesses must avoid both executions' live private frames and return storage.
Numerical private-pointer identity, escaped private addresses, asynchronous changes, physical faults, runtime failure, and broader enclosing-return register behavior remain unqualified.
No original or recovered function ran. Evidence: `.local/menus/row-list-clipping-readable-v1/receipt.json`.

### Offset row-list scrolling

The complete function at `00605080..006050C1` now uses C++ in `layout_file_list_input.cpp`.
Its native span contains 66 bytes. Five unchanged assembly siblings retain their complete native code and relocation maps in both configurations.
No header, data owner, helper, or build setting changed.

The function captures the previous first row before reading its original delta argument home.
It adds words with 32-bit wrap, then uses the native signed bounds.
A negative wrapped position stores zero. Other positions store only when the wrapped visible end does not exceed the captured signed count.
The function reloads the stored first row before deciding whether to invalidate.
The invalidation packet preserves the receiver and the current row carried in EDX.

Unchanged positions return the previous row's upper 24 bits with a zero low byte.
Changed positions preserve the callback's upper 24 result bits with a low byte of one.
A private byte store replaces that result byte without changing the callback's returned flags.
The genuine invalidator defines EAX before reading it, which closes the native table-pointer versus current method-pointer difference.
Arbitrary replacement callbacks with hidden register inputs remain unqualified.

Six private compilations passed under the existing Debug and Release policies.
These include actual and baseline input units, plus both current invalidator units. The selected provider contains 186 Debug bytes and 107 Release bytes.
Both complete 66-byte assembly baselines match native bytes.
Five instruction streams and a separate scalar schedule agree on 6916 completed cases each.
All 27 native, 64 Debug, and 44 Release instructions are reached.

The checks preserve ordered public accesses, full returns, nonvolatile registers, and defined arithmetic status bits.
Native AF is undefined on the unchanged path and is not equated there.
Two rejected fixtures overlap private or return storage. Their initial model and diagnostic remain recorded.

Valid public ranges must avoid both executions' live private frames and return storage.
Numerical private-pointer identity, broader volatile-register outputs, asynchronous changes, physical faults, runtime failure, and complete integration remain unqualified.
No original or recovered function ran. Evidence: `.local/menus/row-list-offset-readable-v1/receipt.json`.

### Set row position and read its range

Two complete functions now use C++ in `layout_file_list_interface.cpp`.
The setter spans `00606920..00606936`, with 23 native bytes. The range query spans `00606970..00606999`, with 42 native bytes.
Six other functions retain their complete code and relocation maps in both configurations.
The existing file-list table binds the setter at slot 29 and the query at slot 33.
No header, data owner, helper function, or menu compiler property changed.

The setter reads the child slot before its original requested-row home.
It captures the child and table, then publishes the row before reading the method cell.
The callback receives the child in ECX and the requested row in EDX.
Its full result and returned arithmetic flags remain intact. The default invalidator defines EAX before reading it.

The query reads the child count before the visible count.
It subtracts with 32-bit wrap and retains the difference only when its signed value is positive.
It reads the output home afterward, stores zero, then stores the captured range in the next DWORD.
The returned pointer is captured before either output store. Public aliases and wrapped output addresses retain their ordered effects.

A volatile private mask preserves the final native mask operation and its defined arithmetic flags.
The first Release object used a conditional move with different flags for negative differences.
That source and both initial actual objects remain archived. Only those two actual objects were refreshed after the mask change.
No compiler flag changed to obtain this result.

Eight private compilations passed, leaving six final objects and two historical objects.
Two unchanged invalidator objects provide separate entry-register evidence without additional compile or recovery credit.
The actual setter contains 94 Debug bytes and 27 Release bytes. The query contains 141 Debug bytes and 53 Release bytes.
Five instruction streams and an independent scalar schedule agree on 185 completed cases per function.
All 21 native, 78 Debug, and 28 Release selected instructions are reached.

The record binds the old compiler-policy witness and the current unrelated core and graphics CMake changes separately.
Public storage must remain disjoint from actual private frames and complete return storage.
Arbitrary hidden callback inputs, broader volatile-register outputs, escaped private pointers, faults, asynchronous changes, runtime failure, and complete integration remain unqualified.
No original or recovered function ran. Evidence: `.local/menus/row-list-position-range-readable-v1/receipt.json`.

### Select a row and retain its result bytes

The complete `select_file_list_row_00605a30` function now uses C++ in `layout_file_list_selection.cpp`.
Its native span is `00605A30..00605A74`, with 69 bytes.
Four sibling functions retain their complete code and relocation maps in both configurations.
No header, data owner, helper function, or compiler property changed.

The function captures the requested row from its original argument home before reading the previous selection.
It reads the count only when those values differ.
A valid signed request first publishes the selected row and range anchor.
Nonnegative requests then retain the ordered first-row and visible-count reads.
All additions and subtractions wrap at 32 bits before signed comparisons.
Negative requests preserve the previous selection in EDX for the callback.

The callback receives the captured receiver and the native EDX value.
Its upper result bytes remain intact while AL becomes one.
Rejected requests retain their upper bytes while AL becomes zero.
Two private volatile byte reads and their XOR preserve the native zero-result flags.
Both configurations retain the five defined arithmetic flags on every path.
The native byte XOR leaves AF undefined.

Eight private compilations passed, leaving eight final objects without historical compiler objects or failures.
The actual function contains 253 Debug bytes and 111 Release bytes.
Complete 611-byte input, 242-byte pointer, and 194-byte selection callers match their native bodies and bindings.
Two retained invalidator objects provide separate entry-register evidence without additional compile or recovery credit.
No requested debug-symbol metadata or future compiler output identity is claimed.

Five instruction streams and a separate scalar schedule agree on 24,330 completed cases each.
All 29 native, 86 Debug, and 43 Release selected instructions are reached.
Public argument homes, aliased fields, wrapped addresses, callback packets, full results, and defined flags retain their ordered effects.
One rejected fixture overlapped the original return word and violated the declared storage domain.
Its script and diagnosis remain saved, followed by the corrected successful run.

Public storage must remain disjoint from actual private frames and complete return storage.
The comparison excludes deeper callback frames, arbitrary hidden callback inputs, escaped private pointers, faults, asynchronous changes, and runtime failure.
The private byte reads must remain equal under these premises.
No original or recovered function ran.
Evidence: `.local/menus/row-list-select-readable-v1/receipt.json`.

### Add file-list observers with live storage reads

Two complete observer-add functions now use C++ in `layout_file_list_observers.cpp`.
The range method spans `00606530..00606601` and the selection method spans `00606610..006066E1`.
Each native function contains 210 bytes.
The two removal methods retain their complete code and relocation maps.
No header, helper function, storage owner, or compiler property changed.

Both methods capture the count and capacity before deciding whether to allocate.
The signed comparison retains negative values and 32-bit wrap.
Allocation receives a private output word initialized to zero and the wrapped allocation size.
A successful status publishes the new capacity before the copy loop.
Each nonzero destination causes a fresh source-buffer read and one ordered DWORD copy.
A zero destination skips that source read and store.

After copying, the method reloads the old buffer before freeing it.
It then reloads the private allocation value and publishes the new buffer.
The observer argument remains in its original public home until a nonzero destination needs it.
The count store precedes fresh count and buffer reads used for the final comparison.
Allocation failure skips observer publication and count growth.
All these reads and writes retain their native alias effects.

The return keeps the candidate address in its upper 24 bits.
Its low byte records whether the candidate differs from the current end address.
Both current configurations preserve the six defined flags from that final comparison.
The actual functions each contain 510 Debug bytes and 228 Release bytes.
Six private compilations passed and produced six final objects without compiler failures, historical objects, or probes.
No PDB was requested or created.

The policy record classifies all 100 source-property blocks, including generated-object metadata.
Neither compiled production unit has a source-specific property override.
Both configurations use their recorded default code-generation options.
The runtime support contains the genuine allocation and free source tails.
Original import thunks and current source tails correspond by named API identity.
Their instruction topology and physical argument storage are not equated.

Five instruction streams and a separate scalar schedule agree on 2,844 completed cases per function.
All 132 native, 312 Debug, and 138 Release selected instructions are reached across the two methods.
Each method also has three entered long-copy prefixes, each containing 96 public events.
Those prefixes do not establish completion or exclude later private collisions.
The source retains its complete copy loop without a new guard.

Eight original calls occur in one complete 3,878-byte native caller.
That caller has no current source owner, so it receives no C++ caller credit.
Its retained contexts show concrete receiver and scratch-register definitions.
The checks inspect genuine called entries where needed instead of treating a call as a register kill.
No absolute entry words or exports were found.

The allocator and free dispatcher call mutable predicates before their first complete EAX replacement.
The retained predicate audit covers defaults and known thread providers under their ordinary no-argument API contract.
Arbitrary saved or externally installed predicates with hidden register inputs remain outside this scope.
No backend receives new recovery credit.

Public storage must remain mapped and disjoint from actual private and control storage.
The private output word has a logical value contract, without a fabricated numerical address mapping.
Escaped private pointers, physical pending arguments, hidden backend inputs, faults, unwind contexts, asynchronous changes, and final integration remain unqualified.
No original or recovered function ran.
Evidence: `.local/menus/file-list-observer-add-readable-v1/receipt.json`.

### Remove file-list observers with captured walk bounds

The complete range and selection removal methods now use C++ in `layout_file_list_observers.cpp`.
Their native spans are `006066F0..00606766` and `00606770..006067E6`, with 119 bytes each.
All four methods in this unit now use C++.
The two previously converted add methods retain their complete code and relocation maps.
No header, helper function, storage owner, or menu compiler property changed.

The search captures its initial count before reading a buffer or observer home.
Only a positive signed count reads the original observer argument.
A failed search reloads the buffer before forming its candidate.
The method then retains the distinct current-count, buffer, and final-count reads.
Compaction captures its end once and copies each source DWORD before writing the previous DWORD.
Aliased writes cannot replace the captured final count or end.

All address arithmetic wraps at 32 bits without a clamp.
A skipped removal returns the live buffer word.
A completed removal returns the captured compaction end.
A private volatile decrement retains the native final arithmetic operation.
The comparison and decrement paths preserve all six defined arithmetic flags.
Only AF after the native zero-count TEST remains undefined.

Four private compilations passed and produced four final objects without compiler failures, historical objects, or probes.
Each actual function contains 355 Debug bytes and 152 Release bytes.
The record classifies all 100 source-property blocks for the compiled unit.
Compilation started after the confirmed project change, which adds one unrelated core source.
No PDB was requested or created.

Five instruction streams and a separate scalar schedule agree on 619 returned cases per method.
Each method also has 105 entered prefixes with 96 observable events each.
The prefixes do not establish termination, returned results, or freedom from later private collisions.
The source retains the complete search and copy loops without new guards.
All 88 native, 228 Debug, and 112 Release selected instructions are reached across the two methods.

Synthetic after-read mutations test the distinct field epochs and unequal end residues.
They do not establish callback, mapped-device, or concurrent reachability.
Four original calls occur in a complete 1,489-byte native caller without a current source owner.
That caller and its bounded register-use witnesses receive no C++ caller credit.
No call is treated as a register kill.

Public storage must remain mapped and disjoint from actual private and control storage.
The selected union includes the complete original and current return words.
The conditional address relation is recorded separately from the finite instruction cases.
Physical frames, faults, unwind contexts, asynchronous changes, hidden register observers, and final integration remain unqualified.
No original or recovered function ran.
Evidence: `.local/menus/file-list-observer-remove-readable-v1/receipt.json`.

### Decode parent and child file-list selections

The complete methods at `00606850..00606911` and `006070B0..006070BA` now use readable C++.
They contain 205 native bytes.
No new function, helper, data owner, or header declaration is added.
The popup method remains native because its unchanged-selection path forwards incoming EAX.

The setter captures its original argument before clearing the mode word.
Encoded positive values select a parent and capture the low sixteen bits for a nested selection.
Count and buffer fields remain live after the parent callback.
The candidate and comparison end use their separate native read epochs.
A nonnull selected child receives the captured nested value.
The setter then refreshes the range and returns the notifier's full DWORD result.

The wrapper captures its child before reading the original argument.
Its C++ call transfers the captured formal value through private storage.
This does not claim native physical argument residence.
An initial Release lowering wrote the public argument word back to itself.
That lowering was rejected and retained before a local wrapper setting removed the extra public write.
All compiler commands retain the genuine project defaults.

Ten private compilations produced eight final objects and two historical objects.
All compilations succeeded without linking or executing target code.
Three sibling function maps remain unchanged.
The complete 194-byte and 11-byte baselines match native bytes and bindings.
All 100 source-property blocks were checked for every compiled support unit.
No owned PDB was created or removed.

Five instruction streams and a separate scalar schedule agree for both entries.
Each stream has 1273 completions and 314 first-low-address prefixes per entry.
All 62 native, 122 Debug, and 76 Release instructions are entered.
The selected private and control envelope is S-108 through S+3.
Public words immediately below this boundary remain observable.
Prefixes receive no completed-return or fault equivalence credit.

The native selector replaces incoming EDX before use.
The range refresher forwards incoming EDX to virtual slot 84 before its later EDX definition.
The existing table's getter replaces that value before use, but arbitrary replacement callbacks remain unqualified.
An empty notifier can forward incoming EDX out of the setter.
No transitive scratch-register or hidden backend observer identity is claimed.
The full result and six defined notifier flags remain preserved through arithmetic-free return instructions.

The raw scan found 108 references across both methods.
Seventy-nine sites have catalogued native instruction anchors across 62 spans.
Twenty-nine unowned raw contexts remain conservative observations without invented source owners.
The bounded continuations contain no explicit inherited ECX or EDX read before their recorded boundaries.
Calls and returns are boundaries, never automatic register kills.
Physical packets, deeper private frames, faults, unwind behavior, and asynchronous changes remain outside the qualification.

### Hit-test rows with captured pointer coordinates

The complete method at `00605A80..00605B71` now uses readable C++.
It contains 242 native bytes.
No new body, helper, data owner, header declaration, or compiler property is added.
The neighboring 292-byte hover method remains native and unchanged.
The popup's incoming-EAX frontier also remains uncredited.

The hit test keeps separate candidate and comparison-end captures.
It reads the original Y argument before X.
Both coordinates remain captured through the child query.
The query receives the child table in EDX and the full coordinate packet.
Its complete signed result controls the next branch.
A nonnegative result selects the current row and returns that captured result plus one with DWORD wrapping.

The fallback keeps signed rectangle gates and live first-row and height reads.
Its numerator wraps before the native signed-division operation.
The computed row also wraps before its sign gate.
Later count, buffer, child, and child-count reads keep their separate native epochs.
The source adds no divide guard, null guard, or clamp.
Normal fallback results remain full DWORD zero or minus one.

Twelve first-attempt private compilations produced twelve final objects.
No compilation failed, and no historical or probe object was needed.
The complete baseline matches native bytes and bindings.
The existing readonly 112-byte row-list table and complete 611-byte input caller also match native evidence.
All 100 source-property blocks were checked for every compiled support unit.
No PDB was created or removed.

Five instruction streams agree with a separate scalar schedule.
Each stream has 876 completions, 116 division-fault prefixes, and 42 first-low-address prefixes.
All 92 native, 187 Debug, and 93 Release instructions are entered.
The selected private and control envelope is S-132 through S+3.
Both original coordinate homes and a DWORD immediately below that envelope remain observable.
Prefixes receive no completed-return, hardware-fault, unwind, or future-access equivalence credit.

Current zero and failure tails retain the native logical result flags.
Debug child success uses ADD where native uses LEA, so universal returned-flag identity is not claimed.
The known recursive and input callers test the full result before branching.
The sole native target word remains the existing table entry at `006F97D0`.
No direct near call, export, new table, or invented source owner is added.
Unknown table consumers, physical packets, deeper backend frames, hidden registers, and asynchronous effects remain unqualified.

### Clear row-list text and child entries

The complete function at `00605510..006055E0` now uses readable C++ in the existing lifecycle unit.
It removes text entries before child entries and then resizes the list.
The final invalidator returns its complete pointer word through the existing integer declaration.
Six neighboring function bodies and their relocations remain unchanged.

The function captures each removal position before callbacks and then reloads live counts and buffers.
It reloads a child after unbinding and passes the captured table and flag one to its deleting callback.
Each overlapping copy reads one DWORD before writing its destination and advances toward the captured end.
Unsigned address calculations wrap, while outer count tests retain their signed interpretation.
Wrapped or nonadvancing loops retain the native behavior without added guards.

Ten private Debug and Release compilations passed on their first attempts.
Both native baselines match all 209 bytes, and all 101 source-property blocks were checked.
Each decoded graph completed 384 fixtures and entered 224 bounded loop prefixes.
It also entered 104 low-address prefixes and 44 private-collision prefixes.
All selected native and current instructions were reached.

Public storage must avoid the selected private and control envelope from `S-120` through `S+3`.
The manual address argument remains conditional on mapped storage and ordinary callback contracts.
Prefixes provide no completed fault, unwind, or termination result.
Unknown callbacks, deeper private frames, hidden-register observers, and returned flags remain qualified.
No target function, game, or recovered executable was run.

### Resize row-list geometry

The complete function at `00604DD0..00604EEF` now uses readable C++ in the existing lifecycle unit.
Its canonical declaration now returns void.
All four genuine native callers either replace EAX or forward it to the known invalidator, which replaces EAX before use.
The current invalidator closes the same input dependency in both configurations.
Unknown replacement callbacks and later flag observers remain qualified.

The function preserves initial geometry captures, signed comparisons, wrapped size calculations, and the complete text walk.
It reads each text pointer before measuring width and reloads limits and visible counts after the walk.
Sizing callbacks receive the native width and height packet.
Scrollbar and observer fields remain late reads after earlier callbacks.
Six neighboring bodies remain unchanged apart from the resize symbol's return declaration.

Seventeen private compilations produced sixteen final objects.
One private native-only caller witness failed because unused labels were warnings under the required warning policy.
Only those labels were removed before the remaining compilations continued.
Its complete 150-byte native body provides caller evidence and receives no recovered-function or source-owner credit.
All 101 source-property blocks were checked, including the append unit's required option.

Each of five decoded graphs completed 1,045 fixtures against an independent scalar description.
Each also entered thirteen bounded loop prefixes, ninety-six low-address prefixes, and thirty-two private-collision prefixes.
All selected instructions were reached.
The selected private and control union extends from `S-152` through `S+3`.
Prefixes prove no host mapping, fault, return, unwind, or termination result.

The model retains ordinary font, sizing, scrollbar, and observer contracts.
Synthetic effects test ordering without proving backend reachability or numerical font widths.
Private physical addresses, deeper frames, hidden register observers, and future compiler behavior remain qualified.
No game, recovered function, project build, archive, or link was executed.

### Initialize the file-list control

The complete initializer at `00605DC0..00605F65` now uses readable C++ in the existing construction unit.
Its full receiver-pointer return and existing declaration remain unchanged.
No header, table, owner, helper, or project configuration was added.

The first two allocators receive the original object output fields.
The third receives the actual original argument home at `S+4`, without a seed write.
Full DWORD statuses and a later pointer-zero test retain their separate gates.
The parent and geometry reads retain their native order around allocation and callbacks.
A natural twenty-byte record carries the five captured style words to the genuine child constructor.

The child publication, order callback, later cell read, parent store, visible BYTE, and final link store retain their native order.
The existing 387-byte child constructor remains native-exact and keeps its prior code and relocation maps.
The sole native factory caller consumes the full pointer and replaces branch flags with a fresh test.
Unknown callbacks and deeper register or private-address observers remain qualified.

Sixteen private Debug and Release compilations passed on their first attempts.
Each decoded graph completed 1,058 fixtures against an independent scalar description.
Each also entered twenty-two low-address accesses and forty-four private collisions.
Fourteen private cursor inputs and fourteen low cursor inputs stop at entered callee boundaries.
All selected native and current instructions were reached.

Public storage must avoid the selected private and control union from `S-152` through `S+3`.
The private record uses a logical value contract, with no claim about equal physical packet addresses.
Synthetic effects test ordering without proving allocator or backend reachability.
Prefixes provide no host mapping, physical fault, unwind, termination, or completed-return result.
No original or recovered function, project build, archive, or link ran.


## Row-list initializer

Main `00604B10..00604C92` is a complete 387-byte constructor. It now uses readable C++ in the existing construction unit. The pointer return and seven stack arguments retain their existing declarations.

The constructor captures the third, fourth, first and second argument homes in that order. Both allocations retain their original output fields and full status tests. Five style reads remain interleaved with object stores. The seventh home is captured before the manager and font calls. Bitmap mode is read after the font call and again before division.

The font metrics retain DWORD widths and unsigned addition. Signed division uses the captured fourth argument minus two. A volatile quotient keeps later public reads after the division point. The rejected Release snapshot read another public home and wrote the mode field before division. Its source, objects and concrete counterexample remain in the private packet.

Two missing bitmap names now have exact 22-byte definitions. Both original ranges are writable data, so the definitions use mutable arrays. Only their two declarations change. The native strings, section permissions and direct references are recorded. There is no new function, helper or table owner.

Twenty-nine private compiler attempts produced 28 successful objects. Twenty-two objects are final and six are historical. One unchanged manager support failed because private warning checks rejected its old string-copy call. A diagnostic-only suppression applies to that support. No program was linked or run, and no PDB file was generated.

The comparison evaluates five instruction graphs and an independent scalar ledger. Each graph has 427 completed cases and 489 entered prefixes. These include 300 division, 128 private-storage, 50 low-address and 11 opaque-call prefixes. Every selected instruction is reached. Prefixes do not prove completion, physical faults or unwinding.

The selected private and control range is `S-156..S+3`. All public access bytes outside that range remain observable. Deeper callee frames, escaped private addresses and physical pending-argument placement remain outside the comparison. Manager, font, bitmap and resize calls retain ordinary interface boundaries. Hidden backend registers and final flag equality are not claimed.

Only the two refreshed provider objects use the new mutable-name header. Two private baselines use the exact old shadow header. Eighteen retained support objects use old declarations without consuming either changed name. Their complete source and header closure proves this distinction. The saved model is rebound through exact decoded-graph identity without another evaluation.


## Row-list disposal and deleting wrapper

Main `00604CA0..00604DCF` and `006072C0..006072E1` now use readable C++ in the existing construction unit. These complete bodies contain 304 and 34 native bytes. No function, data owner, helper or source unit is added.

Disposal reads the font before publishing the row table. Each resource pointer is captured before its manager and release calls. The text loop captures its buffer end once. Each later cell read remains live after earlier frees. Child cleanup retries with the current buffer and count, without added progress guards.

The child identity and view are captured before unbinding. The child and its deleting method are read after that callback. Shifting uses the later buffer and count but stores the captured count minus one. Cleanup rereads both allocation fields at their native points. The deleting wrapper reads only the original flag BYTE after disposal and returns the captured receiver.

The disposal declaration changes from an integer result to void. Its only direct native caller ignores the residue and later defines full EAX from the receiver. The known row deleting target ignores incoming table-valued EAX. Arbitrary replacement callbacks remain outside that input-register proof. Calls and returns are not treated as register kills.

The native disposal restores its frame before a tail transfer to base disposal. Release retains a tail transfer, while Debug uses an ordinary call and return. The proof compares the ordinary receiver interface, without physical packet or deeper-frame equivalence. Free predicates remain dynamic boundaries. The initial providers ignore incoming EAX, and the default direct backend reloads its pointer argument.

Sixteen first-pass private compiler snapshots are final. There are no failed compiles, historical compiler objects, probes or PDB files. All 101 source-property blocks are checked. A diagnostic-only suppression remains local to the unchanged manager support. No program, project, library or archive is built or run.

Five decoded streams match an independent scalar schedule on 1,511 fixtures. Disposal has 404 completed cases, and the wrapper has 405. Each also has 351 entered prefixes covering budget, low-address, private-storage and opaque-call frontiers. Every selected instruction is reached. Prefixes receive no completion, fault, unwind or termination credit.

The selected private and control union is `S-152..S+3`. Original flag-home bytes remain public. Unknown backend register inputs, escaped private addresses and wider returned flags are unqualified. The accepted initializer, existing names, four tables and specified dependency maps remain unchanged. Prior whole-packet source and header maps remain historical after this intentional change.

## File-list disposal and deleting wrapper

Main `00606320..006063A0` and `00607310..00607331` now use C++. These complete existing bodies cover 129 and 34 native bytes. They add no function, owner, helper, table, or source unit.

Disposal captures the ownership BYTE before publishing both tables. An owned child receives the captured receiver and full delete flag one. The child field is cleared after that call. Both buffer pointers remain live until their respective reads. Each nonnull buffer is freed before its pointer, count, and capacity become zero.

The deleting wrapper reads the original flag BYTE after disposal. It optionally frees the captured receiver, then returns its full pointer with `RET4`. Disposal now has a void declaration. Its sole direct native caller has no declared scalar use of its result. Dynamic free predicates and replacement callbacks retain explicit hidden-register limits.

Twelve private Debug and Release compilations passed on their first attempts. All 101 property blocks were checked. Five neighboring functions retain their complete code and relocation maps. The existing 264 table bytes remain exact and read-only. No PDB was generated.

Five decoded instruction streams match a separate scalar schedule across 590 fixtures. Each stream has 386 completed calls and 204 entered prefixes. All selected native and current instructions are reached. The selected private and control union is `S-72..S+3`. Private collisions stop before the public event. Low-address prefixes include the first mathematical event without physical fault or completion credit.

The model uses ordinary callback values and adversarial public mutations. It does not prove backend behavior, physical tail packets, exception dispatch, or arbitrary hidden-register observers. The initial free predicates and direct backend remain positively audited. The later physics header change removes one unused declaration from the captured compile closure. Its old bytes and current bytes are bound separately, without a current-header compilation claim.

Evidence: `.local/menus/file-list-disposal-readable-v1/receipt.json`.

### File-list clearing and range refresh

Three complete functions now use readable C++ in the existing lifecycle and selection units.
The native spans are `006063B0..006063D0` (33 bytes), `00607040..0060704A` (11 bytes), and `00606020..00606060` (65 bytes).
All three keep their existing full-word return declarations.
This work adds no function, helper, table, data owner, header, or source unit.

The control clears its captured child before it reloads the control table.
It calls slot `0x74` with zero, the original receiver, and the captured table in EDX.
It then returns the range refresh result.
The scroll wrapper reads its linked control from offset `0x9C9` before that call.

The refresh reads the parent field first and returns zero when that field is zero.
Otherwise, slot `0x84` receives an eight-byte output record and returns the pointer that supplies the range.
The refresh reads the upper word before the lower word.
After range notification, it reloads the table before the selection query.
It forwards the full selection word and returns the full notification result.

The existing child clear, first-row setter, range query, and first-row query already use C++.
Their native spans are 209, 23, 42, and 15 bytes.
The existing notification providers retain their callback packets and receive no new recovery credit.
The complete 36-slot table at `006F97E0` matches native data in both configurations.

Native `00606036` forwards incoming EDX to slot `0x84`.
The default range provider ignores that lane, but arbitrary replacement callbacks remain outside this proof.
Native slot `0x80` receives the table in EDX, which the default getter also ignores.
Empty observer paths can forward scratch lanes into later callbacks.
This work does not claim transitive scratch-register or status-flag equality.

Sixteen private compilations passed on their first attempt, with no compiler failure, historical object, probe, or PDB.
Debug sizes are 96, 38, and 165 bytes.
Release sizes are 39, 13, and 78 bytes.
All 101 source-property blocks were checked, and none overrides the six underlying source units.
The commands use the genuine configuration flags and target macros.

Five decoded graphs and a separate scalar schedule each evaluate 3,294 fixtures.
Each graph has 2,369 returns and 925 entered prefixes.
The prefixes comprise 824 low-address, 86 opaque-call, and 15 private-collision cases.
All 40 native, 107 Debug, and 51 Release instructions are entered.
The original 109 bytes and nine unchanged neighboring functions also pass static checks.

The selected nested frame and return-word union extends from entry S minus 140 through S plus 3.
Public storage must remain outside that union.
Only the eight-byte range output uses a logical private role, without physical pointer or packet identity.
Private collisions stop before the public event.
Low-address prefixes include the first mathematical event without mapping, fault, return, or termination credit.

The raw scan finds 124 call or tail sites in 69 anchored regions and no absolute entry-pointer words.
Bounded continuations show no inherited ECX, EDX, or defined-flag observation before their recorded boundary.
Calls and returns are boundaries, never register kills.
Deeper backend behavior, arbitrary callbacks, physical frames, faults, asynchronous changes, and runtime-check failures remain unqualified.
Evidence is in `.local/menus/file-list-clear-refresh-readable-v1/`.

### Row-text append and file-list integration

Two complete functions now use readable C++ in the existing row-append unit.
The native spans are `00605640..0060588A` (587 bytes) and `00606460..00606497` (56 bytes).
The append keeps its signed count-minus-one or minus-one result.
The wrapper keeps its full zero-or-one result.
No header, owner, table, project rule, source unit, or production helper was added.

The append captures the original text home before text measurement or allocation.
The first private allocation output has no initial seed.
The full allocation status gates its first read, followed by the existing null test.
The two growth calls receive the actual original argument home after its native zero store.
The child allocation receives that same home without another zero store.

Both buffer-growth loops keep signed bounds, destination-zero skips, fresh source-buffer reads, and later output-home reloads.
Capacity publication precedes copying, and old buffers remain subject to the native free order.
Failed growth keeps the genuine end-helper path and the native partial state.
No cleanup, guard, retry, or clamp was added.

The child constructor receives the real seven-word packet and the right-coordinate word in EDX.
The child table is captured before the parent order query.
Its setter method is read after that query, from the captured table.
The setter has its genuine void contract, and the identity binder has its genuine Boolean contract.
Their results are discarded.
The final child callback receives its captured table in EDX.

The row constructor's current code and relocations match the accepted 387-byte recovery in both configurations.
Four neighboring assembly functions remain unchanged and match their complete native 51 bytes.
The 28-slot row table matches all 112 native read-only bytes.
These dependencies receive no new recovery credit.

Twenty private compilations passed on their first attempt.
All 20 objects are current, with no compiler failure, rejected object, or probe.
Debug sizes are 1,847 and 139 bytes, while Release sizes are 622 and 65 bytes.
All 101 source-property blocks were checked across nine underlying source units.
Only the row-append owner and its baseline require `/Gy-`.
Ten PDB versions at ten paths were hashed before removal.

Five decoded graphs and a separate scalar schedule each evaluate 826 fixtures.
Each graph has 739 returns and 87 entered prefixes.
All 227 selected native instructions and all reachable selected Debug and Release instructions are entered.
Two duplicate Debug jumps have no incoming normal control-flow edge.
The unused Release field accessor receives no coverage or native credit.

The conservative observer excludes entry S minus 384 through S plus 3.
The measured selected depths are 328 bytes for Debug and 72 bytes for Release, including opaque return words.
This does not prove the entire domain outside the actual private frames.
The private text output and composed child formal home use logical roles without physical pointer or packet identity.
The wrapper's original argument home remains public.

Two prefixes stop at an attempted read after successful allocation without output publication.
They have no invented seed, returned result, or defined C++ value claim.
The default direct allocator publishes output before success at `1000C0A0` or `1000C0DE`.
Custom, dynamic, and deeper backend behavior retain explicit limits.

The other prefixes comprise eight opaque calls, 26 low addresses, 13 dynamic targets, 32 private collisions, and six event limits.
Private collisions stop before public access events.
Low-address prefixes include the first mathematical event without mapping, fault, return, or termination credit.
Loops remain unchanged when an event limit stops the comparison.

The raw scan finds 57 call or tail sites in 47 anchored regions and no absolute entry-pointer words.
Bounded continuations show no inherited ECX, EDX, or defined-flag observation before their recorded boundary.
Calls and returns remain boundaries, never register kills.
Unknown callback lanes, memory predicates, deeper private observers, faults, concurrency, and the floating-point environment remain unqualified.
Evidence is in `.local/menus/row-text-append-readable-v1/`.


## File-list input dispatch

Main `006060B0..00606312` contains the complete 611-byte dispatcher.
The following alignment bytes have no recovery credit.
One existing source unit now uses readable C++ for this body.
No declaration, owner, project policy, or production helper changed.

The dispatcher captures the original argument home before effects.
It keeps the event pointer across callbacks.
Event coordinates and button fields remain live public reads.
The double-click path captures Y before hover and reloads X afterward.
The second button word remains captured across both scroll callbacks.

The keyboard paths retain signed comparisons and modulo-32 arithmetic.
They preserve native field order and the zero-row path.
The timer path consumes only the tick result's low byte.
Every normal return supplies the full handled or unhandled status word.

The genuine file-list table binds the dispatcher at slot eight.
Its scroll method points to `00606940`, then `00605080`.
The wrapper forwards EDX, but the scroll body defines EDX before meaningful use.
Current scroll code also has no meaningful incoming EDX input.
Arbitrary replacement methods retain a hidden-register frontier.

Point methods receive the captured child table in EDX.
Default refresh forwards incoming EDX to its range getter.
That getter defines EDX at `0060697B` before meaningful use.
The recursive tick has no meaningful incoming EDX input before its own definitions.
Empty dependency paths can still forward incidental register values.
These facts do not establish arbitrary backend register equality.

Fourteen private compilations succeeded on their first attempts.
Seven snapshots per configuration cover the provider, baseline, table, and genuine dependencies.
All 101 project property blocks were inspected.
Every selected unit uses the existing base policy.
Only the new dispatcher locally disables runtime checks.
Five neighboring functions retain identical code and relocations.

Five decoded streams agree with a separate scalar algorithm on 5,046 fixtures each.
Each stream has 4,621 returns and 425 entered prefixes.
The prefixes include 319 unknown targets, 97 opaque calls, three private collisions, and six low addresses.
All 210 native and 402 Debug instructions were entered.
Release entered 240 instructions.

Seven duplicate Release instructions lie behind an incompatible captured-key comparison.
The earlier equality branches admit only five other key values.
The key remains unchanged on the path to that duplicate comparison.
This exclusion uses exact unsigned equality for all row values and wrapped addresses.
It does not claim reachability under corrupted control flow.

The model compares ordered public accesses, formal call values, full status, stack cleanup, and nonvolatile registers.
Its 384-byte private observer is conservative.
It does not establish the entire actual-frame-disjoint address domain.
Private collisions stop before public access events.
Low-address prefixes include the first mathematical event without host mapping, fault, return, or termination credit.

Callback mutations test event fields, public homes, child slots, and method cells.
They do not recover backend implementations.
Physical pending packets, escaped private addresses, hidden registers, callback flags, faults, and asynchronous mutation remain unqualified.
No original or recovered function executed.

The first model attempt stopped at an unsupported conditional-move instruction.
Its source and diagnostic remain in history.
The corrected interpreter completed the comparison without production changes.
A static support check initially included two alignment bytes after the tick body.
That history remains separate from the corrected 214-byte body extent.

All fourteen current objects remain bound to their original commands and include snapshots.
Seven owned PDB versions were hashed before removal from seven paths.
No historical compiled object, compiler failure, or private probe was produced.


## Recursive row tick and popup selection

Main `00604EF0..00604FC5` contains the complete 214-byte recursive tick.
Main `00605B80..00605C2C` contains the complete 173-byte popup selector.
Both bodies now use readable C++ in their existing input unit.
The header corrects tick to an AL result and popup to void.
No new owner, unit, or production helper was added.
This group closes the earlier popup residue frontier for the inspected known row-list contract.

The tick captures child count, begin, and modular end before recursion.
It reads each child slot immediately before the recursive call.
It advances by four until exact end equality.
No count limit, cycle guard, or early termination check replaces this walk.
Signed counter comparisons and wrapped row calculations retain their native order.

The popup captures the original row home before callbacks.
Its first hide walk also uses a captured modular end.
It reloads counts and vector storage before selecting the current slot.
After movement, it reloads the child pointer before reading its row count.
It captures the parent table before publishing the row, then reads the method cell afterward.

Both native tick callers consume only AL.
The tick discards the popup result.
Hover forwards the raw residue, which its known compatible point consumers discard.
Other text, drag, and control-group protocols have different argument or rectangle-query contracts.
These facts support the known row-list contract, without a universal virtual-consumer claim.

The native tick scratch byte shares the saved ECX word.
Its final POP does not preserve the original high byte.
The known callers reload meaningful receiver inputs.
The C++ version preserves required nonvolatile registers and captured cursor values.
No hidden-register carrier or artificial EAX seed was introduced.

The main proof compares five instruction streams with a separate scalar algorithm.
Each stream has 4,642 returns and 151 entered prefixes across 4,793 fixtures.
The prefixes include 120 low addresses, four unknown targets, 15 opaque calls, and ten private collisions.
Two additional event prefixes preserve recursive cycles without claiming termination.
All 152 selected native instructions and all selected Debug and Release instructions were entered.

The genuine scroll dependency is also composed, with no new recovery credit.
The input caller's timer branch composes the changed providers.
A complementary comparison checks 3,269 caller fixtures per stream.
Their coverage union enters every native and Debug caller instruction.
Both Release caller streams retain seven duplicate instructions excluded by the exact captured-key invariant.

The complementary comparisons completed before a coverage assertion failed.
That assertion incorrectly treated the old Release caller as native assembly.
The old caller is C++ and has the same duplicate block.
The metadata correction preserves the evaluated source and saved coverage.
No semantic comparison was repeated after that correction.

Callbacks remain ordinary typed interfaces with explicit public mutations.
The 2,048-byte private observer is conservative.
It does not prove the entire actual-frame-disjoint address domain.
Standalone popup argument homes remain public.
Internal value packets do not promise physical private addresses or pending-word residence.

Private collisions stop before public access events.
Low-address prefixes include the first mathematical event without host mapping, fault, return, or termination credit.
Unknown callback registers, flags, faults, asynchronous effects, and exception contexts remain unqualified.
No original or recovered function executed.

Twelve private compilations succeeded on their first attempts.
They produced twelve current objects and no historical objects or compiler failures.
Six owned PDB versions were hashed before removal from six paths.
Current policy has 102 source-property blocks, including one new graphics metadata block.
All prior 101 blocks remain unchanged, and selected menu flags are unchanged.

The old header and all before-source snapshots remain exact witnesses.
Current consumers use the corrected header.
Before-header objects are not described as current-header compilations.
Three other input functions retain identical code and bindings.
The complete hover body and both readonly tables retain their native bindings.

## Readable compressed-wave primitives

Four existing functions now use C++ without inline assembly.
Their signatures and callers remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `close_compressed_callback_004f0d40` | `004F0D40..004F0D42` | 3 |
| `tell_compressed_callback_004f0d50` | `004F0D50..004F0D5A` | 11 |
| `initialize_compressed_state_004f0d60` | `004F0D60..004F0D7E` | 31 |
| `dispose_wave_block_004f0f90` | `004F0F90` | 1 |

The close callback returns zero without access to the state.
The tell callback reads only the low signed word of the byte offset.
The initializer clears the input pointer, both offset words, the output count, and the valid byte in native order.
It preserves the decoder and information fields.
The block disposal function retains the native empty body.
These functions already had recovery credit.

Private evidence remains in `.local/menus/compressed-primitives-readable-v1`.
Fresh LLVM disassembly matches all 46 native bytes in the original image.
The retained Ghidra evidence remains in `.local/menus/compressed-wave`.
The REA session reports that its Ghidra provider lacks `GHIDRA_INSTALL_DIR`.
No server configuration changed.

Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
These compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
Eight instruction data-flow comparisons retain the public memory access order, return values, and balanced stack frames.
The compiled empty disposal body also preserves EAX.
The comparison covers ordinary mapped state memory that does not overlap the private stack.
It does not qualify faults, flags, ECX or EDX residue, exceptions, or asynchronous effects.
No original or recovered function ran.
No game component, historical archive, or check executable was built.

## Readable compressed-wave pool links

The existing allocation and release functions now use C++ without inline assembly.
Main `004F0D80..004F0D96` contains the complete 23-byte allocator.
Main `004F0DA0..004F0DB1` contains the complete 18-byte release function.
Their signatures, global owner, source unit, and build entries remain unchanged.
These functions already had recovery credit.

Allocation captures the first and last links before the equality comparison.
An equal pair returns null without access to a node.
Otherwise, allocation reads the first node link before it publishes the new first link.
Release captures the old tail, publishes the new tail, and then changes the old tail link.
The new code retains that order when node and pool addresses overlap.
It adds no null guard, capacity rule, size check, or clearing operation.

Private evidence remains in `.local/menus/compressed-pool-readable-v1`.
Fresh LLVM disassembly matches all 41 native bytes in the original image.
Retained Ghidra evidence and the native call table support the recovered boundaries and callers.
The two existing assembly callers of release overwrite EAX before their next use of that register.
The other current release callers use its void interface.

Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
The static comparison covers 125 fixtures for each function and configuration, for 500 comparisons.
The fixtures include equal links, null words, unaligned node words, and overlapping node and pool fields.
Every selected native and compiled instruction enters the comparison.
The public memory access sequence, resulting words, allocation return, stack balance, and nonvolatile registers match.
The comparison maps public words separately from each private stack frame.
It does not qualify faults, flags, void-return EAX, ECX or EDX residue, exceptions, or asynchronous effects.

The compiler commands, source hashes, object hashes, disassembly, and static results remain private.
Both new object files were removed after their hashes and disassembly were recorded.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable wave-buffer reference and fill operations

Four existing functions now use C++ without inline assembly in the same source unit.
Their declarations, callers, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `copy_wave_buffer_004ee120` | `004EE120..004EE132` | 19 |
| `copy_wave_buffer_004ee190` | `004EE190..004EE1A2` | 19 |
| `initialize_wave_buffer_004ee1b0` | `004EE1B0..004EE1C0` | 17 |
| `initialize_wave_block_004ee1d0` | `004EE1D0..004EE20A` | 59 |

Both copy functions capture the input block before the destination store.
All three buffer functions publish the block before its unsigned reference increment.
A null block suppresses only the reference access.
The code adds no release of the old destination block.

The block initializer clears the reference count and writes the signed size before the fill.
A positive size repeats the same source byte, with a fresh source read for each destination write.
The source pointer does not advance.
The loop retains modular address calculations and skips a destination address of zero.
Negative and zero sizes preserve the data bytes.
These functions already had recovery credit.

Private evidence remains in `.local/menus/wave-buffer-primitives-readable-v1`.
Fresh LLVM disassembly matches all 114 native bytes in the original image.
The retained Ghidra block initializer supports the repeated-byte loop and signed bounds.
Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.

The static comparison uses byte memory and contains 768 native-versus-compiled comparisons.
The fixtures include null blocks, wrapped reference counts, overlapping fields, repeated-byte source aliases, signed sizes, and wrapped destination addresses.
Every selected native and compiled instruction enters the comparison.
The public access sequences, resulting bytes, pointer returns, callee stack cleanup, and nonvolatile registers match.
The existing wave-input check source remains unchanged and was not run.
Both new object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The public byte memory remains separate from the private stack in this comparison.
Faults, flags, caller-saved residue, exceptions, asynchronous behavior, and single-instruction reference updates remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Mono voice clone

The complete clone at `004F2110..004F218A` now uses readable C++ in `wave_voice_clone.cpp`.
Its 123 native bytes retain the full pointer or null result.
Allocation occurs before all source reads.
The copy retains the original word captures, reference increment, packed tail accesses, and final table publication.

The static comparison includes overlapping source, destination, pool, and reference fields.
Raw integer loads preserve floating field bits without arithmetic.
Five decoded streams and a separate scalar oracle compare 322 cases each.
Each stream has 303 completed returns and nineteen entered prefixes.
The prefixes receive no return or fault-success credit.

All selected root and allocator instructions enter completed cases.
The unchanged 23-byte allocator receives no new recovery credit.
The thirteen mono table pointers match the original image.
Their existing writable C++ storage still differs from native readonly storage.
No table owner correction or new owner is claimed.

Eight private Debug and Release compilations passed with exact saved inputs.
Four PDB versions at four paths were hashed before removal.
The current 103 CMake blocks preserve the prior 102 blocks and these units' base policies.
Evidence remains in `.local/menus/mono-voice-clone-readable-v1`.

The proof requires mapped x86 storage outside its conservative private window.
It does not qualify all input values, faults, flags, volatile register residue, atomicity, or physical argument packets.
No original, rebuilt, or test target ran.
No project, archive, or executable was built or linked.

## Readable mono voice length queries

Three existing mono length functions now use C++ in their original source units.
Their declarations, virtual table entries, callers, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `mono_22050_16_voice_length_004f16e0` | `004F16E0..004F1702` | 35 |
| `mono_22050_voice_length_004f1aa0` | `004F1AA0..004F1AB8` | 25 |
| `mono_voice_length_004f21d0` | `004F21D0..004F21EC` | 29 |

Each function reads the voice flag before the input block pointer.
A nonzero flag returns minus one without access to the block.
A null block returns zero.
Otherwise, the functions read the signed byte count once.
The 16-bit variant divides that count by two with truncation toward zero.
The 22,050-Hz byte variant returns the count unchanged.
The other byte variant doubles the count with DWORD wrap.
The code adds no sign guard, bounds check, or reference operation.
These functions already had recovery credit.

Private evidence remains in `.local/menus/mono-length-readable-v1`.
Fresh LLVM disassembly matches all 89 native bytes in the original image.
Six private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.

The static comparison contains 1,440 native-versus-compiled comparisons.
The byte-memory fixtures include nonzero flags, null and unaligned block pointers, overlapping fields, signed limits, odd negative counts, and doubled-count wrap.
Every selected native and compiled instruction enters the comparison.
The public read sequence, returned DWORD, stack balance, and nonvolatile registers match.
The other methods in the shared mono source unit retain their exact source bodies.
Existing mono check sources remain unchanged and were not run.
All six new object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The comparison keeps public byte memory separate from the private stack.
Faults, flags, caller-saved residue, exceptions, asynchronous effects, and complete audio integration remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable shared voice-pool startup and release

Three existing voice-pool functions now use C++ in their original source unit.
Their declarations, callers, storage owner, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `initialize_voice_pool_004ed270` | `004ED270..004ED2BB` | 76 |
| `bind_voice_pool_004ed2f0` | `004ED2F0..004ED2FA` | 11 |
| `free_wave_voice_004f21b0` | `004F21B0..004F21C1` | 18 |

Startup publishes the entry pointer, byte count, and stride before its first link write.
Each link write uses the captured stride, and each following address increment uses a fresh stride read.
The loop retains the unsigned modular address bound.
It clears the last link before it publishes the first and last pool pointers.
The ordinary storage placement contains 1,536 slots with a stride of 46 bytes.
Binding publishes the same existing pool address.
Release captures the old tail, publishes the new tail, and then changes the old tail link.
The code adds no allocator, pointer guard, size rule, or data clearing operation.
These functions already had recovery credit.

Private evidence remains in `.local/menus/voice-pool-startup-readable-v1`.
Fresh LLVM disassembly matches all 105 native bytes in the original image.
Private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.

The byte-memory comparison contains 82 native-versus-compiled cases.
Startup and binding use four relocated storage addresses and two initial byte patterns.
The addresses include unsigned wrap and a wrapped end bound that stops after one link.
Release cases include null, unaligned, and overlapping link addresses.
Every selected native and compiled instruction enters the comparison.
The public access sequences, resulting bytes, stack balance, and nonvolatile registers match.
A separate scalar assertion checks all 1,536 ordinary links and the final pool metadata.
The native mono destructor overwrites EAX after release, and the declarations retain their void results.
The existing voice-pool check source remains unchanged and was not run.
Both new object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The comparison keeps public byte memory separate from the private stack.
Void-return residue, faults, flags, exceptions, asynchronous effects, and complete audio startup remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable shared and mono voice-pool providers

Five existing voice-pool providers now use C++ in their three original source units.
Their declarations, callers, global owner, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `allocate_wave_voice_004f2190` | `004F2190..004F21A6` | 23 |
| `allocate_wave_voice_004f1a60` | `004F1A60..004F1A76` | 23 |
| `free_wave_voice_004f1a80` | `004F1A80..004F1A91` | 18 |
| `allocate_wave_voice_004f1710` | `004F1710..004F1726` | 23 |
| `free_wave_voice_004f1730` | `004F1730..004F1741` | 18 |

Each allocator captures the pool owner and then reads both link pointers before the equality comparison.
Equal links return null without access to a node.
Otherwise, allocation reads the first node link before it publishes the new first link.
Each release captures the old tail, publishes the new tail, and then changes the old tail link.
The shared final link remains the empty sentinel.
The code adds no size check, null guard, initialization, or fallback allocation.
These functions already had recovery credit.

Private evidence remains in `.local/menus/voice-pool-providers-readable-v1`.
Fresh LLVM disassembly matches all 105 native bytes in the original image.
Six private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.

The byte-memory comparison contains 1,250 native-versus-compiled cases.
The fixtures include equal links, null words, unaligned node words, and overlapping node and pool fields.
Every selected native and compiled instruction enters the comparison.
The public access sequences, resulting bytes, allocation returns, stack balance, and nonvolatile registers match.
Both native mono destructors replace EAX with their saved voice pointer after release.
The comparison confirms those call sites against the original image bytes.
The existing voice-pool check source remains unchanged and was not run.
All six new object files were removed after their hashes and disassembly were recorded.

These finite comparisons do not prove every input.
The comparison keeps public byte memory separate from the private stack.
Void-return EAX, other caller-saved residue, faults, flags, exceptions, asynchronous effects, and full audio integration remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable 22,050-Hz mono voice clones

Both existing mono clone functions now use C++ in their original source units.
Their declarations, table entries, callers, and allocation providers remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `clone_mono_22050_voice_004f19e0` | `004F19E0..004F1A5A` | 123 |
| `clone_mono_22050_16_voice_004f1660` | `004F1660..004F16DA` | 123 |

Both functions use the existing readable mono clone pattern.
Each clone allocates 46 bytes before its first source-field read.
A null allocation returns immediately.
A successful clone preserves each native field-read and field-write position.
The code copies the float fields as DWORD bits and adds no float operation.
It publishes the base table before the input reference increment.
It copies the final byte and word fields at their native widths.
It then publishes the correct format-specific table and returns the allocation.
The reference increment retains DWORD wrap.
These functions already had recovery credit.

Private evidence remains in `.local/menus/mono22050-clones-readable-v1`.
Fresh LLVM disassembly matches all 246 converted native bytes in the original image.
The proof also composes both unchanged 23-byte allocation providers and their current compiled bodies.
Those dependencies receive no new recovery credit.
Both native clone table entries match the original image.

Eight private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
Each variant has 317 fixtures per native, Debug, and Release instruction stream.
Each stream has 299 matching returns and eighteen matching low-address prefixes.
The prefixes stop at the first low access and earn no return or fault-behavior credit.
A separate ordered scalar algorithm supplies the expected memory events and result.
The fixtures include overlapping voices, input-reference aliases, wrapped addresses, and reference-count wrap.
Every selected clone and composed allocator instruction enters the comparison.
The public memory order, resulting bytes, allocation result, stack balance, and nonvolatile registers match for completed cases.

The proof reuses the retained integer model and COFF parser through their pure definitions.
Their hashes remain part of the evidence.
The captured function bytes, relocations, and compiler-object hashes remain available after object removal.
All eight temporary object files were removed after capture.
No header, table, caller, or build file changed.

These finite comparisons do not prove every input.
Private frame identity, arbitrary observers, flags, single-instruction reference updates, asynchronous effects, and full audio integration remain unqualified.
The existing difference between native table permissions and current table storage remains unchanged.
No original or recovered function ran.
No component, archive, or check executable was built.

## Readable 22,050-Hz mono voice lifetime wrappers

Four existing mono lifetime functions now use C++ in their two original source units.
Their declarations, table entries, callers, and build entries remain unchanged.

| Function | Main image range | Bytes |
| --- | --- | --- |
| `dispose_mono_22050_voice_004f19d0` | `004F19D0..004F19DA` | 11 |
| `destroy_mono_22050_voice_004f1ca0` | `004F1CA0..004F1CBF` | 32 |
| `dispose_mono_22050_16_voice_004f1650` | `004F1650..004F165A` | 11 |
| `destroy_mono_22050_16_voice_004f1960` | `004F1960..004F197F` | 32 |

Each disposal wrapper publishes its format table before it forwards the voice to PCM disposal.
Each destructor retains the original voice pointer across that callback.
It reads the delete flag from the incoming argument home after disposal returns.
A set low bit releases the voice through its format-specific pool provider with a size of 46 bytes.
Every completed destructor returns the captured voice pointer and removes one argument word.
The code adds no null guard, early flag capture, direct heap release, or replacement cleanup operation.
These functions already had recovery credit.

Private evidence remains in `.local/menus/mono22050-lifetime-readable-v1`.
Fresh LLVM disassembly matches all 86 converted native bytes in the original image.
Both native destructor table entries match their original addresses.
The final byte ranges include all three bytes of each `RET 4` instruction.

Four current private MSVC x86 Debug and Release object compilations pass with warnings treated as errors.
The compilations use `/Od` and `/O2`, respectively, with `/Oy-` and without runtime instrumentation.
The proof reuses the retained current free-provider bytes and disassembly without another provider compilation.
Both complete eighteen-byte native free providers and their compiled bodies enter the comparison, with no new recovery credit.
The Release disposal bodies retain their native table store and tail transfer after relocation.
## Streaming source count

Each variant has 496 fixtures per native, Debug, and Release instruction stream.
Each stream has 248 matching returns and 248 matching low-address prefixes.
The prefixes stop before a low operand, including operands that wrap into low addresses.
They earn no return or fault-behavior credit.
A separate ordered scalar algorithm supplies the expected events and result.
The PCM boundary receives explicit flag and voice mutations, plus caller-saved register changes.
These cases show that post-disposal flag changes can enable or suppress pool release.
Every selected wrapper and composed free-provider instruction enters the comparison.
Completed cases retain public memory order, resulting bytes, the destructor result, stack balance, and nonvolatile registers.
All four current object files were removed after their hashes, function bytes, relocations, and disassembly were recorded.
The RTS routine at `10014360` increments the source reference count at offset `4`. Release output matches the stock `inc` and `ret`.
Evidence is `.local/core/stream-source-retain-10014360-evidence.txt`.

PCM disposal remains an opaque typed boundary in this proof.
Its internals receive no recovery or execution claim from these comparisons.
Finite fixtures do not prove every input or arbitrary callback observer.
Private frame identity, flags, faults, exceptions, asynchronous effects, and full audio integration remain unqualified.
No original or recovered function ran.
No component, archive, or check executable was built.
The callback setter at `10013D80` stores the third argument at offset `0x9C1` and returns with `ret 4`.
Evidence is `.local/core/stream-callback-setter-10013d80-evidence.txt`.
The total setter at `100143F0` sets the presence byte at `0x2C`. It stores the supplied total at `0x2D` and returns with `ret 4`.
Release output matches all 14 stock instruction bytes.
Evidence is `.local/core/stream-total-setter-100143f0-evidence.txt`.
At `10013D60`, a null source leaves the object unchanged. Otherwise, the routine clears byte `0x2C` and copies `0x132` dwords to offset `0x4F9`.
Release output matches all 32 stock instruction bytes.
Evidence is `.local/core/stream-pending-copy-10013d60-evidence.txt`.

