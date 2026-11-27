# Core game logic

## Garage fast callbacks and model refresh

Readable C++ supplies three complete garage fast callbacks and their complete model refresh dependency.
Main addresses `00403800`, `00403870`, `004038B0`, and `0052F7D0` contain 100, 50, 17, and 700 bytes.
The group adds four bodies covering 867 native bytes. It adds no source units, helpers, storage owners, or method tables.
The three earlier auxiliary operations remain genuine unresolved dependencies.

The fast entry captures the controller table before changing the vehicle fields.
Its fixed delay remains one. The advance callback captures the vehicle once and reloads the counter after model refresh.
The finish callback matches all seventeen native bytes in both configurations.
All ninety earlier functions preserve their reachable bytes and relocations. One gains thirteen unreachable alignment bytes before the new function.

Model refresh retains the protected comparison, nonzero fault loop, timing gates, key changes, and both XOR copies.
It also retains all three relocation branches, the lock pair, history resets, random samples, and damage snapshot operations.
The original private double payload receives its native rounding before the protected write.
The floating-point proof follows the actual integer loads, arithmetic operations, explicit stores, and later loads.
It uses symbolic rounded expressions. It does not approximate the floating-point values or execute native instructions.

Five instruction streams and a separate field ledger pass 628 modeled returns each.
Each enters two bounded clock-loop prefixes and one low-address prefix. Those prefixes receive no return, fault, or unwind credit.
Two private collisions are excluded. All selected instructions are reached, apart from sixteen unreachable disabled-branch instructions in the earlier auxiliary helper.
The largest selected private and control interval extends from 168 bytes below entry through the return address.

The floating-point claim requires finite operands, an empty x87 stack, masked exceptions, and supported controls.
Private payload pointers are related by their contents and role. Their raw physical addresses remain unqualified.
Saved floating-point pointers, exceptional behavior, hidden backend observers, and physical stack identity also remain unqualified.
Separate native and current helper evidence closes the changed unused register inputs and all four known model-return continuations.

Six root compiler snapshots passed. Three earlier Clang setup failures remain in the history, with their source and diagnostics.
Eight additional helper snapshots support the register review. They add no recovered functions.

The vehicle-state x87 command now includes the source root and tracks its header dependencies.
All 101 source-property blocks remain byte identical. No project configuration, build, archive, link, or target execution occurred.

Evidence: `.local/core/garage-fast-refresh-readable-v1/evidence.json`.
The full game, method-table owners, remaining callbacks, and final component integration remain unfinished.

## Earlier garage slow callbacks and auxiliary stop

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

Both Win32 compiler modes keep the ten stock targets in order. They bind both constructors to the same table without a startup initializer.
The stock table is at file offset `002F3DC4` in `NR2003.exe`. These checks do not run the game.

Readable C++ now supplies three complete garage callbacks and their auxiliary stop method.
Main addresses `00403720`, `004037A0`, `004037E0`, and `00521EA0` contain 117, 50, 17, and 52 bytes.
The combined scope contains 236 native bytes and four new source bodies.
The earlier 86 functions and 84 storage owners retain their compiled maps.
Forty-two method tables remain unresolved. The new receiver views add no storage owners.

The first callback keeps the random value in the extended x87 format until integer conversion.
Its dedicated compiler rule follows the existing random-uniform rule. All earlier one hundred source-property blocks remain unchanged.
One new metadata block marks the generated object. No project build or target execution occurred.
Ten private compilations succeeded without rejected objects or compiler failures.

Five instruction streams and a separate scalar description pass 5878 modeled returns and 864 entered low-address prefixes each.
These counts include a separately qualified floating-point region. They do not describe full floating-point instruction execution.
The floating-point proof checks the actual integer load, both multiplications, control-word changes, integer conversion, and control-word restoration.
It proves equal integer results under normal x87 conditions. Pending unmasked exceptions and saved processor contexts remain unqualified.

This checkpoint requires an empty x87 stack and masked exceptions at the normal boundary.

## CRT memory move

`crt_move_006c5390` at `006C5390` and `crt_move_006d3fa0` at `006D3FA0` use C++. They copy bytes in either direction, return the destination, and clear the direction flag before return.
`check_crt_move` compares both routines with `memmove` across four alignments, overlap offsets from -64 through 64, and lengths from 0 through 128. Native evidence is in `.local/core/crt-move-readable-v1`.

The native conversion also writes zero to EDX. The compiled conversion omits that write.
Separate native and compiled helper evidence closes meaningful incoming-register use along the canonical initialized model route.
Arbitrary method-table mutation remains outside this proof. The genuine model operations remain dependencies, without replacement stubs.
The advance callback retains the protected-value checks inside its model dependency.

The selected private stack interval extends from 80 bytes below entry through the return address.
The original argument remains public. Low-address prefixes include the entered mathematical access, without fault or unwind credit.
The final seventeen-byte callback matches native bytes in both configurations.
Full game initialization, the complete method tables, remaining callbacks, and final component integration remain unfinished.

Evidence: `.local/core/garage-state-callbacks-readable-v1/evidence.json`.

## Earlier vehicle auxiliary control recovery

Main `00521EE0..00521F85` contains 166 bytes. The receiver view supplies no complete class layout or method table.
The function first reads the model pointer. A null model returns zero without reading the enabled argument.
Otherwise, it reads the original argument byte and the model index in native order.

The renderer diagnostic at `006C75A5` uses the Main stream lock and format routine. Decimal output at `006CBCC3` trims zeros without losing the exponent. The Win32 Release check uses the existing format cases and verifies the pipe output and buffer cleanup. Evidence is `.local/main-build/crt-diagnostic-native.txt`.
Decimal insertion at `006CBC69` and digit conversion at `006D7000` also use C++. Release checks cover fixed and exponent output, alternate decimal separators, and the returned digit record.
The byte flush at `006CC4AC` also uses C++. The Win32 check covers switching from read to write, buffer allocation, and the queued byte when a pipe write fails.

The first setter uses `00C08874 + index * 812`.
The function then reads the model pointer and index again before the second setter.
The second bank reuses `model_aux_records_00b32e20` at offset `CC`. No duplicate storage owner was added.
Both calls retain the captured enabled predicate. The complete return word is the second setter's input address.

Main `005F5F90..005F5F9E` contains fifteen bytes.
Its C++ body writes zero at offset `1A0` and returns the complete input address.
Both actual configurations match every native byte for this provider.
The existing setter writes one at the same offset. Its current body contains thirty Debug bytes and fifteen Release bytes.

Five composed instruction streams and a separate scalar description complete 280 cases and enter forty low-address prefixes each.
Every decoded instruction is reached. These cases include argument-home aliases and first writes that change later model or index reads.
The selected private and control region occupies `S-28..S+3`. The original enabled byte at `S+4` remains public.

Prefixes receive no return, fault, or unwind credit. General volatile-register, returned-flag, and physical-frame equality remain unqualified.

All eighty-four earlier startup functions and eighty-four storage owners retain their complete maps.
The forty-two method tables remain genuine unresolved dependencies. The new code adds two bodies in the existing source unit and header.
All six private compiler invocations passed. The project settings and all one hundred source-property blocks remain unchanged.

Track scene startup at Main `00572350` and Server `00571E60` clears one pointer in each of 16 rows.
The Release objects keep slot `2716` in both startup tables and write only the original pointer fields.
The session profile reset at `00454D70` clears seven words and keeps slot `895` in both startup tables.
The Release objects write the same fields in the same order as the stock code.
Server vehicle slots 30 to 71 store the original name, ID, and method table address in that order.
The Release object matches all 42 records. Their Server method tables still need source.
Both Release objects keep slots `2406` and `3473`. The first sets the damage scale to one. The second reads a live word and copies it into the previous slot.
Slots `2636`, `2844`, and `2845` publish the series count and reset two model pools. Both Release objects match every write and keep the three slots in order. Evidence is `.local/main-build/crt-startup-pool-writes.txt`.
Slots `2133`, `2136`, and `2137` set up the master and two driver timers. Both Release objects match their rates, labels, and callbacks. The two mechanical timers still need source.

The complete 166-byte extent includes the three-byte return at `00521F83..00521F85`.
An earlier 164-byte analysis window omitted its final two operand bytes. That planning window received no recovery credit.
At that checkpoint, the separate 184-byte garage callback group remained unfinished.
Eleven bounded call-site windows record the native contexts, without a complete indirect caller or transitive register proof.

Evidence: `.local/core/vehicle-auxiliary-control-readable-v1/evidence.json`.
No original or recovered target ran. No project configuration, build, link, upload, or commit occurred.

## Earlier garage-state dependency analysis

That earlier analysis left all three garage callbacks unrecovered.
The first target uses the controller address `00BD78F8` and the extended x87 random result.
Initializer `005260F0` publishes the `Stop` name, zero identifier, and table `006F4AB0` at that controller address.
The first observed entry in this table points to `00527B20`, a complete 64-byte callback.

That callback reads an index through vehicle offset `21E8` and reads a word from `0074BB5C + index * 4`.
It then copies four values in the native order. The lookup extent and complete indirect consumers remain unresolved.
Two C++ candidates preserve the copied values but leave different values in ECX and EDX.
Both candidates were withdrawn. The production source and header retain their prior contents.

Auxiliary control `00521EE0` reloads the model pointer and index between two setter calls.
The record stride is 812 bytes. Its second bank reuses `model_aux_records_00b32e20` at offset `CC`.
Calls through `00521EA0` and `00403720` forward its full EAX result.
These routines control auxiliary records. Earlier planning labels that called them vector helpers were incorrect.

Two compiler probes retain the extended random result and use a 64-bit x87 integer conversion.
They omit the native explicit wait instructions and the high-word EDX reload.
Eight private compiler invocations succeeded, including four rejected candidates, two native witnesses, and two probes.
Three owned PDB files were removed after hash recording. No new function or storage owner receives recovery credit.

Evidence: `.local/core/garage-state-dependencies-v1/receipt.json`.
No original or recovered target ran. No project configuration, build, link, upload, or commit occurred.

## Vehicle-state startup publications in readable C++

Forty-two newly supplied startup tails and forty-two initializers cover 1512 native bytes.
Each tail contains five bytes. Each initializer contains thirty-one bytes.
The native CRT slots occupy `0071B078..0071B11C`, with identifiers four through forty-five.
The first pair is `00402F40` and `00402F50`. The last pair is `004036F0` and `00403700`.

Each initializer publishes the name pointer, identifier, and method-table pointer in that order.
The source uses three volatile startup words at offsets four, eight, and zero.
All 1512 actual instruction bytes match the original image and native witnesses in Debug and Release after named address binding.
Each tail retains its direct jump. The functions add no call, hidden helper, register transport, or automatic CRT registration.

The named states include garage and pit states, warmup, practice, qualifying, towing, recovery, pace-car states, starting, caution, cruising, defending, and attacking.
The complete identifier, name, object, table, callback, and slot mapping remains in the private native plan.
Forty-two descriptor storage views contain 504 bytes. Forty-two writable name arrays contain 624 bytes, including their terminators.
All eighty-four owners retain exact initial bytes and read/write permissions. Their native and current intervals remain distinct from each other and earlier arithmetic owners.

Each descriptor starts with three zero words. The native zeros are file-backed, while current COFF uses uninitialized storage.
The twelve-byte representation covers the three published words. Complete class layout, larger borrowed views, table extent, and method ABI remain separate recovery work.
The forty-two method-table symbols remain genuine unresolved external dependencies. No table definition or provider implementation receives recovery credit here.

Four private compiler invocations passed on their first attempt. They produce four current objects and no rejected or probe objects.
Two owned PDB paths were removed after hash recording. All eighty-four current functions and eighty-four native witnesses retain complete code and relocation maps.
The actual object contains exactly forty-two undefined external symbols, all named method-table dependencies.
No substitute table bytes, raw numeric address table, or zero-filled implementation was added.

The project adds one code unit, one header, and one source-list line.
All one hundred existing source-property blocks remain unchanged. The new unit disables runtime checks and enables local optimization for its publication functions.
The header fixes the three word offsets and twelve-byte storage view with static assertions.

The initial native CRT prefix now has seventy-one recorded nonzero targets.
The next slot, `0071B120`, points to `004092E0`. The complete 3564-slot initializer owner remains unfinished.
Raw matches for `00403100` and `00403400` cross the bit patterns for doubles seventeen and twenty, followed by zero bytes.
Those matches remain raw data candidates, without a semantic pointer claim.

Instruction identity uses nominal addresses and genuine named operands. Future linked addresses, raw image layout, faults, saved contexts, and broader runtime observers remain unqualified.
No original or recovered code ran. No configuration, project build, link, upload, or commit occurred.

Evidence: `.local/core/vehicle-state-publication-readable-v1/evidence.json`.


## Second startup arithmetic group in readable C++

Fourteen newly supplied startup tails and fourteen initializers cover 392 native bytes.
Their original CRT slots occupy `0071B040..0071B074`. Thirteen initializers contain nineteen bytes, and the geometry initializer contains seventy-five bytes.
Each tail contains five bytes. The source adds twenty-eight address-associated bodies.

| Startup tail | Initializer | CRT pointer slot |
| --- | --- | --- |
| `00402C70` | `00402C80` | `0071B040` |
| `00402CA0` | `00402CB0` | `0071B044` |
| `00402CD0` | `00402CE0` | `0071B048` |
| `00402D00` | `00402D10` | `0071B04C` |
| `00402D30` | `00402D40` | `0071B050` |
| `00402D60` | `00402D70` | `0071B054` |
| `00402D90` | `00402DA0` | `0071B058` |
| `00402DC0` | `00402DD0` | `0071B05C` |
| `00402DF0` | `00402E00` | `0071B060` |
| `00402E20` | `00402E30` | `0071B064` |
| `00402E50` | `00402E60` | `0071B068` |
| `00402E80` | `00402E90` | `0071B06C` |
| `00402EB0` | `00402EC0` | `0071B070` |
| `00402EE0` | `00402EF0` | `0071B074` |

The arithmetic retains native divisions, multiplications, the square, and three linked geometry results.
Both actual configurations match all 392 original instruction bytes after named address binding.
The geometry sequence retains its double subtraction, `FSQRT`, float store, later float reload, and remaining arithmetic widths and order.
Explicit multiplication reads retain the native operand order. Compiler barriers retain the geometry memory epochs.

Thirty earlier functions retain all 408 native bytes and complete relocation maps.
Thirty-nine earlier data owners retain their bytes and permissions.
Eleven new read-only floats and sixteen new writable floats contain 108 bytes. Their initial words and read/write permissions match the original image.
All sixty-six current data owners remain distinct. Writable native zeros are file-backed, while current COFF uses uninitialized storage.

The existing source unit, header, and data unit contain all additions. Both direct header consumers compile against the new declarations.
Twelve private compiler invocations passed on their first attempt. Six owned PDB paths were removed after hash recording.
The source adds no implementation helper, automatic CRT registration, source unit, or project change.
The existing x87 compiler controls remain unchanged.

The original table now has twenty-nine recorded nonzero targets in its initial prefix.
A raw word matching `00402E00` crosses double data at `0074C7E5`. It remains a raw candidate rather than a semantic pointer.

The next target, `00402F40`, starts a separate descriptor family.
Its initializer at `00402F50` writes the `InGarageSlow` name, identifier four, and an eighteen-slot function table at `006E9870`.
That descriptor, its providers, and the full 3564-slot initializer table remain unfinished. No raw-address, zero-filled, or stub table was supplied.

Instruction identity uses genuine named operands at nominal addresses. Future linked addresses, saved x87 pointers, raw image layout, faults, and broader runtime observers remain unqualified.
Shared integer-array constants use MSVC double views. Future compiler or policy changes require fresh instruction checks.
No floating-point simulator or original or recovered code ran. No configuration, project build, link, upload, or commit occurred.

Evidence: `.local/core/startup-second-math-readable-v1/evidence.json`.


## Remaining callbacks in the first startup block

Seven new startup tails and seven initializers cover 216 native bytes.
Their CRT slots complete the first fifteen nonzero entries at `0071B004..0071B03C`.
The next entry points to `00402C70`. The complete initializer table remains absent.

| Startup tail | Initializer | CRT pointer slot | Native body bytes |
| --- | --- | --- | --- |
| `00401520` | `00401530` | `0071B024` | 19 |
| `00401550` | `00401560` | `0071B028` | 19 |
| `00401580` | `00401590` | `0071B02C` | 19 |
| `004015B0` | `004015C0` | `0071B030` | 19 |
| `004015E0` | `004015F0` | `0071B034` | 19 |
| `00401610` | `00401620` | `0071B038` | 75 |
| `00401670` | `00401680` | `0071B03C` | 11 |

The callbacks supply two reciprocals, two angle conversions, a square, three linked geometry calculations, and the selected-model reset.
The geometry initializer retains `FSUBR64`, `FSQRT`, the first float store, the later float reload, and both remaining calculation sequences.
Shared double constants and the selected-model pointer reuse their existing owners.
No precomputed result replaces a native operation.

All 216 new instruction bytes match Debug and Release after named address binding.
The earlier sixteen functions retain all 192 native bytes and complete relocation maps.
Fifteen new data owners retain sixty bytes of initial words and their permissions.
Twenty-four earlier owners retain their bytes and permissions, with no overlapping current owners.

Two initial objects reversed the multiplication operands. Those objects remain historical and rejected for native fidelity.
Explicit reads retain the native operand order. Compiler barriers retain the geometry store and reload epochs.
The existing local floating-point policy remains unchanged. Both direct header consumers compile against the added declarations.

Fourteen private compiler invocations passed. Twelve current objects and two historical objects remain, and seven owned PDB paths were removed after hash recording.
The code adds no automatic CRT registration, helper body, source file, or project change.
The first fifteen recorded slots do not supply the complete 3564-slot table.

Current instruction identity does not establish future linked addresses, saved x87 pointers, raw image layout, faults, or portable compiler behavior.
The shared integer-array constants use MSVC double views. Future compiler or policy changes require fresh instruction checks.
No original or recovered code ran. No project build, configuration, link, upload, or commit occurred.
Evidence: `.local/core/startup-geometry-readable-v1/evidence.json`.


## Startup ratio callbacks in readable C++

Eight newly supplied startup tails and their eight initializers cover 192 native bytes.
Each tail contains five bytes. Each initializer contains nineteen bytes.
These sixteen new address-associated bodies raise the source inventory from 6180 to 6196.
That inventory does not count qualified executable or DLL replacements.

| Startup tail | Ratio initializer | CRT pointer slot |
| --- | --- | --- |
| `004013A0` | `004013B0` | `0071B004` |
| `004013D0` | `004013E0` | `0071B008` |
| `00401400` | `00401410` | `0071B00C` |
| `00401430` | `00401440` | `0071B010` |
| `00401460` | `00401470` | `0071B014` |
| `00401490` | `004014A0` | `0071B018` |
| `004014C0` | `004014D0` | `0071B01C` |
| `004014F0` | `00401500` | `0071B020` |

The existing track-reset initializers at `005A1A70` and `005A1AD0` also use C++.
Their tails at `005A1A60` and `005A1AC0` retain distinct entries. These four existing assembly conversions cover 48 native bytes.
All 240 selected native bytes match both compiled configurations after genuine named address binding.

Each initializer retains the complete `FLD32`, `FDIV32`, `FSTP32`, and `RET` sequence.
Each tail retains its direct jump. General-register transport, conversion spills, and substitute constants receive no current fidelity credit.
The inverse callbacks read the earlier writable ratio when they run. No precomputed division result replaces that read.

The first source policy introduced integer copies, double temporaries, and a local constant pool.
Four successfully compiled objects from that policy remain historical and rejected for native fidelity.
Separate data definitions and local floating-point controls produce the required current x87 instructions.
The code units disable compiler exception, environment, and precision handling locally. Their recorded emitted bytes provide the fidelity evidence.

Fifteen new owners contain sixty bytes. Seven read-only floats retain their exact native words, and eight writable floats start at zero.
Three existing shared constants and two existing track-reset ranges retain their exact read-only bytes.
The writable native words are file-backed. Current COFF uses zero-initialized storage, without a claim of identical raw image layout.
All new owners remain distinct from the nine unchanged data owners in the existing storage unit.

The new data declarations add no dynamic C++ initializer or automatic CRT registration.
The new header has two direct consumers, and both compile against it.
The existing descriptor initializer retains all 176 native bytes. Nine existing storage owners retain their earlier bytes and permissions.

The project adds the new code unit and one scoped source-property line.
That line selects x87 code generation for two core units and the graphics convex-region unit.
The final graphics extension changes no root compilation flags. Its metadata-only projection check retains both the compiled and current project witnesses.
No shared project build or configuration step occurred.

The eight original CRT pointer slots and their direct tail edges remain recorded.
A raw word matching `00401400` also crosses double data at `006ED055`. The audit retains it as a raw candidate.
The full 3564-slot C++ initializer owner remains absent. No partial, zero-filled, or stub table was created.

Twenty-two private compiler invocations passed, producing eighteen current objects and four historical objects.
The native code comparison uses complete instructions and bound operands. No floating-point simulator or runtime test ran.
Future linked addresses, saved x87 instruction and data pointers, raw image layout, loader behavior, faults, and broader runtime observers remain unqualified.
No original or recovered code execution, link, upload, or commit occurred.
Evidence: `.local/core/startup-ratios-readable-v1/evidence.json`.



## CRT descriptor handles and locks in readable C++

The complete handle lookup at `006D7C3F..006D7C80` and handle clear at `006D7BC0..006D7C3E` now use C++.
The lock at `006D7D28..006D7D86` and unlock at `006D7D87..006D7DA8` also use C++.
These four existing assembly conversions cover 322 native bytes. Both existing source units now contain no assembly.
No function, implementation helper, or data owner was added. Headers and CMake remain unchanged.

Lookup and clear retain the unsigned descriptor bound before the signed block index.
All address arithmetic wraps as a DWORD. Packed word views preserve native reads without indexing outside a declared array.
Lookup reads the flag byte before the complete handle. Its full pointer result and invalid-handle value remain strict.

Clear captures the block slot and record offset before any callback.
Only application type one and descriptors zero through two select `SetStdHandle`.
Its result does not control the later clear. The block pointer is read again after the callback.
The final handle clear preserves the native read before the all-ones store. The complete result remains zero or minus one.

Lock captures the initialization record before its first guard read.
A zero guard selects the genuine global lock, then another read of the same captured guard.
Initialization precedes the fresh guard read and wrapping increment. Global unlock follows both initialization paths.
Only then does the provider reread the block pointer for critical-section entry.
Unlock retains its original path without a descriptor bound check.

The error path obtains the errno pointer before writing nine. It then obtains the DOS-error pointer, reads that word, and stores zero.
Aliased error outputs and original argument homes retain this order.
The existing native error-pointer leaves contain nine bytes each and select the genuine TLS offsets eight and twelve.
Their TLS backend remains an ordinary dependency, without new recovery credit.

Native instructions, two assembly baselines, two current configurations, and a separate scalar schedule agree on recorded observations.
Each stream completes 1728 lookup cases, 1728 clear cases, 2016 lock cases, and 672 unlock cases.
Every selected instruction is entered. Full handle and clear results, public access widths and order, nonvolatile registers, and stack restoration remain strict.
Lock and unlock have void interfaces. Their incidental volatile registers and return flags receive no identity claim.

The exact selected private and control union spans entry minus 64 through the complete return word.
Public records below that union and records overlapping argument homes remain in the matrix.
Descriptor 2048 aliases its block-pointer slot with the descriptor-count owner. The model maps the resulting record instead of excluding this alias.
All observed public cells must remain mapped and outside actual private storage.

Callbacks use explicit synthetic mutation schedules. Those schedules establish no actual Windows, TLS, lock-backend, asynchronous, or concurrency behavior.
Helper internal frames and physical private addresses remain unqualified. Debug uses the genuine balanced-stack check and the normal clear-direction contract.
Invalid memory, faults, unwind, and runtime failure remain outside this evidence.

Six unchanged consumer bodies retain all 878 native bytes and named relocation targets in both configurations.
Two compiled existing owners retain 260 loader-zero bytes and writable permissions.
The existing application-type source initializer also matches its native four-byte value. That owner receives no new compiled-object credit.
Raw caller windows outside the six complete maps remain bounded observations. A call or typed helper boundary receives no transitive register-overwrite credit.

Twenty private compiler invocations passed on their first attempts and produced twenty final C++ objects.
Two failed model setup attempts and the earlier successful coverage set remain retained. The broader matrix changed no production source or compiled object.
No project build, link, original or recovered code execution, upload, or commit occurred.
Evidence: `.local/core/crt-descriptor-handles-readable-v1/evidence.json`.



## CRT byte classification and stream buffers in readable C++

The complete byte classifier at `006D7587..006D75B7` now uses C++.
The terminal query at `006D711B..006D7143` and stream-buffer allocator at `006D646F..006D64B2` also use C++.
These three existing assembly conversions cover 158 native bytes. No function, implementation helper, or data owner was added.
Their declarations and CMake settings remain unchanged.

The classifier reads the original character and multibyte-mask homes as bytes.
The multibyte table gate precedes the ordinary mask-home read. A zero mask skips the type-table read.
The mask home is read again after the type-table word. The complete return remains zero or one.

Ten genuine native wrappers forward that complete result. An eleventh wrapper tests it and returns zero or one.

The terminal query compares the complete descriptor and count as unsigned values.
Only a passing descriptor reaches the signed block-index calculation.
The C++ version preserves the wrapped address calculation without indexing outside a declared array.
A fresh block-pointer read precedes the flag-byte read. The complete result remains zero or 64.

The allocator increments the request counter with unsigned wrap before it calls the genuine allocation provider.
It captures the stream argument home only after that call returns. The initial buffer store occurs on both paths.
Success updates the flags and capacity. Failure updates the flags, then selects the embedded two-byte buffer.

Both paths reread the buffer before the remaining-count read and zero store. The final current-pointer store uses that captured buffer.

Native instructions, two assembly baselines, two current configurations, and a separate scalar schedule agree on the recorded observations.
Each stream completes 2112 classifier cases, 772 terminal cases, and 704 allocator cases.
Every selected native and current instruction is entered. Full integer results, public read and write order, nonvolatile registers, and stack restoration remain strict.
The allocator has a void return contract. Its incidental return-register value receives no identity claim.

The selected private frames occupy at most 32 bytes below entry. The complete four-byte return word also remains private and intact.
Public destinations at entry minus 60 and minus 64 remain outside that selected-frame union.
Twelve constructed terminal fixtures overlap private input storage. They receive no completion or entered-prefix credit.

The allocator remains an ordinary opaque helper with explicit synthetic mutation schedules. Its internal frames and real heap effects receive no model coverage.
All public ranges must remain mapped and outside actual private storage for the stated composition contract.

Five existing data owners retain 1035 native bytes, including their loader zero-fill storage and writable permissions.
The genuine lead-byte wrapper retains all seventeen native bytes. The unchanged character-output caller retains all 280 native bytes and relocations.
Three other current consumer units compile against unchanged headers. Their compilation does not establish native fidelity for their complete bodies.

Concrete allocator continuations retain their real loads, tests, and argument reads.
The input refill path reaches the ordinary descriptor-read boundary before a local return-register overwrite.
A call alone receives no register-overwrite credit. Other branches and hidden register observers remain explicitly unqualified.
The genuine Debug stack-check helper uses its recorded balanced-stack success path.

Thirty private compiler invocations passed on their first attempts, producing thirty final C++ snapshots.
Proof-authoring history retains missing imports, a duplicate relocation binding, an invalid private fixture, and two incorrect wrapper assertions.
Those corrections changed no production source or compiled object. No project build, link, original or recovered code execution, upload, or commit occurred.
Evidence: `.local/core/crt-byte-stream-readable-v1/evidence.json`.



## Descriptor loading registrations and CRT dispatch

Four complete registration entries now have C++ bodies at `005BF360`, `005BF370`, `005BF470`, and `005BF480`.
The two forty-byte registration bodies and two five-byte startup tails cover ninety native bytes.
The existing 45-byte CRT dispatcher at `006C7A92..006C7ABE` also uses C++.
These changes add four address-associated bodies and convert one existing assembly body. They add no implementation helper.

Two new registry nodes occupy three 32-bit words each. Their native addresses are `00EE1070` and `00EE1044`.
Their initial zero values come from PE loader zero-fill storage. Two writable 22-byte name arrays preserve the distinct native strings.
The four owners cover 68 native bytes. Function and data placement in a final image remains unqualified.

Each registration writes its name and factory before obtaining the shared loading head.
It reads the previous head, stores that pointer in its node, then publishes its node through the captured head address.
Both startup wrappers retain their direct tail transfers and complete head-pointer results.
All ninety registration bytes match the native instructions and named relocation bindings in both configurations.

The CRT dispatcher captures the optional callback once, then visits the six C initializer slots before the 3564 C++ slots.
Its complete 45 native bytes also match in both configurations.
This retains both argument packets and the original sixteen-byte cleanup. A local optimization setting preserves that native arrangement.
Two earlier dispatcher objects remain historical after the selective refresh.

The existing C initializer owner retains all 24 native bytes and five function relocations.
All four earlier descriptor owners remain unchanged. Eleven existing object-unit functions and six factory/lifetime functions retain their complete code and relocation maps.
Only the existing field-template namespace identifiers receive the documented normalization.
The declaration-only header additions have three direct consumers. All three compile against the updated header.

The existing table walker matches native instructions and a separate scalar schedule across 529 completed cases per configuration.
Each stream also retains one wrapping-cursor prefix, without termination or physical-fault credit.
Checks preserve the original start capture, end-home rereads, callback ordering, future table changes, normal stack cleanup, and nonvolatile registers.
The below-stack table at entry minus 512 remains public. Debug runtime checks use the genuine balanced-stack success contract.

The Main loading-head boundary and its genuine RTS export retain exact six-byte bodies.
The existing CRT entry retains its complete 264 native bytes. Its real LEA instruction defines full EAX before the first subsequent use.
Calls alone receive no register-overwrite credit. Existing helpers and entry code receive no additional recovery credit.

The complete C++ initializer owner remains missing. Its 14,256 native bytes contain 3564 slots and 3563 distinct nonzero callbacks.
The two recovered startup entries belong at `0071E46C` and `0071E470`.
Their bodies, names, and nodes are now provided. Their linkage still requires the complete table and its other targets.

The existing Main head boundary remains a separate object target without consumer links. No component replacement is claimed.

Twenty-six private compiler invocations passed, producing 24 final objects and two historical dispatcher objects.
One strict-warning attempt failed on an unused label in the unchanged native CRT-entry witness.
Its source and log remain retained. Warning suppression applies only to that private assembly witness.

No original or recovered code ran. No project build, link, upload, or commit occurred.
Ordinary callback interfaces, hidden register observers, escaped private pointers, runtime failure, physical faults, and unwind behavior retain their stated limits.
Evidence: `.local/core/background-descriptor-registration-readable-v1/evidence.json`.


## Background descriptor lifetime in readable C++

The factories at `005BF320..005BF350` and `005BF440..005BF46D` now use readable C++.
The archive methods at `005BF3F0..005BF43B` and `005BF570..005BF5D8` also use C++.
The delete methods at `005C13C0..005C13DF` and `005C13F0..005C140F` retain distinct entries.
These six existing assembly conversions cover 340 native bytes. No native function, helper, or data owner was added.

Each factory reads its allocation output only after a nonzero allocator result. A null output returns null without construction.
A nonzero constructor result receives one wrapping DWORD reference-count increment. The complete constructed pointer remains the return value.
The allocator contract writes its output before a successful-path read. Observers of the previous uninitialized private value remain unqualified.

Weekend archive transfers 173 bytes once. Success acquires the service and publishes the captured descriptor.
Failure acquires the service, publishes null, then releases the descriptor.
Session archive transfers three four-byte fields, stopping at the first zero result.
Its failure releases before service acquisition and null publication. Both methods return the complete zero-or-one DWORD.

Both delete methods read the original flag byte before replacing the object table. Only bit zero selects memory release.
The captured object pointer remains the complete return value. Public flag-home overlap retains that read-before-write order.
The source unit now contains no assembly. Four-byte argument cleanup remains intact where required.

Native instructions, current instructions, and a separate scalar schedule match 2206 completed cases per configuration.
Every selected native and current instruction is entered. Fixtures cover high status bits, all flag bytes, counter wrap, aliases, and late helper mutations.
Checks compare public reads, writes, arguments, full EAX results, nonvolatile registers, and stack cleanup.
The allocator output uses a canonical logical cell. Private restore pops, pending arguments, return cells, and physical stack addresses receive no identity claim.

Both compiled descriptor tables retain their exact three native words and relocation targets.
The earlier RTS factory dispatcher and release snapshots retain complete native instructions in both configurations.
The unchanged archive dispatcher also retains its complete native instructions.
Their spans contain 94, 33, and 741 bytes. They receive no additional recovery credit.

Known dynamic routes preserve full pointer or archive results. The release helper overwrites only AL after a delete callback.

Recorded caller ECX and EDX continuations end at fresh definitions or explicit unread branch boundaries.
A branch, call, or return does not establish transitive register deadness. Calls alone receive no overwrite credit.
Hidden register observers and incidental flags beyond those routes remain unqualified.

The earlier audit located factory registrations at `005BF370` and `005BF480`, plus their startup tails.
Their factory-pointer immediates publish into `00EE1078` and `00EE104C`. Those instruction words are not additional table owners.
Those registration bodies and storage owners are now provided by the recovery above. The complete CRT initializer-table owner remains missing.

Eighteen private compiler invocations passed, producing fourteen final objects and four historical consumer snapshots.
The exact earlier consumer sources remain bound separately. One earlier namespace-error attempt remains retained.

The two earlier dispatcher snapshots omit the configured `/Gy-` setting.
Their exact native bytes remain pinned witnesses. They receive no configured-policy or current-production emission claim.
Checker history also retains an incorrect private-pop projection and an incorrect definition-before-branch assertion.
No original or recovered code ran. No project build, link, upload, or commit occurred.

Synthetic helper effects establish no actual backend or concurrency reachability. Private frames, faults, unwind behavior, and complete component replacements remain unqualified.
Evidence: `.local/core/background-snapshot-lifetime-readable-v1/evidence.json`.


## Background archive update and phase dispatch

The complete archive updater at `0059B830..0059BA1A` and phase wrapper at `0059BA20..0059BA3C` now use readable C++.
Two one-byte tree exit callbacks at `0059D4B0` and `0059D4C0` also use C++.
These four existing assembly conversions cover 522 native bytes. No native function or data owner was added.

The updater captures its write flag before directory changes and initialization calls.
The read path alone checks the two later state bytes. Both paths require a nonzero directory-change result.
A packed private packet preserves the archive's `4037` hexadecimal bytes and its adjacent preceding object word.
Six ordered header stores precede 4096 DWORD zero stores and the two genuine tree initializers.
The filename pointer is read after those initializers.

Open and persistent-transfer continuation tests require the complete DWORD value one.
The read loop clears the same adjacent object word before each transfer. An endless sequence of successful transfers remains endless.
The completed read path sets the done byte before closing, then reloads its track pointer.

Comparison and transfer-matching tests consume only the low result byte. Submission tests consume the complete result word.
The context pointer is reloaded before submission.

The write path closes before clearing the receiver. The read path retains its original comparison and submission gates before that clear.
Cleanup rereads the archive's open byte, then frees the hash table and conditionally clears the second tree.
The second count and root receive their ordered zero stores before the first tree is cleared.
The phase wrapper dispatches only phase five. Both existing source units now contain no assembly.

Native instructions, current instructions, and a separate scalar schedule match 1319 completed cases and fifteen entered prefixes per configuration.
Every updater and wrapper instruction is entered across root fixtures and a separate decoded initializer check.
That check executes all eleven loop nodes and all 4096 ordered zero stores in each configuration.
The root comparisons use its proven ordered-range summary. They claim no fault prefix within that range.

Packet field reads and writes use canonical relative addresses, including cells changed by helper calls.
Uninitialized, unexposed stack residue receives no identity claim. Return cells, pending calls, and other implementation locals remain private.
Fixtures include all write-flag bytes, high result bits, public argument aliases, late filenames, changed contexts, and synthetic interface mutations.
Synthetic changes establish no real backend, callback, asynchronous, or concurrency reachability.

The updater emits 911 bytes and the phase wrapper emits thirty bytes in both configurations.
The unchanged 214-byte snapshot writer retains its full instruction and relocation map.
The two empty callbacks emit RET-zero instructions, preserving all registers, flags, and zero-argument cleanup while retaining distinct symbols.
Existing lifecycle bodies remain unchanged after only their two field-template namespace identifiers receive the documented normalization.
Original RTS imports receive only the genuine named-export thunk normalization.

Caller checks follow the original phase, outer update, and sleep routes.
The original server query contains a full EAX definition. Current callers confine their rebuilt boolean query results to defined low-byte lanes.
Calls alone receive no overwrite credit. Critical-section APIs retain ordinary stack-argument and hidden-register limits.

The original 47-byte stack probe is exact. The compiler probe and retained cookie helper receive only their normal committed-stack and stable-cookie contracts.

Twenty-six private compiler invocations passed, producing 24 final objects and two historical ancestor snapshots.
A forced volatile read also corrects the scheduler sleep dependency's DWORD-before-BYTE order in optimized code.
Only that ancestor pair was refreshed. Its other function bodies remain unchanged.
This limited repair adds no recovered function or native-byte credit and does not qualify the complete scheduler implementation.

Networking later corrected an unused close-list return declaration in a shared header.
The exact earlier header remains bound to these compiler snapshots.
A separate token and object-symbol check finds no consumer in this packet. No current-header recompilation is claimed.

Private frame addresses, physical faults, unwind details, backend internals, hidden register observers, and complete component replacements remain unqualified.
No original or recovered code ran. No project build, link, upload, or commit occurred.
Evidence: `.local/core/background-archive-update-readable-v1/evidence.json`.

## Background snapshot writer and opponent wrapper

The complete writer at `0059BC50..0059BD25` now uses readable C++ for 214 native bytes.
The opponent wrapper at `0048D890..0048D89C` also uses readable C++ for thirteen native bytes.
No native function, private implementation helper, or data owner was added.

The writer creates the track before reading its archive argument.
It captures that archive once, then reuses the actual public argument slot for each persistent-object output.
Track and session creation publish complete pointer words into the receiver before their transfer calls.
Failed transfers reread the corresponding receiver field before release, then clear that field after release.
The session and car paths retain their original early exits.

All 48 car slots retain the two short-circuited flag-byte reads and native stride.
Each accepted slot creates a car, copies its indexed state, writes the captured car pointer into the public slot, and transfers it.
The original car pointer survives mutations of that slot. Failed car transfers release that captured pointer.
Later slots read their flag bytes after earlier calls.

The opponent wrapper reads and writes the actual third argument slot, then forwards the original argument slots through a tail jump.
Both configurations emit its exact thirteen native bytes and relocation target.
This preserves its general registers, flags, stack cleanup, public accesses, and complete reader result without a new calling adapter.
The existing configuration unit now contains no assembly.

The writer emits 385 bytes in each configuration.
Native instructions, emitted instructions, and a separate scalar schedule match 2210 completed cases and sixteen entered prefixes per configuration.
Every one of its 86 native and 123 emitted instructions is entered.
The fixtures include full-width statuses, every car slot, argument-slot aliases, output writes, and synthetic mutation between calls.
Synthetic effects claim no actual backend, callback, asynchronous, or concurrency reachability.

Three original archive calls use the same six-byte import thunk and named RTS export as the current direct calls.
Only those three relative call fields receive that normalization. No literal byte identity or physical import placement is claimed for the writer.
Its two assembly siblings retain their emitted code and relocation maps.
The wrapper's 21 emitted siblings and existing data remain unchanged after the four private filename-helper namespace identifiers receive their documented normalization.

Twenty-five private compiler attempts produced eighteen final objects and four retained probe objects. Three attempts failed before producing objects.
The failures record missing probe definitions, old baseline assembly labels under extra warning checks, and existing support-unit signed-offset warnings.
The final transfer-data support snapshots use the existing default warning level. Other current providers use unsuppressed extra warning checks.
Only the old assembly baseline suppresses its unused-label warning.

Two argument-address probes have an extra ECX definition and receive no exact native register credit.
The accepted formal-slot probes match the final thirteen-byte wrapper exactly.

The sole native writer caller enters the genuine archive closer before it observes the old EAX value.
Owned-file, nonempty-hash, and empty-hash paths contain concrete full EAX definitions. The current closer and hash helper retain concrete overwrites.
The transfer helper's original and current entry paths replace incoming EDX before value use. Calls alone receive no overwrite credit.

The release path uses the ordinary destructor interface with its receiver and deletion flag.
Inherited EDX can reach that dynamic destructor. Its value and hidden register consumers remain unqualified.
The closer also retains named stack-only API boundaries without an incidental EDX equality claim.

The later networking setter declaration changes its return type only.
Root include closures and emitted symbols contain no use of that setter beyond its declaration.
The earlier compiler header remains an immutable witness. No recompilation against the later header is claimed.

The checks require mapped public storage disjoint from private implementation frames, return words, and pending arguments, with a clear direction flag.
Factory, archive, copy, and release helpers remain genuine named dependencies. Their backend behavior receives no new recovery credit.
Private addresses, physical faults, unwind, hidden register observers, concurrency, and complete component replacements remain unqualified.

No original or recovered code ran. No project build, link, upload, or commit occurred.
Evidence: `.local/core/background-snapshot-write-readable-v1/evidence.json`.

## Background filename builders

The complete builders at `0059C990..0059CA89` and `0059CA90..0059CB89` now use readable C++ for 500 native bytes.
No native function or data owner was added. Four private C++ helpers express their shared scans and copies, without native-function credit.

Both builders capture the directory and filename pointers before clearing their first bytes.
The profile query follows those stores. A null profile skips the directory capacity read.
The directory test compares the NUL-inclusive profile byte count plus seven with capacity minus one, using wrapped DWORD arithmetic and signed comparisons.
Accepted profiles retain the prefix copy, profile rescan, directory rescan, and forward DWORD/BYTE append in that order.

The path pointer is read after directory construction. Its byte scan precedes the filename capacity read.
That guard uses the NUL-inclusive path count plus four, before the category is appended.

The source path copies byte by byte. The separator uses one WORD read and store before the category query receives negative one.
Category and filename rescans precede the counted append. The final extension uses one DWORD followed by one BYTE.

Both literal families retain their separate native addresses and writable data protection.
The code preserves input, output, literal-data, and original argument-slot aliases.
A destructive forward overlap can erase a terminator. Such fixtures receive only an entered prefix, without a termination or fault claim.
The code retains the original capacity tests and read timing.

Eight private Debug and Release compilations passed without failures or superseded objects.
Each builder emits a 49-byte adapter. The four decoded implementation helpers emit 435, 130, 51, and 65 bytes in both configurations.
Sixteen other address-associated bodies and the existing eight-byte parse table remain unchanged.

Per builder and configuration, native instructions, emitted helper graphs, and a separate scalar schedule match 377 ordinary and eight synthetic interference cases.
Another 44 entered prefixes match. Destructive-overlap prefixes stop after 2048 events.
All 212 native and 273 emitted instructions are entered across the two roots and their shared helper graphs.
Synthetic query-boundary argument writes claim no actual backend, callback, asynchronous, or concurrency reachability.

The scan helper retains the native initial counter of `FFFFFFFF`.
After n reads, its remaining counter is `FFFFFFFF-n`, its source advances by n bytes modulo 32 bits, and its result is n.
The loop exits on the first zero byte or counter exhaustion. Exhaustion uses a static arithmetic invariant, without a completed four-billion-read fixture.

Eight native and four compiled preparer routes establish unused EAX residue.
Four routes enter the genuine six-byte RTS home-directory getter, whose full MOV replaces EAX before use. Calls alone are not treated as replacement.
The unchanged profile jump, wrapper, and query match their complete five-byte, fourteen-byte, and 52-byte native bodies.

The checks require mapped observed storage disjoint from private implementation frames and pending arguments, with a clear direction flag.
Profile and category calls remain genuine named interfaces. Their transitive path formatting and backend reachability receive no new recovery credit.
Private addresses, physical faults, unwind, hidden register observers, dynamic import topology, and complete component replacements remain unqualified.
Evidence: `.local/core/background-name-builders-readable-v1/evidence.json`.

## Background driver refresh

The complete 692-byte provider at `00574020..005742D3` now uses readable C++ in the existing background configuration unit.
No function or data owner was added.

The routine captures the record and initial model index before either phase query.
It writes the phase result into its actual public input slot. The request result stays private.
The initial index selects a client record with the native 206-byte stride.
Active and serial checks precede three ordered descriptor comparisons. Changed descriptors retain their original flag reads and byte stores.

Both paths copy 175 bytes forward as 43 DWORDs, one WORD, and one BYTE.
This preserves the native behavior when source and destination overlap.
The routine then reloads the model index, looks up the model, reads the public phase slot, and publishes the record's active byte.
The held phase controls later gates even when callbacks change the public slot.

The matched path retains selected-model, phase, and request gates before its two virtual refresh calls.
The unmatched path retains conditional client reset, unconditional recorded-model reset, and ordered flag publication.
Virtual targets retain their original table reads and complete receiver words.
Context validation, state, and mode checks each reload the context pointer at the native point.
The final copy uses the model returned for the earlier index and a fresh index for its other arguments.
Client byte six and the two global flags retain their final store order.

Private compilation produced twelve final objects from fifteen attempts.
One namespace error failed before producing an object. Two earlier support objects remain archived after the networking helper unit changed.
Only those two support objects were refreshed. The driver provider's instruction graphs stayed identical, and their original model inputs remain archived.
Seventeen sibling bodies and the existing parse table remain unchanged.

Each configuration passes 2033 ordinary completed cases and 144 synthetic interference cases against native instructions and a separate scalar schedule.
Another 38 entered prefixes receive no completion claim. Every native and emitted provider instruction is entered.
Synthetic writes at pure query boundaries test read timing, without claiming real callback or concurrent reachability.

Four native return routes and the actual compiled caller establish unused EAX residue.
One route carries upper word bits through two genuine ten-byte setters that read only their argument byte.
A later full MOV replaces EAX before any value use. Calls alone do not establish that replacement.
The complete 198-byte copy helper reads only three public argument slots. Its fourth pending native word remains private transport.

The checks require mapped public storage disjoint from private frames and pending argument packets, with a clear direction flag.
Named helper and virtual effects remain opaque projections. Private addresses, faults, unwind, hidden register observers, backend reachability, and final image topology remain unqualified.
Evidence: `.local/core/background-driver-refresh-readable-v1/evidence.json`.

## Background weekend, result, and opponent readers

Three existing assembly providers now use readable C++ for 294 native bytes.
Their complete spans are `0056E700..0056E77D`, `0059CD30..0059CD7C`, and `0048D900..0048D95A`.
No function or data owner was added.

The weekend reader captures its file word before peek overwrites that actual public argument slot with the tag.
Peek must return exactly one. The reader then checks the tag, version zero, and length 173 in order.
It captures the destination afterward, writes bytes 171 and 172, and calls the genuine chunk reader with the earlier file word.
Chunk success uses the complete nonzero status word.

The result reader captures its header before reading the signed count.
For a positive count, it captures the destination and file once. Each iteration rereads the public limit before its grid callback.
Successful callbacks precede the live header count reload, index increment, and wrapped 4180-byte destination advance.
A zero or negative initial count skips destination, file, and limit reads.

The opponent reader captures count before file and advances counted records by the native 521-byte stride.
It reads only the optional flag byte, after all counted callbacks. Callback changes to that public byte remain visible.
The thirteen-byte tail wrapper keeps its original public DWORD read and write. It receives no conversion credit here.

Private Debug and Release compilation produced ten final objects without compiler failures or rejected objects.
Both configurations emit 179-byte, 199-byte, and 173-byte providers. Fifteen sibling bodies and the existing eight-byte parse table remain unchanged.
All three baseline bodies match the complete native spans after genuine Main import aliases resolve.
The unchanged peek and chunk helpers match their complete 100-byte and 166-byte native bodies.

Each configuration passes 1499 completed provider cases and 23 entered prefixes against native instructions and separate scalar schedules.
The unchanged tail wrapper adds 312 completed cases and eight prefixes. Every native and emitted root instruction is entered.
Cases include high-bit statuses, signed limits, callback changes, public argument aliases, wrapped destinations, and partial peek publication on failure.
Large or growing count prefixes stop after 200 events and receive no completion claim.

The real grid helper discards its EDX input. Its emitted private entry spill has no reader or escaping address.
These checks qualify named interfaces and mapped public storage disjoint from private frames and pending arguments.
Private scalar outputs retain logical roles, without physical frame identity or backend reachability credit.
Faults, runtime failures, asynchronous writes, concurrency, incidental registers, import topology, and complete component replacements remain unqualified.
Evidence: `.local/core/background-reader-chain-readable-v1/evidence.json`.

## Named background file requests

Three existing providers now use readable C++ for 558 native bytes.
Their complete spans are `0059C7D0..0059C81A`, `0059C820..0059C86A`, and `0059C630..0059C7C7`.
No native function or permanent data owner was added.

Both preparers capture the original path home before calling their genuine name builder.
Each private request contains a status DWORD, two 64-byte names, and a configuration pointer, totaling 136 bytes.
The directory, filename, and configuration offsets are four, 68, and 132. The configuration lies 128 bytes after the directory.

The status remains uninitialized until normal callback publication. Both functions return the complete published word.
These are logical field roles and relative bounds, without physical frame identity.

The action obtains the home directory and tests the first directory change before reading its second public home.
It captures that packet pointer only after the first success.
Later directory changes and file opening retain their original gates. Failed opening skips file cleanup.
Opening uses the genuine global fileOpenRead import, preserving the earlier correction from the distinct library-file API.
The file cell remains volatile and is reread before each reader and close call.

Header, weekend, driver, player, opponent, and result reads retain their original order and complete nonzero tests.
The driver count precedes the player destination calculation, whose 175-byte stride retains DWORD wrapping.
Optional and player counts retain separate ordered reads.
The result destination reads packet+128 after the file capture. The final publication rereads that pointer after all global stores.

The native opponent argument changes only CL before pushing its full word.
Its other 24 bits are not invented as a result contract.
The complete 13-byte wrapper only transports that word. The complete 91-byte consumer reads its flag BYTE at `0048D930`.
A complete control-flow taint check proves that the upper 24 bits reach no semantic read before full status definitions.
Native and current leaf prefixes define EAX and ECX before consuming inherited values.

This permits only a low-BYTE observation at that genuine named boundary under disjoint private argument transport.
Standalone wrapper home effects, pending-frame observers, and transitive backend reachability receive no new credit.
The caller's other arguments retain their complete words.

Successful reads preserve both flag and optional-count captures before ordered publication.
The source writes the optional count, sets flag bit `0x800`, copies configuration and player counts, then writes the late destination.
A failed first final close follows the native failure label and closes again through a fresh file-cell read.
The action reads its first public output home only after these callbacks and writes zero or one.
The action keeps its canonical void interface.

Twelve final private C++ objects cover Debug and Release.
Thirteen compiler invocations include twelve successes and one initial file-handle type error before object production.
The corrected source distinguishes global import handles from the existing opaque core close-handle type.
The rejected source, initial header map, and diagnostic remain retained. No earlier object was produced or superseded.

The emitted preparers each contain 138 bytes. The action contains 719 bytes in both configurations.

Both complete 75-byte preparer baselines match native bytes.
The existing corrected action baseline has 409 bytes for the canonical 408-byte native schedule, including the genuine import identity.
Both complete 250-byte name builders and the 13-byte and 91-byte opponent consumers remain native-exact anchors.
Fifteen siblings and three complete task units retain code and relocation identity. The existing eight-byte driver table also remains unchanged.

Static graphs agree with independent scalar schedules for 680 completed cases per configuration.
These comprise 214 file requests, 182 replay requests, and 284 direct actions.
Forty-three API-entry prefixes compare entered effects without completion claims. Every native and emitted provider instruction is entered.
Twelve concrete original and current callback-return routes bind action EAX deadness.
The normal request projection executes the decoded action once and requires output publication.

Name building, directory changes, file operations, and existing readers retain ordinary named argument, result, output, and mutation contracts.
Their backend bodies, path formatting, file-system reachability, scheduler globals, thread topology, and physical private pointers remain unqualified.
Original Main import topology and current bridges remain distinct. Retained cookie and stack checks cover normal-success prefixes only.
Faults, unwind, runtime failure, incidental registers and flags, asynchronous effects, concurrency, and arbitrary dynamic consumers remain unqualified.
No project build, link, target execution, upload, or commit occurred.

Local evidence is `.local/core/background-file-action-readable-v1/evidence.json`.

## Driver-list loading and parse table

Three existing providers now use readable C++ for 424 native bytes.
Their complete spans are `00575050..005750C8`, `005750D0..00575136`, and `00575140..00575207`.
One typed eight-byte parse-table owner now supplies `0074F620..0074F627`. No native function was added.

The list reader captures destination, capacity, and file homes before the background predicate.
Its bounded four-DWORD packet starts with a zero count. Both dispatch routes publish status through the actual second public home.
After dispatch, the reader captures the current first output home before reading its private count.
It publishes that count, then rereads the second public home for the complete return word.
Output aliases retain that order.

The action captures its second home as the packet pointer before reading packet+12 for the file.
Peek receives the actual second home as its tag output, replacing the original packet word there.
A nonzero peek result and tag `0x44524C53` permit parsing through the captured packet pointer.
The file word at packet+12 is read again before parsing.
The action reads its first output home after the backend calls and publishes zero or one.

The chunk reader captures its file before header loading. Header outputs overwrite the actual second, third, and fourth public homes.
A nonzero header result, tag `0x44524E54`, and length 175 permit the exact read.
The complete read result uses a nonzero test. The record's signed index must lie from zero through 47.
The packet home is captured afterward, followed by ordered count and capacity reads and the signed capacity gate.

The destination base is read after that gate. Its record offset uses wrapped DWORD arithmetic.
Copying retains 43 DWORD writes, one WORD write, and one BYTE write.
The packet count is read again after the copy, incremented with wrapping, and published.
The complete chunk return is zero or one. The clear direction flag is an explicit ABI condition.

The original parse call supplies count one. Its complete writable entry contains tag `0x44524E54` and callback `00575140`.
Both current objects supply eight initialized bytes, a callback relocation at offset four, writable storage, and sufficient alignment.
No dynamic initializer exists. The former borrowed view remains an unused declaration without another storage definition.

One native operand references the table base. No base-plus-four operand or export references its interior.
The larger containing allocation, neighboring bytes, final address, and component link remain unqualified.

Fourteen final private C++ objects cover both configurations.
Sixteen compiler invocations succeeded, including two selective owner refreshes. Two initial actual objects and their source remain archived before the table addition.
The three emitted providers contain 263, 191, and 535 bytes in both configurations.
All 424 baseline bytes match after genuine Main import identities bind the original RTS thunks.
Fifteen siblings and four complete support units retain code and relocation identity.

The unchanged file action retains its earlier fileOpenRead correction and accepted 409-byte current body for the canonical 408-byte native schedule.
Complete RTS peek, header, parse, and dispatch anchors match 100, 75, 282, and 162 native bytes.
Original Main import topology and current direct RTS source calls remain distinct.

Static graphs agree with independent scalar schedules for 1282 completed cases per configuration.
These comprise 294 list returns, 326 action returns, and 662 chunk returns. Eight API-entry prefixes compare entered effects without completion claims.
Every native and emitted provider instruction is entered.
Fifteen synthetic copies into private stack storage are explicitly excluded from the stated disjoint-storage domain.
Twelve original and current action-return routes provide bounded EAX deadness evidence.

The normal request projection executes the decoded action once. It does not prove scheduler globals, thread topology, or private packet residence.
Peek, header, read, and parse use ordinary argument, result, output, and mutation projections.
The parse projection supplies no transitive chunk-dispatch credit. Stable-cookie and balanced-stack checks qualify retained normal-success prefixes only.

Faults, unwind, runtime failures, asynchronous writes, concurrency, incidental registers and flags, and arbitrary dynamic consumers remain unqualified.
No project build, link, target execution, upload, or commit occurred.

Local evidence is `.local/core/background-driver-read-readable-v1/evidence.json`.

## Background transfer and driver refresh

Two existing providers now use readable C++ for 208 native bytes.
Their complete spans are `005BC0F0..005BC191` and `0059CE80..0059CEAD`.
Both declarations now return a complete DWORD, matching the defined native EAX carrier.
No native function or storage owner was added.

The transfer captures its original input pointer before selecting file or replay preparation from the BYTE at offset `0x100`.
It always refreshes driver records after preparation.
A preparation result other than exactly one returns the refresh result.
Successful preparation queries the current context and selects local mode only when the result equals one.
Both publishers write their size through the transfer's actual original input home.
The payload capture precedes the late size and current-context reads, followed by submission with code eleven or twelve.

The refresh loop tests the initial count as a signed DWORD and retains the complete word on an immediate return.
Each callback receives the current record address. The loop then reloads the live count, increments its index, and advances by 175 bytes.
Index and address arithmetic retain DWORD wrapping. Continuation uses the native signed comparison.
The returned word is the final count, including count changes made by callbacks.

Six private C++ compilations succeed across Debug and Release.
The transfer and refresh emit 258 and 91 bytes in both configurations.
Both complete native baselines match after relocation binding. Sixteen sibling bodies and the complete publisher unit retain their code and relocation targets.

The unchanged file and replay preparers each match 75 native bytes. The unchanged driver callback matches 692 native bytes.
The shared header changes exactly two return declarations.

Static native and current graphs agree with independent scalar schedules for 946 completed cases per configuration.
These comprise 893 transfer returns and 53 direct refresh returns, with complete EAX comparisons.
The transfer checks compose both complete publishers. Every native and current graph instruction is entered.
Five API-entry prefixes and two eight-driver growing-count prefixes compare ordered effects without completion claims.
No production loop guard was added.

The raw scan finds one call to refresh, inside the transfer, and no direct transfer call.
The bounded native word at `00752684` contains `005BC0F0`. Its enclosing table and transitive dispatcher remain unqualified.
The source scan finds only the declarations, definitions, and transfer-to-refresh call.
Public homes and global effects remain strict. Nested argument transport and private output cells retain logical ABI roles.

Preparation, driver callback, mode query, and submission use ordinary argument, result, and mutation summaries.
Their backend reachability, physical private frames, faults, unwind, asynchronous writes, and dynamic consumers remain unqualified.
The earlier publisher checkpoint remains historical where its complete header or caller-unit hashes differ from this change.
No project build, link, game execution, recovered function execution, upload, or commit occurred.

Local evidence is `.local/core/background-transfer-readable-v1/evidence.json`.

## Background packet publication

Two existing publishers now use readable C++ for 168 native bytes.
Their complete spans are `0059CDD0..0059CE3E` and `0059CE40..0059CE78`.
Both retain their existing void declarations and plain returns.

The local publisher preserves four input reads, seven ordered header stores, and both late output-home captures.
Its first output home is read before the third header-word store.
Its second output home is read after that store and before the three pointer-word stores.
It publishes the header pointer before writing the fixed size of 28 bytes.
The remote publisher writes its payload pointer before reading either count or the size-output home.
Its size arithmetic retains DWORD wrapping.

The same source unit now supplies one typed seven-DWORD header object for `00DA3850..00DA386B`.
The fixed published size and complete native stores establish this bounded 28-byte packet.
The original writable data section places it beyond raw bytes and within virtual size, so its initial bytes are zero.
Both compiled objects supply 28 zero-initialized bytes, writable storage, sufficient alignment, and no dynamic initializer.
The seven former borrowed field names have declarations without additional storage definitions.
The larger native containing allocation, neighboring fields, original address placement, and final image link remain unqualified.

Six private C++ compilations succeed across Debug and Release.
The publishers emit 243 and 111 bytes in both configurations.
Both complete native baselines and the genuine 162-byte transfer caller match after relocation binding.
Eight sibling bodies retain identical code and relocation targets. The compiled caller unit also retains its accepted complete function bodies.

Conservative local include hashes match before and after compilation. No compiler preprocessing trace is claimed.

Static native and current graphs pass 4362 completed cases per configuration against independent scalar schedules.
These include 2046 cases for each publisher and 270 composed calls through the genuine transfer caller.
Five API-entry prefixes per configuration compare entered public effects without completion claims.
Every native and emitted graph instruction is entered.
Global and public-home reads, overlapping output stores, count wrapping, and the caller's original home overwrite remain observable.
The composed caller also retains its full EAX carrier through ordinary preparation, refresh, mode, and submit summaries.

Six original and current caller ledgers show concrete overwrites of EAX, ECX, and EDX after the publisher calls.
They justify the canonical void boundary without claiming raw publisher register identity or transitive incidental-state closure.
The raw scan finds exactly the two known direct sites and no publisher address words.
The header's eight direct address operands occur in its publisher, with no native packet export observed.

The named backend functions remain opaque ordinary API boundaries. Synthetic mutations do not prove backend reachability or physical mappings.
Private frames, pending packet residence, faults, unwind context, concurrency, computed consumers, and complete component boundaries remain unqualified.
Evidence remains in `.local/core/background-publish-readable-v1/evidence.json`.
No shared header, CMake rule, project build, link, original or recovered function execution, upload, or commit changes in this recovery.

## Background header and player-record reads

Three existing providers now use readable C++ for 188 native bytes.
Their complete spans are `0059CBC0..0059CBE1`, `0059CC60..0059CCD4`, and `00595190..005951B4`.
Both leaf readers capture the file before the destination and convert the complete PIFF status into zero or one.
The player loop captures its header once and retains signed count and limit comparisons.

The loop captures its record base and limit only after a positive initial count.
Each successful record read precedes a fresh header-count read, index increment, and wrapped 520-byte pointer advance.
The file remains a late public-home read for each call.
The optional final record reads the file before a fresh original record base and computes its address from the retained index.
No extra count bound or termination guard enters the source.

Eight successful private C++ invocations produce six final objects and two archived earlier provider objects.
The reader bodies emit 101, 289, and 104 bytes in both configurations.
Fourteen sibling functions retain identical code and relocation targets.
All three native baselines match after binding the genuine PIFF import identity.
The real 166-byte RTS chunk provider, 91-byte opponent caller, and 77-byte result sibling match native code and bindings.

The caller audit finds and corrects one existing import mismatch in the file action at `0059C630`.
Native `0059C67B` calls `005CFDC2`, whose named import is `fileOpenRead`.
The prior source calls `005CFD0E`, whose different named import is `libfileOpenRead`.
The corrected source uses the genuine `fileOpenRead` import through one local declaration.
Its 409-byte emitted caller retains the original 408-byte caller's instruction schedule after named import and branch binding.
The extra byte comes from the direct indirect-call encoding, without new caller recovery credit.

Static native and current graphs pass 2601 completed cases per configuration against an independent scalar model.
Four additional entered prefixes compare fixed public events and memory, without completion or termination claims.
All 78 native and 160 current root instructions are entered per configuration.
Cases cover signed limits, callback failures, live home and header mutations, wrapped addresses, and output aliases.
The raw audit records seven direct sites and no root-address words.
One additional native caller at `0057ECB6` receives a bounded packet and continuation inspection, without a complete-source or function-span claim.

PIFF effects remain ordinary argument, output, and status summaries. They do not establish backend reachability or physical mappings.
Current direct RTS calls differ from the original Main import topology.
Private frames, incidental registers and flags, faults, unwind behavior, concurrency, transitive callers, and final component boundaries remain unqualified.
Conservative local include hashes are bound before and after compilation. No compiler preprocessing trace is claimed.

Evidence remains in `.local/core/background-player-read-readable-v1/evidence.json`.
No native function, storage owner, shared header, or CMake rule was added.
No project build, link, original or recovered function execution, upload, or commit occurred.

## Filter lifecycle and allocation callback

The existing startup, shutdown, and allocation callback now use readable C++ for 217 native bytes.
Their complete spans are `00469800..00469883`, `004699C0..004699F7`, and `004697B0..004697CC`.
Startup publishes both function pointers before it processes two filter pairs.
It captures each main name before clearing both outputs and reads the exclusion name only after the first successful load.

Failure cleanup reads the exclusion output after the first release, then clears both outputs.
Shutdown retains that same late second-pointer read for each pair.
The allocation callback passes its actual size argument home as the allocation output and reads that home even after failure.
Its complete pointer result masks the output cell with the full nonzero status test.

Thirty private C++ objects compile across Debug and Release, with no failed or superseded objects.
The three complete native baselines, two genuine release helpers, two lifecycle jumps, and one return leaf match after relocation binding.
Six existing writable owners retain their bounded forty native bytes, without new owner or larger extent credit.
Conservative local include hashes match before and after compilation. No preprocessing trace is claimed.

Static native and current instruction checks pass 5976 completed cases per configuration against an independent scalar model.
Three additional API-entry prefixes per configuration compare public events and memory without completion claims.
All root, release-helper, and current bridge instructions are entered.
The existing 254-byte loader remains an opaque boundary with its accepted current objects pinned, without new recovery credit.
The retained `7501C3` runtime prefix qualifies only balanced-stack success. No runtime member was newly extracted.

Startup and shutdown retain their existing void declarations.
Six original and current Main continuation checks show that EAX is overwritten before use after these lifecycle calls.
This proves only that bounded residue property. It does not prove whole Main identity or raw lifecycle EAX equivalence.

Original named allocation and free imports resolve to the same RTS entries as the current source-provider tails.
Those tails retain different import topology. Ordinary allocation and free summaries do not qualify backend behavior or final component boundaries.
Private frames, incidental state, faults, unwind behavior, concurrency, and computed or transitive callers remain unqualified.

Evidence remains in `.local/core/filter-lifecycle-readable-v1/evidence.json`.
No declaration, storage owner, CMake rule, project build, link, or game-code execution changes in this recovery.

## Filter file loading

The existing loader `00469890..0046998D` now uses readable C++ for its complete 254-byte native body.
It captures the original output pointer and path before callbacks and retains the complete zero-or-one result.
File open writes through the actual first argument home. Allocation writes through the actual second argument home.
Later file-handle reads remain live, including aliases between homes, external output, and buffer fields.

Null inputs return without clearing the external output.
Directory or open failure clears the captured output, while nonpositive signed sizes close the file before that clear.
Allocation status masks the returned cell before publication. A failed allocation can therefore retain both native zero stores.
Only an exact read result of one enters decoding. Other read results free the captured buffer before close and output clearing.

Decoding captures the header count once and XORs each byte from offset eight while the signed index remains below that count.
The genuine 16-byte pointer fixer writes buffer plus count into buffer offset eight.
The loader retains the native close order and returns one after success, without new helper recovery credit.

Sixteen private C++ objects compile across Debug and Release. The loader emits 525 Debug bytes and 498 Release bytes.
The complete native baseline, 132-byte startup caller, and 16-byte pointer fixer match after relocation binding.
The existing seven-byte layout-directory owner retains its native values and writable storage, without new owner or extent credit.
Conservative local include hashes match before and after compilation. No preprocessing trace is claimed.

Static graph and scalar checks pass 3,783 completed cases per configuration.
Another 24 cases compare fixed prefixes of 40 public events, without completion claims for those inputs.
All 91 loader instructions and six pointer-fixer instructions are reached.
Both current graphs also include the eight actual bridge bodies, with 192 Debug and 172 Release instructions reached in total.
Public argument-cell writes and duplicate zero stores remain observable.

Original import names resolve to their RTS exports, and current bridge relocations retain those provider identities.
Five current source-provider tails differ from the original Main import jumps. The Debug home getter also retains its own compiled frame.
The size and exact-read jumps match their six native bytes after import-slot binding.
API summaries qualify ordinary argument values and loader effects. They do not qualify backend state, original IAT topology, or complete EXE/DLL boundaries.

The retained `7501C3` stack-check prefix qualifies only balanced-stack success. No runtime member was newly extracted.
Sparse fixtures assume mapped public bytes. Synthetic mutations and wrapped addresses do not prove real backend reachability or physical mappings.
Private frames, incidental state, faults, unwind behavior, concurrency, and computed or transitive callers remain unqualified.

Evidence remains in `.local/core/filter-load-readable-v1/evidence.json`.
No declaration, storage owner, CMake rule, project build, link, or game-code execution changes in this recovery.

## x87 control decoding and masking

Two existing providers now use readable C++ for 168 native bytes.
The decoder covers `006D69A5..006D6A36`, with 146 bytes. The mask wrapper covers `006D6964..006D6979`, with 22 bytes.
The decoder captures its argument once and maps the control-word fields into CRT flags through integer operations.
The wrapper reads the actual mask home before the value home, clears bit 19, and returns the controller's complete DWORD.
Neither declaration changes.

Sixteen private C++ objects compile across Debug and Release.
They include both providers, both native baselines, the real controller, the precision initializer, the existing encoder, and the existing check unit.
The controller's 53 bytes and initializer's 18 bytes match native after relocation binding.
The encoder retains its accepted 207-byte body and bindings in both configurations, without new recovery credit.
Conservative local header hashes match before and after compilation. No compiler preprocessing trace is claimed.

The decoder passes 71,680 static cases per configuration against native and current instruction graphs and an independent bit-map oracle.
These cases include every low-word input with a zero high word, plus 6,144 probes across three high-word patterns.
All 58 native and 67 current instructions are reached. Symbolic equivalence across every 32-bit input remains unproven.

Composed checks pass 3,630 controller cases, 3,630 wrapper cases, and 30 precision-initializer cases per configuration.
They retain ordered public argument reads, the controller's public mask-home overwrite, its late WORD load, and complete merged EAX.
All five native and current graphs are reached. The controller and initializer remain native source bodies.

WAIT assumes normal completion. FNSTCW supplies a synthetic input word, and FLDCW compares only the exact operand word.
Hardware reserved-bit changes, pending exceptions, traps, and later FPU behavior remain unqualified.

The Debug stack-check model uses the retained `7501C3` success prefix under a balanced-stack condition.
No runtime member was newly extracted. Future linked runtime selection and failure paths remain unqualified.
Raw image scans find one direct call per converted provider and no entry-address words.
Private frames, incidental state, faults, concurrency, and computed or transitive callers retain explicit limits.

Evidence remains in `.local/core/x87-decode-control-readable-v1/evidence.json`.
No function, storage owner, header, project build, link, or game-code execution was added by this conversion.

## x87 control encoder

The existing encoder at `006D6A37..006D6ABF` now uses readable C++ for its complete 137-byte native body.
It maps CRT exception, rounding, precision, and infinity flags into an x87 control word through integer operations.
The implementation captures its argument once and returns the complete DWORD without changing its public declaration.

Eight private C++ objects compile across Debug and Release, including baselines, the genuine caller, and the existing check unit.
The caller retains all 53 native bytes after relocation binding.
Its suffix overwrites ECX and does not consume EDX or returned flags.
The image scan finds one direct call at `006D6952` and no entry-address words.
Computed and dynamic callers remain unqualified.

Static checks compare native and current instruction graphs against an independent bit-map oracle.
Each configuration passes 8,192 cases across all 2,048 relevant flag combinations and four ignored-bit patterns.
All 53 native and 67 current instructions are reached. The current body contains 207 bytes in both configurations.
This finite coverage does not prove every 32-bit input through symbolic analysis.
Physical frames, incidental state, faults, timing, concurrency, and complete component behavior remain unqualified.

Evidence remains in `.local/core/x87-encode-readable-v1/evidence.json`.
No new function, storage owner, header, project build, project link, or game-code execution enters this conversion.

## Extended-format conversion

Four complete conversion providers now use readable C++ for 590 native bytes.
The converter reads the native twelve-byte representation. The unpacker writes the native ten-byte representation.
Both bridges retain their full status words. No native function or storage owner was added.

| Native span | Provider | Full EAX result |
| --- | --- | --- |
| `006D6CEF..006D6E5A` | `crt_convert_extended_006d6cef` | Zero, one, or two |
| `006D6E5B..006D6E70` | `crt_extended_to_double_006d6e5b` | Genuine converter status |
| `006D6E71..006D6E86` | `crt_extended_to_float_006d6e71` | Genuine converter status |
| `006D705C..006D7111` | `crt_double_to_extended_006d705c` | Captured destination pointer |

The converter captures its input pointer, then reads the exponent WORD at offset ten.
It publishes the sign into its original first argument home before reading DWORDs at six and two, then the WORD at zero.
It captures the format home afterward.
Both private mantissas retain their distinct identities and complete contents at genuine helper boundaries.
Precision, minimum, shift, bias, and width fields retain their native read order.

Normal conversion retains native rounding and overflow handling.
Subnormal conversion restores the saved mantissa before its shifts and second rounding call.
Final sign capture follows the shift and width reads.
Double output stores its high DWORD before its low DWORD through one captured destination.
Float output stores one DWORD. Other tested safe widths leave output untouched.

The unpacker captures its source before replacing the actual source home with the sign word.
It then reads the raw high and low DWORDs and captures its destination late.
Initial stores publish high before low, while each normalization iteration rereads low and writes low before high.
Only afterward does it reload the live sign home and store the final WORD.
Negative zero becomes zero, matching native behavior.
One declaration now exposes the full destination return instead of void.

The two existing 24-byte format owners at `00760440` and `00760458` now match native writable storage.
Their integer values remain unchanged.
Both definitions and declarations are mutable, replacing earlier read-only const arrays.
Native section flags are `C0000040`, and current COFF flags are `C0300040`.
The only original address references are the two bridge immediates.
No larger owner extent or final image placement is inferred.

Forty-six private C++ compilations pass across Debug and Release.
They cover actual providers, original baselines, all three production caller units, eight genuine helpers, format data, and two existing check units.
All complete baselines and three production caller bodies match native bytes after canonical relocation.
All eight helper function bodies and bindings remain identical to accepted snapshots.
Current provider sizes are 901, 67, 67, and 337 bytes in Debug.
Release sizes are 901, 43, 43, and 337 bytes.

Static comparison passes 21,042 complete calls per configuration.
The twelve composed native and current graphs compare public memory order, helper packets, logical private contents, full EAX, and nonvolatile registers.
Disjoint unpacker cases also match an independent integer oracle for mantissa normalization and exponent packing.
Cases cover both actual descriptors, bounded compatible descriptors, input/output overlap, public-home aliases, writable format output, and synthetic wrapping addresses.
All 220 native, 421 Debug, and 411 Release provider instructions are reached.

Some existing helper negative and cold branches are not reached by these conversion cases.
Their unchanged function bytes retain separate earlier helper proofs and receive no new recovery credit.
The image scan records five direct calls across five regions and no entry pointer words.
Bounded continuation checks find no inherited ECX, EDX, or conditional-flag conflict, with one later ordinary-call boundary left qualified.

Evidence is in `.local/core/extended-conversion-readable-v1`.
The proof assumes normal x86 ABI, clear direction flag, stable public storage, and actual or bounded compatible format descriptors.
Private mantissas use logical identities rather than physical frame addresses.
Unsafe descriptor fields, damaged stacks, cookie or Debug-hook failure, faults, incidental state, timing, concurrency, and complete dynamic closure remain unqualified.
Synthetic address patterns do not prove physical mappings.

No original or recovered function ran. No shared build, link, upload, or commit ran.

## Mantissa rounding and control

Five existing floating-point integer providers now use readable C++ for 534 native bytes.
They retain the native signed division, masked shift counts, live argument homes, word ordering, and complete EAX results.
No native function or storage owner was added.

| Native span | Provider |
| --- | --- |
| `006D6AF5..006D6B3D` | `crt_mantissa_tail_zero_006d6af5` |
| `006D6B3E..006D6B93` | `crt_increment_mantissa_006d6b3e` |
| `006D6B94..006D6C1F` | `crt_round_mantissa_006d6b94` |
| `006D6C62..006D6CEE` | `crt_shift_mantissa_006d6c62` |
| `006D8567..006D85C4` | `crt_add_extended_words_006d8567` |

Tail testing retains two index-home reads before its pointer capture and stops at the first nonzero tested word.
Incrementing captures the pointer between its index reads and propagates the genuine word helper's carry toward lower addresses.
Signed division truncates toward zero. Shift counts retain their low five bits, including negative-index cases.

Rounding replaces the original index home with the selected word address.
It retains genuine tail testing and incrementing, then reloads that live address after the helper calls.
Its mask read and write precede a late pointer-home capture for trailing zero stores.
The complete carry result returns in EAX.

General shifting retains the initial read, AND, and write that clear the live carry home.
Its first pass reads and updates that same home between ordered word transfers.
Its second pass reloads the original pointer home at each iteration, including zeroing branches that still read their destination DWORD.
The full return is the final loaded word or final captured base, as native specifies.
Extended addition captures destination before source and reads each source word before its destination word.
Its genuine helper calls, conditional high-word increments, and final raw carry remain intact.

Two declarations now expose full EAX instead of void. Arguments and stack cleanup remain unchanged.
All three genuine conversion, digit-production, and formatting caller bodies match native bytes after relocation.
The existing 33-byte word-add helper is composed with each provider and receives no new recovery credit.

Thirty successful private compiler invocations produce 28 current C++ objects and two retained superseded objects.
Only the shift unit was refreshed after instruction comparison found its missing carry-home read before zeroing.
Both initial objects and their source remain separate evidence, without current qualification credit.
Current Debug sizes are 159, 234, 308, 298, and 341 bytes.
Current Release sizes are 159, 192, 281, 298, and 311 bytes.

Static comparison passes 52,963 completed cases per configuration.
Nine separate comparisons stop at a fixed public-event limit.
Seven others stop before an indirect data access enters private stack storage.
Their explicit ledger claims no completed return, physical mapping, or fault context.
All 252 native provider instructions, 473 Debug instructions, and 442 Release instructions are reached.
The composed helper's native and current instructions are also reached.

The image-wide scan records twelve direct calls across five regions and no absolute entry words.
Immediate and broader bounded continuation checks find no inherited ECX, EDX, or conditional-flag conflict.
Eleven ordinary-call boundaries retain explicit input-contract limits.
Debug stack-check success uses the pinned compiler helper. No target function ran.

Evidence is in `.local/core/mantissa-control-readable-v1`.
The proof assumes normal x86 ABI, clear entry direction flag, and stable public storage disjoint from private frames.
Synthetic address patterns describe modular schedules rather than physical mappings.
Private frames, incidental state, faults, asynchronous changes, timing, concurrency, and complete transitive or dynamic closure remain unqualified.
No shared build, link, upload, or commit ran.

## Integer helpers for extended floating point

Six existing CRT providers now use readable C++ for 190 native bytes.
They implement word storage, zero testing, carry addition, and one-bit shifts for the floating-point conversion backend.
No native function or storage owner was added.

| Native span | Provider | Full EAX result |
| --- | --- | --- |
| `006D6C20..006D6C3A` | `crt_copy_mantissa_006d6c20` | Captured source address plus twelve |
| `006D6C3B..006D6C46` | `crt_zero_mantissa_006d6c3b` | Zero |
| `006D6C47..006D6C61` | `crt_mantissa_is_zero_006d6c47` | Zero or one |
| `006D8546..006D8566` | `crt_add_mantissa_word_006d8546` | Unsigned carry, zero or one |
| `006D85C5..006D85F2` | `crt_shift_extended_left_006d85c5` | Captured value address |
| `006D85F3..006D861F` | `crt_shift_extended_right_006d85f3` | Captured value address |

Copy captures the source home before the destination home, then copies three DWORDs forward.
Overlapping words retain their native read and write order.
Clear writes three DWORDs in order under the normal clear direction-flag contract.
The zero test stops after its first nonzero word.
Addition captures both values before the output home and returns the complete carry.

Left shift reads low and middle words, writes low, reads high, then writes middle and high.
Right shift reads high and middle, writes middle, reads low, then writes high and low.
Both apply the native 96-bit shifts and return the complete captured address.
Four declarations now expose the native full EAX instead of void.
Arguments, stack cleanup, existing callers, and build rules retain their native interfaces.

Thirty-six private C++ compilations cover actual providers, original baselines, and six genuine floating-point caller units in both configurations.
All six complete baselines match native bytes after relocation.
All six caller bodies also match native bytes and address bindings.
The current provider sizes are 85, 69, 63, 86, 147, and 141 bytes in both configurations.

Static comparison passes 28,704 cases per configuration against independent ordered scalar oracles.
All 91 native instructions and all 203 current instructions are reached in each configuration.
Cases cover every single bit, carry boundaries, unaligned words, forward overlap, argument-home aliases, and synthetic address wrap.
The full EAX, ordered DWORD events, argument cleanup, nonvolatile registers, and clear direction flag match.

The whole-image scan records 24 direct calls across six native regions and no absolute pointer words.
Immediate continuation checks find no inherited ECX, EDX, or flag conflict.
A broader bounded scan reports three conservative flag cases, each resolved by the exact native DEC, POP, and JNE sequence.
Each JNE reads the new ZF from DEC.
Twenty-eight ordinary-call boundaries retain their stated input-contract limits.

Evidence is in `.local/core/mantissa-integer-readable-v1`.
The proof assumes normal x86 ABI and stable mapped public storage disjoint from private frames.
Synthetic wrapping proves modular access schedules and does not prove physical mappings.
Private frames, incidental state, faults, timing, concurrency, and complete transitive or dynamic caller closure remain unqualified.
No original or recovered function ran.
No shared build, link, upload, or commit ran.

## Memory fill and bounded string leaves

Three existing providers now use C++ for 183 native bytes in their original source files.
They are memory fill at `006D5D40`, bounded comparison at `006C4FE0`, and reverse character search at `006C5B20`.
The original public declarations and complete EAX returns remain unchanged.
No native provider, helper, or storage owner was added.

Fill reads count and destination before its zero-count gate.
It reads the fill BYTE only for nonzero count, then retains the native alignment prefix, DWORD stores, and BYTE tail.
The repeated DWORD uses the same four copies of the captured BYTE.
Every return reloads the original destination home, including copies that overwrite that public word.

Bounded comparison reads count first and skips both string homes for zero count.
It scans the first string through its terminator or count limit before reading the second pointer home.
The comparison reads second-string then first-string BYTEs and stops on mismatch.
It rereads both final BYTEs in that same order before returning full minus one, zero, or one from unsigned ordering.

Reverse search captures the initial string pointer and scans forward through its terminator.
Only then does it read the character home's low BYTE.
The backward search includes the terminator and rereads the final candidate before returning its complete pointer or zero.
Native uses STD and CLD internally. The C++ backward traversal preserves the required clear entry and return direction flag.

Eighteen private C++ objects cover current providers, complete native baselines, and three real caller units in Debug and Release.
All 183 baseline bytes match the original image after relocation.
Static checks pass 1,469 fill, 777 comparison, and 93 reverse-search completed cases per configuration.
Five additional projections stop after fixed public event counts and receive no completed-return credit.
All 94 native instructions and every current instruction are reached.
The separate loop argument retains each unsigned pointer, counter, width, and return transition for finite admitted executions.

The native audit decodes nine fill, 32 comparison, and twenty reverse-search sites in 52 anchored regions, with no absolute pointer words.
Immediate checks find no inherited status-flag or explicit ECX/EDX consumption before redefinition or the first control boundary.
They do not establish full transitive or computed register contracts.

Checks require normal x86 calls, clear entry DF, and valid stable mapped storage outside private frames.
Synthetic wrapped-address cases compare modular schedules without physical mapping or fault-context claims.
Private frames, incidental state, timing, asynchronous changes, concurrency, and complete dynamic consumers remain unqualified.
Headers and build policies remain unchanged.
Evidence remains in `.local/core/crt-leaves-readable-v1`. No shared build, link, or target execution occurred.

## Bounded string copy

Main `006C4B00..006C4BFD` now uses C++ for its complete 254-byte `_strncpy` provider in `bounded_copy.cpp`.
One private helper shares the zero-padding logic and receives no native-function credit.
The public declaration, calling convention, and complete pointer return remain unchanged.
No storage owner was added.

The function reads count first. Zero count reads only the original destination home before returning.
Nonzero count captures source before destination and copies leading BYTEs until source alignment.
Each aligned iteration retains two ordered DWORD source reads.
The first read supplies the original wrapped zero detector, and the second supplies the stored word and first-zero masks.
Both reads remain volatile, including when source and destination overlap.

A zero in the alignment prefix pads by BYTE until destination alignment, then by DWORD and BYTE.
A zero in a copied DWORD keeps the current destination alignment for remaining DWORD stores.
The final byte tail uses BYTE stores only.
Every completed return reloads the actual original destination home.
Copies that overwrite this public home therefore retain the native full pointer result.

Twelve private C++ objects cover actual code, the complete native baseline, and four real caller units in Debug and Release.
The baseline matches all 254 native bytes.
Static comparisons pass 4,193 completed-return cases and sixteen large-count prefix checks per configuration.
They reach all 109 native instructions and every current instruction except four range-unreachable Release instructions.
Those four instructions form DWORD padding in a byte tail whose remaining count is at most two.
The separate loop argument retains unsigned count decomposition, strides, masking, padding, and late return reads for finite admitted copies.

The native scan decodes 682 direct sites in 360 anchored regions and finds no absolute pointer words.
Its immediate continuation checks find no inherited status-flag or explicit ECX/EDX consumption before a definition or the first control boundary.
The scan stops at branches, calls, returns, tail transfers, or unavailable catalog edges.
It does not prove complete transitive or computed register contracts.

Checks assume normal x86 calls, clear DF, and valid stable mapped storage outside private frames.
Large-count projections stop after six public stores and give no completed-return credit.
Synthetic wrapped-address checks compare modular schedules without physical page-mapping or fault-context claims.
Private frames, incidental state, timing, asynchronous changes, concurrency, and complete dynamic consumers remain unqualified.
Build policies and headers remain unchanged.

Evidence remains in `.local/core/bounded-copy-readable-v1`. No shared build, link, or target execution occurred.

## Background-state service acquisition and publication

Four existing providers now use C++ for 227 native bytes.
`background_state_acquire.cpp` contains initialization at `0059B690`, acquisition at `0059B7A0`, and snapshot storage at `0059BD50`.
`svcar_descriptor_abi.cpp` contains the complete 97-byte car publisher at `0059BD70`.
No function or storage owner was added.

Initialization retains three BYTE zero stores, eight DWORD zero stores, a self-pointer store, five DWORD zero stores, and another self-pointer store.
The two self-pointers reach offsets `0x13` and `0x27` through fields `0x17` and `0x2B`.
The snapshot words at `0x37` and `0x3B` remain untouched.
Acquisition captures the initial global pointer once and returns cached nonzero values directly.
After allocation, the full status and output pointer gate the genuine initializer, whose complete result is published and returned.
Failure publishes zero, including failure after a callback changes the global slot.

The car publisher performs the original unsigned lower-bound search and final candidate-field read.
It reads the original key home only for a nonempty tree and forwards that home's address to genuine insertion.
The private output pointer also reaches EDX, matching the observed call packet.
The publisher dereferences the full returned cell before producing DWORD zero or one.
Snapshot storage reads the actual original pointer home before writing field `0x37`.
Its sole native archive consumer overwrites incidental EAX before use.

Eighteen final private C++ objects cover actual providers, complete native baselines, existing callers, the current allocator helper, and accepted tree insertion.
The four baselines match all 227 native bytes after relocation.

Other descriptor-unit bodies retain their bytes and relocation bindings. Current insertion objects match the accepted earlier snapshots.
Static comparison covers 12 initializer, 102 acquisition, seven snapshot, and 520 publisher cases per configuration.
All 91 native instructions and every current instruction are reached.
The native audit decodes 21 direct call sites and finds no absolute pointer words.

Checks require normal x86 calls, clear DF, valid mapped storage outside private frames, and successful allocator output publication.
The new private allocator output starts as null, while native saves incoming ECX there.
A failed allocation never reads that word. A successful backend must write it before the caller reads it.
Custom dispatcher closure, arbitrary private aliases, incidental registers and flags, faults, timing, concurrency, and complete computed callers remain unqualified.
The existing `00DACEB0` view still has unresolved storage ownership and receives no new owner credit.

Evidence remains in `.local/core/background-service-readable-v1`. No shared build, link, or target execution occurred.

## Background-car tree insertion

Main `0059CF40..0059D155` now uses C++ for its complete 534-byte insertion provider in `background_car_tree.cpp`.
The earlier assembly entry and private balancing helpers are removed.
The function retains the existing canonical declaration and genuine pool, allocator, and node initializer calls.
No function or storage owner was added.

Allocation uses the original 20-byte node size, count one, name address, and pool offset `0x14`.
Failure reads the actual output home after allocation and publishes the sentinel.
Success reads the actual key home after initialization, stores its first DWORD, and captures another key read before searching.
Unsigned comparisons retain equality on the right branch.
Rotations and recoloring preserve the native parent and child reloads in order.
Completion clears the root color, increments the full count, and publishes the inserted pointer through the late output home.

Six final private C++ objects cover actual code, a complete native baseline, and the real publishing caller in Debug and Release.
The actual provider contains 1,375 and 558 bytes.
Ordered static checks pass 4,453 cases per configuration and reach all 187 native instructions and every current instruction.
Two explicit topology-store probes check inner-rotation relink alternatives. They do not prove concurrent mutation behavior.
An earlier comparison caught an extra child-pointer read, which the final source removes.

The executable scan finds one direct transfer at `0059BDB5` and no absolute pointer words for this provider.
The complete 97-byte publishing caller still matches native bytes after relocation.
Its instruction at `0059BDBA` dereferences the full returned output pointer before testing the sentinel.
The existing header and build rules remain unchanged.

Checks assume normal successful x86 calls and valid finite mapped graphs outside private frames.
Pool, allocation, and initialization summaries check call boundaries and receive no additional backend recovery credit.
Private frames, pending packets, incidental registers and flags, faults, exception context, timing, concurrency, and complete computed caller closure remain unqualified.
No original or recovered function ran. No shared build or link ran.
Evidence remains in `.local/core/background-car-insert-readable-v1`.

## Uniform and scaled normal samples

Main `005F56B0..005F56D2` and `005A4670..005A4685` now use readable C++ for their complete 35-byte and 22-byte bodies.
The uniform provider stays in its existing source file and receives a separate extended-precision object rule.
The scaled normal provider moves into the existing response unit. Its former unit retains the unchanged XOR provider as C++.
No function, adapter, or storage owner was added.

Uniform captures its stream index before calling the genuine integer generator.
It masks the result, makes it odd, publishes the complete DWORD to its actual argument home, and reloads that word.
The emitted `FILD32` and `FMUL64` retain the original arithmetic primitives and ST0 result.
EDX stays intact through the known integer provider, preserving the normal sampler's cached stream.
The current uniform body contains 44 bytes in both configurations.

The scaled normal provider reads its stream first and calls the genuine 121-byte normal sampler.
Only after that call does it read scale and mean from their original public homes.
Its 40-byte current body emits the native `FMUL32` and `FADD32` operations without narrowing the accumulator.
The normal sampler retains its actual logarithm and rejection code. No replacement mathematical model receives recovery credit.

Four current Clang objects and ten private MSVC baseline, retained-provider, and caller objects pass the static checks.
Symbolic graphs compare all raw integer results, arbitrary normal results, ordered public events, call arguments, and both floating-point primitives per leaf.
Standalone uniform needs one available x87 slot. The scaled normal provider needs four slots with its genuine sampler.
The earlier polynomial, response, and XOR code and equivalent relocation bindings remain unchanged.

Native `OR AL` becomes `INC EAX`, and private frame cleanup also changes CPU flags.
The 139-site native uniform audit finds no inherited status-flag consumer before replacement or an established calling-convention boundary.
This does not prove arbitrary transitive or computed flag consumers.
The scaled normal's three known native call sites also discard its incidental EAX before use.

Checks require valid normal storage, masked exceptions, no pending unmasked exception, a stable floating-point environment, and the recorded compiler rules.
Private frames, argument residence, FPU metadata and status, fault context, timing, concurrency, dynamic consumers, and compiler upgrades remain unqualified.
No shared project build, link, or function execution occurred. Evidence remains in `.local/core/session-normal-readable-v1`.

## Integer random-state updates

Main `005F5650..005F566F` and `005F5670..005F56A8` now use readable C++ in their existing seed and integer-generator units.
The complete native spans contain 32 and 57 bytes. Their original export names are `rndSeed` and `rndInt`.
Both functions select stream zero for every unsigned index outside zero and one.
The seed function reads the actual index home before reading and storing the raw seed word.
The generator reads one seed, multiplies by `0019660D`, adds `3C6EF35F`, and stores and returns the complete wrapped DWORD.

Two isolated Clang rules use fixed optimization and an i386 instruction target in both configurations.
The actual seed and generator bodies contain 27 and 42 bytes. Neither body contains floating-point operations, helper calls, or conditional moves.
The generator keeps EDX intact. The native normal sampler relies on that register across two uniform draws.

That checkpoint leaves the uniform and normal providers native, with their 35-byte and 121-byte bodies and original bindings.
The earlier extended-precision compiler rule and other source policies remain unchanged.

Four current provider objects and ten private MSVC baseline, helper, and data objects pass compilation and static checks.
Symbolic seed words retain every input bit. Unsigned multiplication and addition give the native recurrence modulo `2^32`.
The same state transition proves every finite serial sequence by induction.
The two-word seed owner and all existing random constants remain unchanged. No function or storage owner was added.

The native caller audit covers 203 decoded seed, integer, uniform, and normal sites in 70 anchored regions.
Catalog extensions establish decoding without claiming missing function boundaries.
All eleven observed ECX exposure paths use an intact literal stream-zero argument, where native and current residues agree.
Seed EDX checks continue through the genuine uniform provider to an overwrite or an established boundary.
Ordinary call and return boundaries do not prove arbitrary transitive or computed register contracts.

Valid stream indices retain the native EAX, ECX, and EDX results. Invalid indices retain the declared state and integer result contracts.
Invalid-index incidental residues, private frames, flags, faults, concurrency, asynchronous changes, dynamic callers, and compiler upgrades remain unqualified.
The generator's EDX property needs another code-generation check before a compiler upgrade.
No project build, link, or function execution occurred. Evidence remains in `.local/core/random-state-readable-v1`.

## Extended session response

Main `005A3BA0..005A3BD5` now uses readable C++ for its complete 54-byte response function.
The existing Clang object supplies both response and polynomial functions. The normal MSVC source-list entry is removed.
The generated-object path, compiler flags, legacy symbols, and borrowed data views remain unchanged.
No function, adapter, or storage owner was added.

The response captures the first input word before rounding and writing the scaled second input to its actual public home.
An opaque function-pointer call retains that captured polynomial argument. A rejected direct-call probe omitted its argument packet.
Later reads retain the third input, drag factor, rounded second input, first input, and bias order.
The remaining arithmetic stays in x87 without accumulator narrowing.

Both actual configuration objects emit a 110-byte response and the unchanged 102-byte polynomial.
Symbolic checks retain all nine response arithmetic operations and all 18 operations with the genuine polynomial callee.
They compare raw operand graphs, public reads and writes, call arguments, full ST0 results, and earlier x87 entries.
The checks cover entry depths zero through six and every operand bit pattern under the admitted precision and rounding controls.
Two new private compilations use the actual generated-object rule. Eight prior provider and caller objects retain their pinned inputs.

The first word read moves before the initial multiply. Required rounding writes a private word before copying its bits to the public home.
Checks exclude observers of these private intervals and require valid storage, masked exceptions, no pending unmasked exception, and two free x87 slots.
The floating-point environment must remain stable.

Native and current callers discard or overwrite changed EAX and ECX residue before use at their established calling-convention boundaries.
The legacy void declaration remains an assembly-only view of the ST0 result.
Private frames, argument residence, FPU metadata and status, faults, flags, concurrency, arbitrary callers, and compiler upgrades remain unqualified.
No shared build, link, or function execution occurred. Evidence remains in `.local/core/session-response-readable-v1`.

## Extended session polynomial

Main `005A3BE0..005A3BFC` now uses readable C++ for its complete 29-byte polynomial.
An installed Clang compiler produces a separate x86 object with an 80-bit `long double` result in ST0.
That checkpoint leaves the 54-byte response caller under MSVC. The later response conversion above moves it into the same extended object.
The polynomial retains its existing function symbol and borrowed coefficient symbol. No adapter, function, or storage owner was added.

The actual object emits one `FLD32` followed by four `FMUL32` and `FADD32` pairs.
Integer copies retain every input bit before each arithmetic operation. The accumulator has no memory spill or narrower conversion.
Static operand tracing checks identical public reads and arithmetic operations for x87 entry depths zero through seven.
The proof covers all input bit patterns, supported precision controls, and rounding modes through those identical operations.
The rejected strict compiler probe needs extra stack slots and receives no credit.

The isolated CMake rule passes private Debug and Release object generation with the installed Clang 22.1.7 compiler.
Eight additional MSVC compilations cover prior providers, current providers, and both actual caller units.
The new rule requires Clang and fixes this leaf's optimization and floating-point options in both configurations.
All existing source policies remain unchanged. No shared project, archive, executable, or DLL was built or linked.

The original incidental EAX residue changes. The response caller does not read it before returning.
Its configuration caller reaches a void return, and its advancement caller reaches a seed provider that overwrites EAX immediately.
The legacy void declaration remains an assembly-only view of the ST0 result.

Checks require valid storage, masked exceptions, no pending unmasked exception, one free x87 slot, and a stable floating-point environment.
Private frames, FPU instruction and operand addresses, fault context, flags, concurrency, and arbitrary computed callers remain unqualified.
Evidence remains in `.local/core/x87-source-probe-v1`.

## Protected-value getters

Main `005A57F0` and `0054FB50` now use C++ in their existing units, covering 38 and 46 native bytes.
Both getters retain the lock, key-pointer read, encoded-pointer read, encoded-word read, key-word read, and unlock order.
The integer result uses the two captured words, even when Release moves their XOR after unlocking.
The float getter keeps a volatile decoded word and performs its sole `FLD32` after unlocking.
Its declaration now states the native ST0 result as `double`.

Seventeen assembly symbol references now use the corrected declaration directly. No adapter, function, or storage owner was added.
All non-debug assembly section bytes and equivalent relocations remain unchanged after that symbol substitution.
The complete configuration caller unit also retains its code bytes and equivalent dependency bindings.
Only the float getter's existing unit receives IA32 and precise floating-point options.
All earlier source policies remain unchanged.

Ten private C++ compilations and four private assembly compilations cover current providers, prior providers, and actual callers.
Native and emitted static traces compare 864 integer cases and 3,456 float cases per configuration.
Four additional float cases check each frame's late result-word load after an abstract mutation.
These cases do not establish shared private addresses or valid cross-frame aliases.
The float traces cover x87 entry depths zero, one, four, and seven.

The complete native caller audit covers 22 direct sites in three complete function regions.
Two `PUSH ECX` scratch initializers are overwritten by successful `FSTP [ESP]` stores before any read or call.
Their initial values are unused on that path. The integer callers consume the complete DWORD result.
The Debug integer getter's successful stack check retains EAX through the pinned runtime provider.

Checks assume normal MSVC x86 calling conventions, valid storage, masked exceptions, and no pending unmasked exception.
The float getter needs one available x87 stack slot and preserves earlier entries through the identical load primitive.
Private frames, argument residence, FPU metadata, fault context, flags, concurrency, arbitrary backends, and computed callers remain unqualified.
Evidence remains in `.local/core/protected-value-getters-readable-v1`.

## Session-engine construction

Main `005A38B0` now uses C++ throughout its existing 745-byte constructor provider.
The inline integer record and three inline float records retain their allocation, fresh field reads, refill, copy, XOR, and lock order.
The lock calls retain both observed argument words through the existing MSVC x86 call view.
The constructor reads the original public argument word after the preceding record initializers, then publishes the flag before the final integer-record initializer.
Its six final setters retain that same public word and their original literal stores and receiver offsets.

Initializer wrappers `005A33F0` and `005A3640` also use C++. Their native bodies each cover 13 bytes.
These three existing spans cover 771 native bytes. No function or storage owner was added.
The complete engine storage extents and original startup-table owners remain outside this conversion.

Six private Debug/Release compilations cover prior and current constructor units and the actual startup and cleanup caller unit.
Both configurations emit the same constructor, three pure address helpers, and two initializer wrappers.
The entire caller unit retains its code bytes and equivalent dependency bindings.
Static checks compare 64 complete native and emitted constructor traces per configuration, including callback changes to fields and the public argument word.
All 46 backend calls, public reads and writes, and the complete receiver return match under their shared summaries.

Each ignored floating-point result uses a direct `FSTP st(0)`, with no arithmetic or narrower memory store in the constructor.
The third discard occurs before the next public argument store in C++, and after that store in native code.
Checks assume an empty x87 stack, masked exceptions, no pending unmasked exception, normal calling conventions, and valid storage separate from private frames.
Exact FPU-event timing, status, FIP/FDP, private argument residence, arbitrary backend behavior, faults, flags, and concurrency remain unqualified.

The wrappers keep their existing void declarations. Their current emitted epilogues also preserve EAX after construction.
Evidence remains in `.local/core/session-engine-initialize-readable-v1`.

## Protected-integer setter

Main `005A5620` now uses C++ throughout its existing 453-byte setter provider.
The wrapper keeps the actual public input home and reads its pointer again after unlocking.
The body preserves integrity checks, clock-selected key refresh, encoded and check writes, and three separate cell relocations.
Each relocation captures the old cell before lazy initialization, then saves its value before allocation and release.
The final return remains the complete DWORD read through the late input pointer.

The fault loop now tests its captured clock result, as native `005A565B` and `005A5662` require.
The prior C++ body incorrectly reread the public fault word after each write.
A bounded regression records three extra reads in the prior body and none in the native or current body.
This correction adds no function or storage owner.

Ten private Debug/Release compilations cover prior and current providers and all three current caller units.
Static checks compare 1,024 native and emitted control-flow cases per configuration, including aliases, callback mutations, lazy initialization, and relocation.
Both configurations emit the same setter code and preserve its `RET 4` contract and full return word.
Six direct native call sites lie in three complete caller spans.
The existing engine initializer keeps its code bytes, with only the corrected networking XOR return-symbol binding changed.

The clock import resolves through Main `005CFCFC` to RTS `10012F00`, ordinal 316.
The complete 27-byte RTS clock provider and both genuine critical-section import wrappers remain pinned as dependencies.
Checks use abstract clock values and shared opaque pool and lock summaries.
They assume valid storage separate from private frames and normal calling conventions.
Exact instruction timing, private stack residence, arbitrary backend behavior, faults, flags, and concurrency remain unqualified.
Evidence remains in `.local/core/protected-integer-store-readable-v1`.

## Session-engine cleanup and exit registration

Main `005A3410` and `005A3660` now use ordinary C++ calls throughout their existing cleanup unit.
Each complete native body covers 534 bytes, including its final jump to the base cleanup.
The integer record and seven upper float records retain their own ordered key, encoded, and check releases.
Every later field remains a fresh read after the preceding free or lock operation.
The final float, integer, and base cleanup calls keep their original receiver offsets.

Startup wrappers `005A33E0` and `005A3630` each cover 10 bytes.
Exit-registration wrappers `005A3400` and `005A3650` each cover 12 bytes.
They now use C++ calls and preserve the complete registration result after construction returns.
These six existing spans cover 1,112 native bytes. No function or storage owner was added.

Eight private Debug/Release compilations cover prior and current cleanup units, initialization, and the actual CRT registration provider.
Both native cleanup traces match the flattened C++ public reads and calls, including each read's position between backend calls.
Six emitted cleanup and address-helper bodies retain their prior bytes and equivalent dependency bindings.
The four converted wrappers preserve EAX after their final call. Both configurations emit the same code.
Original CRT pointer cells `0071E028` and `0071E02C` reference the startup callbacks.
Their reconstructed table owners and complete engine storage extents remain outside this conversion.

Checks assume normal calling conventions and valid canonical engine storage separate from private stack frames.
The native lock argument remains on the stack until after the next key read. C++ discards it before that read.
Public read and call order matches. Private stack residence, faults, concurrency, incidental machine state, and backend internals remain unqualified.
Evidence remains in `.local/core/session-engine-lifetime-readable-v1`.

## Integer-pool allocation and return contracts

Main `005A5C30` and `005A5CD0` now use the existing C++ atomic helpers in the pool unit.
Their complete native bodies cover 156 and 224 bytes. The unit now contains no assembly.
Allocation retains its own conditional head lookup, fresh success base, two head reads, and live count and release-base reads.
Release retains signed minimum selection, retry division, old-cell linking, fresh base reads, and the final public-word overwrite and reload.

Release now returns the captured final atomic address as a complete pointer word.
That capture remains correct when the atomic counter aliases the public word.
Main `005A5DB0` also declares its complete native DWORD result in the shared header.
Its existing 168-byte C++ initializer returns the raw nonpositive remainder or computed end address.
The backing argument remains unread until after the initial receiver stores.

These three spans cover 548 native bytes: two assembly conversions and two return corrections, with release counted in both categories.
Original allocation and initialization clones match byte for byte. The release clone differs only in its minimum-score immediate.
Each provider retains its own algorithm. Shared atomic helpers receive no native-function credit.

Fourteen private Debug/Release compilations cover actual and prior-source pool units and all five actual caller units.
Caller objects bind to the corrected canonical declarations.
The key-refill body retains its bytes and equivalent bindings after normalizing the file-dependent anonymous namespace identifier.
Both corresponding address-helper bodies also match. The refill path receives no additional fidelity credit.
Independent source, native, emitted-code, return-contract, and hash review found no defect within this scope.

The proof covers successful ordinary x86 calls and standard address-helper and compiler-helper contracts.
Private frames, pending aliases, incidental state, overflow and division faults, backend behavior, concurrency, and runtime compatibility remain unqualified.
No original or recovered function ran. No shared project build ran.
Seven unbound compiler PDB files were removed. Required objects and evidence remain local.

Evidence: `.local/core/integer-pool-readable-v1/result.json` and `graph-result.json`.
Independent receipt: `.local/core/integer-pool-independent-graphics-v1/receipt.json`.

## Protected record initializers and shared atomics

Main `004F6320` and `005A5110` now use readable C++ throughout their existing initializer paths.
Each complete native body contains 564 bytes. The two bodies cover 1,128 bytes.
Their ordered graphs match after mapping the actual pool, storage, readiness, mask, and initialization-callee addresses.
Each span has 187 compound instructions and 196 LLVM rows, including nine separate LOCK prefixes.

Both initializers retain three separate allocation scans and each scan's live bucket-base and count reads.
Successful unlinking reads the selected head twice, then reloads the base for the count update and atomic release.
The captured clock target, timestamp store, later key reload, raw copy, mask read, and check store retain their native order.
The actual lock initializer receives the observed pointer and `20h` words. Both initializers return their captured receiver.

The shared acquire and release helpers now use compiler atomic intrinsics.
They retain each optional public address-home store and fresh read before the atomic operation.
Acquire tests its own increment result for zero. The native and emitted predicates agree for every DWORD value.
The emitted acquire and release variants use LOCK XADD and LOCK DEC, respectively.
These private helpers receive no native-function credit.

Forty-eight private Debug/Release compilations cover both baselines, all 20 shared-header consumers, and the additional actual callers.
Only an existing shadow warning in `recorded_model_startup.cpp` is suppressed in those private checks.
Independent source, full native graph, emitted-code, primitive, and hash review found no defect within this scope.
Other consumers receive compilation evidence without additional native fidelity credit.
Twenty-four unbound compiler PDB files were removed. The objects and required evidence remain local.

The proof covers successful ordinary x86 calls and standard address-helper contracts.
The lock-entry words match. Their earlier private stack residence remains unqualified.
Private frames, aliases into helper storage, incidental machine state, faults, overflow context, backend behavior, concurrency, and runtime compatibility remain unqualified.
No original or recovered function ran. No shared project build ran.

Evidence: `.local/core/protected-record-initialize-readable-v1/result.json` and `graph-result.json`.
Independent receipt: `.local/core/protected-record-initialize-independent-graphics-v1/receipt.json`.

## Clock restart and phase requests

Main `005465E0`, `00546820`, and `00546830` now use readable C++ in the existing session-clock unit.
Their complete native spans cover 122 bytes and 41 instructions. This unit now contains no assembly.
Clock restart captures server count before reading packet count, then publishes the wrapped delta before either phase setter.
It retains that delta for all 48 auxiliary records and preserves both context-visitor calls and their callback addresses.

The native phase setters preserve ECX, which carries the delta across both original calls.
Their complete 30 dependency bytes prove that contract. They receive no new recovery credit here.
The C++ caller retains the delta independently of incidental setter registers.

The two phase wrappers now declare complete DWORD results. They preserve the native three and two return words.
The actual receive handlers compile with those declarations and consume no declared result.

Private Debug/Release compilation covers actual and baseline clock providers, the real receive handler, and both actual setter units.
Native and emitted traces match for 72 cases per converted body and 360 cases per setter in each configuration.
The checks retain call order, public reads and writes, wrapped subtraction, captured deltas, and all 48 auxiliary receivers.
Independent source, native, emitted-code, and checker review found no defect within this scope.

Five earlier typed functions and four address helpers retain their bytes and bindings in both configurations.
The comparison normalizes only the compiler's file-dependent anonymous namespace identifier. The helpers receive no native-function credit.
The raw direct-transfer scan finds three terminal caller sites and no absolute address words for the converted entries.

The proof covers successful ordinary x86 calls with opaque auxiliary and visitor summaries.
Private frames, pending sibling arguments, incidental state, restart's void return residue, fault context, concurrency, and runtime compatibility remain unqualified.
No original or recovered function ran. No shared project build ran.
Evidence: `.local/core/session-clock-requests-readable-v1/result.json`, `trace-result.json`, `caller-audit.json`, and `menus-independent-review.json`.

## Session context requests

Main `004F7ED0` and `00546750` now use readable C++ in the existing session-request unit.
The complete native bodies cover 204 bytes and 72 instructions.
The idle query tests each iterator's AL result, reloads its cursor, and compares the complete mode word with one.
Its final cursor test supplies a complete DWORD zero or one, independently of the last iterator result.

Clock resume captures ticks before server count, then subtracts their DWORD values with unsigned wrap.
It shifts all 48 auxiliary records at the native `32C` stride with the same captured delta.
It sets phase count two before initializing and visiting state contexts.
Each successful visit reloads the cursor, obtains its index, and writes one BYTE at `00BE1020 + index * 3EC`.
Address arithmetic retains the native DWORD wrap.

Actual providers, their baseline assembly, and the real session-control caller compile privately in Debug and Release.
Static native and emitted traces match for 744 idle cases and 450 resume cases in each configuration.
The checks include dirty upper return bits, mode breaks, retained cursor changes, tick boundaries, and wrapped indices.
Independent source, native, emitted-code, and checker review found no defect within this scope.

The raw direct-transfer scan finds one idle call and one resume tail in the same native receive handler.
The handler tests idle AL before its resume tail. No absolute address words reference these two entries.

The proof covers successful ordinary x86 calls with opaque dependency summaries. It adds no backend qualification.
Private frames, pending sibling arguments, incidental registers and flags, fault context, concurrency, and complete runtime compatibility remain unqualified.
No original or recovered function ran. No shared project build ran.
Evidence: `.local/core/session-context-requests-readable-v1/result.json`, `trace-result.json`, and `menus-independent-review.json`.

## Contact-model preparation callback

Main `005B22B0` now supplies its complete 312-byte callback in the existing session-step unit.
The native span contains 79 instructions.
The server-mode gate tests AL while retaining the complete raw EAX result for its early return.
Only that successful gate permits the first public payload-word read.
Negative indices return their raw word. The disabled-model route returns the first captured model pointer.

The successful route reloads the index and model, sets the native flag, and scales three force components.
It clears `1932` before `192E`, locks the genuine protected value, and captures right then left pointers.
The two DWORD XOR operations read left before right. Unlock precedes the fresh data and basis reads.
The response calculation precedes the actual shared vector transform and final `1946` clear.
The callback retains the transform's complete return word.

The scale helper uses one private binary64 factor spill and three reloads.
A binary32 product needs at most 48 significant bits and stays within the normal binary64 exponent range.
The spill is exact in all four rounding modes and valid x87 precision modes: 24, 53, and 64 bits.
Canonical NaN payloads from binary32 operands or the default indefinite also survive that round trip without loss.
The ordered public reads, stores, and multiplication operands match the native graph.

The response helper retains all seven native FP operations with no intermediate spill.
Both private helpers receive no native-function credit.
The proof assumes an empty x87 stack, masked exceptions, no pending unmasked exception, and successful ordinary x86 accesses.
FPU metadata, status and fault context, private frames, pending arguments, asynchronous behavior, and complete runtime compatibility remain unqualified.

Actual and baseline Debug/Release compilation and independent source, native, and emitted-code review pass.
The session-step unit now has explicit IA32 and precise-FP build options matching the private checks.
Fourteen earlier typed functions retain their emitted bytes and bindings in both configurations.
Evidence: `.local/core/contact-model-prepare-readable-v1/result.json`, `fp-result.json`, and `independent-graphics-review.json`.
The two constants remain borrowed native views. No original or recovered function ran.

## Session contact driver

Main `005B2190` now supplies its complete 275-byte driver in the existing session-step unit.
The six-byte limit getter at `00555140` and nineteen-byte adapters at `005B23F0` and `005B2410` also have source bodies.
Together, these four bodies cover 319 native bytes and 74 instructions.

The driver captures the next-model callback before the lookup callback, then retains both values across all stages.
It preserves each visitor and stage call, the phase BYTE writes, and the live iteration counter.
Each limit call precedes a fresh counter read. Counter increments wrap as DWORD values, and comparisons remain signed.
Both compiled configurations retain the final tail jump after restoring the original return and argument frame.
The final stage supplies the complete EAX result.

The adapters forward the native FLOAT word `3B638E39` through raw DWORD carriers.
All four new bodies emit no floating-point instructions.
The existing caller discards the driver's newly declared DWORD return.
Ten earlier typed functions retain identical emitted bytes and relocation bindings, apart from that intentional return-symbol change.
The Debug listing also preserves four metadata blocks. Those blocks receive no function credit.

Actual and baseline Debug/Release compilation passes.
Static native and emitted traces match for 64 cases per body and configuration, with opaque stage and callback summaries.
The checks cover callback home changes, live state reads, counter wrap, signed branches, call arguments, and full return words.
Independent COFF and instruction review found no defect.
Evidence: `.local/core/session-contact-driver-readable-v1/result.json`, `trace-result.json`, and `independent-graphics-review.json`.

Untranslated stages, two callbacks, both math kernels, and the state views remain explicit dependencies.
Earlier sorting and time-sampling assembly remains in this unit. This batch adds no fidelity credit for those paths.
Private frames, pending arguments, incidental machine state, fault context, and complete runtime compatibility remain unqualified.
No original or recovered function ran.

## Contact-bank dispatch storage

The existing startup unit now owns the observed 36-byte window at `006F611C..006F613F`.
It contains eight typed function addresses and the following raw zero word.
The zero's role remains unknown. This storage definition does not establish the complete semantic table boundary.
The constructor and destructor now publish this source-owned address.

Both private configurations emit exactly eight direct DWORD relocations to the canonical provider definitions.
The first two member-function pointers occupy four bytes each and bind directly to their thiscall methods.
The six remaining slots bind to the actual contact-pass, preparation, solve, apply, visitor, and neighbor providers.
Static offset checks retain all native slot offsets and the zero at offset `20`.
No cast converts a member-function pointer to an ordinary pointer.

All six affected startup and tree units compile alongside the three provider units in Debug and Release.
Independent COFF review checks all 18 objects, read-only storage, direct bindings, and both actual publication instructions.
The owner requires no dynamic initializer or added CRT registration. No native function receives new recovery credit.
Evidence: `.local/core/bank-dispatch-storage-v1/result.json` and `independent-graphics-review.json`.

The complete table boundary, broader computed references, private frames, and runtime compatibility remain unqualified.
No original or recovered function ran.

## Contact geometry trig feasibility

Geometry at `005155BA` remains untranslated, with 3,636 native bytes.
Its native trig path rounds the angle to FLOAT, reloads it, and executes one `FSINCOS`.
Cosine and sine then receive separate FLOAT stores.

Three private C++ candidates emit separate `FCOS` and `FSIN` instructions with the installed MSVC compiler.
None matches that native kernel. No candidate enters production source or receives recovery credit.
This result does not prove that every C++ pattern fails.
Evidence: `.local/core/contact-geometry-trig-probe-v1/result.json` and its native spill ledger.
No candidate or native function ran.

## Contact-bank preparation

Main `00578A60` now supplies its complete 826-byte preparation body as readable C++ in the existing bank visitor unit.
The native span contains 258 instructions.
Preparation scans five category lists, marks contacts, queues models, and updates the captured active queue range.
It then keeps the same queue cursor through at most two candidate expansion rounds.
Each round captures its new end after expansion. Later queue changes do not extend that captured range.

The initial model append precedes its queued-byte write and reloads the model pointer after the append call.
The left endpoint uses the genuine head-insertion call before the inline array append.
The right endpoint retains its distinct inline head insertion, including the native next-pointer and backlink store order.
Both recursive routes reload the current slot before each iterator constructor and pass five DWORD argument values.

The function retains complete EAX returns.
An empty active-model count returns zero. A final round without queue iteration returns its queue base.
A final round with iteration returns its last right-model word or recursive result.

Private Debug/Release compilation passes. The main and private helper emissions match across configurations.
The DWORD queue-stride check proves the native address coefficient under unsigned wrap.

Independent source, native, and emitted-code review found no defect across all preparation branches.
All 21 earlier address-associated providers retain identical emitted bytes and symbolic relocations in both configurations.
The comparison excludes only trailing compiler alignment bytes.

The private recursion helper receives no recovered-function credit. The observed dispatch storage now has a source owner, as recorded above.
Eight function slots are proven at `006F611C..006F613B`. The following zero word does not establish a complete table boundary.

Private stack addresses, outgoing argument addresses, fault context, callback behavior, and complete runtime compatibility remain unqualified.
Evidence: `.local/core/contact-preparation-readable-v1/result.json`, `independent-networking-review.json`, and the complete native and emitted listings.
No original or recovered function ran.

## Contact traversal and candidate expansion

Main `00578140` and `00578F80` now use readable C++ in the existing bank visitor unit.
Their complete native spans contain 890 bytes and 277 instructions.
The traversal preserves its five-word recursive arguments, live phase word, endpoint activation gates, and captured end return.
Its special route skips inactive endpoints and recurses through both endpoints after activation.
The normal route reloads the second endpoint before deciding whether to recurse.

Expansion retains the adjacent count, speed, and 624-record scratch layout.
It reloads the candidate count, current input slot, public end word, and queue count at their native memory stages.
The frame read stays between the Y and X speed calculations.
Both compiled speed helpers preserve the native ordered x87 operations and the single FLOAT snapshot.
The candidate comparison retains ordered greater-than behavior, including unordered results.

Private Debug/Release compilation and independent source, native, and emitted-code review pass.
Both main bodies and all three private helper emissions match across configurations.
The helpers receive no recovered-function credit. No new table or pool owner enters this change.

The checks assume successful accesses, an empty x87 stack, masked floating-point exceptions, and the ordinary x86 calling convention.
Private stack addresses, outgoing argument addresses, fault context, floating-point metadata, and complete runtime behavior remain unqualified.
No original or recovered function ran.
Evidence: `.local/core/contact-traversal-expansion-readable-v1/result.json` and `physics-independent-review.json`.

Preparation at `00578A60` now has a source body, as recorded above.
Complete tables, pool owners, and the final game remain unfinished.

## Contact-bank query and iterator dependencies

Eleven additional providers now use readable C++ in the existing bank visitor unit.
Their complete native spans contain 456 bytes and 168 instructions.
The payload predicate is `00577A20`. Its Boolean result occupies AL, the low byte of EAX.
The function retains bits 31 through 8 from the query or final recycler result and replaces only AL.

Rejected children capture their next sibling before release. The flag clear precedes the child-head clear.

The query at `00578390` retains both point routes and their distinct owner, model, receiver, and value read order.
Its transformed route reuses the actual vector transform and ordered addition helper.
The callback precedes frame publication and the fresh packed payload read.
The query returns the complete predicate word. Native consumers test AL rather than the complete word.
Both emitted addition sequences retain all six reads before the three final FLOAT stores.

The addition requires an empty x87 stack and masked floating-point exceptions.

The nine other providers are `005799A0`, `005799C0`, `005799D0`, `005799F0`, `00579A10`, `00579A30`, `00579A50`, `00579A70`, and `00579A90`.
They supply the active-model head, two-word contact iterators, queued-model flag, and model/link append paths.
Iterator construction captures each owner before its output home, then publishes owner before head.
End iterators clear head before owner. Queue appenders reload their counts after the potentially aliased element store.
All pointer arithmetic retains unsigned DWORD wrap, and all public return words and cleanup widths remain intact.

Private Debug/Release compilation and independent source and emitted-code review pass.
All eleven providers have one definition in each private object. Eight earlier provider bodies remain identical in both configurations.
The predicate checks cover twenty return-word cases per configuration. The ordered addition check covers the complete native x87 sequence.

No table, pool, or aggregate storage owner enters this change.
Private frames, fault context, floating-point metadata, callbacks, and complete runtime behavior remain unqualified.

The preparation, traversal, and candidate expansion now have bodies, as recorded above.
Evidence: `.local/core/contact-bank-dependencies-readable-v1/result.json` and its native listings.
The independent review is in `physics-independent-review.json` in that directory.

## Shared vector return contracts

The shared vector bodies at `005F6D20` and `005F6DC0` now use readable C++ with complete native EAX returns.
The frame provider calls the canonical listener function directly, without the earlier void-return carrier cast.
The listener exact-alias route returns the first copied raw word. Its direct route returns the captured input address.
The voice provider always returns its captured input address.
Both providers and all source callers compile with the updated declarations.

The [menus evidence](menus.md#shared-vector-transforms-in-c) records arithmetic, alias, compiler, and independent review boundaries.

## Contact matrix composition

Main `005F6C90` now supplies its complete 143-byte matrix composition body through readable C++ in the existing bank visitor unit.
The native body contains 56 instructions.
The wrapper captures its two input pointers and output pointer in the original public-word order.

Only exact output/input equality selects the scratch matrix. Partial overlaps retain the native sequential output stores.
After the nine results, the equality paths copy nine DWORDs forward.
The complete return word remains the first input address plus 24, including unsigned wrap.

A shared scalar helper stages the first read of each product before its multiply.
This source order prevents the operand reversals in the earlier rejected expressions.
Both compiled configurations retain each original FLD, memory FMUL, ordered FADDP, and final FLOAT store.
Static graph expansion covers all nine results, with 54 input reads, 27 products, and eighteen additions.
No intermediate spill or narrowing store enters the arithmetic. The x87 stack peaks at two values, as in the native body.

Private Debug/Release compilation and all nine ordered arithmetic checks pass.
Independent review also confirms the wrapper captures, copy paths, and complete return value.
The seven earlier bank providers retain identical emitted bodies in both configurations.
Arithmetic admission requires an empty x87 stack and masked floating-point exceptions.
Native copies require the normal DF-clear x86 ABI state.
Private frames, floating-point metadata, fault context, and complete runtime behavior remain unqualified.

No new storage owner or source unit enters this change.

The frame provider now binds this actual definition. The prior undefined matrix declaration receives no separate credit.
The earlier four rejected probes remain historical evidence.
Evidence: `.local/core/contact-matrix-readable-v1/result.json` and its complete native and compiled listings.
The independent review is in `physics-independent-review.json` in that directory.

## Contact frame and solve providers

Main `00577FA0` and `00578050` add complete readable C++ bodies in the existing bank visitor unit.
Their native spans contain 358 bytes and 132 instructions.
The frame provider retains both the relative-transform path and the nine-DWORD forward-copy path.
The copy path reloads the model through its captured owner before it copies the position.
Its full return word remains the captured position address.

After composition, the relative path reloads both owners and model pointers before subtraction.
Each coordinate subtraction stores its result before the next coordinate reads.
It reloads the right model again before the existing listener transform.
At that checkpoint, a typed call boundary captured the canonical provider's live EAX without a return-value substitute.
The later vector conversion supplies a complete C++ body and canonical return declaration.

The solve provider retains its point-pointer gate and both native virtual-call routes.
Its transformed route reuses the actual vector transform at `005F6D20` and the existing ordered addition helper.
Both routes retain their distinct model, receiver, value, and table read order.
The callback precedes frame publication and the packed payload reload at offset `3A`.
The complete recursive update result remains the return value.

Private Debug/Release compilation and ordered x87 checks pass.
Independent source and emitted-code review also passes within the recorded static scope.
The subtraction retains six reads and three immediate stores with the native operand order.
The addition retains all six reads before its three stores, without an intermediate spill.

Arithmetic admission requires an empty x87 stack and masked floating-point exceptions.
The raw copy requires the normal x86 ABI direction flag state.
Private frames, floating-point metadata, foreign callbacks, fault timing, and runtime behavior remain unqualified.

The later composition work supplies the actual provider at `005F6C90`.
Fresh static evidence covers its complete 143-byte span and 56 instructions, without recovery credit.
Four private matrix probes fail the ordered arithmetic check, including multiplication operand order and addition input order.
The rejected probes retain x87 intermediates but do not qualify native NaN behavior or exception order.
No matrix model, placeholder callback, or storage owner enters this change.

Evidence: `.local/core/contact-frame-solve-readable-v1/result.json` and its original listings.
The matrix frontier is in `matrix-probe/frontier.json` within that directory.

## Recursive contact-payload update

Main `005778A0` and `00578110` add complete readable C++ bodies in the existing bank visitor unit.
Their native spans contain 408 bytes and 155 instructions.
The apply wrapper calls the actual virtual slot, publishes the frame pointer, and reloads the packed payload pointer afterward.

The recursive update retains both child-creation paths and the low-byte query gate.
Successful recursion reloads each sibling after the child call. Rejected children capture their next sibling before cleanup.
The update retains the complete return word on every path.

The leaf path calls the existing transform provider at `005F6D20` and reloads the shared frame pointer afterward.
Its C++ addition helper emits the same ten x87 instructions as native `00577973..0057798C`.
Both configurations retain the ordered operands, six input reads before three output stores, and a peak of three x87 values.
There are no extra floating-point spills or narrowing stores.
The check compares ordered arithmetic and store expressions, including operand order for NaNs.
The arithmetic admission requires an empty x87 stack and masked floating-point exceptions.

The existing recycler at `00577AD0` now declares and returns its actual pool-descriptor pointer.
Its complete native body contains sixteen bytes. All source callers use the corrected canonical declaration.
The previous solve and apply loops retain identical emitted bodies in both private configurations.
No duplicate transform, callback, pool, or table owner enters this change.

Private Debug/Release compilation, symbolic arithmetic checks, and independent source and emitted-code review pass.
Frame layouts, foreign callback behavior, exception timing, floating-point metadata, and complete startup remain unqualified.
The later frame and solve work supplies `00577FA0` and `00578050`.
The later composition work also supplies `005F6C90`.
Complete geometry, bank tables, and pool ownership remain open.
No original or recovered function runs. No project archive, executable, or DLL build enters this batch.
Evidence: `.local/core/contact-payload-update-readable-v1/result.json` and `physics-independent-review.json` in that directory.

## Contact-link solve and apply passes

Main `00578DA0` and `00578DE0` now use readable C++ in the existing bank visitor unit.
Each complete body contains 49 native bytes and 17 instructions.
Both capture the link count and wrapped range before the first callback.
Each iteration calls the frame provider, reloads the link pointer from its slot, then calls its solve or apply provider.

Later count changes do not change the captured range. Slot changes affect the second call and later iterations.
An empty range returns the original count word. A nonempty range returns the last solve or apply result in full EAX.

The bank table at `006F611C` supplies slots `10` and `14` through `006F612C` and `006F6130`.
The actual session-step caller at `005B2190` calls these passes at `005B21FF` and `005B2238`.
At that checkpoint, the table storage and caller remained unrecovered.
At that checkpoint, the frame, solve, and apply providers at `00577FA0`, `00578050`, and `00578110` remained undefined dependencies.
The later payload work supplies `00578110`. The later frame work supplies `00577FA0` and `00578050`.
The later composition work supplies `005F6C90`.
No replacement callback or table enters this change.

Private Debug/Release compilation and emitted range, read, call, return, and symbol checks pass.
The compiler adds private frames and field-access helper calls.
Private-stack aliases, fault timing, incidental registers, flags, and runtime behavior remain unqualified.
No project archive, executable, or DLL build enters this batch.
Evidence: `.local/core/physical-contact-solve-passes-v1/result.json` and the two original listings in that directory.

## Virtual physical-neighbor collector

Main `005792D0` now uses readable C++ for its complete 1,028-byte body and 316 instructions.
The existing bank table points to it through slot `1C` at native `006F6138`.
The linked path scans both directions, converts embedded link addresses by subtracting four, and retains the 48-byte visited map.
Visited bytes and packed initialization stores retain their native order around the second lookup callback.
Each wrapped-distance call precedes fresh identity and active-state reads.
Fast output stores reload their public output word after the distance predicate.

The fallback captures its output pointer after the first successful iterator callback.
It reloads the iterator callback and stored count after every later callback, including the final false return.
The first false callback still returns zero. The selected-node path adds no null guard.
Independent static review covers these branches, field reads, output stores, and full count return.

The actual wrapped-distance provider remains `00516D3A` with its existing live ST0 contract.
A typed C++ call boundary carries that result into FABS and comparison without a FLOAT or DOUBLE store.
Both compiled configurations bind the canonical void-return symbol and retain its extended value.
The position helper retains six ordered reads and the same three-subtract, three-multiply, two-add dataflow and ordered inclusive comparison.
The symbolic proof preserves operand order, including NaN operands, and introduces no narrowing store.
The rewritten helper uses three x87 slots instead of five and omits dead-register copies and pops.
Its admission requires an empty x87 stack and masked floating-point exceptions.
Unmasked exception timing, stack overflow, empty-register payloads, and floating-point metadata remain unqualified.

Private Debug/Release compilation and both arithmetic verifiers pass without execution.
The two native radius limits remain undefined views at `006F6094` and `00C74E18`.
The geometric gatherer, complete bank tables, pool owners, and complete contact integration remain open.
Evidence: `.local/core/physical-virtual-collector-readable-v1` and `.local/physics/contact-distance-cpp-probes-v1`.

## Main contact lists and cache cleanup

Main `00578700` and `0051887A` now use readable C++ in the existing contact-pass unit.
Their complete native spans contain 871 bytes.
The list builder retains both unlink passes, live callback reads, pair orientation, previous-buffer transfer, and packed flag clears.
Buffer ends stay captured across callbacks. The active bank reloads at its original boundaries.
The full return word is the final model-array cursor.

Cache cleanup retains the signed reference-decrement gate, actual virtual delete, actual tree erase, and native successor traversal.
The existing BFF minimum and tree sentinel providers supply the original lookup behavior.
Independent menu and physics reviews found no further defect within their stated static scope.

Both speed calculations now use C++ expressions instead of inline assembly.
The required MSVC x86 source options are `/arch:IA32` and `/fp:precise`.
Narrow local pragmas permit the original extended intermediate arithmetic.
Volatile operands retain the original load and multiply order, followed by a single FLOAT snapshot store.
The candidate comparison uses FCOMP and FNSTSW without an extra intermediate store.
Its emitted `TEST AH,41h` predicate matches the native `AND EAX,4100h` zero result for all 65,536 status words.
These checks rely on the required MSVC union/alias behavior and the inspected emitted code.
The file contains no inline assembly or naked function.

Private Debug/Release compilation and emitted arithmetic checks pass.
Both shared builds and their actual object arithmetic checks pass. Each archive contains the new list and cleanup definitions once.
Source review covers callback snapshots, aliased count publication, clear widths, and the final cursor result.
The later neighbor batch supplies `005792D0`. The geometric provider, complete tables, and pool ownership remain open.
No original or recovered function runs. Private frames, fault identity, concurrent mutation, and full contact behavior remain unproved.
Evidence: `.local/core/physical-contact-lists-readable-v1` and `.local/physics/contact-speed-cpp-probes-v1`.

## Contact query and cache construction

Main `00517E9A` now uses readable C++ for its complete 2,496-byte body.
It processes exclusion groups, builds missing records, reuses cached records, and publishes the original output counts.
Its six 576-word arrays and 576 four-word vectors retain their native relative layout.
Raw geometric arguments pass to the genuine unresolved provider at `005155BA` without floating-point conversion.

The query retains signed group comparisons, masked shift counts, both key encodings, and all four variant cases.
Failed construction retains the partially advanced row cursor and the native cleanup path.
The output cursor remains in its public argument word.
Cached and new records retain their distinct flag, reference-count, output, and counter publication order.
High-kind records do not increment the low-kind output counter.
Insertion failure retains the native unchecked result.

Five tree helpers add 165 native bytes and 70 instructions in the existing tree-operations unit.
They copy key/value words sequentially, publish both sentinel variants, and find the matching tree node.
The first key word uses an unsigned comparison. The second uses a signed comparison.
The actual insertion, collision-link initialization, and deletion providers remain canonical.
The new pool methods are documented in [Physics](physics.md).

Static checks cover all six complete spans, 41 native direct calls, the four switch targets, and both private compilation configurations.
The query contains 691 native instructions. The source adds no global data owner.
Independent static review corrected the late public-owner reload at `005184AB` and the vector/scalar order at `0051872F..00518735`.
Both corrected shared builds pass. The reviewed source hashes and archive symbol checks remain in the same evidence directory.
The geometric provider, eight record tables, and eight pool-pointer views remain unresolved.
The later list batch supplies the main list builder at `00578700`.
No original or recovered code runs. Private frames, fault identity, pool ownership, and complete contact behavior remain unproved.
Evidence: `.local/core/physical-contact-query-readable-v1` and `.local/physics/collision-query-pools-v1`.

## Selected physical contacts and candidate collection

Main `005790C0` and `005796E0` now use readable C++ in the existing contact-pass unit.
Their complete spans contain 570 native bytes and 193 instructions.
The selected builder processes five exclusion groups, remaining query results, and the virtual collector's results.
It retains live group counts, selected-node reloads, and the final batch's single frame capture.
The adjacent six count words and 624 candidate words retain their native layout.
The output append stores the link before it reloads and increments the count.

The collector captures its output and node arguments before the geometric query.
That query borrows both public argument words for its outputs.
The virtual call reloads the bank table and retains the original output and node values.
Unsigned arithmetic retains the wrapped output address and summed result.
Raw query words pass without floating-point conversion.

The selected builder now has a void declaration. Its only retained direct caller ignores its result.
The earlier private scalar declaration supplied no implementation or return-register proof.
The pair builder now resolves to the six actual link and payload providers documented in [Physics](physics.md).
The later query and list batches supply `00517E9A` and `00578700`.

Native table slot `006F6138` selects virtual collector `005792D0`.
A read-only Ghidra pass recovered its missing 1,028-byte boundary and two-argument thiscall signature.
The later neighbor batch replaces that decompiler-only stage with readable C++.
No complete table or bank storage owner enters this batch.
The existing contact-pass wrapper now compiles with these two providers in the shared archive.

The original query export misidentified its stack after the native probe at `006C5AF0`.
A second read-only pass applies Ghidra's installed `alloca_probe` analysis fixup.
The new export resolves the receiver and all ten stack arguments, matching the recovered callers.
It also exposes the query's 576-entry working arrays and actual tree dependencies.
This analysis fixup changes no game source or persistent Ghidra project.
The corrected export is `stack-fixed-query/00517e9a.c` within the evidence directory.

Native span, direct-call, table-slot, layout, and private Debug/Release compilation checks pass.
No function runs. Private-frame, incidental-register, floating-point, pool, and full startup equivalence remain unproved.
Evidence: `.local/core/physical-contact-selected-readable-v1` and `.local/physics/physical-contact-link-builders-v1`.

## Result-limit initializer in C++

Main `004F8D90..004F8DBA` now uses readable C++ in `race_result_limits.cpp`.
It replaces the assembly body without a new function or storage owner.
The 43-byte native span contains twelve instructions.
The function clears byte zero and the DWORD at offset 64.
It then writes alternating bytes at offsets 68 through 75 before it clears byte 76.
Bytes 1 through 63 remain unchanged.

The existing game-server callback keeps its declaration and call.
The volatile stores retain their widths and order.
Static byte checks and private Debug and Release compilation pass.
The compiled function retains the loop and the same five store sites.
No native or rebuilt function ran for this change.
Evidence: `.local/core/result-limit-initializer-readable-v1`, including the original executable digest, native bytes, and compiled disassembly.

## Physical tree production and foreground view reset

Eight complete core functions add the physical tree production path and foreground view reset.
The seven tree functions cover 1,079 native bytes, 363 instructions, and 40 fixed address fields.
Their addresses are `00519C00`, `00519C80`, `00519CA0`, `00519AF0`, `00519880`, `00519AC0`, and `00519B10`.
The reset at `00619970` covers 34 bytes, 15 instructions, and one call field.

The pool constructor preserves live stride reads. The payload copy preserves overlapping sequential writes.
Insertion, comparison, and erasure preserve original argument-word reads and full EAX results.
The existing removal provider supplies the genuine RTS body behind Main's import identity.
This does not recover Main's six-byte import thunk or publish its original import cell.

Private Debug and Release checks pass 60 native/rebuilt pairs each under twelve x87 control words.
Each pair compares the complete retained 76,317-byte projection.
Cases fill all 576 cells, test capacity failure, erase populated trees, and run actual bank cleanup.
The native cold cleanup cycle remains unchanged. These cases do not reuse that torn-down pool.
The fixture borrows original-address pool data. It adds no pool owner or allocation guard owner.

The view reset composes with the menu overlay method documented in [Menus](menus.md).
Normal archives preserve all 2,454 previous members and match the qualified objects' code, data, and relocation graphs.
Compiler-local helper names change only where their complete target graphs agree.
The rebuilt Debug checker and independent transfer review pass.

Evidence: `.local/core/physical-tree-and-view-shared-v1` and `.local/network/physical-model-tree-production-runtime-v1`.
Pending-one exceptions, continuous floating-point boundaries, full shutdown, and complete component startup remain unqualified.

## Server configuration preparation and local transfer

Thirty-one complete core bodies now prepare configuration files, publish local and remote headers, and apply the local configuration transfer. They compose with actual parser, grid, profile, queue, context, allocation, and release providers. The connected 44-body packet also supplies twelve networking methods and the RTS chunk reader. Its normal checks pass 160 differential pairs and 49,504 assertions per configuration.

The native configuration payload occupies 173 bytes, and its descriptor allocation uses 277 bytes. These sizes do not establish a global storage aggregate. Original public output words retain their captured or late-read order. Initialized driver inputs and explicit directory/clock boundaries limit runtime qualification. Cold driver construction and complete network transport remain open.

Evidence: `.local/network/transport-server-session-state-v1` and `.local/core/lap-time-session-shared-v1`.

## Track-frame completion providers

Evidence: `.local/core/track-frame-followup-v1`.
The packet adds four complete native functions. It adds no data owners or import cells.
The prior shared archives contain no function definition for these addresses.

Four functions cover 185 native bytes and 58 instructions.
The addresses are `0051F9B0`, `0052E0A0`, `0052E0D0` and `0051EFF0`.
Activation and spacing retain 103 exact bytes after checked bindings.
The two readable functions have complete call and state-effect proofs. Native private frames and flags remain unqualified.

Private checks pass 1,300 native-reference groups per configuration with eight actual object origins.
The actual bank and wrap providers compose. The phase query and drafting callback remain controlled.
The full track-frame caller, drafting math, game-state ownership and race startup remain unqualified.
Normal Debug and Release checks pass against eight current archive origins. Independent private and normal reviews pass.

## CRT thread shutdown and real Windows services

Evidence: `.local/core/crt-thread-lifecycle-v1`.
One new readable C++ function recovers `006CFAC8`, with thirty native bytes and eight instructions.
The prior shared archives contain no definition for this address. No new storage or import cell receives credit.
The function deletes CRT locks, then reads the current TLS index.
TLS means thread-local storage. Each thread uses this index to find its own CRT data.
If the index equals minus one, the function returns minus one without releasing it.
Otherwise, the function calls `TlsFree`, resets the global index, and returns the original EAX value.
A failed release still resets the index. Changes during lock deletion affect the index passed to `TlsFree`.

Fresh PE bytes establish the complete body between the preceding return and the next thread-data initializer.
A separately compiled reference retains all thirty bytes after four checked code and data bindings.
Both configurations pass 96 reference comparisons with actual lock deletion and controlled system API cells.
The comparisons cover late index changes, release failures, full return words, and unconditional index reset.
The production function uses ordinary C++. Its generated bytes and private stack frame differ from the native body.
The proof covers complete calls, state effects, branches, and EAX results. It does not claim native flags or private-frame identity.
No retained named function or direct caller establishes a startup registration for this body. No caller is invented.

A separate fixture uses real process-local Windows services and 25 actual object origins.
Both configurations pass 233 groups. The fixture creates a private heap and uses explicit heap mode one.
Actual TLS startup, lazy thread-data allocation, error pointers, worker startup, worker cleanup, and shutdown compose.
Three workers allocate all six optional buffers and a separate action table. Actual cleanup releases every block.
The fixture holds duplicate worker handles while actual worker termination closes the original handles.
Heap enumeration checks complete release of fixture allocations.

The actual Main math dispatcher publishes 216 exception records through the real Windows `RaiseException` service.
A caller exception filter checks the native record and replaces its result before continuing execution.
The cases cover twelve precision and rounding settings, both math-handler selector branches, and three operation codes.
The CPU uses masked hardware faults. A raised Windows exception does not prove delivery of a hardware floating-point fault.
The game thread exception filter, fatal paths, other heap modes, and complete CRT startup remain unqualified.
Existing readable lifecycle functions receive no new body credit. These cases do not prove complete native instruction equivalence for those functions.
No original executable runs. All resources belong to reconstructed fixture processes.


## Actual CRT error composition

Evidence: `.local/core/x87-dispatch-composition-v1`.
Normal Debug and Release checks pass 328 descriptor groups and 2,160 packet groups per configuration against exact current archive members.
This packet qualifies eleven existing functions. It adds no functions, storage owners, or import cells.
The shared target already contains every qualified source file.

| Address | Bytes | Purpose |
| --- | ---: | --- |
| `006D7206` | 3 | Return the default math-handler result |
| `006D7209` | 208 | Dispatch math errors |
| `006CCFBF` | 691 | Construct and publish an exception record |
| `006CD272` | 535 | Handle masked floating-point faults |
| `006CD511` | 40 | Set the thread error number |
| `006CD762` | 35 | Read and change the control word |
| `006CD745` | 14 | Read floating-point status |
| `006CD753` | 15 | Clear floating-point status |
| `006CD785` | 86 | Raise masked status flags |
| `006CD684` | 193 | Decompose a floating-point value |
| `006CD59D` | 41 | Change an exponent |

Fresh PE bytes and LLVM disassembly cover all 1,861 bytes and 713 instructions.
Both configurations retain every byte after checked code and data bindings.
The frame ledger checks integer stack joins, returns, and callee cleanup across every instruction.
It does not model every floating-point value or status flag.

The descriptor fixture uses 26 actual object origins and passes 328 groups per configuration.
It covers 24 precision, rounding, and fast-mode combinations.
Seventy-two direct exception-record cases use a controlled `RaiseException` import.
The original import cell at `006E9108` names `kernel32.dll!RaiseException`.
The callback checks cause bits, enabled faults, operation, precision, rounding, and input publication.
It changes the result inside the actual record. The actual provider then publishes that result.
The native precision conversion clears rounding bits during return. The checks retain this observed behavior.
Sixteen dispatch cases check both handler-selector branches, thread error numbers, and preserved Windows error state.
The CPU keeps hardware faults masked throughout these checks.

The packet fixture passes 2,160 groups with 45 actual object origins per configuration.
It composes actual descriptor startup, all twelve query providers, the complete packet builder, and masked CRT handling.
It covers background execution, both server tick branches, and output overlap with the original public argument.

Both fixtures seed a real Windows TLS slot with the actual thread-data initializer.
They use the actual thread-data getter and error-number provider.
The first-use allocator and fatal thread-data paths remain unentered and guarded.
Borrowed game-state views remain fixture inputs. They earn no storage credit.
Real Windows exception delivery and arbitrary application exception handlers remain unchecked.
No original executable runs. These checks run only reconstructed fixtures after an import check.


## Descriptor startup and quantizer frames

This packet corrects three existing functions. It adds no native function credit.
The evidence packet is `.local/core/track-descriptor-frames-v1`.

| Address | Complete bytes | Purpose |
| --- | ---: | --- |
| `005A1D30` | 176 | Initialize seven existing descriptor owners |
| `005BEA40` | 118 | Initialize a descriptor and overwrite its fifth public argument |
| `005BEAC0` | 45 | Quantize a value with the actual nested FTOL provider |

The complete bodies retain 339 native bytes and 108 instructions after checked code and data bindings.
Five neighboring functions retain all their previous bytes and relocations.
The control-flow ledger checks all instructions, joins, returns, and both entry residues.
The x87 ledger checks all paths and declared callee stack effects.

Startup retains seven twenty-byte call packets. It removes eighty pending bytes, then sixty pending bytes.
The constructor uses its actual incoming words. It reads the span again after earlier descriptor stores.
Its fifth incoming word receives the upper bound before the later signed integer load.
An output buffer at the first public argument also overwrites the span before its final read.

The quantizer saves only ESI before FTOL. The nested result occupies original entry addresses S-24 through S-17.
The regression puts the descriptor bounds at those addresses. Both bound loads follow the actual FTOL write.
The prior reconstructed quantizer fails this check in Debug and Release. The corrected body passes.
`baseline-regression.json` retains the old objects, gated reconstructed executables, failure output, and input hashes.

Two complete readonly range owners at `006F6EDC` and `006F6EE0` add eight bytes.
The proof checks PE permissions, exact payloads, typed references, independent neighbors, and prior owner overlap.
Existing storage supplies all seven descriptors and both scale outputs. It earns no new owner credit.

The descriptor fixture passes 130 groups in each configuration using fifteen actual origins.
It uses the actual acos, classifier, precision control, quantizer, and FTOL providers.
It checks twelve floating-point control settings with fast mode and the default control setting with normal mode.
The separate packet fixture passes 1,080 groups with 34 actual origins per configuration.
It uses actual startup values instead of controlled descriptor coefficients and bounds.
Both normal fixtures consume the exact current Debug and Release archive members.
It retains all twelve actual query providers, three clock branches, public-word probes, and overlapping packet output.

These earlier fixtures omit the existing CRT dispatcher `006D7209`. A failing guard rejects entry outside their tested scope.
No host math function supplies a production result. Numeric exception paths remain unqualified.
Borrowed model and query inputs remain controlled storage views with no owner credit.
Private return addresses, exceptional fault state, and complete service startup remain unproved.
Only reconstructed fixture executables run. Original game components and assets stay local.

## Car packet queries and scalar constants

Twelve complete Main bodies cover 597 native bytes and 192 instructions.
The evidence packet is `.local/core/car-packet-queries-v1`.

| Entries | Native bytes | Recovered behavior |
| --- | ---: | --- |
| 00555120, 00555060 | 35 | Capture the flag mode and return the raw current mode |
| 00554FA0, 00554F10 | 65 | Return an x87 sample and scale or clamp the rate |
| 005550C0, 005550A0, 00555080 | 143 | Classify motion with the native x87 comparisons |
| 005A2250 | 40 | Select a result from three pending caller words |
| 005A1DE0, 005A1E30, 005A1E40 | 271 | Select the model, retain partial EAX results, and test the motion ratio |
| 00551950 | 43 | Return the selected motion sample in ST0 |

Nine bodies match all 522 native bytes after checked code and data bindings.
Three small integer helpers use readable C++ for the remaining 75 bytes.
The x87 bodies retain extended precision, comparison widths, unordered decisions, and raw register results.
The enabled query sets only AL. Its caller tests only AL.

The ratio body retains its twelve local bytes and the two pending motion selectors.
Its final numerator and denominator reuse earlier stack words at their original addresses.
It retains both saved registers and the original eight-byte argument cleanup.
The model query captures the frame pointer before removing its pending model index.

Eight complete readonly scalar owners cover forty bytes.
They start at `006ECFF8`, `006F51F4`, `006EF6C8`, `006EF7F8`, `006F5A54`, `006F6F10`, `006F49DC`, and `006F6F0C`.
The proof checks original PE bytes and permissions, typed references, independent next references, and existing owner overlap.
Existing canonical constants supply one, five, one half, and the speed threshold.
Eight writable query inputs remain borrowed views with no complete owner credit.

The query fixture passes 1,155 groups in each configuration using fourteen actual object origins.
It uses twelve x87 precision and rounding settings and retains two existing x87 stack values.
Checks cover signed mode decisions, motion selectors, partial EAX, unordered inputs, rate clamps, ratio decisions, and both model paths.
The connected packet fixture passes another 1,080 groups per configuration using 23 actual origins.
It runs the complete 523-byte builder with all twelve queries and actual packet, quantizer, model, and clock providers.
Checks cover the background counter, server counter fallback, and selected server tick branch.
One caller checks the overwritten original output argument. Another places the output at that exact public argument address.
Both retain the pending query words and check frame copies, raw EAX, and x87 balance.
The separate output-buffer case also checks guard bytes.
The fixtures supply explicit borrowed storage. These buffers do not prove native storage extents.
Complete downstream provider frames, private return addresses, and exceptional fault state remain unproved.
No original game component runs.

## Embedded car interface and its table

Eighteen complete Main bodies cover 1,343 native bytes and 418 instructions.
The evidence packet is `.local/core/embedded-car-interface-v1`.

| Entries | Native bytes | Recovered behavior |
| --- | ---: | --- |
| 004F6190, 004F6200 | 250 | Prepare the embedded car state and select its update path |
| 004F6290, 004F62A0 | 10 | Clear only AL and return the canonical x87 zero |
| 004F62B0, 004F62C0, 004F62D0 | 46 | Reach the actual damage, snapshot, and restore providers |
| 004F62E0, 004F6300 | 60 | Select the model auxiliary record and return enabled views |
| 0052E820 | 127 | Select the car lane record |
| 004233A0, 0055A770 | 35 | Read the configuration flag and mask the current context |
| 00432CF0, 0051A730 | 178 | Map the configuration and copy its model setup fields |
| 005F6020 | 79 | Restore ordered car samples and two three-word vectors |
| 005A1430, 005A1440 | 35 | Read narrow flags and return the enabled record views |
| 005A2040 | 523 | Build the packed car status packet |

The readonly owner at `006F3DC4` contains ten function pointers and covers forty bytes.
Both constructors install this table. A separate table starts at `006F3DEC`.
The previous unsized declaration now names a byte view of the complete assembly data owner.
The owner proof checks original PE permissions, literal references, ten targets, and current archive overlap.

Twelve bodies preserve the original call frames and match all 1,171 native bytes after checked symbol bindings.
Six smaller helpers use readable C++ for the remaining 172 native bytes.
The packet retains pending words across no-argument queries before the three-argument selector reads them.
It also retains the native overwrite of its original public output argument.

An independent review found a draft copy helper that reread its overwritten public argument in Debug.
The corrected helper captures the record base once. Its public-argument alias check passes in both configurations.
The packet preserves the failed draft and its failure evidence before qualification.

The connected fixture passes 790 groups per configuration with fourteen actual object origins.
It covers setup fields, signed counts, copies, partial EAX, damage snapshots, auxiliary records, and selected lane mapping.
That checkpoint gives the 523-byte packet path static qualification and leaves nine genuine query dependencies unresolved.
The later car-query packet supplies those dependencies.
Restore, alternate update, and alternate lane paths retain explicit runtime coverage limits.
Borrowed context, map, template, and configuration data receive no new owner credit.
Private frame aliases and complete downstream provider equivalence remain unproved.

## Car snapshot descriptor and protected-double construction

Nine complete Main bodies cover 1,912 native bytes and 675 instructions.
The evidence packet is `.local/core/svcar-descriptor-v1`.
Its capture lists candidates; the final audit records the qualified bodies.

| Entry | Native bytes | Recovered behavior |
| --- | ---: | --- |
| 0040C1F0 | 141 | Initialize the eight-byte protected-value pool |
| 004F6560 | 616 | Allocate and initialize a protected double record |
| 005BEF60 | 49 | Allocate and construct SVCarDescriptor |
| 005BEFE0 | 211 | Initialize the complete car descriptor |
| 005BF290 | 138 | Copy the selected car record, transfer bytes, and publish the object |
| 005C1320 | 6 | Return the class-name address |
| 005C1330 | 120 | Release protected records and optionally free the object |
| 0059BD70 | 97 | Find or publish a car descriptor in the service tree |
| 0059CF40 | 534 | Insert and balance a red-black tree node |

The readonly table at `006F766C` owns twelve bytes and three function pointers.
The writable name at `00752FB4` owns sixteen bytes, including its terminating zero.
Independent next owners start at `006F7678` and `00752FC4`.
That packet left `006F3DC4` as an unsized borrowed view, with no owner credit.
The later embedded-interface packet proves and supplies its forty-byte owner.

The constructor preserves allocation order, fresh pointer reads, and packed field writes.
The archive preserves pending arguments across callbacks. Deletion reads its flag after the lock callbacks.
Tree insertion retains the original allocation output and public key-pointer words.
Its helper frame stays below the lowest word published by the actual allocator graph.

The Main timestamp tail at `005CFCFC` now uses the real import cell at `006E96D4`.
The complete RTS export at `10012F00` has 27 bytes and ten instructions.
It writes two result words that overlap the double constructor's earlier initialization arguments.
The caller preserves those writes. The former intrinsic-only Main implementation did not preserve this behavior.
The Main correction receives no new-body credit. The new RTS body belongs to Physics.
One four-byte import cell is glue, with no native owner credit.

Both normal configurations pass 159 connected groups using thirty actual object origins.
These checks cover allocation failure, packed fields, deletion flags, tree balance, archive failures, and the clock-word overlap.
Five ABI bodies match all 615 native bytes after checked bindings.
Separate checks match the complete timestamp, Main tail, and import cell in both current archives.
Independent reviews found no issue in the five ABI bodies, three larger readable bodies, or owner bounds.

Heap, archive, and critical-section services use controlled boundaries in these checks.
Private stack aliases, raw fault locations, and arbitrary replacement clock behavior remain unqualified.
This packet does not close the full game graph or prove startup registration.

## Background snapshot descriptors and comparisons

Nineteen complete Main bodies cover 1,392 native bytes and 534 instructions.
Four complete owners add 68 bytes. This work adds no import glue.
The evidence packet is `.local/core/background-snapshot-objects-v1`.
Its native capture also lists seven candidates that receive no recovery credit.

| Entries | Native bytes | Recovered behavior |
| --- | ---: | --- |
| 005BF320, 005BF440 | 95 | WeekendInfoDescriptor and SessionInfoDescriptor factories |
| 005BF3A0, 005BF4B0, 005BF4D0 | 89 | Descriptor construction and three ordered session reads |
| 005BF0C0 | 91 | Forward DWORD copy of the selected car record and its enabled flag |
| 005BF3F0, 005BF570 | 181 | Archive transfers, release order, and service publication |
| 005C13B0, 005C13E0 | 12 | Class-name addresses |
| 005C13C0, 005C13F0 | 64 | Deleting destructors with early flag capture |
| 0059BD30, 0059BD40 | 20 | Two service pointer stores |
| 0056E6B0 | 21 | Configuration copy in 43 DWORDs and one byte |
| 0056E810, 0056E8E0, 0056EA60 | 615 | Strings, packed options, signed entry counts, and x87 pair comparison |
| 0040C120 | 204 | Protected-double pool return with atomic bucket claims |

The factories keep the allocation output at the original stack word.
Archive calls keep their pending object words through service acquisition.
Weekend failure publishes null before release. Session failure releases before publishing null.
The car copy reuses the existing model-record owner. Session capture reuses the existing unsized session-index view.
Neither source receives a second owner or an invented storage extent.

The comparisons retain their partial EAX returns and narrow read order.
The pair comparison retains the original x87 status and unordered result.
The pool return keeps its signed bucket rules, fresh pointer reads, and public pointer overwrite.

Two complete three-slot tables occupy 006F7678 and 006F7684.
Their six targets are actual recovered providers.
Two terminated, writable class names occupy 00752FC4 and 00752FDC, with 22 bytes each.
Table and string padding receive no owner credit.

The snapshot checks pass 27 groups per configuration with actual allocator, service-acquire, import-tail, and model-data providers.
Lower allocation, archive I/O, release, and free services remain explicit fixture boundaries.
Separate comparison and pool checks pass 112 groups per configuration.

The SVCarDescriptor constructor, factory, archive, destructor, and background tree insertion remain outside this batch.
The complete background service and game remain unqualified.
Private return addresses, incidental registers, exceptional fault states, and arbitrary private-frame aliases remain unproved.


## Session engine registered shutdown

Seven complete Main bodies cover 1,829 native bytes and 518 instructions.
They add no storage owners or import glue.
The evidence packet is `.local/core/server-session-shutdown-v1`.

| Entry | Bytes | Contract |
| --- | ---: | --- |
| 0054F880 | 717 | Float record destruction, three actual pool returns, fresh receiver fields after each return |
| 005A33E0 | 10 | Construct the alternate engine before exit registration |
| 005A3400 | 12 | Register alternate cleanup and retain the full return value |
| 005A3410 | 534 | Release all sixteen alternate engine records in native order |
| 005A3630 | 10 | Construct the primary engine before exit registration |
| 005A3650 | 12 | Register primary cleanup and retain the full return value |
| 005A3660 | 534 | Release all sixteen primary engine records in native order |

The callbacks release the final integer record, seven float records, two record destructors, and the existing six-record base cleanup.
Each cell return precedes a fresh read of the next encoded or check pointer.
Each next key read follows lock deletion while that lock argument remains pending.
The native callbacks end with a jump to the base cleanup.
Data words 0071E028 and 0071E02C reference the complete startup entries.
The readable source composes that same cleanup sequence through existing providers.

The float destructor matches the complete native integer destructor under proven pool and minimum bindings.
Their emitted 230-byte bodies also match through RET under those bindings and eleven checked relocations.

The four startup and registration bodies match all 44 native bytes except their proven relocations.
A separate native control-flow check proves stack joins, returns, and terminal jumps for all seven bodies.

Private and normal Debug and Release checks pass 708 base groups and 1,164 probe groups per configuration.
They compose forty actual objects, or thirty-nine with controlled lock lifetime calls.

Both engine slots run through actual construction, configuration, advancement, and registered cleanup.
Checks cover both cleanup orders, all 48 cells per engine, failed registration, and exit-array relocation.
A lock deletion probe changes the next record key and checks the fresh capture.
Clock, lower CRT heap and lock services, and native constant views have explicit fixture boundaries.
No engine backing array receives production owner credit.
The normal checks use current archive members for all actual providers.

The full engine storage extents and native CRT invocation remain unproved.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
No original executable ran. All original assets and private evidence remain local.


## Session engine construction and configuration

Six complete Main bodies cover 2,656 native bytes and 848 instructions.
They add no data owners or import glue.

| Entry | Bytes | Contract |
| --- | ---: | --- |
| 004F6320 | 564 | Float record construction, three actual pool cells, captured key before clock, fresh key afterward |
| 0054FB50 | 46 | Protected float getter, two pending lock words, native result word read after unlock |
| 005A33F0 | 13 | Alternate engine startup with random slot one |
| 005A3640 | 13 | Primary engine startup with random slot zero |
| 005A38B0 | 745 | Complete engine construction, sixteen protected records, late slot read, original public default word |
| 005A3C00 | 1275 | Complete profile application, actual twelve-byte scratch, original public word, protected writes and random response |

The constructors use the existing pool algorithm and actual protected-value providers.
The engine constructor retains all initialization offsets and native order.
Its final six setters share the original public argument word.
The float constructor captures its key before the clock call and reads the current key afterward.
The getter matches all forty-six native bytes except two proven call relocations.
Both startup entries match all thirteen bytes except their proven data and call relocations.

Configuration retains the first profile pointer through three integer writes.
It reads the original public pointer again after the first float setter.
Later conversions and setters overwrite that same public word.
The heading word is captured before clearing its possible scratch alias.
The source retains pending unlock words, the early random slot, unsigned seed construction, and floating operation widths and order.
Actual pool, protected-value, random, response, and conversion providers compose in private Debug and Release checks.
Independent source reviews cover all six bodies.
Normal Debug and Release archive-member checks pass for all six bodies.
Configuration passes 29,832 base groups and 55,464 probe groups per configuration.
Construction passes 4,656 base groups and 5,712 probe groups per configuration.
Both checks retain twelve floating-point control settings. Clock services remain controlled boundaries.

The coefficient views and both complete engine storage extents remain unproved.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
No original component ran. All original assets and private evidence remain local.

## Session engine advancement

Five complete Main bodies add 2,142 native bytes and 616 instructions without new data owners.
They supply the full session advance method, direction update, level update, response calculation, and polynomial provider.
The evidence packet is `.local/core/server-session-advance-v1`.
Fresh native spans, retained exports, caller references, and a separate control-flow review provide evidence.
The existing session-step caller now has an actual advance provider.

The direction, level, and advance entries retain their original 68-byte, sixteen-byte, and twelve-byte exposed packets.
Their readable helpers receive the actual public argument addresses.
The direction update retains captured integer phases and fresh protected values after lock calls.
The level update retains the captured fourth pointer and replaces its original public word with the first noise sample.
The advance method captures session and time words before the direction call. It reads the track pointer after that call.
Both final XOR calls write the original public words.
The final random seed read occurs after the response call.

Pending lock and random arguments retain their native values and combined cleanup.
Floating-point operations retain native order and operand widths across twelve control settings.
The advance source shares one load that appears in two mutually exclusive native branches. Its static proof records that difference.
The complete 54-byte response and 29-byte polynomial bodies match native bytes except proven relocations.
Three small outer bridges preserve the actual packets and receiver.
The reused 101-byte normalizer and 39-byte conversion provider also pass complete native-byte checks.

Private Debug and Release checks pass 216 groups with seventeen actual provider objects.
The lock-boundary probe passes 6,612 groups with sixteen actual provider objects.
The checks compose actual random, XOR, conversion, normalization, and data providers.
The base also composes actual lock providers and Windows critical-section services.
Probes cover pending lock words, public time rewrites, scratch aliases, fresh fields, and captured values across controlled lock mutations.
Independent review finds no concrete mismatch in the bounded source and native contracts.
Normal Debug and Release checks pass with current archive members.

The scalar and polynomial constants remain native views without complete production owners.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
The full game remains incomplete. No original component ran.

## Protected integer lifetime

Six complete Main bodies add 2,774 native bytes and 918 instructions without new data owners.
They supply record construction, destruction, reading, lazy pool initialization, relocation, and cleanup of six parent records.
The evidence packet is `.local/core/protected-integer-lifecycle-v1`.
Fresh native spans, retained exports, and caller references provide separate evidence.
The sources reuse the existing integer and float pool layouts, algorithms, and storage owners.

Construction allocates the key, encoded value, and check value in native order.
It captures the key pointer before publishing the check pointer. It reads the key pointer again after the clock query.
The original extra `0x20` word remains pending through lock initialization.
The getter retains both pending lock words and captures its result before unlock.
Its complete 38-byte body matches the native bytes except two call relocations.

Lazy initialization retains field publication, free-list order, and readiness before the clock query.
Relocation reads the current public pointer after lazy key refill.
It captures the cell value before atomic operations overwrite that original argument word.
Every atomic increment and decrement reuses the actual public word. The final replacement store occurs after returning the old cell.
Destruction retains fresh receiver fields and bucket pointers after earlier aliased writes.
Parent cleanup returns eighteen cells from six records and destroys their locks in native order.

Private Debug and Release checks pass fourteen groups with thirteen actual objects.
They compose the actual lock providers and Windows critical-section services with the actual integer and float pool providers.
The separate lock-boundary probe passes seventeen groups with eleven actual objects.
Checks cover public argument aliases, reentrant lazy initialization, fresh fields, pending words, and side effects before allocation faults.
The emitted audit checks original external call bindings and counts, atomic flag use, and the exact getter bytes.
Independent native-code review finds no substantive mismatch.
Normal Debug and Release archive checks pass with all six actual providers.

Clock queries remain controlled fixture boundaries. The probe also controls lock services.
Readable helpers add private frames. Incidental registers, arbitrary private-frame aliases, concurrent instruction timing, and exceptional fault stacks remain unproved.
The complete game and parent constructor graph remain incomplete. No original component ran.

## Protected integer storage

Five complete Main bodies add 1,063 native bytes and 398 instructions and four complete data owners.
The owners add 1,553 bytes.
The bodies supply the integer setter at `005A5620` and its key refill, allocation, free, and initialization providers.
The evidence packet is `.local/core/protected-integer-pool-v1`.
Fresh native spans cover every instruction. Retained decompiler output and caller references provide separate evidence.

The setter retains the native eight-byte scratch frame, initial lock packet, and final unlock packet.
Its input pointer remains in the original public argument word.
It reads that pointer after the first clock query and again after unlock.
The initial decode uses the original scratch position. The three relocation paths retain independent clock masks and initialization order.
The final return reads the current input value.

The pool uses atomic increment and decrement operations with the native zero test.
Allocation retains fresh bucket pointers, free-list changes, and signed loop limits.
Free scans for the least populated available bucket below 384 cells. Its default choice remains bucket zero.
It retains fresh bucket loads after the cell write and overwrites its original public pointer word before the final decrement.
Initialization captures size and bucket count before receiver writes. It reads the original storage word after those writes.
Key refill captures both public words before any clock query and retains DWORD transfers followed by the byte tail.

Debug and Release checks pass 34 focused groups with all five bodies linked.
Additional engine fixtures pass 26 base groups and 32 probe groups with the actual integer setter and pool.
They compose twenty-one and sixteen actual objects across twelve floating-point control settings.
The emitted audit checks 51 exact wrapper bytes, address relocations, public argument access, clock masks, and atomic operations.
Shared-library checks pass against current archive members in both configurations.

The pool, backing storage, mask, and ready flag now have complete source owners.
Four native initializer packets, an inline initializer, and neighboring owners bound their complete spans.
All four spans occupy virtual-only zero data. Original padding receives no credit.
Clock and lock services remain controlled fixture boundaries. The engine probe also controls the existing random providers.
Readable helpers have private frames. Incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.
No original component ran.

## Session engine initialization

Three complete Main bodies add 1,500 native bytes and 515 instructions without new data owners.
The full engine initializer at `005A4100` contains 1,390 bytes.
Its normal helper at `005A4670` contains 22 bytes. Its separate XOR provider at `005A5820` contains 88 bytes.
The evidence packet is `.local/core/server-session-engine-v1`.
Fresh native spans, retained exports, both known engine callers, and current source bindings provide separate evidence.

The initializer retains its eight-byte outer scratch frame and all three original public argument words.
It captures the original session before callbacks and changes only its low byte at the first native store.
The sequence read occurs after the initial protected query. The track pointer read occurs after random seeding.
Later floating-point stores reuse the public sequence and track words.
The saved double occupies the original eight-byte scratch position.

Seed, normal-value, and lock arguments retain their pending lifetimes across the original calls.
The three protected writes retain decode checks, retry when the clock returns zero, key refill, relocation order, and fresh field reads.
The code reuses the actual setter for protected floats, random generators, byte XOR, and float-pool providers.
The final comparisons retain native unordered and equality behavior. The first public byte remains fresh after the integer setter.
The XOR provider captures all four public words before output writes and returns the native end pointer.
Its overlap check retains forward DWORD transfers followed by the byte tail.

Debug and Release fixtures compose eighteen actual objects and pass 26 groups each.
The separate probe of random providers composes thirteen actual objects and passes 32 groups each.
Checks cover twelve floating-point control settings, both random-state indices, tamper detection, all relocation paths, and public argument changes.
They also cover all four XOR argument words overwritten by actual output stores.
The emitted audit retains all 34 main floating-point operations in native order and width.
The complete normal helper matches 22 native bytes except its call relocation.
Independent native-code review finds no substantive mismatch.
Shared-library checks pass against current archive members in both configurations.

The integer setter at `005A5620` now has the source described in the protected integer storage section.
The constant, table, and track-value views have no proven complete storage owner.
Locks and clock queries remain explicit fixture boundaries. The probe also controls the existing random boundaries.
The readable C++ helper has a private frame. Incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.

## Session result rank allocation

Two complete core bodies add 220 native bytes and 64 instructions without new data owners.
They allocate or release ranks at `0053A490` and read profile capacity at `00595640`.
They reuse the existing rank-map initializer at `0053A460` without new body credit.
The capacity read uses canonical row base `00D8C450` plus offset `0x108` and stride `0x120`.
The code retains the original sentinels, selected-model early return, signed comparisons, and unguarded native indices.
Three menu methods add default-interface reset, initialization, and allocation through the same rank providers.
The evidence packet is `.local/network/session-results-initialize-semantic-v1`.
Its fixture composes 54 actual objects, including the prior result entries and finalizer.
The prior fixture allocation was too small for its highest result fields.
The corrected fixture reserves `0x30000` bytes and covers native accesses through offset `0x29455`.
Both private configurations pass the prior checks again with that storage.
Shared Debug and Release checks pass against current archive members. Complete native result tables and startup binding remain unresolved.

## Session selector fidelity correction

Existing selector `00509630` contains 603 native bytes and 168 instructions. This correction adds no body or data owner.
The evidence packet is `.local/core/server-session-transition-fidelity-v1`.
Fresh native instructions show a later read of the original public session argument.
The previous source could read a compiler-managed copy instead.
The corrected body preserves that public read and captures its result before later callbacks.

The outer frame reserves the native 124 bytes and preserves all four saved registers.
Its cursor remains 124 bytes below the return address. Its 104-byte packet ends at that address.
The rate, multiplier, scale, and integer conversion words use their original frame positions.
The readable C++ helper keeps its own private locals below that frame.

Pending mode and visitor words survive both initial visits.
The model word survives the packet getter, and three model-copy words remain pending through configuration, track length, and the next iterator call.
The track pointer remains pending through the sequence query. The current session remains pending through the final configuration query.
The model callback and copy callback can each replace the cursor before the next native reload.
The configuration callback can change the exposed scale word before multiplication.

Private Debug and Release checks compose nine actual provider objects per fixture.
They cover all 48 auxiliary records, actual packet construction, callback changes, public argument changes, and twelve floating-point control settings.
A separate lower-provider probe changes the pending model word during the packet getter.
Shared Debug and Release checks pass against current archive members.
Incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.
The full session engine, model copy, iterator, query, visit, and track-length providers remain explicit fixture boundaries.

## Session model type decision tree

Thirteen complete Main bodies add 1,149 native bytes and 371 instructions.
The type-provider caller now reaches the actual tree builder, recursive release, evaluator, pool operations, and startup providers.
This batch adds no data owner or import glue.

| Native address | Bytes | Behavior |
| --- | --- | --- |
| `00433660` | 771 | Allocate eleven leaves and ten split nodes, then connect the decision tree |
| `00433970` | 73 | Release each array entry and its subtrees |
| `004347B0` | 46 | Configure a split node through five actual public argument words |
| `004347E0` | 54 | Release both subtrees, then read the public deletion flag |
| `00547D30` | 10 | Initialize the pool and register its exit callback |
| `00547D40` | 69 | Initialize the metadata and 192 linked cells |
| `00547D90` | 12 | Register the native exit callback |
| `00547DA0` | 1 | Return without changing state |
| `00547DB0` | 5 | Forward to the pool binding provider |
| `00547DC0` | 11 | Bind the allocator to the pool head |
| `00547E20` | 61 | Evaluate split predicates through native x87 status bits |
| `00547E60` | 20 | Take the head cell without reading the size argument |
| `00547E80` | 16 | Return a cell without reading the size argument |

The builder retains its actual 172-byte scratch area and both pointer-array offsets.
After a split allocation fails, the first cleanup arguments remain pending through the leaf cleanup.
The initializer links 192 cells, preserves their other bytes, terminates the chain, and publishes the head last.
The complete storage extents remain genuine external views. The fixture supplies their storage.

With mode zero, the evaluator takes the second branch for less-than and unordered comparisons.
With a nonzero mode, it takes that branch for greater-than, equal, and unordered comparisons.
Both paths retain native four-byte loads, FCOMP, and status-word reads.

Private and normal Debug and Release checks pass all 21 allocation-failure positions and all eleven leaf results.
They also check twelve floating-point control settings, public argument aliases, recursive flag changes, and complete pool recycling.
Actual pool writes can overwrite the public cleanup count and array pointer. Both captured values survive those writes.
The fixture uses the actual type-provider caller and exit-registration implementation.
Only six lower CRT heap and lock services are controlled function boundaries.
Nine ABI bodies match 175 native bytes except genuine address relocations.

Evidence remains in `.local/core/session-model-type-tree-v1`.
Four startup bodies lack retained Ghidra exports. Fresh native spans and original startup references establish their entries.
Private helper frames, incidental registers, fault stacks, and arbitrary aliases into private frames remain unproved.
These bodies do not establish complete executable closure or drop-in equivalence.

## Race-result retirement and limits

Six complete Main bodies add 381 native bytes and 131 instructions.
They support the complete result finalizer documented in [Networking](networking.md).
They add no data owner or import glue.

| Native address | Bytes | Behavior |
| --- | --- | --- |
| `004F8F50` | 6 | Return the result-limits manager address |
| `004F94C0` | 122 | Check profile eligibility and return its predicate through AL |
| `0053A3C0` | 146 | Retire eligible models across all 48 result rows |
| `0053B630` | 14 | Read the session model flag |
| `0053DA40` | 31 | Copy both race totals through ordered reads and stores |
| `005956A0` | 62 | Return the complete track-class index through EAX |

The retirement path keeps model and class arguments pending through both providers.
Its session flag argument also remains pending through the interface query.
Model flags, connection state, and the session flag control retirement.
The final model callback uses a freshly loaded table after packet adjustment.

The track-class query returns zero for a missing track or kind five, one for kind zero, and three for kind four.
All other kinds return two.
Profile eligibility retains the native byte limits, unsigned comparisons, callback reads, and AL result.
The totals copy reads its second input after the first output store, including overlapping views.

Evidence remains in `.local/network/race-result-finalize-semantic-v1`.
Storage-manager extents and lower fixture boundaries remain explicit.
Complete executable closure and drop-in equivalence remain unproved.

## Server model profile and activation

Three complete Main bodies add 645 native bytes and 197 instructions.
They implement the profile builder at `00411A50` (214 bytes), activation at `004F5AB0` (325 bytes), and notification at `00538D70` (106 bytes).
The existing installer now has both native providers. This batch adds no data owner or import glue.

The profile builder clears 230 bytes, copies three text fields, and preserves the native scalar read order.
Its first two copy argument groups remain pending through the second copy call.
Checks cover overlapping source and destination ranges, including output over both public argument words.

Activation uses a 104-byte packet buffer directly below its actual public return address.
It retains the mode byte, signed serial comparison, wrapping increment, ordered field stores, and fresh model identities after callbacks.
Notification captures its public identity after the first interface query, then uses that identity for thirty callbacks.
The auxiliary initializer and profile copy providers are existing bodies with no new credit.

Evidence remains in `.local/core/server-model-installation-v1`.
The native audit records full byte spans, direct call targets, instruction counts, and original hashes.
Focused fixtures separate actual generated functions from controlled lower service boundaries.
Debug and Release checks pass against normal archive members.
A separate fixture uses exact generated ranges for the packet constructor, header, twenty-one value writes, state setter, and interrupt accessor.
Session-model copying, track preparation, phase queries, interface callbacks, and packet-value services remain controlled boundaries.
They do not establish complete executable closure.
Private helper frames, incidental registers, fault stacks, and exceptional aliases remain unproved.

## Server return to the lobby

Fifteen complete Main bodies add 1,362 native bytes and 417 instructions.
The ready-message handler now reaches the actual server cleanup, local-player reassignment, context updates, and selection limits.
This batch adds no data owner or import glue. Fifteen other dispatcher branch providers remain unresolved.

| Native address | Bytes | Recovered behavior |
| --- | --- | --- |
| `004018B0` | 20 | Clear a nonzero selected model pointer |
| `004F5E70` | 128 | Build and copy a model profile, activate the model, and publish its current context |
| `004F7FE0` | 266 | Mark a model removed from other active contexts |
| `004F8DC0` | 61 | Refresh the session selection limits |
| `004F9930` | 84 | Release enabled active models and clear their current link field |
| `004F9CD0` | 414 | Return the server to the lobby and restore the local player |
| `004FA2C0` | 133 | Reject a blocked ready request or return to the lobby |
| `00509970` | 8 | Clear the pending phase byte |
| `0050F1B0` | 5 | Tail-call the selected model clear |
| `00538C70` | 74 | Release twenty-six named interfaces and four remaining interfaces |
| `0056E1D0` | 39 | Read a nonnegative selection value through the native x87 comparison |
| `0056E200` | 38 | Read and clamp the lower selection bound |
| `0056E230` | 38 | Read and clamp the upper selection bound |
| `0056E260` | 48 | Read and clamp the selection threshold |
| `0056E290` | 6 | Read the ready-block byte and retain incoming upper EAX bytes |

The lobby path checks the phase and signed phase count before the initial session and interface cleanup.
It retains the phase argument through sequence selection and the context visitor.
Local-player reassignment captures the model index and sender before model cleanup.
Six arguments remain on the stack through cleanup, installation, removal updates, and the final sender-index query.
The removal loop also retains both index arguments through its first timestamp store and second index query.

The model installer retains its 232-byte scratch area beside the actual return address.
It captures the destination index before the profile callback and keeps the original input pointer through later callbacks.
Forward word copies preserve overlapping input. The final context read uses the actual public argument slot after activation.
The active-model iterator also sits beside the actual return address and reloads its pointer after release.

Disabled lower and upper bounds replace only AL with `FF` and retain the remaining return bits.
A nonpositive threshold clears only AL and leaves its stored value unchanged.
The floating-point getter retains negative zero and the native result for a value that is not a number.
The refresh repeats both bound queries for every pair and stores the floating-point result as four bytes.

Private and normal Debug and optimized Release fixtures pass with fourteen actual objects and a separate thirteen-object callback probe.
They compose existing configuration, timestamp selection, model storage, iteration, selection, release, phase, record-state, and reply providers.
Four emitted bodies match their complete native instruction bytes except original address relocations.
Evidence remains in `.local/core/server-lobby-return-v1`, with bounded LLVM instructions and retained Ghidra output.

The model profile builder and activation now use the bodies described above.
Fixtures control those boundaries, network contexts, session advancement, interface queries, formatting, submission, and unresolved storage.
No complete executable link, private helper frame match, incidental-register match, fault-stack match, or full-game compatibility follows.

## Server configuration requests and limits

Ten complete Main bodies add 837 native bytes and 289 instructions.
The existing dispatcher now reaches the actual configuration request handler at `004F9FA0`.
Its legacy source name contains `chat`, but its native input contains a track name and session configuration.
At that checkpoint, sixteen other transfer branch providers remained unresolved.

| Native address | Bytes | Recovered behavior |
| --- | --- | --- |
| `004F9780` | 185 | Copy configuration, mark active contexts, and publish the sequence and response value |
| `004F9E70` | 76 | Format and submit the typed model reply |
| `004F9EC0` | 212 | Check slot and duration limits |
| `004F9FA0` | 201 | Check sender flags and track name, then reject or apply the configuration |
| `00544BC0` | 23 | Select a nonzero timestamp value different from the previous sequence |
| `0056E100` | 45 | Read the active mode flags in native order |
| `0056E130` | 27 | Check the active mode and limit flag |
| `0056E190` | 17 | Read the duration limit and replace negative values with zero |
| `0056E1B0` | 17 | Read the slot limit and replace negative values with zero |
| `00595670` | 34 | Read the track kind through the existing track-name lookup |

The duration loop uses the x87 floating-point unit and keeps its running sum in an extended-precision register.
It stores the final sum as a 32-bit float in the actual second public argument slot.
Signed lap counts use the native weight table. The sentinel lap count contributes nothing.
The final comparison retains the native unordered result for a value that is not a number.
The first public argument slot holds the final integer duration limit.

The configuration copy uses forward 32-bit words and one final byte, including overlapping input.
Context iteration uses the actual first public argument slot and retains the captured input and response pointer.
The reply retains its 84-byte scratch area beside the actual return address.
Its four formatter arguments remain on the stack through submission, which returns the full provider result.

Private and normal Debug and optimized Release checks pass, including all twelve x87 precision and rounding combinations.
A second fixture composes the actual track lookup, text comparison, context iteration, context state, context index, and phase providers.
Controlled boundaries supply timestamps, formatting, submission, and storage. Locale locking remains unentered in that fixture.

The emitted reply matches all 76 native bytes except its two call relocations.
Fresh LLVM instruction ranges and retained Ghidra output remain in `.local/core/server-configuration-validation-v1`.
No fresh decompilation, complete storage owner, full component link, incidental-register match, or fault-stack match follows.

## Command-list startup and replies

Seven complete Main bodies add 496 native bytes and 167 instructions.
Five exact owners add 41 bytes. This batch adds no import glue.
The source connects native startup, command lookup, table dispatch, enumeration, replies, and cleanup.

| Native span | Body | Bytes |
| --- | --- | ---: |
| `004FDB60..004FDB65` | Call a command action without arguments | 6 |
| `005A6130..005A6139` | Run command startup and register cleanup | 10 |
| `005A6140..005A6167` | Initialize and attach the list command | 40 |
| `005A6170..005A617B` | Register its exit callback | 12 |
| `005A6180..005A619D` | Publish the base table and detach | 30 |
| `005A6290..005A63D0` | Enumerate the current command tree | 321 |
| `005A6670..005A66BC` | Copy and submit a command reply | 77 |

The startup entry retains its actual exit-registration result.
The initializer writes the name, action, and derived table before it calls the existing attachment provider.
Cleanup captures the name before it publishes the base table, then detaches only a named command.
The callback interface preserves the ignored public text word through its no-argument action call and returns the full action result.

The descriptor at `00E0BD70` owns sixteen loader-zero bytes.
The derived table at `006F3E80` and base table at `006F3E84` each own one pointer word.
They bind the actual callback interface and canonical purecall provider.
The distinct mutable name and separator at `00751670` and `00751680` own fourteen and three bytes.
The original cell at `0071E068` points to the startup entry.
That cell supplies bounded startup evidence. This batch does not own its enclosing table or add automatic C++ registration.

Enumeration walks the current tree without a rebuild.
It retains its actual 88-byte scratch area beside the real return packet.
It captures the initial separator length, then reads its current word and final byte for each append.
It reloads each name after a reply callback and reads the successor after all current-node work.
The append uses forward DWORD copies, then individual bytes.
A long name can precede a pending shorter line. A 78-byte name can cause an empty-line reply.

Each reply retains its actual 84-byte scratch area and three pending copy arguments through submission.
The existing bounded-copy provider copies 79 bytes, and the reply forces the final text byte to zero.
The reply reads the current context after that copy and includes the type word and terminator in its byte count.

Evidence remains in `.local/core/server-command-list-v1`.
Fresh LLVM ledgers cover every native byte, instruction, branch, and external tail transfer.
A complete original text scan records references to all five owners. The canonical owner scan finds no overlap.
Retained Ghidra output supplies context. No fresh decompilation is claimed.
Private Debug and Release fixtures compose the actual registry, pool, comparator, lookup, acceptance, node, and tree providers.
They cover ordering, duplicate keys, text boundaries, callback changes, stack adjacency, pending words, startup, and cleanup.
A second fixture uses the actual recovered bounded-copy provider.
Normal Debug and Release fixtures, emitted-code audits, and exact current archive-member checks pass.
Exit registration, transfer submission, lowercase, and unentered formatting, scanning, allocation, and purecall paths remain explicit fixture boundaries.

The command reply context and last-command buffer remain genuine unowned views.
Complete startup-table integration, private helper frames, fault stacks, live transport, and full server compatibility remain unproved.
No original executable or DLL runs.

## Server command registry and pool

Twelve complete Main bodies add 1,614 native bytes and 531 instructions.
They supply both missing registry providers used by command acceptance and lookup.
Four exact writable owners add 3,627 bytes. This batch adds no import glue.

| Native span | Body | Bytes |
| --- | --- | ---: |
| `005A61A0..005A61F2` | Obtain and initialize the registry | 83 |
| `005A6200..005A6289` | Clear the command tree at exit | 138 |
| `005A63E0..005A6482` | Rebuild the tree from registered commands | 163 |
| `005A65E0..005A6600` | Prepend a command registration | 33 |
| `005A6610..005A6662` | Unlink a command registration | 83 |
| `005A67A0..005A6A01` | Insert and balance a command node | 610 |
| `005A6A10..005A6B18` | Recycle a complete subtree | 265 |
| `005A6B20..005A6B31` | Pop a free node | 18 |
| `005A6B40..005A6BAA` | Obtain and initialize the node pool | 107 |
| `005A6BB0` | Return from the distinct pool exit target | 1 |
| `005A6BC0..005A6C01` | Initialize a pool at a supplied address | 66 |
| `005A6C10..005A6C3E` | Rebuild a pool free list | 47 |

The registry owns twenty tree bytes, one dirty byte, and a packed list pointer at byte 21.
Its 25-byte owner excludes the three alignment bytes before the independent float at `00E0BD54`.
The pool owns 128 cells of 28 bytes, followed by four metadata DWORDs.
Its complete extent is `00FA8D80..00FA9B8F`, with 3,600 bytes.
Two separate guard bytes complete the new ownership count.
The original writable section supplies loader zeros for all four owners.

Insertion uses the existing node initializer, allocation-name owner, and command comparator.
It retains both actual public argument homes through callbacks.
The source keeps native rotations, recoloring, duplicate keys, failure output, and the 128-node limit.
It does not add a heap fallback.
Rebuild retains the actual 16-byte scratch layout and follows each current registration link after insertion.
Cleanup reads the right child before it clears the left link, then recycles each node in native order.

Each initialization sets its guard before exit registration and retains initialized state after registration failure.
Subtree release checks the pool guard again after the first registration callback.
The generic pool methods retain unsigned end tests, fresh stride reads, and overlapping metadata writes.
Command removal captures a removed head's successor before the next registry query.

Evidence remains in `.local/core/server-command-registry-v1`.
Fresh LLVM ledgers cover every native byte, instruction, and local branch.
A complete original text scan records direct references to all four owned spans and their neighboring state.
Retained Ghidra output supplies context. No fresh decompilation is claimed.
Private Debug and Release fixtures cover all tree rotation patterns, duplicate keys, pool exhaustion, public argument changes, and registration lifetimes.
They compose the actual command comparator, lookup, node initializer, and allocation-name owner.
A second fixture composes the actual CRT exit registrar, append method, and registered registry and pool callbacks.
Lowercase, lower CRT services, and unentered formatting, scanning, transfer, and allocation paths remain explicit fixture boundaries.
Normal Debug and Release fixtures, emitted-code audits, and exact current archive-member checks pass.
The archive now binds both existing chat references to their unique registry providers.

The last-command buffer and seventeen transfer branch providers remain genuine gaps.
Existing provider limits, private helper frames, fault stacks, and complete server compatibility remain unproved.
No original executable or DLL runs.

## Server chat decode and command lookup

Five complete Main bodies add 871 native bytes to the core inventory.
They supply three missing chat branches in the existing server transfer dispatcher.
Five exact mutable format owners add 44 payload bytes. This batch adds no import glue.

| Native span | Body | Bytes |
| --- | --- | ---: |
| `005B6030..005B6189` | Decode flags, prefix, and chat text | 346 |
| `005A66C0..005A6709` | Format and submit a chat error | 74 |
| `005A6710..005A6795` | Accept a command prefix and dispatch its text | 134 |
| `005A6490..005A6530` | Find and call a command handler | 161 |
| `005A6540..005A65DB` | Compare command keys | 156 |

The decoder retains its actual 80-byte scratch area beside the return address and five public arguments.
The scanner writes flags into the fifth actual public word.
The formatter arguments remain pending through the scanner call.
Prefix stores retain their native order, and the flags destination remains live after the final formatter call.
The four timestamp formats also supply the existing client text provider, without duplicate owner credit.

The error reply retains its 84-byte scratch area and four pending formatter arguments through transfer submission.
Command acceptance retains the native upper EAX bits on each partial result.
Lookup reads the actual public text after the rebuild and comparator callbacks.
The comparator retains signed character arguments, whitespace rules, fresh reads, and both pending lowercase words.

Evidence remains in `.local/core/server-chat-decode-v1`.
Fresh LLVM ledgers cover all 871 bytes and 344 instructions. Retained Ghidra output supplies context.
No fresh decompilation is claimed.
Private Debug and Release fixtures cover actual public argument changes, pending stack arguments, numeric boundaries, and partial register results.
The actual lookup and comparator compose with controlled registry, rebuild, lowercase, and virtual-handler boundaries.
The decoder and reply compose with controlled formatter, scanner, and submit boundaries.
Normal Debug and Release fixtures, emitted-code audits, and exact current archive-member checks pass.
The archive binds the three existing dispatcher references and four client timestamp references to their unique providers.

The command registry getter and rebuild now have complete source in the registry section.
The last-command buffer remains an unowned view. No fixture boundary receives recovery credit.
Seventeen branches in the transfer dispatcher still need genuine function providers.
Private helper frames, fault stacks, live transport, and complete server compatibility remain unproved.
No original game component runs.

## Full server transfer dispatch

Three complete Main bodies add 1,443 native bytes to the core inventory.
They supply the full dispatcher used by the existing transfer receiver and two of its missing branch providers.
This batch adds no data owner or import glue.

| Native span | Body | Bytes |
| --- | --- | ---: |
| `005A74F0..005A7A58` | Dispatch transfers, chat, and interface events | 1385 |
| `00544C00..00544C14` | Copy 24 option DWORDs forward | 21 |
| `0053B270..0053B294` | Mark and update a model time | 37 |

The full dispatcher uses readable C++ control flow behind a small frame bridge.
Its actual 544-byte scratch area remains adjacent to the real return address and four public arguments.
The two text buffers, format words, flags, and temporary output retain their native offsets.
The native jump table and identifier map receive complete byte and target checks, without new owner credit.

Chat routing retains captured payload and size, late identifier reads, low-byte intercept results, and full-width parser and formatter results.
Broadcasts reread the source context and use the current cursor after the state query.
A tail bridge retains the full outgoing identifier word at the submit provider's actual public home.
Interface events keep the captured object and table, then read their callback slot after the index query.
The CF event keeps its second virtual argument pending through that query and uses eight-byte virtual callee cleanup.
The time method keeps its captured index and reads actual public time words after the clock call.
Its subtraction retains the extended clock value until the final binary64 store.

Evidence remains in `.local/core/server-transfer-dispatch-v1`.
Fresh LLVM ledgers cover all 1,443 bytes, 489 instructions, and 316 embedded table bytes.
Retained Ghidra output supplies context. No fresh decompilation is claimed.
Private Debug and Release fixtures cover every identifier byte, scratch and public argument offsets, callback mutations, and partial result widths.
A second fixture composes actual transfer submit and RTS ring providers for broadcasts, directed chat, oversized input, and a full queue.
Normal Debug and Release fixtures, emitted-code audits, and current archive-member checks also pass.

Seventeen genuine branch handlers and two unowned data views remain unresolved. Their declarations receive no new recovery credit.
Existing provider limits, private frames, fault stacks, live transport, and complete server compatibility remain unproved.
No original game component runs.

## Server model release

Four complete Main bodies add 491 native bytes to the core inventory.
They resolve the model-release dependency in the existing server disconnect method.
This batch adds no data owner or import glue.

| Native span | Body | Bytes |
| --- | --- | ---: |
| `004F8C80..004F8D89` | Release a model across eligible contexts | 266 |
| `004F5EF0..004F5F39` | Clear the model and release its index | 74 |
| `00538DE0..00538E49` | Notify all 30 interfaces | 106 |
| `0053A550..0053A57C` | Release a mapped slot | 45 |

The release method keeps the captured model and uses its actual public reason word as the context cursor.
It reads that cursor again after the state query.
Bitmap writes retain their native order, including a fresh model-index read after the completion-bit clear.
Cleanup keeps the model across callback changes to its actual public word.
It samples identity after unlink and index after notification, before the model-interface query.
Notification captures the public identity after the first interface query and keeps it across all 30 callbacks.
The index method keeps its captured index after a slot write changes the actual public argument.

Evidence remains in `.local/core/server-model-release-v1`.
Fresh LLVM ledgers cover all 491 bytes, 151 instructions, and local branches.
Retained Ghidra output supplies context. No fresh decompilation is claimed.
Private Debug and Release checks cover public-word mutations, captured values, signed slot limits, and overlapping bitmap writes.
A second fixture composes the actual context iterator, state and index queries, phase queries, and model and race interface getters.
Other getters, virtual callbacks, and unlink remain explicit fixture boundaries.
Normal Debug and Release fixtures, emitted-code audits, and current archive-member checks also pass.

Existing provider fidelity limits, private frames, fault stacks, live transport, and complete server compatibility remain unproved.
No original game component runs.

## Server model context transfer

Four complete Main bodies add 737 native bytes to the core inventory.
They supply the model-context updater already used by server-phase and status-packet handlers.
This batch adds no data owner or import glue.

| Native span | Body | Bytes |
| --- | --- | --- |
| `004FA490..004FA625` | Send one eligible model in each permitted stage | 406 |
| `004FA630..004FA70B` | Submit the 175-byte model snapshot | 220 |
| `004FA710..004FA75E` | Submit the eight-byte model status | 79 |
| `004FDB70..004FDB8F` | Query a bit and retain the native upper return bits | 32 |

The updater captures its context before the first query.
Its actual public context word then becomes the live model iterator cursor.
It retains the two-stage completion-bit gates, one eligible send per stage, and both completion words after iterator exhaustion.
A successful submit uses the current public cursor for the final bit update.
Callbacks can therefore redirect that update or enable the second stage in the same call.

The snapshot sender captures the context before the transfer-match query and reads the model argument after that query.
It copies exactly 43 DWORDs, one WORD, and one BYTE in forward order.
The sender reads the owner again after the validity callback and retains both distinct flag-byte stores.
The status sender captures both model words before it writes either payload word.
Both senders inspect only the low match-result byte and return the full submit result.

Two small entry bridges preserve the exposed packet and actual public argument layout.
Snapshot arguments remain at packet offsets 180 and 184. Status arguments remain at offsets 12 and 16.
The snapshot padding byte remains untouched. The 32-byte bit query matches every native byte.
The larger methods use readable C++ control flow and retain different helper frames.

Evidence remains in `.local/core/server-model-context-v1`.
Fresh LLVM ledgers cover all 737 native bytes, 246 instructions, and local branches.
Retained Ghidra output supplies decompiler context. No fresh decompilation is claimed.
Private Debug and optimized Release fixtures pass with the actual model iterator.
They cover both stages, match and submit return widths, callback changes, forward overlap, public argument changes, and packet offsets.
Context and transfer callbacks and storage views remain explicit fixture boundaries.
Normal Debug and Release fixtures, emitted-code audits, and current archive-member checks also pass.

The record pool and two flag bytes remain genuine views without new owners.
Original helper frames, incidental registers, fault-stack identity, live transport behavior, and complete server compatibility remain unproved.
No original game component runs.

## Main stream argument and unlock contract

Three existing Main bodies now retain explicit public argument and memory contracts.
This work adds no body, owner, or production import glue to the inventory.

| Native span | Body | Bytes |
| --- | --- | --- |
| `006C8B1C..006C8B4C` | Shared stream opener and unlock adapter | 49 |
| `006D3B74..006D3CE3` | Mode parser and stream initialization | 368 |
| `006D3CE4..006D3DAB` | Locked stream selection | 200 |

The shared adapter now retains the four actual open arguments through the unlock call.
It captures the selected stream and result separately, as the original does.
The emitted Debug and Release adapters match all 49 native bytes after three real call relocations.

The saved Debug source removes the open arguments before unlock. The focused fixture detects its changed pending packet.
The saved Release source passes this packet case. The correction does not claim a Release failure for that fixture.
Both current configurations pass the complete stream fixture.

The parser reads the actual public filename, sharing, and stream words at their native stages.
It retains the native default flags, option rules, extra byte read after an invalid suffix, counter update, and six DWORD writes.
The selector uses volatile slot views and six explicit DWORD writes in native order.
It rereads the current table after allocation and lock callbacks, then retains the selected result across the final global unlock.

The fixtures use actual Main stream locks, stream storage, and request-counter storage.
The descriptor opener, default flags, allocator, global locks, and critical-section imports remain controlled fixture boundaries.
The counter unit also retains an unused formatter pointer.
If the fixture calls that explicit boundary, the callback fails.
Mode cases cover all initial bytes, duplicate options, failed opens, changed public words, table replacement, and the pending unlock packet.

Evidence remains in `.local/core/main-stream-open-fidelity-v1`.
Fresh LLVM and original-byte ledgers cover all 617 native bytes and local branches.
Every non-address byte matches the corresponding RTS body. These components retain separate state and providers.
Private and normal Debug and optimized Release checks pass.
The normal audit checks the current descriptor-opener edge, unique providers, exact adapter bytes, and exact archive members.
The ordinary nineteen-byte opener keeps its existing source and receives no new credit.

Only the small shared adapter has an exact emitted-byte claim.
Private parser and selector frames, incidental registers, fault stacks, real IO qualification, and complete component compatibility remain unproved.
No original game component runs.

## Main descriptor fidelity correction

Two existing Main bodies now preserve the public argument and exposed buffer contracts already recorded for RTS.
This correction adds no body, owner, or production import glue to the inventory.

| Native span | Corrected body | Bytes |
| --- | --- | --- |
| `006D7752..006D7A20` | Shared descriptor opener | 719 |
| `006D90B4..006D91D8` | Locked file resize | 293 |

The opener now uses the actual filename and sharing argument bytes.
Its security block preserves the flag byte at offset 27 and saved position at offset 12.
It captures the first masked-byte result before the descriptor flag store, then reads the public byte again before append handling.
Page-cell reads remain volatile. Callback changes to public flags and exposed scratch fields reach later native branches.

Resize now reads the actual public descriptor and size words through callbacks.
The size word becomes the saved mode. The saved position remains exactly 4,096 bytes after the exposed zero buffer.
The old helper copied both arguments into a second call frame and kept these values in separate private locals.
The corrected body uses readable control flow and an explicit public argument view.
Its original private outer frame and fault-stack layout remain unproved.

The fixture reproduces both old failures in Debug and Release using saved source copies.
Old opening passes a private tail byte. Old resize uses the old descriptor after a callback changes the public argument.
Both corrected configurations pass the same checks and the broader descriptor cases.
The fixture uses actual allocation, handle publication, descriptor locks, fill, mode changes, and descriptor storage.
Lower IO, allocation, error, mode-state, and Win32 API callbacks remain explicit controlled boundaries.

Fresh LLVM and original-byte checks cover all five supporting Main spans, with 1,524 native bytes.
Every non-address byte matches the corresponding complete RTS body.
The evidence enumerates each differing call or absolute-address field. Main has no PE base-relocation table.
This binary correspondence does not prove current C++ machine equivalence.
The existing allocator and handle setter keep their exact native adapters and receive no new recovery credit.

Evidence remains in `.local/core/main-descriptor-fidelity-v1`.
Private and normal Debug and optimized Release fixtures pass.
The normal audit checks the current caller binding, unique definitions, stack cleanup, and exact archive members.
The unchanged allocator and handle setter also match every native byte after actual relocation normalization.
Real filesystem behavior, incidental registers, arbitrary private aliases, and complete component compatibility remain unproved.
No original game component runs.

## Native descriptor-opening dependency

Five complete RTS descriptor bodies now supply the lower opener used by the existing stream parser.
They add 1,524 native bytes to physics. The core count does not change.
The chain covers descriptor allocation, handle publication, shared opening, resize, and text-mode changes.
The normal fixture reaches the new opener through the actual prior stream parser.

Addresses, callback contracts, public argument checks, and limits appear in [Physics](physics.md#native-descriptor-opening-providers).
Evidence remains in `.local/core/descriptor-open-v1`.
Default mode, permission-mask storage, and stream commit-mode storage still need qualified owners.
No storage owner or production import glue is added here.

## Native stream-opening providers

Three complete RTS bodies add 617 native bytes to the physics inventory.
They supply the previously unresolved stream opener used by concrete file opening, options loading, and peak reporting.
The core count does not change. This work adds no storage owner or import glue.

| Native span | Body | Bytes |
| --- | --- | --- |
| `10017284..100172B4` | Select a locked stream, open it, and unlock it | 49 |
| `1001ABAA..1001AD19` | Parse the mode and initialize the opened stream | 368 |
| `1001AD1A..1001ADE1` | Find or allocate a locked stream slot | 200 |

Stream selection reads the current table after each allocation and critical-section callback.
It checks a reused slot again after locking and returns the captured stream after the final global unlock.
Initialization clears only the six native fields. The character buffer, capacity, and appended lock remain untouched.
The mode parser retains prefix flags, duplicate-option rules, and the extra BYTE read after an invalid suffix.
It captures the commit mode before parsing, but reads the stream result word after descriptor opening.
The parser then increments the existing buffer counter and stores fields in native order.
The small entry adapter retains the actual pending filename, mode, sharing, and stream words through unlock.

Evidence remains in `.local/core/stream-open-provider-v1`.
Private Debug and Release fixtures compose the three new bodies, existing stream locks, and actual stream storage and buffer counter.
They check all initial mode bytes, option combinations, failed opens, changed public words, replaced tables, and selected-stream capture.
Controlled allocation, global locks, critical-section import cells, commit-mode state, and descriptor opening remain explicit fixture boundaries.
The audit matches the entry adapter's complete 49 bytes and its three actual provider relocations.
Complete native ledgers cover all three spans and the actual Win32 import targets.
Normal Debug and optimized Release fixtures pass using current library objects.
The normal audit checks unique providers, exact adapter bytes and relocations, existing caller bindings, and current archive members.
Descriptor opener `1001FC3B` now has the source described above. Commit-mode storage `10058D5C` remains unresolved.
No original component runs. Private worker frames, incidental registers, fault stacks, real IO, and complete component links remain unproved.

## Concrete files behind the streaming source

The streaming file path now has nine complete raw-buffer providers, with 975 native bytes.
These RTS bodies enter the physics inventory. The core count does not change.
Four exact readonly tables add 208 bytes and bind all 52 entries to 33 actual providers.
The tables cover raw-buffered, stream, base, and archive file interfaces.
Their native starts, constructor stores, relocations, and the next independent table establish their boundaries.
No file object, file pool, or CRT stream storage receives an inferred owner.

| Native span | Body | Bytes |
| --- | --- | --- |
| `10005240..1000524A` | Begin buffered-file destruction | 11 |
| `10007390..100073D5` | Read the buffered position | 70 |
| `10007530..10007657` | Read and report the count | 296 |
| `10007660..100077AF` | Read an exact count | 336 |
| `100077B0..1000780E` | Seek from the buffered position | 95 |
| `10007810..1000784F` | Seek from the end | 64 |
| `10007850..1000788F` | Seek from the start | 64 |
| `10007890..10007894` | Reject writing | 5 |
| `10007AF0..10007B11` | Destroy and conditionally free the file | 34 |

Each table contains thirteen entries and occupies 52 bytes.
Their complete spans are `10025250..10025283`, `10025284..100252B7`, `100252B8..100252EB`, and `100252EC..1002531F`.
The base table uses the actual RTS pure-call handler for its nine abstract operations.
The data-only assembly file retains direct code relocations for mixed member and ordinary function pointers.
The recovered behavior remains C++, with small copy fragments for the native DWORD and BYTE accesses.

Both reads retain their different return rules, signed initial capacity comparisons, unsigned loop limits, and forward copy widths.
The counted read changes the actual public request after each refill.
The exact read reuses that public word as the output offset.
Its loop samples the consumed field between the DWORD copy and the remaining BYTE copy.
The relative seek calls the current virtual position provider before reading its actual public distance.
The deleting method reads its flags after destruction.

Evidence remains in `.local/core/raw-file-buffer-v1`.
Private Debug and Release checks compose the actual buffer, prepare, stream-read, position, seek, and string providers.
They cover refill boundaries, zero requests, EOF, rejected kinds, changed public words, count-pointer changes, overlapping state, and seek results.
CRT IO, destruction completion, memory free, mode strings, and the fixture table remain explicit test boundaries.
The separate table audit requires actual production providers for every native entry.
Normal Debug and optimized Release fixtures pass using the current library objects.
The audit checks all nine definitions, native cleanup, the flags BYTE load, readonly payloads, all 52 bindings, and exact current archive members.
Existing concrete construction checks and 21 native lifecycle traces also pass in each configuration.
No original component runs. Private frames, incidental registers, native fault stacks, real IO, and complete component links remain unproved.

## Streaming voice tables and pool startup

The streaming source behind the voice interfaces now has three exact readonly tables and its actual pool storage.
Four complete RTS startup bodies add 92 native bytes to the menu inventory, following the existing streaming-source classification.
The core body count does not change.

| Native span | Body | Bytes |
| --- | --- | --- |
| `10013AF0..10013AF9` | Initialize the pool and register its exit callback | 10 |
| `10013B00..10013B44` | Initialize the sixteen-slot free list | 69 |
| `10013B50..10013B5B` | Register the actual exit callback | 12 |
| `10013B60` | Genuine empty exit callback | 1 |

The source table at `10025498..100254F3` contains 23 actual method pointers.
The buffer-reference table at `10025478..10025487` contains four actual method pointers.
The base table at `10025488..10025497` contains four pointers to the existing actual RTS pure-call handler.
These three readonly owners add 124 bytes and 31 provider relocations.

The pointer cell at `1004EA50..1004EA53` adds four initially zero bytes.
The complete pool at `1004EA58..100587E7` adds 40,336 initially zero bytes.
Its first sixteen bytes contain the head, base, byte count, and stride.
The remaining `9D80h` bytes contain sixteen `9D8h`-byte slots.
The native initializer writes the exact base, byte count, stride, and end address, then clears the final next pointer.
That evidence establishes the full owner extent. Padding before the pool remains outside the owner.
Initialization preserves other slot bytes, reloads the stride after each link store, and publishes the head last.
Existing allocate, free, constructor, and virtual methods use these actual owners.
The existing CRT initializer table now resolves its genuine `10013AF0` entry.

This work also corrects two existing fatal-path bodies, with no new function credit.
The native fatal method at `10017DA5..10017DD7` contains 51 bytes, including a return continuation.
The earlier source incorrectly reported 48 bytes and removed that continuation after the writable exit callback.
The corrected code keeps the actual public error word, the pending message word, and the return path.
The exit callback is read after message callbacks. Its return value survives the pure-call wrapper.
The banner predicate remains C++; a small call adapter preserves the native public stack packet.
The banner at `1001C83D..1001C875` captures its mode and reads the current callback after the first message.
These changes do not claim identical private frames or incoming scratch registers.

Evidence remains in `.local/core/stream-source-tables-v1`.
The native ledger checks all four new spans, the three existing error-path spans, table entries, relocations, and pool bounds.
Focused Debug and Release fixtures use the actual tables, pool initializer, allocator, ring reader, and all three voice read methods.
They check pool exhaustion and reuse, unchanged slot bytes, ring wrap, frame-width alignment, scalar/MMX output, and output bounds.
They also check fatal mode decisions, changed banner and exit targets, actual public-home changes, pending words, and a returning exit callback.
Memory, file, dispatcher, message, and CPU-state boundaries use explicit fixtures.
Normal Debug and optimized Release object fixtures also pass.
The normal audit checks all 31 actual table providers, exact storage payloads, pool alignment, distinct startup definitions, and current archive members.
No original component runs. Real IO, private-frame identity, and complete component links remain unproved.

## Complete 5512 Hz source voice read

The complete read method at `004F28A0..004F2D1C` adds one body with 1,149 native bytes.
The readonly table at `006F3BA4..006F3BD7` adds one 52-byte owner with thirteen actual provider relocations.
All three source-voice tables now have complete source method sets. Their wider streaming and game-component dependencies remain open.

The read method expands unsigned eight-bit source samples into sixteen-bit output at four times the source rate.
It retains separate scalar and MMX paths. Their rounding differs.
The MMX path uses low-word products, logical word shifts, signed saturation, and wrapping subtraction.
Actual MMX intrinsics emit those operations, a single output QWORD store per group, and `EMMS` before returning to scalar work.
The file uses the existing IA32 compiler setting to avoid adding an SSE requirement.

The provider receives two native local addresses, thirty-two bytes apart.
Its returned count is twelve bytes before the actual public output argument.
Later input reads use that public output word, even if the provider changes the separate local output pointer.
The low byte of the actual public count word becomes phase storage. Its upper bytes remain live.
The first-source loop replaces the public output word with a signed sample and reads that word again on each iteration.
The final phase update reads the current voice phase after output stores.

A small entry adapter reserves the native argument and exposed-local positions.
Interpolation and MMX arithmetic remain readable C++.
Rejected compiler probes either aligned the frame differently or moved the local count relative to the public arguments.
Another rejected probe split the native output QWORD store into two DWORD stores.
The adapter and the MMX helper preserve these checked boundaries without copying the original function bytes.
They receive no separate function credit.

The existing MMX import bridge now jumps directly to the actual recovered RTS `mmxOk` provider.
Native Main thunk `005CFEA6` imports that function through cell `006E953C`.
The provider reads the existing CPU capability byte. No original DLL import, substitute CPU test, or new data owner enters this edge.

Evidence remains in `.local/core/session-voice-read-v1`.
The native ledger checks every instruction byte and branch target across the complete 1,149-byte span.
Focused Debug and Release checks use actual read and CPU capability bodies with explicit source and CPU-state fixtures.
They cover both paths, all 65,536 source-byte pairs on the MMX path, request wrapping, malformed phases, and overreported source counts.
They also cover callback changes to actual public words, both stack alignments, history overlap, public-word overlap, and x87 use after MMX.
A separate composition uses all thirty-seven source-voice bodies, all three readonly tables, existing factories, and shared primitive providers.
Both normal configurations pass the same checks, exact archive membership, unique definitions, table relocations, and emitted MMX operations.
Private compiler frames outside the checked exposed region, scratch-register identity, fault-register identity, real IO, and complete component links remain unproved.

## 5512 Hz source voice lifetime and skip

Eleven complete Main bodies add 460 native bytes. The complete read method and table are described above.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `004F2750..004F2773` | Dispose the source and base voice | 36 |
| `004F2780..004F2819` | Clone fields and the source | 154 |
| `004F2820..004F283E` | Attach a cloned source | 31 |
| `004F2840..004F2859` | Return the provider length unchanged | 26 |
| `004F2880..004F2891` | Return storage to the pool | 18 |
| `004F2D20..004F2DAC` | Skip source samples and update phase | 141 |
| `004F2DB0..004F2DB2` | Consume the unused seek argument | 3 |
| `004F2DC0..004F2DC6` | Return the native zero position | 7 |
| `004F2DD0..004F2DD5` | Return width one | 6 |
| `004F2DE0..004F2DE5` | Return format four | 6 |
| `004F2DF0..004F2E0F` | Dispose and conditionally free | 32 |

Lifetime methods reuse the existing field-copy order and actual pool allocator.
Clone still calls attach after allocation failure. No new null check changes the native fault path.
Deletion reads its public flags after disposal returns.

Skip captures the requested count and phase before its callback.
It clears the actual public count word and gives that word to source slot five.
The null-output local is twelve bytes before the public count. The saved voice pointer immediately follows that output local.
The callback can change this saved pointer. The final phase store uses the changed pointer.
Unsigned request arithmetic wraps at 32 bits. The initial remainder uses signed division, including phase values above four.

Evidence remains in `.local/core/session-voice-5512-v1`.
Fresh LLVM listings pin all eleven complete spans to the original image hash.
Normal archive audits find each new body once and retain the exact current objects.
Both normal configurations also pass the composed callback fixture and emitted skip-frame checks.
Focused Debug and Release checks cover actual lifetime providers, existing factories, and the two existing 22050 Hz tables.
They check returned public count words, local pointer distances, changed saved receivers, late deletion flags, and malformed phases.
That earlier packet uses an explicit 5512 Hz table fixture. The new read packet supplies the actual readonly owner and all providers.
Full component links, private-frame identity, and original-game compatibility remain unproved.

## 22050 Hz source voice interfaces

Two complete source-voice tables now bind to actual playback and lifetime providers.
Twenty-five complete Main bodies add 908 native bytes. The two readonly tables add 104 bytes and 26 pointer relocations.

| Mono address | Nonmono address | Body | Native bytes, mono/nonmono |
| --- | --- | --- | --- |
| `004F2E40` | `004F24C0` | Dispose source and base voice | 36/36 |
| `004F2E70` | `004F24F0` | Clone fields and source | 154/154 |
| `004F2F10` | `004F2590` | Attach a cloned source | 31/31 |
| `004F2F30` | `004F25B0` | Return length in frames | 29/30 |
| `004F2F70` | `004F25F0` | Return storage to the pool | 18/18 |
| `004F2F90` | `004F2610` | Read source frames | 64/66 |
| `004F2FD0` | `004F2660` | Skip source frames | 64/66 |
| `004F3010` | `004F26B0` | Consume the unused seek argument | 3/3 |
| `004F3020` | `004F26C0` | Return the native zero position | 7/7 |
| `004F3030` | `004F26D0` | Return frame width | 6/6 |
| `004F3040` | `004F26E0` | Return format value one | 6/6 |
| `004F3050` | `004F2700` | Dispose and conditionally free | 32/32 |
| — | `004F26F0` | Return the stereo flag in AL | —/3 |

Table `006F3B70..006F3BA3` has thirteen nonmono entries.
Table `006F3BD8..006F3C0B` has thirteen mono entries.
Their surrounding independently installed tables bound both extents. All targets have actual source providers.
The existing decoder factories now store these exact table addresses.
Their declarations retain readonly storage. No function or larger enclosing data object is invented.

Read passes the address of its actual public output word to source slot five.
The returned byte count occupies the native local word eight bytes before that argument.
Skip places its null-output word four bytes after its local count, as the native body does.
Requests wrap at 32 bits. Returned counts and lengths use logical shifts.
Both seek bodies really contain only a three-byte callee-cleanup return.
Clone retains interleaved loads and stores, shared-buffer references, and the source clone call after field copying.
The native allocation-failure path still calls attach with a null receiver and can fault.
Deletion reads its public flags word after disposal returns. Disposal clears the source field after its callback.

Evidence remains in `.local/core/session-voice-interfaces-v1`.
The initial private compiler probe incorrectly reused a public argument word for its local counter.
That output is rejected. Volatile incoming words and the existing optimized pragma preserve the native read frames in readable C++.
Focused checks cover both actual tables, all new methods, existing factories, and shared table providers.
They check callback pointer distances, public output/count/ignored-word changes, returned stack packets, and late deletion flags.
The fixture controls the source interface, PCM base lifecycle, pool owner, base table, and zero constant.
An independent static review found no further branch or source-order issue.

Normal checks retain exact archive members, unique body definitions, readonly data bytes, and all 26 provider relocations.
Private-frame aliases, volatile scratch registers, and exceptional fault-register identity remain unproved.
The 5512 Hz table and MMX path now have the source described above. Real IO and complete game-component links remain open.

## Session voice decoder and factories

Nine complete Main bodies add 1,121 native bytes to the session voice path.
They supply the missing decoder called by `refresh_session_voice_00453510`.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `004ED770..004ED9B3` | Read a streaming WAV header or use supplied format fields | 580 |
| `004ED9C0..004EDB01` | Select a voice from PCM format fields | 322 |
| `004F2860..004F2876` | Allocate the mono 5512 Hz voice | 23 |
| `004F2F50..004F2F66` | Allocate the mono 22050 Hz voice | 23 |
| `004F25D0..004F25E6` | Allocate the nonmono 22050 Hz voice | 23 |
| `004F1250..004F1258` | Clear and return a temporary wave buffer | 9 |
| `004F2720..004F274E` | Initialize the mono 5512 Hz voice | 47 |
| `004F2E10..004F2E3E` | Initialize the mono 22050 Hz voice | 47 |
| `004F2490..004F24BE` | Initialize the nonmono 22050 Hz voice | 47 |

The decoder retains the signed file-size comparisons and five-attempt limit.
Header buffers start at the smaller of the file size and 2,048 bytes, then grow by 1,024 bytes.
The allocation status masks the returned address. A failed allocation can still reach the native file-read call with a null buffer.
Each failed MMIO attempt closes its handle. The successful path leaves its handle open, as the native body does.
Source callbacks receive the file, data offset, and data size before the buffer is freed.
The actual existing WAV header reader supplies the format.

All three optional metadata outputs receive four-byte stores, although two public pointer declarations use two-byte element types.
Those stores precede format validation and can change overlapping format fields.
The selector accepts mono 5512 Hz at eight bits and 22050 Hz at sixteen bits.
The latter format uses its nonmono branch for every channel count except one.
The source clone or retain occurs before pool allocation. An empty pool does not undo that operation.
Constructors pass an empty wave buffer to the existing PCM base initializer.
They read the source argument after that call and before the final table store.

Evidence remains in `.local/core/session-voice-decode-v1`.
Native checks retain every instruction, direct call, branch target, return, and body boundary.
Normal Debug and Release fixtures check all format branches, callbacks, public argument changes, overlapping outputs, retries, and cleanup.
The checks use explicit WAV-header, PCM-base, RTS file and memory, and MMIO providers.
Import gates exclude original game components from each fixture executable.
Normal object checks establish nine unique bodies, unchanged public argument homes, and current archive membership.
An independent static review found no further issue within those checks.

That decoder batch adds no data owner.
The next interface batch above supplies `006F3BD8` and `006F3B70`; `006F3BA4` remains a genuine unsized view.
Complete voice playback, real IO, private stack-byte identity, and final component links remain unproved.

## Native wide-format engine

The wide-format path now has ten complete source bodies, with 2,842 native bytes.
It uses the existing classification table, float callbacks, locale state, descriptor state, and arithmetic providers.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `006CF045..006CF771` | Wide-format engine | 1,837 |
| `006CF792..006CF7B1` | Write one wide character and update the count | 32 |
| `006CF7B2..006CF7E2` | Write a repeated wide character | 49 |
| `006CF7E3..006CF81B` | Write a wide span | 57 |
| `006CF81C..006CF828` | Advance and read a four-byte argument | 13 |
| `006CF829..006CF838` | Advance and read an eight-byte argument | 16 |
| `006D6678..006D66D4` | Convert a multibyte character with the locale lock | 93 |
| `006D66D5..006D679D` | Convert a multibyte character through the native API | 201 |
| `006D73A1..006D7499` | Write one wide character to a stream | 249 |
| `006D8F34..006D905A` | Flush a wide character | 295 |

The engine follows the original eight-state table and conversion branches.
It retains signed widths, wrapping arithmetic, precision rules, short and I64 arguments, counted strings, and count writes.
It advances the public format and argument homes before the corresponding reads.
Callbacks can replace those homes and the public stream argument.
The output loops retain their captured pointers and fresh stream reads.
The multibyte loop continues after an output failure, so later successful writes can increase the count from minus one.

Native literal calls pass the full EBX word after replacing only BX.
One register-read instruction captures the initial upper word; readable source tracks its later layout and loop values.
The signed wide-string length uses the original arithmetic shift.
The native private jump table at `006CF772..006CF791` adds no body or storage-owner credit.

The output provider retains its public stream home as conversion scratch.
The locale wrapper stores the result in its public count home across unlock.
The flush provider retains the native argument homes for the character and write result.
No wider replacement state is introduced.

Evidence remains in `.local/core/wide-format-engine-v1` and `.local/graphics/core-wide-output-providers-v1`.
Full native instruction checks record body bytes, calls, branches, and all eight switch targets.
Normal Debug and Release object checks establish unique source providers and exact archive membership.
Gated parser fixtures cover integers, flags, widths, precision, strings, DBCS, counts, conversion failures, and output failures.
They also check literal argument words and callback changes to public engine arguments.
The parser fixture uses explicit float, arithmetic, string-length, and character-provider boundaries.
The composed startup fixture uses the actual wrapper, engine, output, and multibyte bodies with the existing lookup and null-string owners.
It checks startup path text, integer text, both terminator bytes, and the following sentinel.

Untouched private stack bytes, stack-overflow behavior, and fault-register identity remain unproved.
These bodies do not establish complete component links or full-game compatibility.

## Main startup text and profile state

Three source files supply four complete Main bodies, with 277 native bytes, and two actual profile destinations, with five payload bytes.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `0061CD40..0061CDD1` | Prepare startup text and directory | 146 |
| `0061CDE0..0061CDE5` | Return the startup product name | 6 |
| `0055D540..0055D54D` | Query the disable-modem setting | 14 |
| `006C5990..006C59FE` | Format wide text through a native stream | 111 |

Startup initializes the actual task signal and retains the captured name through both wide-format calls.
It copies at most 63 name bytes and forces the last name byte to zero before formatting.
It reads the directory argument after both calls, copies at most 258 bytes, and forces that terminator.
The directory scan retains the native read before the buffer when the directory is empty.
No empty-path fallback is added. A missing trailing backslash causes the native two byte writes.

The query returns a complete zero-or-one DWORD from the current modem byte.
Its declaration now reflects that full result. The existing main caller still tests AL.
The name getter returns the native buffer address.

The wide-format wrapper initializes only the four native stream fields and passes the actual argument packet to its engine.
It retains the engine result across both byte terminators and any flush calls.
Both remaining-byte decrements wrap at 32 bits. Each negative result uses the actual flush provider.
The second terminator reads the current stream fields after any first flush.
The wide engine at `006CF045` now has the production body described above.

The DWORD at `0072C328` starts at one and supplies the scaleUI profile destination at `0043E230`.
Following text at `0072C32C` bounds its four-byte storage.
The byte at `00C081A8` starts in loader-zero storage and supplies the disable-modem profile destination at `00559FE0`.
The adjacent setting has its own byte reader at `0055D550`.
No larger profile object or buffer owner is invented.

Evidence remains in `.local/core/game-startup-text-v1`.
Native checks cover all four spans, direct calls, local branches, main caller sites, profile widths, and initial data.
Focused Debug and Release fixtures use the actual copy and signal routines and both actual state owners.
Cases cover length limits, terminators, trailing slashes, empty-directory prefix bytes, overlapping name storage, callback changes, and all 256 modem values.
Wide-format cases cover byte-count wrap, both flush paths, argument packets, current stream fields after callbacks, and raw engine returns.

The wide engine, flush behavior, and buffer storage use explicit fixtures. Startup ignores the formatter's error status, as in the native body.
An independent source and owner review found no issue.

Signal and text buffers remain borrowed views. Native stack contents after incomplete formatting remain unproved.
The wide engine's use of untouched stream fields remains unqualified.
Final component links, arbitrary private-frame aliases, native fault-register identity, and full-game compatibility remain open.

Both normal-object configurations also pass.
Archive checks find four unique current bodies, both exact state payloads, actual copy, signal and flush providers, and the actual wide-format wrapper.
No direct address-associated dependency remains undefined in the main and session-driver objects.
Their transitive dependencies still prevent final component links.

## Dialog character classifiers

`crt_alpha_digit.cpp` adds complete alphabetic and digit classifiers at `006C4BFE..006C4C2B` and `006C4C7C..006C4CA3`.
These two Main bodies contain 86 native bytes and supply the file dialog's actual character filter.
Both use the existing locale state and classification provider at `006CBB7B`.
Signed multibyte widths above one call that provider and retain its full return word.
Other widths read the current table directly, with masks `103h` and four.

The alphabetic path reads a word. The digit path reads only a byte.

Evidence remains in `.local/core/resource-manager-cleanup-v1`.
Native checks cover both complete spans, calls, branches, width gates, load sizes, and masks.
Focused Debug and Release fixtures cover negative widths, byte values, extended indices, modular address calculations, classification bits, and full provider returns.
Locale state and the slow classification provider use explicit fixtures.
No storage owner is added. Full locale behavior and final component links remain outside these checks.

Both normal-object configurations also pass.
Archive checks find unique current classifier definitions and the actual existing slow provider and locale owners.
An independent review against both native listings found no issue.

## Session window lifecycle, modes, and images

Three source files add five complete Main bodies, with 879 native bytes.
They implement window startup, mode selection, image loading, shutdown, and image release.

| Address range | Body | Native bytes |
| --- | --- | --- |
| `0060E4C0..0060E61F` | Begin the session window | 352 |
| `0060E620..0060E6A9` | Select the session window mode | 138 |
| `0060E6B0..0060E7BC` | Load the session window images | 269 |
| `0060E7C0..0060E7F3` | End the session window | 52 |
| `0060E800..0060E843` | Release the session window images | 68 |

Startup retains each native success gate and completed-stage cleanup path.
It calls the existing coordinate callbacks and reads the resource manager twice.
Only the low options byte controls window bounds and display changes.
The show-mode query still runs after successful dialog startup when that byte is nonzero.
Mode selection compares width, height, and format, with fresh list, count, and virtual-table reads at the native points.

Image loading retains exact success values, directory order, shared output storage, and the native failure releases.
Image release reads the loading image before clearing the cursor and busy slots.
Callback changes remain visible at the native read points.
Existing state views and providers supply the dependencies. This batch adds no storage owner.

Evidence remains in `.local/core/session-window-lifecycle-v1`.
Native checks cover all five spans, calls, branches, mode comparisons, status gates, and the actual `ShowWindow` import.
Focused fixtures cover startup failures, option and show-mode combinations, modular dimensions, changing mode lists, image failures, and release callbacks.
Both private and normal-object fixtures pass in Debug and Release.
Archive checks confirm unique current bodies and twelve actual dependency providers.

The fixtures intercept `ShowWindow` and use explicit external providers and state.
Dialog startup at `00603DF0`, dialog shutdown at `00603ED0`, and manager cleanup at `00612AD0` now have production bodies.
Their constructor and cleanup evidence appears in [Menus](menus.md).
No original component runs. Final state ownership, component links, private stack aliases, and native fault-register identity remain unproved.

## Session renderer resource lifecycle

`session_renderer_resources.cpp` adds the complete Main startup at `00583170` and cleanup at `005831D0`.
These two bodies contain 122 native bytes. Startup clears all 255 pointer words before calling the real renderer dispatcher for each slot.
Every nonzero creation result permits the next slot. The source adds no null fallback or substitute renderer provider.

The native failure path repeatedly releases the failed slot once for each preceding success.
It does not visit preceding slots or clear the failed slot afterward.
The source retains this behavior, including a fresh failed-slot pointer read before every release.
Failure at the first slot performs no release.
Cleanup captures each current resource, calls virtual slot four when nonnull, and then clears the current word.
Callback changes to later slots remain visible.

Evidence remains in `.local/core/session-renderer-resources-v1`.
Native checks cover both complete spans, calls, branches, slot count, repeated failure load, and cleanup clear.
Combined fixtures use the actual lifecycle bodies and renderer dispatcher at `005D44F0`, with explicit renderer and resource virtual-method fixtures.
Cases cover 255 successful creations, full return words, failed-slot pointer changes, first and last failure positions, and callback changes during shutdown.
The dispatcher also passes null output through to its selected method and retains its captured renderer receiver.

Both normal Debug and Release fixtures pass. Archive checks find unique current lifecycle bodies and the actual dispatcher provider.
The 255-slot native array remains an external view. No original component runs; final state ownership and complete renderer behavior remain open.

## Session model startup and cleanup

`session_model_lifecycle.cpp` and `session_model_services.cpp` add five complete Main bodies, with 525 native bytes.
They supply the remaining model-session startup and cleanup stages used by the existing session driver.

| Address | Body | Native bytes |
| --- | --- | --- |
| `005852A0` | Begin the model session | 281 |
| `005853C0` | End the model session | 211 |
| `00584DE0` | Release one record's resource | 26 |
| `005867A0` | Return the native service success value | 6 |
| `005867B0` | Return from the native service cleanup | 1 |

Both lifecycle stages clear three mark arrays with eight ordered DWORD writes per array.
The first two sweeps clear unused flags and lower each signed free index.
The third sweep calls the actual resource-release helper for used records, with a `20Ah` record stride.

Each release uses virtual slot four, then clears the captured record's resource word.
Later iterations read current marks. Free-index reads follow each release callback.
Callback changes to later marks, resource words, and indices remain visible.

Startup clears the model count before the sweeps. Cleanup clears it after the service call.
Startup calls the existing descriptor provider with the native two destinations and all ten argument values.
The six-byte service body returns one; the one-byte cleanup body returns directly.
These are complete native leaf functions, not replacement success providers.
The source preserves the caller's success gate and failure cleanup path.

Pool arrays, descriptors, records, and count remain external views. This batch adds no storage owner.

Evidence remains in `.local/core/session-model-lifecycle-v1`.
`native-check.json` checks all spans, calls, branches, leaf bytes, signed gates, resource offset, virtual slot, and record stride.
Focused Debug and Release fixtures check the actual lifecycle and service implementations.
Cases cover all 32 records, negative indices, null resources, skipped records, callback changes, descriptor arguments, and memory guards.

Both fixtures also pass against the actual normal objects. Each archive contains one current definition of every new body and the actual descriptor provider.
The descriptor and native state use explicit fixtures. Their complete behavior remains outside these checks.
Original components never run. Final links, state owners, private stack aliases, and native fault-register identity remain unproved.

## Session player save and directory names

`player_directory.cpp` adds five complete Main bodies, with 729 native bytes.
Readable C++ preserves the native operation order and calls the existing copy, move, classification, file, and profile providers.

| Address | Body | Native bytes |
| --- | --- | --- |
| `00444FC0` | Save the session player profile | 154 |
| `00445080` | Build the directory from the current player names | 29 |
| `00445A80` | Format and sanitize the directory name | 388 |
| `00425EE0` | Trim a bounded player name | 112 |
| `006C4D21` | Classify an alphanumeric character | 46 |

The formatter scans each full input before truncating it to 15 first-name bytes or 19 last-name bytes.
It trims whitespace, appends the last name, the native comma-space separator, and the first name.
Character classification replaces punctuation with underscores. Case remains unchanged.
The formatter resamples the output length after every classification call.

Short capacities clear a nonnull output. Capacities of at least 40 retain the native unchecked output access.
The trim helper retains its unchecked final-byte write, signed characters, leading moves, and cached trailing index.
The classifier uses the current native character table or the existing multibyte provider with mask `107h`.

Saving changes directories in order: home, `players`, then the formatted player directory.
Every nonzero status permits the next call. Profile save uses identifier 20 and the native `player.ini` view.
The function returns zero or one. It does not restore the previous directory.

Names, seed bytes, separator bytes, and file text remain external native views. This batch adds no data owner.

Evidence remains in `.local/core/player-directory-v1`.
`native-source-check.json` checks all five native spans, direct calls, branches, and the three original RTS import bindings.
It also checks unique current definitions in both normal archives. The receipt records the original binary and current source SHA-256 values.

The local assembly reference matched all 729 native bytes after relocation. That earlier result does not apply to the current C++ object bytes.
`check-result.json` records passing normal-object fixtures with the actual copy and move providers.
Cases cover truncation, trimming, capacity limits, aliasing, seed bytes, signed classification, callback mutation, and every save failure stage.
File, profile, whitespace, and multibyte boundaries use explicit fixtures. They do not prove complete provider behavior.
Review covers valid Win32 calls. Private stack layout, invalid direction flags, and fault-register identity remain unproved.
Original components never run. Final linkage, external state owners, and full-game compatibility remain open.

## Session race and resource cleanup

`session_race_cleanup.cpp` and `session_resource_close.cpp` add seven complete Main bodies, with 639 bytes and 205 native instructions.
They supply teardown stages `00586EB0`, `00463B40`, and `004C1590`, plus their four cleanup providers.
The source reuses the actual tree traversal, reference-release, file-close, memory-free, and exit-registration boundaries.
It adds no data owners or substitute callbacks.

File helper `00463D00` clears its file word on every path. Null returns one; zero close status returns zero; other statuses return one.
Native code never writes a nonzero status into that pointer word, despite the decompiler's assignment.
Profile cleanup resamples its object after the file callback. Shared cleanup uses its captured object.
Both clear the corresponding word after the virtual call.

Race cleanup releases payloads before nodes in each tree.
It captures the secondary root after primary node cleanup, then refreshes that cache only after a nonnull payload free.
Final cleanup uses that cached pointer. Callback replacement of the global root remains visible at the native sample points.
The recursive node remover retains postorder traversal, child clears, repeated guard registration, and a fresh count after free.
The allocator getter returns its real external state address. Its exit callback is the original one-byte RET body.

Evidence remains in `.local/core/session-close-v1`.
Native checks cover all seven spans, calls, branches, and critical reload/store order.
Both private and normal-object Debug/Release fixtures pass file, object, tree, guard, and callback cases.
The normal fixture uses four actual objects, including the existing traversal and reference-release providers.
Both archives contain one definition of each new function and no new native data owners.
Tree/file/object owners, complete provider behavior, native fault identity, and final Main linkage remain open.
No original component runs.

## Session voice loading

`session_voice_load.cpp` adds seven complete Main bodies, with 852 native bytes.
The two bank loaders are `004533F0` and `00453700`. Their name/state providers are `004534B0` and `004534F0`.
Refresh is `00453510`; text publication is `004548F0`; the forward wide-character copy is `006C5AC2`.
The record view now names its existing fields while retaining its 33-byte layout.

The primary loader processes 413 records. Its definition table has 403 packed entries and ten extra name pointers.
The secondary loader processes 132 records.
In dispatch mode, the secondary loader sets secondary fields but refreshes primary records. Double resource failure calls primary cleanup.
The source preserves these native choices, resource fallback, and ordered field writes.

Refresh captures the audio source and filename, retains fresh later table reads, and distinguishes directory success from exact file-open success.
The wave decoder remains the genuine external provider at `004ED770`.
Three zeroed DWORD slots receive its metadata outputs. Two are written through WORD pointers.
The opened file occupies a separate slot. Native cleanup closes that file, then destroys the temporary object.
This corrects the saved decompiler's misleading file/metadata names.
Text publication retains the readiness transition and the native unchecked forward WORD copy.

Evidence remains in `.local/core/session-voice-load-v1`.
Native checks cover every byte, branch, direct call, table address, and the four original RTS import bindings.
Both private and normal-object Debug/Release fixtures pass bank, fallback, guard, metadata, callback, close, and text-copy cases.
Both normal objects contain seven associated definitions and no new data owners.
The preceding lifecycle checks also pass with the refined record view.
The real wave decoder, table/string owners, playback callbacks, and complete component link remain open.
Arbitrary stack aliases and native fault-register identity remain unproved. No original component runs.

## Session voice lifecycle

`session_voice_lifecycle.cpp` adds eleven complete bodies, with 416 native instruction bytes.
They supply session wrappers `00453190` and `004531A0`, startup `004538C0`, shutdown `00453930`, and seven release/reset/setter providers.
The original `sound/spcc` paths identify the voice context. The source names are descriptive local names.
The earlier session-view wrapper names remain local labels.

The native wrappers supply receiver `0089E474` through ECX. Startup retains it for the final thiscall callback setter.
The saved decompiler signature omits this argument. The source preserves the actual call contract.
The setter stores a callback address word. The native continuation at `004546C5` jumps through that word.
Mode checks consume AL only. Loader success accepts any nonzero DWORD.
Both intermediate success providers are genuine six-byte constant-one bodies, rather than substitute implementations.

Primary records contain 413 packed entries. Secondary records contain 132 entries.
Each entry spans 33 bytes, with a resource pointer at offset 29.
Release captures each resource before obtaining the existing resource manager.
It clears the resource pointer after the callback, then clears the first DWORD. Later entries retain fresh reads.
Shutdown preserves text reset, activation, both releases, and the final primary reset.
The final reset clears only state words when dispatch is enabled. Other record bytes remain unchanged.

Evidence remains in `.local/core/session-voice-lifecycle-v1`.
`native-check.py` checks all eleven native bodies, complete instruction partitions, calls, branches, record boundaries, and receiver setup.
Private Debug and Release fixtures pass startup failures, nonzero statuses, mode changes, both banks, and callback mutations.
The same fixtures pass against both normal build objects. Both normal library configurations compile the new source.
`object-check.py` confirms all eleven callable signatures, shared provider references, and the absence of new storage owners in both objects.
The fixture providers and storage are explicit test definitions.
The production source reuses the sound-dispatch flag and resource manager. It adds no native storage owners.
The loading section above supplies both loaders and the text setter.
Complete playback, fault-register identity, and final component linkage remain unproven.

## Session startup and teardown

`game_session_lifecycle.cpp` supplies Main `0043E9F0`, `0043EA00`, and `0043EAA0`.
These bodies contain 212 native instruction bytes. The source retains their complete call order and failure cleanup.
The entry normalizes its full DWORD result to zero or one.
Startup requires exactly one from the window, resource, and model stages. Its final view stage accepts any nonzero result.
Each failure releases only the completed predecessor stages.
Successful startup leaves those stages active until teardown.

The mode at `0072C328` is a DWORD, with its storage owner still unresolved.
Zero mode uses 800 by 600 without reading the configured dimensions. Nonzero mode reads height before width.
The two renderer option words retain the upper 24 bits from `0072C318`, with separate normalized low bytes.
The source retains the other configuration-word reads and all six outgoing renderer arguments.
It uses the existing configuration owner and declares no substitute mode storage.

Teardown retains nine calls. The native jump at `0043EAB9` reaches a second chunk at `0043EAC0`.
That chunk ends with a tail jump to `0060E7C0`. Neither jump disappears from the recorded native graph.
The C++ body expresses the same ordered service calls through ordinary cdecl interfaces.
It reuses the existing player-target reset provider. Voice and resource cleanup now supply further teardown stages.
Other session services retain genuine unresolved providers.
These descriptive names are local names, not recovered original source symbols.

`session_profile_defaults.cpp` adds the Main import boundary at `005CFDB0..005CFDB5`.
Both normal objects match the six native bytes after their genuine IAT relocation.
The original slot `006E965C` imports `rts.dll!ProfileManager::SetDefaults`, with its native success-enum return.
The header now declares that recovered method. This boundary preserves the import and does not recover its RTS implementation.

Evidence remains in `.local/core/game-session-lifecycle-v1`.
`native-check.py` checks the complete bodies, both teardown chunks, the profile-default thunk, and the original foreground caller.
`bindings-check.py` checks the named import and both normal thunk objects.
`check.py --shared` links each actual normal session object to explicit test providers and test configuration storage.
Both configurations pass the startup failure traces, exact status checks, option-word packets, full mode word, and teardown order.
Those fixtures do not implement the real window, resource, model, profile, or view services.
Generated frames, fault registers, complete service behavior, and final component linkage remain outside this result.

## RTS product initializer binding

The CRT table slot at RTS `1002B0D8` selects entry `10014860`, which jumps through `10014870` to constructor `100146D0`.
The existing networking source already supplies those startup entries from the same original `rts.dll`.
The physics initializer table now supplies a linker alias to that existing provider.
It retains all 55 table entries and the original last-slot reference. It adds no forwarding body or storage.

The native CRT iterator at `10018D87..10018DA0` calls entries without arguments and ignores their EAX results.
The void initializer view and pointer-return source provider therefore share the required x86 cdecl call boundary.
Both normal table objects retain the exact alias directive and last-slot relocation. Both provider objects contain one target definition.
The adjacent `bindings-check.json` records these checks and the original RTS hash.
This evidence supports the source binding. It does not establish a complete RTS link or startup.

## Shared provider bindings

Three core references now use existing source providers instead of separate undefined names.
Server startup calls `nr::physics::initialize_model_records_004f5990` at Main `004F5990`.
The foreground wait path calls `nr2003::menus::run_application_views_005fb6a0` at Main `005FB6A0`.
Track controller and pose code read the existing pointer owner `nr::physics::selected_model_00760b38`.
The old byte-array declaration described the address of that pointer word. It did not define another model object.
The new references retain a volatile pointer read from the same word.

Native windows retain 1,307 bytes across the four callers.
The call sites are `00547067` and `0057E0FB`. The pointer operands occur at `00401900` and `0052C591`.
All windows match the original Main executable and complete retained instruction rows.
Both normal object configurations retain every byte in the thirty compared pre-existing code sections.
Nine relocations now name the existing providers. No forwarding function, duplicate storage, or new source-body count follows.
Debug metadata and other object sections are outside this code comparison.

Evidence remains in `.local/core/provider-binding-audit-v1`.
The native check is `native-check.py`, with receipt `native-check.json`.
The before-and-after object check is `check.py`, with receipt `object-check.json`.
The final Debug archive check finds no old reference and exactly one definition for each shared provider.
Its receipt is `archive-check.json` in the same directory.
Other same-address candidates include different DLLs and remain separate. An equal numeric address alone does not establish a shared provider.
These bindings connect existing subsystem recovery. They do not qualify the complete callers or final executable.

## Game-state registry shutdown

`destroy_game_states_0059dc30` now removes the thirty game-state registrations.
The native order is 28 through zero, then 29. Entries 30 through 63 remain unchanged.
The existing foreground callback calls this function after it clears the interrupt callback.
The source uses the existing packed registry and unregister provider. It adds no storage or callback substitute.

The complete native driver is Main `0059DC30..0059DD0C`, with 221 bytes.
Its final jump reaches `005F8B40`, which contains only `RET`.
The saved Ghidra export includes the thirty calls but omits this final jump.
The native unregister provider at `005F8B80..005F8BA8` contains 41 bytes.
It writes the name, read pointer, release pointer, and active byte in that order. It calls no callback.
All thirty selected indices address existing fixed global records, without stack-based storage.

The C++ loop retains the call order and the provider's ordered volatile writes.
It replaces the native unrolled calls and delayed argument cleanup, so its instruction bytes and temporary registers differ.
The native caller at `0057E0C1..0057E0D3` uses neither the undefined return registers nor the returned arithmetic flags.
This evidence supports normal calls with the existing registry provider. It does not prove arbitrary machine-state or fault-stage equivalence.

The local native check and receipt are `.local/core/game-state-lifecycle-v1/audit.py` and the adjacent `audit.json`.
The check verifies the original executable hash, complete call order, both stack cleanups, tail target, provider, and caller continuation.
The existing registry check now verifies all 832 bytes after shutdown, including the untouched 34 records.
It restores the previous registry after the check.

## Session model counter

`ServerStepModel::advance_005a1910` now supplies the missing session-step dependency.
Main `005A1910..005A1916` increments the DWORD at receiver offset `0x5B6`, then returns.
Unsigned arithmetic retains wraparound from `0xFFFFFFFF` to zero.
The source adds no model allocation or storage owner.
The existing call remains in `game_server_session_step.cpp`.

Both normal Debug and Release objects match all seven original bytes: `FF 81 B6 05 00 00 C3`.
Neither body has a relocation, call, stack adjustment, or temporary-register write.
The complete instruction match retains the native memory increment and carry flag behavior.
This result covers this method, not the complete session-step graph.

The original executable SHA-256 is `ABE08CA80B2EB94E571A2E5228A5F16CF226C140A5FBCA0E9A893E6A2D43A6F2`.
The original file offset is `0x001A1910`.
The saved decompiler body is `.local/main/exports/NR2003.exe/functions/005a1910.c`.
The local check and byte receipt are `.local/core/session-step-counter-v1/check.py` and the adjacent `audit.json`.
The check reads the original PE sections and both normal build objects.

The source inventory contains 965 address-associated bodies from `NR2003.exe` in the modules that this document covers.
This inventory does not count qualified replacements. Some current bodies still fail native fidelity checks.
Seven functions read the series root, series count, selected index, or series records.
One function checks the allowed car classes for a series.
One function selects the first allowed class from class numbers 1 through 4.
Two functions expose and search the registry of car classes.
Five more functions change the selected series, search its directory, change the profile series, or return directory strings.

Twelve more bodies load series, initialize profiles, release cars, reset car metadata, or set the category.
The initial core batch includes the game entry body, eight category methods, and twenty profile methods.
The scheduler batch adds twenty-seven bodies for task startup, shared state, signals, and cleanup.
The clock batch adds nine bodies for the timer worker, CPU calibration, time period control, and x87 conversion.
The service batch adds thirteen bodies for timer service, worker startup, thread methods, and lock rotation.
The feedback batch adds nine bodies for communication feedback, foreground requests, and signal dispatch.

The series access methods and class query share `series_state`, which represents the original global state.
The class query also retains its explicit-state form for local checks.
It does not contain the series loader or a complete game loop.

## Session-input update and reset evidence

The missing update dependency at `0057ABC0..0057AF2C` has a retained 877-byte window with 240 native instructions.
It contains eleven direct calls and the alternate tail jump at `0057ABD1` to `0057BDD0`.
All internal direct targets land on instruction starts. The RET precedes later branch-reached code.
The capture receipt is `.local/core/session-input-0057abc0-capture-packet-v2/llvm-01/result.json`.
Its SHA-256 is `717b98f48ca24fed67a6941a5416b82d2610f5e4a82fdf51a8360b8b554e8d36`.
Root and independent review agree with all 27 input records, six outputs, and complete byte coverage.
The native processed-byte address uses a ten-byte stride, unlike the apparent five-byte decompiler stride.
External providers, state ownership, and complete function-chunk ownership remain unqualified.

The ordinary update route calls reset `0057BDB0..0057BDC6` before input samples.
Its 23 bytes contain eight instructions and no outgoing call.
Each iteration clears BYTE at base+4 before DWORD at base, then advances the base by ten.
The fixed range `00D35B18..00D3637E` gives 215 iterations and 430 ordered stores.
The stores leave the hysteresis byte at offset five and input-mask DWORD at offset six untouched.
EAX finishes at `00D3637E`, ECX finishes at zero, and equality CMP supplies the final arithmetic flags.
EDX and nonvolatile registers remain unchanged. Plain RET reads the actual return word.

The reset receipt is `.local/core/session-input-reset-0057bdb0-capture-packet-v1/llvm-01/result.json`.
Its SHA-256 is `e1231b848f23808f3f0f5918d10d2c5aa67877f2eee050cae7d51ed7862c466b`.
Root and independent review agree with all 24 input records, six outputs, raw bytes, and instruction rows.
Original Main has an empty base-relocation directory and the RELOCS_STRIPPED flag. No original HIGHLOW entry is invented.
The existing state view remains undefined and unsized, without a new allocation owner.

The first private source attempt stops in Debug on conflicting WinSock header declarations. Release does not start.
Its receipt is `.local/core/session-input-reset-0057bdb0-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `c201815be6ad031463bce041cedc17b7d2a497001d5c0324d23a519a56e86973`.
All 370 compiler input records remain unchanged. No object exists for native comparison.
This context failure supplies no emitted-body rejection, recovered function, normal adoption, or count change.

A separately reviewed context correction adds only `WIN32=1` and `WIN32_LEAN_AND_MEAN`, which the normal target already defines.
The source and header remain unchanged. Both corrected private compiler invocations succeed.
Their receipt SHA-256 is `1d08b386cc4928500a2dc1b94293bb34a0c649d8c618eb8241a21e3a64395e0d`.
Both emitted bodies contain 37 bytes instead of 23, with immediate-zero stores and no native `XOR ECX,ECX`.
Incoming ECX and flags therefore survive to the first store instead of the native zero register and XOR flags.
The symbolic address bindings match, but those register and fault-state differences prevent adoption.
The initial header failure remains separate and unchanged. No source variant or count change follows.
Complete physical-object review now confirms the rejection in both configurations.
The observer is `.local/core/session-input-reset-0057bdb0-object-observer-v1/inspection-01.json`.
Its SHA-256 is `6b6a637cc9a0f7cca767b8013f67a27f8e12f2419f7aae637ee33f6205e1f884`.
Root and independent review agree with all 417 input records, ten physical regions per object, and 43 controls per configuration.
The positive native fixture is synthetic, not an original COFF object or proof of a stripped native relocation.

### Capture-mode input tail

The alternate target `0057BDD0..0057C409` now has a first fixed native capture with 1,594 bytes and 420 instructions.
Its receipt is `.local/core/session-input-tail-0057bdd0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `99ca0919fa4fb73560d6f87534f4c0b108794d5746f4eeb8deee9b27b27190d4`.
Root and independent review match seventeen input records, six outputs, every original byte, and all internal direct targets.
The body contains 44 direct calls, 63 conditional branches, thirteen internal jumps, and one external tail jump.

The actual copy uses seven REP MOVSD iterations followed by MOVSB, without CLD.
Its direction and overlap effects cannot become an assumed forward record assignment.
Two call pairs retain four argument words while a matching helper receives three more words.
Their actual output pointer still names the original match-index stack word.
The final route restores saved registers and local storage before JMP `0057C790`, rather than CALL followed by RET.
The plain RET route remains separate at `0057C409`.

The next bounded dependency is modifier helper `0057C4E0`, whose four call sites consume actual metadata or input-provider results.
Its decompile does not qualify a readable implementation. Other providers, x87 behavior, state ownership, and final linkage remain unresolved.
No source adoption, compiler run, inventory increase, runtime execution, or component qualification follows.

### Native input-modifier helper

The first fixed capture of `0057C4E0..0057C50D` checks 46 bytes and twelve instructions.
Its receipt is `.local/core/session-input-modifier-0057c4e0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `f760ee5f7be642fc4233e3ec52de097f182583f1fdf91674596fe337bac8c884`.
Root and independent review match eighteen input records, six outputs, three closed branches, and four actual parent calls.
An initial review expected thirteen rows. The corrected count changes no capture or decoder command.

The helper samples its DWORD argument into ECX before it clears EAX.
It expands each nonzero pair among bits 16 through 21 into two set output bits.
The final highest-pair TEST can leave ZF set even when lower pairs produce a nonzero return value.
The value check covers all 64 selected-bit combinations and the ignored bits. It is not a machine-equivalence proof.
The first readable proposal uses three branches, one built-in unsigned argument, and the existing core-leaf pragma context.
It remains private and unqualified. No canonical caller, owner, implementation count, or component status changes.

### First input-modifier source check rejected

The first fixed Debug and Release pair compiles the unchanged private source, but both bodies contain 58 bytes instead of 46.
Their first PUSH ESI precedes the argument read. Native code reads the argument before any stack write.
The output also leaves a normalized first pair in ECX and a partial result in EDX.
Native ECX retains the complete input, while native EDX remains unchanged.
The emitted arithmetic and conditional moves therefore do not establish native register or fault behavior.
Defined final arithmetic flags can still match. They are not a rejection reason by themselves.

The receipt is `.local/core/session-input-modifier-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `79346e6b5b7b0bf39a87207b0f930f84d21e2928bff94791fec79ff6dd2e4b8f`.
Root checks all 113 before/after records, fourteen outputs, eight packet pins, exact commands, and the fixed environment projection.
The full objects contain 1,962 and 885 bytes. Both retain the same 58-byte code without code relocations or external providers.
No compiler retry, source variant, canonical adoption, normal build, runtime execution, or recovery credit follows.

### Native input-record matching helper

The first fixed capture of `0057C410..0057C4D1` supplies 194 bytes and 82 instructions, without outgoing calls.
Its receipt is `.local/core/session-input-match-0057c410-capture-v1/llvm-01/result.json`.
Its SHA-256 is `b80df473435d4abe7586a3855f2510362644fd57d0db891f040f58e7ff4d7baf`.
Root and independent review match twenty input records, six outputs, fourteen closed branches, four plain returns, and three actual caller packets.
The caller packets preserve the actual output-word pointer across existing pending arguments.

The helper reads its start index before register saves. A signed start of at least 215 skips the source-pointer read.
The matching loop uses a 29-byte stride and separate byte or DWORD comparisons for types one, two, and four.
Its three success paths use different output registers and different AL-update/store order.
The failure path clears only AL, not complete EAX.
The native contract retains these obligations without a source proposal, storage owner, implementation credit, or component qualification.

### Additional native matcher caller

The first capture of `0057A7E0..0057A863` supplies 131 bytes and fifty instructions.
Its receipt is `.local/core/session-input-match-caller-0057a7e0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `3e7246677badc74195d774b8533fe36743c3980f34e984e7ed4513b8f0099e94`.
Root checks twenty unchanged input records, six outputs, five closed branches, and three direct calls.

The caller reuses one actual local word as the matcher output and search index.
It tests AL after cleanup, then selects between clearing the matched record and clearing the source record.
After the first clearing call, it reloads the actual local word before argument cleanup.
The final POP ECX reads that current word, not the original incoming ECX.
The adjacent native contract retains these stack, register, alias, and fault boundaries.
The matcher and state providers still lack qualified readable source. No source count or component qualification changes.

### Native record mutations and publication

Three additional providers now have a first capture with 211 bytes and 62 instructions.
Pending-state provider `0057C6B0` reads its first and fourth arguments only after its count provider returns.
It ignores the third argument and retains a partial-DL sample before five ordered mutations.
Clear `0057C680` reads the actual index first, performs two stores, then jumps directly to publisher `0057C790`.
The publisher reserves 860 stack bytes and builds a unique-key list from 215 candidate positions.
It captures the global mask once but freshly reloads a key before each append.

The receipt is `.local/core/session-input-record-providers-capture-v1/llvm-01/result.json`.
Its SHA-256 is `a040b55b4f7b9321b454e809e48dc36dc68256fe89b466c82b55e2ac05856666`.
Root and independent review match 22 unchanged inputs, fourteen outputs, five existing caller windows, and the actual provider edges.
The adjacent contract retains the real tail, scratch address, pending packets, flags, and partial-register effects.
Providers `005D0420` and `005D0140` remain unresolved. No record owner, source adoption, inventory credit, or component qualification follows.

### Native input-key publication provider

The first capture of `005D0140..005D0167` supplies 39 checked bytes and sixteen instructions.
It reads its count before any stack write. Zero count skips the source-pointer home entirely.
The nonzero, nonnull route uses REP MOVSD from DS to ES without CLD.
Every route then writes a scalar zero at the wrapping address `00F5C988 + 4*count`, independently of the copy direction.
The copy route restores EDI before that store, while every route restores ESI afterward.

The receipt is `.local/core/input-key-publication-005d0140-capture-v1/llvm-01/result.json`.
Its SHA-256 is `cd1f43504d4c6a7ce67e813648e49fb368d886de9a6ae425de9a61527f28b49e`.
Root and independent review match 21 input records, six outputs, all original bytes, and both closed branches.
The adjacent native contract has SHA-256 `72b7608096c4e5b00ae2359360f3b9b836d7fa46ebda86034af3bb8938c62278`.

The existing unsized anchor `input_previous_event_00f5c988` supplies the genuine destination name without a new owner.
The publisher's intact local scan supplies counts zero through 215, but that caller bound does not restrict the helper's full input domain.
Existing intrinsic patterns justify a first readable hypothesis, not an assumption about emitted registers, flags, frames, or DF behavior.
No source adoption, compiler trial, or implementation credit follows from this native capture.

### First input-key publication proposal rejected

The first fixed Debug and Release compiler runs succeed, but neither emitted body passes the native gate.
Debug contains 56 bytes and 22 instructions. Release contains 66 bytes and 20 instructions, rather than native 39 bytes and sixteen instructions.

Debug saves EBX before the count read and calls an out-of-line address helper.
It restores ESI before the terminator store, changes ECX, leaves EDX unchanged, and replaces the native comparison flags through stack cleanup.
Release retains the first count read and copy-route restore order, but omits the zero-count ESI save and leaves EDX unchanged.
Its TEST instructions also leave AF undefined, while native CMP against zero defines AF as zero.
The unused Release helper is not a reached call.

Both bodies retain REP MOVSD without CLD and the independent wrapped terminator address.
Those matches do not resolve the stack, register, flag, alias, and fault differences.
The first results remain rejected without a source variant or compiler retry.

The inspection is `.local/core/input-key-publication-compile-v1/inspection-01.json`.
Its SHA-256 is `fb6d21d53c1796d5881615208358e5b7caadffc835147cc89c7678ac8c0b85cb`.
Root and independent review check 377 unchanged inspection records and both complete physical objects.
The adjacent review retains every section, relocation, physical symbol record, auxiliary record, and byte.
No canonical implementation, normal build, inventory credit, or drop-in qualification follows.

### Native axis-count provider and first source rejection

Provider `005D0420..005D0432` contains eighteen checked bytes and six instructions.
It reads the active byte into AL, then unconditionally reads the complete count into ECX.
NEG AL and SBB produce a full mask before AND selects zero or the full count.
The body leaves EDX unchanged, uses no frame or argument word, and executes plain RET.
The pending-state caller relies on preserved ESI and later changes only DL.

The native receipt is `.local/core/input-axis-count-005d0420-capture-v1/llvm-01/result.json`.
Its SHA-256 is `ecda45c948d5c23638b9471c21e12c78377727eb444e85381de366d9abe06e87`.
Root and independent review match all 25 input records, six outputs, original bytes, and the existing caller prefix.

The first readable source reuses the existing active and count symbols without a new owner.
Both fixed compiler runs succeed, but each emits twenty bytes and six instructions.
They read active into CL, clear EAX before the count read, read count into EDX, and select the result through CMOVNE.
Those instructions change the count-read fault packet, ECX residue, and EDX preservation.
Their final TEST flags describe the active byte, not the returned count-derived result.
For active one and count zero, native ZF is one, while the emitted ZF is zero.
This conditional state comparison does not claim a demonstrated caller-reachable case.

The inspection is `.local/core/input-axis-count-compile-v1/inspection-01.json`.
Its SHA-256 is `e1d2095ecb3888fe9cf4443434a5601409d2ddf3af0d6aa41c7490773141334a`.
Root checks all 345 inspection records and both complete physical objects, including every symbol, auxiliary record, section, and relocation.
The unchanged native gate rejects both first objects. That first packet grants no source variant, retry, canonical adoption, or implementation credit.

### Separate axis-count size-context trial rejected

A separately reviewed hypothesis changes only one pragma byte, from `gty` to `gsy`.
The statements, header, volatile reads, ABI, compiler, and fixed command flags remain unchanged.
Both first compiler runs succeed, but both emit the same twenty-byte CMOV body as the preserved speed-context failure.
The changed preference repairs none of the register, fault-state, or final-flag differences.

The compiler receipt is `.local/core/input-axis-count-size-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `037fc164f70ec59766a263c4fc70b42b8d4d63977360b4dc4739ba07bc97f611`.
The complete inspection is `.local/core/input-axis-count-size-compile-v1/inspection-01.json`.
Its SHA-256 is `83105bb8d02816826b743a08f3d91364e588471dddfd4bcb34063deaf348a1a2`.
Root checks all 376 current inspection identities and both complete objects, with 16,572 Debug bytes and 959 Release bytes.
Each object retains ten physical regions, one public body, and two genuine undefined dependencies.
Independent review agrees and records the changed section characteristics without claiming identical whole objects.
The adjacent `FIRST-RESULT-REVIEW.md` retains the complete rejection and physical-object boundaries.
The first failure remains unchanged. No further variant, canonical adoption, normal build, runtime execution, or implementation credit follows.

### Next shared input-provider frontier

The pending-state body starts at `0057C6B0`, not `0057C6A0`.
Its only direct CALL reaches the already-audited axis-count provider.
The next substantive dependency belongs to the shared capture-mode parent: provider `0057A870`.
The catalog assigns 262 bytes. The later capture checks that complete window without proving the source signature or incoming-reference closure.

Two retained parent packets call that provider before a later clear call and one combined twelve-byte cleanup.
The provider's two argument words remain pending across the clear call.
The selection is `.local/core/session-input-next-provider-selection-v1/SELECTION.md`.
Its SHA-256 is `1defd8e83cf437dd33d95247de9b7c7c7cda95798a73191abe2e1be1952feff4`.
No new capture packet, compiler trial, source implementation, or function credit follows from that catalog selection.

### Native shared input-boundary provider

The first capture of `0057A870..0057A976` checks 262 original bytes and 76 contiguous instructions.
Its nine direct calls reach seven providers. All ten local branches reach captured instruction boundaries.
The receipt is `.local/core/session-input-0057a870-capture-v1/llvm-01/result.json`.
Its SHA-256 is `1a72115a7b295e1a1d8e83ceee8863f955c259d3ce82371d392178ab68b6ef8b`.
Root and independent review match nineteen current input records, six outputs, original instruction bytes, and both retained caller contexts.

The first copy starts after the clear-call argument push. Both copies retain the actual direction flag without CLD.
Axis sampling reads a fresh count each pass and performs FSTP before argument cleanup, through actual provider-left ESI.
The second public word receives its only read after the second copy and optional reset call.
Final publications follow the mandatory reset call and interleave with actual saved-word pops.

The adjacent `NATIVE-CONTRACT.md` records those accesses, x87 effects, provider packets, and unnormalized exits.
Its SHA-256 is `f0f8336d7e2d08bdaffe10d221fcf9c6a997040d7b490b3e7d5b3cf8d9c11b88`.
The later sample/key capture checks providers `005D0750` and `005D0070` separately.
No source candidate, compiler run, implementation credit, or complete input-chain qualification follows.

### Native axis-sample and key providers

The first capture checks 28 bytes at `005D0750` and fifty bytes at `005D0070`.
Their eight and eighteen instructions contain three closed conditional branches, without a CALL or external tail.
Root and independent review match all 28 current inputs, ten outputs, three caller contexts, and the original zero constant.
The receipt is `.local/core/session-input-sample-key-providers-capture-v1/llvm-01/result.json`.
Its SHA-256 is `2961a323c391bb2a976faa12bc21d92f9214bbf925248c500c3dfcf32149bc09`.

The inactive sample route skips the public index read and loads the genuine zero through x87 FLD.
The active route loads sample bits through the captured DWORD index, without a provider range guard.
The provider preserves ESI locally. This closes the parent's ESI dependency at its subsequent FSTP.

The key provider reads its output pointer only after the captured key bit passes.
Its optional output store precedes the actual ESI pop and global key update.
Both return routes change only AL, retaining the captured word's upper bytes.
An output alias can change the saved ESI word. No disjoint-buffer assumption follows.

The adjacent `NATIVE-CONTRACT.md` records the memory order, fault states, flags, and genuine declarations.
Its SHA-256 is `20eadd161af975adabe178ac1e6c26572510dda7847f4b3faebdc6ca3a6b95aa`.
No source implementation, compiler run, new storage owner, provider index limit, or function credit follows.

The separate source-readiness assessment retains the raw-float access and exact x87 obligations before any sample-getter proposal.
Its path is `.local/core/input-axis-sample-readiness-v1/ASSESSMENT.md`.
Its SHA-256 is `4dadb7f47089a22e88de2283d7628d2c374969a389d292556d4eca4ce06f51d7`.
The existing sample storage has a volatile DWORD declaration. Numeric float conversion does not preserve its raw bits.

### First key-consumer compiler trial rejected

The first private C++ proposal for `005D0070` compiles in both fixed configurations.
Both emitted bodies contain 78 bytes instead of native fifty bytes.
The compiler adds an unconditional ESI save before the first public read and spills the key snapshot over the public index word.
Native code saves ESI only around a nonnull output store. It keeps the original key snapshot in EAX.

With captured key `80010002h` and output at entry ESP plus four, the emitted output overwrites that snapshot spill.
Native code publishes key `80010000h` and returns `80010001h`.
Both emitted bodies instead publish `00010000h` and return `00010001h` on that alias path.
This is a static instruction trace, not an executed game example or demonstrated caller-reachability claim.
The added save, changed registers, public-word writes, and fault states also fail the unchanged native contract.

The compiler receipt is `.local/core/input-key-consume-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `48611a92925fccb9a2389aa01d6578b2b775d833776087e79a5a540a8d6dcd47`.
The complete inspection is `.local/core/input-key-consume-compile-v1/inspection-01.json`.
Its SHA-256 is `2957dd0332054284d3007208ddc911c96da0fbf6975c390872b11e40cd75026c`.
All 179 current inspection identities match. The complete objects contain 5,192 Debug bytes and 971 Release bytes.
Each retains ten physical regions, one public body, and only the genuine undefined key anchor.
The adjacent independent `FIRST-RESULT-REVIEW.md` agrees with the snapshot-alias failure and records all 24 emitted instructions.
Its SHA-256 is `0fe9fac2ecbfe23c798578ea74b8ccf9fadd3ed3a3f9b160d50bb80ea8a4e7bf`.
Ordinary completed-return arithmetic flags match. That limited match does not repair the key-value, register, stack, or fault failures.
No compiler retry, source variant, canonical adoption, normal build, runtime execution, or function credit follows.

The separate spill diagnosis selects an address-free DWORD snapshot as a possible next source mechanism.
Its path is `.local/core/input-key-consume-spill-diagnosis-v1/DIAGNOSIS.md`.
Its SHA-256 is `c97058f24f2ca5f86ef16594aa18055b420efe894517a7df1685e3b0f965ad49`.
A full-width mask can still change native byte-operation flags. No second source or compiler experiment follows from this diagnosis.

### Separate DWORD snapshot trial rejected

Root separately selects one DWORD snapshot experiment after the preserved diagnosis.
Both fixed configurations compile to the same 69-byte body with 23 instructions.
The public-index spill disappears, and the earlier `80010002h` output-alias values now match.
However, the unconditional ESI save, changed register roles, late POP, and DWORD-derived flags still fail the full native contract.

For successful snapshot `80010002h`, emitted SF=1 and ZF=0. Native byte-clear flags give SF=0 and ZF=1.
An aliased key at the saved ESI word also exposes the changed POP order.
These are static instruction comparisons, not game-runtime or caller-reachability claims.

The complete inspection is `.local/core/input-key-consume-dword-compile-v1/inspection-01.json`.
Its SHA-256 is `7cc881888970bfc816bce0b69bf17147755c212aacfa626a92142ebc93e11bf6`.

All 210 current input identities match. The complete objects contain 5,123 Debug bytes and 966 Release bytes.
The adjacent `INDEPENDENT-RESULT-REVIEW.md` checks all physical regions, symbols, relocations, and manual encodings.
Its SHA-256 is `8d04bf0f744c5ad166cfab87402931e983da9326f035925fceda6f19ddacba7c`.
Neither experiment enters the normal build. No runtime, source adoption, narrower gate, or function credit follows.

### First read-only key-query proposal rejected

The distinct query at `005D0060` has fourteen native bytes and four retained instructions.
One private readable proposal uses the genuine key anchor and a legal byte view of the captured index.
Both first fixed compiler commands succeed, but each emitted body contains 26 bytes and seven instructions.
The added DWORD store, BYTE store, and DWORD reload use the public argument home.
These accesses violate the native no-store, fault, alias, and read-epoch contract despite matching ordinary values and final byte flags.

The complete objects contain 4,777 Debug bytes and 908 Release bytes.
Both retain only the genuine undefined key anchor, with DIR32 at executable offset `0Bh` and no helper or frame.
Those matching details do not repair the added accesses.
The observation is `.local/core/input-key-query-005d0060-compile-v1/inspection-01.json`.
Its SHA-256 is `f89a90fd3b963d94d2d64eae3338fb059b27c6353cceabdcaef3c86c9bfd60b8`.

Root and independent review check all 244 observation inputs and complete physical objects.
The first pair and rejection remain preserved without another source variant, compiler context, decoder, or normal adoption.
No source inventory increase or complete-component qualification follows.

### First record-clearing proposal rejected

The first readable clearing proposal compiles in both configurations, but each emitted body contains 29 bytes instead of native 36 bytes.
The first public index read, ordered stores, and genuine publisher jump match.
However, IMUL scales EAX before the dirty-byte store. Native code performs its address arithmetic after that store.
The emitted body also omits native ECX's seven-times-index value and the native SUB flag source.
The resulting dirty-store fault state and publisher-entry packet differ.
IMUL's undefined flags receive no fabricated deterministic values.

The receipt is `.local/core/session-input-record-clear-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `ba8f677442be0dfbeafb0fd011511f180ec24cafea26a93d39202b3f35941969`.
Root and independent review match 126 unchanged driver records, fourteen outputs, eight packet records, commands, and the environment projection.
The adjacent review accounts for both complete COFF objects and all five emitted instructions.
No retry, source variant, normal adoption, inventory credit, or component qualification follows.

## Native modem-enabled predicate

The missing game-main dependency `0055D540..0055D54D` contains fourteen bytes and five instructions.
The adopted caller reaches it at `0043E76C` and tests AL at `0043E771`.
The provider first reads byte `00C081A8` into CL, before it clears EAX.
A fault at this read therefore retains incoming EAX, ECX, and flags.

The successful read preserves ECX's high 24 bits. XOR clears full EAX, TEST samples CL, and SETE writes AL.
Physical EAX is exactly one for a zero sample, or zero otherwise.
The final defined flags reflect the sampled byte, not the returned predicate.
Plain RET reads the actual return word. The body has no frame, provider, explicit store, or public stack-argument read.
EDX and the nonvolatile registers remain unchanged. No instruction changes DF or x87 state.

The receipt is `.local/core/game-main-modem-predicate-0055d540-frontier-v1/audit-01.json`.
Its SHA-256 is `e05dba297e9c4a63bdb6f0bfd13a2fd1b5caf19e0f04790cb322a475018fa760`.
All 31 input identities match. Twenty-two changed-input controls fail, with 768 finite byte and ECX-pattern samples.
The ledger annotates the known native sequence, without an independent x86-semantics proof.

Existing profile evidence associates the byte with `disable_modem`. Its virtual-tail location does not establish a canonical storage owner or lifetime.
The current bool declaration remains a caller view, without a proved original C++ prototype.
The first readable hypothesis remains private and unqualified. No compiler result or normal adoption follows from this native audit.

### First private modem-predicate check

The first fixed Debug and Release pair compiles the existing bool caller view without a source change.
Both emitted bodies contain eleven bytes instead of native fourteen bytes.
MOV AL replaces native MOV CL, and the native full-EAX clear disappears.
The actual result keeps incoming EAX's high 24 bits and leaves all ECX bits unchanged.
The native body instead clears those EAX bits and replaces CL with the byte sample.

AL, common defined TEST flags, the initial byte-read fault state, and the plain-RET stack boundary match.
Those matches do not repair the full register-state mismatch.
Neither object adds a frame, store, helper, provider, or storage owner.

The receipt is `.local/core/game-main-modem-predicate-0055d540-compile-v1/inspection-01.json`.
Its SHA-256 is `6b57d89543678d6d71bddf704b8e1b5332973ec17e7404174d7c3c5cd828cd72`.
All 72 input identities match. Each complete object retains ten physical regions and all metadata without normalization.
The Debug object contains 1,900 bytes. The Release object contains 907 bytes.
Thirty-four changed-input controls fail per configuration, with 3,072 finite arithmetic cases.
Independent inspection agrees with both complete objects, native bindings, register differences, and matching boundaries.

The first proposal remains rejected. No canonical source, ABI change, normal build, runtime execution, or recovery credit follows.

### Private DWORD modem-predicate match

The native full-EAX clear supports a distinct DWORD-return source view, without a claim about the original C++ prototype.
`modem_enabled_0055d540` retains the same volatile byte sample and zero comparison, with unchanged house compiler context.
Both private objects now match all fourteen native bytes and the byte-address binding at offset two.
The original CL, EAX, TEST flags, initial read-fault state, and plain return remain intact.
No helper, alias, wrapper, storage owner, or additional executable body appears.

The receipt is `.local/core/game-main-modem-predicate-0055d540-dword-view-v1/inspection-01.json`.
Its SHA-256 is `5ff74a8066ebfef726ef29a2733c17528289a1d34c41c41c13fa730f0f960c16`.
All 111 identities match, including all 72 unchanged pins from the earlier bool rejection.
The complete objects contain 3,074 Debug bytes and 925 Release bytes, with ten physical regions each.
Twenty-seven changed-input controls fail per configuration. Independent inspection agrees with both complete objects and the unchanged native requirements.

At this private checkpoint, the old bool proposal remains rejected and its canonical caller reference remains unchanged and unresolved.
The private match alone does not select the original address or bind that caller.
Normal adoption, unique provider selection, component binding, final linking, and recovery credit remain separate requirements.

### First normal modem trial stopped

The first normal trial adds the exact private source and header, one CMake entry, and one actual caller retarget.
Both fixed library builds finish without warnings or errors. The complete normal qualification then stops at the caller relocation comparison.
No retry or weaker gate follows.

Both callers retain all 984 executable bytes and 91 executable relocations.
Only the intended call changes its logical target, but the compiler also changes physical symbol indices and data payloads.
The new target occupies physical symbol index 75, not the required index 62.
An index-only allowance cannot qualify these additional data changes.
The provider itself retains the fourteen-byte native instruction sequence and genuine byte binding.
That match does not qualify the complete trial.

The local failure record is `.local/core/game-main-modem-predicate-0055d540-dword-normal-gate-v1/FAILURE-01.md`.
The frozen scripts, manifests, build logs, and actual objects remain unchanged evidence.
Root30 retains the preceding accepted outputs. Root32 preserves all 4,007 trial build files.
The separate source capture preserves 2,391 source and evidence files.
No recovery count or drop-in qualification changes.

### Accepted state restored after the modem trial

The two canonical text files now match their preceding accepted bytes.
The two added source files and two extra objects moved into recoverable local storage.
No trial evidence was deleted.

The restore receipt is `.local/core/game-main-modem-predicate-0055d540-dword-safe-restore-v1/restore-01/result.json`.
Its SHA-256 is `91df269a7ca42685cdd91829f4567f05d76075551819ff5603df2728c3f102dd`.
All 4,005 selected build files match accepted bytes, timestamps, and attributes.
The restore writes 43 payloads and changes metadata on 39 more files. It leaves 3,923 files unchanged.
Both archives contain the exact accepted 1,727-member payload sets.

Main and an independent reviewer checked the restored files, four moves, callers, projects, traces, and protected evidence.
The canonical worktree is clean before this documentation update.
This result restores an accepted build. It does not prove a new source build or qualify the modem trial.

## Background-wake setter

`set_game_wake_0055a620` recovers the twenty-byte body at `0055A620..0055A633`.
The native body captures both public argument DWORDs before either store at `00C06D32` and `00C06D36`.
It leaves the low word in EAX and the high word in ECX. EDX and flags remain unchanged.
The readable source uses one volatile 64-bit assignment through the existing undefined unsized state view.
No header, owner, import, assembly, source unit, or CMake entry changes.

Both normal library builds pass without warnings or errors. Each complete compiled setter contains 22 bytes, including a balanced EBP frame.
Static checks bind both DWORD captures, both stores, exact relocation fields and addends, complete function boundaries, and unique physical archive providers.
The existing wake getter and background-index setter also pass their exact static backstops in both configurations.
Independent inspection matches the original PE mapping, six compiled bodies, and thirteen unchanged input identities.
Private evidence remains in `.local/core/background-wake-setter-copy-probe-v1`.

The earlier shift-based draft remains rejected. The new assignment adds no shift, stack-check, or other helper call.
The core total becomes 867 bodies, including ten application bodies. The project total becomes 3,884.
No behavioral test or original code runs. Arbitrary aliases, faults, concurrency, atomic stores, complete ownership, and full background behavior remain unproven.
The emitted bodies establish this installed compiler's access sequence, not portable C++ alignment or lifetime guarantees for arbitrary objects.

## Background-wake getter

`game_wake_0055a640` recovers the twelve-byte body at `0055A640..0055A64B`.
The native body reads `00C06D32` into EAX, then `00C06D36` into EDX, and returns.
The readable source uses one undefined unsized state view. It adds no storage owner, assembly, import, or source unit.
The core total becomes 866 bodies, including ten application bodies. The project total becomes 3,883.

Both normal library builds pass. Static checks bind both compiled bodies, ordered DWORD reads, physical relocation addends, and unique archive definitions.
Debug adds only a balanced EBP frame. Both configurations preserve the other registers and flags without helpers.
Private evidence remains in `.local/core/background-wake-getter-v1`.
The earlier shift-based wake setter draft failed static review and remains rejected and uncounted.
Its Debug shift and stack-check helpers do not preserve the native register effects. The rejected draft remains in `.local/core/background-wake-setter-rejected-v1`.
No behavioral test or original code runs. Arbitrary aliases, faults, concurrency, atomic snapshots, complete state ownership, and full background behavior remain unproven.

## Background-index setter

`set_game_background_index_0055ab30` recovers the ten-byte body at `0055AB30..0055AB39`.
Its three native instructions load the public input, store that DWORD at `00C06926`, and retain the input in EAX.
The readable definition reuses the existing canonical unsized state view. Its declaration now exposes the native DWORD return.
The existing background caller ignores that return. No owner, assembly, import, source unit, or CMake entry was added.
The core total becomes 865 bodies, including ten application bodies. The project total becomes 3,882.

Both library builds pass. Static checks bind native bytes, exact compiled bodies, canonical relocations, and unique archive definitions.
Both compiled bodies preserve other registers and flags with balanced EBP frames and no helpers.
Debug reloads the public argument after the store. The proof requires a stable normal call stack disjoint from image state.
Private evidence remains in `.local/core/background-index-setter-v1`.
No behavioral test or original code runs. Arbitrary aliases, faults, concurrency, complete state ownership, and full callback behavior remain unproven.

## Background-object getters

Two complete six-byte getters expose the interface pointers that the recovered startup code publishes.
`background_first_object_00538b00` reads `00BE0E38` at `00538B00..00538B05`.
`background_second_object_00538b10` reads `00BE0E3C` at `00538B10..00538B15`.
Each native body loads the full DWORD into EAX and returns without argument cleanup.
The readable definitions reuse the canonical unsized address views and existing function declarations.
They add no assembly, storage owner, import, source unit, or CMake entry.
The core total becomes 864 bodies, including ten application bodies. The project total becomes 3,881.

Both library builds pass. Exact static checks bind both native bodies, four compiled bodies, canonical relocations, and unique archive providers.
Debug adds balanced EBP frames. Both configurations preserve the other registers and flags without helper calls.
Private evidence remains in `.local/core/background-object-getters-v1`.
No behavioral test or original code runs for these branch-free getters.
Private-stack aliases, arbitrary faults, concurrency, complete storage ownership, and the complete background callback remain unproven.

## Background-phase getter

`game_background_phase_0055a5a0` recovers the complete six-byte body at `0055A5A0..0055A5A5`.
Its two native instructions read the DWORD at `00C067D0` into EAX and return without argument cleanup.
The readable body uses one volatile read through the existing canonical declaration.
It adds no assembly, data owner, import, source unit, declaration, or CMake entry.
The core total becomes 862 bodies, including ten application bodies. The project total becomes 3,879.

Both shared library builds pass. Static checks bind the original bytes, exact compiled instructions, canonical relocation, and unique archive providers.
Debug adds only a balanced EBP frame. Release retains a load and return.
Both forms preserve the other registers and flags. Neither calls a helper.
The private evidence remains in `.local/network/session-events/phase-getter-v1` and `.local/core/game-workers`.
No behavioral test or original code runs for this branch-free getter.
Private-stack aliases, arbitrary faults, concurrency, complete state ownership, and complete game startup remain unproven.

## Background-request getter

`game_background_request_0055a5c0` recovers the complete six-byte body at `0055A5C0..0055A5C5`.
Its two native instructions read the DWORD at `00C067D4` into EAX and return without argument cleanup.
The C++ body uses one volatile read through the existing canonical state declaration.
It adds no assembly, data owner, import, source unit, or CMake entry.
The core total becomes 861 bodies, including ten application bodies. The project total becomes 3,877.

Both shared library builds pass.
Static qualification binds the original six bytes, exact compiled instructions, canonical data relocation, and one provider in each archive.
Debug adds only a balanced EBP frame. Release retains a load and return.
Both forms preserve the other registers and flags. Neither calls a helper.
No behavioral test or original code runs for this branch-free getter.
Private evidence remains in `.local/network/session-events/request-getter-v1` and the earlier event exports.

The activation callback remains unrecovered, including its saved-word aliases, recording, scene, and input dependencies.
Protected private-stack aliases, arbitrary faults, concurrency, complete state ownership, and drop-in compatibility remain unproven.

### Background-flag getter remains unrecovered

The six-byte body at `00551880..00551885` reads `00BF6E04` into AL without clearing upper EAX.
An ordinary C++ byte-return draft matches this behavior in Release, but Debug clears upper EAX.
Both library builds pass, but this difference prevents acceptance of the draft.
The draft and compiled objects remain private in `.local/network/session-events/pending-getter-probe-v1`.
Production retains no getter from this attempt. The recovery count does not change.

## Interface startup and shutdown

Eight complete bodies add 582 native bytes and 146 instructions across three source units.
The core total becomes 851 bodies, including ten application bodies. The project total becomes 3,860.
This batch adds no storage owner or import.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `00415220..004152D6` | `begin_00415220` | 183 |
| `005389D0..00538A9E` | `publish_interfaces_005389d0` | 207 |
| `0053A460..0053A488` | `StartupModelFields::initialize_0053a460` | 41 |
| `00538AA0` | `end_00538aa0` | 1 |
| `0041C0E0..0041C0F5` | `begin_0041c0e0` | 22 |
| `0041C100..0041C115` | `end_0041c100` | 22 |
| `00534950..005349B0` | `StartupFlagFields::bind_00534950` | 97 |
| `005349C0..005349C8` | `StartupFlagFields::clear_005349c0` | 9 |

The actual game entry calls both startup functions before season startup.
The existing five-byte shutdown jump now reaches its genuine one-byte return target. The jump adds no recovery credit.
These bodies publish real interface pointers and initialize selected fields. They do not construct every pointed object or complete game startup.

The fifteen-word publisher retains interleaved reads from actual incoming words and stores to canonical slots.
It captures its first argument late, then passes that captured pointer to the model initializer.
The initializer writes 48 DWORDs of `7FFFFFFE`, then 100 DWORDs of `7F`, at the native offsets.
Literal x87 comparison and status instructions retain the two scalar clamps and the final status-word overwrite of `AX`.

The flag binder retains four ordered clear blocks, its late table-pointer read, and every count-field store.
Its null path clears only two fields. The clear method writes offset eight before offset four.
The table remains an undefined unsized view. Its observed 21 entries do not establish storage ownership.
The existing model and race slots and half constant retain their canonical owners. All 31 new views remain undefined and unsized.

Private evidence remains in `.local/core/interface-startup` and the separate `.local/core/interface-startup-shared` directory.
The fresh read-only export and independent PE comparison cover all eight complete native bodies.
Both actual shared configurations pass 104 composed comparisons and four normally returning physical copied-object mutations with changed observations.
Cases visit every native instruction and both directions at all eight conditional sites.
Nine separate native-only decoded controls receive no compiled-mutation credit.

Every internal call uses its actual continuation. Every return requires its owned stack position.
Six separate rejection probes receive no semantic credit.
Whole-object checks retain executable bytes, helpers, padding, exact interfaces, relocations, and typed non-executable metadata.

Actual MSBuild records bind the approved sources, production header, compiler inputs, objects, and normal build flags.
All 233 frozen private inputs retain their hashes. Both archives retain eight unique providers and the actual game-entry and shutdown-jump bindings.
These existing callers do not enter the paired comparison.
The earlier 39-body short-model comparison, archive and codec structure, preserved inputs, import-gated Debug checks, and SafeSEH checks also pass.

The comparisons assume clear DF, bounded operand memory, masked x87 comparison behavior, and the compiler stack-equality boundary.
They do not establish hardware FP equivalence, arbitrary private-frame aliases, complete constructors, faults, threads, unwinding, or runtime equivalence.

## Shared series state

`SeriesState` represents the original memory span from `0x00C5C2E0` through `0x00C5CAF7`.
Its fields have fixed offsets from the start of this span.
The source relocates this span to the C++ object `series_state`.
The source does not attach the object to an original process.
Fields that hold original pointer values use four-byte integers to preserve the memory layout.
The source does not dereference those pointer fields.

| Original address | State field | Size |
| --- | --- | --- |
| `0x00C5C2E0` | `selected` | 4 bytes |
| `0x00C5C2E4` | `car_capacity` | 4 bytes |
| `0x00C5C2E8` | `car_entries_address` | 4 bytes |
| `0x00C5C2EC` | Unnamed state | 4 bytes |
| `0x00C5C2F0` | `name_profile` | `0x66` bytes |
| `0x00C5C356` | Unnamed state | `0xA` bytes |
| `0x00C5C360` | `records` | 16 records of `0x6C` bytes |
| `0x00C5CA20` | `count` | 4 bytes |
| `0x00C5CA24` | `car_count_address` | 4 bytes |
| `0x00C5CA28` | `car_counts` | Four four-byte counters |
| `0x00C5CA38` | `class_counts` | 32 four-byte counters |
| `0x00C5CAB8` | `category_value` | 4 bytes |
| `0x00C5CABC` | `class_profile` | `0x2E` bytes |
| `0x00C5CAEA` | Unnamed state | `0xA` bytes |
| `0x00C5CAF4` | `extra_cars` | 1 byte |
| `0x00C5CAF5` | `missing_given_name` | 1 byte |
| `0x00C5CAF6` | `missing_directory` | 1 byte |
| `0x00C5CAF7` | `missing_category_name` | 1 byte |

The source initially clears its storage.
This storage initialization does not recover the original startup sequence.
In particular, the car count pointer still needs its original initialization.

The record fields have these offsets:

| Offset | Field | Evidence |
| --- | --- | --- |
| `0x00` | `given_name[0x24]` | Getter `0x0056C090` returns the record start. |
| `0x24` | `directory[0x20]` | Getter `0x0056C0C0` returns the directory address. |
| `0x44` | `category_name[0x20]` | Getter `0x0056C0F0` returns the category name address. |
| `0x64` | `category` | Getter `0x0056C120` reads this four-byte value. |
| `0x68` | `allowed_classes` | Query `0x0056C150` reads this four-byte mask. |

The loader copies the directory at instruction `0x0056BF94`.
It copies the category name at `0x0056BFAC`.
It stores the category number at `0x0056BF88`.
The loader initializes the name profile with `given_name` at `0x0056BEAD`.
The profile uses a maximum length of `0x20` bytes within the `0x24`-byte field span.

## Access methods

| Function address | File offset | Complete source behavior |
| --- | --- | --- |
| `0x0056C020` | `0x0016C020` | Returns the series root string `series`. |
| `0x0056C030` | `0x0016C030` | Reads the count at `0x00C5CA20`. |
| `0x0056C040` | `0x0016C040` | Reads the selected index at `0x00C5C2E0`. |
| `0x0056C090` | `0x0016C090` | Returns the given name or the fallback at `0x00C5CAF5`. |
| `0x0056C0C0` | `0x0016C0C0` | Returns the directory or the fallback at `0x00C5CAF6`. |
| `0x0056C0F0` | `0x0016C0F0` | Returns the category name or the fallback at `0x00C5CAF7`. |
| `0x0056C120` | `0x0016C120` | Returns the category number or zero. |

The four record access methods resolve any negative index to `selected`.
They use a signed comparison against `count`.
They do not reject a negative selected index after this substitution.
The caller must keep `selected` within the readable record table for these methods.

The three string methods return separate addresses for their fallback bytes.
They do not return a shared string constant.
The returned pointers remain writable, as in the original code.

The original root method returns the string at `0x006F5F54`.
The source returns an equivalent constant at its relocated address.
The count and selected methods each contain one global read and one return instruction.

Caller `0x00489460` uses the given name for a menu label and the directory for series selection.
Caller `0x00424290` uses the selected category name in a display string.
Caller `0x00424350` finds a series with category zero, then uses its category name.
The exported call table records the other callers and remains in `.local`.

## Car class registry

Function `0x004279F0` writes 5 to the caller's count pointer.
It then returns the writable table at `0x00722328`.
Function `0x00427A00` searches the five integers in this table for a class number.
It returns true after the first match, or false after all five different values.
The original table contains the values 0, 1, 2, 3, and 4.

The source preserves these initial values and the writable table behavior.
The source does not replace the search with a fixed range check.

The file offsets are `0x000279F0` and `0x00027A00` for these two functions.
The registry data starts at file offset `0x00322328`.
Its bytes are `00 00 00 00 01 00 00 00 02 00 00 00 03 00 00 00 04 00 00 00`.

Instruction `0x004279F4` stores the count.
Instruction `0x004279FA` returns the table address.
Instruction `0x00427A09` compares each table value with the input class number.
Instruction `0x00427A10` stops the search at address `0x0072233C`.
The return instructions set only `AL`, as in the series class query.

The series loader calls the registry search at instruction `0x0056BF6A`.
It accepts a class mask only if every set bit has a class number in this registry.
Callers `0x00411EB0` and `0x00438970` use the registry getter.
The assertion check also changes one registry entry, checks the search result, and restores the original value.

## Class query at `0x0056C150`

The original function takes a class number and a signed series index.
If the series index is negative, the function uses the selected index at `0x00C5C2E0`.
The function compares the resulting index with the signed count at `0x00C5CA20`.
If the index is greater than or equal to the count, the function returns false.
If the class number is outside 0 through 4, the function returns false.
Otherwise, the function reads the class mask at `0x00C5C3C8 + index * 0x6C`.

It returns true if the bit for the class number is set.

The series table starts at `0x00C5C360`.
Each record has `0x6C` bytes.
The class mask has four bytes at record offset `0x68`.
`SeriesRecord` preserves this layout.

The original function has no second check for a negative selected index.
The source preserves this behavior.
The caller must provide a readable record at the resulting index when the function reads the mask.
The caller can use a pointer into an array to provide a record at a negative index.
The source does not make an invalid memory access safe.

The return value uses the low byte of the `EAX` register, named `AL`.
The original instructions leave the other bytes of `EAX` unspecified as a Boolean result.
Ghidra reports a four-byte return value because those bytes retain earlier values.
The source returns a C++ Boolean value because the caller at `0x004233C0` checks only `AL`.

| Instruction address | Evidence |
| --- | --- |
| `0x0056C154` | Compares the input index with `-1`. |
| `0x0056C159` | Reads the selected index after a negative input. |
| `0x0056C15E` | Compares the resolved index with the series count. |
| `0x0056C16A` | Rejects a negative class number. |
| `0x0056C16E` | Rejects a class number greater than or equal to 5. |
| `0x0056C173` | Starts the multiplication of the index by 27. |
| `0x0056C17B` | Shifts the value 1 by the class number. |
| `0x0056C180` | Checks the class mask at the record address. |
| `0x0056C187` | Sets `AL` to the Boolean result. |
| `0x0056C18B` | Sets `AL` to zero for rejected inputs. |

## First class at `0x004233C0`

The original function starts the class number at 1.
It calls `0x0056C150` with that class number and a series index of `-1`.
It returns the class number after the first true result.
After a false result, it increases the class number.
It returns `-1` if classes 1 through 4 are all disabled.
The function deliberately excludes class 0.

| Instruction address | Evidence |
| --- | --- |
| `0x004233C1` | Sets the class number to 1. |
| `0x004233C6` | Passes the selected-series marker `-1`. |
| `0x004233C9` | Calls the class query. |
| `0x004233D1` | Checks `AL`. |
| `0x004233D5` | Increases the class number after a false result. |
| `0x004233D6` | Continues only while the class number is less than 5. |
| `0x004233DB` | Sets the result to `-1` after all four false results. |
| `0x004233E0` | Returns the first allowed class number. |

## Series evidence

The loader at `0x0056BD60` references `series.def` at instruction `0x0056BE6C`.
It references `car_classes` at `0x0056BEF8` and `bitwise-or of allowed classes` at `0x0056BEF3`.
At `0x0056BF30`, it supplies the record mask address to the profile loader.
At `0x0056BFB9`, it advances the record address by `0x6C`.
At `0x0056C007`, it stores the record count at `0x00C5CA20`.
These references establish the table role without assumptions about individual class names.

The class query also has callers at `0x00411EB0`, `0x00428510`, `0x004296B0`, and `0x00438970`.
Other callers start at `0x004F81C0`, `0x004F8B40`, `0x00568610`, and `0x0056C390`.
Those callers remain outside this change.

The executable image base is `0x00400000`.
The file offsets are `0x0016C150` and `0x000233C0` for the two recovered functions.
The executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.
Ghidra output and LLVM instruction listings supply the static evidence.
The local Ghidra output is in `.local/main/exports/NR2003.exe/functions`.
No original executable ran.

The assertion check covers every mask from 0 through 63.
It also covers negative input indices, empty tables, rejected classes, and the absence of a second negative-index check.
The check uses synthetic records.
It does not establish compatibility with the complete game.

## Loader and selection dependencies

`src/core/series_selection.cpp` recovers the source body of the selection method at `0x0056C050`.
This method rejects an input index outside zero through `count - 1`.
For a valid index, it first calls the cleanup method at `0x0056C870`.
It then stores the selected index and passes its category to `0x005995A0`.
The receiver address for that category setter is `0x00D9568C`.

The setter calls a virtual validator at table offset `0x1C`.
It stores the new category at object offset `0x04` only after a true result.
The selection method returns true even if the category setter returns false.

The source calls `CategoryState::set_category_005995a0` on the relocated object `category_state_00d9568c`.
The member declaration preserves the original `__thiscall` convention.
This convention passes the receiver in `ECX` and removes the four-byte argument during return.
The source now contains the cleanup body, category setter body, and category validator body.
The source now contains all nine original category table entries and their method bodies.
The source body compiles, but this call chain cannot yet link into a complete program.

| Selection instruction | Source action |
| --- | --- |
| `0x0056C055` | Rejects a negative input index. |
| `0x0056C059` | Compares the input index with the series count. |
| `0x0056C061` | Calls the car cleanup method. |
| `0x0056C069` | Stores the selected index. |
| `0x0056C072` | Reads the category at record offset `0x64`. |
| `0x0056C07A` | Places the category receiver address in `ECX`. |
| `0x0056C07F` | Calls the category setter and ignores its return value. |
| `0x0056C084` | Returns 1 after a valid selection. |
| `0x0056C08B` | Returns 0 after an invalid selection. |

The same source file recovers directory search `0x0056C190` (file offset `0x0016C190`).
This method searches the directories in table order.
It calls the string comparator at `0x006C6530` for each directory.
After the first equal result, it writes the index to the caller's output pointer and returns 1.
After all different results, it returns 0 and preserves the output value.
It reads the series count before each iteration, as in the original method.

The string comparator remains an unresolved declaration.
Its original code contains a locale-dependent branch.
The source does not replace that comparator with an approximate string comparison.

Instruction `0x0056C1A2` calls the directory getter.
Instruction `0x0056C1A9` calls the comparator.
Instruction `0x0056C1B6` reads the count again after a different result.
Instruction `0x0056C1C9` writes the first equal index.

The cleanup method uses the car count pointer at `0x00C5CA24`.
It reads packed five-byte entries through the pointer at `0x00C5C2E8`.
Each entry contains a byte and a four-byte car pointer.
For each car, cleanup calls `0x004FE420` with the mask `0x3F`, then `_memFree` at `0x005CFCCC`.
Method `0x004FE420` releases several car resources through further dependencies.
Those dependencies include `0x004FEF00`, `0x005D3E60`, and `0x005D3E90`.

Cleanup then clears the capacity, car pointer, four counters, 32 class counters, and extra-cars byte.
It preserves the series records, series count, and selected index.

| Routine | Dependencies that remain unresolved |
| --- | --- |
| Loader body `0x0056BD60` | Profile initialization, profile loading, profile cleanup, and filesystem methods. |
| Selection body `0x0056C050` | Original resource destruction methods and initialized car count state. |
| Directory search body `0x0056C190` | String comparison `0x006C6530`. |
| Directory change `0x0056C1E0` | Root formatting, game path state, and original filesystem methods. |
| Car list loader `0x0056C230` | Car cleanup, directory change, roster loader `0x0056C600`, file search, and car insertion `0x0056C390`. |
| Existing car query `0x0056C340` | Packed car entries and string comparison `0x006C6530`. |
| Car insertion `0x0056C390` | Game allocator, car initialization, car loading `0x004FE280`, and resource cleanup. |

The loader uses profile methods at `0x005CFCC6`, `0x005CFD26`, and `0x005CFCC0`.
Its filesystem methods start at `0x005CFD14`, `0x005CFD1A`, `0x005CFD32`, `0x005CFD38`, `0x005CFD3E`, and `0x005CFD74`.
These imported method addresses remain dependencies, rather than substitute implementations.
No platform directory iterator or invented profile parser replaces them.

The assertion check also covers shared state reads and writes through recovered getters.
It checks exact record pointers and distinct fallback pointers.
It restores the shared state after these checks.

## Profile series change

`src/core/profile_series.cpp` recovers the full body at `0x00445150` (file offset `0x00045150`).
The body defines `nr2003::menus::change_profile_series_00445150`, which the recovered main menu calls.
It first finds the directory index and selects that series.
If either operation returns zero, the body returns without a profile change.
It copies the directory to the 32-byte buffer at `0x00897230`, then clears byte `0x0089724F`.
It clears both profile cars with resource mask `0x3F`.

The body then changes directories through the game filesystem methods.
The directory sequence is the home directory, the series root, the profile series directory, and `cars`.
After each zero filesystem result, it stops that sequence.
After four nonzero results, it loads profile car zero and then profile car one.
Each load uses mask 3 and the remaining arguments 0 and 1.
If both loads return nonzero, the body returns.

Otherwise, it clears both cars again and calls fallback selection at `0x004453A0`.
It repeats the same directory sequence and the first car load.
After a nonzero first car load, it calls the second car load and ignores that final result.
It returns without a further cleanup or rollback.
The source preserves this behavior.

| Instruction | Evidence |
| --- | --- |
| `0x0044515B` | Calls directory search `0x0056C190`. |
| `0x00445170` | Calls series selection `0x0056C050`. |
| `0x00445188` | Copies the profile directory with `_strncpy`. |
| `0x00445195` | Writes a terminating zero at profile byte `0x1F`. |
| `0x0044519E` | Clears the car receiver at `0x00897918`. |
| `0x004451AA` | Clears the car receiver at `0x00897AC3`. |
| `0x00445201` | Selects the filename for car zero. |
| `0x0044520F` | Loads the first car through a `__thiscall` method. |
| `0x00445230` | Loads the second car. |
| `0x00445237` | Returns immediately after two successful loads. |
| `0x00445244` | Clears the first car after any first-sequence failure. |
| `0x00445250` | Clears the second car after that failure. |
| `0x00445255` | Calls the fallback car selector. |
| `0x004452BA` | Loads the first car after fallback selection. |
| `0x004452DB` | Loads the second car and ignores its result. |

The car load method at `0x004FE280` takes four stack arguments and returns with `ret 0x10`.
The filename getter at `0x00445590` takes two arguments.
Three earlier stack values remain for the subsequent car load, rather than additional filename getter arguments.
The declarations preserve this distinction.
The two profile car objects still need their original startup state.
Their field layout and the clear and load method bodies now have recovered source.

The same file recovers the getter at `0x00445140` (file offset `0x00045140`).
This getter returns the profile directory storage.
It also recovers the getter at `0x004FE250` (file offset `0x000FE250`).
The original second getter returns `cars` at address `0x00748A48`.
The data bytes at file offset `0x00348A48` are `63 61 72 73 00`.
The source uses an equivalent string at its relocated address.

The profile body still needs the game filesystem, filename getter, fallback selector, car parser, and profile car objects.
The selection body still needs the original resource destruction methods and initialized car count state.
The two new source files compile as 32-bit objects with their real unresolved symbols.
No runtime check or mock call substitutes for these dependencies.
The existing synthetic checks cover only the independent registry and series access functions.

## Car cleanup and resource methods

`src/core/car_cleanup.cpp` recovers the body at `0x0056C870` (file offset `0x0016C870`).
It clears the extra-cars byte, then reads the count through `car_count_address`.
It reads each car pointer from a packed five-byte entry.
For each nonzero car pointer, it calls the car clear method with mask `0x3F`, then the game allocator's free method.
It reads the count pointer and entry pointer again during the loop.
After the loop, it frees a nonzero entry array and clears the original capacity and counters.

The original code has no null check for the count pointer.
The source preserves this precondition.
The source does not assign a substitute counter when the pointer is zero.
The car clear call starts at `0x0056C89B`.
The car free call starts at `0x0056C8A1`.
The entry array free call starts at `0x0056C8C2`.

`ProfileCar` now preserves the packed `0x1AB`-byte layout.
The original allocation at `0x0056C390` requests this size.
The two profile car addresses differ by `0x1AB`, which supplies a second check for the size.

| Offset | Recovered field or region |
| --- | --- |
| `0x00` | 32-byte filename |
| `0x20` | Loaded resource mask |
| `0x24` | Category value |
| `0x28` | Availability byte |
| `0x29` | `0xA8` bytes that metadata reset clears |
| `0xD1` | Four-byte metadata value |
| `0xD5` | Four-byte car class |
| `0xD9` | Four-byte text region |
| `0xDD` | Four-byte value that metadata reset sets to `-1` |
| `0xE1` | `0x38` bytes that metadata reset clears |
| `0x119` | Four-byte value that metadata reset preserves |
| `0x11D` | 15 four-byte values that metadata reset sets to `1.0f` |
| `0x159` | 15 four-byte values that metadata reset clears |
| `0x195` | Four-byte value that metadata reset preserves |
| `0x199` | Allocation pointer |
| `0x19D` | Resource pointer |
| `0x1A1` | Resource pointer |
| `0x1A5` | Resource pointer |
| `0x1A9` | Byte that these methods preserve |
| `0x1AA` | Byte that these methods preserve |

`src/core/car_resources.cpp` recovers car clear at `0x004FE420` (file offset `0x000FE420`).
The method checks resource bits 1, 2, 4, 8, `0x10`, and `0x20` in that order.
It clears the category and availability byte for bit 1.
It resets metadata for bit 2.
It frees the allocation at offset `0x199` for bit 4.
It releases the three resource pointers for the final three bits.

The method clears each resource bit after its related operation.
It does not check the current loaded mask before the selected operation.
For the allocation pointer, it writes zero even if the pointer was already zero.
For each resource pointer, it writes zero only after a nonzero pointer release.
The source preserves these distinctions.

The same file recovers metadata reset at `0x004FEF00` (file offset `0x000FEF00`).
This routine receives its car address in `ECX` and has no stack argument.
It clears the regions in the layout table and writes the original fixed values.
It also copies the metadata values to `0x00B6E9C8`, `0x00B6F450`, and `0x00B6E9FC`.
The source represents these globals with separate relocated storage.
It leaves the fields at `0x119` and `0x195` unchanged.

The same file recovers car file loading at `0x004FE280` (file offset `0x000FE280`).
If the loaded mask already contains all requested low-six bits, it returns 1 immediately.
Otherwise, it rejects a filename of 32 bytes or more, then uses the original file-open method.
After a successful open, it passes the missing mask bits and both remaining arguments to parser `0x004FE330`.
After a nonzero parser result, it copies the filename unless the filename already points to the car's filename region.
It closes every successfully opened file and returns the parser result as 1 or 0.

The resource release bodies at `0x005D3E60` and `0x005D3E90` have source in `src/core/resource_release.cpp`.
Their file offsets are `0x001D3E60` and `0x001D3E90`.
Each routine decrements the four-byte reference count at object offset `0x04`.
The decrement wraps as a 32-bit operation before the signed comparison.
If the new count is less than 1, the routine calls the first table method with argument 1 and returns true.
Otherwise, it returns false.

The table call passes the resource address in `ECX`.
The source preserves this `__thiscall` convention.
It does not define a substitute destructor or free a resource with a platform allocator.

The allocator at `0x005CFCCC` and file methods at `0x005CFD0E` and `0x005CFD08` now have native runtime import bindings.
The file-open binding preserves the archive-aware `libfileOpenRead` method.
Parser `0x004FE330` remains unresolved.
The import link check does not execute the original runtime or prove runtime equivalence.

## Category setter state

`src/core/category_state.cpp` recovers setter `0x005995A0` (file offset `0x001995A0`).
Its receiver has a four-byte table pointer at offset zero and a four-byte category value at offset four.
The setter calls table entry `0x1C`, then checks the low byte of the result.
After a true result, it writes the category and returns 1.
Otherwise, it preserves the category and returns 0.

The original startup routine at `0x00599530` passes category zero to constructor `0x00599560`.
That constructor installs the table at `0x006F6D8C` and validates the input through `0x005996F0`.
Validator `0x005996F0` accepts categories zero through three and rejects all other signed integers.
The source recovers that validator body and initializes the receiver to the proved category-zero state.
The source now reconstructs the original nine-entry table with the recovered methods.

The original table has these entries:

| Byte offset | Function address |
| --- | --- |
| `0x00` | `0x00599630` |
| `0x04` | `0x00599610` |
| `0x08` | `0x005995E0` |
| `0x0C` | `0x005995D0` |
| `0x10` | `0x00599690` |
| `0x14` | `0x005996B0` |
| `0x18` | `0x005996D0` |
| `0x1C` | `0x005996F0` |
| `0x20` | `0x00599710` |

The table has file offset `0x002F6D8C`.
The source does not replace the other entries with empty functions.

## Series loader body and profile storage

`src/core/series_loader.cpp` recovers loader `0x0056BD60` (file offset `0x0016BD60`).
It clears all 16 series records, the selected index, car entry pointer, car capacity, and the original counters.
It then changes to the original home directory and series root.
If either directory change fails, it returns without a new count assignment.
If the first directory search fails, it also preserves the previous count.
The source preserves this behavior even though the records are already clear.

The loader uses the original pattern `*` at `0x0074ED90`.
It rejects names that start with a period or have 32 bytes or more.
For each remaining name, it changes through the home directory, `series`, and that directory.
It continues only if these calls succeed and `series.def` exists.
It initializes three original profiles, then calls the original profile loader.
It does not parse `series.def` itself.

The name profile has a `0x22`-byte base and a destination pointer at offset `0x22`.
Its default and current buffers start at offsets `0x26` and `0x46`.
Each buffer has 32 bytes.
The integer profiles have the same base and destination offset.
Their default and current values start at offsets `0x26` and `0x2A`.
The profile storage has explicit packed layout assertions.

The name profile remains within the shared state at original address `0x00C5C2F0`.
The class mask profile remains within the shared state at `0x00C5CABC`.
The category profile has separate storage at original address `0x00C5C2AC`.
The loader writes each destination and copies its existing value to the profile default and current fields.
It reuses the same series record after a rejected profile.
It does not clear that record again before the next profile.

After a successful profile load, the loader requires a category from zero through three.
It then checks mask bits from 31 through zero against the recovered car class registry.
After all checks succeed, it stores the category and directory in the record.
It copies a category name from the original four-entry string table.
It then advances the record slot and count.
After 16 accepted records, it stops the directory search.

The loader uninitializes all three profiles after each attempted profile load, including rejected profiles.
It calls the original search-close method after the loop, then writes the accepted count.
It preserves the original current-directory changes.
It does not restore an earlier directory or use platform directory iteration.

| Category | Original string | String address |
| --- | --- | --- |
| 0 | `cup` | `0x0074ED70` |
| 1 | `gns` | `0x0074ED74` |
| 2 | `cts` | `0x0074ED78` |
| 3 | `pta` | `0x0074ED7C` |

The string pointer table starts at `0x0074ED80` (file offset `0x0034ED80`).
The source preserves the writable pointer table and its writable string data.
The profile category key is `type` at `0x0074EDEC`.
The source preserves the profile identifier `0x6E` and the two final initialization arguments, both 2.

`src/core/series_profile_startup.cpp` recovers startup bodies `0x0056BC30`, `0x0056BC90`, and `0x0056BCF0`.
Their file offsets are `0x0016BC30`, `0x0016BC90`, and `0x0016BCF0`.
Each body installs the original profile table and clears only the original base fields.
The name table starts at `0x006EF59C`.
The integer table starts at `0x006EC710`.
The source now reconstructs both original thirteen-entry tables in `src/core/profile_tables.cpp`.

The original executable has `.data` raw bytes from `0x0071B000` through `0x00760FFF`.
Its `.data` virtual size is `0x00895000` bytes.
The Windows image loader initially clears the remaining virtual data, which contains these series, car, and category globals.
Original startup routines then replace profile and category table pointers.
The source does not invent an allocator, file parser, or profile manager to make these bodies runnable.

The new bodies compile as 32-bit objects.
The independent registry and series access assertion check still passes with the expanded state layout.
No runtime check or mock replaces the unresolved loader or cleanup dependencies.

## Game entry body

`src/core/game_main.cpp` recovers `0x0043E5A0` (file offset `0x0003E5A0`).
The exact instruction body now replaces the earlier C++ translation, without another recovered-function count.
Its primary Debug object matches all 984 bytes and 91 relocated targets.
The evidence includes every original address operand, private branch, and indexed filename-copy instruction.
Fifteen distinct strings retain 129 original bytes, alongside 24 configuration bytes and 77 loader-zero state bytes.
The checks are `.local/core/game-entry-exact/check-game.ps1` and `check-game-data.ps1`.

The recovered WinMain calls this source body.
The body first stores the argument pointer and count at `0x00894CE4` and `0x00894CE8`.
It then calls `secondsPastExpiration` at `0x005CFDAA`.
If the result is greater than zero, it returns `0xBEEFF00D` before any startup call.
The threshold at `0x006EA4B0` contains eight zero bytes, which represent `0.0`.

The original floating-point comparison also continues for an unordered result, such as a NaN.
The source comparison preserves this behavior.
It does not alter the expiry check or substitute a constant runtime result.

After the expiry check, the body starts stack usage records and the task system.
It repeats the original timestamp call until the low 32-bit result is nonzero.
It seeds random stream zero with that result, then starts the file library.
The original seed, task methods, and task callbacks remain calls to their real source symbols.
They are not empty callbacks or substitute task loops.

After a successful change to the home directory, the body loads `core.ini` and `app.ini`.
The profile identifiers are zero and 10.
It checks `-freezeanims` in every argument, including argument zero, only when the count is greater than 1.
It compares 13 bytes, including the terminating zero.
The mode method at `0x0056E2B0` can also set the freeze flag and request value `0x200` at `0x005007D0`.

The source represents the configuration block at `0x0072C310` with its original six four-byte initial values.
These values are `-1`, `-1`, 1, 640, 480, and 16.
The second value supplies the expected desktop depth.
The desktop depth query at `0x005D3390` reads `GetDeviceCaps` index 12 in the original body.
The source does not replace this query with a guessed display depth.

If the first configuration value is negative or the desktop depth differs, the body requests a configuration launch.
It creates the original command `config.exe "<basename>"` from argument zero.
It calls the recovered launch request with executable `config.exe` and mode zero.
The body preserves the original unchecked 260-byte command buffer.
The original callers require a basename that fits this buffer with the command prefix and quote.

Otherwise, the body checks `-nointro` only in argument 1, with a nine-byte comparison.
It collects the original product strings, then calls the window setup body with nine arguments.
It starts the original subsystems in their original order.
After a renderer bind succeeds, it calls task start with callbacks `0x0057E070`, `0x0055CEF0`, and `0x00546F80`.
The final task start arguments are `0x24` and false.

The task flag at `0x00F728FC` changes to 1 only under the original mode and renderer conditions.
The body does not clear that flag in the other branch.
It unbinds a successfully bound renderer after task start returns.
It then calls the original cleanup sequence according to the completed initialization levels.
It saves `app.ini` before `core.ini` after a successful change to the home directory.
It finally ends the file library, task system, and stack usage record at their original control-flow points.

| Instruction address | Evidence |
| --- | --- |
| `0x0043E5AA` | Stores the argument pointer. |
| `0x0043E5B7` | Stores the argument count. |
| `0x0043E5BD` | Calls the expiry method. |
| `0x0043E5C2` | Compares the result with the zero threshold. |
| `0x0043E5D1` | Returns the expiry value. |
| `0x0043E6AF` | Rejects a negative first configuration value. |
| `0x0043E6BC` | Compares the expected and actual desktop depths. |
| `0x0043E743` | Calls the window setup body. |
| `0x0043E7EA` | Binds the selected renderer. |
| `0x0043E839` | Starts the task callbacks. |
| `0x0043E841` | Unbinds the renderer after task start. |
| `0x0043E846` | Starts subsystem cleanup. |
| `0x0043E935` | Requests the configuration executable launch. |
| `0x0043E945` | Ends the file library. |
| `0x0043E94D` | Ends the task system. |
| `0x0043E95C` | Ends the stack usage record. |

The ordinary result is zero after the configuration launch request or the second subsystem initialization level.
It is 1 if those paths do not complete.
A renderer bind failure after the second initialization level still produces zero after cleanup.
The source preserves this result, rather than returning a new renderer error code.
The body compiles, but its remaining subsystem and task dependencies prevent a complete game link.

## Recovered category table methods

`src/core/category_points.cpp` now contains all nine table entries and their recovered source addresses.
The table in the category setter section supplies the address map.
Eight of these methods are new in this batch.
The category validator was already present.

Method `0x00599630` validates the category and position through the original table entries.
After two true results, it calls the position, bonus, and flag point methods in that order.
It adds their results with 32-bit wrap.
It returns zero after either false validation result.
The category range is zero through three.
The position range is zero through 49.

Method `0x00599690` reads the point table at `0x00750E58`.
This table contains four separate writable rows of 50 four-byte values.
Each original row starts at 175 and ends at 13.
The source includes every original value and preserves the four separate rows.
The file offset for this table is `0x00350E58`.

Method `0x005996B0` returns zero for a zero bonus argument.
Otherwise, it reads the category bonus table at `0x00751178`.
Method `0x005996D0` checks only the low byte of its flag argument.
After a nonzero low byte, it reads the table at `0x00751188`.
Both original tables contain four values of 5.
The category value table at `0x00751198` contains four values of 43.

Method `0x005995E0` returns the category value after a true category validation result, or `-1` after a false result.
Methods `0x00599610` and `0x005995D0` use the receiver's current category and return the called table method's result.
The original instructions preserve the returned `EAX` value in both methods.
The source preserves that result, although Ghidra initially reports a void return.

The instruction listing shows four stack arguments and `ret 0x10` for method `0x00599630`.
It shows three arguments and `ret 0x0C` for method `0x00599610`.
These signatures differ from the incomplete Ghidra prototypes.
The source uses the instruction evidence for both signatures.

The category assertion check uses the complete recovered table and methods.
It covers both validation limits, both current-category dispatch methods, flag byte behavior, and score overflow.
It also changes one real table value and restores it after the check.
This check executes only compiled source with synthetic state.
It does not execute an original game binary or a mock method.

## Recovered profile tables and methods

`src/core/profile_methods.cpp` adds twenty recovered bodies.
Two bodies set the original found-in-file and found-on-command-line bytes at offsets `0x1C` and `0x1D`.
Each profile type adds nine bodies for deletion, value updates, default handling, string representations, and initialization.
`src/core/profile_tables.cpp` preserves the original table order.

| Slot offset | Name profile address | Integer profile address |
| --- | --- | --- |
| `0x00` | `0x00446110` | `0x00411220` |
| `0x04` | `0x005CFCC6` | `0x005CFCC6` |
| `0x08` | `0x005CFCC0` | `0x005CFCC0` |
| `0x0C` | `0x004025C0` | `0x00402710` |
| `0x10` | `0x00402650` | `0x00402750` |
| `0x14` | `0x00402670` | `0x00402760` |
| `0x18` | `0x00402690` | `0x00402780` |
| `0x1C` | `0x004026A0` | `0x004027B0` |
| `0x20` | `0x004026B0` | `0x004027E0` |
| `0x24` | `0x00401170` | `0x00401170` |
| `0x28` | `0x00401180` | `0x00401180` |
| `0x2C` | `0x00402550` | `0x004026C0` |
| `0x30` | `0x004025A0` | `0x00402700` |

The name table has file offset `0x002EF59C`.
The integer table has file offset `0x002EC710`.
The imported base initializer and uninitializer occupy the original slots in both tables.
Their native runtime bindings preserve the original `__thiscall` receiver.
The imported base destructor at `0x005CFCD2` also has a native binding.

The name value setter first skips leading whitespace through the original locale-aware helper at `0x006C4CD1`.
It copies 32 bytes and writes a terminating zero at destination byte 31.
It then clears trailing whitespace with the same helper.
After a true parsed argument, it copies the destination into the parsed-value buffer.
The source preserves the original null checks and the absence of a later check before this parsed copy.

The name default methods copy or compare exactly 32 bytes.
Its string representation methods return the original destination, default, or parsed buffer pointer.
They ignore their supplied output buffer and capacity.
Its initializer calls the base initializer, stores the destination, and copies the default and parsed values.
Its deletion method calls the imported base destructor before the optional game allocator free.

The integer value setter calls the original scan helper at `0x006C4AC9` with format `%d`.
The format bytes at `0x0071E860` are `25 64 00`.
If the helper does not return 1, the method restores the default value.
After a true parsed argument, it stores the resulting destination value in the parsed field.
The integer string methods require a capacity of at least 20 bytes.
They use the original format helper at `0x006C4F81` with the same `%d` format.

The source retains the locale, scan, and format helpers as unresolved original function declarations.
It does not replace their behavior with a new parser or whitespace rule.
The profile table bodies compile with these real dependencies.
The native import link check proves symbol resolution for the imported methods, without original runtime execution.

`src/core/method_address.h` supplies a source-build helper for the three recovered tables.
It copies the compiler's method pointer representation to a table entry.
Its size assertion requires the one-word representation of these nonvirtual methods on the 32-bit target.
This helper has no claimed original function address.
Every table entry refers to its actual recovered body or original imported method.

## Task scheduler entry chain

The source now contains `taskBegin` at `0x005F8000`, `taskStart` at `0x005F8560`, and `taskEnd` at `0x005F84F0`.
The recovered game entry calls these bodies directly.
The source preserves the original operating system calls and task callback addresses.
It does not replace the scheduler with a new event loop.
The timer worker and several service dependencies remain unresolved.

| Source file | Recovered bodies |
| --- | --- |
| `src/core/task_scheduler.cpp` | Begin, start, end, and foreground thread entry. |
| `src/core/task_bootstrap.cpp` | Timer startup and timer shutdown. |
| `src/core/task_state.cpp` | Fifteen shared-state, callback, rate, and status methods. |
| `src/core/task_sync.cpp` | Three signal methods, two thread control methods, and thread cleanup. |

The original entry addresses and source methods are:

| Address | Source method |
| --- | --- |
| `0x005F8000` | `task_begin_005f8000` |
| `0x005F84F0` | `task_end_005f84f0` |
| `0x005F8560` | `task_start_005f8560` |
| `0x005F8800` | `foreground_thread_005f8800` |
| `0x005F8080` | `begin_task_timer_005f8080` |
| `0x005F8530` | `end_task_timer_005f8530` |
| `0x005F7FB0` | `task_cpu_rate_005f7fb0` |
| `0x005F9340` | `cpu_rate_value_005f9340` |
| `0x005F7B30` | `set_task_rate_adjust_005f7b30` |
| `0x005F84C0` | `set_task_timer_rate_005f84c0` |
| `0x005F8850` | `in_foreground_005f8850` |
| `0x005F8870` | `in_background_005f8870` |
| `0x005F8890` | `in_server_005f8890` |
| `0x005F88B0` | `in_interrupt_005f88b0` |
| `0x005F7C90` | `background_running_005f7c90` |
| `0x005F7CA0` | `server_running_005f7ca0` |
| `0x005F7A80` | `register_task_communication_005f7a80` |
| `0x005F7C10` | `register_interrupt_005f7c10` |
| `0x005F7C70` | `default_task_communication_005f7c70` |
| `0x005F79A0` | `request_foreground_action_005f79a0` |
| `0x005F7FC0` | `timer_callback_005f7fc0` |
| `0x005F8F30` | `initialize_task_signal_005f8f30` |
| `0x005F8F3E` | `acquire_task_signal_005f8f3e` |
| `0x005F8F51` | `release_task_signal_005f8f51` |
| `0x005F8F70` | `resume_task_thread_005f8f70` |
| `0x005F8F90` | `suspend_task_thread_005f8f90` |
| `0x005F9100` | `TaskThread::close_005f9100` |

Each file offset equals its entry address minus the executable image base `0x00400000`.
Ghidra and LLVM instruction listings supply the evidence.
The selected scheduler evidence remains in `.local/core/scheduler-evidence`.
The original executable hash remains the hash in the binary evidence section.

## Scheduler state and original data

`TaskScheduler` represents the memory span from `0x00F72154` through `0x00F7234F`.
`TaskSignals` represents the separate span from `0x007559B8` through `0x00755A17`.
The source keeps three callback pointers at `0x007559A8` in a separate array.
It reuses the networking module's rate globals at `0x007559B4` and `0x00755A18`.
It does not create a second copy of these shared values.

| Original address | Recovered state |
| --- | --- |
| `0x00F72158` | Saved foreground action request function |
| `0x00F7215C` | Foreground thread identifier |
| `0x00F72160` | Timer callback |
| `0x00F72164` | Foreground thread handle |
| `0x00F72168` | Timer thread handle |
| `0x00F7216C` | Timer thread identifier |
| `0x00F72198` | Server thread object |
| `0x00F72224` | Timer worker running byte |
| `0x00F72228` | Saved server status callback |
| `0x00F7222C` | Foreground worker running byte |
| `0x00F72230` | Duplicated main thread handle |
| `0x00F72264` | Saved background status callback |
| `0x00F72268` | Saved foreground status callback |
| `0x00F7226C` | Interrupt thread identifier |
| `0x00F72270` | Background thread object |
| `0x00F722FC` | Pending interrupt counter |
| `0x00F72300` | Timer enabled byte |
| `0x00F72304` | Shifted callback duration |
| `0x00F72308` | Begin counter |
| `0x00F7230C` | Tasks enabled byte |
| `0x00F72310` | Conversion factor for cycles to milliseconds |
| `0x00F72318` | Timer rate |
| `0x00F72344` | Scheduler active byte |
| `0x00F72758` | Calibrated CPU rate |

The source preserves four-byte packing and the original byte-sized flags.
Each background and server thread object has `0x8C` bytes.
Its four critical sections start at offsets `0x08`, `0x20`, `0x38`, and `0x60`.
Its lock counts start at offsets `0x50`, `0x54`, and `0x58`.
Its initialized, running, and closed bytes start at offsets `0x80`, `0x81`, and `0x82`.
Layout assertions check these sizes and offsets.

The original signal words at `0x007559CC`, `0x007559D0`, and `0x00755A00` initially contain `-1`.
The original rate adjustment at `0x007559B8` initially contains the float value 1.
The margin at `0x007559A0` initially contains the float value `0.1f`.
The communication table starts at `0x007559E8` with the real function pointer `0x005F7C70` and four zero pointers.
Function `0x005F7C70` returns zero in the original executable.
The source preserves this original default method rather than adding a mock callback.

## Task startup and cleanup behavior

Begin stores the current thread identifier and replaces four original runtime callbacks.
It saves the earlier callbacks in the original shared state.
It increases the begin counter, sets rate adjustment to 1, and clears the tasks enabled byte.
It then starts the timer bootstrap with callback `0x005F7FC0` and rate 36.
End clears the tasks enabled byte, requests timer shutdown, waits for the timer running byte, and restores the four saved callbacks.

Timer startup calls the original multimedia period setup and CPU calibration methods.
Unless the command line contains `-kh0` or `-KH0`, it requests a high process priority.
It locates the operating system's priority boost method and calls it with true.
It defaults a rate less than 1 to 100.
It creates the timer worker in the suspended state with entry address `0x005F8230`.
It sets thread priority 2 and selects the first processor bit in the current affinity mask.

The bootstrap retries the original resume method at most ten times.
After ten false results, it formats the original error, sends it to the debugger, and calls `PapyExitProcess` with 1 and true.
It preserves the absence of additional checks for thread creation and priority errors.
The source does not substitute an arbitrary CPU frequency or a new multimedia timer.
The calibration and timer worker remain real unresolved dependencies.

Task start stores its three callbacks and resets the original counters and signals.
It registers the original default communication functions and a zero interrupt callback.
It starts the original background and server setup path before the foreground thread.
It updates the timer rate only if the rate is nonzero or the final Boolean argument is false.
It creates the foreground thread suspended, sets its priority to `-1`, and raises the current thread's priority to 1.
It duplicates the current thread handle into the original shared state.

After the resume retry, the calling thread repeatedly suspends itself through the original suspend method.
While either background or server work remains active, it consumes pending interrupts and calls the stored timer callback.
It records the callback duration from two full 64-bit timestamp values, then shifts the difference by eight bits.
The timestamp binding now preserves both `EDX` and `EAX`.
The game entry still uses only the low 32 bits for its random seed.

| Instruction | Evidence |
| --- | --- |
| `0x005F863C` | Supplies the foreground worker entry address. |
| `0x005F8652` | Stores the foreground thread handle. |
| `0x005F868F` | Duplicates the current thread handle. |
| `0x005F86BA` | Resumes the foreground worker. |
| `0x005F8707` | Suspends the calling thread. |
| `0x005F8724` | Atomically decrements the pending counter. |
| `0x005F872B` | Checks the sign of that decrement result. |
| `0x005F8736` | Atomically restores one counter unit after a negative result. |
| `0x005F8753` | Calls the stored timer callback. |
| `0x005F8762` | Shifts the complete 64-bit elapsed value by eight bits. |
| `0x005F87AD` | Waits five milliseconds for foreground shutdown. |
| `0x005F87CC` | Closes the duplicated current thread handle. |
| `0x005F87D7` | Cleans the background thread object. |
| `0x005F87E1` | Cleans the server thread object. |

The counter instructions are `LOCK DEC` and a conditional `LOCK INC`.
Ghidra initially represents the increment as an assignment of an earlier counter value.
The source uses the two atomic operations from the instruction listing.
It does not overwrite a newer counter value with a saved value.

The foreground worker calls the first task callback without a new null check.
It clears the foreground begin word and services foreground requests while background or server work remains active.
It waits one millisecond between service calls.
After both running states clear, it clears the foreground running byte and restores the foreground identifier to the interrupt thread identifier.
Its `ret 0x04` instruction supplies the evidence for the Windows thread entry convention.

Thread cleanup runs only if the initialized byte is nonzero and the closed byte is zero.
It clears running and sets closed before it releases the three counted critical sections.
It then deletes the fourth, third, second, and first critical sections in that order.
It preserves the initialized byte.
It does not add a thread join or a handle close that the original method does not contain.

Rate adjustment clamps the margin once to `0.05f` through `0.5f`.
It then clamps the adjustment around 1 by that margin, with the original comparison order.
The timer conversion method uses 1000 divided by the signed calibrated CPU frequency.
It does not add a fallback when that frequency is zero.
The original startup order requires calibration before this method.

## Scheduler checks and remaining work

The isolated signal check passes for the initial `-1` value, successful acquisition, failed acquisition, release, and signed counter wrap.
The check also uses real Windows critical sections to check repeated lock release and cleanup flags.
It covers the uninitialized and already-closed branches.
The check executable imports only `KERNEL32.dll`.
It does not import or execute an original game library.

The 32-bit source compile and the existing combined checks also pass.
No scheduler thread or original task loop ran.
The native callback replacement and exit imports have a separate link-only check.
This check proves symbol resolution without original runtime execution.

The foreground request and communication services now have complete source bodies.
The timer callback calls the recovered service entry at `0x005F7710`.
The complete scheduler and game runtime remain unverified.

## Timer worker and CPU clock

`task_timer.cpp`, `task_clock.cpp`, and `task_clock_math.cpp` contain nine more original bodies.
`task_data.cpp` contains the existing shared globals and the existing default communication callback.
This file separation lets focused checks link the actual data without unresolved task services.
The separation adds no recovered body.
The math helpers and the check entry are new source support, not original entry points.

| Address | Source entry | Static evidence |
|---|---|---|
| `0x005F8230` | `timer_thread_005f8230` | Selected instruction listing, 627 bytes, ending with `ret 4`. |
| `0x005F84B0` | `cycles_to_sleep_005f84b0` | Signed 64-bit `FILD`, scale `FMUL`, then the original conversion entry. |
| `0x005F9350` | `sample_cpu_rate_005f9350` | Eleven measurements, priority calls, pairwise ranks, and first smallest-rank selection. |
| `0x005F94B0` | `sample_tick_cycles_005f94b0` | Tick-boundary loop and full `EDX:EAX` timestamp store. |
| `0x005F94E0` | `calibrate_cpu_005f94e0` | Device constructor, version branches, driver query, fallback, and destructor. |
| `0x005F9580` | `query_cpu_driver_005f9580` | Two IOCTL branches, buffer offsets `0x10` and `0x1C`, and 64-bit shift. |
| `0x005F9600` | `initialize_time_period_005f9600` | Exit registration, capability limits, and `timeBeginPeriod`. |
| `0x005F9660` | `end_time_period_005f9660` | Period check, `timeEndPeriod`, and period reset. |
| `0x006C5018` | `ftol_006c5018` | Literal x87 control-word and conversion instructions through `0x006C503E`. |

The local worker evidence is `.local/core/scheduler-evidence/005f8230.asm` and its companion C output.
The CPU and period evidence is `.local/main/exports/NR2003.exe/functions/{address}.c`.
LLVM disassembly supplies the teardown and conversion instruction evidence.
Driver path evidence is in the local `strings.tsv` entries at `0x00755DCC` and `0x00755DDC`.

The worker uses the existing scheduler and signal fields.
It preserves the eight-interval drift limit, half-interval minimum, and backlog correction after more than seven pending interrupts.
It preserves the watchdog threshold of 512 and the original suspend/resume sequence.
The watchdog byte at `0x00755A20` starts at 1 in the original data section.
The worker does not add a frequency fallback, a negative-delay clamp, or a different timer.

The x87 unit is the original floating-point processor unit.
The source keeps its extended-precision division and signed integer loads.
The original conversion changes the control word to truncate, converts the value, and restores the control word.
It returns the original integer result for invalid conversion instead of a new error result.

The sampler measures eleven intervals of at least 75 milliseconds.
It raises the current thread priority only if the original priority differs from 15.
After a successful priority change, it restores the saved priority.
It selects the first zero-rank sample, or the first sample with the smallest absolute pairwise rank.
It does not replace this rule with a sort or a new statistical rule.

Calibration uses the native four-byte `PDevice` implementation pointer through genuine `__thiscall` methods.
The native import bindings have a separate link-only check.
The query preserves the original partially initialized driver buffer and ignores the IOCTL result.
The source does not add failure handling that changes the original result.
The calibration and period flags at `0x00F72750`, `0x00F72760`, and `0x00F72768` start at zero.
The period value at `0x00F72764` also starts at zero.

Period initialization preserves repeated exit registration and the original capability limit order.
Period teardown checks the period value, not the initialized flag.
The exit-registration dependency at `0x006C4F40` remains a genuine unresolved declaration.
The source does not substitute modern `atexit` behavior for its original CRT array and lock handling.

The isolated clock check passes for positive and negative truncation, invalid conversion, distinct samples, equal samples, and tied samples.
The check also confirms that conversion preserves the x87 control word.
Its executable imports only `KERNEL32.dll` and runs only rebuilt source.
The strict 32-bit source compile also passes.
No scheduler worker, CPU calibration routine, device method, or original game library ran.
The complete task chain still needs its remaining genuine dependencies before runtime comparison.

## Task services and worker threads

`task_services.cpp` contains nine original bodies.
`task_thread.cpp` contains three original bodies.
`task_thread_start.cpp` contains one original body.
The shared `TaskThread` layout remains `0x8C` bytes.
Its four critical sections remain at offsets `0x08`, `0x20`, `0x38`, and `0x60`.

| Address | Source entry | Static evidence |
|---|---|---|
| `0x005F7710` | `timer_service_005f7710` | Signal acquisition, interrupt count, execution mode, service call, and signal release. |
| `0x005F7CF0` | `count_ignored_interrupt_005f7cf0` | Increments the word at `0x007559C8`. |
| `0x005F7E70` | `start_background_server_005f7e70` | Starts the server before the background worker and saves its thread identifier. |
| `0x005F7EA0` | `background_entry_005f7ea0` | Calls callback slot 1 and clears the background flag. |
| `0x005F7EC0` | `start_server_005f7ec0` | Starts the server worker and saves its thread identifier. |
| `0x005F7EF0` | `server_entry_005f7ef0` | Calls callback slot 2 and clears the server flag. |
| `0x005F7F10` | `advance_background_005f7f10` | Advances the background thread only if its running flag is nonzero. |
| `0x005F7F90` | `background_sleep_005f7f90` | Loads the background object in `ECX` and calls its sleep method. |
| `0x005F7FA0` | `server_sleep_005f7fa0` | Loads the server object in `ECX` and calls its sleep method. |
| `0x005F8FE0` | `TaskThread::initialize_005f8fe0` | Constructor-like setup, suspended worker creation, resume retries, and initialization wait. |
| `0x005F91B0` | `TaskThread::advance_005f91b0` | Increments work count and rotates counted lock ownership. |
| `0x005F9230` | `TaskThread::sleep_005f9230` | Decrements work count and preserves the first-use branch. |
| `0x005F92C0` | `task_thread_entry_005f92c0` | Worker callback, running reset, two lock releases, and `ret 4`. |

The selected local evidence is `.local/core/services-evidence/{address}.asm` and its companion C output.
The timer service evidence is in `.local/core/scheduler-evidence/005f7fc0.asm`.
Ghidra combines this service with the tail jump from the timer callback.
The instructions from `0x005F7710` through `0x005F7775` establish its separate body.
The ignored-count body also has local output at `.local/main/exports/NR2003.exe/functions/005f7cf0.c`.
The raw bytes at `0x00755A84` and `0x00755A88` supply the worker names `bg` and `sv`.

Initialization copies nine name bytes and writes a zero to name byte 8.
It does not reset the closed byte at object offset `0x82`.
It creates a suspended worker, sets its priority, and makes at most ten resume attempts.
After ten failed attempts, it formats the original error, sends it to the debugger, and calls the native exit function.
It then waits in five-millisecond steps until the initialized byte becomes nonzero.
The source does not add a timeout or a thread-creation failure branch.

The initialization method uses `__thiscall` and returns with `ret 12`.
The worker entry uses the Windows thread convention and returns with `ret 4`.
The advance and sleep methods take their object through `ECX` and have no stack arguments.
The lock rotation uses signed remainder with divisor 3.
The source preserves 32-bit counter wrap without signed C++ overflow.

The sleep method preserves the initial lock owner.
Before its first initialization, it does not release the current counted lock.
It sets initialized only after it releases the fourth lock and before it enters the next lock.
The worker exit releases the current lock and the lock two positions later.
It does not close the handle or delete critical sections at worker exit.

The timer service preserves both acquisition branches and always releases its signal.
On successful acquisition, it saves the execution mode, selects mode 3, and calls the genuine communication service.
It then restores the execution mode.
On failed acquisition, it increments the original ignored-interrupt count.
The shared field at `0x007559C8` now has the name `ignored_interrupt_count`.

The isolated rotation check uses real Windows critical sections.
It passes for first use, full rotation, signed work-count wrap, the stopped branch, and existing cleanup.
The check executable imports only `KERNEL32.dll`.
The new source also passes the strict 32-bit compile.
No worker startup, worker callback, timer service, or original game library ran.

The communication service at `0x005F7780` now uses the actual shared state and genuine network getters.
The original bounded copy at `0x006C4B00` also remains unresolved.
The source does not substitute another CRT implementation for this dependency.
The original exit registration at `0x006C4F40` remains unresolved.
The complete scheduler still needs its remaining genuine runtime dependencies before runtime comparison.

## Communication feedback and foreground service

This batch adds nine original bodies.
`task_feedback.cpp` contains the complete communication service, with the original x87 operations and float stores.
`task_feedback_reset.cpp` contains its reset method and actual feedback globals.
`task_foreground.cpp` contains four foreground service and signal methods.
`task_dispatch.cpp` contains three dispatch methods.
`task_rate_adjust.cpp` separates the existing clamp body without a behavior change or a new body count.

| Address | Source entry | Static evidence |
|---|---|---|
| `0x005F7780` | `service_tasks_005f7780` | Complete 360-byte body, callback order, network branches, and x87 feedback. |
| `0x005F78F0` | `advance_background_signal_005f78f0` | First-signal gate, successful count, deferred count, and release. |
| `0x005F7940` | `advance_server_signal_005f7940` | Server count increment and dispatch call. |
| `0x005F7A00` | `service_foreground_request_005f7a00` | Request loop, active flag, callback arguments, signal gate, and final service call. |
| `0x005F7AE0` | `reset_task_rate_adjust_005f7ae0` | Clears feedback history, initializes the rate accumulator, and selects adjustment one. |
| `0x005F7F30` | `suspend_background_advance_server_005f7f30` | Suspends the background handle, advances the server object, and resumes the background handle. |
| `0x005F8940` | `disable_background_005f8940` | Repeated first-signal acquisition, release after failure, and one-millisecond wait. |
| `0x005F8980` | `enable_background_005f8980` | Original five-byte jump to `0x005F8990`. |
| `0x005F8990` | `drain_background_005f8990` | Second-signal gate, first-signal release, deferred dispatch loop, and second-signal release. |

Selected instruction evidence is `.local/core/feedback-evidence/{address}.asm` and its companion C output.
The drain body has local output at `.local/main/exports/NR2003.exe/functions/005f8990.c`.
LLVM disassembly confirms its span from `0x005F8990` through `0x005F8A12`.
The foreground service has direct callers at `0x005F882A`, `0x0057E159`, and `0x0060F11E`.
The timer service calls the communication service at `0x005F774A`.

The communication service uses the actual five callback slots in the shared communication table.
It calls slot one first if communication is enabled.
Then it calls the interrupt function if interrupt service is enabled.
For communication service, it calls slot two, dispatches server work, calls slots three and four, and finally calls slot zero.
Slot zero supplies the signed feedback count and has no new null check.
The source preserves this order and its separate pointer reads.

The feedback globals at `0x00F7213C`, `0x00F72140`, and `0x00F72150` start at zero in the original data tail.
The constant at `0x006F4754` is float `60.0f`, with bits `0x42700000`.
The constants at `0x006EE5E4` and `0x006EF640` are floats `-0.01f` and `0.3f`.
Their bits are `0xBC23D70A` and `0x3E99999A`.
The foreground request mode at `0x00755A1C` also starts at zero.
The source does not infer another mode value or initial feedback history.

The network branch uses the existing `primary_context_005c2d50` and recovered `context_mode_005c2d20` methods.
A non-null primary context with mode other than one selects the feedback calculation.
This branch reads the actual task rate twice.
It rounds the first quotient to float but retains the second quotient on the x87 stack.
It preserves the accumulator stores and derivative calculation before the existing adjustment clamp.
It then dispatches background work once.

Without this network branch, the service selects adjustment one.
A positive callback result causes no background dispatch.
A zero result causes one dispatch, and a negative result causes two dispatches.
The source does not replace these branches with a different rate controller.
It preserves the original `DC C0` encoding for the doubled x87 task rate.

Foreground requests run only while a request exists and the mode differs from one.
The callback receives the stored first and second arguments in their original order.
After the callback, the service disables background dispatch, clears the request, advances background work, and enables dispatch.
It then calls the communication service with flags from the actual running and rate-override globals.
No fixture callback replaces this chain.

### Complete foreground dispatcher capture

The first fixed capture checks request `005F79A0` and service `005F7A00`, with 206 original bytes and 61 instructions.
The original exports name them `bgRequestFGAction` and `fgServiceBGRequest`.
The receipt is `.local/core/foreground-dispatch-capture-v1/llvm-01/result.json`.
Its SHA-256 is `f068be00a959f782a070f8385e7cbd7ae410334759d860d7b2462fd20f138031`.
Root checks 39 current input identities, ten outputs, every original instruction, and all six internal direct branches.

The queued request reads all three public words after `inBackground`, publishes them, then freshly reloads the global function slot.
Its initial wait decision uses that fresh slot, not the earlier function parameter used by current `task_state.cpp`.
The synchronous path loads its function target after both argument pushes.
Its returned EAX remains the actual callback result. The queued exits instead leave the zero slot sample in EAX.
Public void spelling does not erase those native register effects.

The service loads second, first, then function before the callback.
Its following stores and comparisons use actual provider-left EDI and ESI, not guaranteed zero and one.
The callback's EAX reaches the next provider before any replacement, without a memory-status interpretation.
The final service packet changes only AL and CL before pushing full EAX and ECX words.
Current Boolean expressions do not establish those upper-byte or packet-entry requirements.

The complete byte evidence strengthens the contract but does not qualify either current source body.
Provider behavior, actual saved words, aliases, faults, final linkage, and complete dispatcher composition remain unresolved.
No shared callback type, source implementation, normal build, runtime, inventory count, or complete component changes.

### First foreground-service source proposal rejected

The first private service hypothesis retains the existing void signature, TaskSignals owner, providers, and bool tail declaration.
Both fixed compiler commands pass without diagnostics, with 355 unchanged input records and fourteen outputs.
The compiler receipt is `.local/core/foreground-service-compile-v1/root-compile-01/result.json`.
Its SHA-256 is `805c4bb6a176a54fe1317ca773e4c6b80a315a2fac3724f6f8f14237e668a7ce`.

The raw observer retains 369 current input identities and both complete objects, with ten contiguous physical regions each.
Its SHA-256 is `221f0686b9397b84612dc8d379265fd2eb737540d958d7328a17be0a43d5d9b7`.
Debug contains 17,701 bytes. Release contains 1,572 bytes.
Both public code sections contain the same 141 bytes and 34 instructions, with fifteen genuine code relocations.
The observer selects the actual second native span at `005F7A00`, not the adjacent request function.

Both bodies fail the complete native gate.
They omit the native ESI/EDI saves and replace later actual-register operands with immediate constants.
The tail tests override before its running-word read and zero-extends both Boolean bytes before their full-word pushes.
Native instead retains upper EAX/ECX bits through partial-byte updates and uses different register and stack states.
The action-word read order, ordinary Boolean values, and final provider EAX can agree without repairing those physical failures.

No extra frame, new helper, changed callback type, source variant, compiler retry, canonical adoption, or function credit follows.

### Native foreground tail provider

The first capture checks all 360 original bytes and 104 instruction boundaries at `005F7780`.
Its receipt is `.local/core/foreground-tail-005f7780-capture-v1/llvm-01/result.json`.
Its SHA-256 is `62d552aa2c9eb637ce63446e3225a1e0c2a13facdfbf3f069ff4b5a2ac0069ef`.
Root and independent review check all 389 input identities, six outputs, exact partitions, graphs, and 22 controls.

Five guarded callbacks retain separate condition reads and target rereads. A sixth callback has no local null guard.
The later byte-home read changes only AL, while the local epilogue reads the full actual saved ECX word.
Other routes overwrite that saved home and both public homes, with 26 ordered x87 instructions and provider-left state.
Both external tails discard the saved-ECX slot instead of restoring ECX.
One negative route calls the shared target before its later tail jump to that same target.

The adjacent native contract has SHA-256 `5c0227e2f92c5c2ab1cfda9a8a224571b89524639924be5b8c6df9dbb5a77909`.
Its next substantive shared provider is `005F78F0`, reached by two tails and one direct call.
Complete local bytes do not prove transitive register deadness, callback behavior, x87 simplification, or complete provider cleanup.
No source variant, compiler retry, canonical implementation, inventory credit, or complete replacement follows.

### Native foreground signal provider

The first capture checks seventy original bytes and twenty instructions at `005F78F0..005F7935`.
Its receipt is `.local/core/foreground-signal-005f78f0-capture-v1/llvm-01/result.json`.
Its SHA-256 is `0988203148ddf09aa8548f94dac132abf3e186ce5a53f89aadb0f029a6717c0e`.
Root and independent review check all 413 input identities, six outputs, exact original/manual rows, and 26 controls.
The complete graph contains four direct calls, one internal JE, and two bare returns.

The nonzero route increments EAX and publishes its count before the background provider at `005F7F10`.
The zero route reads its count into ECX, pushes the signal argument, then increments and publishes ECX.
Its final provider therefore receives full EAX zero and the incremented ECX count.
Both routes finish with POP ECX and bare RET through actual current stack storage.
Those instructions preserve full provider EAX and arithmetic flags, without a Boolean conversion or assumed stack balance.

The native contract has SHA-256 `6619ed82598997af46027386aacf57a4f0d6da21c264441cbc98c1b5d11437ed`.
The downstream provider contracts remain separate from this local caller contract.
Complete incoming ownership, public signature, and source qualification remain open.

The existing normal Debug and Release objects do not meet this native contract.
The assessment is `.local/menus/foreground-signal-existing-object-review-v1/REVIEW.md`.
Its SHA-256 is `20307967e905b823627744f5328d1ec76f504bf5c37aae043cd864c4095c900e`.
Each has one byte-identical member at index 841 in its current 1,729-member archive, with the sole definition of the selected symbol.
Debug starts with an added frame and local writes instead of the native argument PUSH.
Its 231-byte code section also contains two other functions, so that size is not the selected function's extent.

The Release body contains 68 bytes and eleven genuine code relocations.
Its zero route uses EAX for the count and increments before PUSH, unlike native ECX and PUSH-before-INC.
That changes the final provider's register packet and the flags at a PUSH fault.
Ordinary count results and the count-read, PUSH, count-store memory order still agree.
Those matches do not repair the register and fault-state differences.
No source edit, compiler retry, normal build, inventory increase, or replacement qualification follows.

### Native task-signal acquire and release

The first fixed capture checks thirty original bytes at `005F8F3E..005F8F5B`.
Its receipt is `.local/core/task-sync-provider-capture-v2/llvm-01/result.json`.
Its SHA-256 is `a89b596ed7fb2c73dacf25983db242f09fa69c3658bd49cf11a3b2c653adbd82`.
Root and independent review check all 446 inputs, ten outputs, exact original bytes, and 42 controls.
Seventeen raw decoder rows form fifteen native instructions through two exact LOCK-prefix joins.
The raw rows remain separate evidence, without extra native instruction boundaries.

Acquire at `005F8F3E` uses LOCK INC and returns full EAX one for a zero increment result, otherwise zero.
Both outcomes leave ZF one and preserve incoming CF, while AF distinguishes the two routes.
Release at `005F8F51` uses LOCK DEC and retains the sampled address in full EAX.
Both bodies read actual saved and return words, including changes through an alias with the locked destination.
Their complete local contracts preserve memory order, flags, stack effects, and separate fault states.

Both current release bodies exactly match the native eleven bytes, without a selected code relocation.
Each binds uniquely to actual member 624 in its current 1,729-member archive.
The Debug body's five subsequent padding bytes remain outside its selected interval.
This evidence establishes local instruction equality and archive binding, not complete source-signature, metadata, export, or component acceptance.
The existing void declaration remains unchanged.

The current acquire bodies remain incompatible despite the same ordinary atomic count and Boolean result.
Release-configuration acquire changes ECX, locked-fault EAX, and final CF, ZF, and AF behavior.
No source variant or compiler retry follows.
The signal provider `005F7F10`, complete incoming references, and final interfaces still require separate source qualification.
No source adoption, inventory increase, complete component, or drop-in qualification follows.

### Native background-advance provider

The first fixed capture checks twenty original bytes and six instructions at `005F7F10..005F7F23`.
Its receipt is `.local/core/background-advance-005f7f10-capture-v1/llvm-01/result.json`.
Its SHA-256 is `fd3720517e344307eb44924d42f9919d2665c0af4a13f919c5b55a2a5be39869`.
Root and independent review check 472 unchanged inputs, six outputs, the complete original partition, and 27 controls.

The first CALL reaches `005F7C90` without a local frame, save, argument push, or stack adjustment.
The original PE export table binds that target to `?bgIsRunning@@YA_NXZ`, ordinal 237, without a forwarder.
The following TEST uses AL only and retains the provider's full EAX, including its upper bytes.
Zero AL reaches a bare RET through actual current stack storage.
Nonzero AL loads full ECX with `00F72270`, then tail-jumps to `005F91B0` without another return-word push.
The downstream source qualifications, imported-provider effects, storage ownership, and final bindings remain open.

The existing Release body retains the twenty-byte, six-instruction shape through three genuine COFF relocations.
The relocations retain both REL32 targets and the scheduler DIR32 addend `11C`, without a fabricated linked byte comparison.
Both current objects bind uniquely to actual member 619 in their respective 1,729-member archives.
Debug adds a frame, clears upper EAX bytes, replaces the tail with a CALL, and adds runtime-check operations.
No source edit, compiler retry, inventory increase, final-link qualification, or complete replacement follows.

### Native running query and thread advance

The first paired capture checks eleven bytes at `005F7C90` and 121 bytes at `005F91B0`.
Their complete local graphs contain four and 48 instructions, respectively.
The receipt is `.local/core/background-running-thread-advance-capture-v1/llvm-01/result.json`.
Its SHA-256 is `1ca3495f7fa073c930c6cce9c987f7b9875c76a3d46605ac8a4167d1cba9e524`.
Root and independent review check 498 unchanged inputs, ten outputs, exact original partitions, and 32 controls.

The genuine `bgIsRunning` export samples a DWORD, tests full EAX, then changes only AL through SETNZ.
Its upper EAX bytes retain the sampled value rather than a normalized Boolean.
Its bare return closes the checked caller's ordinary first-call stack balance.
The caller's later AL TEST replaces the query flags before the thread tail.

The thread body retains five indirect calls through the original EnterCriticalSection and LeaveCriticalSection import slots.
Those file bindings do not establish immutable runtime targets or imported-provider preservation.
Its signed division uses the wrapped old index plus one and can produce a negative remainder.
The late argument PUSH precedes the old-count decrement and store, followed by a fresh next-count read.
Those stores can overwrite the pending public home through an alias before the later CALL.
Both epilogues read actual provider-left stack storage, without a local stack repair or assumed saved-word identity.

The complete local contracts retain register, flag, memory, stack, alias, and fault obligations across both routes.
Imported-provider effects, complete storage ownership, source equivalence, metadata semantics, and final linking remain open.
No source edit, compiler retry, inventory increase, complete component, or drop-in qualification follows.

### Current running-query and thread objects

Both current configurations fail the complete native contracts above.
Release query has eleven bytes, like native, but its memory comparison leaves incoming upper EAX bytes unchanged.
Native instead retains the upper bytes of its sampled DWORD.
The ordinary low-byte Boolean and defined comparison flags agree. That agreement does not repair the full-register result.

Release thread changes the first imported provider's stack and register packet.
It also caches the LeaveCriticalSection target and adds indexed reads from synthetic pointer arrays on the stack.
Native samples the import slot separately and computes its addresses directly.
Debug introduces further frame, local-memory, and instrumentation effects.

The review is `.local/core/background-running-thread-advance-capture-v1/CURRENT-OBJECT-REVIEW.md`.
Its SHA-256 is `2b7e06247ae5ea005acf4499ef788772209938d9617b700b09cfa0080265c3f7`.
All fifteen relevant normal file records match, including four complete objects and their unique actual archive payloads.
Those bindings prove provenance, not native equivalence. No source repair, compiler run, or inventory credit follows.

The private query design review finds no standard-C++ guarantee for upper EAX and physical CPU flags under the current Boolean interface.
This finding does not prove that every expression fails with the installed compiler.
A normalized DWORD interface, volatile local, or cosmetic Boolean rewrite does not establish the native packet automatically.
The note is `.local/core/background-running-query-source-design-v1/SOURCE-DESIGN.md`.
Its SHA-256 is `09e86582179fea62404e82cdb75b138eda6ffaacc92f6bad0176020b4c02dc9d`.
No speculative source variant or compiler sweep follows.

### First foreground-request source proposal rejected

The first private proposal retains the existing void signature, owner, and providers while it expresses ordered volatile public-home reads.
It also expresses the native fresh pending-slot guard without a new callback type or owner.
Both fixed compiler commands pass, but each emitted body contains 83 bytes instead of native eighty bytes.
Both bodies contain 24 instructions. An initial root count of 25 receives a separate correction without a phase retry.

Both queued guards use a direct memory comparison instead of the native EAX load and TEST.
The branch decisions and commonly defined comparison flags agree. Native AF remains undefined.
However, the code does not load the pending word into EAX before the sleep provider or queued return.
Its physical EAX therefore does not satisfy the native register contract.

The synchronous target read moves before both argument pushes and enters EDX before CALL EDX.
Native instead reads the target through the stack at the later CALL boundary and retains provider-left EDX.
These changes affect register state and first-fault order.
Ordinary callback EAX and the following ADD ESP,8 remain intact. Neither body adds a frame, saved word, or helper.

The complete-object receipt is `.local/core/foreground-request-compile-v1/inspection-01.json`.
Its SHA-256 is `e8f5380e55bc5471b634d087ed5fed675e4596453fff455a615a0ba6aef91d02`.
Root and independent review check 396 current observer records, both complete objects, all seven code relocations, and every emitted instruction.
The conservative header scan retains fourteen unresolved conditional literals and no active-preprocessor completeness claim.
No source variant, compiler retry, canonical correction, normal build, function credit, or complete component follows.

The background-enable thunk enters the actual drain method.
The drain method acquires the second signal before it releases the first signal.
It dispatches every positive deferred count and preserves 32-bit counter wrap.
The server dispatch method suspends the background handle but advances the server object.
This distinction comes from the `ECX` load at `0x005F7F48`.
The source does not change the target to the background object.

The isolated reset check uses the real task-rate getter, shared state, and existing adjustment clamp.
It covers the normal rate, override rate, negative rate, zero rate, history reset, and first-use margin clamp.
It restores every changed global afterward.
The check executable imports only `KERNEL32.dll`.
The strict 32-bit source compile passes.
Static comparison matches all 104 ordered feedback instructions after relocation and branch-address normalization.
The communication service, request callbacks, suspend/resume sequence, and scheduler loops did not run.

The next section records the bounded copy and exit registration recovery.
Native imports retain their separate link-only checks.
The complete scheduler and game runtime still have no runtime equivalence check.

## Bounded copy and exit registration

This batch adds six complete bodies. The dedicated core total is 121 bodies.
The ten application bodies increase the combined core total to 131 bodies.

| Address | Source body |
| --- | --- |
| `0x006C4B00` | Original bounded string copy. |
| `0x006C4EC2` | Append an original exit function and grow its array. |
| `0x006C4F40` | Return the original exit-registration result. |
| `0x006C4F52` | Initialize the original exit array. |
| `0x006C7BA4` | Acquire the original exit-array lock. |
| `0x006C7BAD` | Release the original exit-array lock. |

The selected evidence is `.local/core/crt-startup`.
Each body has instruction and decompiler output.
The source does not call the host CRT copy, allocator, or exit registry.
CRT means C runtime library. The remaining CRT declarations refer to original game addresses.

`bounded_copy.cpp` preserves the original x86 register saves, stack arguments, byte reads, and aligned DWORD reads.
DWORD means a four-byte value.
The copy retains both source-word reads and the original zero-byte detection.
It copies at most the requested count and fills the remaining destination bytes with zero after a terminator.
Without a terminator in that count, it does not append one.
For a zero count, it returns the destination without a source read.
The MSVC object matches all 254 original function bytes exactly in a read-only LLVM comparison.

The pure check covers all four source alignments and all four destination alignments.
Each alignment pair covers counts and terminator positions from zero through 64.
The fixture uses nonzero high-bit bytes to exercise the original word detector.
It checks the return pointer, destination bytes, zero padding, and unchanged surrounding bytes.
It also checks a zero-count null source and an in-place copy.
The copy check does not call the original executable or any original DLL.

`exit_registration.cpp` retains the original heap-size calls and 16-byte growth step.
It preserves the array position after reallocation and releases the original lock on allocation failure.
The registration wrapper returns zero for success and minus one for failure.
The initializer requests `0x80` bytes and calls the original message-exit function after allocation failure.
Both lock wrappers use the original lock index 13.
The array pointers at `0x00FAFCAC` and `0x00FAFCB0` occupy virtual-only zero data in the original image.
The source defines these original pointers once. It does not create a replacement array or callback list.

The original heap functions at `0x006C683A`, `0x006CC08F`, and `0x006CC3BE` remain unresolved dependencies.
The message-exit function at `0x006C6708` and lock functions at `0x006D0236` and `0x006D0297` also remain unresolved.
The exit functions compile, but their heap, lock, registration, and exit paths did not run.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.
All three new source files pass the MSVC Win32 compilation check.

## Original string comparison and search

This batch adds three complete bodies. The dedicated core total is 124 bodies.
The ten application bodies increase the combined core total to 134 bodies.

| Address | Source body |
| --- | --- |
| `0x006C6530` | Original case-insensitive string comparison. |
| `0x006C5910` | Original substring search. |
| `0x006C6190` | Original character search, including its internal tail entry. |

The selected evidence is `.local/core/crt-strings`.
Read-only LLVM disassembly confirms the original entry points and tail branch.
The source does not replace these functions with host CRT calls.

The comparison retains both its ASCII branch and its complete locale branch.
ASCII means the original byte values for basic English characters.
The ASCII branch folds only uppercase letters from `A` through `Z`.
It compares the remaining bytes as unsigned values and returns minus one, zero, or one.
The locale branch preserves the original register widths, two lowercase calls, and result calculation.
It increments the original reader count before the writer check.
With an active writer, it decrements that count and acquires original CRT lock 19.
It releases the same lock or decrements the reader count after comparison.
The locale identifier and both counters occupy virtual-only zero data at their original addresses.

The substring search preserves its empty-pattern return and overlapping candidate scan.
Its one-character branch retains the character argument in `EAX` and enters the character search after its six-byte argument load.
This internal entry at `0x006C6196` is part of the recovered character search, not an additional counted body.
The character search retains its unaligned byte reads, aligned DWORD reads, zero-byte detection, and unsigned character argument.
The source includes the unaligned-match return block at `0x006C6180`.

The pure search check covers all four input alignments, overlapping patterns, empty patterns, case sensitivity, and high-bit bytes.
It checks all 256 character values and the original eight-bit argument truncation.
It also enters the substring function's actual one-character tail path.
The comparison and its locale branch remain unexecuted.
Its lowercase dependency at `0x006C62C3` and original CRT lock dependencies remain explicit declarations.
All three new source files pass their MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The original heap graph remains unresolved. No allocator body or approximate heap model is counted in this batch.
That graph includes original exception handlers, two small-block heap models, allocation retries, and native heap calls.
The source does not replace that graph with the host allocator.
No original executable or original DLL ran for this batch.

## Original CRT lock table and lifecycle

This batch adds four complete bodies. The dedicated core total is 132 bodies.
The ten application bodies increase the combined core total to 142 bodies.
CRT means the original C runtime library.

| Address | Source body |
| --- | --- |
| `0x006D01A1` | Initialize the four static critical sections. |
| `0x006D01CA` | Delete dynamic locks, then delete the four static locks. |
| `0x006D0236` | Acquire a lock, with original lazy allocation and publication. |
| `0x006D0297` | Release a lock. |

The selected evidence is `.local/network/text/006d0236.asm` and `.local/network/text/006d0297.asm`.
Read-only LLVM disassembly confirms all four complete bodies from `0x006D01A1` through `0x006D02AB`.
The cleanup body was absent from the initial function export.
Its instruction span is 108 bytes.

The table at `0x0075D7B0` contains 48 pointers, not the larger records inferred by the decompiler.
Only indices 1, 9, 13, and 17 start nonzero.
They refer to four adjacent 24-byte critical sections at `0x00F9F340`.
The remaining table pointers and all four critical sections start zero.
The source retains the original initialization and deletion orders.
Cleanup does not clear freed table entries, as the original instructions require.

Lazy creation retains the original 24-byte allocation, fatal allocation failure, recursive lock 17, and competing-allocation release.
The source calls the genuine allocator at `0x006C683A`, release function at `0x006C6751`, and message-exit function at `0x006C6708`.
Both heap modes now have their actual allocation and release providers.
The error-writer and finalizer dependencies still prevent complete lazy creation from linking.
No host allocator replaces them.
Existing locale and exit-registration callers now resolve to the recovered lock functions.

The focused check validates all 48 initial pointers and the zero critical-section storage.
It calls the actual initialization and unlock bodies with Windows critical sections.
It checks recursive acquisition and restores the shared storage after cleanup.
Lazy allocation, fatal exit, and the original cleanup body remain unexecuted.
The integrated MSVC Win32 build and both focused checks pass.
The checks contain no original game DLL imports.

## Original fatal-error wrappers

This batch adds three complete bodies. The dedicated core total is 135 bodies.
The ten application bodies increase the combined core total to 145 bodies.

| Address | Source body |
| --- | --- |
| `0x006C6708` | Report a fatal runtime error and call the original exit pointer with code 255. |
| `0x006D102A` | Write the error banner, call the optional banner callback, then write the final banner message. |
| `0x006C7AD0` | Call the original exit finalizer with arguments one and zero. |

The evidence is the corresponding files in `.local/main/exports/NR2003.exe/functions` and read-only LLVM disassembly.
The complete original instruction spans contain 37, 57, and 17 bytes respectively.
The recovered control flow preserves every condition, call order, argument, and return path.
The code does not replace the finalizer with host `exit` or Windows process termination.

The original pointer at `0x0075CC20` refers to `0x006C7AD0`.
The application type at `0x0075CC24` starts at two.
The error mode at `0x00F9F1F8` and banner callback at `0x00F9F4CC` occupy zero-initialized virtual data.
These globals have one source owner in `crt_error.cpp`.
The existing lock, exit-registration, and pure-virtual failure callers use the recovered fatal-error wrapper.

The original error writer at `0x006D1063` and exit finalizer at `0x006C7AFF` remain explicit unresolved dependencies.
The MSVC Win32 compilation check passes.
The fatal-error and process-exit paths did not run. No replacement callback or exit fixture was added.

## Original locale lowercase paths

This batch adds four complete bodies. The dedicated core total is 128 bodies.
The ten application bodies increase the combined core total to 138 bodies.

| Address | Source body |
| --- | --- |
| `0x006C6254` | Original lowercase wrapper with locale synchronization. |
| `0x006C62C3` | Original locale-aware lowercase function. |
| `0x006CBB7B` | Original character classification function. |
| `0x006D04E8` | Original mapping-input length function. |

The selected instruction and decompiler evidence is `.local/core/locale`.
The original character table extraction is `.local/core/locale/ctype-evidence.json`.
The source does not call host `tolower` or replace the original mapping helpers with direct Windows calls.

The lowercase wrapper preserves the ASCII path and the complete synchronized locale path.
Its writer check uses nonzero, unlike the positive writer check in the original string comparison.
It increments and decrements the actual reader count and uses original CRT lock 19.
The locale function retains the original uppercase classification, multibyte lead-byte check, encoded input, and output assembly.
After a mapping failure, it returns the original input value.

The classification function retains the EOF entry and the full multibyte query path.
EOF means the original end-of-file value minus one.
Its x86 body retains the unsigned range check and the query result in the argument's high WORD.
The result retains the original caller mask and zero result after a native query failure.
The mapping-input length function retains its extra terminator read at the count boundary.
It does not substitute a host bounded-length function.

`locale_data.cpp` contains the exact 257-word default table from `0x0075D258`.
The original pointer at `0x0075D250` refers to the first character entry at `0x0075D25A`, after the EOF entry.
The pointer now refers to that same entry in the recovered table.
The original multibyte width at `0x0075D45C` starts at one.
The canonical locale identifier and reader and writer counts now have one data owner in this file.
Their startup values remain zero, as the original virtual-only data requires.
These data changes add no function count.

The pure check covers the initial data, representative character flags, high-bit entries, and the complete length function.
The lowercase, synchronization, classification query, and native mapping paths remain unexecuted.
All five new source files and the existing comparison file pass MSVC Win32 compilation checks.
The parent agent reports that the integrated build and both focused assertion checks pass.
The check executables have no imports from the original DLLs.

The mapping helper at `0x006D02C4` remains a real unresolved dependency with native conversion and exception-handler paths.
The character query helper at `0x006D67BF` also remains unresolved.
The source retains explicit declarations for these helpers and the original CRT locks.
No original executable or original DLL ran for this batch.

## Original exit finalization

This batch adds five complete bodies. The dedicated core total is 140 bodies.
The ten application bodies increase the combined core total to 150 bodies.

| Address | Source body |
| --- | --- |
| `0x006C7ABF` | Normal process-exit wrapper. |
| `0x006C7AE1` | Full cleanup wrapper that returns. |
| `0x006C7AF0` | Quick cleanup wrapper that returns. |
| `0x006C7AFF` | Original locked exit finalizer. |
| `0x006C7BB6` | Forward callback-table walker with null-entry handling. |

Read-only LLVM disassembly provides the complete instruction evidence.
The initial export includes the finalizer, walker, and normal-exit wrapper in `.local/main/exports/NR2003.exe/functions`.
The two returning cleanup wrappers occupy the complete adjacent spans before `0x006C7AFF`.

The finalizer retains the original CRT lock and reentrant process-termination check.
It writes the actual one-byte return flag and both four-byte exit flags.
Normal cleanup calls the registered exit functions in reverse order.
The loop reloads its lower bound after each callback, as the original instructions require.
It then walks the fixed pretermination table.
Quick cleanup skips those two steps but still walks the fixed termination table.
The return argument selects the original unlock-and-return path or Windows process-exit path.
The source preserves the complete machine body, including the returns after native termination calls.

The 165-byte finalizer matches every original instruction byte except 18 checked relocations.
Those checks cover original call targets, shared globals, table endpoints, and native import slots.
The pretermination table contains the exact four pointers at `0x0071E7D0`.
The termination table contains the exact three pointers at `0x0071E7E0`.
Both walks exclude their final zero marker.
The three exit flags occupy original zero-initialized virtual data.

The focused walker check uses synthetic callback input, not replacement original termination tables.
It checks ordered calls, null entries, the exclusive endpoint, and empty or reversed ranges.
The walker at `006C7BB6..006C7BCF` captures its start once and reloads its end argument on every comparison.
The readable source now retains that reload in both normal Debug and Release objects without changing its interface.
Static disassembly confirms the reload. Extra frames, Debug runtime checks, private-stack aliases, flags, and callback composition remain unqualified.
The integrated MSVC Win32 build and both focused checks pass without original game DLL imports.
The finalizer, original callbacks, and process-exit paths remain unexecuted.

The cleanup callbacks at `0x006C7C78`, `0x006DAD79`, and `0x006D3B67` now have complete source bodies.
Their remaining stream dependencies and the original error writer remain unresolved.
The source does not replace these callbacks with host cleanup functions.

## Original termination callbacks

This batch adds three complete bodies. The dedicated core total is 143 bodies.
The ten application bodies increase the combined core total to 153 bodies.

| Address | Source body |
| --- | --- |
| `0x006C7C78` | Flush streams and close them when the original exit flag permits return. |
| `0x006DAD79` | Close the original two exit handles except the minus-one and minus-two sentinel values. |
| `0x006D3B67` | Restore the previous Windows exception filter. |

Read-only LLVM disassembly supplies complete instruction spans of 20, 45, and 13 bytes respectively.
The native import table identifies `CloseHandle` at `0x006E9288` and `SetUnhandledExceptionFilter` at `0x006E9090`.
The earlier descriptive callback names now identify these actual native operations.
The fixed termination tables refer directly to the recovered bodies, not replacement callbacks.

The handle function reads and closes `0x00760B28` before `0x00760B24`.
It retains both exact sentinel checks and does not skip a null handle.
It does not clear either stored handle after the native close call.
Both fields start at minus two in the original file bytes.
The previous exception-filter pointer at `0x00F9F4E4` starts at zero in virtual-only data.
Its later installer remains unrecovered.

The focused handle check covers all sentinel combinations and two actual Windows event handles.
It checks that the actual cleanup closes both event handles but retains their stored values.
It also checks the original null-handle failure and restores shared state afterward.
The exception-filter restoration and stream cleanup paths remain unexecuted.
The original flush function at `0x006D2FA6` and close function at `0x006D2E6C` remain explicit unresolved dependencies.
No host stream implementation replaces them.

## Original stream flush and close chain

This batch adds seven complete bodies.
The dedicated core total is 150 bodies before parallel additions.
The ten application bodies increase this core total to 160 bodies.
The earlier unresolved flush-all and close-all declarations now have their actual source bodies.

| Address range | Source body | Behavior |
| --- | --- | --- |
| `0x006D2FA6` through `0x006D2FAE` | `crt_flush_all_006d2fa6` | Calls the original flush engine with mode one. |
| `0x006D2FAF` through `0x006D3052` | `crt_flush_streams_006d2faf` | Visits the actual table under the original global and stream locks. |
| `0x006D2E6C` through `0x006D2EEC` | `crt_close_all_006d2e6c` | Closes streams from index three and frees extended stream objects. |
| `0x006C7CBB` through `0x006C7CDD` | `crt_lock_stream_index_006c7cbb` | Selects the original shared lock or the object's critical section. |
| `0x006C7D0D` through `0x006C7D2F` | `crt_unlock_stream_index_006c7d0d` | Releases the corresponding original lock. |
| `0x006D2F1C` through `0x006D2F49` | `crt_flush_stream_006d2f1c` | Flushes the buffer and conditionally commits its descriptor. |
| `0x006D2F4A` through `0x006D2FA5` | `crt_flush_buffer_006d2f4a` | Calls the actual descriptor writer and preserves all flag and buffer updates. |

The implementation files use the `crt_stream_` prefix in `src/core`.
The shared header is `crt_stream_state.h`.
Complete selected disassembly and decompiler output are in `.local/core/stream-cleanup`.
The spans contain 9, 164, 129, 35, 35, 46, and 92 bytes respectively.
All seven functions use their original C calling convention.
The two per-stream flush functions preserve their complete original assembly bodies.

The table pointer at `0x00FAEC94` and signed count at `0x00FAFCA0` have one shared source owner.
Both fields start at zero in the original image's virtual-only data tail.
The data section starts at relative address `0x0031B000`.
Its file size is `0x00046000`, and its virtual size is `0x00895000`.
The two field offsets within that section are `0x00893C94` and `0x00894CA0`.
These offsets lie outside the file-backed bytes.

The source defines the actual null table pointer and zero count.
It does not allocate a table, invent stream entries, or initialize a replacement stream collection.
The original table allocator and initialization path remain unrecovered.
The callers still require that original initialization before they use real streams.
The pointer and count retain volatile reads to preserve table and bound reloads across external calls.

The recovered stream extent is `0x20` bytes before an extended object's critical section.
The source records the current pointer, remaining count, buffer pointer, flags, and descriptor at their proven offsets.
The flags occupy offset `0x0C`, and the descriptor occupies offset `0x10`.
The source preserves the remaining twelve bytes without inferred field names.
This layout is not a host `FILE` object.
Compile-time assertions protect its size and proven field offsets.

The flush engine holds the original global lock with index two.
It skips null entries and entries whose first flag byte has no `0x83` bits.
After it locks a stream, it reloads the table entry and reads the complete flag word.
Mode one counts every flush whose return value differs from minus one.
Mode zero flushes only entries with flag bit two and returns minus one if any such flush fails.
Other modes retain the lock traversal but do not flush streams.
The engine reloads each entry again before it releases the stream lock.

For a signed stream index less than twenty, the lock helpers use the canonical original lock functions with index plus twenty-eight.
For other indices, they use the object's actual critical section at offset `0x20`.
The native imports identify `EnterCriticalSection` at `0x006E9254` and `LeaveCriticalSection` at `0x006E9250`.
The source adds no null checks or alternate lock objects.

The close-all function starts at index three and uses the same global lock.
It calls the actual stream-close dependency for each active entry and counts nonfailure returns.
For every nonnull entry at index twenty or greater, it deletes the critical section and calls the original allocator's free function.
It does this even when the entry is inactive or its close call fails.
It reloads the original table entry before each operation and clears that entry after the free call.
It does not clear the table pointer, change the count, or free the table itself.
The native import identifies `DeleteCriticalSection` at `0x006E92F0`.

The buffer flush keeps the original pointer subtraction and signed positive-length test.
It writes only when the original mode and buffer flags permit the write.
A short write sets flag bit `0x20` and returns minus one.
After a successful write, the original update mode can clear the output flag.
Every branch resets the remaining count and restores the current pointer to the buffer pointer.
The single-stream wrapper returns minus one for a buffer failure.
Otherwise, flag bit `0x4000` requests the actual descriptor commit call.
The wrapper converts any nonzero commit result to minus one through the original `NEG` and `SBB` instructions.

The descriptor writer at `0x006D3DAC`, descriptor commit at `0x006D7641`, and stream close at `0x006C8C99` remain genuine unresolved declarations.
The canonical free function at `0x006C6751` now has its source body and both actual small-block release providers.
No host `fflush`, `fclose`, descriptor writer, or allocator replaces these dependencies.
The earlier termination callback connects directly to the recovered flush-all and close-all source bodies.
The complete cleanup path cannot link and run until its real dependencies are available.

Strict Win32 Clang compilation and the integrated MSVC Win32 build pass.
Both focused checks pass without original game DLL imports.
The isolated data check asserts the actual initial null table pointer and zero count.
Its executable imports only `KERNEL32.dll`.
It does not supply fake stream storage or call a cleanup path.

Static comparison matches every instruction offset, length, mnemonic, and normalized operand in both literal flush bodies.
Normalization changes only direct call targets and internal branch base addresses.
The comparison covers the original 46-byte and 92-byte instruction spans.
An unoptimized compiler can append unreachable return-result storage after the literal return.
This storage lies outside the original instruction span and has no reachable branch target.
The data and comparison notes are in `.local/core/stream-cleanup/data-evidence.txt`.
No original executable, DLL, stream cleanup callback, flush path, or close path ran.

## Original heap dispatch and memory fill

This batch adds seven complete bodies. The dedicated core total is 157 bodies.
The ten application bodies increase the combined core total to 167 bodies.

| Address | Source body |
| --- | --- |
| `0x006C6751` | Release an allocation through the original small-block providers or native Windows heap. |
| `0x006C683A` | Read the original handler mode and call the allocation retry wrapper. |
| `0x006C684C` | Retain the original size limit, allocation attempt, and handler-controlled retry. |
| `0x006C6878` | Dispatch allocation through both small-block modes and the native Windows heap. |
| `0x006D2A77` | Call the original new-handler pointer and normalize its nonzero result to one. |
| `0x006D2A92` | Original zero allocation, including wrapped multiplication, rounding, and retry. |
| `0x006D5D40` | Original aligned memory-fill body. |

The full decompiler evidence is in `.local/main/exports/NR2003.exe/functions`.
Read-only LLVM disassembly supplies the actual return values, branch targets, and exception-scope records.
The allocation engine returns a pointer, despite its incorrect void signature in the initial export.
The original scope tables at `0x006FFA88`, `0x006FFAA0`, and `0x00700310` prove the protected small-block regions.
The source retains those regions with native structured exception handling and unconditional lock-nine release during unwinding.
Compiler-generated cleanup entries are not additional recovered bodies.
These dispatch bodies have source correspondence, not byte-identical compilation claims.

Both allocation modes retain the actual small-block providers and their original argument widths.
Mode three uses the unrounded request for its provider.
Mode two uses the rounded size divided by sixteen.
The native fallback retains `HeapAlloc`, its original heap handle, and the correct zero-memory flag.
Release retains both ownership queries and falls back to `HeapFree` only when no small-block owner exists.
The source does not call host `malloc`, `calloc`, or `free`.

The zero allocator retains the original unsigned 32-bit product without an overflow check.
It clears only the raw request after a mode-three allocation and the rounded request after a mode-two allocation.
It rereads the handler mode after failure and passes the original rounded request to the handler.
The ordinary allocation wrapper instead retains its handler argument across retries.
All size limits and zero-size rounding remain unchanged.

The heap handle, heap mode, mode-three threshold, handler mode, and handler pointer start at zero in virtual-only data.
The original mode-two threshold at `0x0075FB3C` starts at `0x1E0`.
These fields have one source owner in `crt_heap_data.cpp`.
The later batches recover both small-block provider chains. Heap startup remains unresolved.
No replacement heap, allocation model, or provider supplies them.

The focused check covers initial metadata and the actual handler wrapper with synthetic handler input.
It checks zero, positive, and negative callback results and the complete unsigned size argument.
The memory-fill fixture covers all byte values, four alignments, lengths through 64, empty input, return pointers, and adjacent guards.
The fill object matches all 88 original instruction bytes without relocation masks.
The integrated MSVC Win32 build and both focused checks pass without original game DLL imports.
Allocation, release, and exception-unwind paths remain unexecuted through their genuine unresolved dependencies.

## Mode-three heap regions and signed division

This batch adds five complete bodies. The dedicated core total is 162 bodies.
The ten application bodies increase the combined core total to 172 bodies.

| Address | Source body |
| --- | --- |
| `0x006D12B9` | Allocate the initial sixteen-entry header table and set the original small-block threshold. |
| `0x006D1301` | Find the original header whose reserved region contains an address. |
| `0x006D195E` | Grow the header table and reserve one actual Windows memory region. |
| `0x006D1A0F` | Commit the next available group and build its original free-list links and page tags. |
| `0x006C6B50` | Original signed 64-bit division helper with sixteen-byte callee cleanup. |

The full decompiler evidence is in `.local/main/exports/NR2003.exe/functions`.
The division evidence also appears in `.local/menus/compressed-wave/006c6b50.asm`.
Read-only LLVM disassembly supplies all complete instruction spans and the actual pointer arithmetic.
The region bodies retain source correspondence rather than byte-identical compilation claims.
The signed-division object matches all 170 original instruction bytes without relocation masks.

The mode-three header occupies twenty bytes.
Each region metadata block occupies `0x41C4` bytes, including thirty-two groups with sixty-four bin links each.
Each group occupies `0x204` metadata bytes and `0x8000` reserved bytes.
The source has compile-time checks for every original size and key offset.
The header table, count, capacity, cursor, and deferred-release metadata occupy original zero-initialized virtual data.
These fields have one source owner in `crt_small_heap_data.cpp`.

Initialization uses the original `0x140`-byte native heap allocation.
Table growth adds sixteen entries and preserves the original cursor behavior.
Region creation uses the actual native zeroed metadata allocation and one-megabyte reservation.
Commitment selects the first available high-order bit, initializes sixty-three empty bins, and links eight page blocks into bin sixty-three.
The source retains the original page boundary markers, `0xFF0` block tags, masks, and byte-counter updates.
It does not add a guard for an empty availability mask.
It does not invent allocation or coalescing behavior.

The focused region fixture uses a Windows heap that it owns.
It calls the actual initializer, creates seventeen regions, and crosses the original header-table growth boundary.
It checks both committed groups, every page tag, all empty bin links, circular endpoint links, region lookup, and exact metadata updates.
It releases its own reservations and heap, then restores shared fields and the Windows error value.
The later batches extend this fixture with the actual mode-three allocation and coalescing providers.
No mode-two provider or original binary runs in this fixture.

The division fixture checks both divisor-width paths, all sign combinations, and boundary values across both 32-bit words.
It checks the original wrapped minimum-value division result without a host-language overflow expression.
Division by zero remains unexecuted. The source retains its original hardware failure instead of adding a substitute result.
The compressed read callback now resolves directly to this actual core helper.

The integrated MSVC Win32 build and both focused checks pass without original game DLL imports.
The later batches recover mode-three allocation and mode-two ownership lookup.
The later release batch recovers mode-three coalescing.
The later mode-two batch recovers its allocation and release chain. The original heap selector remains unresolved.
No original executable or DLL ran.

## Small-block allocation and bounded comparison

This batch adds two complete bodies. The dedicated core total is 164 bodies.
The ten application bodies increase the combined core total to 174 bodies.

The allocator at `0x006D1655` retains all 275 original instructions across 777 bytes.
Its object matches every byte except nine checked relocations: two recovered calls and seven shared-state operands.
The local comparison script is `.local/core/small-heap/check-allocate.ps1`.
The source uses the existing region creator, group commitment, and actual small-heap metadata.
It adds no host allocator or substitute free-list implementation.

The allocator searches both halves of the header table from the original cursor.
It then searches available groups, creates a region if necessary, and selects the original smallest available bin.
It splits the selected block from its high end and updates both boundary tags, circular links, masks, and group counts.
It preserves byte-counter wrap, unchecked request arithmetic, and deferred-group cancellation.

The region fixture now calls the actual allocator for 2,041 requests across multiple regions.
It covers every supported request size from zero through `0x3F8` and repeated maximum-sized requests.
It checks cursor wrap, deferred-group cancellation, alignment, both allocation tags, payload retention, and exact total allocation counts.
The fixture releases only its own Windows reservations and heap, then restores all shared metadata.
Allocation failure and table relocation during allocation remain unexecuted.
The later release batches recover both free providers. Heap startup remains unresolved.

The bounded comparator at `0x006C4FE0` retains all 56 original bytes without relocation masks.
Its static evidence is `.local/graphics/main-selected/006c4fe0.asm` and the corresponding decompiler file.
It reads unsigned bytes, stops at the first string terminator or requested bound, and returns the original negative, zero, or positive result.
Its fixture covers all 65,536 byte pairs, a zero bound with null pointers, nonterminated bounded arrays, prefixes, and terminators.
The image-cache caller uses this canonical core declaration instead of a replacement string helper.

## Mode-two ownership lookup and initial metadata

The ownership finder at `0x006D247E` adds one complete body. The dedicated core total is 165 bodies.
The ten application bodies increase the combined core total to 175 bodies.
All 87 original instruction bytes match except one checked relocation to the actual shared header.
The local comparison script is `.local/core/old-small-heap/check-find.ps1`.
The full decompiler evidence is `.local/main/exports/NR2003.exe/functions/006d247e.c`.

The original header starts at `0x0075DB18` and occupies `0x2020` bytes before the cursor at `0x0075FB38`.
The original initializer at `0x006D2222` also allocates `0x2020` bytes for each additional header.
Its 1,024 page records start at offset `0x18` and occupy eight bytes each.
The source retains the final eight zero bytes without an invented meaning.
Both initial list links point to the actual header, and both page pointers point to its first record.
The reservation and end pointers contain the original `0xFFFFFFFF` values.
Only the first page record contains the original `0xF0` and `0xF1` values. All later records contain zero.
The existing heap-threshold source still owns `0x0075FB3C`.
The initial-data object matches all 8,228 header and cursor bytes except five checked relocated pointers.
The data comparison script is `.local/core/old-small-heap/check-initial-data.ps1`.

The finder walks the original circular header list and requires an address strictly inside a region.
It retains the original sixteen-byte alignment and page-header exclusions.
It returns the original page metadata address and writes the header and page-base outputs only after successful lookup.
The fixture checks every initial field, all page records, and rejected addresses across both 32-bit halves.
It also checks that failed lookup leaves both output pointers unchanged.
The later mode-two provider fixture runs the actual region, allocation, lookup, and release chain with Windows-owned memory.

## Original overlap movement and small-block release

This batch adds three complete bodies. The dedicated core total is 168 bodies.
The ten application bodies increase the combined core total to 178 bodies.

| Address | Recovered body |
| --- | --- |
| `0x006C5390` | Move overlapping bytes with the original direction, alignment, word-copy, and tail branches. |
| `0x006D132C` | Coalesce and release a mode-three small block through the original bins and deferred-region state. |
| `0x006C5B20` | Find the final matching byte and restore the processor direction flag. |

The complete move body retains all 249 original instructions and its embedded dispatch tables.
Its object matches all 821 instruction and table bytes except 46 checked code and table relocations.
MASM assembles the literal body and its relocated embedded tables.
The build uses the assembler already installed with MSVC and marks the object compatible with safe exception handling.
Both alignment tables retain their original unused entry overlap with an earlier jump operand.
No host move function supplies the recovered implementation.
The fixture compares 66,564 alignment, length, overlap, and separation cases against independent expected buffers.
It checks all adjacent bytes, the original destination return value, zero-length null input, and the cleared direction flag.

The release body retains all 265 original instructions across 809 bytes.
Its object matches every byte except 23 checked relocations: twenty shared-state operands, two Windows imports, and the actual move call.
It preserves both neighbor-coalescing branches, both bin-mask halves, circular links, byte counters, boundary tags, and allocation counts.
It decommits the earlier deferred group and releases a completely empty reservation through the original native Windows calls.
It then removes the actual header with the recovered overlap-move body and adjusts the caller header and shared cursor.
It does not add failure checks or change the original deferred-release policy.

The existing Windows-owned region fixture now releases all 2,041 allocations in a fixed permuted order.
It checks retained live payloads, repeated-free rejection, zero final allocation counts, exact bin masks, and the remaining deferred group.
It also checks native reservation release and the original header-count reduction from seventeen to sixteen.
The fixture releases its remaining reservations and heap, then restores all original shared state and the Windows error value.
No mode-two provider or original binary runs.

The final-character search matches all 39 original bytes without relocation masks.
Its fixture covers every byte value, high-bit inputs, four alignments, repeated matches, empty input, the terminator, and direction-flag restoration.
Image-path callers use this canonical core body instead of a substitute search.

Full decompiler evidence remains in `.local/main/exports/NR2003.exe/functions`.
The search also has selected evidence in `.local/graphics/main-selected/006c5b20.asm` and its corresponding decompiler file.
The byte checks are `.local/core/small-heap/check-move.ps1` and `.local/core/small-heap/check-free.ps1`.
The later mode-two batch recovers its allocation and release chain.
Heap startup, heap resizing, and complete CRT startup remain unresolved.

## Complete mode-two small-block providers

This batch adds six complete bodies. The dedicated core total is 174 bodies.
The ten application bodies increase the combined core total to 184 bodies.

| Address | Original body | Bytes | Checked relocations |
| --- | --- | --- | --- |
| `0x006D2222` | Create and initialize a four-megabyte region. | 324 | 17 |
| `0x006D2366` | Release a reservation and unlink a dynamic region header. | 86 | 7 |
| `0x006D23BC` | Decommit empty pages and release completely empty regions. | 194 | 5 |
| `0x006D24D5` | Return a bitmap allocation and update the empty-page counter. | 69 | 3 |
| `0x006D251A` | Search regions and pages, commit pages, and allocate the original unit count. | 520 | 11 |
| `0x006D2722` | Search the actual page bitmap and update the original scan cursor. | 292 | 0 |

All 519 instructions retain their original bytes across the six full spans.
Comparison matches every one of the 1,485 bytes except 43 checked calls, native imports, and shared-state operands.
Each shared-header operand retains its checked original field addend.
The source reuses the existing header, cursor, heap handle, and memory-fill body.
The empty-page counter at `0x00F9F4D0` occupies virtual-only image data and starts at zero.
It has one owner in `crt_old_small_heap_data.cpp`.
The full decompiler evidence remains in `.local/main/exports/NR2003.exe/functions`.
The byte check is `.local/core/old-small-heap/check-providers.ps1`.

Region creation preserves the original `0x2020`-byte header allocation and four-megabyte native reservation.
It commits the first sixteen pages and initializes all 1,024 metadata records.
Each page retains its original scan pointer, free-unit count, bitmap bytes, and `0xFF` sentinel at offset `0xF8`.
The region links and current-page pointers use the actual shared header layout.
Additional regions use the original native heap allocation, not substitute storage.

Allocation retains signed free-count comparisons, unsigned failure cutoffs, circular region search, page scan wrap, and sixteen-page commit batches.
It stores the original byte-sized unit count in the page bitmap and returns the actual aligned payload address.
The commitment path retains its original zero-length fill call with the committed byte count in the fill-value argument.
Native commitment supplies the zero-filled pages. The source does not correct the original call arguments.
Release clears only the original bitmap start byte, updates the actual free count, and resets the original failure cutoff.
It requests a sixteen-page trim only when the empty-page counter reaches thirty-two.

The fixture uses a Windows heap and the actual original region providers.
It checks every initial page field and byte, then makes 2,200 allocations across two native reservations.
It covers every unit count from one through 120, repeated maximum requests, actual ownership outputs, bitmap tags, alignment, and page bounds.
It then releases allocations in a fixed permuted order and checks all live payload bytes before release.
The actual automatic trim, complete-region removal, static-header reuse, dynamic-header unlink, and cursor update paths run.
Native memory queries check actual reservation release.

Unused committed pages do not increase the original empty-page counter.
A trim request greater than that counter can therefore wrap it through the original DWORD decrements.
The fixture checks this exact result against the actual number of committed empty pages before the complete trim.
It does not add a saturation rule or change the source behavior.
The fixture releases its own reservations and heap, then restores the header, cursor, counter, heap handle, and Windows error value.

Both focused checks and the shared MSVC Win32 build pass without original game DLL imports.
Allocation failure, invalid frees, native decommit failure, and concurrent provider access remain unexecuted.
Heap startup, resizing, error-writer dependencies, and full game execution remain incomplete.

## Heap thresholds and original x87 helpers

This batch adds eleven complete core bodies. The dedicated core total is 185 bodies.
The ten application bodies increase the combined core total to 195 bodies.

| Address | Original body | Bytes | Checked relocations |
| --- | --- | --- | --- |
| `0x006D0DB0` | Read this module's two linker-version bytes from its executable header. | 45 | 1 |
| `0x006D1206` | Change the small-block threshold or initialize the selected original provider. | 179 | 10 |

Both objects match all 224 instruction bytes except eleven checked import, call, and state relocations.
The byte check is `.local/core/heap-threshold/check.ps1`.
The decompiler evidence remains in `.local/main/exports/NR2003.exe/functions`.
The version helper reads linker versions, not Windows versions or executable product versions.
It retains the original signature and nonzero-header-offset checks without extra header validation.

Mode three accepts requests through `0x3F8` and stores the exact request.
Mode two rounds requests to sixteen bytes and accepts results through `0x780`.
The original unsigned addition can wrap large requests to zero. The recovered body preserves that result.
Mode one rejects zero and uses this module's linker version to choose the original provider.
It calls the existing complete mode-two or mode-three initializer and changes the mode only after success.
The linker-version call overwrites the actual argument slot while the saved register retains the original request.
The body adds no locking, overflow correction, or replacement allocator.

The fixture reads its own executable header and compares both actual linker-version bytes.
It checks request boundaries, sixteen-byte rounding, unsigned wrap, invalid modes, and unchanged thresholds after rejection.
It then creates a Windows heap and runs the actual mode-one transition to the mode-three provider.
The fixture checks the real initialized header pointer, cursor, capacity, count, and deferred pointer.
It releases its own allocation and heap, then restores all changed shared state and the Windows error value.
The legacy-linker transition, allocation failure, and concurrent threshold changes remain unexecuted.

The other nine core bodies supply the original x87 chain used by the track record builder.
Their complete spans contain 632 bytes and 191 instructions, including 36 x87 instructions.
They recover the classifier, sine, cosine, square root, precision helper, NaN helper, two exits, and error-frame body.
The source retains the original incoming registers, flags, x87 stack value, and private stack-frame interfaces.
It does not call host math functions or introduce ordinary C++ argument adapters.
The original data owner retains the exact extended reduction constant, control word, NaN bytes, names, and zero-initialized mode flag.
Full bounds, instruction comparisons, symbol targets, and data evidence are in [Physics](physics.md#original-x87-entries-used-by-the-record-builder).
The local comparison record is `.local/physics/track-x87/static-evidence.txt`.

The classifier fixture checks eleven raw double patterns, the returned bits, and the actual zero flag.
It also checks the live x87 stack value and control word.
Those earlier fixtures leave the existing dispatcher `0x006D7209` unentered. The later CRT composition packet checks its actual providers.
No replacement exception or thread-data path supplies that dependency.
The shared MSVC Win32 Debug build and both focused checks pass without original game DLL imports.
Heap startup, resizing, the full math-error dispatcher, and complete CRT startup remain incomplete.

## Original heap startup and integer parser

This batch adds eight complete bodies. The dedicated core total is 193 bodies before the parallel math-error additions.
The ten application bodies increase this core total to 203 bodies.

| Address | Complete original body | Bytes | Checked relocations |
| --- | --- | --- | --- |
| `0x006C5AF0` | Probe native stack pages and allocate the requested stack extent. | 47 | 0 |
| `0x006D0DDD` | Select the original heap mode from Windows, environment text, or linker version. | 328 | 11 |
| `0x006D0F25` | Create the native heap and initialize the selected small-block provider. | 93 | 8 |
| `0x006C6C02` | Convert a character to uppercase through the original locale reader and lock protocol. | 111 | 8 |
| `0x006C6C71` | Convert a character with the original byte classification and native locale mapping. | 204 | 7 |
| `0x006C702B` | Enter the shared parser with signed-result flags. | 23 | 1 |
| `0x006C7042` | Parse the original integer radix, sign, digits, limits, and end pointer. | 517 | 11 |
| `0x006C7247` | Enter the same parser with unsigned-result flags. | 23 | 1 |

All 1,346 instruction bytes match except 47 checked native imports, calls, and canonical state operands.
The complete spans contain 486 original instructions.
The comparison checks every relocation target instead of ignoring its instruction operand.
The byte check is `.local/core/heap-startup/check.ps1`.
The full decompiler evidence remains in `.local/main/exports/NR2003.exe/functions`.
Direct LLVM inspection proves the unsigned entry and both exact parser boundaries.
The source does not append the next unsigned entry to the shared parser body.

The stack probe consumes the original byte count in EAX, touches each required page, and moves ESP by that count.
It preserves ECX and returns through the original relocated stack frame.
Its declaration describes this private interface, not an ordinary zero-argument C++ operation.
The fixture supplies twelve counts through a literal register-based caller and restores its own stack.
It checks zero, unaligned counts, page boundaries, the selector's exact allocation size, and a sixty-four-kilobyte allocation.
It checks the exact stack movement and preserved register without a host stack-probe replacement.

The heap selector uses the actual `GetVersionExA` import and its original `0x94`-byte structure size.
Successful NT platform results with major version five or greater select mode one before any environment parsing.
Other results read `__MSVCRT_HEAP_SELECT` into the original stack buffer.
The body uppercases ASCII letters in place and checks the exact 22-byte `__GLOBAL_HEAP_SELECTED` prefix.
Otherwise, it searches for its uppercase module path with the canonical recovered substring body.
It finds the comma, terminates the first semicolon, and calls the actual signed parser with radix ten.
Only results one, two, and three become selected modes.
The fallback reads this module's linker version and selects mode two or three at the original major-version threshold.
The source adds no environment-length or truncated-module-path checks that the original lacks.

The two original environment names have one immutable owner in `crt_heap_startup_data.cpp`.
The data check compares all 45 compiled section bytes with the original names, terminators, and alignment byte.
Its local record is `.local/core/heap-startup/check-data.ps1`.

Heap startup retains the original `HeapCreate` flags, initial size, stored handle, selected mode, and provider calls.
A zero input requests the original no-serialization flag. A nonzero input clears that flag.
Mode three calls the existing threshold initializer with `0x3F8`; mode two calls the actual region provider.
Provider failure destroys the native heap but preserves the original stale global handle.
The source does not repair that failure path or substitute a host allocator.

Uppercase conversion reuses the actual locale identifier, reader counter, writer counter, lock functions, and classification table.
The wrapper preserves the native interlocked import calls and the original argument-slot overwrite.
The native helper retains its one-byte and two-byte encoding, signed comparisons, map arguments, and unchanged-input failure result.
Both paths retain their genuine native locale dependencies.

The parser preserves original whitespace classification, sign flags, radix selection, hexadecimal prefixes, and unsigned digit arithmetic.
Invalid radices return zero and the original end pointer without a new error-code write.
The original hexadecimal prefix can consume text before the body finds a digit.
The overflow path continues to consume valid digits, writes error code 34 through the actual thread-error getter, and applies original result limits.
The unsigned entry retains the original negative-result wrap.
Neither entry calls an installed CRT parser or provides substitute thread data.

The shared MSVC Win32 Debug build and both focused checks pass without original game DLL imports.
Only the new stack-probe body runs in the focused startup fixture.
The selector, heap creation body, parser, and uppercase chain retain static evidence, not runtime-equivalence claims.
The local startup link-only probe remains in `.local/core/heap-startup/link` and does not run.
Its genuine missing dependencies include locale mapping and classification, error output, heap resizing, and stream commit or close bodies.
The existing thread-data getter already has a complete body in `network/crt_thread_tls.cpp`.
Its unresolved error-output and allocator graph prevents this complete startup chain from linking.
Heap teardown, complete CRT initialization, and full game execution remain incomplete.

## Original x87 math-error dispatcher

This batch adds eleven complete core bodies. The dedicated core total is 204 bodies.
The ten application bodies increase the combined core total to 214 bodies.

| Address | Complete original body | Bytes |
| --- | --- | --- |
| `0x006D7206` | Return the original default math-error result. | 3 |
| `0x006D7209` | Dispatch the original masked-error, exception, handler, and error-code paths. | 208 |
| `0x006CCFBF` | Build the original floating-point exception record and call Windows exception raising. | 691 |
| `0x006CD272` | Apply the original masked-error result and status handling. | 535 |
| `0x006CD511` | Map the original math-error category to the actual thread error code. | 40 |
| `0x006CD762` | Read and change the original masked x87 control bits. | 35 |
| `0x006CD745` | Read the actual x87 status word. | 14 |
| `0x006CD753` | Return the original status word and clear its exception flags. | 15 |
| `0x006CD785` | Raise the original hardware exception flags. | 86 |
| `0x006CD684` | Decompose a double into its original mantissa and exponent. | 193 |
| `0x006CD59D` | Set the original double exponent bits. | 41 |

The complete spans contain 1,861 instruction bytes.
Full-span comparison covers all 713 instructions, including 94 x87 instructions, and 36 checked call or data targets.
It matches original instruction offsets, lengths, normalized operands, and every x87 byte after checked data relocation.
The comparison record is `.local/physics/x87-error/static-evidence.txt`.
The default handler retains its original three-byte zero-result body. It is not a replacement handler.
The dispatcher reuses the actual thread-error getter and the original Windows exception import.
No host math-error callback, replacement exception record, or substitute thread data supplies the implementation.
The recovered source keeps the original private x87 return conventions.
The two mantissa entries return through ST0, which their callers capture directly through assembly.
Literal instruction bytes preserve four original encodings that the installed assemblers otherwise change without changing their operations.

The data owner preserves the actual initialized selector at `0x00760470`, including its original value `0x2694`.
It also preserves the original zero, infinity, largest-finite double, and two extended constants.
The source does not change that selector or those constants to bypass error handling.

The primitive fixture saves and restores the complete 108-byte native x87 state.
It checks masked control-word changes and readback, signed mantissa results, zero decomposition, and the smallest subnormal input.
It checks returned status flags, actual flag clearing, and the preserved live stack value.
The shared MSVC Win32 Debug build and both focused checks pass without original game DLL imports.
The dispatcher, exception record, exception raising, error-code writes, callbacks, and full geometry path remain unexecuted.
The next batch recovers its remaining allocator, locale, stream, and error-output link dependencies.

## Native locale, stream, and descriptor dependencies

This batch adds two locale bodies and fifteen stream or descriptor bodies.
The parallel heap and error-output work increases the dedicated core total to 236 bodies.
The ten application bodies increase the combined core total to 246 bodies.

The locale bodies at `0x006D02C4` and `0x006D67BF` retain all 877 bytes, 316 instructions, and 37 checked relocated targets.
Their source keeps the original native API probes, conversions, temporary stack allocation, failure branches, and embedded exception entries.
The original metadata has three twelve-byte scope records with six pointers into those complete bodies.
The objects contain 44 readonly bytes and twelve zero-initialized bytes, without initializer code.
The comparison record is `.local/core/locale-map/static-evidence.txt`.
Complete API, state, and scope evidence is in [Physics](physics.md).

The native locale fixture checks query and write results, uppercase and lowercase conversion, truncation, short-output failure, sort keys, and character classification.
It checks the actual scope pointers and unchanged exception-chain head.
It uses the original API-probe state rather than a replacement callback or forced API mode.
The exception filters and recovery blocks remain unexecuted.

| Address | Complete stream or descriptor body |
| --- | --- |
| `0x006C8C99`, `0x006C8CCA` | Close a stream through its original lock, flush, buffer, and descriptor paths. |
| `0x006C7C8C`, `0x006C7CDE` | Lock and unlock the original static or dynamic stream. |
| `0x006D43B5` | Release the original owned stream buffer and clear its exact fields. |
| `0x006D7641` | Commit the original native descriptor handle. |
| `0x006D3DAC`, `0x006D3E11` | Validate and write a descriptor through the original text, append, and error paths. |
| `0x006D7D28`, `0x006D7D87` | Initialize, lock, and unlock the descriptor's native critical section. |
| `0x006D7C3F`, `0x006D7BC0` | Read and clear the original native handle. |
| `0x006D42D5`, `0x006D4332` | Validate and close the descriptor through its original locked body. |
| `0x006D475F` | Move the native file pointer through the original locked seek path. |

All fifteen bodies match 1,566 instruction bytes and 84 checked relocated targets.
Nine native import identities also match the original executable's import table.
The checks are `.local/core/stream-io-static.ps1` and `.local/core/stream-imports.ps1`.
The source supplies no host CRT stream implementation or replacement descriptor block.
The original descriptor record has a 36-byte stride, flags at offset four, an initialization word at eight, and a critical section at twelve.
Its canonical state contains the original 64 block pointers and descriptor count, all initially zero.

The original static stream table contains twenty 32-byte records at `0x0075CC90` and ends at `0x0075CF10`.
The first record points to the original 4,096-byte zero-initialized input buffer and retains flags `0x101`, descriptor zero, and size `0x1000`.
The next two records retain flags two and descriptors one and two.
All other original record bytes retain their exact initial values.
The data proof matches all 640 bytes and both buffer-pointer relocations in `.local/core/static-stream-data-proof.ps1`.

The fixture checks only actual initial data. Native descriptor allocation, file writes, commits, seeks, and closes remain unexecuted.

## Original heap resize and exception support

This batch adds ten complete bodies, including the independent overlap-move body used by reallocation.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006CA5D0` | Dispatch the original exception filters, unwind paths, and handlers. | 189 | 4 |
| `0x006C8038` | Request the original native global unwind and restore its saved registers. | 32 | 2 |
| `0x006C8058` | Return the original unwind guard result and dispatcher output. | 34 | 0 |
| `0x006C807A` | Traverse the actual scope table and call its original cleanup entries. | 104 | 2 |
| `0x006C810E` | Record the original notification values through incoming registers and stack frame. | 24 | 1 |
| `0x006CC3BE` | Read the original mode-specific allocation size with its real exception cleanup. | 238 | 11 |
| `0x006CC08F` | Resize or migrate the allocation through the original providers, native heap, and handler loop. | 815 | 42 |
| `0x006D1B0A` | Resize a mode-three block through original tags, free lists, masks, and coalescing. | 967 | 19 |
| `0x006D2846` | Resize a mode-two bitmap allocation and update the original scan metadata. | 169 | 0 |
| `0x006D3FA0` | Move overlapping bytes through its separate original instruction body and embedded tables. | 821 | 46 |

The first nine objects match all 2,572 instruction bytes except 81 checked call, import, code, and state relocations.
Their complete spans contain 899 instructions.
The move object matches all 821 code and embedded-table bytes except 46 checked table targets.
Its separate source emits the actual second body. It is not an alias to `0x006C5390`.
The existing move fixture now checks both original bodies across 66,564 cases each.
The byte checks are `.local/core/heap-resize/check.ps1` and `.local/core/heap-resize/check-move.ps1`.

The native unwind import bridge retains the original six-byte jump at `0x006DA0DA` and adds no body count.
The source calls the actual Windows unwind import without a new argument frame or handler replacement.
The notification record at `0x0075CF10` has one sixteen-byte zero-initialized owner directly after the original static stream extent.
The guard fixture checks original result codes, dispatcher writes, and unchanged input across sixteen flag combinations.

The heap metadata contains four original twelve-byte scope records.
Their handlers point to the complete private recovery entries, including the register reloads before the normal unlock entries.
The data check matches all 48 bytes and four actual code targets in `.local/core/heap-resize/check-metadata.ps1`.
The scope entries do not add separate function counts.
The complete literal bodies retain the original exception-chain writes, active-scope indices, cleanup calls, and chain restoration.

The build disables incremental linking and identical-code folding for all consumers of the recovered library.
Incremental jump entries can invalidate the original interior code offsets.
An explicit MASM record registers both actual recovered exception handlers in the linked image's safe-handler table.
The forced linker anchor emits no executable body or runtime state.
The check compares both linked handler addresses with that actual table, not only with assembler declarations.
Its evidence is `.local/core/heap-resize/check-safe-handlers.ps1`.

The compiler can still report literal exception-chain writes because it cannot see that separate metadata record.

The fixture runs actual heap startup and thread-local initialization with a Windows-owned heap, slot, and original static locks.
It then runs both integer-parser entries across nineteen sign, radix, prefix, limit, overflow, and end-pointer cases.
Overflow writes the actual thread-local error field. No installed parser or substitute error storage supplies the result.

The same real thread state supports three original x87 math entries and the masked negative square-root path.
That path returns the original NaN and writes error 33 without exception raising or a replacement math handler.
The fixture restores the full x87 state and error field. See [Physics](physics.md).

The fixture runs allocation, size lookup, shrink, growth, migration, oversized rejection, and zero-size release through all three original heap modes.
It checks retained payloads and original sizes, then releases its own reservations, allocations, slot, locks, and heap.
It restores all changed shared state and the Windows error value.
The recovered size and resize bodies also restore the original exception-chain head.
Unmasked exception dispatch, unwind callbacks, allocation failure, invalid pointers, and concurrent heap access remain unexecuted.

## Original error output and adjacent heap data

This batch adds five complete error-output and string bodies.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D1063` | Find the original error text and write the console message or prepare the native dialog. | 339 | 25 |
| `0x006D75B8` | Load and cache the original native dialog APIs and select the parent window. | 137 | 13 |
| `0x006CBB00` | Read the original aligned and unaligned byte-string length. | 123 | 0 |
| `0x006D3A20`, `0x006D3A30` | Copy or append bytes through both original entries and their shared tail. | 240 | 0 |

All 599 bytes in the first three bodies match except 38 checked relocated targets.
The two string entries and their original alignment bytes match all 240 bytes without relocation masks.
The installed assembler shortens one alignment instruction; literal bytes preserve its original width and operation.
The comparison checks are `.local/core/error-output/check.ps1` and `.local/core/error-output/check-data.ps1`.
All 27 original strings match 764 bytes, including terminators, in `.local/core/error-output/check-strings.ps1`.

The eighteen error records at `0x0075DA88` immediately precede the existing old-heap header at `0x0075DB18`.
The original search reads that header's first two words after it exhausts the records.
The source preserves this adjacency in `crt_error_heap_data.asm` instead of placing unrelated memory after the table.
The existing header keeps its original symbol, type, self pointers, page records, and trailing bytes.
The combined region matches all 8,368 bytes except 22 checked pointers. Its separate cursor matches four bytes and one checked pointer.

The old provider bodies still match their original instructions and field addends.
The source does not add a missing-code guard or repair the original invalid-code behavior.

The fixture checks an independent error-table content hash, exact header adjacency, string alignment, return pointers, and surrounding bytes.
It then directs the actual console error writer to an owned Windows pipe and checks all eighteen original messages.
An absent code produces no output through the actual search path.
The fixture restores the standard-error handle, mode, and Windows error value and closes its owned handles.
No native dialog, dynamic dialog API, original executable, or original DLL runs.

The shared MSVC Win32 Debug build and both focused checks pass without original game DLL imports.
The startup link-only executable now links through all eight previously missing locale, heap, stream, and error-output bodies.
That executable remains unexecuted. The focused fixture runs the actual startup chain with owned resources instead.
At that stage, heap teardown and descriptor initialization remained incomplete.
Full application startup and complete game execution remain incomplete.

## Heap teardown and native descriptor startup

The next batch recovers the complete heap teardown at `0x006D0F82`.
All 168 instruction bytes match except thirteen checked state and Windows import targets.
The body decommits and releases mode-three reservations, frees region metadata, and releases the header array.
For mode two, it traverses the original header chain and releases each reservation.
All modes then call the actual Windows heap destructor.
The original body leaves its global handles and pointers unchanged.

The check is `.local/core/heap-resize/check.ps1`. The instruction and decompiler evidence is in `.local/core/heap-teardown`.

The fixture calls the actual teardown for all three heap modes.
Both small-block modes contain two actual regions, including committed memory and a live allocation.
Native process-heap enumeration proves that each owned heap disappears.
Native memory queries prove that all four reservations become free.
The fixture restores the original shared state after teardown.

The fixture also initializes the actual exit array and registers 130 entries through the recovered size and resize chain.
It checks every retained entry after each registration and proves that the allocation grows.
Null registration retains its original failure result and appended null entry.
The fixture does not run registered callbacks. It frees its allocation through the actual recovered free body and restores both original pointers.

This batch also adds five complete descriptor bodies.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D0BA0` | Initialize actual descriptors from native startup information and standard handles. | 444 | 19 |
| `0x006D0D5C` | Delete initialized descriptor locks and free all actual descriptor blocks. | 84 | 4 |
| `0x006D7A21` | Find or allocate a descriptor and return with its actual lock held. | 291 | 13 |
| `0x006D7B44` | Assign the native handle and retain original invalid-input errors. | 124 | 6 |
| `0x006D7C81` | Adopt the native handle with its original file type and mode flags. | 167 | 9 |

All 1,110 instruction bytes match except 51 checked targets in `.local/core/descriptor-init-static.ps1`.
The import check proves ten original Windows import identities in `.local/core/descriptor-init-imports.ps1`.
Startup allocates the actual 1,152-byte blocks of 32 records, without substitute storage.
It retains the original inherited-handle count clamp, unchecked reserved-data extent, and partial-allocation behavior.
Cleanup deletes only initialized locks and frees each block. It does not close inherited handles or reset the original count.

The native fixture runs inside the real heap and thread-local lifetime.
It calls actual descriptor startup with the native process startup information.
It then adopts an owned temporary file and writes binary bytes, including null, line endings, control-Z, and `0xFF`.
The actual commit, seek, and close bodies run. A native read checks the exact output bytes.
The fixture also checks native file deletion after close.

Actual descriptor cleanup releases the blocks and initialized record locks.
The fixture releases its newly created global lock and restores the descriptor state, error fields, standard handles, and Windows error value.
Neither original executables nor original DLLs run.
The shared build, both focused executables, import gate, and linked safe-handler table check pass.
Inherited-handle edge cases, text-mode translation, allocation failure, and concurrent descriptor access remain unexecuted.

## Original random-number chain

This batch also recovers four complete random-number bodies from `NR2003.exe`.
The seed entry is `0x005F5650`, and the integer entry is `0x005F5670`.
The uniform and normal entries are `0x005F56B0` and `0x005F56E0`.
Their complete objects match 245 bytes, 74 instructions, 23 x87 instructions, and fifteen checked call or data targets.
The evidence is `.local/physics/track-surface-population/static-evidence.txt`.
The repeatable comparison is `.local/physics/track-surface-population/check.ps1`.

The two seed words at `0x00F6EAE4` have one eight-byte zero-initialized owner.
The new read-only constants match forty original bytes. The normal body reuses the existing half-value owner at `0x006EA668`.
The game startup, physics population, and network caller use the same canonical entries.
The original floating-point results remain on the x87 stack, without a host return adapter or installed random-number generator.

The fixture checks original integer sequences, both seed slots, index fallback, and exact uniform result bits.
It also checks the normal result sign, finite result, two-draw state, and deterministic repetition.
The expected sign follows the actual odd-bit uniform scaling by `2^-31` and the second result minus one half.
The fixture preserves a live x87 value and restores the full floating-point state and both seed words.
See [Physics](physics.md) for the recovered surface population chain and its checks.
Other random seeds and normal rejection paths remain unexecuted.

## Original process entry and initializer walk

This batch adds four complete startup bodies.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006C6600` | Start the original heap, thread state, descriptors, environment, arguments, initializers, and Windows application. | 264 | 26 |
| `0x006C672D` | Write the original fatal startup error and call the native process exit. | 36 | 4 |
| `0x006C7A92` | Call the optional initializer and traverse both original initializer ranges. | 45 | 7 |
| `0x006D0710` | Find the argument tail after the executable name, with the original quoted and lead-byte rules. | 88 | 4 |

The complete objects match all 433 bytes except 41 checked state, call, and import targets.
The repeatable comparison is `.local/core/application-startup/check.ps1`.
The original instructions and decompiler reports remain in `.local/core/application-startup`.

Ghidra reports 253 bytes for the entry but omits its adjacent eleven-byte private exception handler.
The recovered entry retains that handler through the next actual function boundary at `0x006C6708`.
Its scope record contains the actual filter at entry offset `0xE9` and handler at offset `0xFD`.
The fatal body also retains the original trailing return after the non-returning native exit call.
Private entries and alignment bytes add no separate body counts.

The startup data contains four original OS words, command and environment pointers, and the multibyte initialization flag.
PE section bounds prove all seven loader-zero fields, totaling 28 bytes.
The optional initializer pointer at `0x0075CB98` retains its actual initial target, `0x006C4E62`.
The scope record matches twelve original bytes and both exact private entries.
The comparison is `.local/core/application-startup/check-metadata.ps1`.

The source reuses the recovered heap, thread, descriptor, exception, error-output, application, and exit bodies.
The later argument, environment, and multibyte recovery supplies those complete bodies.
The later math recovery supplies the original initializer body, with genuine unresolved float-entry dependencies.
The complete initializer table remains unresolved.
It supplies no replacement initialization callbacks or partial tables.
The argument tail retains the original unsigned-byte comparisons and conditional multibyte initialization.
The complete entry, initializer walk, fatal exit, and argument tail remain unexecuted.
The archive does not yet produce the game executable.

## Original C initializer table and callbacks

This batch recovers the complete six-entry C initializer table at `0x0071E7B4`.
All 24 bytes match, including the null entry and five checked function targets.
The source uses the actual exit-array, stream, timestamp, multibyte, and exception-filter initializers.
The table adds no function count. The later multibyte recovery supplies its original initializer and setter chain.

Five more complete bodies support that startup chain.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006C7BD0` | Allocate the stream pointer table and bind the twenty original streams to actual descriptor state. | 168 | 14 |
| `0x006CB016` | Store the native Windows file time through the original multiplication helper. | 53 | 4 |
| `0x006D3B56` | Install the actual unhandled filter and preserve the previous native filter. | 17 | 3 |
| `0x006C69F0` | Multiply both original 64-bit arguments with the actual sixteen-byte stack cleanup. | 52 | 0 |
| `0x006D3B10` | Dispatch the original C++ exception branch or validated previous filter. | 70 | 4 |

The complete objects match all 360 bytes except 25 checked call, import, and state targets.
The clock has one eight-byte loader-zero owner at `0x00F9F278`.
The repeatable comparisons are `.local/core/c-initializers/check.ps1` and `.local/core/c-initializers/check-data.ps1`.
The selected instructions and decompiler reports remain in that same local directory.

The existing descriptor fixture runs the actual stream initializer inside its real heap and thread-local lifetime.
It checks all 512 table entries, twenty exact stream pointers, zero trailing entries, and the resulting standard-stream descriptors.
It frees the actual table allocation and restores both globals and all three standard-stream descriptors.
Allocation failure and the original fallback to twenty entries remain unexecuted.

The multiplication fixture checks 36 operand pairs, including high words and unsigned wrap.
The timestamp fixture checks the actual stored value between two native Windows time reads.
It restores both original clock words.
The filter installation, C++ exception entry, previous-filter validation, and complete initializer walk remain unexecuted.
The source supplies no substitute exception handler or initialization callback.

## Original environment startup

This batch adds four complete startup helpers.

| Address | Original body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D0A6E` | Capture the native environment through the original wide or ANSI API selection and allocation paths. | 306 | 13 |
| `0x006D0768` | Allocate the environment vector, omit drive-directory records, copy each retained string, and release the original block. | 185 | 16 |
| `0x006D770C` | Return the actual native code-pointer validation result. | 24 | 1 |
| `0x006D63B9` | Initialize the original multibyte code page once and retain its original flag update. | 28 | 3 |

The complete objects match all 543 bytes except 33 checked state, call, and native import targets.
The API selector, environment vector, and ready flag retain their twelve original loader-zero bytes.
The existing block pointer now resides in the same source object, with four additional loader-zero bytes.
The comparisons are `.local/core/environment-startup/check.ps1` and `.local/core/environment-startup/check-data.ps1`.
The instruction and decompiler reports remain in the same local directory.

The fixture calls actual environment capture twice inside the existing native heap and thread-local lifetime.
It checks the returned allocation and every byte against an independent native Windows conversion.
The second call uses the actual cached API selection.
The fixture does not print or save environment contents.
It releases all owned blocks and restores the API state, thread error fields, and Windows error value.

The fixture also calls the real code-pointer validator for null and actual compiled-code pointers.
The native vector fixture now calls the complete environment vector builder.
The ANSI fallback and allocation failure remain unexecuted.
The multibyte setter and its four direct dependencies now have complete recovered bodies.
The source does not force a ready flag or install a substitute code-page table.
Full process initialization remains incomplete.

## Original multibyte initialization

Five complete bodies retain the original code-page and character-table chain.

| Address | Body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D5FD1` | Set the code page, character flags, full-width ranges, and case table. | 429 | 30 |
| `0x006D617E` | Resolve the OEM, ANSI, locale, or explicit code page. | 74 | 7 |
| `0x006D61C8` | Select the original locale identifier for four East Asian code pages. | 51 | 0 |
| `0x006D61FB` | Clear the original multibyte state and character flags. | 41 | 5 |
| `0x006D6224` | Construct the original case table through native APIs or the ASCII fallback. | 389 | 19 |

The complete objects match 984 original bytes and 61 relocated targets.
The data comparison covers 244 initialized bytes and 545 loader-zero bytes.
Four zero bytes belong to the existing ready flag, which now resides with the multibyte state.
This separation adds no recovered-body count and retains one state owner.
The evidence is `.local/core/multibyte-startup/check.ps1` and `check-data.ps1`.

The native fixture covers three sentinel code pages, an explicit code page, six locale selections, reset, and actual startup initialization.
The second startup call preserves the initialized tables.
The fixture restores all owned state, native API selectors, thread data, and the Windows error value.
The original lock, heap, locale wrappers, and Windows APIs remain real dependencies.
The fixture does not replace a code-page table or force a ready flag.

The initialization check uses the actual system ANSI code page.
Other setter branches, allocation failure, and complete process startup remain unexecuted.

## Original argument initialization

Four complete bodies retain the original command-line parser and startup allocation.

| Address | Body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D0821` | Capture the program path, count arguments, allocate one block, and construct the argument vector. | 153 | 12 |
| `0x006D08BA` | Parse the program name and arguments, with the original quote, backslash, and lead-byte rules. | 436 | 4 |
| `0x006D753E` | Return the original lead-byte classification. | 17 | 1 |
| `0x006D7587` | Combine the original multibyte flags and default character flags. | 49 | 2 |

The complete objects match 655 original bytes and nineteen targets.
The program buffer, program pointer, argument vector, argument count, and command-line pointer match 276 loader-zero bytes.
The existing command-line pointer now resides with the argument state, without a new owner or body count.
The classifier reuses the actual default character table and multibyte table.
The evidence is `.local/core/argument-startup/check.ps1` and `check-data.ps1`.

The fixture runs inside the existing native heap, thread, and multibyte initialization lifetime.
Seven parser cases cover empty input, spaces, tabs, quoted paths, empty arguments, doubled quotes, escaped quotes, and an unfinished quote.
Each case checks the count-only pass, populated pointers and bytes, final null pointer, and adjacent guards.
The classifier checks 512 inputs and six default masks, including the original low-byte truncation.

The startup fixture uses the actual Windows command line and program path.
It releases the actual recovered heap allocation and restores all argument state.
It does not print or save the command line or program path.
Allocation failure, non-ANSI code pages, and complete process entry remain unexecuted.

## Original math startup and control word

Ten complete bodies retain the original math initializer and x87 control-word chain.

| Address | Body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006C4E62` | Install float entries, store the processor flag, set precision, and clear exceptions. | 23 | 4 |
| `0x006C4E7A` | Install the six original float-entry pointers. | 56 | 11 |
| `0x006CBC40` | Query the native processor feature or use the original x87 fallback. | 41 | 5 |
| `0x006CBC02` | Perform the original division-error probe. | 62 | 3 |
| `0x006CBBF0` | Select the original double-precision control bits. | 18 | 1 |
| `0x006D6964` | Preserve the denormal-exception mask during control-word updates. | 22 | 1 |
| `0x006D692F` | Read, decode, update, encode, and load the actual x87 control word. | 53 | 2 |
| `0x006D69A5` | Decode the native control word into CRT flags. | 146 | 0 |
| `0x006D6A37` | Encode the CRT flags into the native control word. | 137 | 0 |
| `0x006D7112` | Call the original fatal error for unavailable float conversion. | 9 | 1 |

The complete objects match 567 original bytes and 28 relocated targets.
The three probe constants and two native symbol strings match 59 original initialized bytes.
The processor flag retains its four original loader-zero bytes.
The mutable six-entry table matches 24 original bytes and six static pointer targets.
All six initial targets point to the original unavailable-conversion body, without a host initialization callback.
The evidence is `.local/core/math-startup/check.ps1` and `check-data.ps1`.

The fixture checks all 65536 native control words, their normalized encoding, twelve precision-and-rounding updates, and actual hardware control bits.
It also checks the preserved denormal mask, original precision initializer, native processor feature result, and original division probe.
The fixture saves and restores the full 108-byte x87 state and Windows error value.
It leaves all hardware exceptions masked during these checks.

The later formatted-output fixture runs the actual float-entry installer and restores all six entries.
The full math initializer remains unexecuted.
The later float-entry recovery supplies all five original installed targets and five immediate callees.
The original unavailable-conversion callback remains unexecuted.
The source supplies no replacement callbacks or host numeric conversion.
Unmasked exceptions and complete process startup remain unexecuted.

## Native environment vector check

The environment vector fixture runs after actual multibyte initialization.
It captures the native environment, checks every retained string, omits drive-directory records, and checks the final null pointer.
It releases every copied string and the vector through the recovered heap.
The original builder releases the captured block and clears its actual pointer.
The fixture restores all environment state and error values without printing or saving environment contents.
This check adds no recovered-body count.

## Original float entries

Ten complete bodies retain the installed float-entry chain and its immediate conversion callers.

| Address | Body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006CC019` | Select the original exponential, fixed, or general formatter. | 81 | 3 |
| `0x006CBCC3` | Remove trailing fractional zeros and an empty decimal separator. | 78 | 1 |
| `0x006CBD29` | Assign the parsed single- or double-precision value. | 62 | 2 |
| `0x006CBC69` | Insert the original decimal separator into the digit string. | 90 | 5 |
| `0x006CBD11` | Return the original nonnegative comparison result, including unordered input. | 24 | 1 |
| `0x006CBD67` | Generate, round, and format exponential digits. | 97 | 3 |
| `0x006CBE8A` | Generate, round, and format fixed digits. | 85 | 3 |
| `0x006CBF86` | Select fixed or exponential output from the original exponent and precision. | 147 | 4 |
| `0x006D6F01` | Parse the original extended record and convert it to a double. | 45 | 2 |
| `0x006D6F5C` | Parse the original extended record and convert it to a float. | 45 | 2 |

The complete objects match 754 bytes and 26 relocated targets.
The decimal separator retains its original one-byte value, `.`.
The source reuses the actual character tables and original eight-byte zero constant.
The evidence is `.local/core/float-entries/check.ps1` and `check-data.ps1`.

The original converter reads five stack arguments, not the six arguments that the Ghidra library match suggests.
The literal bodies retain the original caller cleanup, return registers, and x87 operations.
The source does not add a return adapter or host formatting function.

The fixture checks eight trimming cases, five decimal insertion cases, and adjacent buffer bytes.
Seven comparison cases cover both zeros, both signs, infinities, and an unordered value.
The comparison fixture saves and restores the complete x87 state.

The later backend recovery supplies rounding, output construction, and extended conversion.
The later producer batch supplies extended parsing and the decimal-digit producer.
Later fixtures run bounded formatting, parsing, assignment, and float-entry installation cases.
Complete math startup remains unexecuted.

## Original float backends

Seventeen complete bodies retain the original digit rounding, output construction, binary conversion, and mantissa helpers.

| Address | Body | Bytes | Checked targets |
| --- | --- | --- | --- |
| `0x006D7000` | `crt_float_digits` | 92 | 3 |
| `0x006D6F89` | `crt_round_float_digits` | 119 | 2 |
| `0x006CBDC8` | `crt_write_float_exponent` | 194 | 4 |
| `0x006CBEDF` | `crt_write_float_fixed` | 167 | 5 |
| `0x006D705C` | `crt_double_to_extended` | 182 | 0 |
| `0x006D6E5B` | `crt_extended_to_double` | 22 | 2 |
| `0x006D6E71` | `crt_extended_to_float` | 22 | 2 |
| `0x006CC06A` | `crt_shift_float_text` | 37 | 2 |
| `0x006D6CEF` | `crt_convert_extended` | 364 | 12 |
| `0x006D6B94` | `crt_round_mantissa` | 140 | 2 |
| `0x006D6C20` | `crt_copy_mantissa` | 27 | 0 |
| `0x006D6C3B` | `crt_zero_mantissa` | 12 | 0 |
| `0x006D6C47` | `crt_mantissa_is_zero` | 27 | 0 |
| `0x006D6C62` | `crt_shift_mantissa` | 141 | 0 |
| `0x006D6AF5` | `crt_mantissa_tail_zero` | 73 | 0 |
| `0x006D6B3E` | `crt_increment_mantissa` | 86 | 2 |
| `0x006D8546` | `crt_add_mantissa_word` | 33 | 0 |

The complete objects match 1738 original bytes and 36 relocated targets.
The exponent template and two format descriptors match all 54 initialized bytes.
The evidence is `.local/core/float-backends/check.ps1` and `check-data.ps1`.
One literal instruction encoding retains the original `TEST ESI,ECX` bytes instead of MASM's equivalent encoding.

The fixture checks seven rounding cases, carry, fixed output, exponential output, and adjacent buffer bytes.
Five binary cases cover both zeros, both signs, and an exact fractional value.
The original conversion maps negative zero to positive zero. The fixture retains that behavior.
It checks untouched record padding, conversion status, and exact single- and double-precision result bits.
These checks use the recovered functions, not host numeric formatting or parsing.

The later producer batch supplies the decimal-digit producer and extended parser, with their actual arithmetic helpers and tables.
The later formatted-output fixture checks two assignment cases. Process startup remains unexecuted.
NaNs, overflow, denormal inputs, and exhaustive rounding boundaries remain unchecked.

## Original decimal producer and parser

Eight complete bodies close the original numeric formatter and parser dependencies.
The source retains the original integer arithmetic, character tables, record layouts, and branch targets.
It supplies no host numeric parser, formatter, or extended floating-point type.

| Address | Body | Bytes |
| --- | --- | --- |
| `0x006D8BF4` | `crt_format_extended` | 659 |
| `0x006D86E7` | `crt_scan_extended` | 1185 |
| `0x006D962A` | `crt_scale_extended` | 124 |
| `0x006D940A` | `crt_multiply_extended` | 544 |
| `0x006D85C5` | `crt_shift_extended_left` | 46 |
| `0x006D85F3` | `crt_shift_extended_right` | 45 |
| `0x006D8567` | `crt_add_extended_words` | 94 |
| `0x006D8620` | `crt_digits_to_extended` | 199 |

The complete objects match 2896 original bytes and 52 relocated targets.
One literal compare encoding retains the original full-width immediate instead of MASM's shorter equivalent.
The four special-value strings and two power tables match 722 initialized bytes.
The twelve parser entries match 48 original bytes and twelve exact private targets with their addends.
The evidence is `.local/core/float-producer/check.ps1` and `check-data.ps1`.

Each power table contains 29 original twelve-byte records, not host-generated decimal powers.
The parser bounds its effective exponent to the original range from -5200 through 5200 before scaling.
The record-index check covers all magnitudes from one through 5200.
These reads remain inside the original 348-byte spans.
The decimal producer's exponent estimate also remains inside that range.
Out-of-range direct calls to the scaler retain the original unchecked behavior.

The fixture calls the actual parser, converter, scanner wrapper, and full fixed/exponential formatter chain.
Eight parser cases cover signs, fractional digits, whitespace, decimal exponents, result bits, end pointers, and adjacent bytes.
The no-digit case checks the original status four and unchanged end pointer.
Five values each receive fixed and exponential output checks through the real formatter dispatcher.
The fixture saves and restores the complete 108-byte x87 state.

The parser now declares its actual status return in EAX. Its existing caller instructions remain unchanged.
No replacement callback or float-entry table supports these checks.
The later formatted-output fixture runs float-entry installation and two assignment cases.
Complete process startup remains unexecuted.
Special values, extreme exponents, all parser modes, and exhaustive rounding boundaries remain unchecked.

## Original formatted output

Sixteen complete bodies close the original variadic formatter, its stream writers, argument readers, and immediate supporting methods.
The application launch-error caller now uses the original formatter, not host `sprintf`.
This caller change adds no recovered-body count and does not run a process or window.

| Address | Body | Bytes |
| --- | --- | --- |
| `0x006C4F81` | `format` | 82 |
| `0x006CC5C4` | `crt_format_stream` | 1825 |
| `0x006CC4AC` | `crt_flush_character` | 280 |
| `0x006CCD05` | `crt_output_character` | 53 |
| `0x006CCD3A` | `crt_output_repeated` | 49 |
| `0x006CCD6B` | `crt_output_span` | 56 |
| `0x006CCDA3` | `crt_format_argument32` | 13 |
| `0x006CCDB0` | `crt_format_argument64` | 16 |
| `0x006CCDC0` | `crt_format_argument16` | 14 |
| `0x006D7144` | `crt_wide_character` | 89 |
| `0x006D719D` | `crt_wide_character_native` | 105 |
| `0x006C82D0` | `crt_unsigned_remainder64` | 117 |
| `0x006C6980` | `crt_unsigned_divide64` | 104 |
| `0x006D711B` | `crt_descriptor_is_tty` | 41 |
| `0x006D646F` | `crt_allocate_stream_buffer` | 68 |
| `0x006D46FA` | `crt_seek_descriptor` | 101 |

The complete objects match 3013 original bytes and 72 relocated targets.
The check requires a source relocation for every original address operand, including immediate data pointers.
This requirement caught a missed relocation in the wide-character reader counter before the batch passed.
The corrected body retains the original instructions and uses the canonical recovered counter.
The evidence is `.local/core/formatted-output/check.ps1` and `check-data.ps1`.

The actual lookup table contains 89 bytes. Its two uses retain their original base offset and bounds.
The data proof covers 146 initialized raw bytes, 40 pointer bytes, ten exact targets, and four loader-zero bytes.
These owners include the null strings, eight private formatter targets, invalid descriptor, and stream allocation counter.
The sixteen-bit argument reader returns AX. The two unsigned arithmetic helpers retain their original sixteen-byte stack cleanup.

The fixture calls the original float-entry installer and restores all six canonical table entries.
Twenty-one output cases cover integer limits, flags, padding, precision, null text, wide ASCII, pointers, count output, and floating-point conversion.
The 64-bit decimal and hexadecimal cases call the recovered unsigned divide and remainder methods.
Two assignment cases check exact single- and double-precision result bits through the original assignment body.
The fixture restores the complete x87 state and Windows error value.
No host formatter, parser, replacement callback, native file write, process launch, or original DLL supports these checks.

Untrusted format strings retain the original unchecked behavior, including `%n` and output-buffer overflow.
Native file output, stream allocation failure, non-ASCII locale conversion, extreme numeric values, and complete startup remain unchecked.

## Platform lifecycle entries

The two entries retain the complete bodies at `0x005D03F0` (29 bytes) and `0x005D0410` (12 bytes).
Their primary Debug objects match all 41 bytes and five relocated targets.
The data proof retains the original one-byte, loader-zero flag at `0x00F5D4F0`.
The evidence is `.local/core/game-entry-exact/check-platform.ps1` and `check-platform-data.ps1`.

The game-entry header now uses the existing renderer bind, unbind, and desktop-depth declarations from their canonical namespace.
This correction adds no body or forwarding wrapper.
The platform option, initialization, and shutdown dependencies remain unresolved.
No fixture calls these entries or opens a window.

## Game-entry filter startup

Six complete bodies retain the original compiled-filter allocation, loading, startup, release, and cleanup chain.

| Address | Body | Bytes |
| --- | --- | --- |
| `0x004697B0` | Allocate through the original runtime memory service. | 29 |
| `0x004697D0` | Free a non-null allocation through that service. | 18 |
| `0x00469800` | Install the actual allocator callbacks and load both filter pairs. | 132 |
| `0x00469890` | Load, decode, and relocate a compiled filter. | 254 |
| `0x00469990` | Release a non-null compiled filter. | 18 |
| `0x004699C0` | Release and clear both original pairs. | 56 |

The primary Debug objects match 507 original bytes and 33 relocated targets.
The two loops prove two pointers in each filter array and each filename table.
The data proof retains 69 string bytes, 24 pointer bytes, six actual pointer targets, and sixteen loader-zero bytes.
The initial allocator pointers use the existing recovered CRT allocation and release bodies.
Startup replaces these pointers with the actual runtime callbacks, not host allocator substitutes.

Three original five-byte entry jumps retain their genuine targets at `0x00469800`, `0x004699C0`, and `0x00538AA0`.
These jumps add no recovered-body count.
The evidence is `.local/core/game-entry-exact/check-filter.ps1`, `check-filter-data.ps1`, and `check-jumps.ps1`.

The loader retains its original unchecked size-field read and XOR decode bound.
Malformed filter files can read or write outside their allocation.
The pointer setter and two native file-import boundaries now have exact source bodies, as the later evidence records.
The underlying filesystem implementations and later subsystem teardown remain genuine unresolved dependencies.
No fixture reads game assets, runs these startup bodies, or substitutes a regular-expression engine.

## Filter pointer and native file boundaries

The complete body at `0x004E34F0` retains sixteen bytes without relocation masking.
It writes the supplied pointer at record offset eight and ignores a null record.
Three guarded fixture calls cover a non-null pointer, a null pointer, a null record, and all untouched bytes.
The fixture does not load a compiled filter or call the native filesystem.

The exact file-read and file-size boundaries retain twelve original bytes and two actual RTS import targets.
These jumps add no recovered-body count.
Their original names, providers, and argument widths match the existing native declarations.
The evidence is `.local/core/filter-relocation/check.ps1`.

## Season profile startup

The complete initializer at `0x00581710` retains all 1,449 original bytes and 160 relocated code or data targets.
It generates 64 event labels and eight labels for each session field.
It then registers the actual season, event, and session profiles through the canonical runtime initializer.
The source uses the existing formatter, bounded copy body, profile base, and integer and short-string record layouts.

| Profile records | Count | Record bytes |
| --- | --- | --- |
| Season name | 1 | 550 |
| Season year and event count | 2 | 46 |
| Track directory and event artwork | 2 arrays of 64 | 102 |
| Event name and short name | 2 arrays of 64 | 134 |
| Event integer fields | 5 arrays of 64 | 46 |
| Session day, hour, and minute | 3 arrays of 64 by 8 | 46 |

The original loop bounds and strides establish these counts, not gaps between neighboring data symbols.
The data proof covers 35 loader-zero owners with 135,594 bytes and 34 original strings with 635 bytes.
Three writes after the session-cursor increment use the minute-profile owner with negative addends.
They do not depend on the linker preserving adjacency with the previous profile array.
The evidence is `.local/core/game-entry-exact/check-season.ps1` and `check-season-data.ps1`.

The season metadata, existing game-entry strings, and filter strings now retain the original writable section property.
Their instruction, content, and storage checks pass again, without another function count.
The complete static initialization graph, native registration graph, and later season operations remain incomplete.
No fixture runs the season initializer or supplies replacement profile constructors.

## Readable season profile lifetime

This batch adds 78 complete bodies in ordinary C++.
Sixty bodies initialize, register, start, or destroy the fifteen season profile groups.
Eighteen methods implement the recovered `ProfileCString<256>` and `ProfileCString<48>` interfaces.
Their source names describe the methods and retain the original addresses.

The fifteen startup entries span `0x00580AC0` through `0x005810B0`.
Their constructors span `0x00580AD0` through `0x005810C0`.
Each startup calls its constructor before registering its real destructor through `0x006C4F40`.
Array destruction walks each actual owner in reverse order.
It does not rely on adjacent arrays or replacement callbacks.

Constructors change only the table, three DWORD fields, two flags, and the final DWORD in the 34-byte base.
All other fields remain untouched.
The small field-write check verifies both cleared and untouched bytes without native initialization.
The original scalar, 64-record, and 64-by-eight-record bounds remain unchanged.

The string methods retain signed-character whitespace classification, bounded copies, forced termination, trimming, and the parsed-value flag.
Their null-input paths still perform the original parsed copy when requested.
Deletion calls the real base destructor before testing the allocation-release flag.
No host profile implementation replaces these calls.

The new tables at `0x006EC8A4` and `0x006F6804` retain thirteen entries each and readonly storage.
Four linker aliases bind shared entries directly to the existing methods, without wrappers or dynamic table initialization.
The writable fragment at `0x0071DBBC` retains fifteen startup pointers.
The object checks cover 164 pointer bytes and 41 original targets.
The fragment is not a complete recovered CRT startup list.

Original exports cover 2,050 instruction bytes and 717 instructions.
The local evidence is `.local/core/season-lifetime`, including `check-readable.ps1`.
Current C++ objects are not claimed to match original instruction bytes.
The existing initializer at `0x00581710` remains unchanged and retains its earlier exact evidence.

Native profile registration and destruction remain unexecuted.
Earlier short-name and integer tables still use the existing dynamic member-address initialization.
Full startup ordering and linked-game behavior remain unresolved.

## Curve math and native write boundary

Nine complete bodies recover the original `modf` chain and its error helpers.
The original spans total 884 instruction bytes.
These bodies use readable C++ with small x87 blocks for hardware operations and reserved exception flags.
They do not use host `modf`, `trunc`, or math-error substitutes.

| Original address | Behavior |
| --- | --- |
| `0x006C6A24` | Split a value into its integer and fractional parts, with the original control and error paths. |
| `0x006CD58B` | Round through the live x87 control word. |
| `0x006CD62A` | Classify infinities and quiet or signaling NaN bit patterns. |
| `0x006C75E6` | Copy the sign bit without changing the magnitude. |
| `0x006CCDCE` | Retain the quiet-NaN error path and errno behavior. |
| `0x006CCE82` | Retain masked errors, the actual exception-record call, and the original error callback path. |
| `0x006CD489` | Build the actual 32-byte math-error record and call the existing math-error handler. |
| `0x006CD539` | Search the original 27 operation-name records. |
| `0x006CD55E` | Preserve the original priority among error flags. |

The data check covers 362 original bytes, including 27 operation-name pointers.
The names retain readonly storage.
The operation records, control value, and default NaN retain writable storage.
The evidence remains in `.local/core/curve-math`.
The C++ objects are not claimed to match original instruction bytes.

The focused check covers nine result pairs, control restoration, raw NaN classification, sign copying, and error-flag priority.
Its x87 and SSE rounding modes deliberately differ.
SSE means Streaming SIMD Extensions.
The check restores both floating-point states.
An uncounted typed bridge calls the existing x87 integer converter and retains its 64-bit result.

The original entry at `0x006C5C40` consumes operands in ST0 and ST1, not two stack arguments.
An uncounted typed bridge preserves that interface for readable callers.
Its original `pow` kernel and private dependencies now have recovered source, as described next.
The bridge calls that source without a host power function.
The math-error exception paths remain unexecuted.

The native write boundary at `0x005CFD2C` binds to the actual RTS `fileWrite` import at `0x006E96B4`.
Its signature retains three arguments, a const source buffer, and the original enum result.
This readable boundary adds no recovered-body count.
The underlying native filesystem body remains unrecovered and unexecuted.

## Original power intrinsic and special cases

This batch adds ten complete original bodies with 1,357 instruction bytes.
LLVM decodes 482 instructions across their exact spans.
The three ordinary helpers use readable C++ with small x87 arithmetic blocks.
Seven private entries retain assembly because they share incoming registers, flags, floating-point operands, and an existing stack frame.

| Original address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0x006C5C40` | 25 | Consume the base in ST1 and exponent in ST0. |
| `0x006C5C62` | 467 | Retain the original power branches, control word, and special-case frame. |
| `0x006C5E35` | 40 | Classify integer parity through live x87 rounding and status flags. |
| `0x006CFE20` | 23 | Retain the binary error arguments and shared error-frame interior. |
| `0x006CFE80` | 21 | Calculate a power of two with the original x87 instruction sequence. |
| `0x006CFEC5` | 67 | Load finite values or construct the original extended special value. |
| `0x006CFF69` | 163 | Retain result classification, scaling, error dispatch, and control restoration. |
| `0x006D000C` | 304 | Handle the original infinite operands and unsupported output cases. |
| `0x006D013C` | 101 | Retain ordinary integer parity, including unordered comparison behavior. |
| `0x006C7A00` | 146 | Retain `_fpclass`, including the signaling-NaN load and denormal classes. |

The power kernel retains its 116-byte temporary frame and complete 108-byte x87 save area.
An unsupported special-case helper returns without an output write, as in the original.
The private load retains its original extended-bit construction and status flags.
No host `pow`, error callback, or replacement exception provider supplies this behavior.

The binary error entry branches nine bytes into the canonical unary error frame.
The private evidence checks the actual compiled prefix and relocation addend.
It also checks 153 relocated opcode bytes across the intrinsic wrapper, private parity, exp2, and special load.
The other compiled bodies do not claim byte identity with the original compiler output.

Eleven new data owners retain 86 original initialized bytes and their actual writable or readonly storage.
Existing owners supply the control state, infinity, default NaN, zero, and one.
The original underflow scale is zero and overflow scale is infinity, not guessed finite constants.
The evidence command is `& .local/core/pow-closure/check-evidence.ps1`.

The tire-wear caller now calls the original recovered intrinsic instead of the installed CRT implementation.
The exponential curve calls the intrinsic directly with its original extended-precision operands.
The ordinary double interface retains the typed bridge.
The focused check covers finite powers, signed zero, denormal classification, parity, signaling NaNs, and the original unordered comparisons.
It also covers special-case output preservation, underlying x87 stack values, and three restored control words.
The check saves and restores the full x87 state, SSE state, and real fast-mode owner.
Domain and pole cases use the original fast mode without a native error path.

The curve check exposed SSE rounding in the previous C++ evaluator.
The repaired evaluator uses x87 arithmetic with readable branch and callback control.
The unchanged check now covers uncached powers with different x87 and SSE rounding modes.
It also covers real cached callbacks and the original raw signaling-NaN plateau copy.

Unmasked exceptions, slow-mode domain errors, overflow, underflow, and complete curve initialization remain unchecked.
These checks do not prove complete game or Release runtime equivalence.

## Original scanner and input helpers

This batch adds fourteen original bodies with 4,058 instruction bytes and 1,456 decoded instructions.
The scanner uses readable C++ and actual stream, locale, descriptor, and floating-point helpers.
Only the register-based 64-bit shift retains a 31-byte assembly body.
An uncounted typed bridge preserves its EDX:EAX and CL inputs.

| Source group | Original addresses | Bodies | Original bytes |
| --- | --- | ---: | ---: |
| String entry and complete parser | `0x006C4AC9`, `0x006CB04B` | 2 | 2649 |
| Space, hexadecimal, get, unget, and skip helpers | `0x006C4CD1`, `0x006CBA70`, `0x006CBAA7`, `0x006CBAC1`, `0x006CBAD8` | 5 | 180 |
| Stream pushback and refill | `0x006CAB87`, `0x006D43E0` | 2 | 330 |
| Multibyte character and locale boundary | `0x006D6678`, `0x006D66D5` | 2 | 294 |
| Descriptor read and locked read | `0x006D44BC`, `0x006D4521` | 2 | 574 |
| Register-based shift | `0x006D67A0` | 1 | 31 |

The string entry writes only the four original stream fields and retains flag `0x49`.
The parser retains assignment suppression, field widths, legacy modifiers, integer wrapping, scansets, wide characters, and the actual floating-point dispatcher.
The two writable character-set owners retain eight exact original bytes.
Existing owners supply the character table, decimal point, locale state, floating-point entries, and descriptor records.
No host `scanf`, `strtol`, or multibyte conversion routine replaces the original bodies.

After EOF, the parser continues only for an immediate `%n`, not `%I64n`.
The wide integer `%n` store retains the original zero accumulator.
Pointer input treats the leading zero as a value rather than a `0x` prefix.
The parser retains the untouched stack word for an empty format and the unchecked search for a scanset's closing bracket.
These unsafe cases remain outside the runtime check.

The stream helpers retain readonly string pushback, EOF handling, allocation paths, descriptor flags, and buffer-size changes.
The descriptor reader retains native ReadFile errors, saved pipe bytes, Ctrl-Z handling, CRLF conversion, lookahead, and the real seek helper.
The locale boundary retains the original reader counter and lock behavior.
All native providers remain actual Windows APIs or canonical recovered functions.

The focused check covers integer widths, overflow, signs, hexadecimal and octal input, suppression, scansets, wide output, floating input, and pushback.
It also checks the original EOF rule and actual Boolean profile input, including default restoration and parsed-value updates.
The Boolean input setter has its own source file, separate from unrelated native initialization and destruction.
This split adds no recovered body and changes no callee.
The check restores actual locale owners, float entries, and both floating-point states.

The primary instruction, symbol, data, and shift-opcode evidence passes.
The command is `& .local/core/scanner/check-evidence.ps1`.
All eight production files and the focused check compile under MSVC Win32 with `/W4`.
Other locale-conversion cases, malformed scansets, and empty-format stack behavior remain unexecuted.
The C++ bodies do not claim original compiler instruction identity or complete runtime equivalence.

## Readable handle adoption and native scanner input

The existing `0x006D7C81` handle-adoption body now uses readable C++ instead of assembly.
This change adds no recovered body.
It retains the original mode bits, native file-type comparisons, allocation error, handle assignment, and unlock order.
The original 167-byte span and nine targets remain covered by the retained instruction-reference objects.
The current object contains one actual body and references all nine canonical targets.
The command is `& .local/core/descriptor-adopt-readable.ps1`.
The readable body does not claim original compiler instruction identity.

The existing native fixture now reads its binary temporary file through the recovered descriptor reader.
It also passes a real buffered stream to the original scanner.
A three-byte buffer forces CRLF lookahead through the actual seek helper.
The check covers integer and string input, consumed-character count, Ctrl-Z, EOF, guard bytes, and released descriptor locks.
An owned anonymous pipe covers saved lookahead bytes, split CRLF input, and the original broken-pipe result.
The handle-adoption check covers disk, pipe, mode bits, and native invalid-handle error mapping.
The actual close body deletes the temporary file and closes the pipe.
The fixture restores descriptor owners, error fields, and character-table state.

The Debug behavior check passes after the original-DLL import gate.
No original executable or DLL runs.
Character-device adoption, descriptor exhaustion, concurrent access, and unsupported code pages remain unchecked.

## Readable character classification and native conversion

The existing classifier at `0x006CBB7B` now uses readable C++ instead of assembly.
Its original span contains 117 bytes and 46 decoded instructions.
This change adds no recovered body.
The source retains the unsigned range check, EOF table entry, byte-wide lead flag, and one-byte or two-byte input.
It retains the original high-word output value before the real native helper writes its result.
A second native type word overwrites the mask argument's low word in the original stack layout.
The readable two-word output preserves this overlap without a new out-of-bounds store.
The current object references the canonical character table and locale-type helper.
The command is `& .local/core/character-classification/check.ps1`.

The existing native fixture covers all 257 direct table entries and packed single-byte classification.
It configures the actual writable locale owners for CP1252 and CP932 inputs.
The native helpers convert the accented byte and ideographic space through actual Windows APIs.
An inconsistent lead flag also covers the original two-result mask overwrite through the actual type helper.
The check covers null output, null input, short multibyte input, signed count rejection, error 42, output guards, and reader-counter restoration.
It restores the actual character-table pointer, lead flag, locale fields, multibyte width, and thread state.
No substitute provider or locale-initialization function enters the check.

The Debug behavior check and Release archive pass.
The original-DLL import gate passes before the own-source executable runs.
Locale initialization, concurrent locale changes, unsupported code pages, and complete scanner equivalence remain unchecked.

## Readable descriptor writers

The existing writer bodies at `0x006D3DAC` and `0x006D3E11` now use readable C++ instead of assembly.
Their complete original spans contain 496 bytes and 169 instructions.
This change adds no recovered body.
The source retains the descriptor guard, lock order, real native calls, append seek, and original error mapping.
It ignores append-seek failure, as the original does.

The text writer retains its 1,028-byte scratch buffer and 1,024-byte loop threshold.
An LF in the last position produces a 1,025-byte chunk before the limit check.
Volatile byte accesses retain the original input and output widths.
The inserted-CR count includes the final translated chunk even after a short or failed native write.
The source retains the signed received-count comparison and unsigned result wrapping.
It adds no short-write clamp or new input validation.

The existing owned-file fixture now covers the oversized chunk, CRLF conversion, and append mode through actual recovered functions.
A raw Windows read checks every translated byte and the appended tail.
A read-only duplicate handle covers the original access-denied error override.
An invalid descriptor retains its failure even when the byte count is zero.
The fixture closes its extra handle and restores the actual descriptor and error state.

The current-object proof covers both real bodies, eleven canonical targets, and both original Windows import names.
The command is `& .local/core/descriptor-write/check.ps1`.
The Debug behavior check, original-DLL import gate, and Release archive pass.
The retained assembly-reference objects do not prove opcode identity for the new C++ bodies.
Partial writes, failed append seeks, device Ctrl-Z handling, and concurrent descriptor changes remain unexecuted.

## Original bounded byte search

The original `memchr` body at `0x006C7500` now has a readable implementation in `src/core/comm_frame_search.cpp`.
Its complete span contains 165 instruction bytes.
The original low-byte conversion, unaligned prologue, aligned word probe, conditional reread, and bounded tail remain intact.
Volatile byte and word accesses retain the original read widths under optimization.
The canonical core string header declares this helper.
The recovered communication parser calls this actual body, not a host search replacement.

The ordinary input check covers all byte values across four alignments and bounded counts.
It also covers a zero count without an input read.
The complete source and current-object evidence passes in `.local/network/comm-frame-evidence.ps1`.
This body adds one to the core count, separate from the eight networking bodies in that batch.
The shared Debug check passes after the original-DLL import gate.
Unbounded or invalid memory inputs remain unchecked, as in the original contract.

## Readable stream flush

The existing flush bodies at `0x006D2F1C` and `0x006D2F4A` now use readable C++ instead of assembly.
Their complete original spans contain 138 bytes and 62 instructions.
This change adds no recovered body.
The source retains the signed wrapped buffer distance, output flags, error flag, and post-write buffer reload.
It retains the byte-sized commit test and the count read before its reset.
Both functions call their actual recovered descriptor dependencies.

The owned-file check covers buffered output, update-mode flag clearing, native commit, and input-buffer reset.
A read-only descriptor covers write failure and pointer reset without a later commit.
An empty buffer with an invalid descriptor covers commit failure and the unchanged native-error value.
The fixture closes its actual handles and restores shared state.

The command is `& .local/core/stream-flush/check.ps1`.
The original-byte, current-object owner, and canonical-call checks pass for Debug and Release.
The Debug behavior checks, original-DLL import gates, linked SafeSEH gate, and Release archive pass.
Concurrent buffer mutation, partial writes, and native commit failure on an otherwise valid descriptor remain unexecuted.

## Original buffered stream writer

The original `fwrite` pair now uses readable C++ in `src/core/crt_stream_write.cpp`.
The public body at `0x006C8B60` contains 47 bytes.
The locked body at `0x006C8B8F` contains 266 bytes.
Their complete original spans contain 313 bytes and 124 instructions.
These two bodies increase the core total to 463.

The public wrapper locks the actual stream before the size-times-count calculation.
The locked body retains the unsigned low-word product and zero-product return.
A wrapped nonzero product still returns the original requested item count after success.
The initial buffer-mode test reads the original flag word.
The loop retains its flag, capacity, count, and pointer read widths and positions.

Buffered copies call the actual alternate memory-move body.
The source reloads the remaining count and current pointer after that call.
Direct writes retain the original whole-buffer multiple and zero-capacity path.
Character writes retain signed byte input and the later signed capacity clamp.
Failure retains consumed-byte accounting, whole-item division, and the original error flag.
The source adds no size validation, count clamp, host stream, or host writer.

The existing owned-file fixture binds an eight-byte user buffer to a saved actual static stream.
It uses the actual stream lock and descriptor functions with the existing real heap and TLS producers.
The fixture covers buffered copies, buffer exhaustion, high bytes, zero capacity, wrapped counts, and access-denied errors.
A raw Windows read checks the buffered and direct output bytes.
The fixture restores the original stream record and lock pointer.
It deletes and frees only the extra lock that its actual lock producer allocates.

The evidence command is `& .local/core/stream-write/check.ps1`.
The proof covers both complete raw original spans, both C-declaration owners, seven original calls, and seven canonical compiled targets.
Both current archives contain one owner for each body.
Debug behavior checks and current Debug and Release object checks pass.
The original-DLL import gates, linked SafeSEH gate, and Release archive pass.
Partial native writes and concurrent stream mutation remain unchecked.

## Original stream opening and descriptor resizing

Seven new bodies cover 1,745 original instruction bytes and 599 instructions.
The core total is now 470, including ten application bodies.
The entries are `006C8B1C` (49 bytes), `006C8B4D` (19), and `006D3B74` (368) for stream opening.
`006D3CE4` (200 bytes) selects and locks an actual free stream.
`006D7752` (719 bytes) opens the native descriptor.
`006D90B4` (293 bytes) changes its length.
`006D9BED` (97 bytes) changes its text or binary mode.

These bodies use readable C++ and the existing real heap, TLS, stream, descriptor, and lock owners.
The length entry keeps a small shim for the original stack probe and its 4-KiB scratch buffer.
Its private C++ helper adds no body count.
Three mutable DWORD owners match twelve original zero/BSS bytes at `00F9F568`, `00F9F58C`, and `00F9F1FC`.
No host stream, heap, stack probe, placeholder callback, or native module replaces an original provider.

Stream selection retains the locked table rereads and exact 56-byte dynamic record allocation.
Mode parsing retains signed byte reads and the extra byte read after an invalid suffix.
An invalid suffix stops parsing but still opens the valid prefix.
Descriptor opening retains sharing, permissions, native error ordering, append flags, and default text mode.
The zero-count Ctrl-Z result from the text reader drives the original tail removal.

Length changes retain wrapped subtraction, binary zero writes, mode restoration, and final position restoration.
The zero-write growth loop remains unchanged.

The owned-file check opens eighteen real streams to reach the dynamic record producer.
It checks invalid suffixes, Ctrl-Z tail removal, automatic buffering, binary newlines, and delete-on-close cleanup.
It grows a file across the 4-KiB boundary, checks every zero byte, and checks shrink and position restoration.
It restores actual state and frees only test-created records and locks.
The original game executables and DLLs do not run.

`& .local/core/stream-open/check.ps1` checks complete raw spans, genuine calls, SDK bindings, unique owners, and BSS extents.
Current Debug and Release object proofs pass.
Release inlining retains separately defined genuine owners.
The Debug owned-file check, original-DLL import gates, six linked SafeSEH entries, and both archive builds pass.
Allocation failures, partial native writes, concurrent mutation, and Release runtime equivalence remain unchecked.

## Platform input startup and shutdown

Seven readable C++ bodies cover 1,025 original bytes and 301 instructions.
The core total is now 477, including ten application bodies.
The entries are `005D0950` (227 bytes), `005D0690` (48), and `005D1FF0` (174) for initialization, reset, and axis queries.
`005D1BA0` (325 bytes) selects the legacy driver or DirectInput path.
`005D1FA0` (69 bytes) shuts down the selected path.
The context methods at `005D24A0` (124 bytes) and `005D2520` (58 bytes) prepare and release devices.

The initializer proves sixteen DWORDs in each of eleven arrays.
All new mutable owners match 747 original zero/BSS bytes.
The source reuses the existing platform-active owner and actual PDevice method bindings.
The complete native context storage remains unresolved.
Its declaration supplies method signatures, not a guessed object extent or replacement device array.

The source retains ordered per-slot clears, compacted axis indices, wrapped center bounds, and post-calibration state writes.
Device loops retain unsigned bounds, the original 610-byte stride, and immediate count reads after each call.
Queries retain distinct NT request pointers and the partially initialized 108-byte legacy request.
The legacy query failure closes the actual device.
The option body preserves its original success-flag writes, including native failure paths.
Shutdown retains native release order and the actual interface-pointer clear.

The original DirectInput thunk binds `dinput.dll/DirectInputCreateA` through slot `006E9028`.
The installed SDK lacks its legacy import library.
A metadata-only import library retains that exact DLL and export name.
The linker alias maps the typed sixteen-byte stdcall import to this genuine IAT entry.
A link-only PE check proves the name and provider without a native call.
No original DLL or asset supplies the generated library.

`& .local/core/platform-startup/check.ps1` checks complete raw spans, current owners, real calls, state bytes, and native bindings.
Current Debug and Release proofs pass, including the real RTS device imports and DirectInput link metadata.
The shared Debug checks, original-DLL import gates, six linked SafeSEH entries, and both archive builds pass.
No fixture runs platform startup, drivers, DirectInput, device enumeration, calibration, or shutdown.
The later batches supply context storage, enumeration, and per-device helpers.
The axis-calibration provider and complete joystick format remain unresolved.

## Platform device metadata and lifetime

Four readable bodies cover 598 original bytes and 196 instructions.
The core total is now 481, including ten application bodies.
Calibration at `005D27B0` contains 192 bytes.
Axis enumeration at `005D2870` contains 176 bytes.
POV setup at `005D2920` contains 179 bytes, and release at `005D29E0` contains 51 bytes.
These bodies add no data owner or native context storage.

Calibration retains the captured occupancy masks, masked shift before the index bound, native callback, and ordered field writes.
Axis enumeration retains unsigned capacity checks and its DWORD, byte, pointer, and mask read order.
Four per-axis DWORD fields clear before the optional conversion.
An absent flag leaves the prior byte flag and scale value unchanged.
The conversion retains unsigned extension, an x87 64-bit integer load, and a direct 32-bit float store.
No host converter or intermediate double replaces these instructions.

POV setup retains the initial occupied mask and reserves four bits for each accepted control.
The original index limit, wrapped shifts, count stores, and final byte flag remain unchanged.
Release retains the captured interface pointer and reads its table again between native unacquire and release calls.
The source adds no null callback, substitute COM table, inferred device array, or host input provider.

The independent check covers 132 POV combinations and 33 enumeration cases in guarded ordinary buffers.
It checks all untouched bytes, wrapped bit positions, unsigned conversion, stale fields, and the rejected-capacity path.
It saves and restores the full x87 state.
It calls no native COM method, calibration path, device factory, or input service.

`& .local/core/platform-devices/check.ps1` checks all raw spans, unique current owners, calling conventions, return cleanup, and x87 widths.
Current Debug and Release object proofs pass.
The shared Debug checks and original-DLL import gates pass.
Native calibration and release, concurrent metadata mutation, invalid pointers, and Release runtime equivalence remain unchecked.

## Platform input enumeration and polling

Eight readable bodies cover 1366 original bytes and 500 instructions.
The core total is now 489, including ten application bodies.
Enumeration and configuration retain the actual COM slots, success tests, release conditions, and native property records.
The device GUID has one complete sixteen-byte read-only owner.
The complete joystick format now has its actual owner in the follow-up recovery described below.
The following batch supplies the context storage.
No inferred array or substitute interface supplies them.

Device initialization keeps the partially initialized forty-four-byte capability record and original field write order.
Polling keeps exact-zero success, the two acquire errors, and the ordered twenty-DWORD saved-state copy.
Context refresh keeps post-call count reads, the captured tick, and both native WinMM queries.
The no-device fallback writes four outputs regardless of the mask.
Axis output stores each selected sample before replacing minus-one with zero.

The guarded axis check covers starting indices, zero through sixteen axes, four masks, saved-state offsets, and sentinel samples.
It checks output guards and all unchanged device bytes without calling native COM or input services.
`& .local/core/platform-context/check.ps1` checks complete raw spans, current unique owners, calling conventions, return cleanup, and canonical targets.
It also checks the GUID bytes, actual WinMM binding, and complete context and format ownership.
Current Debug and Release object proofs pass.
The Debug archive, shared checks, original-DLL import gates, and six linked SafeSEH entries pass.
Native device paths, invalid pointers, concurrent mutation, and Release runtime equivalence remain unchecked.

## Input context lifetime, buttons, and effects

Fifteen complete bodies cover 868 original bytes and 317 instructions.
The core total is now 504, including ten application bodies.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005D2320` | 48 | Initialize the eight device tables, context table, count, and cached tick. |
| `005D2350` | 32 | Restore the context table and eight device tables in reverse order. |
| `005D1B70` | 10 | Initialize the actual global context. |
| `005D1B90` | 10 | Dispose the actual global context. |
| `005D1B80` | 12 | Register the actual disposal callback through the canonical exit provider. |
| `005D1B60` | 10 | Initialize the context and return the actual registration result. |
| `005D2600` | 112 | Combine device buttons and the original legacy joystick fallback. |
| `005D2AE0` | 176 | Decode selected button bytes and unmasked POV directions. |
| `005D20A0` | 140 | Retain direct input and both partially initialized driver requests. |
| `005D22E0` | 20 | Stop effects when direct input is enabled. |
| `005D2300` | 20 | Start effects when direct input is enabled. |
| `005D23F0` | 48 | Stop effects across the actual device records. |
| `005D2420` | 48 | Start effects across the actual device records. |
| `005D2E10` | 83 | Stop each present native effect through its actual table slot. |
| `005D2E70` | 99 | Start each present native effect with one iteration and zero flags. |

The constructor and disposer prove eight records with a 610-byte stride after the four-byte context table.
Count and tick fields follow those records at offsets `0x1314` and `0x1318`.
Two actual sixteen-byte WinMM records start at `0x131C` and `0x132C`.
The final button read reaches offset `0x1338`, and the native output records end at `0x133C`.
These producers and consumers prove the complete 4924-byte context owner at `00F5D508`.
The device callback also reaches the final DWORD that ends at offset `0x262`.

The new context definition contains the original writable loader-zero bytes, with four-byte alignment and no automatic native initializer.
Its extent does not come from the adjacent flag address.
The actual constructor writes only tables, count, and tick. It does not clear device or joystick state.
Disposal writes the context table first, then device tables backward, without native release calls or count clearing.
This batch left both virtual tables unresolved until their full owners were proven.
The later deleting-destructor recovery supplies their complete original entries without a substitute callback or host constructor.

Context loops retain their unsigned count reload after each device call.
The legacy button fallback reads the second joystick first and ignores the requested mask.
Button decoding captures the count and starting bit, then uses masked x86 shifts and the original high-bit byte tests.
POV decoding retains every unsigned boundary, invalid-angle behavior, wrapped output bit, and four-bit step.
The mask filters ordinary buttons but not POV directions.

Driver requests keep the actual four-byte NT input and output locations and the partially initialized 108-byte legacy request.
The recovered `005D20A0` routine returns button state, so its name now identifies that query rather than timer ticks.
The legacy operation writes only request word four before its native call and returns request word seven.
Its failure path still closes the actual device.
The NT failure path still returns the native output storage without a fabricated default.
No fixture runs either driver.

Effect methods capture a positive signed axis count and read each of four actual pointers before its native call.
They retain the original pointer order, stop slot eight, start slot seven, and native arguments.
Native calls do not change the captured per-device loop count.
The context loop instead reads its count again after each device method.
The source adds no native provider, count clamp, release, or safer failure path.

The independent button check covers 792 button cases and 1728 POV cases in guarded ordinary buffers.
It covers all button counts through 32, four masks, wrapped bit positions, every angle boundary, and unchanged record bytes.
It supplies no context table, effect interface, driver, or native callback.
`& .local/core/platform-lifetime/check.ps1` checks all raw spans, current unique owners, calling conventions, return cleanup, and canonical calls.
The layout proof checks the actual constructor, disposer, final device field, both native joystick records, and original loader-zero span.

Current Debug and Release object and archive proofs pass.
The shared Debug checks pass after the original-DLL import gates, including all 2520 new button cases.
All six actual linked SafeSEH entries pass.
Native lifetime, effects, input services, driver failures, invalid pointers, concurrent mutation, and Release runtime equivalence remain unchecked.

## Complete joystick format

The native descriptor at `0061BB00` specifies 44 object records, each with a sixteen-byte stride.
Its original object pointer names `0061B840`, so these fields prove the complete 704-byte table extent.
The descriptor also specifies an eighty-byte device state and retains its original flags and sizes.
The source uses the actual SDK layouts, with assertions for the 24-byte descriptor, sixteen-byte record, and eighty-byte state.

All eight axis records, four POV records, and 32 button records match the original bytes.
Twelve table pointers bind to eight complete native GUID owners, including the shared slider and POV GUIDs.
The descriptor pointer binds to the complete object table.
These ten owners cover 856 original data bytes and remain read-only, without a dynamic initializer.
The native configuration method now passes the address of this actual descriptor to its original format slot.
No host joystick descriptor or inferred record limit supplies the data.

`& .local/core/platform-format/check.ps1` checks every data byte after its thirteen actual pointer relocations.
It checks each relocation target, zero addend, archive owner, read-only section, and original descriptor-derived extent.
This data recovery adds no counted function body.
The later deleting-destructor and calibration recoveries supply the two input tables and the actual calibration provider.
No native input service runs during this check.

## Axis sample update

The complete sample-update body at `005D04D0` contains 444 original instruction bytes.
It supplies a real dependency of the remaining calibration entry at `005D0A40`.
The core total is now 505, including ten application bodies.
The new threshold owner at `006E9824` matches four original read-only bytes.

The source retains mapped-axis reads, captured extrema, signed comparisons, and wrapping integer differences.
It keeps the separate minimum reloads on the original crossed-zero branches.
The span comparison uses signed integer x87 operands and the original status-bit predicate.
The missing-input sentinel still follows that comparison.
No index clamp, host input provider, or replacement calibration supplies the data.

Small x87 sections retain the polynomial, its temporary float store, and the sample store before the curve-mask read.
The integer branches remain readable C++.
The source retains the original wrapped magnitude comparison, optional inversion, unordered predicates, and signed clamp results.
Shared one, zero, and minus-one constants use their existing canonical owners.

The focused check covers 25 literal cases across sixteen axis slots and three x87 precision settings.
It checks all eleven arrays and the curve mask after each of the 1200 calls.
It covers missing input, narrow and crossed-zero spans, signed extremes, coefficient evaluation, input limits, inversion, infinity, and NaN.
At 24-bit precision, `2/10` rounds to the stored threshold before comparison.
The higher precision settings retain a result below that float threshold.
The fixture keeps both native outcomes and restores every changed array, mask, and all 108 x87 state bytes.

The private evidence is in `.local/core/platform-axis`.
Its `check-sample.ps1` checks all 444 raw bytes at 145 Ghidra and LLVM boundaries.
It checks the current C-declaration body, unique archive owner, canonical fields, x87 widths, predicates, and polynomial store order.
Current Debug and Release static checks pass.
The shared Debug recovery and pixel checks pass after the original-DLL import checks.

The calibration body appears in the next recovery section.
Input virtual tables, hardware services, and driver paths remain unresolved or unexecuted.
No original binary or native input service runs during these checks.

## Axis calibration entry

The actual entry at `005D0A40` adds one complete 649-byte body.
The core total is now 506, including ten application bodies.
The entry uses the existing sixteen-slot input arrays and actual sample-update body at `005D04D0`.
Its new read-only margin owner at `006F85A0` contains the original eight bytes for `0.02`.

The body retains native x87 operations because live extended values cross the original conversion calls.
A host double model changes intermediate precision.
The source retains the actual stack layout, float stores, status-bit predicates, and conversion results.
Three emitted instruction pairs retain the original alternate encoding for doubling ST0.
The source adds no replacement input service or host calibration model.

The original integer differences wrap before signed conversion.
The low and high bounds retain the two-percent margin, added half, and truncating conversion.
The polynomial retains its original denominator limit and coefficient stores.
Derivative comparisons either clear the curve bit or select the original linear fallback and adjust one boundary.
Both return paths call the actual sample-update body.
No new bounds guard, zero correction, or safer failure path changes those operations.

The focused check covers nine literal records, sixteen axis slots, and three x87 precision settings.
Its 432 calls cover centered, asymmetric, degenerate, inverted, negative, and missing-input cases.
It checks both bounds, every coefficient, the sample, the selected curve bit, and all untouched array slots.
It restores all eleven arrays, the curve mask, and the complete 108-byte x87 state.
It runs no driver, native input interface, or hardware callback.

The private `check-calibration.ps1` compares all 649 bytes after 47 actual operand relocations.
It checks all 176 Ghidra and LLVM instruction boundaries, the calling convention, unique archive owner, and actual initializer dependency.
It also checks the complete margin bytes and both canonical sample-update and conversion call targets.
Current Debug and Release checks pass.
The shared Debug recovery and pixel checks pass after their original-DLL import checks, including all six linked SafeSEH entries.

Native device setup, effects, driver failures, invalid indices, and Release runtime equivalence remain unchecked.
The complete game remains unrecovered. No original executable or DLL ran.

## Input deleting destructors and complete tables

Two complete deleting destructors add 62 original bytes and 23 instructions.
The core total is now 508, including ten application bodies.
`005D3120` restores the device table, optionally deletes the object, and returns its original pointer.
`005D3140` calls the actual context disposer before the same flag-controlled delete and pointer return.
Both inspect only flag bit zero and retain the four-byte stack cleanup.

The source uses the existing ECX-based fastcall representation with an unused EDX argument.
This representation binds the original thiscall entry without an extra wrapper or dynamic table initializer.
Both delete paths call the canonical `00401CF0` body and retain its actual RTS memory boundary.
No host allocator, synthetic release, null guard, or safer failure path replaces the original operations.

The constructor at `005D2320` installs two distinct tables at `006F85C8` and `006F85CC`.
Their original DWORDs name the context and device deleting destructors, respectively.
The next owner at `006F85D0` is an eight-byte constant, not another virtual entry.
The actual QWORD comparison at `005D365A` proves that owner independently of symbol spacing.
Together, these producers and consumers prove both complete one-entry tables, covering eight read-only bytes.

The private `platform-delete/check.ps1` checks all original bytes and Ghidra and LLVM instruction boundaries.
It checks the current return cleanup, canonical calls, unique archive owners, complete table relocations, and read-only storage.
It also checks the native constructor operands and the adjacent QWORD comparison.
The deleting graph remains unexecuted because it retains the actual RTS allocator dependency.
No original executable or DLL runs during these static checks.

## Foreground callback and task-state exchange

Eight complete bodies add 740 original bytes and 222 instructions.
The core total is now 516, including ten application bodies.
The background-counter read reuses the existing networking provider at `005F7CB0`.
The earlier nine-body count included that provider twice.
The actual foreground callback now supplies one of the three original game callbacks in the main startup chain.
The other two callbacks remain unresolved.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0057E070` | 100 | Initialize game states, register the interrupt, load series, run the session, and retain cleanup order. |
| `0057E0E0` | 171 | Prepare the foreground view and wait on actual task-state snapshots. |
| `005F8B10` | 34 | Initialize all 64 packed state registrations. |
| `005F8B50` | 48 | Store the name, read callback, release callback, and inactive byte. |
| `005F8B80` | 41 | Clear one registration with its distinct native text owner. |
| `005F8BB0` | 247 | Wait for background progress, acquire snapshots, and record native cycle durations. |
| `005F8CB0` | 87 | Release snapshots, clear their pointers, and retain captured registration indices. |
| `005F79F0` | 12 | Read the actual pending-action pointer and return the native Boolean result. |

The initializer starts at `00F7235C`, advances by thirteen bytes, and stops at `00F7269C`.
Its name field precedes that cursor by four bytes.
This loop proves 64 complete records and the 832-byte owner at `00F72358`.
Each packed record contains three DWORDs and one byte, without invented alignment padding.
Registration retains unchecked 32-bit index arithmetic. No new capacity guard changes the native behavior.

The acquire loop reads each request index and argument before its callback.
It reloads the index after that callback before it marks a registration active.
The release loop instead captures its index before the callback and clears that original registration afterward.
Its callback runs only when both the callback and state pointers are nonzero.
It then clears the request pointer, even when no callback runs.

Each request spans twelve bytes, as the native argument read, output-pointer address, and loop stride establish.
The foreground caller passes one such request at `00D47DB4` and reads its pointer at `00D47DB8`.
The source captures the initial state pointer across the state-transition call.
Later iterations reload that pointer only after the actual release, action service, and acquire sequence.
Each iteration captures the state value once before the zero and seven checks.

Acquisition retains the single captured `Sleep` pointer, signed wait comparison, wrapped increment, and actual background-lock providers.
It reads the native cycle counter before snapshot callbacks and again after the previous-duration stores.
Both duration owners retain their separate low and high DWORD reads and writes.
The optional output uses that same low-then-high order.

Twelve complete owners add 905 bytes, including the registry, request, counters, duration pairs, flag, and four native texts.
Every owner retains its original writable protection and initial bytes.
The two `Unregistered` texts and two `FG` texts remain separate owners.
No automatic constructor registers callbacks or runs native game startup.
The foreground view remains a genuine unsized external declaration until its full storage owner is proven.

The focused registry check makes 129 calls to the actual initializer, registration, and removal bodies.
It covers all 64 indices, compares every registry byte, and restores all 832 original bytes.
It calls no state provider, lock, timer, renderer, or game callback.
The private `game-foreground/check.ps1` checks all raw spans, Ghidra and LLVM boundaries, current signatures, archive owners, and canonical calls.
It also checks the native record loop, complete data owners, captured indices, and Release callback and state reloads.

The Debug and Release proofs pass, including genuine Release inlining and the final background-enable tail.
The shared Debug checks pass after the original-DLL import checks, including the registry and integer-only renderer mapper checks.
The complete game-state, view, session, interrupt, and snapshot callback graphs remain unexecuted.
Invalid indices, arbitrary aliasing, concurrent mutation, and full-game runtime behavior remain unchecked.

## Background game callback and task control

Eight complete bodies add 492 original bytes and 147 LLVM instructions.
Ghidra combines the waiting prefix and control-word store into one instruction, for 146 Ghidra instructions.
The core total is now 524, including ten application bodies.
Two of the three original game callbacks now have source bodies.
Their unresolved game dependencies still prevent a complete executable.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0055CEF0` | 357 | Run background updates with the original task gates, context conditions, call order, and cleanup. |
| `005F7C80` | 11 | Read the actual foreground-running field. |
| `005F7C20` | 19 | Query the actual clock-smash signal. |
| `005F7C40` | 12 | Clear that signal through the existing native initializer. |
| `005F8F5C` | 19 | Compare the volatile signal with minus one and return zero or one. |
| `005F7FF0` | 12 | Read the expected wake-cycle low and high DWORDs. |
| `005676F0` | 20 | Read the x87 control word with the native waiting instruction. |
| `00567704` | 42 | Reset the x87 state and install the masked rounding and precision fields. |

The callback checks server activity, foreground activity, and the game phase in their original order.
It resets the x87 state only when the control word differs from `077F`.
It captures the expected wake time before the update queue and clock-smash service.
The two context conditions retain all five separate volatile pointer reads.
The first object provider also runs twice, once before each actual method.
Cleanup retains the minus-one index, zero phase, and final stack-usage call.

The signal and wake helpers reuse the complete existing task owners.
No new storage substitutes for the game context, queue, callback pointer, or stack-usage texts.
Those symbols remain unresolved external declarations.
The two method-only types declare native thiscall interfaces without a storage owner or a claimed object extent.
The server callback's complete 672-byte export supplies the evidence for its later source recovery.

The two control bodies match all 62 native instruction bytes in both builds.
The focused check covers five signal patterns, a two-DWORD wake value, and 64 rounding/precision inputs.
The x87 returns reserved control bit six as one, so the expected readback includes that bit.
The check restores all changed task fields and the complete 108-byte x87 state.
It calls no game callback, queue, session, or original DLL.

The private `game-workers/check.ps1` checks all eight raw spans, complete boundaries, typed signatures, canonical dependencies, and unique archive owners.
It also checks five compiled context references, both object-provider calls, exact x87 bytes, and absent definitions for unproven game storage.
Debug and Release proofs pass.
Both gated Debug checks pass, and all six actual SafeSEH entries remain present.
The complete background worker, concurrent task behavior, and full-game execution remain unchecked.

## Shared resource-release providers

The two existing bodies at `005D3E60` and `005D3E90` now serve their graphics callers without duplicate graphics bodies.
Each native body spans 27 bytes and retains its distinct entry address.
Both bodies capture one volatile DWORD read, apply the wrapped decrement, store it once, and branch on the captured signed result.
The previous Debug source instead read the field again after the store.
The deleting call still uses virtual slot zero, the original object pointer, and flag one.
These corrections add no recovered bodies to the core count.

The state-explicit series helpers now use names without binary addresses.
They remain shared source helpers, not additional recovered entry points.
The actual series entry names and callers remain unchanged.

## Server game callback and context walks

Eight complete bodies add 884 original bytes and 254 instructions.
The core total is now 532, including ten application bodies.
All three original game callbacks now have source bodies.
Their unresolved game providers and storage still prevent a complete game executable.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00546F80` | 672 | Run the server session, phase dispatch, context cleanup, and view lifetime. |
| `00544DE0` | 58 | Visit actual state contexts through the original callback argument. |
| `00544E20` | 58 | Visit actual active socket contexts through the original callback argument. |
| `00544D50` | 48 | Copy all 38 DWORD options with the original forward-copy behavior. |
| `00544E60` | 6 | Read the actual server phase DWORD. |
| `00544E70` | 20 | Clear the phase counter before the phase store. |
| `00547230` | 11 | Store one in the native server-active DWORD. |
| `00547240` | 11 | Clear the actual server counter DWORD. |

The outer loop retains the foreground and background gates.
The inner loop retains separate context reads, the control-word check, view startup, and conditional discovery updates.
Its unsigned four-case phase switch preserves the original range gate and all four table targets.
Cleanup reads the phase twice for its signed range check.
The state drain resets its local context to null after every server sleep.
The final active-context walk still runs after a failed channel setup.

The local options block contains 38 DWORDs, but the native caller initializes only its first DWORD to one.
The source does not zero the remaining native stack contents.
The actual copy provider uses `__movsd`, not a host copy with different overlap rules.
Its destination retains wrapped index arithmetic, the 1004-byte stride, and the native offset `30`.
The channel preparation uses the same stride and native offset `C8`.
Neither operation invents a record count or a fixed backing array.

The complete 27-DWORD statistics clear remains in the callback.
Its target, the server records, phase fields, context pointer, session storage, flags, and texts remain genuine external views.
No new data owner claims their unproven full extents.
The existing networking providers supply context acquisition, indexing, state queries, enumeration, close, and release.
The existing background helpers supply the real task and x87 operations.

The focused empty-context check calls both actual visitors with a null callback and no eligible contexts.
It restores all 215 changed flag and state bytes afterward.
It supplies no callback, socket, allocator, session, or game provider.
Nonempty callback walks remain unchecked at runtime.

The private `game-server/check.ps1` checks all raw spans, Ghidra and LLVM boundaries, typed arguments, zero cleanup, canonical dependencies, and unique archive owners.
It also checks the complete four-target switch, forward options copy, native clear span, partially initialized options, and absent storage substitutes.
The selected export for `00547250` follows a tail into an existing provider.
That discontiguous listing is supporting evidence only and adds no recovered body here.
Debug and Release proofs pass, and both gated Debug checks pass.
The complete server callback, phase providers, session state, concurrent behavior, and game runtime remain unrun.

## Server context updates and reports

Nine complete core bodies add 793 original bytes and 259 instructions.
Two networking dispatch entries add another 27 bytes and eight instructions.
The core total is now 541, including ten application bodies.
Four complete writable format strings add 43 original bytes, without alignment padding.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00546860` | 337 | Read the actual context report, select the channel label, and write the real game queue. |
| `00547270` | 221 | Apply both acceptance gates, start or close the context, and mark the original view index. |
| `00509AB0` | 64 | Check the phase, repeated counter reads, and actual model flag. |
| `00509B00` | 48 | Check the phase and both native counter reads without a model call. |
| `00539850` | 7 | Read the model byte at offset `127C` through the actual thiscall interface. |
| `00544E90` | 6 | Read the existing server phase-counter DWORD. |
| `00544C20` | 37 | Store the context state through the native 1004-byte record stride. |
| `00625F00` | 38 | Increment the view sequence and store it through the native 796-byte stride. |
| `004FABC0` | 35 | Call the real imported queue writer only when its actual pointer is nonnull. |

The acceptance gates retain their complete four-target native phase switches.
The model gate reuses the existing physics owner at `00538AB0`, without a duplicate function or global pointer.
The method-only model type claims no backing object extent.
The phase count, record state, view sequence, and view records remain external views with no substitute storage.

The socket update captures the original context index before the first state query.
It retains both state queries and both short-circuit acceptance sequences.
Each x87 result reaches an actual binary32 store before the next call.
The session receives the context, both rounded floats, and the original socket pointer.
The mode flag reload occurs after the view callback, and the view marker receives the captured index, not the context pointer.

The report path retains all three context-index calls and both record-pointer reads.
Its unbounded native scan retains the original 32-bit countdown and length condition.
The zero-prefix case still passes the suffix string, which the initial decompiler output omitted.
The nonzero prefix receives signed-byte extension.
The source preserves all four native buffer sizes, the 127-byte copy, and the explicit final zero byte.
It adds no new length guard or host formatter.

The complete writable strings at `0074C87C`, `0074C890`, `00722324`, and `0072231C` retain their original terminators and exact bytes.
The real queue boundary remains the imported `messageQueue::write` method.
The private proof resolves thunk `005CFEB8` through the native PE import directory and checks its exact DLL and decorated symbol.
That binding is not a recovered RTS method or a simulated queue.

The private `server-context-updates/check.ps1` checks the raw bodies and complete Ghidra/LLVM instruction boundaries.
It also checks typed ABI, unique archive owners, exact dispatch bytes, current rounding stores, complete format owners, and canonical dependencies.
Release inlines the report writer and model flag in their callers.
The proof checks those actual inlined operations and their separate archive owners.
Debug and Release static proofs pass.
The server contexts, queue writer, view records, model callbacks, and native runtime graph remain unrun.

## Server socket-close caller

The complete body at `00547250` adds 22 original bytes and six instructions.
The core total is now 542, including ten application bodies.
It obtains the actual context socket through canonical networking entry `005C2E30`.
Its final jump enters the separate networking dispatcher at `005C3600`.
The readable source calls that actual provider and adds no substitute socket storage or close callback.

Ghidra originally combined this caller and the separate dispatcher into one discontiguous function.
The corrected boundaries retain the 22-byte caller and the complete 56-byte dispatcher as separate functions.
The original larger listing remains supporting evidence, not an additional source-body count.

The extended `server-context-updates/check.ps1` checks all twelve entries, including both networking parameter dispatchers.
Its complete original spans total 842 bytes and 273 instructions.
It also checks the corrected caller boundary, typed arguments, current provider bindings, and unique archive ownership.
The native context-close callback and its device providers remain unrun.

## Server phase orchestration and context visitors

Fourteen complete bodies add 1077 original instruction bytes and 371 instructions.
The core total is now 556, including ten application bodies.
This batch adds no global data owner.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00545760` | 217 | Run phase-one context updates and the original 48-model mask walk. |
| `00546200` | 161 | Run phase-two gates, session advancement, model closure, and the final context walk. |
| `00546720` | 41 | Run phase-three context updates and its conditional second walk. |
| `00545710` | 67 | Process phase-one transfers or disconnect the original state-three/four model. |
| `00545CD0` | 67 | Process phase-two transfers before the repeated phase check. |
| `00545E60` | 30 | Call the actual phase-two tail provider for state two. |
| `00546650` | 54 | Process transfers and clear received packets for state two. |
| `00546690` | 143 | Prepare and enqueue the original phase-three packet with both availability checks. |
| `00544D80` | 86 | Close the context, reload its model after the reason query, then release and clear it. |
| `00544D20` | 33 | Read the actual record state through the original 1004-byte stride. |
| `00509990` | 11 | Retain the discarded phase query before the native session-index read. |
| `005099D0` | 6 | Read the actual unaligned session-count DWORD. |
| `0056E680` | 37 | Initialize only the original session bytes, DWORDs, and eight-DWORD span. |
| `005A7210` | 124 | Coordinate the actual transfer queries and dispatch without changing their partial stack words. |

The first phase retains all three possible calls to the canonical physics model getter.
It reads the native flags at offsets `59A` and `1182` and checks the two model-mask words through the original record stride.
It preserves the context iterator's final pointer instead of replacing that pointer with an inferred found flag.
The second phase retains both phase reads, both conditional counter reads, and the canonical race getter.
Session-index increment and session-count decrement retain wrapped DWORD arithmetic.

The visitors retain the original signed state gates and repeated phase checks after transfer callbacks.
The phase-three tail checks send availability twice, with the actual preparation callback between those checks.
Its local packet contains sixteen bytes, without zero initialization.
Only the native header bits and sequence DWORD change before the original one-slot enqueue.
The discarded context-index call remains before the record-state getter's separate index call.

The session initializer retains BYTE stores at offsets zero and `20`, plus DWORD stores at `40` and `67`.
Its forward intrinsic clears eight DWORDs from offset `44`, then clears the WORD at `64` and BYTE at `66`.
It does not clear the remaining session bytes or claim a new complete session-storage extent.
The three session/count views remain unsized external declarations.

The transfer coordinator retains its complete 124-byte native body with five canonical call relocations.
The actual query writes only one byte into a local DWORD, while the coordinator forwards the whole DWORD.
The source therefore retains the original upper three stack bytes and both original output-pointer locations.
It does not replace those words with zero-extended identifiers or new temporary objects.
The four actual networking query/reason providers have their own source entries and counts.

The private `server-phases/check.ps1` checks every raw byte, complete Ghidra/LLVM boundary, typed ABI, canonical call, and unique archive owner.
It also checks the full transfer island, model-loop bounds, repeated reads, packet initialization limits, and sparse session stores.
Debug and Release static proofs pass.
The phase-specific update helpers, model release, session advancement, and transfer acceptance/dispatch remain genuine unresolved providers.
The native phase, session, model, transfer-callback, and packet graphs remain unrun.

## Server response service

Eight complete bodies add 914 original instruction bytes and 308 instructions.
The evidence is in the private `core/server-phase-service` exports and `check.ps1`.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005A81B0` | 89 | Clear the native service span and clamp its response percentage. |
| `005A8420` | 92 | Check model range, context validity, context state, and the native eligibility byte. |
| `005A8480` | 151 | Record a response, compute the x87 threshold, and call the actual completion method. |
| `005A8520` | 40 | Report both native error codes before clearing the service pointer. |
| `005A8550` | 104 | Check response eligibility and preserve the original error-store order. |
| `005A85C0` | 262 | Poll the actual service method, process timeouts, and send pending model packets. |
| `005A86D0` | 133 | Build the native text packet and broadcast it to state-two contexts. |
| `005A8760` | 43 | Format a nonzero error code and broadcast the result. |

The initializer clears 148 DWORDs, not a complete inferred service object.
The service base `00E0BEF0` and percentage base `00751AC4` remain genuine unsized external views.
The original initializer call now uses its response-service name instead of the earlier clock label.
The only new complete data owner is the readonly four-byte margin at `006F3FE8`, with bits `38D1B717`.
The scale, constant one, and model records reuse their existing canonical owners.

Response arithmetic retains the original x87 widths and counter-store order before signed integer conversion.
The completion method receives the original response word, with only its low byte replaced by the threshold result.
The actual virtual slots retain their receiver, stack arguments, and return widths.
The poll method writes the native local error word; the caller does not initialize that word.

Both model walks retain 48 entries and ten-byte service records.
The timeout walk reloads the service pointer after every entry.
The normal walk reloads record flags after callbacks and reads the model context after scanning the packet text.
The broadcaster retains its 84-byte stack packet, eighty-byte copy, final text terminator, and per-context byte scan.
No new bound, zero-filled packet, model storage, or callback table replaces native behavior.

Debug and Release static checks pass for complete raw spans, typed unique bodies, canonical dependencies, and original data bytes.
Compiled output retains the x87 sequence and actual callback arguments; Release can inline the separately defined broadcaster and close operation.
The response, callback, and broadcast paths remain unrun because their complete native state dependencies remain unresolved.

## Server status packets

Twelve complete bodies add 2,428 original instruction bytes and 784 instructions.
The private `core/server-status-packets` exports and `check.ps1` contain the address and byte evidence.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00544EB0` | 468 | Build and send a server status packet with the actual phase and model fields. |
| `00545090` | 350 | Build the phase-three packet with separate model-time conversions. |
| `005451F0` | 146 | Check pending data, elapsed model time, and the actual record state before sending. |
| `00545290` | 115 | Send the pending packet and clear its original record flag. |
| `00545310` | 308 | Select an eligible model through the native age comparison and send its existing packet. |
| `00545470` | 348 | Send view data or native error text and retain the timeout check. |
| `005455D0` | 317 | Run phase-one context states, received sequence checks, and the original session transfer. |
| `00545D20` | 320 | Run the phase-two tail with model updates, record counters, and error reporting. |
| `00544BB0` | 6 | Read the original server-mode DWORD. |
| `00544BE0` | 6 | Read the original sequence DWORD. |
| `00546530` | 34 | Clear the pending packet flag through the actual context index. |
| `0061CDF0` | 10 | Add the original error-code offset with DWORD wrapping. |

The packet builders retain sixteen-byte local packets without zero initialization.
Only the original BYTE, WORD, DWORD, FLOAT, and DOUBLE fields receive writes.
Both model-present paths call the actual time provider twice.
They store the first result as FLOAT and the second as DOUBLE before the context-index call.
They then reload the DOUBLE through x87 and store it into the original record field.
The local packet tail remains uninitialized.

The model selector reuses the canonical enabled-model iterator.
It reads the model context, recipient mask, timestamp, and existing packet at their native offsets.
The first age rounds its integer difference and quotient to FLOAT.
The second age rounds only its integer difference before the extended x87 comparison.
The original status-word mask retains equal and unordered behavior.
The recipient mask changes only after the actual enqueue call.

The pending sender and selector define a BYTE result for their actual callers, without inventing values for unused upper return bytes.
The phase-one context keeps both receive-loop queries, repeated sequence reads, and the separate availability check before its final packet.
Both transfer queries retain their full native return words, while these three call sites consume only AL.
The phase-two tail keeps wrapped DWORD counter arithmetic and the original order of mode, readiness, and phase queries.
View-transfer error output remains a native BYTE, not a zero-filled DWORD.
The view code retains its second pending query after either transfer branch.
Its formatter uses the existing native formatter graph, including its unresolved empty-string views.

The packet code reuses the canonical record, session, mode, queue, model, and constant-five views.
The packet-value view at `00BE1010` remains undefined and unsized.
No complete storage extent, callback table, replacement queue, or new global owner enters this batch.
The original clear-receive thunk at `00545460` transfers directly to the canonical `005C2FB0` provider.
That thunk has separate static address evidence and no additional recovered-body count.

Debug and Release static checks pass for complete raw spans, typed unique bodies, dependencies, sparse packets, and x87 widths.
Release can inline the separately defined selector, pending clear, and error-code addition.
The native view, model, packet, and transfer paths remain unrun.

## Server packet reception and session queries

Fourteen complete bodies add 1,870 original instruction bytes and 585 instructions.
The private `core/server-receive-phase` exports and `check.ps1` record the address, byte, ABI, and dependency evidence.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005458A0` | 1050 | Receive phase-two packets, retain state changes, and assemble extended packets. |
| `00545840` | 83 | Select the actual auxiliary model decoder and model receiver. |
| `00546500` | 34 | Set the context record's pending packet flag. |
| `005463B0` | 293 | Format each pending message and send it to its first matching context. |
| `00625CF0` | 60 | Take the native pending message list through its three state gates. |
| `00546170` | 138 | Check race completion through the session flag and actual context states. |
| `00509A70` | 55 | Clear the pending transition flag after the native tick threshold. |
| `005464E0` | 28 | Save the server count, select phase three, and set its count. |
| `00544EA0` | 10 | Write the original phase count. |
| `005099A0` | 11 | Read the native session mode after the phase query. |
| `005099B0` | 19 | Read the signed session mode WORD with its eight-byte stride. |
| `00509A20` | 39 | Return the native extended x87 quotient of signed ticks and task rate. |
| `0056E2B0` | 36 | Query three native mode flags and return the complete zero-or-one DWORD. |
| `00539840` | 14 | Read a model status session flag through its actual member receiver. |

The receive body retains its repeated packet-type queries and native queue reads.
Its sixteen-byte packet and following 256-byte scratch buffer share the original relative layout, without zero initialization.
Extended reception copies all four header DWORDs before reading the additional slots.
The signed session extraction keeps the original DWORD read, shift, WORD sign extension, and arithmetic shift.
The session query precedes that read.

Both model decoder calls use the canonical auxiliary array and the original task-rate bits.
The later model query reloads the packet field after decoding.
The actual decoder and receiver methods remain unresolved member providers, not replacement callbacks.
The receive dispatcher has separate evidence for all four original jump-table targets.

The time provider stores signed ticks as DOUBLE before querying the task rate.
Its division result stays extended in ST(0), without a C++ DOUBLE return conversion.
Existing callers retain their separate native FLOAT and DOUBLE conversions.
Only this small arithmetic boundary uses its exact register-level body.

The message code retains its two native formatting calls, unbounded terminator scan, and first-match behavior.
Its only new data owner is the complete seven-byte writable format at `0074C874`.
Message storage, mode flags, and pending state remain genuine unsized external views.
These paths have static checks only; no original game code ran.

## Server transfer acceptance policy

The complete policy at `005A7290` adds one core body with 330 original instruction bytes and 131 native instructions.
Its source is `game_server_transfer_accept.cpp`.
The two actual network acceptance setters close the policy's receive-state dependency.
This graph adds no data owner or runtime fixture.

The policy reads the complete identifier DWORD before it selects the low byte.
Its third native argument is unused.
The source retains every one of the 256 identifier outcomes.
Indexed cases use the actual wrapped context index and `0x3EC` stride.
Their destination at `BE127C` uses the existing unsized `game_server_records_00be11a7` view plus `0xD5`.
The separate `BEBE4A` destination uses the existing unsized reset view plus four.

The acceptance setter stores the payload pointer before the accepted byte.
The rejection setter stores only the rejection byte.
Both setters retain the captured context pointer in EAX.
The policy preserves its upper 24 bits and changes only AL after those calls.
Its canonical declaration therefore returns a full DWORD.
The existing native transfer coordinator continues to consume only AL.

Identifier `0x0C` performs no setter call and returns the complete value one.
Identifiers `0x43` and `0x44` set the rejection flag but retain a true policy result.
Default cases, including `0xD3`, set the rejection flag and clear only the low result byte.
The source adds no new length or identifier guard.

The private evidence directory is `.local/network/transfer-accept`.
The native policy's physical span contains 608 bytes.
It contains 330 instruction bytes, a 52-byte target table, a 212-byte selector map, and fourteen alignment bytes.
The first two alignment bytes encode `MOV EDI,EDI`, and the remaining twelve bytes are NOPs.
Those control and alignment bytes do not count as instructions or new global owners.

The complete written Ghidra exports and native LLVM byte checks cover the policy and both setters.
The export launcher returns exit code one after the script's completion marker.
The current proof compares all 256 compiled selector outcomes with the complete native map.
It also checks typed signatures, full current instruction bytes, native store widths, view addends, and the coordinator's AL use.
Private Debug and Release compilations and static proofs pass.
The final shared Debug and Release archives pass the complete acceptance proof.

The destination views remain unsized and undefined.
The actual context, transfer, queue, and callback paths remain unrun.

## Session selection and timed updates

Twenty complete bodies add 1,712 original instruction bytes and 523 instructions.
The private `core/server-session-transition` exports and `check.ps1` record complete native spans, typed callers, and current object evidence.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00509630` | 603 | Select a session, reset model state, copy native packets, and retain recursive session skipping. |
| `00509890` | 223 | Finish eligible phases, unlink active model records, reset auxiliary records, and end the bank session. |
| `005462B0` | 254 | Run a single update or the native cycle-budget loop. |
| `005467E0` | 60 | Set the phase count and shift all 48 auxiliary tick pairs. |
| `00509BD0` | 27 | Store the model mode and reset each context timestamp. |
| `00509A00` | 19 | Read the signed session lap WORD with the native eight-byte stride. |
| `00509A50` | 12 | Increment the original tick DWORD with wrapping. |
| `00509A60` | 11 | Read that DWORD after the native phase query. |
| `00544C50` | 32 | Change context record state three to state two. |
| `00544C70` | 114 | Clear both timestamp words and reset two arrays of 48 model words. |
| `00544CF0` | 48 | Store the original negative-five timestamp as two ordered DWORDs. |
| `00509B60` | 102 | Query the actual race flag, virtual lap-record provider, and canonical lap count. |
| `0053D5F0` | 20 | Copy one race flag byte and return the actual output pointer. |
| `005A0B20` | 56 | Shift two auxiliary counters through the canonical ten-bit conversion. |
| `0054B3C0` | 28 | Initialize the model packet prefix and call its real remaining field initializer. |
| `00547EE0` | 52 | Clear four header words, set the packet type, and retain the masked model field. |
| `00592DB0` | 10 | Return the native model packet view at offset `1493`. |
| `0055AB00` | 6 | Read the selected model DWORD. |
| `00538AD0` | 6 | Read the simulation interface pointer. |
| `00562F70` | 29 | Return the model interface with wrapped stride `15B8`. |

Session selection reuses both canonical 48-record arrays and the existing auxiliary initializer.
It retains the signed task-rate conversion, FLOAT stores, and native reciprocal calculation.
Its local packet contains 26 DWORDs without extra initialization.
The forward copy retains all 104 bytes from the actual constructor call.
Both recipient words receive the original zero stores before the later all-one stores.

The virtual model initializer retains its actual receiver and subsequent cursor reloads.
The scale bits and output pointer stay captured across the configuration query.
The multiplier converts a signed 64-bit integer to FLOAT before the actual track-length call.
The output flag store remains between the first and second native multiplications.
The special-session byte at `00C7E77C` uses the actual bank view plus offset `995C`, without another state owner.

The context reset retains its first index query and both repeated queries for every model.
The tick-pair method reloads the second field before it stores the first result.
The model-mode query reuses the existing lap-count body at `005443C0`.
The timing gate reuses the existing default-model query at `00502460`.
Neither existing function receives another body count or replacement implementation.

The timed loop converts signed CPU-cycle bits to DOUBLE before the task-rate query.
It divides through x87, multiplies the actual factor, and calls the canonical truncation body without an extra DOUBLE store.
Its elapsed values use wrapped unsigned 64-bit arithmetic.
The stop comparison adds the latest interval twice, as the original code does.
A zero budget skips the loop, without a new signed-positive guard.

Two complete readonly doubles at `006ED6D0` and `006F54C8` add sixteen data bytes.
All model interfaces, the bank, the session engine, and other unproven state remain genuine external views.
The following batch recovers the field initializer and interface updates.
The later track-update batch recovers the track entry bodies, with their deeper providers still external.
The later session-step batch recovers the step provider.
Debug and Release static checks cover full spans, typed owners, canonical dependencies, native operand widths, and arithmetic order.
No session, timing loop, model callback, original executable, or original DLL ran for this batch.

## Static profile table correction

The existing thirteen-slot name and integer profile tables now contain static native method relocations.
They retain all 104 bytes at `006EF59C` and `006EC710`, with the original readonly protection.
The old helper calls emitted writable zero storage and runtime table initializers.
The correction uses the established fastcall alias pattern and names the existing member bodies directly.
It adds no wrapper body, function count, data owner, or startup simulation.

The private `core/profile-static-tables/check.ps1` checks all 26 original targets and all 22 complete member aliases.
It also checks readonly current storage, exact extents, unique canonical methods, and the absence of emitted initializer code.
Both Debug and Release object checks pass.

## Session defaults and bank cleanup

Twelve complete bodies add 903 original instruction bytes and 339 instructions.
The private `.local/core/session-providers` exports and `check.ps1` contain the native spans and current object checks.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0054B410` | 125 | Store eleven model values, four packed values, six scalar values, and the final zero DWORD. |
| `0056E7B0` | 91 | Decide whether to skip a session from signed limits, lap WORDs, raw time bits, and ordered x87 comparisons. |
| `00578610` | 25 | Clear the bank index, external counter, external flag, and special-session byte. |
| `00578630` | 206 | Release the captured link range, reload the active group, and unlink the remaining list. |
| `00577EE0` | 184 | Release a link payload, unlink both object chains, and release both reference-counted objects. |
| `00577860` | 51 | Release child payloads recursively, with the sibling pointer captured before each callback. |
| `00578550` | 16 | Return a link to the actual pool descriptor inside the bank view. |
| `00577AD0` | 16 | Return a payload to its separate native pool descriptor. |
| `00538AC0` | 6 | Read the session interface pointer. |
| `00538AF0` | 14 | Read an indexed interface through the actual table pointer. |
| `00538CC0` | 95 | Call the four interfaces, then 26 indexed interfaces, before the final mode and session queries. |
| `00538D20` | 74 | Call the 26 indexed interfaces, then the four interfaces in reverse order. |

The packet initializer rounds each native provider result to a stored float.
The following batch recovers the eight value providers and their typed x87 return boundaries.
The skip decision retains two separate time-field reads and ordered x87 comparisons against the canonical zero constant.
It retains the raw `4913A800` comparison, signed session limit, and original lap WORD reads.

Bank cleanup captures its range before callbacks and reloads the active index after those callbacks.
Its list operations retain each pre-store pointer capture and post-store reload.
Both reference counts use wrapped DWORD subtraction and a signed result comparison before the real deleting callback.
The two pool descriptors use offsets `9974` and `9980` within the existing bank view.
This batch adds no complete state owner or substitute pool.

The static checks compare every original instruction with raw bytes and complete Ghidra exports.
They also check full current objects, typed signatures, unique archive owners, callbacks, float stores, and list-field order.
Debug and Release checks pass.
The actual callbacks, payloads, model banks, and session paths remain unrun.

## Native packet-value providers

Eight complete bodies add 428 original instruction bytes and 120 instructions.
The private `.local/core/session-providers/check-values.ps1` checks the complete exports, raw bytes, and current objects.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `005486A0` | 154 | Decode the indexed field, return the native sentinel, or divide through the signed DWORD divisor. |
| `00548C50` | 57 | Decode one two-bit value from the packed byte and scale it through x87. |
| `00548910` | 32 | Decode the upper two bits of the first packet WORD. |
| `00548960` | 29 | Decode bits twelve and thirteen of the second packet WORD. |
| `005487F0` | 33 | Decode the upper two bits of the second packet WORD. |
| `00548360` | 39 | Decode and scale the six-bit field in the fourth packet DWORD. |
| `005488B0` | 42 | Decode and scale bits six and seven of that DWORD. |
| `00548850` | 42 | Decode and scale bits eight and nine of that DWORD. |

The source retains WORD reads, DWORD reads, wrapped index arithmetic, and the processor's five-bit shift-count mask.
The indexed decoder reads the descriptor flag before the packet word, shift word, and mask word.
Its numerator converts the unsigned field through a signed 64-bit integer with a zero high DWORD.
Its divisor retains signed DWORD interpretation, including wrapped decrement and zero-divisor behavior.
The descriptor table remains an unsized external view because its complete extent remains unproven.

The final x87 instructions leave the result in `ST(0)` without an extra FLOAT or DOUBLE store.
The MSVC inline-assembly return convention requires no C++ return expression here.
A local warning directive documents that deliberate convention, not a missing function body.
The actual caller retains the native float store and its rounding point.
Debug and Release object checks reject extra floating stores, changed conversion widths, and host floating-point arithmetic.

Three complete readonly scalars add twelve bytes at `006F49D0`, `006F5834`, and `006EA4A0`.
Their bytes match the native one-third, one-sixty-third, and two constants.
The fresh Ghidra reference audit records 96 direct reads, all through four-byte x87 operands in readonly memory.
Both configurations pass the complete body, scalar, calling-convention, and unique-owner checks.
No packet provider, session path, original executable, or original DLL ran for this batch.

## Session step and model providers

Fourteen complete bodies add 1,962 original instruction bytes and 640 instructions.
Private exports and `.local/core/session-step/check.ps1` record the evidence and checks.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `00545E80` | 1,114 | Advance auxiliary records and models, sort the active list, write packets, and update interfaces. |
| `00551800` | 118 | Handle the pending background update and initialize both selected auxiliary records. |
| `004F60C0` | 201 | Detach a bank model and unlink its embedded circular-list links. |
| `00433CB0` | 198 | Select the special copy path or replace, attach, and activate the actual model object. |
| `00578F20` | 85 | Clear the bank object's flag and conditionally unlink its secondary chain. |
| `00578E60` | 18 | Store and return the indexed bank object. |
| `0055AB10` | 18 | Compare the selected model with the supplied index. |
| `00538B20` | 6 | Read the background interface pointer. |
| `00433610` | 67 | Load a missing model type and copy its pointer into the other type slots. |
| `00434780` | 33 | Select the model state's active or inactive value pair. |
| `0053B550` | 15 | Mark the model byte and return its index. |
| `0053B560` | 18 | Store the supplied model flag byte. |
| `00546840` | 30 | Select the simulation tick source from the phase and signed phase count. |
| `005A13F0` | 41 | Return the auxiliary-state pointer or null, with an AL-only result. |

The step body contains 749 bytes at `00545E80` and a 365-byte tail at `00538EC0`.
Ghidra assigns both ranges to one function.
The unconditional jump at `00546168` enters that tail, which has no separate function entry.
The source helpers divide this body for readability; they add no recovered function count.

The list stores links four bytes inside each model record.
Sorting retains the live x87 minimum, ordered comparisons, original pointer captures, and global-head reload.
The callback tail stores time as DOUBLE before comparing each interface's DOUBLE deadline.
It queries each receiver again before its callback and retains both original callback-group orders.
The state query's other two native callers also consume only AL.

Model replacement retains wrapped reference counts, the signed deletion condition, and the actual deleting callback.
The corrected copy declaration returns the native DWORD result; its existing caller still ignores that result.
Bank detach and list unlink retain pointer reloads after potentially overlapping stores.
No new storage owner, callback substitute, model table, or session engine enters this batch.
The selected packet object uses offset `993C` within the existing bank view, not another global owner.

The source reuses the canonical model record, damage, time, auxiliary initializer, and iteration providers.
The deeper engine, model creation, track backends, and unproven storage extents remain genuinely unresolved.
The following batch recovers the packet writer and further model providers.
Both builds pass complete native-byte, Ghidra, current-object, typed-owner, x87, and callback-order checks.
The current-object check includes helper bodies, cold blocks, and Debug runtime-check metadata.
The existing session, packet-value, and readonly profile-table checks also pass in both configurations.
No model path, session callback, original executable, or original DLL ran for this batch.

## Session model updates and damage events

Six complete bodies add 1,693 original instruction bytes and 540 instructions.
The private `.local/core/session-track` exports and `check-models.ps1` record the evidence.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `004F5FA0` | 273 | Insert the model into the ordered circular list and conditionally activate its bank object. |
| `00578EC0` | 83 | Link the bank object into its secondary chain, set its flag, and return the native result. |
| `004FACC0` | 266 | Update one overdue model's timestamp and context mask, then reset the scan delay. |
| `005490F0` | 409 | Process both sides of each damage event and recycle events in the native phase. |
| `0054B0D0` | 432 | Store four damage flags and five component values, then refresh the actual bank object. |
| `00577CB0` | 230 | Calculate extended minima and update the original linked value records. |

List insertion retains the captured forward link, the backward-link reload, and the head reload after stores.
Its native comparison uses only x87 condition bit C0, so unordered values retain the original branch behavior.
Activation reloads the bank object before its final flag store.
Its result is the object address, or the selected-model result when the object is absent.

The model scan retains wrapped DWORD subtraction and signed delay checks.
It rounds elapsed ticks to FLOAT before dividing through the separately converted task rate.
The context callbacks retain their actual providers and the model-pointer reloads after calls.
The scan cursor, delay, threshold, and complete model storage remain unsized external views.

Damage events reuse the canonical model, damage, snapshot, restore, and condition providers.
The event processor captures each model before callbacks and reloads the second participant afterward.
Recycling retains the captured free-list head, ordered stores, and the native 32-DWORD clear.
The larger damage-event provider at `00549290` remains genuinely unresolved.

The packet writer reloads its input flag byte for each component before the corresponding pointer load and output store.
Five component updates retain the native clamp comparison and the non-popping FLOAT store.
The refresh body retains both live extended minima, its FLOAT locals, and the original record traversal.
Its full 77-instruction map includes operands and branch destinations in both configurations.
The compiler uses three shorter zero-displacement encodings without changing those instructions.

The existing snapshot provider now returns its native destination pointer and uses the original forward 26-DWORD copy.
This correction adds no function or storage count.
Its existing check also checks that return value.
Both shared configurations pass the full native-byte, current-object, typed-owner, list, and x87 checks.
No actual model list, bank object, damage event, original executable, or original DLL runs for this batch.

## Track updates and controller dispatch

Thirteen complete bodies add 1,912 original instruction bytes and 576 instructions.
The private `.local/core/track-updates` exports and `check.ps1` record the complete evidence.

| Address | Original bytes | Recovered behavior |
| --- | ---: | --- |
| `0050F010` | 373 | Update input and timers, then run both native model passes and clear the original flags. |
| `0050F1C0` | 275 | Initialize track targets, prepare models, link the native timers, and reset controllers. |
| `0050F2E0` | 525 | Advance track rows, calculate the native average and target, and release pending objects. |
| `0050F4F0` | 1 | Return from the actual empty track callback. |
| `0050F500` | 52 | Dispatch a timer and its children when the unchecked unsigned period divides the current tick. |
| `00509230` | 38 | Select a controller update from the wrapped model-index and tick calculation. |
| `0052BE50` | 39 | Select a model update from its wrapped tick or original override byte. |
| `005AF840` | 75 | Poll input and call the selected native callback before clearing the input state. |
| `0050D710` | 110 | Release fifteen pending slots and three captured object pointers in native order. |
| `004018D0` | 213 | Assign the actual controller view and call its first method for each enabled model. |
| `0045AE20` | 71 | Select the native configuration and pass the raw target bits to its actual writer. |
| `0045AE70` | 69 | Select that configuration and read its native target count. |
| `0045AEC0` | 71 | Select that configuration and write its native target count. |

The dispatcher retains unsigned division, the original callback arguments, and model-pointer reloads after calls.
It captures the controller pointer before the tick query, as the native body requires.
The two update gates retain DWORD wraparound and their original low-bit masks.
The timer dispatcher retains recursive child calls and the post-call sibling reload.
No zero-period guard replaces the native division behavior.

Track initialization retains one configuration query and the original non-popping FLOAT store before the second FLOAT store.
It uses the canonical extended-to-integer helper when it initializes the existing timer link.
The three target accessors retain the server/background selection order, configuration callback, and subsequent DWORD flag read.
Controller assignment retains the selected-model comparison before the race-mode query and the controller reload after its store.

The average fragment keeps its accumulator in extended x87 precision across the complete row loop.
It retains FLOAT row stores, non-popping stores before comparisons, NaN branches, and the final FLOAT average store.
The target calculation retains signed integer conversions, the uncapped next-count argument, and the capped blend-count argument.
No host floating-point reduction or extra DOUBLE rounding enters the source.

The object checks cover all native bytes, Ghidra boundaries, current code sections, helpers, and Debug runtime-check metadata.
They compare the executed floating-point paths, including mutually exclusive conversion branches and the shared accumulator pop.
Release can inline the average fragment and both integer gates without a new recovered-body count.
The private and shared Debug and Release checks pass.

This batch adds no data owner, replacement controller, input table, timer tree, or runtime fixture.
The actual controller objects, callback tables, track rows, scalar views, and other unproven storage remain unsized external views.
This stage retained unresolved model, input, configuration, and release providers.
The next batch supplies the target-access and pending-release graph.
No native track path, model callback, original executable, or original DLL runs for this batch.

## Track target providers and pending-object release

Sixteen complete bodies add 761 original instruction bytes and 264 instructions.
The source supplies the actual dependencies of the earlier target accessors and pending-object release dispatcher.
All sixteen bodies use C++ without assembly or host replacement providers.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `0055A680` | 6 | Return the native background configuration address. |
| `005954C0` | 6 | Read the native track count. |
| `005954D0` | 68 | Search track names with the canonical locale-aware comparison. |
| `00595520` | 34 | Return a track row or the native fallback address. |
| `00595830` | 25 | Search the 128 native mapping entries. |
| `00459380` | 31 | Map a track name through its canonical index and target map. |
| `00459060` | 26 | Select a bank count from its signed mode. |
| `004593A0` | 59 | Resolve a signed bank index and write its actual output slot. |
| `00459100` | 50 | Read the resolved row's target count. |
| `00459240` | 52 | Mark the bank and write the raw target DWORD. |
| `00459280` | 52 | Mark the bank and write the raw count DWORD. |
| `0045AD40` | 41 | Remap and write a bounded target entry. |
| `0045AD70` | 39 | Remap and read a bounded count entry. |
| `0045ADA0` | 41 | Remap and write a bounded count entry. |
| `0050D780` | 89 | Release every nonzero pointer in the selected pending row. |
| `00583AA0` | 142 | Unlink an active object and prepend it to the actual free list. |

The track-name search reloads its signed count after each comparison callback.
Invalid name indices use the original fallback address, rather than an empty host string or an early failure.
The bank methods pass the incoming index slot as the resolver output and reload that slot before the unaligned row-pointer read.
The setters capture the raw input DWORD before they mark the bank and write the row.
The outer accessors retain both unused native arguments and caller-owned stack cleanup.

Pending-row selection uses the signed comparison against thirteen and wrapped address arithmetic.
The two row paths retain their actual twenty- and thirty-seven-pointer limits.
Each nonzero pointer returns to the native pool before its pending slot becomes zero.
Pool release retains wrapped count subtraction, head and tail updates, and the previous-pointer reload after its neighboring store.
It writes the object marker before it reads the free-list head and prepends the object.
No host allocator, list container, null guard, or safety limit changes these native paths.

The private evidence is in `.local/core/track-providers`.
The current-object proof checks every raw PE byte, Ghidra instruction boundary, complete code section, typed ABI, and native stack cleanup.
It also checks signed gates, native dependency identities, input-slot aliases, raw stores, and pool-pointer reloads.
Private and shared Debug and Release builds and static checks pass.

This batch adds zero storage owners.
The configuration rows, fallback address, target bank, mapping table, pending rows, and pool anchors remain unsized undefined views.
Instruction operands prove their accesses, not complete object extents.
This stage leaves the model and input providers unresolved. Native target and release paths remain unrun.

## Session input parser and command selection

Six complete bodies add 1,158 original instruction bytes and 378 instructions.
They supply the actual input dependencies of the track dispatcher.
The shared command-selection and native-scan fragments add no recovered function count.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `005AF890` | 653 | Parse the native input buffer and select its command. |
| `005AEE00` | 270 | Match or report the existing command token. |
| `005AF0D0` | 141 | Append the native status suffix, report the input, and clear its state. |
| `0057AF40` | 29 | Compare the input record's raw DWORD with `0x3F800000`. |
| `005AEF10` | 59 | Append an error with forward DWORD and BYTE copies. |
| `005CFF54` | 6 | Retain the actual `getToken` import jump. |

The parser reuses the canonical scanner, bounded copy, locale conversion, formatter, and server report bodies.
It retains the four-float limit, native string-length comparison, string-row end address, and wrapped counters.
A stop token bypasses the argument-count stores before command selection.
The two native float operations remain an x87 FLOAT load and FLOAT store, rather than a raw DWORD copy.
This distinction retains their floating-point exception and NaN behavior.

Command selection captures each pattern byte before its two signed locale calls.
It retains empty-pattern acceptance, first-match selection, the longest-prefix rule, and the original substitution threshold.
The status path retains each suffix's DWORD or BYTE width and its load order around the input scan.
The error path retains forward DWORD copies before its BYTE tail, including the original overlap behavior.
The scans retain the processor's maximum unsigned repeat count without an added safety limit.
No host tokenizer, parser, string helper, or error-buffer guard replaces these paths.

The six-byte import body jumps through the actual `rts.dll` symbol `?getToken@@YAPADPBDPADPAPAD@Z`.
The private proof checks its complete opcode span and original import slot at `006E9704`.
This body recovers the import boundary, not the DLL's tokenization implementation.
The current-object proof also checks all native PE bytes, Ghidra boundaries, code sections, typed definitions, and calling conventions.
Private and shared Debug and Release builds and static checks pass.

This batch adds zero storage owners or runtime fixtures.
The command table, input buffers, counts, scalar records, suffixes, and text literals remain genuine unsized undefined views.
The game does not run, and native input paths remain unrun.

## Model preparation and damage packet state

Ten complete bodies add 2,300 original instruction bytes and 524 instructions.
The existing session preparation body at `004FACC0` remains unchanged.
The new model initializer occupies its own source file.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `00529C70` | 1339 | Prepare the model fields, damage state, weights, and history. |
| `005A1730` | 11 | Set the model state to eleven. |
| `00539880` | 7 | Return the existing row address. |
| `0053A580` | 14 | Read the indexed rank DWORD. |
| `0053A590` | 84 | Search the 48 native rows with their actual key and index widths. |
| `0052B4C0` | 86 | Reset eight child records and the trailing flags. |
| `00547F90` | 14 | Extract the six-bit damage state. |
| `0052E4E0` | 241 | Capture model damage and dispatch the native packet. |
| `004F6E10` | 113 | Sample the native random value with the original rejection loop. |
| `004F74B0` | 391 | Reset the sampled weights and select the native scale. |

The initializer retains the ordered DWORD and BYTE stores, callback boundary, and mutable field reloads.
Its reciprocal uses the extended accumulator, not the rounded FLOAT history value.
The weight path also retains its extended delta across three FLOAT stores.
The native six-entry case table occupies another 24 bytes, outside the counted instruction span.
The optimized current table retains the same six-way mapping.

The sampler retains all 113 native bytes after relocation to the actual canonical providers and state views.
Its comparisons retain the original status-word masks, partial-register results, rejection branches, and extended ST0 return.
No host random function, FLOAT-return adapter, or artificial iteration limit replaces this path.

The damage path captures its event before the session queries and reloads the request after the damage callback.
It retains the first packed-word write and the later phase update in their native order.
Four forward DWORD loads copy the damage payload into the actual 24-byte packet.
The code reuses the canonical random, session, interface, damage, and condition providers.

The private evidence is in `.local/core/model-prepare`.
The static proof checks raw PE bytes, Ghidra boundaries, complete current code sections, typed definitions, and stack cleanup.
It also checks all x87 operation widths, ordered optimized model stores, exact sampler bytes, and complete case metadata.
Private and shared Debug and Release builds and static proofs pass.
The existing track-update and session-model proof pairs also pass.

This batch adds zero storage owners or runtime fixtures.
The model, weight, key, scalar, and history views remain unsized undefined declarations.
At this stage, providers `00547FA0`, `0053EED0`, and `004F6E90` remain genuinely unresolved.
Their complete exports support the call evidence but add no recovered-body count at this stage.
The native model, damage, callback, and random paths remain unrun.

## Damage reception and weighted event selection

Eleven complete bodies add 1,429 original instruction bytes and 436 instructions.
They recover the actual damage receiver and event-selection dependencies of the model initializer.
The weight finalizer at `004F6E90` remains unresolved at this stage.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `0053EED0` | 328 | Validate the session packet, update its model, and notify the session interface. |
| `0054B3E0` | 38 | Copy four forward DWORDs and initialize the remaining packet fields. |
| `0053B530` | 15 | Clear the indexed session flag byte. |
| `00547FA0` | 866 | Build weighted event candidates, select one, and update the packed damage word. |
| `00547F50` | 14 | Read the override bit without a byte-return conversion. |
| `00548310` | 19 | Compare the six-bit value with its complete mask. |
| `00548790` | 45 | Decode the gated component into extended ST0. |
| `005489B0` | 22 | Read the indexed mask bit and retain the native upper EAX bytes. |
| `00548B90` | 25 | Extract the indexed WORD pair with the native shift count. |
| `00548BF0` | 27 | Extract the indexed pair from the other packed WORD. |
| `00548CE0` | 30 | Read the paired flag and retain the native upper EAX bytes. |

The receiver reloads its incoming packet slot after the sequence query.
It retains the signed 28-bit session comparison and the unsigned phase comparison.
The prefix comparison uses the original four-DWORD repeated comparison, with an early exit for an equal payload.
The expanded packet occupies 26 DWORDs and copies forward into the canonical model owner.
Context and local index reloads remain after their original callbacks and flag stores.
The two race-mode queries remain distinct, and the virtual callback retains its full pointer result.

The selector retains all 35 candidate stores, including repeated candidates that establish the native weights.
Its comparison fragment consumes each extended result without an intermediate FLOAT store.
The native status-word mask rejects equal, less, and unordered comparisons.
The random path uses the canonical generator, integer multiply, native conversion, and signed index clamps.
Two small instruction fragments retain the incoming mode-slot write and the component's incoming argument-slot write before `FILD`.
The final event update retains the two separate flags and six-bit masked store.

The private evidence is in `.local/core/model-damage-receive` and `.local/core/model-damage-adjust`.
The proofs check raw PE bytes, Ghidra boundaries, complete current code sections, typed owners, and stack cleanup.
They also check the complete comparison stream, weighted stores, branch alternatives, partial-register results, canonical providers, and incoming argument slots.
Private and shared Debug and Release builds and static proofs pass.
The existing model-preparation, session-model, session-provider, packet-value, and session-step proof pairs also pass.

This batch adds zero storage owners or runtime fixtures.
The comparison threshold remains an unsized undefined view, and the model storage reuses its existing canonical owner.
Native packet reception, model callbacks, weighted selection, and random paths remain unrun.

## Extended model-weight response

Four complete bodies add 932 native bytes and 220 instructions.
They supply the finalizer used by `004F74B0` and three actual binding, blend, and sample callers.
The finalizer contains 152 x87 operations, including their native FLOAT loads and stores.
The three callers add seven x87 operations.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `004F6E90` | 799 | Update the extended model-weight response. |
| `004F6E00` | 14 | Bind the raw model pointer and update the response. |
| `004F71B0` | 76 | Store the raw blend bits, apply the native bounds, and update the response. |
| `004F7650` | 43 | Sample three reverse table entries and update the response. |

The source retains extended accumulators across stores to `118`, `130`, and the later response fields.
Two raw DWORD locals represent the original eight-byte FLOAT scratch area without an extra floating-point conversion.
The selected-model branch retains its two initial target reads and pointer comparison.
The first mode value remains a capture before its subsequent floating-point operations.
The second mode read remains after the first store to `130`.
The source reuses canonical target, selected-model, scalar, and mode declarations.

Six conditions retain the parity result of the original `TEST AH,5`.
The C++ condition compares the C0 and C2 bits without a host floating-point comparison.
It retains the native behavior for unordered values as well as ordinary comparisons.
The final clamp retains its non-popping comparison and conditional stack replacement.
No host arithmetic expression, DOUBLE temporary, extra FLOAT store, or new callback replaces the native operation stream.

The blend setter stores the incoming argument bits between its first comparison and its status-word read.
Its lower and upper bounds retain their different unordered-value behavior.
The secondary sampler reads exactly `00748550`, `0074854C`, and `00748548` in that order.
Each sample remains extended until the native stack pop.
These reads reuse the existing table anchor without a new extent claim.

The private evidence and complete exports are in `.local/core/model-weight-response`.
The current proof checks every native PE byte, Ghidra boundary, complete compiled code section, typed owner, and stack cleanup.
It compares all 152 operations and operands, including exact global addresses and mapped scratch slots.
It also compares their static traces for all 512 combinations of the nine branch decisions.
The parity predicate check covers all 65,536 status-word values without an original binary execution.
Private and shared Debug and Release compilations and static proofs pass.
The model-preparation, damage-reception, and weighted-selection regression pairs also pass.

This batch adds zero storage owners or runtime fixtures.
Eighteen response-scale views remain unsized undefined declarations.
These operand accesses do not prove complete object extents.
The finalizer closes a function dependency, not the remaining model-state ownership gaps.
Native weight response and complete model preparation remain unrun.

## Model-weight construction and timed updates

Four complete bodies add 1,076 native bytes and 244 instructions.
They supply the original weight constructor, timed random updates, raw mean setter, and baseline getter.
These four bodies bring the core total to 715, including the ten application bodies.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `004F7200` | 676 | Update five random timers and their filtered weight fields. |
| `004F7680` | 13 | Store the original mean bits. |
| `004F7690` | 32 | Return an indexed baseline or zero in extended ST0. |
| `004F76B0` | 355 | Copy the names and initialize the original weight fields. |

The update retains 95 x87 operations and ten actual random-provider calls.
The task rate reaches its original signed integer conversion before the FLOAT step store.
Each timer retains its non-popping FLOAT store before the extended comparison.
The first filter retains its extended value across the store to `154` before the multiplication by field `19C`.
The speed path captures the owner before its preceding filter store and reads the speed afterward.
Its absolute value clears the original sign bit before the FLOAT load.

Five conditions retain the parity result of `TEST AH,41` (hexadecimal).
The C++ conditions compare C0 and C3 without a host floating-point comparison.
The speed clamp retains its separate `4100` mask and raw FLOAT-one store.
The normal and uniform providers reuse their existing recovered bodies.
The update adds no host random generator, timer limit, or FLOAT-return adapter.

The constructor captures its owner and first text pointer before the first bounded copy.
It reads the second text pointer after that copy and the identity after the second copy.
It retains all fifteen ordered triples and thirteen forward baseline DWORD copies.
The target store precedes the ordered scalar initialization, including the native `124`, `11C`, and `120` order.
The getter retains all 32 native opcode bytes after its single canonical relocation.
Its signed bounds reject indices outside zero through twelve, with both exits in extended ST0.

Private evidence and complete exports are in `.local/core/model-weight-update`.
The static proofs check complete PE bytes, Ghidra boundaries, current code sections, typed owners, and stack cleanup.
They compare all update operations and operands across all 64 branch combinations, including random calls and owner captures.
They also compare the timer predicate for all 65,536 status-word values.
The constructor checks include late incoming-slot reads, canonical bounded copies, and ordered field loops.
Private Debug and Release compilations and static proofs pass.
Shared Debug and Release builds and archive proofs pass.
The existing weight-response, model-preparation, damage-reception, and weighted-selection regression pairs also pass.

This batch adds zero data owners or runtime fixtures.
The speed scale at `006F3E28` remains an unsized undefined view.
The constructor does not establish ownership of an entire weight object or its baseline table.
Native construction, random updates, callbacks, and complete model preparation remain unrun.

## Model-weight configuration

Four more complete bodies add 607 native bytes and 174 instructions.
They supply the actual configuration caller and its getters, plus the component setter.
The core total is 719 bodies, including the ten application bodies.

| Address | Bytes | Recovered behavior |
| --- | ---: | --- |
| `004F7820` | 500 | Read fifteen mean and spread pairs, store their triples, and update the response. |
| `004F7A20` | 43 | Store the converted mean, raw mean, and raw spread, then update the response. |
| `004FEBE0` | 32 | Return the indexed configuration mean or one in extended ST0. |
| `004FEC30` | 32 | Return the indexed configuration spread or zero in extended ST0. |

The configuration caller captures its source once before the first getter.
Each mean reaches a non-popping FLOAT store and then the duplicate popping store.
The spread reaches its middle field only after both mean stores.
A C++ loop retains all fifteen original pairs and their 12-byte output stride.
The actual finalizer runs after the last spread store.

Both getters retain all 32 native opcode bytes after their canonical relocations.
Their signed bounds reject negative indices and indices of fifteen or greater.
The source retains the unaligned `11D` and `159` offsets without a configuration-object extent claim.
Both getters return extended ST0 with the original four-byte stack cleanup.

The component setter retains wrapped index multiplication without a new range guard.
Its first mean store passes through the original x87 load and pop.
It then reloads the incoming raw mean before the duplicate store and the raw spread before the middle store.
This distinction retains the native conversion and alias-sensitive argument order.

Private evidence and complete exports are in `.local/core/model-weight-configuration`.
The proofs check all 607 native bytes, full current code sections, typed owners, and stack cleanup.
They also check the 64 exact getter bytes and all fifteen original call pairs and 45 FLOAT stores.
The late incoming-slot loads and wrapped component address retain their original order.
Private Debug and Release compilations and static proofs pass.
Shared Debug and Release builds and archive proofs pass.
The existing weight-response, model-preparation, damage-reception, and weighted-selection regression pairs also pass.

This batch adds zero data owners or runtime fixtures.
The eight construction, update, and configuration bodies add 1,683 native bytes, 418 instructions, and 148 x87 operations.
An independent source review of all eight bodies found no fidelity fault.
Native configuration reads, random updates, object construction, and complete model preparation remain unrun.

## Model track-finish provider

One complete body at `0052B520` adds 1,038 native bytes and 264 instructions.
It supplies `SessionTrackModel::finish_0052b520`, which the existing track dispatcher already calls.
The core total is 720 bodies, including the ten application bodies.
The source contains 149 x87 operations and nineteen status-word reads.

The disabled-model gate precedes all field stores and child calls.
The initial snapshots retain their actual read and write order.
Eight child updates use receivers from offset `13C3`, with stride `5D` (hexadecimal).
At that checkpoint, the complete 2,880-byte child export at `00530110` remained evidence only and added no recovered-body count.
Its actual implementation remains an explicit dependency, not a replacement callback.

Six raw DWORD locals represent the original 24-byte scratch area.
The operation mapping accounts for the native pushes before stores to that area.
The first absolute-value operation clears the sign bit after the original FLOAT store.
The maximum-selection paths retain their extended values and original unordered-value behavior.

Three real virtual callbacks retain offsets `40`, `48`, and `4C` (hexadecimal).
Their arguments retain the model pointer, row index, and two distinct output addresses in native order.
The first extended callback result reaches its original FLOAT store without a host return adapter.
The third callback retains the complete pointer result and subsequent wrapped 28-byte row calculation.
The weighted sum reaches its original store before that callback.

Both distribution branches retain live extended values across their non-popping field stores.
Their early exits, conditional pops, raw zero stores, and shared second clamp retain the actual status-word predicates.
The final gain path retains its non-popping comparisons and conditional replacement of ST0.
No host floating-point comparison, extra FLOAT conversion, or approximate distribution model replaces these paths.

Private evidence and complete exports are in `.local/core/track-model-finish`.
The proofs check all native PE bytes, Ghidra boundaries, complete current code sections, typed ownership, and stack cleanup.
The path proof compares the complete status-labelled decision graphs for all 4,680 paths after the child batch.
Its events include every x87 operation and operand, virtual callback, target capture, and raw zero or one store.
The predicate checks cover all 65,536 status-word values.
The prefix checks retain the disabled gate, ordered snapshots, and eight actual child calls.

Debug and Release place some blocks differently, including a Release floating-point block after an earlier return.
The proof follows every branch target and requires all 149 operations to remain reachable in the graph.
It does not infer equivalence from physical instruction order or selected sample values.
Private Debug and Release compilations and static proofs pass.
Shared Debug and Release builds and the new complete-body proof pair pass.
The track-update, track-provider, model-preparation, weight-response, weight-update, weight-configuration, and session-model regression pairs also pass.
An independent full source review found no fidelity fault.

This batch adds zero data owners or runtime fixtures.
Five constant views remain unsized undefined declarations, while the threshold and zero reuse their existing canonical owners.
The child stride does not establish a complete child-object extent.
Native child updates, virtual methods, distribution clamps, and complete model finishing remain unrun.

## Track-child reaction providers

Nine complete providers add 1,592 native bytes and 456 instructions.
The core total is 729 bodies, including the ten application bodies.
These providers supply actual dependencies of the track-finish child at `00530110`.
At that checkpoint, the complete 2,880-byte child remained evidence only and added no recovered-body count.

| Address | Source name | Native bytes |
| --- | --- | ---: |
| `0052BF80` | `SessionTrackModel::refresh_primary_0052bf80` | 138 |
| `0052C010` | `SessionTrackModel::refresh_secondary_0052c010` | 138 |
| `004FFFA0` | `TrackPitSelection::flag_004fffa0` | 17 |
| `004FFF80` | `TrackPitSelection::speed_004fff80` | 23 |
| `0052AC80` | `track_pair_response_0052ac80` | 68 |
| `0052B3D0` | `track_pair_scaled_response_0052b3d0` | 77 |
| `0052B290` | `track_pair_mode_limit_0052b290` | 309 |
| `0052A960` | `track_pair_gate_0052a960` | 457 |
| `0052B120` | `track_pair_limit_0052b120` | 365 |

Both cache refreshers call the real virtual query at offset `4C` (hexadecimal) before they publish its complete pointer result.
They retain the native rounded FLOAT sample, subsequent FLOAT reload, and `FISTP` conversion under the current rounding mode.
The final virtual methods retain offsets `10` and `0C`, five actual stack arguments, and two distinct output fields.
The native cache objects and parent receiver remain captured across the callbacks.

The pit getters reuse the existing `PitLaneMap::segment_00536260` provider and canonical map at `00BDBD98`.
They read the actual BYTE at offset `8` or unaligned FLOAT at offset `2B`.
The speed getter retains its live extended product in ST0.
No replacement pit table, map owner, or layout enters this batch.

The response wrappers retain all twelve raw DWORD curve arguments and the actual curve provider.
The mode-five branch retains its signed integer load, live extended blend values, conditional scratch stores, and original parameter constants.
The other mode uses the actual grip field and FLOAT conversion before that same curve call.
The gate retains both real provider branches, the captured virtual receiver, and the native status predicates.
Its absolute-value path clears the sign bit after the actual FLOAT store.
The limit retains its rounded scratch argument, both raw fallback values, and final extended maximum.

Private object review found incoming receiver reloads after callbacks in the first optimized gate and limit drafts.
Explicit captured pointers now retain their original identities.
The limit uses one contiguous capture object because the compiler otherwise reused an incoming slot.
The proof requires distinct negative stack slots and rejects later incoming receiver reloads or capture overwrites.
These local captures make no claim about the original physical frame layout.

The evidence directory is `.local/core/track-child`.
Fresh Ghidra exports terminate with exit code zero and a successful project save.
Private Debug and Release compilations and complete-body proofs pass.
The proofs cover all original PE bytes, Ghidra boundaries, complete current code sections, typed providers, and stack cleanup.
They compare 180 x87 operations and complete status-labelled floating-point, call, and raw-store decision graphs.
All twenty status-word reads and all 65,536 parity words enter these checks.
Fourteen symbolic argument paths check the twelve curve DWORDs, five cache-method arguments, canonical pit receiver, and actual getter fields.
An independent complete source review found no remaining fidelity fault after the capture corrections.
Shared Debug and Release builds and complete-body proof pairs pass.
The track-finish, track-update, track-provider, and model-preparation regression pairs also pass.

This batch adds zero data owners or runtime fixtures.
The constants, cache scales, default receiver, and runtime views remain unsized undefined declarations unless an existing canonical owner supplies them.
At that checkpoint, the curve, pair distance, braking, coordinate wrap, and default-provider methods remained actual unresolved dependencies.
Native pit queries, cache refreshes, numerical reactions, child updates, and complete model finishing remain unrun.

## Complete track-finish child

The complete `SessionTrackFinishChild::finish_00530110` body adds 2,880 native bytes and 805 instructions.
The core total is 730 bodies, including the ten application bodies.
The source is `src/core/game_server_track_child_finish.cpp`.
Its original range is `00530110` through `00530C4F` in `NR2003.exe`.
The selector tables at `00530C50` and `00530C7C` are evidence, not additional bodies or storage owners.

The first selector retains all eleven entries and both projection directions.
The second selector retains all seven entries, late kind reads, pit conditions, and numerical response calls.
The shared projection block retains each direction's native x87 operation order.
The source retains native FLOAT stores, extended values, comparison pops, and unordered comparison results.
It calls the actual recovered response, cache, pit, and CRT power providers where available.

The child, parent model, projection receiver, and direction flag retain their captured identities across callbacks.
Six distinct scratch words retain their actual numerical roles without a claim about the original physical frame layout.
The disabled gates precede the incoming parent capture.
The final reset retains its raw DWORD store order and final BYTE mask.
The child stride does not establish a complete object extent.

Fresh Ghidra evidence is in `.local/core/track-child-finish`.
The complete export matches all native PE bytes and all 805 instruction boundaries.
Private and shared Debug and Release compilations and complete-body proofs pass.
The floating-point graph covers all 18 selector entries and all 341 native x87 operations.
It compares floating-point operands, call order, raw sample stores, and all eight C0/C2/C3 comparison states.
A negative self-check rejects a changed native parity mask.

Separate guards check unsigned selector bounds, captures, scratch identities, direction branches, parity masks, virtual arguments, power arguments, and reset stores.
Independent source review checks the integer gates and pointer reads against the complete native body.
These checks do not claim a complete integer-equivalence proof.
The optimized parity-mask guard covers all incoming paths to eleven register-mask sites.
The fifteen virtual sites retain their actual slots, receivers, and complete argument packs.
The track-finish, track-update, track-provider, prior child-provider, and model-preparation regression pairs pass in Debug and Release.

This batch adds zero storage owners or runtime fixtures.
Numerical constants, runtime fields, and deeper object views remain unsized undefined declarations unless an existing canonical owner supplies them.
At that checkpoint, the forward coordinate wrapper at `00516DAA` remained an actual unresolved dependency.
The distance, curve, braking, wrap, and default-provider dependencies also remained unresolved.
Native child finishing and complete game behavior remain unrun.

## Track geometry and complete reaction curve

Twelve complete providers add 1,528 native bytes and 417 instructions.
The core total is 742 bodies, including the ten application bodies.
They supply the previously unresolved named providers of the recovered track-child reaction graph.
Their object, constant, and runtime storage dependencies remain incomplete.

| Address | Source name | Native bytes |
| --- | --- | ---: |
| `00516D3A` | `track_pair_wrap_00516d3a` | 50 |
| `00516DAA` | `track_pair_forward_wrap_00516daa` | 41 |
| `0051700A` | `track_position_wrap_0051700a` | 73 |
| `0052B070` | `track_pair_distance_0052b070` | 173 |
| `00401B10` | `track_pair_braking_00401b10` | 120 |
| `0052ACD0` | `track_pair_curve_0052acd0` | 924 |
| `00527560` | `TrackPairDefault::limit_00527560` | 23 |
| `00527970` | `TrackPairDefault::scale_00527970` | 37 |
| `00415210` | `track_session_rules_00415210` | 6 |
| `00417FC0` | `TrackSessionRules::mode_00417fc0` | 7 |
| `00516F1A` | `track_segment_radius_00516f1a` | 48 |
| `00535490` | `track_model_special_00535490` | 26 |

The wrappers retain their distinct single-correction and repeated-correction behavior.
The position wrapper retains its inclusive upper endpoint and live extended loop values.
No host remainder function, approximate wrap, or extra FLOAT conversion replaces the original loops.

The distance provider retains its signed integer multiply, wrapped turn subtraction, two FLOAT stores, and raw sign-bit clear.
The braking provider retains its exact rules mode, signed rank gate, wrapped subtraction, and actual incoming scratch word.
Its two trailing caller words remain unused, as in the native body.
The default providers retain wrapped 28-byte rows and actual extended field results.
The segment-radius provider retains wrapped 5,456-byte rows, its type-two gate, and canonical zero result.

The complete curve retains all twelve incoming words and their original scratch aliases.
The parent capture precedes its callbacks, while the other capture follows the optional special-model callback.
The virtual method at offset `3C` retains its parent receiver, parent argument, and raw other-position argument.
The source retains the actual wrap, radius, length, special-model, and CRT power providers.
All overlap, separation, braking, saturation, and final speed-clamp branches retain their original x87 operations and comparison states.

Fresh evidence is in `.local/core/track-coordinate`.
Both Main exports complete, save the project, and terminate with exit code zero.
Private Debug and Release compilations and complete-body proofs pass.
The proofs cover every original byte, instruction boundary, complete current section, typed provider, and stack-cleanup contract.
The cyclic graph check compares 228 native x87 operations across six numerical bodies and all eight comparison states.
It includes the wrapping cycles, complete curve, actual calls, and floating-point operands.
Three field providers add five exact x87 instructions with their actual row and field guards.
Negative self-checks reject a changed loop-status edge and a changed curve operand.

Separate operand guards check captures, late reads, incoming scratch writes, virtual arguments, row arithmetic, and ignored caller words.
Independent full source review checks all twelve native bodies and finds no remaining fidelity fault.
These checks do not claim a complete integer-equivalence proof or runtime equivalence.
Shared Debug and Release builds and complete-body proof pairs pass.
The complete child-finish, prior child-provider, model-finish, track-update, track-provider, and model-preparation regression pairs also pass.

This batch adds zero storage owners or runtime fixtures.
The rules object at `0076B230` and new constant views remain undefined and unsized.
Existing track-length, segment-table, numerical constant, selected-model, and CRT providers retain their canonical owners.
Native wrapping, braking, reaction curves, callbacks, and complete game behavior remain unrun.

## Complete track-model update and neighbor providers

This batch adds eleven complete bodies with 1,961 original bytes and 606 instructions.

| Address | Bytes | Recovered behavior |
| --- | --- | --- |
| `0052B930` | 1278 | Update neighbors, response values, eight children, counters, limits, and completion flags. |
| `0052B420` | 156 | Notify eligible neighbors through live links and actual virtual methods. |
| `0052BEE0` | 155 | Apply the actual kind mask and four floating-point acceptance gates. |
| `0052A360` | 54 | Compare the forward distance against the native threshold. |
| `0052A3A0` | 97 | Derive the speed threshold and compare the actual forward distance. |
| `0052ABC0` | 139 | Apply flag, kind, virtual-query, lateral-distance, and native predicate gates. |
| `00533820` | 15 | Clear the original response field. |
| `00534640` | 7 | Load the original response limit into the x87 stack. |
| `00534650` | 7 | Load the original response value into the x87 stack. |
| `00534660` | 25 | Capture both output pointers and store the two original response values. |
| `00533540` | 28 | Dispatch through the actual child table with the native tail-jump contract. |

Fresh evidence remains in `.local/core/track-model-update`.
The Main export completes, saves the project, and terminates with exit code zero.
The parent retains its four scratch words, late reads, live link reloads, and actual virtual arguments.
The five-word response packet retains the upper register bits from the last child callback.
The speed predicate overwrites its actual incoming threshold word after it captures the second pointer.
The notification predicate retains its late second-pointer capture and incoming absolute-value scratch words.
The child dispatcher matches all 28 native bytes after normalization of its one table relocation.
Its small assembly body retains the actual incoming argument, receiver, tail jump, and `RET 4` path.

The numerical graph covers 81 native x87 operations across the parent and four predicates.
It includes all eight comparison states, actual calls, Boolean results, and four conditional raw response writes.
Six further x87 instructions match the three complete value-provider streams.
Debug loop-entry normalization uses exact counter, bound, stride, branch, and backedge checks.
It does not bypass the loop guards on backedges.
Negative self-checks reject a changed parent operand and a changed Boolean result.
Separate operand checks cover captures, selector metadata, callback arguments, scratch aliases, and remaining integer gates.
Independent review covers all eleven complete native bodies and source bodies.
These checks do not prove complete integer equivalence or runtime equivalence.
Shared Debug and Release builds and complete-body proof pairs pass.
The prior child-finish, child-provider, coordinate, model-finish, track-update, track-provider, and model-preparation regression pairs also pass.

The child updater remains a genuine unresolved dependency.
This batch adds no storage owners or runtime fixtures.
New state and constant views remain undefined and unsized.
Native updates, virtual callbacks, response calculations, and complete game behavior remain unrun.

## Complete response preparation

Four complete bodies add 1,726 original instruction bytes and 474 native instructions.

| Address | Bytes | Instructions | Recovered behavior |
| --- | --- | --- | --- |
| `00533830` | 1636 | 445 | Prepare the complete response arrays, limits, directional increments, and power terms. |
| `005337E0` | 46 | 13 | Convert the original FLOAT word to an index and apply the live signed bounds. |
| `00533810` | 11 | 3 | Convert the signed index to its original x87 position value. |
| `00535410` | 33 | 13 | Read the actual model state and accept kinds two or four. |

Fresh evidence remains in `.local/core/track-response`.
The Main export completes, saves the project, and terminates with exit code zero.
The preparer retains ten contiguous scratch words and repeatedly overwrites its actual incoming model word.
A separate captured pointer retains the model identity across all callbacks.

The native x87 stack remains live across the array loops and integer branches.
The source does not replace extended values with host FLOAT or double arithmetic.
All array loops retain their signed bounds, wrapped index changes, pointer reloads, and store order.
The final loop clears each mark before it reads the limit-array pointer and stores the native FLOAT limit.

Private Debug and Release compilations and complete-body checks pass.
The numerical graph compares all 206 native x87 operations, nine raw writes, actual calls, and all eight comparison states.
The two numerical converters add five exact x87 operations and the canonical integer-conversion call.
The position converter retains the live general-purpose registers that its actual caller uses.

Negative self-checks reject a changed operand, scratch write, and comparison-state edge.
Independent review covers all four complete native bodies and source bodies.
Compiled checks cover immutable captures, eleven virtual targets, complete callback arguments, nine signed loop gates, backedges, and live limit reloads.
Final shared Debug and Release builds and complete-body checks pass.
The prior model-update, child-finish, child-provider, coordinate, model-finish, track-update, track-provider, and model-preparation regression pairs also pass.

The batch adds no storage owners or runtime fixtures.
The response tables, bounds, derived globals, and new constant views remain undefined and unsized.
Existing constants, position wrapping, integer conversion, and x87 power providers retain their canonical owners.
The child update provider remains unresolved.
Native preparation, virtual callbacks, array changes, and complete game behavior remain unrun.

Two canonical core dependencies also support the recovered menu draw graph.
The ceiling provider at `006C510E` contains 207 bytes and 94 instructions.
The foreground-mode getter at `005F8A20` contains six bytes and two instructions.
Their complete native evidence and callback checks appear in the [menu recovery notes](menus.md).
They reuse the existing CRT math providers and foreground-state owner.
These two bodies add no storage owners.

## Complete response application

`apply_track_response_00534050` recovers the complete 1,498-byte body at `00534050` through `00534629`.
Its 449 instructions search response samples, scan both boundaries, convert outputs, clamp the selected index, and derive the final limit.
The actual caller at `0052BB7A` passes five DWORD arguments.
Fresh evidence remains in `.local/core/track-response-apply`.
The Main export completes, saves the project, and terminates with exit code zero.

The source retains ten contiguous scratch words and four mutable incoming argument words.
Boundary flags replace individual bytes without changing the other bytes in each word.
The original model word remains unchanged.
The sample pointer retains its native reload points after model-flag writes.
The final limit walk excludes the target sample and retains its original signed direction.

Private Debug and Release compilations and complete-body checks pass.
The graph compares all 143 native x87 operations, actual calls, and 21 raw or partial-byte writes.
The compiled graph has 141 x87 operations because two duplicate output-store paths share their complete bodies.
The graph retains all eight comparison states and the delayed comparison decision across the final x87 pop.
Separate operand checks cover virtual arguments, conversion captures, incoming-word aliases, seven cursor loops, and the unchanged model argument.
Negative checks reject changed numerical operands, step bits, partial flags, comparison-state edges, and an unsigned loop mutation.

Final shared Debug and Release builds and complete-body proof pairs pass.
The response-preparation and track-model-update regression pairs also pass.
Independent review finds no difference across the complete source, native body, integer paths, and compiled incoming-word aliases.

These checks do not prove complete integer equivalence or runtime equivalence.
The body adds no storage owners or runtime fixtures.
Four new state and constant views remain undefined and unsized.
The child update provider remains unresolved.
Native response application, virtual callbacks, and complete game behavior remain unrun.

## Complete child ranking

`SessionTrackFinishChild::rank_00533560` recovers the complete 613-byte body at `00533560` through `005337C4`.
Its 171 instructions build neighbor intervals and repeatedly raise overlapping ranks until a pass changes nothing.
The actual caller at `0052BD05` passes the model pointer.
Fresh evidence remains in `.local/core/track-child-rank`.
The Main export completes, saves the project, and terminates with exit code zero.

The source retains 124 contiguous scratch bytes, eight enabled bytes, and three eight-word arrays.
The selector retains the native four-entry table and its default return.
The actual model word is read only after the selector accepts the child kind.
Neighbor rows are captured before the virtual callback.
The returned table pointer remains captured across both comparisons.

Private Debug and Release compilations and complete-body checks pass.
The numerical graph compares all 50 x87 operations, two raw direction writes, actual calls, and all eight comparison states.
Compiled operand checks cover captures, selector metadata, callback arguments, byte results, four backedges, signed bounds, and wrapped rank increments.
Negative checks reject changed numerical operands, comparison edges, and an unsigned rank comparison.
Independent review covers the complete native body and source body.

Final shared Debug and Release builds and complete-body proof pairs pass.
The response-application, response-preparation, and model-update regression pairs also pass.

These checks do not prove complete integer equivalence or runtime equivalence.
The body adds no storage owners or runtime fixtures.
Three new constant views remain undefined and unsized.
Native ranking, virtual callbacks, and complete game behavior remain unrun.

The menu pump also uses the complete foreground-mode setter at `005F8A30` through `005F8A39`.
Its ten bytes and three instructions write the existing canonical foreground-state owner.
Its evidence and checks appear in the [menu recovery notes](menus.md).

## Complete neighbor notification gates

Five complete bodies add 780 original instruction bytes and 246 native instructions.

| Address | Bytes | Recovered behavior |
| --- | --- | --- |
| `0052A6E0` | 377 | Compare rounded limits at two wrapped positions and apply the three notification gates. |
| `0052A860` | 207 | Query the pair and compare its scaled limit against the other model speed. |
| `0052AB30` | 87 | Compare the raw absolute lateral value and the model speed ratio. |
| `0052AB90` | 36 | Dispatch the virtual query or jump into the default predicate. |
| `00401A00` | 73 | Select the mode-dependent limit or read its wrapped 28-byte row. |

Complete evidence remains in `.local/core/track-child-rank`.
The prior fresh Main export saves the project and terminates with exit code zero.
The new private checks remain in `.local/core/track-notify-gates`.
Existing neighbor notification now has complete native body providers for all five dependencies.
The large child updater remains unresolved.

Both pair gates capture their model identities before the first callback.
Their actual incoming argument words retain the native FLOAT, integer-index, and scaled-limit aliases.
The virtual receiver reloads remain after their original callbacks.
The forward-distance division retains its original numerator and denominator.
All arithmetic uses the native x87 stack and rounding points.

The 36-byte dispatcher retains its exact native instructions and canonical fallback jump.
That jump shares the caller argument word with the default predicate.
A normal C++ call introduces a separate word and does not preserve this contract.
The small dispatch shell retains the original stack frame without a replacement predicate.

Private Debug and Release whole-body checks pass.
The numerical graphs cover all 74 x87 operations, actual calls, and all eight comparison states.
Separate compiled checks cover negative captures, actual argument writes, virtual arguments, default receivers, and pending-argument stack locations.
The dispatcher matches all 36 native bytes after its single canonical relocation.
Negative checks reject changed numerical operands, comparison edges, and row arguments.
Shared Debug and Release builds and complete-body proof pairs pass.
The model-update and child-rank regression pairs also pass.

The batch adds no storage owners or runtime fixtures.
Four new state and constant views remain undefined and unsized.
These checks do not prove complete integer equivalence or runtime equivalence.
Native notification, virtual callbacks, and complete game behavior remain unrun.

## Native task-update queue and background drain

This batch adds ten complete Main bodies, 452 instruction bytes, 151 native instructions, and fifteen native calls.
These bodies count toward core recovery, not networking recovery.

| Native range | Complete body | Bytes |
| --- | --- | ---: |
| `005F8D10..005F8D33` | Clamp the signed task-state wait limit | 36 |
| `005F8D40..005F8D60` | Set the callback and initialize the update queue | 33 |
| `005F8D70..005F8D79` | Set the update callback | 10 |
| `005F8D80..005F8D97` | Query the queue and detach the callback | 24 |
| `005F8DA0..005F8DE9` | Check queue space and request completion | 74 |
| `005F8DF0..005F8E13` | Initialize the request fields and cookies | 36 |
| `005F8E20..005F8E70` | Submit the actual incoming request word | 81 |
| `005F8E80..005F8EBA` | Check cookies and read the live pending byte | 59 |
| `005F8EC0..005F8EF8` | Drain the initial queue count | 57 |
| `005F8F00..005F8F29` | Dispatch the captured callback and clear pending | 42 |

The background worker at `0055CF68` now reaches the complete drain provider.
Initialization updates the callback before it initializes the canonical ring descriptor.
The descriptor retains thirty-three four-byte slots, including the reserved ring slot.
The detach body retains its original used-count query. It does not clear or drain the queue.
The wait-limit setter reuses the existing scalar owner and retains both signed comparisons.

Submission checks the real background-running byte and signed queue space before it reads the actual incoming pointer word.
It writes the pending BYTE before it gives the address of that same incoming word to the canonical ring writer.
The request can alias its own incoming word. No copied pointer slot changes this behavior.

Request initialization reads all three full incoming DWORDs before its first object store.
The raw field offsets and access widths remain unchanged. No complete caller-owned request extent is inferred.

The completion predicate captures the request before its first cookie read.
It checks the two DWORD cookies in native short-circuit order and retains the actual warning call.
The final pending-BYTE read remains after that call, through the captured request pointer.
The availability predicate retains its late input read, captured pointer, signed space test, and AL-only Boolean interface.

The drain reads the initial used count once. Its loop retains every unsigned DWORD bit pattern, including negative signed counts.
Each iteration reads one ring entry, reads the actual scratch word, dispatches that request, and decreases the original count.
A small shell retains the actual native `PUSH ECX` scratch and final `POP ECX`.
This shell also retains the original scratch contents if a malformed descriptor causes a zero-byte ring read.
No fresh uninitialized C++ word replaces that native stack word.

Dispatch reads the callback before it reads the request pointer.
It reads request field nine before field four, then passes the two full DWORDs in their original argument order.
The callback and request use distinct negative capture slots in both configurations.
The pending BYTE clears through the same captured request after the callback, or immediately when the callback is null.
No callback reload or incoming-pointer reload changes that identity.

Seven complete owners add 295 bytes.
They contain the 132-byte slot array at `00F726B0`, the canonical 20-byte descriptor at `00F72734`, and the callback DWORD at `00F72748`.
Four complete native strings add 139 bytes at `00755CE4`, `00755D18`, `00755D34`, and `00755D68`.
The existing task-state wait-limit owner remains unique.

The queue uses the existing canonical ring initializer, used-count query, space query, writer, and reader.
The two failure branches retain the genuine RTS `warn_General` import through native thunk `006C3956`.
That warning provider adds no recovered body count here. No host warning or queue replacement supplies it.

The evidence directory is `.local/core/task-update-drain`.
The fresh Main export contains seventeen complete entries, terminates with exit code zero, and saves the project.
The Main project lease is released.
Private Debug and Release compilations and whole-function static checks pass.
The checks cover all 452 native bytes and each complete compiled body, including the readable drain and field helpers.
They cover 401 Debug instructions and 210 Release instructions.

Separate operand checks cover full argument words, negative captures, warning arguments, actual incoming-word aliases, and callback field order.
The data checks compare complete native and current owners and all four terminated strings.
They also bind six actual Main thunks to their original RTS import identities.
A negative check rejects a changed queue capacity of thirty-two slots.

These bounded checks supplement the complete source and native instruction review. They do not claim general integer-control-flow equivalence.
Shared Debug and Release builds and whole-function static checks pass.
Each new body and complete owner retains one exact archive definition.
The reused ring providers, background-running provider, and wait-limit scalar also remain unique.

Complete ring-provider and session-queue regression checks pass in both configurations.
The task-state, foreground, and background-worker static regression checks also pass in both configurations.

No native queue, callback, warning, thread interleaving, or original binary runs for this change.

## Child response deposit

The complete body at `00533EA0` ends at `0053404D`.
It contains 430 native bytes and 133 instructions, with a twelve-byte callee stack cleanup.
The first incoming DWORD remains unused. The other two contain raw response and damping FLOAT words.
The complete child updater at `00530CA0` has a separate recovery section.

The depositor converts the child interval endpoints and center through the canonical index provider at `005337E0`.
The first index decreases by one. The last index increases by one.
Both operations retain DWORD wrapping before the signed, inclusive interval loop.
Both reciprocal calculations occur before the empty-interval return.

Six contiguous scratch DWORDs retain the native additive response, counters, center, and rounded reciprocal values.
The code retains the triangular response blend, damping, original x87 stores, and comparison-status decisions.
Sample, mark, and limit pointers retain their separate native read epochs.
The lower-sample path always writes its child mark. The alternate path writes that mark only when the existing mark is zero.
The three arrays and the new constant view at `006F52DC` remain undefined and unsized, without new owners.

The evidence directory is `.local/core/track-child-update`.
Fresh native evidence for the depositor is in `.local/network/session-frontier`.
Private Debug and Release compilations and whole PE, Ghidra, and COFF checks pass.
The numerical graph covers all 52 x87 operations, all eight comparison states, actual index calls, and the cyclic loop.
Separate bounded operand checks cover signed indices, counter steps, heap access chains, mark writes, and pointer-read epochs.
Changed numerical operands, status edges, and signed loop branches fail the negative checks.

Independent source and native instruction review passes.
These bounded checks do not prove general integer equivalence or runtime equivalence.
Shared Debug and Release builds and whole-function checks pass, with one exact body definition in each archive.
The response preparation, response application, model update, child rank, notification gate, and child finish regression checks pass in both configurations.
No original binary, response array operation, or new runtime fixture runs for this change.

## Complete child interval and response update

`SessionTrackFinishChild::update_00530ca0` recovers the complete native range `00530CA0..005316B7`.
The body contains 2,584 bytes and 717 instructions, with sixteen direct calls, twenty-one virtual calls, and four-byte callee cleanup.
The core total becomes 779 bodies, with 769 dedicated core bodies and ten application bodies.
The eight selector DWORDs at `005316B8` remain function metadata outside the counted instruction bytes.

The updater retains the initial inactive return, neighbor-state reset, neighbor acceptance, wrapped distance, blending, and interval preparation.
The original model pointer loads only after the first two validity gates.
The reset captures byte `48h` before ten ordered DWORD clears, then writes the masked byte last.
The source does not add a null-neighbor guard that the original lacks.

Both interval paths retain their separate table queries, cache refreshes, row calculations, callback packets, and child-bound stores.
The initial child index fields receive the converted index, not zero.
The eight selector cases retain their individual paths and unsigned bound after subtraction of three.
Kind six reads the alternate selector field. The other kinds read the primary field.
The response tail retains the pit flags, speed damping, interval expansion, and original raw FLOAT words.

Six contiguous scratch DWORDs preserve the original output, width, position, auxiliary, value, and other-word aliases.
Both projection callbacks receive the actual incoming model argument word as an output address.
A separate negative capture retains the model identity after a callback replaces that word.
Each table or receiver vtable pointer loads before its associated scratch overwrite.
The primary distance paths also capture their full neighbor argument before that overwrite.
The function-slot load remains after the scratch store.

The final ABI island stages four words before the canonical three-argument response call.
Its x87 store replaces the third staged word. An eight-byte stack adjustment removes only the first two words.
The remaining response and damping words become the depositor arguments after the model push.
The source calls the actual canonical depositor without a proxy or a new copied argument frame.

The seven new constant views remain undefined and unsized.
Their addresses are `006F527C`, `006F5274`, `006EFE48`, `006F5278`, `006F4988`, `006EA61C`, and `006ED740`.
Existing constants, response arrays, model providers, and pit providers retain their canonical declarations.
The batch adds no data owner or replacement callback.

Private evidence and proof scripts remain in `.local/core/track-child-update` and `.local/core/track-child-rank`.
Private Debug and Release compilation and complete PE, Ghidra, and COFF checks pass.
The numerical graph covers every x87 operation, all eight comparison states, real calls, scratch aliases, and complete selector metadata.
Each ordered selector case also receives its own numerical-graph comparison.
The optimized status-mask check proves the required `BX` value on every actual control-flow path to its uses.

Separate bounded checks cover all twenty-one full virtual packets, receiver captures, early zero edges, reset order, and selector gates.
They also cover six complete row-stride calculations, four index writes, six vtable capture epochs, and the final reused stack packet.
Changed numerical operands, comparison edges, compiled argument sources, and stride registers fail their respective checks.
Complete source and native instruction review supplements these bounded checks.
They do not prove general integer-control-flow equivalence, arbitrary stack aliases, or runtime equivalence.

Shared Debug and Release builds and whole-function archive checks pass, with one exact canonical body definition.
The response preparation, response application, model update, child rank, notification gate, child finish, and depositor regression pairs pass.
No original binary, model callback, response operation, or new runtime fixture runs for this change.

## Complete track-frame update

`update_track_models_0052c640` recovers the complete range `0052C640..0052D029`.
The body has 2,538 native bytes, 674 instructions, forty-two direct calls, and four virtual calls.
The core total becomes 780 bodies, including ten application bodies.
This closes the frame-update boundary used by `update_session_track_0050f010`.
Its initialization, controller solver, and segment providers remain genuine unresolved dependencies.
Their declarations do not add recovered bodies or substitute behavior.

The frame retains adaptive target control, active-model enumeration, controller updates, protected-value decoding, damage accumulation, segment changes, and circular spacing.
Fourteen contiguous scratch DWORDs preserve the native flag, cursor, query-output, decoded-double, and coordinate aliases.
The target fields use the existing state view at `00BDAA2C`, with offsets zero, four, and eight.
All new state and constant views remain undefined and unsized.

Two virtual getters leave their selected index words pending for the canonical lap reader's four-byte cleanup.
The race getter also retains the pending flag-output and model-index packet.
The unlock argument remains pending through the damage snapshot call, then becomes the accumulator's raw FLOAT argument.
The damage-copy pointer likewise remains pending across its getter.
The radius result stays extended in `ST0` through its FLOAT capture and comparison.

Evidence and private proof scripts remain in `.local/core/track-frame`.
Complete source and native instruction review passes.
Private and shared Debug and Release compilation and whole PE, Ghidra, and COFF checks pass.
Each archive has one exact canonical body and no new storage owner.

The bounded checks compare all 209 floating-point operations in physical order, global addresses, scratch offsets, object offsets, and register-stack operands.
They compare all fifteen status decoders for eight `C0/C2/C3` combinations through the next visible operation or external gate.
The optimized mask check traces every incoming path to the actual `SI` mask producer.
Separate checks retain direct-call counts, all four virtual packets, reused stack words, and the live radius return.
These checks do not prove pointer identity, general integer-control-flow equivalence, arbitrary stack aliases, or runtime equivalence.
No original binary, controller, damage operation, or new runtime fixture runs.
The ten scoped caller, input, response, model, rank, gate, finish, child-update, and depositor regression pairs pass in both configurations.

## Track-frame damage providers

Three complete providers close the frame's accumulator, accumulator-copy, and total-damage boundaries.
They add 218 native bytes and 66 instructions. The core total becomes 783 bodies, including ten application bodies.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0054B4F0..0054B548` | `TrackFrameDamage::accumulate_0054b4f0` | 89 |
| `0054B550..0054B565` | `TrackFrameDamage::copy_accumulator_0054b550` | 22 |
| `0054BA90..0054BAFA` | `TrackFrameDamage::total_0054ba90` | 107 |

The accumulator captures the original flags before updating the FLOAT at offset `64h`.
It retains negative-input selection, threshold comparison, reset order, partial-byte result, and four-byte cleanup.
The copy body loads its actual incoming source word only after the active-flag gate.
The total retains eleven ordered component loads, both weighted fields, the packed-field mask, four field tests, and its extended `ST0` return.

The views at `006F5878` and `006F587C` remain undefined and unsized. No new data owner enters the count.
Evidence remains in `.local/core/track-frame`.
Complete source and native instruction review passes, with exact private Debug and Release floating-point streams and both eight-state comparison decoders.
The checks also cover every native byte, instruction boundary, complete COFF body, loop limit, field mask, incoming word, calling convention, and cleanup.
These bounded checks do not prove general integer or runtime equivalence. No original binary or new damage path runs.
Shared Debug and Release builds, damage proofs, and complete frame regressions pass, with one canonical archive definition for each body.

### Missing bit-28 setter

The separate body at `0054B610..0054B632` remains missing from shared source.
Its complete 35-byte span contains thirteen instructions. Original direct calls at `0051AF2B` and `0051AF8B` reach it from controller `0051AAC0`.
The controller itself remains an unresolved source dependency.

The setter reads the DWORD at receiver offset `0Ch` before it saves EBX or reads the public argument byte.
It normalizes only that byte, replaces bit 28, restores EBX before the final arithmetic, and stores the resulting DWORD once.
It returns the original DWORD in EAX and leaves the stored result in EDX. ECX retains the receiver.
The final XOR defines the arithmetic flags, except undefined AF. `RET 4` removes the public argument slot.
The first read, argument sample, and final store use different stack depths that remain part of the native contract.

The private proposal reuses the existing `TrackFrameDamage` ABI tag without a storage owner or replacement caller.
It remains uncompiled and unqualified. Source statement order does not prove register allocation, flags, or saved-stack behavior.
Evidence remains in `.local/core/track-bit28-setter-proposal-v1/native-01.json`.
Its SHA-256 is `16b9c0163f8aabc5c9212ff33553d5dbbbfdd898e495634d036c0d82131c101f`.
Independent inspection matches all fourteen current input pins. The static capture binds every instruction and both original direct-call targets.
No source adoption, compiler attempt, runtime execution, or recovery credit follows. The project total stays 3,926.

The later fixed Debug and Release compile pair succeeds, but both 35-byte outputs fail the unchanged native gate.
Both retain the original DWORD in EAX, the receiver in ECX, and the same ordinary final arithmetic flags.
However, the generated code leaves the selected byte in DL and preserves incoming upper EDX bits, instead of returning the updated DWORD in EDX.
It samples the public byte before any register save, rather than after the native EBX save.
Its final receiver store also occurs before the ESI restore, four bytes deeper than the native store.
These concrete register and fault-state differences reject the candidate despite equal length and the same ordinary stored value.

The full-object receipt is `.local/core/track-bit28-setter-proposal-v1/compile-inspection-02.json`.
Its SHA-256 is `fcfc39b82b67a63894bec4cfc475713af527791adf537587a9232faa5cd4d4bd`.
Independent inspection matches all 56 current input identities, including 35 compile inputs and fourteen retained outputs.
Both complete objects retain nine contiguous physical regions. Complete metadata semantics remain unqualified.
The first inspector stops because its metadata allowlist omits `.debug$F`.
The additive second inspector admits that actual section and binds the retained first source and failure without changing the native gate.
No compiler retry, source variant, adoption, runtime execution, or recovery credit follows.

## Track-frame initialization and protected read

Two complete bodies add 1,143 native bytes and 292 instructions. The core total becomes 785 bodies, including ten application bodies.
The initializer at `0052C120..0052C53E` contains 1,055 bytes, 250 instructions, and twenty-five direct calls.
The protected reader at `0040E980..0040E9D7` contains 88 bytes and forty-two instructions.
The recovered frame updater calls the initializer. The initializer uses the protected reader for its decoded height value.

The initializer retains mode-dependent scale changes, active-model selection, pose setup, controller initialization, weight resets, protected-height decoding, and bank-derived values.
Its 36-byte scratch region preserves the model cursor, two-DWORD integer, decoded DOUBLE, and shared zero vector.
Eight pending cdecl words span pose preparation and velocity setup before one 32-byte cleanup.
The pending controller model word becomes the raw FLOAT argument after the signed remainder-by-nine store.
Genuine unresolved pose, controller, model-reset, history, and bank providers remain declarations. These declarations add no recovered-body count.

The protected reader retains forward DWORD and BYTE XOR copies, overlap behavior, full EAX pointer return, and sixteen-byte cleanup.
Explicit stack-word reads prevent compiler reuse of its original count argument as a local remainder.
Negative lengths retain the native byte-loop wrap. The source adds no repair or bounds rejection.
All new scalar, row, bank, and constant views remain undefined and unsized. No new data owner enters the count.

Private evidence remains in `.local/core/track-frame`.
Complete source and native instruction review passes. Private Debug and Release compilation and whole PE, Ghidra, COFF, and ABI checks pass.
All fifty-six floating-point operations match in physical order, including global addresses, scratch offsets, object offsets, and register-stack operands.
The seven-call pose and controller packet comparison retains argument sources, shared words, vector aliases, receiver epochs, and the phase remainder.
A changed compiled vector-pointer producer fails the comparison.

The protected reader passes 113 bounded native/current instruction traces in each configuration.
These traces compare ordered DWORD and BYTE memory events, overlap, incoming-word output aliases, the pointer result, and stack cleanup.
Three negative lengths receive twelve-write prefix comparisons, not complete wraparound runs.
Changed compiled DWORD and BYTE XOR instructions each fail the comparison.
These checks do not prove general integer-control-flow equivalence, arbitrary stack aliases, operating-system faults, or runtime equivalence.
No original binary, controller, model callback, or new runtime fixture runs.
Shared Debug and Release builds and complete initializer proofs pass, with one exact archive definition for each body.
The track-frame and damage regression pairs also pass in both configurations.

## Track pose preparation and history reset

Three complete bodies add 446 native bytes and 157 instructions. The core total becomes 788 bodies, including ten application bodies.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0052C540..0052C63A` | `prepare_track_pose_0052c540` | 251 |
| `005F58D0..005F5952` | `write_track_position_005f58d0` | 131 |
| `00541600..0054163F` | `TrackInitialHistory::reset_00541600` | 64 |

The initializer calls pose preparation and all three history resets. Pose preparation calls the position writer and the existing canonical track-frame calculator.
Its virtual callback writes the angle through the actual incoming model word. A separate local retains the original model pointer.
The 32-byte scratch region retains adjacent coordinate outputs, the cosine and frame-pointer alias, vector pointers, and the three-word vector.
The floating-point sequence retains the extended sine, selected offsets, three loads before the vector stores, and the final position packet.

The position writer retains ordered overlapping copies and the seventeen-word coordinate-converter packet.
The converter writes through both actual incoming argument words. The writer then converts those FLOAT outputs through the existing native integer converter.
The coordinate converter at `0051370A` remains an ABI-only declaration, not a recovered body.
The history reset writes six records with a 25-byte stride. It leaves each nine-byte tail unchanged and returns the native end cursor.
No new storage owner enters the count.

Private evidence remains in `.local/core/track-frame`.
Whole PE, Ghidra, COFF, typed-interface, and complete source review cover all three bodies.
The floating-point comparison covers all thirty-seven instructions in physical order, with exact object, register, scratch, and incoming-angle operands.
Each configuration passes thirty-two bounded instruction comparisons for history writes, overlapping copies, actual argument-word outputs, callback packets, and offset-selection paths.
The comparisons retain ordered floating-point memory reads. They do not calculate floating-point results or prove numeric equivalence.
Changed compiled history-stride and incoming-angle instructions each fail the comparison.
No original binary, model callback, coordinate converter, or new runtime fixture runs.
Shared Debug and Release builds and all three body proofs pass. Both initializer regression pairs also pass.

## Track pose and velocity setters

Three complete bodies add 140 native bytes and forty-four instructions. The core total becomes 791 bodies, including ten application bodies.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005F5A40..005F5A5C` | `set_track_pose_005f5a40` | 29 |
| `005F59F0..005F5A2B` | `write_track_velocity_005f59f0` | 60 |
| `005F5AC0..005F5AF2` | `set_track_velocity_005f5ac0` | 51 |

The initializer calls both setters. The pose setter retains its argument-word writes and the canonical track-frame tail.
The velocity writer retains ordered overlapping vector copies and twelve native floating-point instructions.
Separate negative stack captures retain both pointer values before the first copy. The native destination pointer remains the full return value.
The velocity setter reads its second vector pointer from the actual incoming word after the first writer returns.
It retains ordered DWORD copies and the final copied word as the full return value. No new data owner enters the count.

Private evidence remains in `.local/core/track-frame`.
Complete source, PE, Ghidra, COFF, and typed-interface checks cover all three bodies in both configurations.
The combined six-body proof covers 586 native bytes, 201 instructions, thirty-seven pose floating-point instructions, and twelve velocity floating-point instructions.
Fifty bounded instruction comparisons cover overlapping vectors, incoming-word aliases, composed velocity calls, exact tail packets, and the earlier pose and history cases.
The floating-point checks compare instruction order, physical operands, and memory reads. They do not calculate numeric results.
No original binary, coordinate converter, model callback, or new runtime fixture runs.
Shared Debug and Release builds and all six body proofs pass. Both initializer regression pairs also pass.

## Track reset coordinate outputs

Three complete bodies add 362 native bytes and 132 instructions. The core total becomes 794 bodies, including ten application bodies.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0051E1C0..0051E29C` | `write_track_reset_coordinates_0051e1c0` | 221 |
| `005F5CE0..005F5D5A` | `build_track_reset_axes_005f5ce0` | 123 |
| `005F74A0..005F74B1` | `write_track_reset_angle_005f74a0` | 18 |

The native reset at `0052D910` calls the coordinate writer, which calls both vector helpers.
The reset body remains unrecovered. This batch does not close its controller, smoothing, state-selection, or packet-builder dependencies.
The writer retains early frame and axis captures, late output-pointer reads, and the actual incoming scalar word.
Its axis, wrap, and angle calls retain their complete pending argument packets.
The axis helper retains the native x87 status gate, canonical normalization call, cross-product order, and fallback that leaves the second axis unchanged.
All three bodies retain their full pointer results. No new data owner enters the count.

Private evidence remains in `.local/core/track-reset`.
Whole PE, Ghidra, COFF, typed-interface, and complete source review cover all three bodies.
Shared Debug and Release instruction checks each pass 636 bounded comparisons.
The comparisons cover ordered x87 operations, physical memory addresses, raw input words, output stores, four status classes, and overlapping outputs.
They also cover actual incoming-word aliases, linked call packets, modeled provider changes, full pointer results, and stack cleanup.
Changed compiled status-gate, angle-read, and packet instructions each fail the comparison.

These checks do not calculate floating-point results or prove general equivalence, arbitrary physical stack aliases, operating-system faults, or runtime equivalence.
The symbolic memory model supplies zero for unseeded addresses. Alias traces do not prove that all resulting pointers name valid runtime storage.
Shared Debug and Release builds and both existing import-gated Debug checks pass. All six SafeSEH entries also pass.
No original binary, original DLL, model callback, or new runtime fixture runs.

## Short model-packet receiver

One complete body adds 99 native bytes and 27 instructions. The core total becomes 798 bodies, including ten application bodies.
The native range is `005A1810..005A1870`, named `ServerModelReceiver::receive_short_005a1810`.
The reset calls it at `0052DB21`. The existing receive dispatcher also calls it for short packets.

Native caller `0055B344` propagates its complete EAX result through the following register restores and return.
The public declaration now retains that result. No new data owner enters the count.

The receiver captures the packet pointer before both state stores.
It copies four DWORDs forward, with each read immediately before its store.
The header WORD read follows all four copies, including overlaps.
The existing count provider at `005CEBB0` receives the original ten-bit count.
The final count store precedes the byte clear. The complete count remains the return value.

Private evidence remains in `.local/core/track-reset`, including `short-audit.md` and the short-receiver check scripts.
Complete source, PE, Ghidra, COFF, typed-interface, and canonical archive-provider checks pass.
Each shared configuration passes 156 bounded instruction comparisons and three changed-instruction checks.
The comparisons cover copy overlaps, state-field aliases, the actual incoming pointer word, ordered reads and stores, memory, returns, and cleanup.
Four additional comparisons per configuration compose the reset with the actual short receiver and canonical count body.
The original binaries and compiled runtime fixtures remain unrun.

Shared Debug and Release builds pass, along with both existing import-gated Debug checks and all six SafeSEH entries.
Both reset regression pairs and both receive-dispatch regression pairs also pass.
These bounded checks do not prove all integer states, arbitrary physical frame identity, faults, or runtime equivalence.

## Model reset and channel smoothing

Three complete bodies add 877 native bytes and 263 instructions. The core total becomes 797 bodies, including ten application bodies.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0052D910..0052DBA1` | `TrackInitialModel::reset_0052d910` | 658 |
| `0052DBB0..0052DC6F` | `TrackInitialModel::smooth_0052dbb0` | 192 |
| `0051BDE0..0051BDFA` | `TrackResetChannels::read_0051bde0` | 27 |

The track initializer calls the reset. The native vtable function at `004F6200` and wrapper at `0052D210` also call it.
Those two callers propagate its raw EAX result. The source retains that result through every reset exit.
The existing eleven-byte state setter at `005A1730` now preserves incoming EAX, without another body count.
Its original instruction body contains only the state write and return.

The reset retains the forward 152-byte backup copy and continues with the original backup pointer.
Its virtual callback receives the model. Its coordinate call uses the existing twelve-word writer packet.
The first flag read uses the incoming low byte. A later low-byte read follows the coordinate call.
The actual incoming word then becomes floating-point scratch and remains an output address for the two quantized packet builders.

The source retains the ordered x87 projections, the non-popping store, both angle branches, and the late model-state read.

All three packet modes retain their native output pointers, tick calls, receiver arguments, and complete receiver results.
Unknown modes retain the original state-setting path and raw EAX arithmetic.
The smoothing body retains three channel streams and the fourth filtered stream, including adjacent output words and the native x87 gate.
The channel reader retains its late second output-pointer read, ordered overlapping writes, and full final-word return.
Three new constant views remain undefined and unsized. No new data owner enters the count.

The mode query, packet builders, and receivers remain genuine ABI-only dependencies. This batch does not make the full reset graph linkable.
Private evidence remains in `.local/core/track-reset`.
Whole PE, Ghidra, COFF, typed-interface, and complete source checks cover the three new bodies and the existing state setter.
Each shared configuration passes 387 bounded instruction comparisons and three changed-instruction checks.
The comparisons cover all reset modes, four x87 status classes, overlapping frame copies, flag changes, incoming-word writes, packets, returns, and stack cleanup.

Separate comparisons cover channel-output aliases and the existing setter's incoming EAX values.

The checks compare ordered x87 operations, physical memory operands, raw reads, and symbolic stores. They do not calculate floating-point results.
External providers use bounded models. Unseeded symbolic addresses contain zero.
These checks do not prove general equivalence, valid storage for every alias, arbitrary physical frame identity, floating-point exceptions, or runtime equivalence.
Shared Debug and Release builds and all new-body proofs pass.

No original binary, original DLL, model callback, or new runtime fixture runs.

## Reset modes and packet builders

Thirteen complete bodies add 1,209 native bytes and 362 instructions. The core total becomes 811 bodies, including ten application bodies.

| Native entry | Source body | Bytes |
| --- | --- | ---: |
| `005A1F80` | `track_reset_mode_005a1f80` | 73 |
| `005A1FD0` | `track_reset_supported_005a1fd0` | 3 |
| `005A1FE0` | `track_reset_ratio_valid_005a1fe0` | 82 |
| `005A1F00` | `track_reset_frame_mode_005a1f00` | 52 |
| `005A1F40` | `track_reset_frame_aligned_005a1f40` | 50 |
| `005A2980` | `build_track_reset_packet_005a2980` | 575 |
| `005A2BC0` | `build_track_reset_three_005a2bc0` | 77 |
| `005A2C10` | `build_track_reset_two_005a2c10` | 52 |
| `00516DFA` | `quantize_track_reset_position_00516dfa` | 15 |
| `005BEAC0` | `pack_track_reset_value_005beac0` | 45 |
| `005A1880` | `TrackResetReceiver::receive_three_005a1880` | 67 |
| `005A18D0` | `TrackResetReceiver::receive_two_005a18d0` | 53 |
| `0052E210` | `TrackResetModelPredicate::flags_0052e210` | 65 |

The recovered reset at `0052D910` calls the mode query, packet builders, and receivers.
The three-byte provider at `005A1FD0` really sets AL to one. It is not a substitute implementation.
C++ contains the control flow, volatile field access, bit packing, and signed clamps.
Narrow instruction fragments retain ordered x87 operations and native call packets.
The fifteen-byte quantizer retains its complete intrinsic tail to the canonical conversion provider.

The packet builder retains both writes to its actual first incoming word.
It captures the model pointer only after the count call, tick call, and previous packet-word read.
The output pointer remains separate from the writable incoming word.
The smaller builders reload actual output-pointer words after their calls.
Both receivers retain interleaved incoming reads and field stores, with complete second-word EAX results.
The mode helpers retain native status masks, parity branches, and pending x87 values.

Private evidence remains in `.local/core/track-reset-next`, including `static-evidence.txt`, complete exports, and the two check scripts.
Complete source, PE, Ghidra, COFF, typed-interface, dependency, and canonical archive-provider checks pass.
Each shared configuration passes 336 bounded decoded comparisons and three changed-instruction checks.
The cases include independent status combinations, count and tick changes, output-pointer changes, signed bounds, and raw signaling-NaN words.
The comparisons retain physical FP operands, operation order, symbolic stores, incoming-word changes, packets, complete receiver results, and cleanup.

Readonly literals use actual PE bytes. Descriptor fixtures use decoded initializer inputs and exact integer bounds.
Their finite reference arithmetic does not prove native numeric initialization or general floating-point equivalence.
Only actual callee FLOAT words and the established pending-angle slot receive address normalization.
The checks do not prove arbitrary accumulated-stack inspection, floating-point exceptions, all integer states, or runtime equivalence.

Seven descriptor views and two scale views remain undefined and unsized. No new data owner enters the count.
Their native initialization remains unrecovered, so the complete reset graph still cannot link.
Shared Debug and Release builds, all new-body checks, and both existing import-gated Debug checks pass.
All six SafeSEH entries remain present. No original binary, provider, or new runtime fixture runs.

## Packet-builder result correction

The complete native virtual method at `004F6200` calls the extended receiver at `004F6284`, then propagates its raw EAX result.
That receiver propagates results from the existing builders at `005A2BC0` and `005A2C10`.
Both source builders now return their final conversion word as a full DWORD.
This correction adds no recovered body or data owner. The total remains 811 core bodies.

Each shared configuration passes 336 decoded comparisons and five changed-instruction checks, including both builder results with high return bits.
The existing reset retains every machine-code byte and relocation site. Only the two callee return-type symbol names change.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
These bounded checks do not establish numeric equivalence, arbitrary physical frame identity, or runtime equivalence.
No original binary, provider, or new runtime fixture runs.

## Reset descriptor startup

Six complete bodies add 526 native bytes and 152 instructions.
The core total becomes 817 bodies, including ten application bodies.
Two five-byte tail jumps add ten glue bytes without another body count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005A1D30..005A1DDF` | `initialize_track_reset_descriptors_005a1d30` | 176 |
| `005BEA40..005BEAB5` | `initialize_track_reset_descriptor_005bea40` | 118 |
| `005A1A70..005A1A82` | `initialize_track_reset_linear_scale_005a1a70` | 19 |
| `005A1AD0..005A1AE2` | `initialize_track_reset_angular_scale_005a1ad0` | 19 |
| `006C72B0..006C72C3` | `crt_x87_acos_006c72b0` | 20 |
| `006C72CD..006C737A` | `crt_x87_acos_kernel_006c72cd` | 174 |

The actual initializer call at `0055D1A1` reaches the seven-descriptor setup.
CRT slots `0071DFC0` and `0071DFC8` target the scale glue at `005A1A60` and `005A1AC0`.
These observations add no initializer-array owner.
The complete setter audit covers seventeen calls in three callers.
No observed caller consumes the residual setter or startup EAX, so their C++ interfaces use void returns.
These interfaces do not promise residual native EAX to new callers.

C++ retains the initialization packets, unsigned shift wrap, low-byte sign gate, and ordered descriptor stores.
The setter overwrites its actual fifth incoming word before the later FILD reads that same word.
It reads the descriptor pointer and span at their native late points.
The intrinsic retains its original register, flags, x87, and existing-frame interface through exact instruction fragments.
It uses canonical classifier, control, and error providers, not host math or an approximate formula.

Ten complete mutable owners add 181 bytes.
Seven 24-byte descriptors begin at `00E0B640`, `00E0B65C`, `00E0B68C`, `00E0B6A4`, `00E0B6C0`, `00E0B6DC`, and `00E0B704`.
Two four-byte scales begin at `00E0B6BC` and `00E0B6F4`.
These 176 bytes occupy native zero-initialized writable storage. Separate neighbor writes and all-byte references establish their boundaries.
The mutable name at `0075CC80` owns only five bytes, including the terminator. The following eleven zero bytes remain unowned.
Range views at `006F6EDC` and `006F6EE0` remain undefined and unsized.

Private evidence remains in `.local/core/track-reset-startup`, including the caller, ownership, and name-reference audits.
Complete PE, Ghidra, COFF, typed-interface, dependency, data, and canonical archive-provider checks pass.
Both configurations retain all 194 intrinsic bytes and thirteen relocated targets, including the waiting FSTCW bytes.
Each shared configuration passes 140 composed instruction comparisons and rejects five decoded mutations.
The existing thirteen-body reset regression passes 336 comparisons and five mutations in each shared configuration.

The comparisons retain physical FP operands, operation order, raw packets, incoming-word changes, and all descriptor fields.
They compose the actual compiled classifier and control helpers.
They compare symbolic expressions and do not calculate transcendental results numerically.
Exceptional paths use bounded status inputs, while exact bytes cover all intrinsic paths.
The checks do not establish arbitrary frame identity, all floating-point exceptions, complete provider internals, or runtime equivalence.

Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
The complete reset graph still requires unresolved model, frame, and runtime providers before it can link.
No original binary, provider, or new runtime fixture runs.

## Extended model receive graph

Three complete bodies add 853 native bytes and 289 instructions.
The core total becomes 820 bodies, including ten application bodies. No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005A1740..005A1800` | `ServerModelReceiver::receive_extended_005a1740` | 193 |
| `005A2530..005A2718` | `build_track_reset_extended_005a2530` | 489 |
| `005F74C0..005F756A` | `extract_track_frame_angles_005f74c0` | 171 |

The existing receive dispatcher calls the receiver at `0054588C`.
Fresh references also show calls at `0055C495` and `004F6284`.
The complete virtual method at `004F6200` propagates EAX after that last call.
The receiver declaration now exposes the complete DWORD result. Its calling convention and receiver layout remain unchanged.

The receiver captures its input before the first state store and copies sixteen DWORDs forward.
It reads the header after the copy, then reloads the mode after the count store.
Each builder branch returns its complete result. The remaining branch returns the current mode word without an enum restriction.

C++ retains the packet fields, bit operations, branches, and native read and store order.
Narrow instruction fragments retain raw call words and ordered x87 operations.
The builder reads its input after the count call and its actual model word after the packet stores.
The angle outputs overwrite its actual first incoming word and two adjacent scratch words.
The final distance store overwrites its actual second incoming word.

The extractor captures its frame and first two output pointers before the first FP store.
It reads the third pointer late on each branch and retains both conditional stores to the third output.
The regular return preserves the second pointer's upper bits and the complete AX status.
The other return preserves the full masked status result.
The source retains the native parity condition instead of a guessed numeric threshold branch.

The graph reuses canonical count, pack, quantize, coordinate-builder, and integer-conversion providers.
It reuses the existing threshold, one, zero, and multiplier owners.
The angle view at `006F4A4C` remains undefined and unsized.
The virtual frame provider remains a genuine slot `1C` call, without a substitute model.

Private evidence remains in `.local/core/extended-receive`, including complete exports and `evidence.md`.
Complete PE, Ghidra, COFF, typed-interface, dependency, source-timestamp, and canonical archive-provider checks pass in both shared configurations.
Each configuration passes 409 composed instruction comparisons and rejects five decoded mutations.
The comparisons cover modes, overlapping packets, incoming-word aliases, late model reads, axis branches, raw packets, physical FP operands, and full EAX.
They compose six actual canonical count and builder bodies.

The existing fourteen-body receive-dispatch check also passes in both shared configurations with the corrected exact receiver type.
The native builder retains 52 bytes of pending arguments, while the source cleans each call packet separately.
The proof covers known callee operands and bounded aliases, not arbitrary access to accumulated arguments or private compiler locals.
Symbolic frame and integer-conversion boundaries do not establish numeric transcendental results or runtime equivalence.

Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
The complete game still requires unresolved model, frame, state, and runtime providers.
No original binary, provider, or new runtime fixture runs.

## Extended frame decoder

Four complete bodies add 810 native bytes and 233 instructions.
The core total becomes 824 bodies, including ten application bodies. No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005A0390..005A0581` | `ServerModelDecoder::decode_extended_005a0390` | 498 |
| `005A2D70..005A2DA7` | `decode_extended_frame_005a2d70` | 56 |
| `005F5A60..005F5A8E` | `write_track_quaternion_005f5a60` | 47 |
| `005F6E40..005F6F10` | `write_track_quaternion_matrix_005f6e40` | 209 |

The position jump at `005F5A30..005F5A34` remains uncounted glue into the existing canonical position writer.
The decoder retains its full DWORD result, signed difference gates, late rate reads, forward frame copy, and history updates.
The frame composer retains all seven pending argument words until its final 28-byte cleanup.
The quaternion entry retains its actual incoming-word rewrite and enters the matrix body without another call frame.
The matrix body retains ordered x87 operations and actual rounded argument-word storage.

Private evidence remains in `.local/core/extended-decode`, including complete native exports and `evidence.md`.
Both shared configurations pass complete native and current-code checks, typed interfaces, canonical dependencies, and zero-owner checks.
The shell and glue retain all 52 native bytes and both canonical relocation targets.
Each shared configuration passes 206 composed comparisons. Seven decoded mutations terminate with different observed results.
The comparisons compose seven existing canonical bodies and require all 152 frame bytes before the forward copy.

Stack assertions retain the position, quaternion, and velocity packet epochs, plus the shared quaternion and matrix entry frame.
FP values remain symbolic. Numerical geometry, FP exceptions, general read traces, arbitrary frame aliases, and runtime equivalence remain outside the proof.
At that checkpoint, the genuine coordinate converter remained unresolved, without a substitute geometry model.
Both shared builds, canonical archive checks, import-gated Debug checks, and all six SafeSEH entries pass.
No original binary, provider, or new runtime fixture runs.

## Native coordinate converter

Three complete bodies add 5,965 native bytes and 1,802 instructions.
The core total becomes 827 bodies, including ten application bodies. No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `0051370A..00513E9F` | `convert_track_position_0051370a` | 1942 |
| `0051413A..005144F9` | `select_linked_track_surface_0051413a` | 959 |
| `005144FA..005150F1` | `search_track_position_005144fa` | 3064 |

The existing position writer now calls the genuine converter, not a geometry model.
C++ retains the branches and loops. Instruction fragments retain ordered x87 operations, raw packets, and actual incoming-word storage.
The public and linked entries receive seventeen words. The search entry receives twenty-two words.
The public and search entries return full EAX. Both actual linked-entry callers ignore its residual EAX.

The no-link search path retains its captured boundary index and strip pointer across the height stores.
Only the actual linked-call path reloads these incoming words at native instructions `00514A46` and `00514A51`.
Two regression cases retain output-pointer aliases that exposed incorrect unconditional reloads during review.
The linked traversal reads its next node after all fourteen accepted output stores.
The surface and wrap calls retain their complete pending packet until the original 32-byte cleanup.

Private evidence remains in `.local/core/coordinate-converter`, including complete exports, `evidence.md`, and the root review.
Both shared configurations pass complete native/current code, helper, relocation, typed-interface, existing-table, and zero-owner checks.
Each configuration passes 55 composed comparisons and rejects eleven decoded mutations through different normally returned observations.
The prior decoder graph also passes its 206 comparisons, seven mutations, and exact 52-byte shell/glue checks in both configurations.
Nineteen providers remain unique in both shared archives. No new import or data owner enters this batch.

The FP trace compares operation order, physical operands, widths, raw bits, and packets.
Its binary64 branch guide is not an x87 numeric reference. Six position-writer cases retain an explicit finite integer-conversion boundary.
Private listings must match the selected shared COFF bytes before their scratch-slot identities enter the comparison.
The fallback-distance normalization covers its typed pending packet, not arbitrary private-frame aliases.
Numerical geometry, FP exceptions, general read traces, fault order, and runtime equivalence remain unproven.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The live codec comparison retains its unchanged object and script hashes after the build.
The complete game still requires unresolved model, state, and runtime providers. No original binary, provider, or new runtime fixture runs.

## Short-model decoder and prediction

Nine complete bodies add 2,786 native bytes, 808 instructions, 388 x87 instructions, and 26 calls.
The core total becomes 836 bodies, including ten application bodies. No new data owner enters the count.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `005A0590..005A0759` | `ServerModelDecoder::decode_short_005a0590` | 458 |
| `005A2CC0..005A2D6A` | `unpack_short_frame_005a2cc0` | 171 |
| `0059FAD0..005A002D` | `ShortModelPrediction::predict_0059fad0` | 1374 |
| `005F5A90..005F5ABE` | `write_track_angles_005f5a90` | 47 |
| `005F5D60..005F5E46` | `track_direction_angles_005f5d60` | 231 |
| `005F7200..005F72DE` | `build_track_quaternion_005f7200` | 223 |
| `005F7050..005F714B` | `multiply_track_quaternions_005f7050` | 252 |
| `00516E0A..00516E14` | `unpack_track_position_00516e0a` | 11 |
| `005BEAF0..005BEB02` | `unpack_track_descriptor_005beaf0` | 19 |

The actual receive loop calls the decoder at `00545B61`. The other complete caller calls it at `0055B332`.
Both callers ignore residual EAX, which supports the existing void declaration for this decoder only.
Helper results retain their full native contracts. The two small math entries return through live ST0.

The unpacker replaces its actual seventh incoming word before FILD and retains 36 pending bytes until its final output store.
It captures the third and fourth output pointers before the third store. Later pointer and packet reads remain ordered.
The decoder retains its 152-byte frame without zeroing unwritten fields.
Its two four-word packets remain pending until the packet-sign read and original 32-byte cleanup.

Prediction retains its divided-rate store and actual incoming-word outputs from the direction helper.
At native `0059FE7B` and `0059FF0F`, the rate word becomes the actual temporary-vector pointer before the corresponding FLOAT stores.
Both stores were missing from the first private draft. The final source and two separate mutations cover them.
Quaternion construction retains all three FSINCOS operations and its two pending product packets.
The product retains its incoming-word rewrites, partial-vector pointer reloads, and late output reads.
The angle writer retains 24 pending argument bytes and its private 16-byte quaternion, not a synthetic 40-byte argument packet.

Private evidence remains in `.local/core/short-model-decode`, including full native exports, `evidence.md`, the root review, and shared check commands.
Both shared configurations pass complete native/current code, helper, typed-interface, cleanup, relocation, and zero-owner checks.
Twelve actual canonical providers add 861 checked native bytes and 297 instructions without adding recovery counts.
All 21 graph providers remain unique in both shared archives.
The two live-ST0 leaves retain all 30 native bytes and the one canonical target relocation.

Each configuration passes 216 composed comparisons and ten normally returning decoded mutations with different observations.
The cases cover all 808 native instruction sites and both directions of every native conditional branch.
The checks compare actual incoming words, visible stores, packets, helper results, preserved registers, ESP, and ordered FP operations.
Cases include callback changes, frame/model overlap, output/packet overlap, and bounded actual-argument aliases.
Private scratch listings must match every selected shared instruction byte before their layout metadata enters the comparison.

The coordinate writer, background query, reset callback, finite integer conversion, and compiler checks remain explicit proof fixtures.
Descriptor setup uses native inputs and PE literals with binary64 calculations. It is not a numeric x87 initializer proof.
The uninitialized private-byte fixture uses 0xCC. Production source does not initialize those fields.
Three literal views at `006F6F20`, `006F6EA0`, and `006F6EA4` remain undefined and unsized.

The binary64 branch guide does not prove 80-bit results, rounding modes, FP exceptions, NaN payloads, or transcendental range flags.
General reads, arbitrary private-frame aliases, fault order, and runtime equivalence remain unproven.
An output alias to the product's second incoming word can reinterpret private pointer bits as FLOAT and remains outside the proof.
The mutations change decoded rows, not physical COFF bytes.

Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The earlier decoder retains 206 comparisons and seven mutations. The coordinate graph retains 55 comparisons and eleven normally returning mutations.
Both physics structural gates and the preserved codec-input hashes pass after the shared build.
At that checkpoint, the long codec comparison remained live and uncounted. Both configurations later passed all 119 cases and three mutations.
No original binary, provider, or new runtime fixture runs.

## Short-model provider composition

This proof update adds no function, source implementation, data owner, import, or runtime fixture.
The recovery total remains 3,826 bodies. Both selected providers already have canonical source.
The new comparison replaces the coordinate-function and background-function fixtures with their actual native and compiled bodies.

| Existing provider | Native range | Bytes | Instructions |
| --- | --- | ---: | ---: |
| `calculate_track_coordinates_005150fa` | `005150FA..005155B7` | 1214 | 404 |
| `in_background_005f8870` | `005F8870..005F8887` | 24 | 9 |

The actual coordinate path also composes boundary query `005195D0` and surface dispatcher `00513EAA`, including its two internal case blocks.
Sixteen existing providers contribute 2,804 native bytes and 931 instructions. The nine short-model bodies retain their 2,786-byte, 808-instruction inventory.
Twenty-five graph roots remain unique in both shared archives. The two internal surface entries remain local to their canonical object.

The coordinate writer retains fourteen public words, eleven output pointers, the packed EAX result, and late pointer reads.
Its incoming words become raw coordinate and fraction scratch at their native epochs.
The seven-word surface packet remains pending through the post-call loads until the original 28-byte cleanup.
The trace checks the physical station-word address before it assigns that word a pending-packet identity.
The background query captures the full thread identifier before the OS call. Only AL enters the decoder's actual boolean contract.
The PE import descriptors bind native IAT `006E924C` to `kernel32.dll!GetCurrentThreadId`.

Private evidence remains in `.local/core/short-model-provider-closure`, including `evidence.md`, `inventory.js`, `check-streams.js`, and the root shared review.
Both shared configurations pass native-span, compiled-byte, helper, typed-interface, stack-cleanup, target, and surface-table checks.
Literal checks cover 1,920 bytes and 31 canonical target relocations.
The separate 29-byte surface dispatcher check permits its actual near-to-short JA change to a local RET.
It checks the condition, RET target, remaining instruction bytes, and both table relocations. It does not claim complete byte identity for that dispatcher.

Each shared configuration passes 280 composed comparisons and sixteen normally returning decoded mutations with different observations.
Before mutations, cases visit all 808 short-model instructions and all 413 instructions in the two newly composed providers.
They cover both directions of every conditional branch in those eleven bodies, not every canonical-helper path.
Cases include linear and curved rows, wraps, cache reset, strip and boundary walks, output aliases, incoming-word aliases, and callback changes.
Private listing instructions must match the selected shared object bytes before their scratch offsets enter the trace.

The nonempty track records are private operand fixtures, not original assets, a replacement loader, or proof of track startup.
The OS result, finite integer conversion, model virtual-reset callback, and compiler checks retain explicit fixture boundaries.
The actual track state and surface tables retain their existing owners. No storage extent is inferred from the fixtures.
The binary64 guide selects bounded branches and memory values. It does not prove x87 numeric accuracy, rounding modes, exceptions, NaN payloads, or range flags.
General reads, arbitrary private aliases, faults, nontermination, and runtime equivalence remain unproven. The earlier explicit 0xCC fixture limit also remains.

All 32 frozen production, header, and earlier-proof inputs retain their hashes before and after the shared checks.
No production build was necessary for this proof-only update. No original executable, DLL, or provider runs.

## Short-model virtual reset targets

Seven complete bodies recover the real reset targets and their two table-publication loops.
The native spans contain 201 bytes, 59 instructions, eleven calls, and one x87 instruction.

| Native range | Recovered entry | Bytes |
| --- | --- | ---: |
| `004F5950..004F5968` | `publish_server_auxiliary_004f5950` | 25 |
| `00562E60..00562E78` | `publish_client_auxiliary_00562e60` | 25 |
| `0059FA80..0059FA8B` | `ServerResetAuxiliary::reset_0059fa80` | 12 |
| `00566AD0..00566AD2` | `ClientResetAuxiliary::reset_00566ad0` | 3 |
| `0053D4D0..0053D53A` | `ServerResetRace::reset_model_0053d4d0` | 107 |
| `0053B6A0..0053B6AD` | `SessionResetAccess::query_0053b6a0` | 14 |
| `00534A90..00534A9E` | `ModelResetFlags::mark_00534a90` | 15 |

The five-byte jumps at `004F5940` and `00562E50` remain uncounted startup glue.
Startup cells `0071CE84` and `0071D858` lead to the publication loops.
Each loop writes 48 table pointers with stride `0x32C` into the existing server or client storage view.
Table words `006F3DF0` and `006F5E1C` bind the actual reset slots to `0059FA80` and `00566AD0`.
The client target is a genuine native `RET4`, not an invented reset stub.
The server target preserves the original argument packet through the race-interface virtual tail.
The observed race publication binds slot `+0x28` to `0053D4D0`; it does not prove unique global dispatch.

The reset body retains separate phase queries and loads its actual public index after the first query.
Session query and mark calls retain their pending index words before the session getter runs.
The query preserves the index's upper 24 bits. The flag writer returns the index captured before its byte store.
The final timestamp store retains the saved race pointer, saved index, live ST0, and full time-provider EAX.
Readable C++ holds the loops and branches. Small assembly islands retain physical words, raw results, and true tails.

Private evidence remains in `.local/core/short-model-virtual-reset`.
Root checked complete native spans, the publication chain, all seven Ghidra completions, and explicit discard of read-only program changes.
Both shared configurations pass complete PE, selected COFF, helper, padding, typed-interface, cleanup, and branch-target checks.
Every executable relocation binds its actual field, type, symbol, and encoded addend.
Selected objects must be newer than their source and recursive quoted headers. Duplicate compiler helpers must match before reuse.
Sixteen graph entries remain unique in both archives. Three new state views remain undefined and unsized.

Each shared configuration passes 119 composed comparisons and eight normally returning decoded mutations with changed observations.
Cases visit all 88 native instructions and both directions at eight conditional sites across the sixteen-entry graph.
Seven existing canonical providers run as decoded code, not function-result fixtures.
Checks compare full EAX, ESP, preserved registers, public writes, late provider changes, and ordered floating-point operands.
The direct flag-writer regression aliases its destination with the actual incoming index word.
The mutations change decoded instructions, not physical object bytes.

No new data owner, import, runtime fixture, or original execution is required.
Both builds, import-gated Debug checks, all six SafeSEH entries, physics structure, preserved inputs, and repository privacy pass.
The core total becomes 843 bodies, including ten application bodies. The project total becomes 3,833.

Complete startup, other table slots, and the larger publication bodies remain unresolved.
The earlier decoder comparison still uses its separate virtual-reset fixture; this batch does not extend that comparison.
The finite binary64 guide does not prove numeric x87 accuracy, control-word behavior, or exceptions.
Compiler checks, general reads, arbitrary private-frame aliases, faults, concurrency, and runtime equivalence retain explicit limits.

## Short-model reset composition

This proof-only update adds no recovered body, source implementation, storage owner, import, or runtime fixture.
The project total remains 3,838. The core total remains 843, including ten application bodies.
The new comparison replaces its virtual-reset fixture with the actual published targets.
The earlier comparisons remain unchanged regression inputs with their original limits.

The selected graph contains 39 existing bodies, with 5,889 native bytes and 1,825 instructions across 28 source units.
It adds fourteen existing entries to the earlier comparison: 299 native bytes and 86 instructions.
These include the seven reset/publication bodies listed above and seven canonical providers.
The providers are phase `00544E60`, count `00544E90`, session `00538AC0`, mark `0053B550`, time `00509A20`, race `00538AE0`, and rate `005F7C50`.

Each case runs an actual 48-record publication loop before the decoder.
Actual PE table words select server target `0059FA80` or client target `00566AD0`.
The server path reaches `0053D4D0` through the canonical race getter and the observed race table slot.
The client path retains its genuine `RET4` and full incoming EAX.
No invented reset callback writes remain in this comparison.

Both shared configurations pass 400 comparisons and eleven normally returning decoded mutations with changed observations.
Cases visit all 86 instructions and both directions at eight conditional sites in the fourteen added entries.
They do not cover every path across all 39 bodies.
Cases use indices 0, 23, and 47, both array publications, and independent background-query outcomes.
They retain actual packets, raw intermediate EAX, timestamp addresses, ordered FP operands, ESP, and distinct preserved registers.

Every actual or fixture call has a unique active return token tied to its actual next instruction.
True tails inherit that token. Each return must consume the correct token once, including publication and final root returns.
The Debug stack-pointer check requires actual equality.
A wrong-cleanup probe and a lost-return-word probe receive no semantic mutation credit.
The eleven credited mutations all reach valid root continuations and change observations. They change decoded instructions, not object bytes.

Both configurations pass complete selected PE, executable COFF, helper, padding, typed-interface, physical-relocation, and recursive source-freshness checks.
Debug checks 577 executable relocations. Release checks 316.
Twelve Debug RTC metadata regions retain separate typed checks for 533 data bytes and 35 data relocations. Release has none.
Four copied-buffer metadata negatives receive structural rejection credit only. False instruction decodes in metadata receive no executable coverage credit.
Both archives retain 39 unique graph roots. Three unresolved reset views remain undefined and unsized.

The unchanged provider regression passes 280 cases and sixteen mutations in each shared configuration.
The unchanged reset regression passes 119 cases and eight mutations in each shared configuration.
All 152 frozen source, header, proof, and listing inputs retain their hashes. The earlier 32-input and 50-input checks also pass.
Private evidence remains in `.local/core/short-model-reset-closure`; the separate root shared review remains local.
No build or runtime check was necessary because production code did not change. No original executable, DLL, or provider runs.

The OS result, finite integer conversion, other compiler checks, descriptor seeds, and nonempty track rows retain explicit fixture boundaries.
Race, session, flag, and table operands retain bounded publication prerequisites. They do not prove complete startup or storage ownership.
Numeric x87 accuracy, general reads, arbitrary private-frame aliases, faults, concurrency, and runtime equivalence remain unproven.

## Window and keyboard input lifecycle

Nine complete bodies retain window input setup, cleanup, keyboard hooks, and key-state changes.

| Address | Bytes | Instructions | Recovered behavior |
| --- | --- | --- | --- |
| `0060E2B0` | 78 | 19 | Publish the outer callback and begin keyboard input |
| `0060E300` | 239 | 69 | Position the cursor and load window resources |
| `0060E3F0` | 188 | 60 | Restore window hooks and release resources |
| `005CFF90` | 80 | 20 | Clear input state, initialize the signal and ring, and install the keyboard hook |
| `005CFFE0` | 12 | 2 | Clear the active byte and restore the keyboard hook |
| `005D1260` | 126 | 37 | Install the callback and apply initial lock-key state |
| `005D12E0` | 49 | 19 | Restore the previous keyboard callback |
| `005D0230` | 234 | 54 | Apply modifier or toggle bits and retain the full key index |
| `005D0320` | 137 | 33 | Release modifier bits and retain the full key index |

The bodies contain 1,143 native bytes and 313 instructions.
The cleanup body has two ranges. Six intervening NOP bytes add no instruction or body credit.
The source retains actual incoming words, late resource reads, the eight-byte POINT, and late cleanup handles.
Short assembly fragments retain physical call packets. The remaining behavior uses readable C++.
Existing menu, overlay, and ring views retain their canonical declarations. No state owner enters the batch.
The published callbacks at `005D1320` and `0060FE10` remain unimplemented and uncounted.

Fresh Ghidra listings, physical PE bytes, bounded caller audits, and the accepted private proof remain in `.local/core/window-input-startup`.
The private freeze binds 364 inputs and proof artifacts.
Separate actual-build evidence remains in `.local/core/window-input-startup-shared`.
An initial inventory failed exact timestamp comparison because JavaScript rounded nanosecond integers.
The corrected parser retains exact decimal strings. The failed receipt and inventory remain separate historical evidence.

Both actual shared configurations pass 1,225 comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit all 313 new native instructions and both directions at all 28 new conditional sites.
Five canonical providers and the genuine Main import tail also enter the comparison without new recovery credit.
The existing clear loop adds one covered conditional site.
Every owned return checks its physical continuation, stack position, and saved registers.
Ordered external writes, call packets, public writes, and final public words enter the observations.

Whole objects retain 52 function or helper streams per configuration.
Debug binds 372 executable relocations, 14 RTC data fields, and 17 switch data fields.
Release binds 221 executable relocations and 17 switch data fields.
Separate typed metadata binds 540 Debug and 12 Release relocations. Compiler data receives no runtime or native instruction credit.
Three return-owner diagnostics and separate typed-data controls receive rejection credit only.
Actual MSBuild commands, recursive inputs, source freshness, compiler identities, and unchanged before-and-after inputs pass.
Both archives retain sixteen unique selected providers, bridges, and callers. Twelve new input views and callback declarations have no owner.
Eight Windows API names enter the archive's undefined-symbol set. No custom game import enters the batch.
Both builds, import-gated Debug checks, and six SafeSEH entries pass.

Windows API results remain explicit fixtures. The comparison uses one saved-register seed and does not run the published callbacks.
POINT and public-word mutations share callback epochs but do not prove arbitrary physical aliases.
Read multiplicity, general frame aliases, actual Windows behavior, faults, threads, and runtime equivalence remain unproven.
No original executable or DLL runs. The complete game remains unrecovered and does not link as a game executable.

## Background queue identity

`task_callback_0055cef0` now uses the existing network queue declaration for native address `00C067EC`.
The duplicate core declaration is gone. No storage owner or recovered body enters this correction.
Both library builds and the bounded code/data checks pass. Metadata, ownership, and complete component compatibility remain unqualified.
The [network evidence](networking.md#canonical-client-queue-reference) records the native operand, changed relocation, archive coverage, and retained reader failure.

## Profile constructor provider limits

Static inspection captures the actual constructor providers before the next queue-getter build.
The target is the RTS constructor at `10012760..100127AC`.
Each archive contains one provider, and its payload matches the standalone object.
Debug spills incoming `EDX` at entry stack offset `-0C` and adds runtime-check code.
Release preserves incoming `EDX` through registration and combines two native BYTE stores into one WORD store.
Neither provider matches the complete native instruction sequence.

The registration, deferred-registration, and name-validation bodies match all 941, 191, and 163 native bytes after relocation binding.
Those matches explain selected early register effects, not complete caller or provider equivalence.
The pending Main constructor at `00559EE0` remains private and uncounted.
No storage owner, interface adapter, or source correction follows from this inspection.

Private evidence remains in `.local/core/audio-bool-profile-current-provider-v1`.
The capture SHA-256 is `83403442639a8f3d049e4d35863688915626e119cfbc8ca0fd5be67c828564d1`.
The dependency comparison SHA-256 is `16d424c8ecfd0ff64600865081ee6231eff1276a5e6671e932bf7dfece9474bf`.
These receipts describe their captured build state. No original code or recovered runtime runs.

### Private constructor emission probes

Two private source variants target the complete RTS constructor at `10012760..100127AC`.
Both variants compile in Debug and Release. All four bodies contain the same 77 executable bytes and 32 instructions.
The native body also contains 77 bytes, but only 25 instructions. After relocation binding, 69 byte positions differ.
Explicit volatile parameter views produce no executable change from the first variant.

The candidates save four registers instead of one and push the registration argument after the field stores.
The registration packet occupies entry `ESP-14h`, rather than native `ESP-8`.
Registration receives the value option in EDX instead of the default option.
The candidates also retain the receiver in ECX, move the zero XOR, and replace native stack cleanup with POP ECX.
Separate BYTE clears match their intended widths, but do not repair these frame, register, and flag differences.
Neither variant qualifies as a recovered function. Shared source and recovery counts remain unchanged.

Evidence remains in `.local/core/rts-profile-constructor-native-candidate-v2/inspection-v1`.
The report SHA-256 is `235f3b0e8c7af03fd81d89d8962f8cc6b14da68f2d50a3e1d53caa29b021f150`.
Independent inspection matches 59 selected input sizes and hashes, 22 retained artifacts, and both complete disassemblies.
No original component or recovered runtime runs.

### Constructor-language negative result

A private derived type adds a genuine C++ constructor without fields, virtual functions, or shared header changes.
Both isolated compilations pass their size, alignment, trivial-base-construction, and non-polymorphic assertions.
Both emitted bodies still equal the previous 77-byte, 32-instruction variant, including its two relocation bindings.
Native-address binding also leaves those streams equal to the previous variant, not the native constructor.
Genuine constructor syntax alone does not repair the frame, registration packet, registers, or flags.
This hypothesis family stops without a shared implementation or recovery-count change.

The current TAPI source caller supplies value option `2` and default option `0`.
Those unequal values expose the candidate's wrong EDX value at registration. No new native TAPI caller comparison follows.
The private type does not establish a valid derived-object lifetime over existing canonical storage.

Evidence remains in `.local/core/rts-profile-constructor-language-compile-prep-v1/inspection-v1`.
The report SHA-256 is `85637791635c3ce2631c560c914beeb854c01cf94a7024b7c3a3b588c4d1773a`.
Independent inspection matches 26 artifacts, 163 selected input sizes and hashes, and both complete physical code streams and relocation records.
No original component or recovered runtime runs.

## BGCar loading-registration startup route

Static evidence connects the Main entry path to the original BGCar registration table cell.
PE entry `006C6600` contains a call at `006C66A5` to initializer runner `006C7A92`.
The complete 45-byte runner passes `0071B000..0071E7B0` to the complete 26-byte walker at `006C7BB6`.
The retained 301-byte entry slice and both helper spans match the original image bytes.

The passed range contains 3,564 DWORD cells.
Cell `0071E464`, at zero-based index 3,353, initially contains wrapper address `005BEEB0`.
Its five-byte direct jump reaches the complete 40-byte registration at `005BEEC0`.
That registration stores name address `00752F24` and factory address `005BEDE0` in receiver fields at `00EE1058`.
The name bytes contain `BGCarDescriptor` and a null terminator.
The registration links the old head before it publishes the receiver, unlike the retained generic constructor.

Main thunk `005CFCEA` uses IAT cell `006E96E0` for the named RTS import `?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ`.
The static export matches ordinal 224 and address `10001AC0`.
The getter returns head-slot address `1002FD8C`, not the stored head.
The observed receiver fields `00EE1058..00EE1063` occupy writable virtual-zero image storage.
This twelve-byte window does not establish complete class size or lifetime.
The passed initializer range does not establish a source table owner.

The route remains conditional on earlier startup calls and callbacks.
Those operations can fail, not return, or change the table and the walker end argument.
A physical cell index does not prove runtime traversal, registration order after mutation, or final loader selection.
Four retained LLVM commands returned zero. Independent inspection matches all eleven current checker input identities.
No original component or recovered runtime runs. This evidence adds no recovered body or replacement component.

Private evidence remains in `.local/core/bgcar-loading-startup-route-v1/route.json`.
Its SHA-256 is `e881b33a896b6aabac1056014e7585ad9c3c992542928d2cd1c9191af610823c`.

### Private registration emission result

One readable C++ translation unit emits the initializer and its tail-jump wrapper in both isolated configurations.
After native address binding, both complete bodies match all 45 original instruction bytes.
The initializer retains six DIR32 fields and one REL32 call to the distinct Main getter thunk.
The wrapper retains one REL32 jump to the defined initializer, without another return slot.
Registers, flags, memory-access order, and fault stages match under the stated placement and provider bindings.
No frame, saved register, helper, RTC contribution, or state owner enters either object.

Debug contains eight explicit CC padding bytes between its two bodies.
Release contains separate five-byte and forty-byte COMDAT code sections without padding.
Neither object establishes the original wrapper-before-initializer image layout.
All physical headers, sections, relocations, symbol records, and string bytes receive coverage.
Discardable debug records remain metadata, not recovered instructions or runtime state.

The first inspection reader fails because its byte-column parser skips full-width instructions.
The corrected reader reuses both retained Debug logs and runs only the two remaining Release LLVM commands.
All four actual LLVM commands return zero. No compiler retry occurs.
Independent inspection matches all 173 selected inputs and 23 retained artifacts.

Evidence remains in `.local/core/bgcar-loading-initializer-compile-prep-v1/inspection-v2`.
The report SHA-256 is `bb01931f85ceacfe818b879d542f1a455b1f3d48607b4bf109bf60a23ff2c307`.
Normal-build adoption, source alias rules, alignment, extent, lifetime, dependency providers, and final linked mapping remain open.
This private result changes no production source or recovery count. No original component or recovered runtime runs.

### Normal library adoption

[bgcar_loading_init.cpp](../src/core/bgcar_loading_init.cpp) now supplies the initializer at `005BEEC0` and wrapper at `005BEEB0` in both normal library builds.
The header retains four undefined dependencies: receiver storage, name storage, factory, and the distinct Main getter thunk.
It defines no complete registry class, storage owner, copied name, factory, import slot, or CRT table entry.

Debug and Release builds pass with zero warnings and errors.
Both actual objects match the private executable sections, physical relocation fields, and public symbol positions.
The complete 40-byte initializer and five-byte wrapper therefore retain their native bytes after address binding.
All physical object bytes receive coverage. Debug metadata retains eighteen relocations, and Release metadata retains two.
Metadata shape and directives pass separate checks without a whole-debug-record byte-equality claim across source paths.

Each archive contains one new member and one provider for each new function.
The member payload equals its standalone object. None of the four undefined dependencies receives an archive owner.
All 1,690 other old member payloads remain byte-identical in each archive.
Eleven named assembler members differ only in their four-byte COFF timestamp fields.
The generated recovered project and filter change only by the new source entry.
The existing opt-in Main timestamp target stays unbuilt, and its generated directory contains no files.

The first normal-object checker stops because it reads PowerShell's UTF-16 logs with the default encoding.
A separate reader corrects that decoding and keeps the first source unchanged. No build or compiler retry occurs.
The corrected check passes, and independent inspection matches all 29 fixed input identities afterward.
The result remains in `.local/core/bgcar-loading-shared-v1/qualification-02.json`.
Its SHA-256 is `ebc483520d8ef5635fa8b474c9a7450f2b3ba79f05b523963a60a8944a40f6a5`.

Separate pre-build and post-build captures preserve 3,748 and 3,752 selected build files.
Independent inspection matches all 7,496 pre-build and 7,504 post-build source/copy byte identities.
The post-build capture uses a fresh baseline, not the preservation helper's final-ledger mode.
These bounded observations do not establish complete external-write coverage or transient behavior.

The core total becomes 869 bodies, including ten application bodies. The project total becomes 3,911.
Source alias rules, alignment, extent, lifetime, actual dependency providers, CRT execution, and final component mapping remain unqualified.
No original component, recovered runtime, or behavioral test runs.

### BGCar factory and double-pool frontier

The complete factory at `005BEDE0..005BEEA1` contains 194 instruction bytes, followed by fourteen NOP padding bytes.
Its embedded constructor at `005C0770..005C09DF` contains 624 instruction bytes, including an out-of-line success block after its first return.
That constructor requires the missing double-pool allocator at `0040C090` and initializer at `0040C1F0`.
Fresh bounded reads establish their complete 140-byte and 141-byte bodies, with no padding or external branches.
The two commands return zero, and all 21 selected inputs remain unchanged.
Independent inspection also matches fourteen retained output artifacts.

These helpers reuse the existing pool views and owners, but the four-byte helpers are not substitutes.
The double allocator caches its successful descriptor and retains distinct first and second head loads.
The double initializer caches its bucket base and uses fixed eight-byte cell arithmetic.
The native contracts remain in `.local/core/bgcar-double-pool-frontier-v1/REPORT.md`.
Its SHA-256 is `54e43e4404881672a12462894bdc4d4c9731c6091f0062b50c2dfa7122cf4b85`.

The private pool candidates compile in a separate Win32-context probe but fail native comparison.
Their frame layout, atomic instructions, and incoming-argument scratch writes differ. Debug also retains runtime-check contributions.
An earlier probe stops in an SDK header because it lacks the normal Win32 definitions. Both output directories remain intact.
The inspection receipt is `.local/network/double-pool-readable-v1/inspection-01/result.json`.
Its SHA-256 is `cb35c49ff6439256ed075efd34a9d8d9e12f392922a5d1400c9456350c99a9f5`.
All 291 inspection inputs match before and after the check. Complete metadata semantics and physical partition proof remain unqualified.

A first private readable factory candidate compiles in both configurations but fails native comparison.
It reproduces the incoming-ECX output word through PUSH ECX and restores ECX from that actual word on return.
This result does not prove all source-language or callback alias behavior.
Debug adds field-helper calls. Both configurations differ in saved-register stages, loop instructions, and carry-flag effects.
The candidate therefore stays outside the recovered library.
Its retained report is `.local/core/bgcar-factory-readable-v1/REPORT.md`.
The complete inspection receipt SHA-256 is `deba473b0b834f07c3c5c427220969d42b2da8d4113b3e5a7a6d310f17d362ce`.
All 41 inspection inputs remain unchanged. No compiler retry, normal build, link, or runtime follows.
No factory or pool helper receives recovery credit. The project total stays 3,911.

A later private factory variant replaces seven field-template expressions with one volatile DWORD view.
Both configurations compile once and emit the same 182-byte body, without the field helper or its Debug calls.
The post-allocator cleanup, loop carry flags, register-save timing, and final reference-count operation still differ from native.
The inspection receipt is `.local/core/bgcar-factory-readable-v3/inspection-01/result.json`.
Its SHA-256 is `b12af85265e14fcd03638e87a1fe19997ac1553d58833f3fdb1d2ccf5daf6956`.
Independent inspection matches all 41 current inputs and both complete executable sections.
The helper removal does not qualify the factory, its dependencies, or complete metadata semantics. No recovered-body count changes.

## Game-view pending-byte getter

`game_server_view_pending_00624770` supplies Main `00624770..00624775`, six bytes and two instructions.
The source name describes the byte query, not an original C++ symbol name.
The readable function returns the raw BYTE at `00F9CD7D` in AL without Boolean normalization.
The load preserves EAX's upper 24 bits and the flags. Plain RET then removes the return word.
The body has no helper, frame, scratch write, or additional state read.

The original CALL at `0061D861` reaches this getter within the still-missing gameplay provider at `0061D820`.
The caller tests AL immediately afterward. This edge does not qualify the complete caller or menu tail-transfer graph.

The getter reuses the existing `core::game_view_pending_00f9cd7d` declaration from `network/session_activation.h`.
The existing begin/end phase functions write that same byte. Its complete storage owner remains unresolved.
The new narrow header and source define no storage, initializer, or replacement fixture.

The private pair compiles once per configuration. Both normal library builds also pass.
All four complete physical objects contain the exact six-byte body after one executable DIR32 binding at offset one.
Each defines only the new function and leaves only the canonical byte symbol undefined.
The directives contain only the expected CRT and OLDNAMES defaults.
Private-to-normal differences affect only recorded debug/checksum metadata and associated section auxiliary records.

Each normal archive contains 1,709 members and one getter provider.
All 1,697 old non-MASM payloads remain byte-identical and retain their prior names and order.
Eleven named assembler members differ only in their four-byte COFF timestamps.
The existing phase member's flag symbols, relocations, and payload remain unchanged.
Both archives contain zero definitions for the flag. The getter adds its only new reference member.

The first combined check incorrectly requires one flag reference across every section, including Debug metadata.
Its failed receipt remains unchanged. A separate corrected check requires the exact metadata references and one executable binding.
The correction leaves all source, objects, archives, and frozen V1 inputs unchanged.

The passing receipt is `.local/core/game-view-pending-combined-gate-v2/qualification-01.json`.
Its SHA-256 is `a79007c3a3b593de1513b17d88909033df146889e535a0202bb9cda3d6443af0`.
Independent inspection matched all 87 input identities afterward, including 41 compile-input rows across 39 distinct paths and fourteen compiler outputs.

The pre-build snapshot retained 3,961 files. Independent inspection matched all 7,922 source/copy identities before the shared edit.
Its receipt SHA-256 is `63440ea9a2bebc0ffbc3a871e9ce0f9e9bd1481c8deff38277e2d51b1787f8c7`.
This bounded evidence does not establish complete metadata semantics, archive indexes, or external-write coverage.

The core total becomes 870 bodies, including ten application bodies. The project total becomes 3,918.
Complete gameplay callers, state ownership, initialization, final linking, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Game-server byte queries

Three readable queries supply six-byte Main bodies. Their source names describe the queries, not original C++ symbol names.

| Function | Native range | Byte address |
| --- | --- | --- |
| `game_server_view_guard_0061d940` | `0061D940..0061D945` | `00F9CD51` |
| `game_server_view_ready_0061d950` | `0061D950..0061D955` | `00F9CD52` |
| `game_server_messages_enabled_00625db0` | `00625DB0..00625DB5` | `00F9CD85` |

Each body loads AL from its byte address and returns without Boolean normalization.
The load preserves EAX's upper 24 bits, the other registers, and the flags. RET removes the return word.
No helper, frame, scratch write, or extra state read occurs.
Independent raw PE checks match all three bodies and twelve listed CALL sites.
These edges do not qualify their complete caller bodies.

The canonical ready-query declaration changes from `bool` to `std::uint8_t`.
Its existing caller source remains unchanged. Both normal caller objects retain all executable bytes and prior call packets.
Their sole changed executable binding is the ready-query name, from `YA_NXZ` to `YAEXZ`.
The REL32 offsets remain Debug 626 and Release 457, with symbol index 39.
The private before callers also match the original normal caller instruction bytes and bindings.

The messages query reuses the existing unsized `server_messages_enabled_00f9cd85` declaration.
The two other byte declarations remain undefined scalar views. No new storage, adjacent-address assumption, alias, or adapter occurs.
Each normal archive has one provider per query and zero owners for the three state bindings.
The existing messages receiver retains its byte reference. Only the new query member adds another reference.

Six private compile-only commands and both normal library builds pass.
The four complete query objects retain the exact native bodies after their executable DIR32 bindings.
Debug contains two ten-byte CC padding gaps. Release contains three separate six-byte COMDAT sections.
The normal body receipt is `.local/core/game-server-three-queries-normal-body-v1/qualification-01.json`.
Its SHA-256 is `23dccd4d797c6d5dcd64542738576a278aaefcfd5cdcda4773a0bfd9dbaf9828`.

Each archive grows from 1,709 to 1,710 members and retains the old member names and order.
Each preserves 1,562 old payloads byte-for-byte and eleven named MASM payloads except their four-byte timestamps.
Each also retains 136 checked old C++ members with unchanged executable, data, and FPO bytes after the exact relocation-name map.
Release changes 135 of those C++ payloads only in their timestamps. Its remaining member changes only the approved linkage name.
Both build transcripts record 137 compiled source units. The tlogs bind 136 actual header consumers to their source and object paths.

The separate metadata check covers all 136 changed Debug members.
The changed CodeView subsections contain 136 header-checksum replacements, 82 frame records, and sixteen reordered string tables.
All 701 frame records resolve to the same expressions and retain their other fields, including unchanged records.
Every checksum record retains its filename binding.
Type-server records change only their age fields. Checksum entries remain unchanged for unchanged section payloads.
All old C++ section headers and auxiliary payloads remain byte-identical. Their COFF headers change only in timestamp bytes.
No complete checksum-algorithm or metadata-semantics claim follows.

The metadata receipt is `.local/core/game-server-three-queries-header-metadata-v1/review-01.json`.
Its SHA-256 is `952d179dead5d1c7c05f89a3e2191ad09fe347638fbbd04cad701bc525161d81`.
The complete archive observation is `.local/core/game-server-three-queries-integration-observer-v3/observation-01.json`.
Its SHA-256 is `d5183cccffa59161e22753f76056a405c365572a3410b9c5d35c21a0f28671c3`.
The root cross-check matches all 3,581 distinct current input identities across these three receipts.

The first archive observer rejects duplicate source stems before its archive loop.
The second handles explicit object paths and records existing MASM file gaps, but its report writer rejects tuple keys.
Both failed outputs remain unchanged. The third changes only the report serialization and its observation bindings.
No source edit, compiler retry, or normal build follows these observer corrections.

The pre-edit snapshot retains 3,963 build files. Independent inspection matches all 7,926 source/copy byte identities before the edit.
Its receipt SHA-256 is `95df396c80ab6222748a22b4d907bc98641abaf2236d0dd26e25a28d1c79c9dd`.
These bounded checks do not establish complete external-write coverage or archive-index semantics.
The core total becomes 873 bodies, including ten application bodies. The project total becomes 3,921.
Complete gameplay providers, state ownership, initialization, final linking, and component replacement remain unqualified.
No original component or recovered runtime runs. All original files and private evidence remain local and untracked.

### Background shutdown tail

The canonical source supplies `detach_background_task_updates_0056fad0` for Main `0056FAD0..0056FAD4`.
The complete native body tail-jumps to existing callback-detachment provider `005F8D80`.
It adds no return word, stack frame, argument, state owner, or helper body.
The provider still queries used queue space before it clears the callback. This boundary does not substitute a queue clear.

Both private and normal Debug and Release objects match all five native bytes after the single REL32 binding at offset one.
Each object has one public body and one undefined actual provider. The canonical source and header equal the private files.
The private receipt is `.local/core/background-shutdown-tail-0056fad0-compile-v1/inspection-01.json`.
Its SHA-256 is `da0466560d195aaf370447e8a467d336fb0f14d3630e527997383e101e9897a9`.
It retains 55 input identities and thirteen rejected mutation controls per configuration.

Both fixed normal library builds pass without warnings or errors.
The original qualifier stops on a script path error before the object comparisons. A separate path-only correction passes without another build.
The original driver, frozen manifests, and reported failure note remain unchanged.
The normal receipt is `.local/core/background-shutdown-tail-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `a4a6267bf77aa5aec176154209e1cf1e27740490eccc2c109b086ef040935f88`.
Independent inspection matches all 231 current input identities and both complete physical objects, with 1,590 and 885 bytes.

Each archive grows from 1,717 to 1,718 members. All 1,706 old non-MASM payloads retain their bytes, names, and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The actual target retains one provider in unchanged `task_update_drain.obj`. The generated project pair changes only through the new source item.
The unchanged house policy permits only debug and checksum metadata differences from the private objects.

The protected checks retain 117 historical files and four explicit Main output-root counts.
The fresh `root-14` snapshot retains 3,985 files. Root independently matches all 7,970 source/copy identities before the edit.
Its receipt SHA-256 is `a8cbc02e6fe5fdfa855c93359b73da4a5fbb77e48879f9848e70bc170a151616`.
The core total becomes 877 bodies, including ten application bodies. The project total becomes 3,933.

This check does not requalify the target body or establish complete metadata semantics, external-write coverage, archive-index semantics, or final component mapping.
Complete shutdown behavior and drop-in compatibility remain unqualified. No original component or recovered runtime runs.

### Background lifecycle dependencies

Two further static reads cover content release `0059B6D0..0059B796` and shutdown `0055D430..0055D521`.
They retain 441 bytes, 144 instructions, and 35 direct call or jump operands.
The content-release body handles the packed container at receiver `+23h` before the container at `+0Fh`.
Each second-child sample precedes the first-child zero store. Each fresh count sample follows free but precedes stack cleanup.
The native code stores a decremented count before its unconditional final zero stores.

Two calls to `0059D480` and one call to `0059D450` have no fresh ECX assignment.
They cannot become guessed typed destructor calls without actual callee evidence.
The second-container route samples a guard byte through CL and publishes bit zero before the actual exit-registration call.
Its partial-register writes preserve provider upper bits.

Shutdown rereads the context after providers and retains earlier argument words across several calls before combined stack cleanup.
Its context wait tests full EAX. Its separate server wait tests only AL.
Both loops lack a timeout. The final transfer is a tail jump to `0056FAD0`, not a local return.

The capture receipt is `.local/core/background-state-lifecycle-frontier-v1/capture-01/result.json`.
Its SHA-256 is `1971a1d015b71f228fa418c9f0b6aae7309ddddd52a10795e9b5b36dccf041cb`.
The independent review is `.local/core/background-state-lifecycle-frontier-v1/review-01.json`.
Its SHA-256 is `2193346f0071ad1d0c039d9a9921fd82b28c66c3418c7b83963af7cbf5f78ea1`.
Checks match all 29 review inputs, original bytes, instruction rows, local branch starts, 44 instruction anchors, and four rejected mutation controls.

These are native contracts, not recovered source functions. Callee behavior, complete layouts, ownership, and final component mapping remain unqualified.
No compiler, source adoption, normal build, runtime execution, or recovery credit follows.

### Background container helper contracts

Four further static reads cover `0059D450`, `0059D480`, `0059D4D0`, and `0059D560`.
They retain 360 bytes, 116 instructions, and twelve direct call operands.
The first pair sample a guard byte, conditionally register an actual exit callback, and return a region address.
They are not destructors. Each callback push precedes guard publication and the genuine registration call.

The recursive pair sample the second child before the first-child zero store.
They reread the guard after the first registration call, before stack cleanup.
If the provider clears its bit, that sample can select a second registration call.
They free the captured node before the fresh count read, then store the decremented count.
Callback behavior, complete node layouts, and storage ownership remain unqualified.

The capture receipt is `.local/core/background-container-dependencies-v1/capture-01/result.json`.
Its SHA-256 is `730a6aa93b1ff7bb2636b18ab00ec09c3cd67a39b131a1f57ca392ffa6c6ee0c`.
The pure review checks 38 current inputs and eight rejected mutation controls.
Its receipt SHA-256 is `5f4a2c8e8410e77181dec4960aa4a68ee05e99031013fddec904323e2860ad47`.

One private readable candidate for `0059D450..0059D478` compiles in both configurations.
Each emitted body contains 35 bytes, not the native 41 bytes.
The candidate loads AL instead of CL and performs OR before the callback push, unlike the native sequence.
Partial-register states and fault stages differ. The set-bit route retains the same defined TEST flags.
The ordinary guard update and returned address do not remove those differences.

The complete-object receipt is `.local/core/background-container-address-0059d450-compile-v1/inspection-01.json`.
Its SHA-256 is `9a78327d07dc54ae45f7ecb5d5753c71f1dff74259ee000ee39e08d61145a234`.
Independent checks match all 92 input identities and both complete objects, including ten contiguous physical regions in each object.
The native positive control passes, and thirteen mutation controls fail.
The unchanged native check rejects both bodies. No source adoption, normal build, runtime execution, or recovery credit follows.

### Native container exit callbacks

The actual callbacks at `0059D4B0` and `0059D4C0` each contain one `C3` instruction.
Six native registration operands identify these addresses. The following alignment bytes remain outside the selected bodies.
Neither callback performs cleanup or calls a provider. An empty source body therefore proposes the actual behavior, not invented cleanup.

Plain RET preserves incoming registers, flags, direction state, and x87 state, apart from its return transfer and stack increment.
Its stack read and instruction fetch remain native fault boundaries.

The native capture receipt is `.local/core/background-container-exit-callbacks-v1/capture-01/result.json`.
Its SHA-256 is `51bba9ff7381dd8f55c6ab7e538de56ca0eefdde15519b800212e6b7f89a32cb`.
Two ordinary C++ translation units compile once each in Debug and Release.
All four actual bodies contain three-byte `C2 00 00`, not the native one-byte RET.
RET immediate zero adds no argument cleanup. Its ordinary stack increment and register, flag, and x87 preservation match plain RET.
The encoding and instruction-fetch extent differ, so the strict native-byte check rejects these proposals.

The complete-object receipt is `.local/core/background-container-exit-callbacks-readable-v1/inspection-01.json`.
Its SHA-256 is `8699594169f0039bdfedd0cade532d191a369a18cb7a915d533b378a8bf9f6c5`.
The check retains seventy input identities and all four complete objects, with nine physical regions per object.
Each object contains one public body, no undefined dependency, and no executable relocation.
The native positive fixture passes. Nineteen mutation controls fail for each object.
No source variant, compiler retry, canonical implementation, normal build, runtime execution, or recovery credit follows.

## Game-main value leaves

Two readable functions now supply missing dependencies of the existing game-main source.
The setter at `005007D0..005007D9` stores the public signed DWORD at `00B8F160` and returns with EAX equal to that argument.
The getter at `005007F0..005007F5` loads the signed DWORD at `00B8F164` into EAX.
These are distinct addresses, not one shared value. Both cdecl bodies preserve the other registers and arithmetic flags.
The complete 31-byte caller span at `0043E647..0043E665` tests the getter, then conditionally calls the setter with `200h`.
This span does not qualify the complete caller.

The new narrow header declares two undefined, unsized DWORD views.
It establishes no storage owner, extent, adjacency contract, initializer, or final address mapping.
The existing broad game-main header and caller source remain unchanged.
The first private proposals remain uncompiled. Before the first compile pair, V2 enables frame-pointer omission to retain the native frameless setter.

The single private compile pair and both normal library builds pass without warnings or errors.
Each complete object retains the exact ten-byte setter and six-byte getter after two executable DIR32 bindings.
Debug also contains six CC padding bytes. Release places the functions in separate executable sections.
Neither object adds a helper, stack frame, writable state, or state owner.
Private-to-normal differences remain within the house policy for debug and checksum metadata.
Complete metadata semantics remain unqualified.

The private receipt is `.local/core/game-main-values-readable-v2/qualification-01.json`.
Its SHA-256 is `684c6db1152416c8d1460a20d591bfe6b2287cade2d9a7a7838dacd7e5f87011`.
It binds 48 distinct inputs, including 26 compile inputs and fourteen compiler outputs.
The normal receipt is `.local/core/game-main-values-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `07a986d5ca47352ecc95b9bca6bda2a1911d210b67a03d934960c6b45d5c8d16`.
Independent inspection matches all 169 current input identities afterward.

Each normal archive grows from 1,712 to 1,713 members, with one provider per new function and no owner for either state view.
All 1,701 old non-MASM payloads remain byte-identical, with unchanged member names and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
The existing game-main member remains byte-identical and retains both function references.
The protected checks retain 78 historically pinned files and four explicit Main output-root counts, not a complete renderer-directory inventory.

The pre-edit snapshot retains 3,973 files. Independent inspection matches all 7,946 source/copy identities before the shared edit.
Its receipt SHA-256 is `2890788e6838c17bb31789e492d65c07481fed51af5db70f84694161101ba4d1`.
These bounded checks do not establish archive-index semantics or complete external-write coverage.
The core total becomes 875 bodies, including ten application bodies. The project total becomes 3,928.
Complete state ownership, initialization, final linking, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. All original files and private evidence remain local and untracked.

## Missing background state service

The canonical background loop calls missing provider `update_game_states_0059b650` at native site `0055D018`.
Its complete 60-byte body calls the lazy singleton query and two context predicates before a conditional tail transfer.
The two predicate calls read the canonical context slot `00C08194` separately. Neither pointer can remain cached across the first callback.
The final route calls the singleton query again, then transfers its actual result to thiscall dispatcher `0059BA20`.
That 29-byte dispatcher reaches the 491-byte service at `0059B830` only for phase five.
Its other paths retain adjusted EAX values and arithmetic flags, not a normalized Boolean result.

The complete 58-byte singleton query at `0059B7A0` requests `3Fh` bytes through the real allocation thunk at `005CFCE4`.
Its output word initially contains incoming ECX, not zero. Allocation failure does not permit an invented output read or initialized local.
Initializer `0059B690` writes only the first `37h` bytes in eighteen ordered stores.
Its two self-links and its ECX, EDX, flag, and store-fault states remain requirements for the uncompiled readable candidate.
Neither a complete allocated type nor a singleton storage owner follows from this prefix view.

The service has no public stack arguments. The decompiler's apparent arguments are local Archive fields after the stack-probe call.
Its packed Archive and transfer output occupy a real `403Ch` stack allocation.
Its read and write routes require exactly one from the real Archive providers, not any nonzero success value.
The read route publishes its completion byte before the explicit close. Later context callbacks read the context slot again.
The common cleanup can close the Archive again, then frees its hash table and destroys the local containers.
The current empty imported Archive declaration cannot supply that local storage layout.

Evidence remains in `.local/core/background-state-service-frontier-v1/capture-02/result.json`.
Its SHA-256 is `fa88197c6d7aa4adafd77c876e86428ac9304c0b604c921c6e861368b2345d36`.
Independent inspection matches all 31 current pins and the nineteen original capture pins.
It also matches all 1,102 original bytes, 318 instruction rows, and direct transfer operands across eight complete bodies.
The corrected parser reuses five retained LLVM outputs and reads only the three remaining spans.
The failed parser output remains unchanged. No compiler, recovered body, state owner, or recovery count follows from this evidence.

### Private packed-initializer check

One fixed private compile pair checks the readable proposal for `0059B690..0059B6CD`.
Both complete objects contain 117 bytes rather than the native 62 bytes.
The eighteen volatile stores retain their widths and order, but immediate zero stores replace the native zero-register stores.
The first store occurs before the receiver capture and link-address setup.
At that fault stage, EAX remains incoming and ECX holds the receiver. Native EAX holds the receiver, and native ECX equals zero.
The candidate never changes EDX. Native EDX holds the first link address before that store and the second link address at return.
The candidate also preserves incoming arithmetic flags instead of the native XOR flags.

The unchanged native-body check rejects both objects. Neither object adds a helper, frame, data owner, or undefined external.
The receipt is `.local/core/background-state-service-initializer-readable-v1/inspection-01.json`.
Its SHA-256 is `741088e112a10b4dc6720b39911d03763bb1a09b1606dea878efa9bc288ce6b1`.
Independent inspection matches all 77 current input identities, including 31 compile inputs and fourteen outputs.
The receipt retains complete physical objects, symbols, auxiliary records, strings, metadata, and positive and negative controls.
Complete metadata semantics remain unqualified. No variant, shared source, normal build, owner, or recovery credit follows.

### Private background context-gate check

One fixed compile pair checks the readable proposal for `0059B650..0059B68B`.
Both complete objects contain 59 instruction bytes rather than the native 60 bytes.
The AL-only predicate test remains present, but the unchanged whole-body check rejects both objects.

The second context load uses EAX and PUSH EAX instead of native ECX and PUSH ECX.
Native EAX retains the predicate provider's complete result, while ECX holds the fresh context pointer.
The candidate instead puts the pointer in EAX and retains the predicate provider's ECX residue.
Those registers differ at the argument-push fault and mode-provider entry.
Before the context load completes, a load fault retains the prior general-register values in both bodies.

The receipt is `.local/core/background-context-gate-readable-proposal-v1/inspection-01.json`.
Its SHA-256 is `71550ddef17af6cb8470c37152c275a8b0f18704c2a9c011b574d8fb7f328209`.
Independent inspection matches all 57 input identities, including thirty compile inputs and fourteen outputs.
Independent reconstruction matches all ten physical regions of each complete object.
The receipt retains positive and negative controls, metadata, relocations, symbols, auxiliary records, and strings without a complete metadata-semantics claim.
No source variant, shared implementation, normal build, state owner, or recovery credit follows.

### Private background release check

One fixed compile pair checks the readable proposal for `0059B7E0..0059B806`.
Both complete objects match all 39 native bytes after four exact relocation bindings.
The body saves ESI before the singleton read, retains the captured pointer across both calls, and clears the actual slot afterward.
The content-release call reaches `0059B6D0`. The free call reaches canonical `memory_free_005cfccc` at `005CFCCC`.
That free thunk uses the original `rts.dll` import `?_memFree@@YAXPAX@Z` through IAT cell `006E96F4`.
Each object has one public body and three undefined dependencies. Neither object owns the singleton slot or adds a helper.

The private receipt is `.local/core/background-state-release-0059b7e0-v1/inspection-01.json`.
Its SHA-256 is `20d386f4ed34922720fe0e016c8500d0654b669477c389dd19b7386139e27e0c`.
Independent inspection matches all 73 current input identities and the frozen manifest.
It reconstructs all ten physical regions of each complete object, including sections, relocations, symbols, auxiliary records, strings, and metadata.
The receipt retains a positive control and eleven rejection controls. Complete metadata semantics remain unqualified.
No canonical adoption, normal build, archive check, final mapping, runtime execution, or recovery credit follows.
The core and project recovery counts remain unchanged.

### Background release normal adoption

The canonical source now supplies `release_background_state_service_0059b7e0` for Main `0059B7E0..0059B806`.
Both normal builds retain all 39 native bytes after four exact relocation bindings.
The header matches the private header. The source changes only the quoted header name.
The singleton view remains an undefined unsized array over an incomplete type, with no storage owner or extent claim.

The fixed Debug and Release library builds pass without warnings or errors.
The complete objects contain 2,161 and 1,132 bytes, respectively. Independent reconstruction matches all ten physical regions in each object.
The unchanged house policy permits only debug and checksum metadata differences from the private objects.
There is no directive or file-symbol exception. Complete metadata semantics remain unqualified.

The normal receipt is `.local/core/background-state-release-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `7821689d75e6e387fef3ce0f1f1956a223456c13c571637a96fa28ace322e517`.
Independent inspection matches all 243 current input identities.

Each archive grows from 1,716 to 1,717 members, with one unique provider for the new public body.
All 1,705 old non-MASM payloads remain byte-identical, with unchanged member names and order.
Eleven named MASM members differ only in their four-byte COFF timestamps.
Neither archive defines the singleton slot or content-release member. The existing free provider remains unique in unchanged `rts_bindings.obj`.
The generated project pair differs only by the new source item.

The protected checks retain 115 historical files, ten source proofs, two added proof identities, and Main output-root counts `31/0/31/0`.
The fresh `root-12` snapshot retains 3,983 copies. Root independently matches all 7,966 source/copy identities before the canonical edit.
Its receipt SHA-256 is `a92bb077f5b9ac2fe2ee1a562455ccb3d1be184d9d4e9e5396584818a3f4a419`.
These bounded checks do not establish complete external-write coverage or archive-index semantics.

The core total becomes 876 bodies: 866 Main bodies and ten application bodies. The project total becomes 3,932.
The missing content-release implementation, singleton ownership, initialization, final component mapping, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. All original files and private evidence remain local and untracked.

### Private background node-release check

One fixed Debug and Release pair compiles the readable proposal for `0059D4D0..0059D55A` through existing free and exit-registration declarations.
Both bodies contain 131 bytes rather than native 139 bytes.
The emitted body reads its public argument after one register save, while native code saves two registers first.
A fault at that read therefore exposes a different stack depth and saved stack words, not inherently different pre-read general registers.

The emitted receiver occupies EDI instead of EBX. Both recursive calls still use the genuine self target and the same two-save stack depth.
Both registration blocks apply OR to AL before the callback push.
Native code copies AL to DL, pushes the callback, then applies OR to DL.
The changed sequence exposes different registers and flags at the push fault and actual provider entry.

Both bodies retain the second-child read before the first-child clear, the fresh guard read before cleanup, and the fresh count read before cleanup.
Their final ADD, DEC, and count-store operations match given the same provider results. Those matches do not repair the whole-body mismatch.

The full-object receipt is `.local/core/background-node-release-0059d4d0-compile-v1/inspection-01.json`.
Its SHA-256 is `1aa29263df6f6def7009bf69e726cf5c3cc85e54ba8423378e18916e60a7c5b8`.
Independent inspection matches 285 input identities and both complete objects, with 17,721 and 1,388 bytes and ten physical regions each.
Each object has one public body, four genuine undefined dependencies, and eleven code bindings.
The native positive control passes, and sixteen changed-input controls fail per configuration.

No source variant, compiler retry, canonical adoption, normal build, runtime execution, or recovery credit follows.
Complete metadata semantics, callback implementation, state ownership, and component compatibility remain unqualified.

### Background service Archive prefix

The native audit checks service `0059B830..0059BA1A` and exported RTS constructor `10001930`, ordinal six.
The service contains 491 bytes and 133 instructions. The constructor contains 103 bytes.
Its receipt is `.local/core/background-service-archive-layout-v1/audit-01.json`.
Its SHA-256 is `fbde32f75fe9303a686e61f142dc7be70553f62ddbfab3027e8523cc08c199c8`.
All 55 input identities match.

Let S denote entry ESP. After the stack allocation and three register saves, B equals S minus `4048h`.
The transfer output occupies B+`0C`, and the Archive receiver starts at B+`10`.
Both routes initialize six leading fields at offsets `00`, `04`, `05`, `09`, `0A`, and `0B`.
Their widths are DWORD, byte, DWORD, byte, byte, and DWORD. Their initial values are zero, zero, zero, zero, one, and one.
The resulting fifteen-byte prefix does not establish the full Archive size.

The table starts at Archive+`0F`. With DF zero, REP STOSD clears `4000h` bytes.
No CLD occurs here. With DF one, the stores descend and can overwrite earlier locals and saved registers.
The two container receivers start at Archive+`400F` and Archive+`4023`. Their spacing does not prove their complete types or sizes.

The constructor uses the same prefix offsets but a different store order.
All 24 direct service call sites and 148 RTS imports exclude a direct call to that constructor.
This check does not follow the local helper bodies or exclude transitive constructor behavior.
The service's inline stores cannot become a constructor call without another native-boundary check.

The private prefix header passes seven assertions through one fixed x86 MSVC `/Zs` command.
Its receipt is `.local/core/background-service-archive-layout-check-v1/check-01/result.json`.
Its SHA-256 is `19d9f8cc0e3cdc258e965933abd709b5437d38797926ee98c5cef82da70a9456`.
All 83 input identities remain unchanged. The syntax check produces no object, PDB, library, or executable in its private output tree.
The header remains private. No callable body, storage owner, full Archive type, normal build, runtime execution, or function credit follows.

### Native Archive table release

The missing RTS `freeTable` provider at `100022F0..10002325` contains 54 bytes and 25 instructions.
The renderer import wrapper does not implement that provider.
The pure audit matches the original bytes, retained complete ledger, export binding, and genuine canonical free declaration.
Its receipt is `.local/core/background-archive-free-table-100022f0-frontier-v1/audit-01.json`.
Its SHA-256 is `9f3a026d2e27b0a988e0ae40d8fc1a4cb45076ca0523f54cd30fe7c90cd950bc`.
All 26 input identities match, and seven changed-byte controls fail.

The function visits 4,096 buckets in order and completes each chain before the next bucket read.
It reads each node's next pointer at offset eight before the genuine free call to `1000C5B0`.
The provider enters with ESP twenty bytes less than entry ESP. The caller does not reload ECX between provider calls.
The buckets remain unchanged throughout traversal. A provider failure can prevent the final clear.

After traversal, REP STOSD writes 4,096 zero DWORDs. No CLD occurs in this body.
DF zero produces the forward table clear. DF one produces descending writes instead.
Any provider change to DF remains effective at that clear.
The final XOR supplies the defined return flags. Plain RET preserves the native stack-argument boundary.

The first private source proposal uses volatile pointer reads, the genuine free function, and the existing house `__stosd` intrinsic.
It remains uncompiled. Its emitted registers, stack, flags, and direction-dependent writes remain unproved.
No storage owner, complete Archive size, canonical implementation, normal build, runtime execution, or function credit follows.

### Private Archive table-release check

The first fixed Debug and Release compiler pair passes, but both emitted bodies contain 58 bytes instead of native 54 bytes.
The private source differs from its earlier uncompiled proposal only through four standard house pragma lines.
The original proposal and native audit remain unchanged.

The emitted body pushes the current node before it reads the next pointer. Native code reads next before that push.
A fault at the next read therefore uses ESP S-16 instead of native S-12.
An alias with the pending argument word can also change the sampled next pointer.
The emitted body uses different nonvolatile register roles and does not capture the current node in EAX before the provider.

The genuine free argument and provider stack depth S-20 match.
Both bodies finish traversal before REP STOSD and retain the current DF without CLD.
However, the emitted body restores ESI before REP. A clear fault therefore uses ESP S-8 instead of native S-12.
The native body restores all three saved registers after REP.
Ordinary intact returns retain matching EAX zero, ECX zero, and defined XOR flags.
Those matches do not repair the earlier register, alias, stack, and fault differences.

The receipt is `.local/core/background-archive-free-table-100022f0-compile-v1/inspection-01.json`.
Its SHA-256 is `9aaafe0a502288d9ada51098b1b72a0e9eb5898bef9beaea77cfa6620fc48d9d`.
All 103 input identities match. The complete objects contain 7,669 bytes in Debug and 1,896 bytes in Release.
Each object retains ten physical regions, all metadata, one public method, and its sole genuine free dependency.
Twenty-one body controls and eight physical controls reject changes per configuration.
No source variant, compiler retry, canonical table release, normal build, runtime execution, or function credit follows.
## Server session control and clocks

Seventeen complete bodies contain 1,319 native bytes and 429 instructions. They add no global owners.
The evidence packet is `.local/core/server-session-control-v1`.
Fresh native spans, retained exports, emitted objects, and focused fixtures provide separate evidence.

| Address | Body | Native bytes |
| --- | --- | --- |
| `004FA890` | Receive session selection | 126 |
| `004FA910` | Receive session mode | 284 |
| `004FAA60` | Receive advance | 92 |
| `004FAAC0` | Receive restart | 82 |
| `004FAB20` | Receive resume | 76 |
| `004FAB70` | Receive finish | 67 |
| `004FAA30` | Count session range | 47 |
| `004F7ED0` | Test idle contexts | 74 |
| `00544B90` | Advance generation | 27 |
| `0056E150` | Read session switch limit | 17 |
| `00546820` | Wait phase | 9 |
| `00546830` | Resume phase | 9 |
| `005465E0` | Restart clock | 104 |
| `00546750` | Resume clock | 130 |
| `00546590` | Restart model clock | 73 |
| `005A1920` | Shift model ticks | 87 |
| `005A1980` | Test active model | 15 |

The request handlers retain repeated phase queries and their original model-flag guards.
Selection captures its target after the phase and count queries.
Mode changes retain pending range words, signed comparisons, wrapped counters, and the denied-path public context reload.
Range counting captures both bounds and reads the public configuration word again for each iteration.
Private captures prevent Release optimization from merging those values into mutable public argument words.

Clock checks compose actual phase, model, iterator, and auxiliary providers.
Restart and resume shift all 48 auxiliary records. Model shifts retain the original count conversion, partial masks, and store order.
Resume preserves its return-adjacent cursor and pending phase and index words.
Its complete 130-byte body and both nine-byte phase bodies match native bytes except address relocations.
The separate probe controls lower query boundaries while retaining all seventeen new bodies.
Shared Debug and Release checks pass against current archive members. Both normal probe configurations also pass.

## Session result gate and pit entries

The complete core gate at `0053A660` adds 96 native bytes and 37 instructions without new data.
The evidence packet is `.local/network/session-result-entry-pit-semantic-v1`.
It composes the actual rank provider and retains the native captured value across that call.
The same packet adds two networking entry bodies and seven physics pit and map bodies.
Their combined checks use 49 actual objects and twelve floating-point control settings.
The complete native result tables and startup binding remain unresolved.


## Diagnostic stream output

Three complete CRT bodies add 248 native bytes and 96 instructions.
The evidence packet is `.local/core/crt-diagnostic-output-v1`.

| Address | Complete body | Native bytes |
| --- | --- | --- |
| `006C75A5` | Diagnostic output | 65 |
| `006D2BCF` | Begin temporary stream buffer | 141 |
| `006D2C5C` | End temporary stream buffer | 42 |

The diagnostic body calls the existing format engine and stream providers.
Its complete emitted wrapper matches native bytes after six checked address bindings.
It retains the original argument-list address and all ten pending argument words.
The format and argument cursors remain visible in those words.

The two buffer routines use readable C++.
They retain the counter order, two-byte allocation fallback, narrow flag writes, and cleanup after flush failure.
The cache at `00F9F4DC` adds one eight-byte owner with two pointers.
Native index guards and independent neighboring callback references bound that owner.

Private and normal Debug and Release fixtures pass through the actual integer and floating-point format engine.
A separate probe checks late public argument changes and the pending caller packet.
Allocation, device writes, and lower lock operations remain controlled fixture boundaries.
Another fixture uses the actual CRT heap and lock providers, with only descriptor output controlled.
Device output, concurrent changes, and private return-address identity remain unproved.

The graphics directory call also required an existing RTS frame correction at `10006140`.
The evidence packet is `.local/core/rts-directory-home-correction-v1`.
Its public output word, result word, and five dispatch words now retain their native relative addresses.
The complete 101-byte native body adds no new-body credit.
Both private and normal configurations pass 112 focused groups.
Four neighboring functions retain their emitted bytes and relocation contracts.

## Background-state archive updates

Nine complete Main bodies contain 1,482 native bytes and 507 instructions.
They add no data owners.

| Address | Body | Native bytes |
| --- | --- | --- |
| `0059B650` | Update background states | 60 |
| `0059B830` | Read or write the background archive | 491 |
| `0059BA20` | Select the archive update phase | 29 |
| `0059BAE0` | Clear background snapshot contents | 365 |
| `0059BC50` | Write snapshot objects | 214 |
| `0059CEB0` | Clear the first archive tree | 140 |
| `0059D380` | Initialize the first archive tree | 24 |
| `0059D3A0` | Clear the second archive tree | 135 |
| `0059D430` | Initialize the second archive tree | 24 |

Six bodies use readable C++ and cover 748 native bytes.
Three bodies retain 734 bytes of native frame and argument operations, with checked code and data bindings.
The complete native control-flow ledger covers all nine bodies, stack joins, returns, and tail transfers.
Fresh LLVM bytes and retained Ghidra exports provide separate evidence.
No new Ghidra analysis or original execution is claimed.

The update gate acquires the service again after its two context queries.
It reads the context slot again before the second query.
The phase entry transfers control to the archive body only in phase five.

The archive body retains its original 0x403C-byte local allocation and three saved registers.
Its post-save base is original entry ESP minus 0x4048 bytes.
The Archive starts at base plus sixteen bytes.
The temporary object word and two tree prefixes remain at their original relative addresses.
The complete 491-byte body retains its stack probe, 4,096 bucket writes, callbacks, loop, and cleanup paths.

The writer retains the original public argument word at entry ESP plus four bytes.
It reuses that word for persistent-object transfers.
Failures release the correct captured or freshly loaded object, according to each native branch.
The existing Main import bridges and their RTS exports have independent PE binding evidence.
Direct calls to those RTS entries retain the original tail-bridge call boundary.

Snapshot cleanup releases fields at offsets seven, eleven, fifty-five, and fifty-nine in order.
It reads each tree count again after external calls and preserves signed entry tests.
The two trees retain their different pool calls and registration guards.
Tree cleanup captures the right child before clearing the left pointer.
The first variant finally clears its count. The second variant retains its count when its root is null.

Private and normal Debug and Release fixtures pass 75 focused groups each.
They use all nine new bodies and the existing stack probe and tree traversal providers.
Controlled services cover context queries, acquisition, phase, persistent release, archive operations, recursive freeing, allocation pools, and transport submission.
Five snapshot factory, copy, and comparison providers remain genuine unresolved dependencies.
These controls do not supply recovered implementations or qualify the complete background service.

The new declarations at `00FA28CB`, `00FA28CC`, and `00ACCFCB` are views with unproved complete extents.
They receive no owner credit.
Private return addresses, incidental registers, exceptional fault state, and deeper existing provider-frame equivalence remain unproved.
No original game executable, DLL, device, or filesystem operation runs.

The evidence packet is `.local/core/background-state-update-v1`.

Current shared-build validation: Debug and Release pass 233 real-service groups and 96 native-reference cleanup comparisons. All consumed canonical objects match the current archives. The Debug recovery checker passes. Full startup, hardware faults, and private-frame identity remain unqualified.

# Track controller queries and rule lookup

This packet adds five complete functions. It adds no data owners or import glue.

| Main address | Bytes | Instructions | Function |
| --- | ---: | ---: | --- |
| 0051A830 | 53 | 11 | Configure the controller |
| 0051A870 | 336 | 82 | Query both controller curves |
| 005677D1 | 71 | 30 | Interpolate one curve |
| 00401AB0 | 94 | 32 | Read two rules for a model |
| 00413E20 | 6 | 2 | Return the rules-object address |

Fresh PE bytes and LLVM disassembly cover all 560 bytes and 157 instructions.
Retained Ghidra exports provide separate evidence. No new Ghidra analysis is claimed.
The prior archives have no definitions for these five functions.

The query and interpolation entries retain all 407 native bytes and named bindings.
The query stores its first rounded result in its second public argument word.
It reads later inputs and the output pointer at their original times.
The interpolation entry uses FIST with the current rounding mode and preserves EDX.
It keeps the extended input for the interpolation after it clamps the integer index.

Three functions use readable C++ and cover 153 native bytes.
Configuration captures the next input before it publishes the previous output.
This order matters when the object overlaps its public argument words.
Rule lookup captures the model index before both getter calls.
The first output can overwrite the second table input, which must be read later.
Invalid indices still cause both getter calls and produce two all-one words.
The getter returns the actual rules-object address without claiming its complete extent.
These readable functions preserve ordered public effects. Private frames, incidental registers,
flags and arbitrary fault states remain unqualified.

Private Debug and Release fixtures pass 5,357 native-reference groups each.
They use three actual object origins, including the existing coordinate constants.
No function provider is controlled. The native references use their own interpolation and getter.
The comparisons cover public argument aliases, rule input aliases, invalid indices,
all twelve x87 precision and rounding settings, finite inputs, infinities and quiet NaNs.
They compare extended results, FPU status, EDX preservation and complete bounded output storage.
Hardware floating-point traps remain disabled.

The rules object and the scalar views at 006F0E78 and 006F4738 use fixture-only storage.
The scalar slices match the original four bytes for 1000.0 and 65.0.
Their complete ownership remains unproved. They receive no owner credit.
The larger controller step and full game-frame path remain unresolved.
No original game executable runs. Common-build qualification passes for both configurations.

Evidence packet: `.local/core/track-controller-query-v1`.

The static frame ledger covers all five native control-flow graphs and both stack alignments.
Both interpolation calls publish their first word at query entry ESP minus twelve bytes.
The query returns with twelve bytes of argument cleanup; interpolation uses caller cleanup.

Normal Debug and Release checks pass 5,357 groups each against three current archive origins. Complete byte, binding and native-frame audits pass. Independent review passes. The gated Debug recovery checker passes.

# Track controller state and lap callbacks

This packet adds five complete Main functions. It adds no owners or import glue.

| Address | Native bytes | Instructions | Function |
| --- | ---: | ---: | --- |
| 0051A9C0 | 246 | 74 | Advance controller flags and countdown |
| 0051BE00 | 25 | 5 | Scale the controller input |
| 0051BF10 | 201 | 69 | Update the background lap state |
| 0051BFE0 | 201 | 69 | Prepare the server lap state |
| 0051BE20 | 232 | 69 | Snapshot protected time and smooth its change |

Fresh verified PE bytes and LLVM instructions cover all 905 new bytes and 286 instructions.
Retained Ghidra exports provide separate evidence. New Ghidra analysis remains unavailable.
The prior archives contain no definitions for these five addresses.
The existing selected-controller getter at 0051A000 is reused, with zero new-function credit.
Its independent eighteen-byte native reference includes wrapped model-address arithmetic.

The 246-byte flag function uses readable C++ for its complete ordered state effects.
It checks the original flag before it calls background and server services.
It reads the countdown after those calls. Service changes remain visible.
The random path composes the actual uniform generator and integer conversion function.
It retains the original x87 multiply by the native negative double and truncates through the actual conversion provider.
Countdown subtraction and flag toggles use unsigned arithmetic to preserve wraparound.
The private frame, incidental registers and flags, and arbitrary fault-state identity remain unqualified.

Four numeric and callback functions retain all 659 native bytes and their named bindings.
The numeric scale returns an extended value in ST(0) and uses RET4.
Both lap callers leave the model index pending after a virtual records getter.
The actual lap-count reader consumes that same word through RET4.
A later virtual getter leaves two words pending for the actual flag reader, which uses RET8.
The getters can change those pending words before the readers use them.
The lap callers read the model pointer, model index and flag bytes again at their original times.

The snapshot body retains its original eight-byte local region and four saved registers.
Each lock or unlock receives its first public argument at entry ESP minus twenty-eight bytes.
The code copies both decoded words before it unlocks the real critical section.
It reads the old cached time and smoothing factor after unlocking, according to each original branch.
It preserves low-byte activation tests, unordered comparisons and x87 rounding.

Private Debug and Release fixtures pass 45,665 native-reference groups each through fourteen actual object origins.
The original references use their own new snapshot body.
The composed providers include the actual random generator and data, integer conversion, critical-section wrappers,
selected-record getters, interface getters, lap-count and lap-flag readers, and canonical zero constant.
Comparisons cover all twelve x87 precision and rounding settings, signed countdown boundaries, low flag bits,
wrapped selected indices, finite values, infinities, quiet NaNs and callback changes to pending inputs and state.
The static ledger covers every instruction and branch in six native functions, including the reused getter.

Background/server queries, stage queries, virtual records getters and phase callbacks are explicit fixture controls.
They receive no recovery credit. Hardware floating-point traps remain disabled.
Five constant slices totaling twenty-four bytes use exact native bytes in fixture-only storage.
Selected-model storage and two interface slots also use fixture-only views.
Their complete native ownership remains unproved. They receive no owner credit.
The complete controller step, real interface implementations, full session path and arbitrary faults remain unqualified.
No original executable runs. Shared-build qualification passes for both configurations.

Evidence packet: `.local/core/track-controller-state-v1`.

Normal Debug and Release checks pass 45,665 groups each through fourteen current archive origins. Complete native byte, binding and frame checks pass. The gated Debug recovery checker passes. The complete controller step and real interface callbacks remain unqualified.

### Complete controller step and timing helper

Main 0051AAC0 and 0051C0B0 add two complete bodies: 5,128 bytes and 1,429 instructions.
The existing frame update at 0052C640 calls the controller step.
Both Debug and Release objects match every native byte and all 218 named code and data bindings.
The static frame ledger checks all branch targets, five returns, and both possible aligned entry frames.
The original scratch region, callback argument homes, late public-word reads, and x87 operations remain intact.
The timing helper preserves its second protected decode after a second lock.

This packet has static qualification only. It adds no runtime fixture or data owners.
Four called bodies and forty constant views remain undefined.
The complete controller path and game startup remain unqualified.
Exact assembly retains this shared frame until a readable rewrite can prove the same callback storage behavior.
No original executable ran.

Evidence packet: `.local/core/track-controller-step-v1`.

Normal Debug and Release body checks pass for all 5,128 bytes and 218 named bindings.
Both current archive members match the checked objects. Independent static review passes.
The rebuilt Debug checker passes on retry; an initial timeout remains unexplained.
These results do not qualify the complete controller path or supply its undefined dependencies.

### Controller dependency functions

Six complete Main bodies add 1,035 native bytes and 340 machine instructions.
Addresses 0040BDE0, 0054B5A0, 0054B610, and 00551E10 supply the controller step's four missing callees.
Addresses 00549BE0 and 0040C090 supply their actual damage queue and double-pool allocation dependencies.
No data owners or import cells are added.

The protected replacement, ratio setter, and feedback function retain all 832 native bytes and 58 named bindings.
Their original public words, pending arguments, fresh reads, relocation branches, and x87 operations remain intact.
The final protected load still follows unlocking and reads the original public pointer again.
The feedback function retains both pending model indices and the late read of its second public word.
These three bodies have static qualification only.

The flag setter, queue insertion, and pool allocator use readable C++ for 203 native bytes.
Both configurations pass 9,395 focused native-reference groups through their actual production object.
Checks cover low-byte flags, signed and wrapped queue indices, empty lists, atomic overflow, busy locks, and aliased pool heads.
The pool uses the atomic increment result and reads its bucket and head pointers again at their original times.
The source retains wrapping address and count arithmetic.

The complete six-body reference covers all 1,035 bytes and 61 named bindings.
The native frame ledger covers all 343 disassembly rows, including three separate LOCK prefix rows, and checks stack joins and returns.
Three new views remain unowned and undefined.
Readable private frames, incidental registers and flags, arbitrary concurrent mutation, and hardware fault-state identity remain unqualified.
The complete controller path and game startup remain unqualified. No original executable ran.

Evidence packet: `.local/core/track-controller-dependencies-v1`.

Normal Debug and Release checks pass 9,395 focused groups each against the exact current archive object.
All native-frame bytes, named bindings, native frame joins, and view-owner checks pass.
The gated Debug recovery checker passes. The complete controller path and game startup remain unqualified.

### Model-frame lookup functions

Five readable C++ functions cover Main 00579E80, 00579EA0, 00579EC0, 00579EE0, and 00579EF0.
They contain 93 native bytes and 24 instructions.
Three functions select a channel float. Two functions select a kind offset or scale.
The source retains unsigned address wraparound and one volatile float load per call.
The build uses IA32 floating instructions and strict floating semantics.

Private Debug and Release checks each pass 2,405,376 comparison groups against complete native references.
Checks cover extended return bytes, floating status, pending stack values, wrapped indices, NaNs, and twelve floating controls.
All five required address fields match. Five backing views remain unowned and undefined.
Private frames, incidental integer registers, flags, hardware faults, and concurrent mutation remain unqualified.

That earlier packet retained analysis of all 5,074 bytes of row refresh 0054D610.
The row body and condition providers remained missing at that checkpoint.
The later model-row packet below supplies their source bodies.
Composed row execution and game startup remain unqualified.
No original executable ran. Evidence packet: `.local/core/model-frame-row-refresh-v1`.

Normal Debug and Release checks pass the same 2,405,376 groups per configuration.
Both current archives contain the exact qualified production object.

### Native model row and conditions

Five complete Main bodies add 6,802 native bytes and 2,029 instructions.
The full row refresh at 0054D610 now has a source body.
Damage update 0054E9F0 and force update 0054F260 supply its remaining direct condition providers.
These three native frames retain 6,743 bytes and all 360 named fields with static qualification.
Their published scratch words, x87 order, repeated reads, timestamp branches, and relocation results remain intact.

Readable C++ supplies material heat query 00510090 and surface-state writer 0054B970.
The query uses the existing owned float at 0074B9DC.
The writer preserves the high four stored bits and retains full input bits and wrapped shifts.
Private Debug and Release each pass 4,198,048 focused groups for these two helpers.
Checks include public argument aliases, extended results, floating status, and pending stack values.

The full 6,802-byte native reference and all 361 fields pass.
Every native stack and x87 join passes its provider contract.
Thirty-three new views remain undefined and unowned.
The large frames remain static-only; composed row execution, data initialization, renderer output, and full game startup remain unqualified.
No original executable runs. Evidence packet: `.local/core/model-row-condition-v1`.

Normal Debug and Release preserve all three native frames and pass 4,198,048 helper groups each.
The exact current archive members, full references, frame ledgers, and view scans pass.
The large frames retain static qualification only.

### Model-row numeric storage

Twenty-nine read-only numeric scalars add 124 original bytes and no function credit.
Their complete physical address references are direct four-byte or eight-byte scalar operands.
The data unit preserves all existing view symbols and adds no pointer, instruction, or relocation.
Four alignment bytes receive no payload credit.

Both private configurations preserve every payload bit and the original read-only property.
Whole-archive scans find no previous or overlapping owner for these scalar payloads.
Indexed table 006F6508 and mutable state views 0074C954, 00C086AC, and 00E0B830 remain undefined.
Their complete storage boundaries still need proof.
The five model lookup views also remain unresolved.

The large model-row frames retain static qualification only.
Composed row execution, renderer output, and complete game startup remain unqualified.
No original executable runs. Evidence packet: .local/core/model-row-storage-v1.

Normal Debug and Release preserve all 124 bytes in exact current archive members.
The full canonical model-frame code and bindings remain unchanged from the immutable baseline.
All 29 supplied views have one proved owner. Composed model-row execution remains unqualified.

## Track material initializer

Main `00579CD0` now has its complete 142-byte body and 45 instructions.
Its native loops prove two 240-byte output tables and two 80-byte input tables.
These four owners total 640 bytes, with no padding credit.
The initializer composes with both existing material lookups and the actual coordinate constants.

Both configurations pass 69,696 comparison groups through four actual object origins.
The checks cover every initialized cell, 16 input patterns, 12 floating-point controls, and three pending stack depths.
All 142 native bytes and ten address bindings match.
Other lookup indices and full track startup remain unqualified.
Evidence is in `.local/core/model-material-initialize-v1/CONTRACT.md`.

Normal Debug and Release each pass 69,696 groups through four exact current archive origins.
Both initialized tables and all four bounded owners pass byte, binding, protection, and overlap checks.

## Material force and response readers

Main `00579F10` now has its complete 522-byte material-force frame.
The two missing readers at `00579E50` and `00579E60` add 35 bytes in readable C++.
The force function composes with the actual material initializer, both owned tables, and existing readers.
All five existing reader bodies and bindings remain unchanged, excluding compiler alignment after return.

One directly addressed read-only force cap adds four bytes at `006F6614`.
The other five indexed views remain unowned, with explicit fixture backing.
No enclosing storage extent is guessed.

Both configurations pass 1,804,896 groups through seven actual object origins.
The checks cover raw float values, extended returns, public argument reuse, coefficient aliases, and twelve floating-point controls.
The complete native frame, seven bindings, and all control-flow joins pass.
Only masked exceptions and stated aliases qualify.
Full collision startup and the whole game remain incomplete.
Evidence is in `.local/core/model-material-force-v1/CONTRACT.md`.

Normal Debug and Release each pass 1,804,896 groups through seven exact current archive origins.
The complete force frame, readable readers, canonical providers, and four-byte cap retain their stated qualification.

### Track graphics profile loader

Main `00573AF0` now supplies the complete 202-byte track graphics profile loader in readable C++.
The twenty-byte setters at `005D5300` and `005D5330` retain their original frames.
The three bodies contain 242 native bytes and 56 instructions.
Five separately addressed writable strings add 61 payload bytes.
Profile objects, distance words, and description bytes remain unowned external views.

Each private configuration passes 864 comparisons against all 242 relocated native bytes.
The checks cover callback order, both profile buffers, fresh distance reads, receiver changes, and full setter EAX results.
They use eighteen raw float patterns and three actual production objects.
Profile initialization, loading, removal, and renderer leaves are controlled boundaries.
The combined RTS loading graph, arbitrary private stack aliases, faults, concurrency, and complete startup remain unqualified.
Shared normal checks pass in both configurations.

Normal Debug and Release each pass 864 groups through three exact current archive origins.
The readable loader and both native setter frames pass.
Profile initialization, loading, removal, and renderer leaves remain controlled boundaries.
The full RTS loading graph and startup remain unqualified.

### Track graphics profile lifetime and loader frame

Eight Main lifetime functions add 150 native bytes and 34 instructions.
Their addresses run from `00572AD0` through `00572B80`, with exact bounds in the evidence packet.
Two readable initializers preserve ordered stores; six wrappers retain exact native frames.
Two zero-filled profile objects own 92 bytes at `00C71F58` and `00C71F98`.
The native startup slots remain unowned views.

The existing `00573AF0` loader now retains its complete 202-byte frame.
Actual registration exposed a Debug output at stack minus 80 bytes instead of native minus 52 bytes.
The old Release prefix passes and remains an explicit passing control.
Both private configurations pass 218 groups through 41 actual object origins.
Actual profile registration, removal, destruction, tree operations, memory operations, and the CRT exit vector compose in these checks.
File parsing and lowest callbacks remain controlled boundaries.
The later provider check disproves the constructor byte-clear claim. The source already clears both bytes.
Full startup and the complete loader remain unqualified.
Evidence is in `.local/core/track-graphics-profile-lifetime-v1/CONTRACT.md`.

Normal Debug and Release each pass 218 groups through 41 exact current archive origins.
The complete loader frame, six lifetime wrappers, two readable initializers, and two bounded profile owners pass.
File parsing, lowest callbacks, and full startup retain the stated limits.

### Float-profile callback frames

Five existing Main float-profile methods now retain 253 native bytes and 94 instructions.
The initializer and four text methods preserve original registration, scanner, and formatter callback frames.
All ten old Debug and Release probes fail the retained frame regression.
The corrected methods and original references pass each first-publication control.

Both private configurations pass 32,112 full groups through 185 actual object origins.
Actual initialized registration, removal, tree, memory, scanner, and formatter graphs compose.
One bounded writable format owns three bytes at `0071E864`.
Pool identities, cold guards, and the lowest dispatcher retain their stated fixture limits.
The earlier constructor byte-clear claim is wrong; the sealed source already clears both bytes.
No constructor correction or new function credit is claimed.
Evidence is in `.local/core/float-profile-provider-frames-v1/CONTRACT.md`.

Normal Debug and Release each pass 32,112 groups through 185 exact current archive origins.
All five corrected float-profile frames, nine bindings, and five unchanged neighbors pass.
The actual numeric scanner, formatter, and initialized profile graphs compose within the stated boundaries.
The earlier constructor byte-clear claim is disproved; no constructor correction receives credit.

### Profile load frame and import edge

The existing RTS loaders at `10010B50` and `10011380` preserve 228 native bytes and all 96 instructions.
Its open call publishes the identifier argument as its output home.
Both old Debug and Release probes use the wrong filename home and fail.
The corrected providers and original controls pass.

Independent review also proves shifted allocator argument homes in both old file-buffer providers.
The complete corrected pair retains original allocation and free homes through the actual memory dispatcher.

Main `005CFD26` now preserves its import tail frame in both configurations.
The original six-byte indirect jump resolves to a five-byte direct jump without an import-cell owner claim.
The old Debug wrapper fails its frame probe; old Release already passes.
No new function or storage owner receives credit.

Both private configurations pass 42,768 groups through 195 actual object origins.
The actual default restore, file-buffer loader, initialized parser, and float scanner graphs compose.
File I/O, command-line handling, tokenizer thread storage, and the lowest memory dispatcher remain controlled.
Other runtime binding bodies retain their generated bytes and targets.

The category loader remains unchanged and outside this qualification.
Full filesystem startup and drop-in compatibility remain unproved.
Evidence is in `.local/core/category-profile-load-frames-v1/CONTRACT.md`.

The initial smaller freeze is superseded before common integration; its source snapshots and failing baselines remain local.
Three existing bodies receive corrections without new function credit.

Normal Debug and Release each pass 42,768 groups through 195 exact current archive origins.
Both RTS frames preserve 228 native bytes, 96 instructions, and eleven call fields.
The Main import edge resolves six indirect bytes to five direct bytes without an import-cell owner claim.
The actual parser and numeric graph compose within the stated controlled boundaries.

### Category coefficient profile frame

The existing Main body at `00529B90` now preserves 224 native bytes and all 74 instructions.
The original two-profile frame publishes its first registration output at entry stack minus 160 bytes.
Old Debug and Release publish that output at minus 220 and minus 208 bytes; both baseline probes fail.
The corrected provider and original controls pass.

Both private configurations pass 2,134 groups through 199 actual object origins.
The five-category loop composes actual registration, default restore, file-buffer, initialized parser, numeric scanner, tree, and memory providers.
Four call fields and ten data fields retain their native targets.
One bounded writable filename owns twelve bytes without new function credit.

Cases cover all five-category open, read, and buffer-allocation failure masks, public argument changes, profile aliases, and writable data changes.
The fixture compares profile snapshots, outputs, events, flags, published homes, and x87 state.
Raw void EAX address residue and FPU addresses and selectors remain excluded.
File I/O, command-line handling, tokenizer thread storage, and the lowest memory dispatcher remain controlled.

Cold initialization, registration allocation failure, faults, concurrency, and complete filesystem startup remain unqualified.
Evidence is in `.local/core/category-coefficient-native-frames-v1/CONTRACT.md`.

Both shared configurations pass 2,134 groups through 199 actual archive origins.
The category frame preserves 224 native bytes, 74 instructions, and fourteen fields.
The writable filename owns twelve bytes; its bound comes from the original first NUL.
Registration allocation failure, complete cold startup, and full filesystem loading remain unproved.

### AI coefficient loader frame

The existing Main loader at `0050EE70` now preserves 405 native bytes, 124 instructions, and 39 fields.
Its terminal tail jump ends at `0050F004`; the retained 660-byte export crosses into the next function.
Old Debug and Release registration outputs differ from the original entry stack minus 68 bytes.
Both preserved baselines fail before correction, and both corrected controls pass.

Five bounded writable strings add 48 payload bytes without new function credit.
Both private configurations pass 1,644 groups through 204 actual object origins.
Actual series, profile, parser, numeric, tree, memory, category, and initialized pit-lane providers compose within the stated boundaries.
All 144 original coefficient records match native scalar and string fields.

The frame retains late public track reads, pending directory arguments, writable literal reads, profile snapshots, and the tail packet.
Main directory entries and lowest file and memory callbacks remain controlled.
Cold pit-lane construction, registration allocation failure, faults, concurrency, full filesystem startup, and drop-in compatibility remain unqualified.
The initialized pit-lane provider executes without whole-frame qualification here.
Evidence is in `.local/core/ai-coefficient-loader-frame-v1/CONTRACT.md`.

Both shared configurations pass 1,644 groups through 204 actual archive origins.
The corrected AI loader preserves 405 native bytes, 124 instructions, and 39 fields.
Five writable strings own 48 bytes, and all 144 coefficient records match native scalar and string fields.
The initialized pit-lane tail executes without whole-frame qualification; cold startup and full filesystem loading remain unproved.

### Cold pit-lane profile initialization

Main `004FFE10` now preserves its complete 255-byte initializer frame and 82 native instructions.
The old formatter varargs home differs in both builds; immutable first-publication probes preserve those failures.
The unchanged readable reverse destructor at `004FFF10` has 28 native bytes and receives no correction credit.

Two writable strings own 22 bytes without overlap across 2,371 baseline COFF members per configuration.
The parameter iterator endpoint and filename use separate symbolic bindings for native `00748EF4`.
All 15 parameter records independently match the original scalar fields and string bytes.

Private Debug and Release pass 988 complete groups through 201 actual object origins.
Actual formatting, profile registration, loading, reload, numeric scanning, memory operations, and reverse destruction compose.
Successful ordinary loads independently produce 1.5 in all 30 outputs.

Exit-vector capacity and locking, file services, command-line processing, tokenizer TLS, and the lowest memory dispatcher remain controlled.
Cold pools, full filesystem startup, concurrent calls, unmasked faults, and drop-in compatibility remain unproved.
No original executable runs.

Both shared configurations pass 988 groups through 201 actual archive origins.
The corrected initializer preserves 255 native bytes, 82 instructions, and 20 fields.
Two writable strings own 22 bytes, and all 15 parameter records match native scalar and string fields.
The unchanged readable reverse destructor composes without new-body or correction credit.


### Track path reader and floor

Five new Main bodies cover 849 native bytes and 297 instructions.
The path reader at `0050C630` retains its complete 511-byte frame.
The conditional delete tail at `0050C8B0` retains 18 bytes and its public free argument.
The row copy at `0050C830`, default rows at `0050C870`, and floor at `006C503F` remain readable C++.
These three readable bodies cover 320 native bytes.

Three Main import tails bind verified RTS exports without new function or owner credit.
Their original tails cover 18 bytes; the rebuilt direct tails use 15 bytes.
Both shared configurations pass 4,786 differential groups through 14 actual archive origins.
The independent graphics review passes.

Checks cover forward overlap, negative row counts, file failures, fallback rows, public argument changes, and floating-point edge cases.
Actual scalar, read, close, temporary-memory, and x87 providers compose within the stated boundaries.
Opening, raw IO, the lowest memory dispatcher, geometry, and math error handlers remain controlled.
The following recovery adds the larger startup caller at `0050C8D0`.
Unowned state views, hardware exceptions, full filesystem startup, and drop-in compatibility remain open.
Evidence is in `.local/core/track-path-file-loader-v1/CONTRACT.md`.


### Track path startup and lifetime

Seven Main bodies add 2,192 native bytes and 660 instructions.
The parent at `0050C8D0` loads thirteen paths and builds their geometry.
Cleanup at `0050D050` releases scratch, five splines, eleven buffers and loaded paths.
The status reset at `0050D1D0` remains readable C++ over 39 native bytes.
The other six bodies retain 2,153 exact native bytes and their public callback homes.
No new state owner or import glue receives credit.

Both shared configurations pass 120 direct differential groups and two complete startup comparisons.
The connected comparisons use the actual geometry, file reader, temporary-memory wrappers, formatter, floor and integer conversion.
Each connected run loads thirteen files, performs 43 allocations and completes scratch initialization.
An eight-sample path satisfies the native six-row smoothing precondition.
The actual CRT thread lookup uses explicit initialized fixture storage.
Two scratch-allocation fault prefixes per configuration receive no completed-group credit.

The AI loader, directory calls, Main allocator/free and raw file IO remain controls.
The temporary-memory dispatcher and lowest coordinate callback also remain controls.
The coordinate callback supplies a synthetic closed path.
Cold CRT startup, full world loading, filesystem startup and exception unwind remain unqualified.
The independent networking review passes.
Evidence is in `.local/core/track-path-startup-v1/CONTRACT.md`.

### Track-section profiles and callbacks

Forty complete Main bodies add 5,248 native bytes and 1,718 instructions.
Twenty bodies preserve 5,004 exact native bytes; twenty readable C++ bodies represent the remaining 244 bytes.
The group loads flagger profiles, recognizes five model records, creates callbacks, updates them, and releases their resources.
It adds no storage owner or import glue.
The existing 13-slot profile table remains the canonical owner.

| Native entries | Bytes | Instructions | Behavior |
| --- | ---: | ---: | --- |
| `00412640`, `00412670`, `00412680` | 88 | 30 | Profile object initialization, destructor registration, and destruction |
| `004126A0` | 17 | 7 | Profile buffer clear |
| `004126C0`, `00412930`, `00412AA0` | 1271 | 406 | Three complete profile loaders |
| `00412BE0` | 33 | 13 | Combined profile initialization |
| `00412C10` | 68 | 25 | Model name copy |
| `00412C60`, `00412C70`, `00412C90`, `00412CA0`, `00412CB0` | 45 | 12 | Action and rate queries |
| `00598270`, `00598440`, `00598480` | 734 | 273 | Published update callbacks |
| `00598560`, `005985A0`, `005985C0`, `005986B0`, `005986E0`, `00598740`, `00598770` | 647 | 199 | Section cleanup and optional scene removal |
| `00598820` | 255 | 95 | Complete section load parent |
| `00598920`, `00598C70`, `00598E20` | 2009 | 622 | Model recognizers and callback construction |
| `00599460`, `00599470`, `00599480`, `00599490` | 27 | 12 | Start/finish retain, release, and interface queries |
| `005994A0`, `005994B0`, `005994C0`, `005994D0` | 27 | 12 | Stop/go retain, release, and interface queries |
| `005994E0`, `005994F0`, `00599500`, `00599510` | 27 | 12 | Pit retain, release, and interface queries |

Both normal shared configurations pass the complete byte and named-field checks.
Each also passes 2,978 direct readable-function groups and 23,760 paired callback updates.
The callbacks cover twelve x87 controls, zero or two pending values, public argument words, and all fifteen published methods.
Twenty-four paired reload sequences compare full x87 state across the actual load graph.
Independent rounding checks cover 2,880 transform components per configuration.

Actual CRT, profile, parser, file, archive, model factory, memory, and cleanup providers remain in the graph.
The fixture supplies generated files and declared external renderer, material, scalar, texture, and scene interfaces.
The actual destructor registration and CRT table walker execute; complete process termination is not claimed.
Scene cleanup passes actual model pointers through virtual slot `44` before releasing each resource.
Repeating cleanup causes no extra releases.

Fourteen paired failure cases preserve native errors and partial profile publication in each configuration.
A missing profile file rejects the operation.
Malformed action rows stop scanning, but the native loaders accept the preceding rows and return success.
The reconstructed bodies preserve that policy.

The independent static, frame, connected, and normal reviews pass.
Evidence is in `.local/core/track-section-initialization-v1`, `track-section-composition-v1`, and `track-section-normal-v1`.
Cold startup, allocation failure, exception unwinding, original renderer behavior, and full game compatibility remain unproved.


### Recorded-model arrays and protected-pool lifetime

Eleven complete Main functions add 1,498 native bytes and 462 instructions to the integrated core source inventory.
Their 138 address and call fields have independent native and linked-reference checks.
The two source files are `recorded_model_startup.cpp` and `recorded_model_lifetime.cpp`.
They add no storage owner or import cell.

| Main entry | Bytes | Behavior |
| --- | ---: | --- |
| `00401F80` | 49 | Call array destructors in reverse order |
| `005AA000` | 10 | Construct the arrays and register cleanup |
| `005AA010` | 163 | Construct model and auxiliary arrays, then initialize the grid |
| `005AA0C0` | 12 | Register the actual array destructor |
| `005AA0D0` | 548 | Destroy holders, return protected cells, and delete locks |
| `005AA920` | 439 | Construct three protected fields and publish the base table |
| `005AAAE0` | 239 | Initialize the guarded double pool and timestamp mask |
| `005AABD0` | 28 | Increment a lock and test the minus-one-to-zero transition |
| `005AABF0` | 8 | Decrement a lock and return its captured pointer |
| `005AAC00` | 1 | Return without work |
| `005AAC10` | 1 | Return without work |

The startup pointer at `0071E138` identifies `005AA000` in the original image.
The fixture calls this actual entry explicitly; it does not prove the full CRT initializer table.
Construction creates 48 models with stride `15B8` and 48 auxiliary records with stride `32C`.
The entire canonical model-storage object remains linked, including its interior aliases and complete BSS extent.

Both shared configurations pass 48 complete native/current pairs through 114 actual canonical object origins.
The matrix covers twelve x87 controls, zero or seven pending values, and two initial byte patterns.
It verifies ESP, four nonvolatile registers, x87 control, status, tags, and all eight raw register values.
Instruction and data pointers, selectors, and last-opcode metadata remain excluded.
The fixture tests public argument mutation, signed traversal exits, zero and wrapping strides, atomic wrap, and lock argument self-alias.

Actual CRT heap, TLS, lock-table, exit-registration, and exit-table providers remain in the graph.
Real timestamp instructions supply CPU readings with independent range and encoding checks.
Each operation checks 144 real Win32 lock lifetimes and complete float/double pool membership after cleanup.
Opaque lock bytes and sampled timestamp storage have the explicit private-contract exclusions.

Native bytes, all fields, stack joins, current linked code, provider selection, raw-index relocations, and logical extents pass normal checks.
Both builds, the gated reconstructed checker, and independent private/normal reviews pass.
No original game executable ran.

Positive holders, full recorded-model activation, allocation failure, concurrency, and exception-context identity remain unqualified.
The seven activation bodies and graphics drafts remain outside this accepted batch.
The normal transport component remains unlinked at 1,060 unresolved names.
Forcing both integrated objects exposes 1,078 names; this diagnostic receives no complete-operation credit.

The original private freeze lost fifteen artifacts after a fixture path error.
The explicit repair record is `.local/core/recorded-model-evidence-recovery-v1`.
It retains the old seals and identifies every unavailable hash.
Normal evidence is in `.local/physics/recorded-model-array-normal-v1`.
Independent normal review is in `.local/core/recorded-model-array-normal-review-v1`.
Acceptance and historical path mappings are in `.local/core/recorded-model-array-shared-v1`.

### Server-model array construction and cleanup

Four complete readable functions now compile through `server_recorded_model_startup.cpp`.
Their native spans contain 979 bytes, 298 instructions, and 87 address or call fields.

| Address | Bytes | Behavior |
| --- | --- | --- |
| `00562520` | 10 | Construct the server models and register cleanup |
| `00562530` | 457 | Construct 48 records and publish their derived table |
| `00562700` | 12 | Register the actual server destructor |
| `00562710` | 500 | Release holders, return protected cells, and delete locks |

Original CRT cell `0071D828` names `00562520`.
The records start at `00C12030` with stride `15B8`.
The second float field refills its key through the actual native helper.
The double field uses the existing complete 616-byte constructor at `004F6560`.
Construction then publishes base table `006F5DEC`, constructs holders, and finally publishes derived table `006F5DC8`.
Its first virtual target is `00562E80`; the abstract base table does not supply activation.
The destructor preserves the distinct inline atomic return for the second float key.
These are borrowed views, with no new storage or import ownership.

Both private configurations pass 48 complete native/current operations through 111 production origins.
The matrix covers twelve x87 controls, zero or seven pending values, and zero or A5 initial bytes.
It checks all 144 real lock lifetimes, timestamp encoding, complete pool membership, and registered cleanup.
Independent review decodes every native field and stack path and checks every selected provider and linked source section.
The ordinary ABI comparison retains ESP, nonvolatile registers, x87 control, status, tags, and all raw register values.
Instruction/data pointers, selectors, last-opcode metadata, sampled timestamps, and opaque lock internals have explicit exclusions.

Both common builds and the rebuilt checker pass.
Every loadable section and binding in the new canonical member matches the privately qualified object.
All previous archive members retain identical loadable semantics.
Only debug records and linker-discarded compiler checksums are excluded from this transfer check.
The new archives do not receive a repeated runtime claim.

Private runtime evidence is in `.local/physics/server-model-array-startup-v1`.
Independent review is in `.local/core/server-model-array-review-v1`.
Shared acceptance and exact historical path mappings are in `.local/core/server-model-array-shared-v1`.
Positive holders, allocation failure, contention, exception context, activation, and full startup remain unqualified.

### Recorded-bank activation and cold lifecycle

Seven complete functions now compile through `recorded_model_activation.cpp`, `recorded_bank_startup.cpp`, and `recorded_bank_configuration.cpp`.
Their native spans contain 3,600 bytes, 1,084 instructions, and 263 address or call fields.

| Address | Bytes | Behavior |
| --- | ---: | --- |
| `00562E80` | 202 | Resolve geometry and activate a recorded model |
| `00550BC0` | 128 | Configure banks for the selected model |
| `0054BDD0` | 10 | Construct banks and register cleanup |
| `0054BDE0` | 511 | Construct four bank records |
| `0054BFE0` | 12 | Register the bank destructor |
| `0054BFF0` | 456 | Release protected fields and delete locks |
| `0054C1C0` | 2281 | Configure one bank from actual descriptor values |

Original CRT cell `0071D5D4` names `0054BDD0`.
The borrowed bank view starts at `00BF3A20`, with native stride `A39`.
The source defines no new public storage object.
Configuration retains native public argument homes, x87 operations, spill points, and actual protected-value providers.

The cold fixture runs genuine constructors, a bounded CRT startup subset, loopback setup, virtual activation, transport close, and six registered callbacks.
Both configurations pass 192 complete native/current pairs.
The matrix covers twelve x87 controls, two pending-flag states, two memory patterns, and two model selections.
Each configuration contains 96 continuous pairs and 96 pairs with separate phase seeds.
Continuous phases retain the full status word and all eighty register bytes.
The comparison excludes environment bytes 12 through 27.

Each state contains 1,168,176 bytes.
Active-state checks decode protected values and check timestamp ranges, checksums, unique cells, and complete pool partitions.
Retired images include 96 complete model records and four banks, with declared protected regions excluded.
All 380 real lock lifetimes balance.
The comparison excludes complete retired contexts, auxiliary images, raw protected-region identity, and exact final free-chain order.
The bounded callbacks do not establish complete CRT startup or termination.

Both shared builds and the rebuilt Debug checker pass.
Every loadable byte, binding, and external definition in the three new objects matches the qualified private objects.
All 2,436 existing archive members retain identical loadable semantics.
No repeated cold-runtime result is claimed for the shared archives.

Cold runtime evidence is in `.local/core/recorded-model-activation-v1`.
Independent cold reviews and source preflight are in the corresponding `.local/physics/recorded-model-*` packets.
Shared acceptance and historical path mappings are in `.local/core/recorded-bank-activation-shared-v1`.
The earlier activation exclusions apply to their historical checkpoints.
Physical model admission, positive holders, allocation failure, contention, arbitrary receiver aliases, and full startup remain unqualified.
Both physical builders remain linked but unentered in this loopback branch.

### Session collision-model builders and helpers

Seven complete functions now compile through five readable C++ units.
Their native spans contain 5,454 bytes, 1,578 instructions, and 211 address or call fields.
They add no storage owner or import cell.

| Main entry | Bytes | Behavior |
| --- | ---: | --- |
| `00432D30` | 91 | Release the selected model and its parts |
| `00432D90` | 2164 | Construct or replace the selected model |
| `004339C0` | 288 | Expand bounds from contact rows |
| `00433AE0` | 93 | Initialize bounds and expand them |
| `00433B40` | 357 | Write four rows from genuine bank geometry |
| `00433D80` | 2402 | Construct a generic model |
| `00578E80` | 59 | Attach the selected model and parts to the bank |

Construction retains native allocation, reference counts, output publication, failure branches, and cleanup order.
The x87 kernels retain native arithmetic order, rounding points, spills, and live extended values.
Readable C++ supplies the object construction and lifetime control flow.
Existing collision primitives and deleting methods come from their actual qualified implementations.

The bounds initializer uses the corrected eight-input capture before its first output store.
The selected private lifetime and bounds objects come from `bounds-v4`.
The geometry object comes from `core-helpers-v2`, as consumed by the final geometry fixture.
The builder objects come from `selected-builder-v2` and `generic-builder-v2`.
The earlier lifetime source with the public-word alias defect remains excluded.

| Initialized operation | Complete pairs or sequences per configuration |
| --- | ---: |
| Bounds expansion | 6337 pairs |
| Bounds initialization and expansion | 6337 pairs |
| Geometry rows | 38016 pairs |
| Two selected-model builds | 384 sequences |
| Actual generic dispatch followed by two selected builds | 336 sequences |
| Type-tree allocation failure boundaries and success | 528 sequences |
| Generic builder with six output-alias modes | 1728 pairs |

The existing-model operation creates its prior model through the actual dispatcher and selection setter.
The type-tree operation obtains capacities through real pool pops and enters genuine preparation and failure paths.
The generic operation checks fresh public-word reads around overlapping outputs and object fields.
Native builder controls call independent native controls for the root helpers.
The comparisons retain preserved registers, public words, constructed records, pools, auxiliary state, and all eight raw x87 values.
Floating-point metadata bytes 12 through 27 remain excluded.

Both shared builds and the import-gated rebuilt Debug checker pass.
All five new shared objects match the qualified private loadable bytes, raw-index bindings, and external definitions.
All 2,444 prior archive members retain identical loadable semantics.
No focused runtime result is repeated for the normal archives.
All five units retain only their qualified `/Oy-` and `/Gy-` source options.
The collision-specific IA32 and strict floating-point options do not apply to these units.

Private operation evidence is in `.local/core/session-model-construction-v1`.
Independent preflight and normal transfer reviews are in the `.local/physics/session-model-core-*` packets.
Shared acceptance and historical path mappings are in `.local/core/session-model-core-shared-v1`.
Geometry runtime coverage uses the genuine default bank-zero constructor.
Generic direct comparisons use model indices zero and one, with a separate static admitted-domain proof for zero through 47.
Physical model admission, loaded racing configuration, unsafe aliases, foreign callbacks, unmasked exceptions, and complete startup remain unqualified.
The cold loopback activation fixture still leaves both builders unentered.



## Physical model construction and bounded cleanup

Twelve complete functions now compile through three shared C++ units.
Their native spans contain 1,412 bytes, 438 instructions, and 104 address or call fields.
The startup wrappers construct 48 physical models and the bank, then register their actual exit callbacks.
The cleanup path calls the recovered recursive tree cleanup and genuine one-byte exit callback.

Both configurations pass 120 private differential pairs: 24 natural empty lifecycles and 96 admitted finite tree cases.
The comparisons retain record bytes, protected cell partitions, lock order, callback order, and actual floating-point state.
Both shared builds and the rebuilt Debug checker pass. All three private code objects transfer without loadable semantic changes.
All 2,449 previous archive members retain their accepted loadable semantics.

The lifecycle-only checkpoint keeps those storage views borrowed. The later range batch below supplies three exact pool ranges.
The bank storage and bank table remain borrowed.
The earlier private cells have different alignment from the original. That lifecycle-only batch grants no owner or all-consumer alignment credit.
Pending exception depth one, physical admission, native tree production, and complete CRT shutdown remain unqualified.
The separate 62-byte bank visitor remains a private compile candidate and receives no inventory credit.

Evidence: `.local/core/physical-model-lifecycle-shared-v1/checkpoint.json`.
Runtime evidence: `.local/network/physical-model-lifecycle-runtime-v2/inputs.json`.
Independent runtime review: `.local/physics/physical-model-lifecycle-runtime-review-v2/evidence/review-seal.json`.


## Physical bank visitor and aligned pool ranges

Main `00578E20` contains 62 bytes and 28 instructions.
Readable C++ now captures its callback and wrapped end address before the loop.
Each iteration reads the current item, selected item, and their payloads in native order.
The full return word preserves the raw empty count, matching payload, or callback result from the final iteration.
No assembly wrapper implements this function.

Seventeen private pairs pass per configuration. They include callback-home mutation, selected-item changes, wrapped counts, and the actual `005F6020` restore callback.
The retained projections include full return words, stack cleanup, nonvolatile registers, events, and complete payload arrays.
The earlier void declaration remains historical and unexecuted.

The aligned storage contributes these exact loader-zero ranges:

| Native address | Bytes | State |
| --- | --- | --- |
| `00FA9D1A` | 1 | Cleanup guard |
| `00FA9D60` | 18432 | 576 cells with 32-byte stride |
| `00FAE560` | 16 | Head, base, byte count, and stride |

Both compiled contributions preserve 32-byte cell alignment and the exact cell-end/descriptor identity.
Padding remains outside these ranges. The separate initialization guard at `00FA9D51` remains unrecovered.
These bounds describe observable native state. They do not establish an original C++ class size or unused trailing padding.
The generic four-word copy at `00519C80` handles node payloads and does not prove descriptor size.

The aligned lifecycle fixtures pass 120 private pairs per configuration with real locks, protected values, callback order, and floating-point state.
Finite external tree nodes remain admitted inputs. The native node-production workflow does not receive credit.
Both normal builds and the rebuilt Debug checker pass. All 2,452 prior members retain their loadable semantics.
The two new normal members match qualified private code and data. No focused normal runtime rerun is claimed.

Evidence: `.local/core/physical-bank-visitor-and-pool-shared-v1/checkpoint.json`.
The full bank caller, physical admission, pending exception depth one, and full CRT shutdown remain unqualified.

## Auxiliary mode lifecycle in readable C++

Five complete Main functions now have readable C++ bodies in two existing source units.
The native spans contain 1,528 bytes.

| Native address | Bytes | Operation |
| --- | --- | --- |
| `00521BC0` | 728 | Start the auxiliary mode |
| `00521FE0` | 327 | Reset the auxiliary mode |
| `00522320` | 466 | Finish the auxiliary mode |
| `0040ECE0` | 6 | Return the constant flag count, 39 |
| `00540880` | 1 | Return without changing state |

The last function is a genuine native one-byte return.
Its compiled `RET 0` has the same normal effect.
It is not a placeholder for unknown behavior.

The start function preserves the native selector read before the model-index read.
Clang optimization is disabled for this function because the initial compiled body reversed those reads.
The earlier objects and the failing comparison remain in the private evidence folder.
All compiler commands and all 101 CMake property blocks stay unchanged.

Five instruction graphs match an independent field-and-call ledger for 1,896 normal returns and three low-address prefixes each.
The graphs cover native code, both compiled configurations, and both native byte baselines.
The selected frame range is `S-152..S+3`, where `S` is the entry stack pointer.
Three public objects that intersect this private range are excluded.
The low-address cases receive no return or exception-handling credit.

The finish function preserves three different floating-point conditions, including their NaN behavior.
Comparisons include infinities, signed zero, and subnormal values.
Profile values and model time use exact symbolic rounding at their native stores.
These checks assume normal masked x87 completion and an empty entry stack.
Floating-point exceptions, status flags, timing, and complete backend behavior remain outside the claim.

Six current private objects compile without executing the game or any recovered target.
The nine compiler attempts include one missing-header failure and two later superseded objects.
The packet preserves every source, command, object, and available log.
Two owned PDB versions were hash-recorded before removal.
The 94 earlier reachable functions and 84 storage owners retain their accepted bytes and relocations.

Evidence: `.local/core/vehicle-auxiliary-lifecycle-readable-v1/evidence.json`.
No complete source-built game or component replacement is claimed.

## Auxiliary setters and group output in readable C++

Thirteen complete Main functions now have readable C++ bodies in two existing source units.
Their native spans contain 1,374 bytes.

| Native address | Bytes | Operation |
| --- | --- | --- |
| `005234B0` | 109 | Set the first flag |
| `00523520` | 109 | Set the second flag |
| `00523590` | 23 | Set the model kind |
| `005235B0` | 164 | Clamp and set a parameter slot |
| `00523AC0` | 52 | Copy the mode snapshot forward |
| `00523B00` | 724 | Write one group output |
| `0040EDC0` | 37 | Combine the two flag checks |
| `0040EE50` | 44 | Check whether a group is enabled |
| `00535440` | 26 | Check model kind five |
| `00557D80` | 20 | Load a parameter minimum |
| `00557DC0` | 20 | Load a parameter maximum |
| `00441750` | 23 | Read the first indexed flag |
| `00441770` | 23 | Read the second indexed flag |

The setters preserve reads and writes of the original argument slots.
The group writer uses the original pointer slot for rounded angle bounds.
It uses the original third argument slot for the rounded blend factor.
Snapshot copies retain forward overlap behavior.
The native angle loops retain their unbounded behavior.

Local volatile member-function pointers preserve argument stores in the affected callers.
Clang otherwise removed these stores after inspecting the new function bodies.
Disabling optimization in the callees introduced early argument reads and was rejected.
All three rejected compiler stages remain in private history.
No source unit, header file, storage owner, or CMake rule was added.

Five instruction graphs match an independent field-and-call ledger for 5,200 returns and eleven partial paths each.
They cover every reachable instruction in all thirteen native and compiled functions.
Four unreachable alignment instructions in each compiled extended unit receive no function credit.
The measured private frame range is `S-252..S+3`, where `S` is the entry stack pointer.
Four intersecting public objects are excluded.

Exact fractions model native floating-point rounding with 64-bit precision and round-to-nearest ties-even.
Separate stores round values to the native 32-bit format.
Fifty mathematical boundary checks pass.
Geometry arithmetic uses finite operands and normal masked x87 completion.
Nonfinite arithmetic, status flags, traps, unsupported extended encodings, and physical fault behavior remain outside this proof.

Two changed lifecycle callers pass 1,680 returns and two partial paths in each of five instruction graphs.
Their measured frame range is `S-168..S+3`.
The other 97 existing function bodies and 84 storage owners retain their earlier code and relocation maps.
All 42 existing method tables remain undefined.

Twelve private compile commands succeed, with six current objects and six rejected historical objects.
Two owned PDB versions were hash-recorded before removal.
No game or recovered target was executed.
No complete game or component replacement is claimed.

Evidence: `.local/core/vehicle-auxiliary-setters-readable-v1/evidence.json`.

## Parameter readers in readable C++

Six complete Main parameter readers now have source bodies in two existing units.
Their native spans contain 258 bytes.

| Native address | Bytes | Operation |
| --- | --- | --- |
| `00557DA0` | 20 | Load the integer minimum |
| `00557DE0` | 20 | Load the integer maximum |
| `00557E00` | 20 | Load the floating-point step |
| `00557E20` | 20 | Load the integer step |
| `00557E40` | 151 | Decode and normalize a floating-point parameter |
| `00557EE0` | 27 | Decode a parameter word |

The floating-point reader returns a reloaded 32-bit float on every native path.
Its declaration now returns `float`, replacing the earlier void-symbol view.
The private extended-result alias was removed.
Working arithmetic still uses native extended precision.
One `FISTP` instruction preserves conversion under the current x87 rounding mode.
A C++ integer cast would truncate instead.

The reader preserves every original argument-slot write, repeated store, and late descriptor read.
It captures the parameter value before reading the descriptor pointer.
The word reader preserves the same callback packet and full 32-bit return value.
All four simple leaves retain wrapped six-byte table indexing.
No clamp, fallback value, or new storage owner was added.

Five instruction graphs match an independent ledger for 2,163 returning cases and 89 partial paths each.
All 77 native and 116 compiled reachable instructions are entered.
The measured private range is `S-72..S+3`, where `S` is the entry stack pointer.
The checks exclude 48 private intersections and 344 floating-point domain cases.
Nonfinite arithmetic operands and floating zero divisors remain outside this numeric proof.
Integer division failures receive partial-path credit only.

Twenty-three mathematical checks cover extended division, integer rounding boundaries, and the required intermediate 32-bit store.
The proof assumes round-to-nearest ties-even and masked x87 completion.
Unmasked exceptions, status flags, saved floating-point contexts, and physical fault handling remain unqualified.

Static initialization analysis identifies 52 descriptors and eighteen initial callback targets in 184 table entries.
Every selected callback defines its full word result and returns with an empty x87 stack.
This analysis adds no table, initializer, or callback-body recovery credit.
Arbitrary descriptor replacement and wider register observers remain outside the callback-entry proof.

Three changed setters pass 2,502 returns per instruction graph.
The changed start function passes 72 returns and one partial path per graph.
Their conservative private ranges are 96 and 192 bytes below the entry stack pointer.
The observed maximum depths are 92 and 172 bytes.
The other 108 existing function bodies and 84 storage owners retain their earlier code and relocation maps.
All 42 existing method tables remain undefined.

Fifteen private compiler attempts produced fourteen successful objects.
Six objects are current and eight remain historical.
The failed first command used incomplete private flags and produced no object.
Five observed PDB versions were hash-recorded before removal at two paths.
No source unit, header file, or CMake rule was added.

Evidence: `.local/core/auxiliary-parameter-readers-readable-v1/evidence.json`.
No complete game or component replacement is claimed.

## Auxiliary value controls and activation

Six complete bodies cover 692 native bytes:

| Address | Bytes | Function |
| --- | ---: | --- |
| `00523660` | 65 | First integer clamp |
| `005236B0` | 166 | Floating-point clamp |
| `00523760` | 65 | Second integer clamp |
| `005237B0` | 19 | Activation forwarding entry |
| `005237D0` | 219 | Seven-command dispatcher |
| `00520330` | 158 | Switch activation |

The integer clamps capture the argument after the minimum callback.
They leave its original slot unchanged.
The floating-point clamp preserves ordered comparisons and each original slot write.
Its final word copy preserves stored NaN bits on paths without a clamp.
One ordered comparison primitive preserves invalid signaling for quiet NaNs.
This primitive receives no separate recovered-function credit.

The activation child reads its argument after 27 sample callbacks and one activity callback.
Both entry points share one private implementation that retains the original argument-slot pointer.
The implementation helper has no original binary address or recovered-function credit.
The sample provider returns a loaded 32-bit floating-point value.
The activity provider defines only AL, the low return byte.
Neither provider receives new body credit.

The dispatcher preserves configuration, packet, and callback read order.
Its floating-point arguments retain their exact 32-bit patterns.
The original 28-byte control table supplies seven code targets and receives no storage-owner credit.

Five instruction streams match an independent scalar model for 1,650 returns and 163 selected partial paths each.
All 245 native, 303 Debug, and 291 Release semantic instructions are entered.
Each actual dispatcher also contains one terminal alignment instruction.
The private exclusion range conservatively extends 256 bytes below the entry stack pointer.
The observed maximum depth is 44 bytes.
The original argument slot remains public throughout the activation callbacks.

Twenty private compiler attempts produced twenty successful objects.
Six objects are current and fourteen remain historical.
Six observed PDB versions were hash-recorded before removal at two paths.
The evidence retains corrected argument forwarding, packet read order, and ordered-comparison stages.
The other 118 reachable function maps and 84 storage owners remain unchanged.
All 42 existing method tables remain undefined.

The proof includes selected public memory, callback packets, comparison results, and sticky invalid status.
Complete floating-point contexts, unmasked faults, physical call frames, and arbitrary backend observers remain outside this proof.
No target ran and no CMake rule changed.

Evidence: `.local/core/auxiliary-value-controls-readable-v1/evidence.json`.

## Auxiliary packet and status

Two complete bodies cover 486 native bytes.
`write_controls_005238d0` covers 185 bytes at `005238D0`.
`requires_attention_00523990` covers 301 bytes at `00523990`.

The packet writer reads the full flags argument first.
It reads the kind field before it captures the output pointer.
Its forward copies preserve overlap with the receiver and argument slots.
Every normal path returns the full word value one.

The status predicate retains the first descriptor pointer across later callbacks.
It reloads the model after the virtual callback, then reads the protected double between lock and unlock calls.
The double comparison follows unlock and uses the live margin constant.
The final floating-point test accepts both less and unordered results.
This differs from a C++ less-than expression for NaNs.
The function returns a BYTE in AL, the low return byte.
Its other return bytes and processor flags remain outside this contract.

Both bodies reuse the existing ordered-comparison primitive.
No storage owner, implementation helper, source unit, or header file was added.
The genuine contact updater remains an unresolved dependency with a void return type.
It receives no body credit.

Five instruction streams match an independent scalar model for 2,537 returns and 105 selected partial paths each.
All 173 native and 160 compiled semantic instructions are entered.
Each compiled packet writer also contains one terminal alignment instruction.
Twelve exact mathematical checks cover 64-bit floating-point decoding and encoding.
The proof includes selected invalid status at callbacks and public access boundaries.
Complete floating-point contexts, unmasked faults, and physical frames remain unproven.

Six private compiler attempts produced six current objects without a compiler failure.
Two observed PDB versions were hash-recorded before removal at two paths.
All 125 earlier reachable function maps and 84 storage owners remain unchanged.
The prior final function gains fifteen alignment bytes after its return, without reachable code changes.
The private exclusion range conservatively extends 128 bytes below the entry stack pointer.
The observed maximum depths are 36 native bytes and 64 compiled bytes.
All 42 method tables remain undefined, and all 101 CMake property blocks remain unchanged.

Evidence: `.local/core/auxiliary-packet-status-readable-v1/evidence.json`.

## Auxiliary switch queries

Three complete providers cover 467 native bytes:

| Address | Bytes | Function |
| --- | ---: | --- |
| `00520910` | 347 | Read one of 27 switch samples |
| `00520DF0` | 82 | Test one switch index |
| `00520E50` | 38 | Test all 27 switch indices |

The sample reader captures its optional descriptor before the virtual callback.
It reads the original index slot after that callback.
Every return supplies a loaded 32-bit floating-point value in ST0.
The implementation preserves all field offsets, flag pairs, and late constant reads.
Two native control tables contain 124 bytes and receive no storage-owner credit.
The replacement uses 68 bytes of private field offsets and a 16-byte compiler control table.

The indexed predicate adds the fields at offsets `4B` and `3B` with native x87 arithmetic.
A private 80-bit store keeps that addition before the threshold read without premature rounding.
Index 15 still performs its second comparison when the first test succeeds.
The predicate and the aggregate query return a BYTE in AL.
The aggregate query retains all 27 real index calls.

Five instruction streams match an independent scalar model for 5,109 provider returns and 51 selected partial paths each.
All 180 native and 140 compiled provider instructions are entered, including one compiled loop-alignment instruction.
The proof includes every 32-bit floating-point class and selected invalid status.
Five mathematical checks include an extended sum that differs from premature 32-bit rounding.

The same checks also compose the earlier activation entries with these complete providers.
The direct entry passes 480 returns and 438 partial paths per stream.
Its forwarding entry passes 480 returns and 442 partial paths per stream.
These checks add no recovery credit for the earlier 177 native bytes.

Six private compilations pass without a compiler failure or historical object.
Two PDB versions were hash-recorded before removal at two paths.
All 127 earlier function maps and 84 storage owners remain unchanged.
All 42 method tables remain undefined, and all 101 CMake property blocks remain unchanged.
The private exclusion range is a conservative 512 bytes below the entry stack pointer.
Observed depths are 36 native bytes and 96 compiled bytes.

Numeric checks use masked x87 completion with 64-bit precision and round-to-nearest ties-even.
The source retains real hardware addition and ordered comparison instructions.
Complete floating-point contexts, unmasked faults, private addresses, and wider register observers remain unproven.
The 300-byte contact updater remains pending because its output-byte definition needs a caller-context proof.
No default value or new guard hides that unresolved private byte.

Evidence: `.local/core/auxiliary-switch-query-readable-v1/evidence.json`.

## Auxiliary switch initialization and stop

Three complete entries now use readable C++ in the existing startup unit.

| Address | Native bytes | Purpose |
| --- | --- | --- |
| `00520130` | 56 | Initialize the switch owner, mode, context, and three sample arrays |
| `005202F0` | 63 | Stop the switch group and reset recording when no activity remains |
| `0054B4C0` | 42 | Reset the recording accumulator and update its flag |

Initialization reads the original context argument after it writes the owner.
The original argument slots can overlap the receiver. The comparison retains those aliases.
Each loop iteration clears one word in each of three arrays, in native order.

Stop captures the first model before it clears the mode byte.
It reads later owners and method tables again after the dependent calls.
Its native and compiled models use the complete recording setter bodies.
That setter captures the old flags before it reads the original argument byte.
All three entries return void, with native stack cleanup of 12, zero, and four bytes respectively.

Five instruction streams agree with the scalar model on 451 completed cases and 112 interrupted prefixes per stream.
Every selected instruction is entered: 58 native instructions and 63 compiled instructions in each configuration.
The comparison includes overlapping public argument slots and callback changes to the owner and recording flags.
The conservative private stack region is 256 bytes; the observed maximum is 20 compiled bytes.

Six compiler attempts succeed. All 130 prior function maps and 84 storage owners remain unchanged.
The 42 method tables remain undefined. All 101 CMake property blocks remain unchanged.
Two PDB files were hash-recorded before removal.
No target ran.

The publication and activity providers remain genuine native dependencies.
The virtual query returns a pointer; the final virtual call returns void.
Their deeper backend behavior, hidden register observers, physical private pointers, and fault contexts remain unproven.
Seven raw call sites and six complete caller regions support the bounded caller audit.
They do not prove complete control-flow coverage or complete replacement compatibility.

Evidence: `.local/core/auxiliary-lifecycle-entries-readable-v1/evidence.json`.

## Auxiliary activity and shared thresholds

Four complete entries now use readable C++ in the existing startup and extended-arithmetic units.

| Address | Native bytes | Purpose |
| --- | --- | --- |
| `00520E80` | 185 | Test current and recorded activity for one switch |
| `00520F40` | 49 | Walk the switch predicates, then test relative activity |
| `00520F80` | 48 | Divide the activity total by the live track reference |
| `00521150` | 13 | Pass the switch-array pointer to the extended calculation backend |

The indexed predicate retains native short-circuit reads and ordered comparisons.
Index 15 still runs its second section after a hit in the first section.
The sum and quotient retain extended x87 precision. No double or float store rounds these intermediate values.
The aggregate comparison uses the actual predicate and ratio bodies in each instruction stream.

The relay passes one real pointer argument on the stack.
The native backend at `00521160` removes four argument bytes and returns an extended value in ST0.
Its complete 970-byte witness supports that interface. It remains an unrecovered dependency and receives no new function credit.
The relay model checks pointer forwarding under supplied backend effects. It does not establish backend validity for low pointer values.

Two data owners add 112 bytes in the existing startup unit.
The mutable 27-float threshold array at `0071F2B8` retains all 108 native initial bytes.
The four-byte track reference at `00B8FA5C` retains the native loader's zero initialization.
Its existing C++ and assembly declarations resolve to one shared owner.
The indexed queries read mutable thresholds directly; the model does not replace them with fixed constants.

Five instruction streams agree with the scalar model on 2,857 provider returns and 69 interrupted prefixes per stream.
Four initial receiver collisions with private storage are explicit exclusions, with no return or coverage credit.
The same proof composes the earlier stop and reset entries: 112 returns, 100 interrupted prefixes, and one private-storage exclusion.
Those earlier entries receive no additional recovery credit.

All 102 native and 147 compiled executable instructions are entered.
Two compiled padding instructions after returns receive no executable credit.
The proof includes all IEEE binary32 classes and finite, zero, infinity, and quiet-NaN binary80 backend results.
It uses masked PC64, round-to-nearest-even arithmetic.

The backend signaling-NaN80 invalid-operation oracle remains unverified.
It tracks selected invalid-operation and divide-by-zero flags, with 15 separate checks of the numerical kernel.
The division rules follow the [Intel instruction reference](https://cdrdv2-public.intel.com/868140/253666-089-sdm-vol-2a.pdf#page=445).
Full floating-point environments, other exception flags, unmasked faults, physical private frames, and deeper backend behavior remain unproven.

Six compiler attempts succeed, with six current objects and two PDB files hash-recorded before removal.
All 133 prior function bodies and 84 prior owner contents and relocations remain unchanged.
An earlier predicate gains two bytes of compiler padding after its return.
The data section's compiler alignment increases from four to eight bytes; its existing contents and permissions remain unchanged.
The graphics compiler integration adds one property block. The previous 101 blocks remain unchanged, with 102 blocks now present.
No target, configuration, or link step ran.

Evidence: `.local/core/auxiliary-activity-gates-readable-v1/evidence.json`.

## Auxiliary value publication

The complete entry at `005210F0..0052113F` now has readable C++ in the existing startup unit.
The entry returns immediately when the model mode byte is zero.
Otherwise, it reads and forwards all 27 live switch values to `00520AF0`.
It then obtains the snapshot, applies the damage record, and calls the final owner method.
The code retains the owner reloads between these operations.
The slot provider at `00520AF0` now has a definition described in the next section.

Private x86 Debug and Release objects compile with warnings treated as errors.
A static instruction interpreter compares the original and Release access and callback schedules across 144 supplied scenarios.
The scenarios include callback changes to owners and later slots, null record results, and all major float bit classes.
The comparison retains every slot index, raw value bits, damage arguments, and normal stack balance.
The direct-reference scan finds the existing stop entry as the sole direct caller.
This scan does not prove complete control-flow or indirect-call coverage.

The comparison supplies callback behavior and does not prove the dependent functions.
It excludes physical private-stack aliases, hidden register observers, faults, and exceptions.
The Debug object has compilation evidence but no instruction-interpreter comparison.
No original binary, game component, historical archive, or check executable ran.
Evidence: `.local/core/auxiliary-publication-readable-v1/evidence.json`.

## Auxiliary damage dispatch

The complete code at `00520AF0..00520D7E` now uses C++ in the existing extended arithmetic unit.
The entry clamps its live FLOAT argument, selects a damage record, and dispatches 27 switch kinds.
Its third argument slot becomes the previous FLOAT sample after the record lookup.
The code retains the original argument slots and owner reads around callbacks.
Ordered comparison masks preserve the native NaN branches and boolean packets.
Two volatile member pointers retain actual sample arguments that the compiler otherwise removes.

The dispatcher connects the recovered integer writers at `0054B9B0` and `0054BA50`.
Five scalar writers now have definitions in the same extended unit.
The ratio writer now uses C++ as described in its section. The two indexed writers have definitions after the scalar writers.
Their declarations forward native DWORD packets without adding replacement behavior or recovery credit.
The original 108-byte jump table supports the switch mapping and receives no storage-owner credit.

Private x86 Debug and Release compiler objects pass compilation with warnings treated as errors.
An instruction interpreter compares 4,140 cases per native or compiler stream.
Every native instruction and every compiled executable instruction receives coverage.
Each compiler stream also contains one unentered padding instruction after the final branch.
The comparison includes public reads and writes, callback arguments, nonvolatile registers, and twelve bytes of argument cleanup.
The cases include all switch kinds, invalid unsigned indices, float boundary classes, callback changes, and null record results.

Five direct native call sites supply three stack arguments and ignore the result.
They occur in the entries at `00520260`, `00520550`, and `005210F0`.
The raw reference scan does not prove indirect callers or complete control-flow coverage.
Callbacks remain supplied effects. The comparison does not prove the dependent functions or floating-point exception behavior.
Physical private-stack aliases, hidden return lanes, asynchronous writes, and faults remain outside the comparison.
No original binary, replacement component, historical archive, or check executable ran.
Evidence: `.local/core/auxiliary-slot-readable-v1/evidence.json`.

## Scalar damage writers

Five complete native entries now have readable C++ in the existing extended unit.

| Entry | Native bytes | Packed flags | Raw FLOAT destination |
| --- | --- | --- | --- |
| `0054B800` | 51 | WORD at `+0x02` | `+0x54` |
| `0054B840` | 49 | DWORD at `+0x0C` | `+0x60` |
| `0054B880` | 49 | DWORD at `+0x0C` | `+0x5C` |
| `0054B8C0` | 49 | WORD at `+0x00` | `+0x4C` |
| `0054B900` | 51 | WORD at `+0x02` | `+0x50` |

Each entry multiplies the input FLOAT by three with extended x87 arithmetic.
The emitted conversion uses signed 64-bit FISTP with rounding toward zero and restores the original control word.
The writers retain the different flag-read and field-write orders.
The late raw input read remains at the original caller argument slot, including when flags overlap that slot.
The dispatcher's five calls now use one volatile member-pointer selection to retain their actual stack arguments.
No replacement helper, native table owner, source file, or build rule is added.

Private x86 Debug and Release compilations pass with warnings treated as errors.
Each writer passes 6,912 comparisons per native or compiler instruction stream.
The native stream includes the complete 39-byte conversion helper at `006C5018`.
The comparisons retain public reads and writes, nonvolatile registers, four bytes of argument cleanup, and the caller's control word.
The fixtures cover float boundaries, infinities, NaNs, unaligned fields, and selected overlaps with the argument slot.
They cover 24-, 53-, and 64-bit precision at nearest rounding, plus all four rounding modes at 64-bit precision.
All selected executable instructions enter the comparisons. Each compiler body also contains one unentered padding instruction.

The updated dispatcher passes its 4,140-case comparison against both current compiler outputs.
Fourteen direct native references appear in four retained caller regions.
This reference scan does not prove complete control flow, indirect callers, or hidden return lanes.
The scalar casts require the checked compiler's x87 FISTP output.
C++ alone does not define NaN or out-of-range integer conversion behavior.
Full floating-point status, unmasked exceptions, physical private-stack aliases, faults, and asynchronous writes remain unqualified.
No original game code, replacement component, archive, or check executable ran.
Evidence: `.local/core/auxiliary-scalar-writers-v1/evidence.json` and its caller result and source amendment records.

## Indexed damage writers

Two complete native entries now have readable C++ in the existing extended unit.

| Entry | Native span | Native bytes |
| --- | --- | --- |
| `set_indexed_value_0054b6c0` | `0054B6C0..0054B7CB` | 268 |
| `set_indexed_value_0054b9f0` | `0054B9F0..0054BA44` | 85 |

The first writer captures the initial FLOAT before it reads the index.
It clears the packed field before the descriptor's special-byte read and preserves later mask, shift, and input reads.
Conversion treats the mask or wrapped mask-minus-one as a positive 64-bit integer before the extended product.
The second writer captures its final FLOAT before the packed store.
Both writers retain NaN branches, signed 64-bit truncation, field publication order, and eight bytes of argument cleanup.
The dispatcher uses volatile member pointers for both newly defined methods to retain the native stack packets.

The descriptor symbol remains borrowed. Its complete storage allocation still has no proven source owner.
Eleven native read views support the ordinary descriptor fixtures.
Additional supplied descriptor fixtures cover masks, shift counts, and special bytes without adding storage-owner credit.

Private x86 Debug and Release compilations pass with warnings treated as errors.
The first writer passes 1,276 cases per native or compiler stream. The second writer passes 3,312 cases per stream.
The native streams include the complete conversion helper at `006C5018`.
Every selected executable instruction enters the comparisons. Each compiler body also contains one unentered padding instruction.
The checks compare public reads and writes, nonvolatile registers, normal stack cleanup, and restoration of the caller's control word.
The updated dispatcher passes its 4,140-case comparison against both compiler outputs.

Compilation also repairs three existing SDK integration problems in this unit.
The custom compiler command now defines `WIN32=1` for the SDK's numeric macro tests.
The local pointer `small` becomes `low_step` to avoid the SDK macro.
Its FLOAT view uses `reinterpret_cast` for the existing integer-backed constant.
All other source remains identical to the saved baseline outside the new writers and their two dispatcher calls.

Invalid integer casts still require the checked x87 compiler output.
Complete floating-point status, unmasked exceptions, physical private-frame aliases, faults, asynchronous writes, and hidden return lanes remain unqualified.
No original game code, replacement component, archive, or check executable ran.
Evidence: `.local/core/auxiliary-indexed-writers-v1/evidence.json` and its current caller result.

## Damage ratio writer in C++

The complete 111-byte entry at `0054B5A0..0054B60E` now uses C++ in the existing extended unit.
The former assembly definition is removed from the dependency-frame unit.
Both private configurations contain exactly one provider with the original public symbol.
The dispatcher uses a volatile member pointer to retain the real stack argument.
Its declaration and existing assembly caller remain unchanged.

The writer captures the old FLOAT and compares the current argument before it publishes either field.
It retains the late input reads after the packed flag store.
The second comparison uses an extended subtraction from the captured old value.
Only two successful ordered comparisons cause the queue call, with the model identifier masked to seven bits.
The existing threshold owner retains its four native bytes and read-only storage.
No new helper, storage owner, source file, or CMake rule is necessary.

The two affected units pass four private x86 compilations with warnings treated as errors.
The ratio comparison passes 7,032 cases per native or compiler stream, including 1,260 queued-event cases.
The native stream includes the complete conversion helper at `006C5018`.
All selected executable instructions enter the comparison. Each compiler body also contains one unentered padding instruction.
Seven separate arithmetic assertions check the subtraction model.
The updated dispatcher passes its 4,140-case comparison against both current compiler outputs.
Four raw native direct references support the existing calling interface without proving complete control flow or indirect callers.

The final objects also preserve a concurrent activity-total relay update.
Their source hashes match the current shared source. The ratio comparison does not qualify that separate relay change.
Selected argument and flag overlaps cover early returns whose unused model slot does not become a public observation.
The queue remains a supplied effect in this comparison and receives no new dependency credit.
Invalid casts require the checked x87 output. Difference NaN payloads, full floating-point status, faults, and physical private frames remain unqualified.
No original game code, replacement component, archive, or check executable ran.
Evidence: `.local/core/auxiliary-ratio-writer-v1/evidence.json` and its current caller result.

## Auxiliary score and selection

Two missing native entries now have readable C++ in the existing extended unit.

| Entry | Native span | Native code bytes |
| --- | --- | --- |
| `score_slot_00520440` | `00520440..0052052D` | 238 |
| `select_slot_005203d0` | `005203D0..00520432` | 99 |

The score reads live byte limits, counts, FLOAT thresholds, and weights.
It captures the count before arithmetic and retains the native bank and index-four branches.
The original argument slot receives the count, denominator, and rounded score in sequence.
The score reloads that slot after the activity query, then returns the native extended ST0 value.
The activity query uses a volatile member pointer to retain its actual argument packet.

The selector calls the real score body for all 27 indices.
Its best value remains a FLOAT, even though each candidate returns in extended precision.
Disabled gates return minus one without a counter write.
An enabled scan with no positive winner still increments byte offset `0x152`.
An explicit fixture retains the byte wrap from `0xFF` to zero on that path.

Private x86 Debug and Release compilations pass with warnings treated as errors.
The native and compiler instruction streams agree across 904 standalone score cases and 39 composed selector cases per stream.
The comparisons retain public access order, argument-home writes, finite extended results, selector returns, counters, preserved registers, and normal stack cleanup.
Every selected executable instruction enters the comparisons. Three compiler padding instructions receive no executable coverage credit.
The arithmetic uses masked PC64 precision with round-to-nearest-even, as described in the [Intel architecture manual](https://cdrdv2-public.intel.com/874241/253665-090-sdm-vol-1.pdf).

The new limit and weight declarations remain borrowed views. Their enclosing storage allocations are not proven.
The activity scale at `006F0E78` also remains borrowed. The minus-one fallback reuses its existing owner.
No new table owner, helper, source file, or build rule is added.
The activity predicate remains a supplied effect in this comparison and receives no new recovery credit.
Standalone score NaN payloads, complete floating-point state, unmasked exceptions, physical private frames, and faults remain unqualified.
The composed selector's NaN cases qualify ordered selection and counter effects, without payload or private-home identity credit.
No original game code, replacement component, archive, or check executable ran.
Evidence: `.local/core/auxiliary-score-selection-v1/evidence.json`.

## Sample refresh and startup

Three missing native entries now have readable C++ in the existing extended unit.

| Entry | Native span | Native bytes |
| --- | --- | --- |
| `refresh_samples_00521000` | `00521000..005210E7` | 232 |
| `finish_if_idle_00520860` | `00520860..005208BF` | 96 |
| `start_00520260` | `00520260..005202EC` | 141 |

Refresh compares each original sample against its peak before it publishes the rounded current FLOAT.
It retains the separate scale calls, FLOAT adjustment stores, peak writes, history updates, and first-eleven-slot floor branches.
A register-return declaration binds the existing damage-scale getter without adding an executable wrapper.
That genuine getter loads one FLOAT directly into extended ST0.

Idle cleanup scans all 27 slots, even after one slot clears its result flag.
The activity query still runs for its effects, but its result does not gate cleanup.
Cleanup reads the flag and context again after that query, then retains the byte decrement.
Only AL receives result credit. The bounded caller audit finds no full-EAX observer and does not prove indirect callers.

Startup calls the actual refresh and cleanup bodies in the composed comparison.
It retains all 27 counter-clear bytes, captured context reads, late model reads, packet dispatch, and the final byte increment.
The packet call uses a volatile member pointer to preserve its three actual stack arguments.

Private x86 Debug and Release compilations pass with warnings treated as errors.
Each native or compiler stream passes 61 cases for each of the three entries.
Every selected executable instruction enters the comparisons. Four compiler padding instructions receive no executable coverage credit.
The comparison retains public reads and writes, callback packets, meaningful return lanes, preserved registers, and normal stack cleanup.
Fixtures include changing supplied values and context pointers around callbacks, counter wrap, disabled gates, infinities, and non-arithmetic NaN cases.

The two mutable refresh tables remain borrowed views and receive no storage-owner credit.
Sample, scale, activity-query, and packet providers remain supplied effects in this comparison.
The current objects also preserve a concurrent relay comment. Their code and data match the interpreted objects apart from COFF timestamps.
The arithmetic comparison assumes masked PC64 nearest rounding and a clear direction flag.
NaN arithmetic payloads, complete floating-point state, private frame identity, faults, asynchronous effects, and hidden return lanes remain unqualified.
No original game code, replacement component, archive, or check executable ran.
Evidence: `.local/core/auxiliary-refresh-start-v1/evidence.json`.

## Auxiliary total backend in readable C++

The complete total backend covers main `00521160..00521529`, with 970 native bytes.
The existing history relay at `00521150` retains its receiver-plus-`E7` pointer argument.
The other native relay at `00521140` contains ten bytes and remains unrecovered.
This change adds one recovered body and seven original storage owners.

Mode selection reads the mutable word at `00BDBD00`.
Both initial half loads still occur before the selected weights replace them.
The private weight retains its original Float32 value.
The pointer argument read follows weight selection.
Both baseline additions precede the first sample read.

Field four can adjust both outer weights, while the original baseline remains unchanged.
The first chain uses fields zero through ten.
The upper chain uses fields seventeen through twenty-six.
The lower chain uses fields eleven through sixteen.
Field ten remains captured while both outer chains run.
The final multiplication reads the live shared reference after the three chains combine.

All arithmetic uses the existing shared 80-bit core compiler path.
The numerical model uses 64 significand bits and nearest-even rounding.
The reference rules come from the [Intel manual](https://www.intel.com/content/dam/support/us/en/documents/processors/pentium4/sb/25366521.pdf).
Full floating-point state and unmasked faults remain unqualified.

An integration check found that the compiler omitted the caller's apparently unused pointer argument.
A volatile typed function pointer now retains the real stdcall argument packet.
The callee returns one extended value and removes four argument bytes.
The caller removes its separate private pointer slot.
The complete backend map stays unchanged after this caller repair.

Seven four-byte storage owners retain their native initial bytes and access permissions.
The mode owner is writable and starts at zero.
The six constant owners are readonly.
Their original addresses are `006EA470`, `006EA4E0`, `006EF640`, `006EFB28`, `006F47AC`, and `006F4A28`.
Compiler tables and padding receive no original storage credit.
Final component addresses and layout remain unfinished.

The main comparison covers 4,655 standalone fixtures and 146 genuine relay compositions.
Each of three instruction streams and the separate calculation has 4,790 returns, ten entered prefixes, and one private exclusion.
Every selected native instruction and every selected compiled executable instruction enters a completed comparison.
Eight compiled padding bytes follow returns and receive no execution credit.
Twenty-two separate expected-value checks cover rounding, extended range, signed zeros, and selected invalid and zero-divide flags.

The maximum observed stack depths are twelve native bytes and 624 compiled bytes.
The conservative private observer spans 2,048 bytes.
Code, control, and physical private aliases remain outside the qualified domain.
Multiple-NaN payload selection lacks an independent hardware oracle.
Asynchronous writes, complete exception contexts, and hidden register observers remain unqualified.

Six private Clang compilations succeeded.
Four selected objects and two earlier caller objects remain preserved.
One earlier live-file compile failed during header processing and produced no object.
Concurrent writes prevent qualification of that failed attempt's exact compiler-read source.
Its full compiler log, command, and available source observations remain preserved.
The successful compiles use exact frozen project inputs and generate no PDB files.

The current compiler rule defines `WIN32=1` for the core extended unit.
The additional TAPI header requires that definition.
All 103 source-property blocks retain their recorded contents.
No original, recovered, or test target ran.
No project, library, or linked component build occurred.

## Auxiliary update and pending total in C++

The complete update at `00520170..00520253` and pending total at `005208C0..00520908` now have C++ definitions.
These two new bodies cover 301 native bytes in the existing extended unit.
The existing 89-byte damage accumulator at `0054B4F0..0054B548` also moves into that unit as C++.
The previous unit no longer defines the accumulator.

The total retains all 27 ordered comparisons, repeated sample reads, and extended additions.
The update retains its prior value across refresh and publishes the rounded total before its flag writes.
Its threshold at `006F4A20` is an exact widened Float32 value, rather than the decimal double literal `1e-6`.
That eight-byte readonly value remains a borrowed view and receives no storage-owner credit.
The virtual query captures the damage receiver before the update reloads its timing source.
The rate callback precedes the final numerator read, and the accumulator receives one real Float32 argument packet.

Four private Debug and Release compilations pass with warnings treated as errors.
For each entry, 74 cases pass in each native, Debug, and Release stream.
The comparisons cover public operation traces, final public memory, meaningful returns, preserved registers, and normal stack cleanup.
All 127 selected native instructions enter a comparison.
All 208 selected compiler executable instructions enter a comparison; four compiler padding instructions receive no execution credit.
Two separate expected-value checks cover the threshold boundary and an extended sum above 1500 whose stored float remains 1500.

The pending-total and accumulator bodies compose into the update comparison.
Refresh, activity, virtual query, rate, and mode providers remain supplied effects.
The arithmetic model assumes masked PC64 nearest-even rounding.
Complete floating-point state, multiple-NaN payload priority, faults, private frame identity, and hidden return lanes remain unqualified.
No source unit or build rule is added, and no original game code runs.
Evidence: `.local/core/auxiliary-update-total-v1/evidence.json`.
