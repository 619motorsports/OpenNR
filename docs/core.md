# Core game logic

The source recovers 867 function bodies from `NR2003.exe` in the modules that this document covers.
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
The remaining engines and error paths remain unexecuted through the genuine unresolved dispatcher at `0x006D7209`.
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
