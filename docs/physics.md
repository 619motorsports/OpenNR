# Physics recovery

The physics work uses static analysis of `NR2003.exe`.
The executable remains in `NR_stock/Papyrus/NASCAR Racing 2003 Season`.
Its SHA-256 is `ABE08CA80B2EB94E571A2E5228A5F16CF226C140A5FBCA0E9A893E6A2D43A6F2`.
The image base is `0x00400000`.
Addresses in this document are virtual addresses in that image.

## Shared loading-head address

`rts_loading_head.cpp` supplies RTS export body `10001AC0..10001AC5`, not a Main-image function.
The recovered name is `PersistentLoadingInfo::getHead`, ordinal 224.
It returns address `1002FD8C`, not the stored head value.

Both normal library builds contain exactly `B800000000C3`, with one DIR32 relocation at offset one.
Binding that relocation to the original address reproduces all six native bytes, `B88CFD0210C3`.
There is no memory read, private frame, helper, runtime-check call, or storage definition.
Each archive contains one body provider and leaves the unsized shared-state anchor undefined.

The callback count can become negative under the recorded native removal condition.
Therefore, an independent head allocation or invented fixed-size aggregate does not establish compatible shared storage.
The [component boundary](components.md#shared-loading-head-state) records the ownership gap.
Original export publication, metadata semantics, final mapping, and complete state lifetime remain unqualified.

The joint qualification remains in `.local/core/loading-head-shared-v1/qualification-01.json`.
Its SHA-256 is `64057d9803c1682df2fb6662e88a255280af035651c1b83dd7c375c4b2b23945`.
Both library builds pass. Independent inspection matches all 22 recorded inputs before and after the check.
The physics total becomes 700 bodies: 548 RTS bodies and 152 Main bodies.
No original component or recovered runtime runs.

## Private track failed-load callback check

The existing startup body publishes callback `00572FD0` through the real failed-load setter at `00573046`.
The complete callback spans `00572FD0..00573003`, with 52 bytes and eighteen retained instruction rows.

For reason zero, it tries the original `shared` directory through genuine dependency `00572760`.
Any nonzero directory result selects enum bits two. Other paths return enum bits zero.
After shared-directory failure, it samples the existing track-name global once and conditionally calls the same directory dependency.
That sample must remain after the failed provider call. The fallback result remains ignored.

The source proposal reuses the actual enum callback signature and existing track-name owner.
The shared-directory string remains an undefined address view, not a new literal or data owner.
The original callback supplies two additional directory-call sites absent from the earlier call catalog.
Original-byte checks also match the complete startup caller and a second publisher's two fragments, without a complete second-publisher claim.

One fixed private compile pair succeeds. Both complete objects contain 51 bytes rather than 52.
The compiler replaces the initial EAX load and TEST with `CMP DWORD [ESP+4],0`.

At the first directory call, EAX remains incoming instead of native zero.
The remaining instruction suffix matches outside its four address fields, which occur one byte earlier.
The unchanged native-body check rejects both objects. A complete semantic comparison against the real providers remains unproved.

The full-object receipt is `.local/physics/track-failed-load-00572fd0-compile-v1/inspection-01.json`.
Its SHA-256 is `8c9b6a645e773909aa14d2692d5c60c8bcdbc1e0b6e3e16b1c24a362aa1d281e`.
Independent inspection matches all 61 inputs, including 45 compile inputs and fourteen outputs.
The receipt retains complete physical objects, metadata, symbols, auxiliary records, strings, bindings, and mutation controls.
No variant, shared source, new owner, normal build, recovery credit, or runtime execution follows from this check.

### Private constructor and abort-list candidates

The loading constructor at RTS `100018C0..100018E1` contains 34 native bytes and thirteen instructions.
Both private C++ objects instead contain 36 bytes and sixteen instructions.
They retain head-read, publication, and link order, but change the frame, saved-register slots, call-stage registers, and one fault-stage register.
A conditional mapped-stack alias changes receiver memory and restored registers even on ordinary completion.
The constructor therefore remains private and unqualified.

Abort addition at `10002CC0..10002CDB` contains 28 native bytes. Both candidate bodies contain 34 bytes.
They preserve the signed guard but use LEA instead of INC, which loses the native increment flags.
For count -1, native sets ZF while the candidate leaves it clear.

Abort removal at `10002CE0..10002CFA` contains 27 native bytes. Both candidates contain 35 bytes.
They replace the native memory decrement with a load, register decrement, and store, and change EAX on the matching route.
Both abort candidates also add frames and new fault stages. Neither qualifies for adoption.

The constructor report remains in `.local/core/persistent-loading-constructor-compile-prep-v1/inspection-v1`.
Its SHA-256 is `a0aa5b3327afcf584f74c4bbffc16e0fdfa3defc2cc24a0bd60ad3e84393f3f7`.
The abort report remains in `.local/physics/rts-abort-operations-compile-prep-v1/inspection-v1`.
Its SHA-256 is `2f7798ead272058dd9355c102311a343a9ba091d2c288c3c31fe1a8c7c718b74`.

Independent inspection matches 23 constructor artifacts and 165 inputs, plus nine abort artifacts and fifty inputs.
All four isolated compiler commands and eight static LLVM reads returned zero. No compiler retry occurred.
No shared implementation, storage owner, export, or recovery count changes. No original component or recovered runtime runs.

## Mechanical drag

The routine at `0x0052F0A0` ends at `0x0052F1A4`.
The routine calculates mechanical drag for a car.
Its original name remains unproven.
The local `papy_ai.ini` names `aiCar::ComputeMechanicalDrag` in comments for two parameters.
The routine uses both parameters.

| Evidence | Address | Observation |
| --- | --- | --- |
| Suspension parameter name | `0x00749AC0` | `suspension_mechanical_drag_coeff` |
| Suspension parameter value | `0x0074AD80` | The instruction at `0x0052F0F7` multiplies this float. |
| Tire parameter name | `0x00749AF0` | `tire_failure_mechanical_drag_coeff` |
| Tire parameter value | `0x0074AD98` | The instruction at `0x0052F0CF` multiplies this float. |
| First lookup function | `0x00579EE0` | The function reads a float from `0x006F63C8 + 4 * argument`. |
| Second lookup function | `0x00579EF0` | The function reads a float from `0x006F6418 + 4 * argument`. |
| Drag output | Car offset `0x1D4E` | The routine resets, accumulates, and limits this float. |
| Partial drag output | Car offset `0x1D52` | The routine copies drag before it adds the lookup contribution. |

The routine inspects four tire states and four suspension states.
It uses tire state `4` and nonzero suspension states.
The routine then adds a contribution from the two lookup functions.
It limits the final drag with a value from car offset `0x1972`.
The complete object layout and the lookup domain remain unknown.
`src/physics/mechanical_drag.cpp` contains the complete routine and both lookup tables.
The source uses x87 instructions to preserve intermediate precision.
The source requires the MSVC compiler and a 32-bit target.
The source uses the original byte offsets in the car object.
Its function name describes the recovered behavior.
The source receives the car pointer in `ECX`, as the original routine does.

The two coefficient variables retain their initial binary value, `0.12408f`.
The configuration loader can change these variables.
The configuration loader and its unit conversions remain unrecovered.
The local INI values do not prove the values after that loader completes.

The two lookup tables each contain 20 floats.
The source preserves these floats from `0x006F63C8` and `0x006F6418`.
The caller must supply a valid table index, as the original routine requires.
The routine also requires valid object pointers and the original object size.
The constant at `0x006F5210` is `7.56199952e-5f`.
The multiplier at `0x006E981C` is `0.7f`.

The caller at `0x0052EEA0` has recovered source and its model-total dependency.
The caller at `0x0052FAD0` now has recovered source and both direct gameplay dependencies.
They call this routine at `0x0052EEB1` and `0x0052FC77`.
The original object at offset `0x5AE` supplies a float at offset `0x44` and an index at offset `0x4C`.
Without that object, the routine uses float zero and index one.

## Configuration references

The AI configuration uses records with a size of `0x18` bytes.
The first record starts at `0x0074AA70`.
Its section pointer is at offset `4`, key pointer at offset `8`, and float value at offset `16`.
The console query routine at `0x005AEF50` advances the key pointer by `0x18` bytes.
The query routine stops at `0x0074B7F8`.
This query routine does not prove the INI loader behavior.
The initializer at `0x00529B90` also reads this record table.

| Configuration key | String address | Float address | Consumer instruction |
| --- | --- | --- | --- |
| `yaw_accel_k1` | `0x007496CC` | `0x0074AA80` | `0x0051F72D` |
| `yaw_accel_k2` | `0x007496E4` | `0x0074AA98` | `0x0051F738` |
| `alt_accel_k1` | `0x00749780` | Pending | Pending |
| `inertial_factor` | `0x007497E0` | Pending | Pending |
| `track_tire_wear` | `0x0074B88C` | Pending | Pointer read at `0x0050FBD7` |
| `track_asphalt_grip` | `0x0074F650` | Pending | Pending |

The string addresses identify parameters, not recovered physics formulas.
The two yaw instructions provide a direct connection to physics arithmetic.

## Checks and next recovery step

Ghidra output at `.local/main/exports/NR2003.exe/functions/0052f0a0.c` supports the branch and field map.
The instruction listing identifies the tire state as integer `4`.
Ghidra describes those integer bits as a float, so the source uses the integer comparison.
The assert checks cover both surface branches, both damage branches, and the drag limit.
The checks also distinguish integer state `4` from float value `4.0f`.
The original executable did not run.

Recover the configuration loader and the remaining model damage writes.
Then connect their state and configuration to the recovered routine.

## Suspension condition

`src/physics/suspension_condition.cpp` recovers `0x0052F020` through `0x0052F094`.
The routine combines four suspension conditions from offsets `0x1D72`, `0x1D76`, `0x1D7A`, and `0x1D7E`.
It stores four products at offsets `0x1D1A`, `0x1D1E`, `0x1D26`, and `0x1D22`.
It then stores two adjustments at offsets `0x18E6` and `0x18EA`.
The original names of these fields remain unknown.

| Evidence | Address | Observation |
| --- | --- | --- |
| Pitch coefficient | `0x0074AD20` | `suspension_problem_pitch_adj_coeff`, initial value `0.15f` |
| Roll coefficient | `0x0074AD38` | `suspension_problem_roll_adj_coeff`, initial value `0.15f` |
| First retained product | `0x0052F02C` | `fst` stores a float and retains the product in the x87 stack. |
| Second retained product | `0x0052F062` | `fst` stores a float and retains the product in the x87 stack. |
| Pitch adjustment | `0x0052F068` | The routine uses the second retained product. |
| Roll adjustment | `0x0052F07E` | The routine uses the first retained product. |

The source preserves these retained products until each adjustment completes.
The assert checks cover all six outputs and the zero-adjustment case.
One check also requires an adjustment from a retained product that rounds to `1.0f` at its float store.

## Tire condition and wear

`src/physics/tire_condition.cpp` contains four recovered gameplay routines.
The source preserves their x87 instructions and the power function call.

| Routine | Binary range | Behavior |
| --- | --- | --- |
| `get_tire_wear_loss` | `0x005100A0` through `0x005100A6` | Reads `0x0074B9E0`, initial value `0.2f`. |
| `get_tire_wear_exp` | `0x005100B0` through `0x005100B6` | Reads `0x0074B9E4`, initial value `1.0f`. |
| `tire_wear_grip` | `0x0054EF10` through `0x0054EF41` | Calculates grip from wear, the exponent, and the loss coefficient. |
| `compute_tire_condition` | `0x0052EF90` through `0x0052F016` | Averages four wear values and stores grip and three condition products. |

The initializer at `0x0050FBD0` connects `0x0074B9E0` to `track_tire_wear_loss`.
It connects `0x0074B9E4` to `track_tire_wear_exp`.
The tire routine averages offsets `0x1CBA`, `0x1CB6`, `0x1CB2`, and `0x1CAE` in that order.
It limits negative wear to zero before the power call.
The original comparison passes an unordered value to the power call.
The source preserves this comparison.

The grip routine passes the base in `ST(1)` and the exponent in `ST(0)`.
The original runtime entry at `0x006C5C40` consumes these two x87 values.
It calls the static power implementation at `0x006C5C62`.
The source now calls the recovered original intrinsic and its actual private dependencies.
It no longer uses the installed `_CIpow` implementation.
The original control, special-value, and error paths remain explicit in the core source.
See [Original power intrinsic](core.md#original-power-intrinsic-and-special-cases).

The assert checks cover exponent two, negative wear, condition products, and the x87 stack position.
The exponent-two check requires the power calculation.
These checks do not prove equivalence with the original static runtime.

## Damage update caller

The caller at `0x0052EEA0` invokes all three condition and drag routines.
`src/physics/damage_update.cpp` contains its complete body through `0x0052EF80`.
The source preserves the call order, x87 operands, float stores, and final dependency call.
It receives the car pointer in `ECX` and preserves `ESI`.
The original names of its output fields remain unknown.

| Evidence | Address or offset | Observation |
| --- | --- | --- |
| Disable condition | Car offset `0x1D9A` | A nonzero byte selects zero for output `0x1D36`. |
| First output | Car offset `0x1D36` | The routine stores a product or zero. |
| Second output | Car offset `0x1D4A` | The routine combines tire, suspension, and damage fields. |
| Third output | Car offset `0x1D3E` | The routine applies two deceleration coefficients. |
| Tire coefficient | `0x0074ADE0` | `tire_cond_decel_scaling`, initial value `0.3f` |
| Suspension coefficient | `0x0074ADF8` | `suspension_cond_decel_scaling`, initial value `0.5f` |
| External call | `0x0052EF77` | The routine passes the car and pointers to offsets `0x1D5A` and `0x1D5E`. |

It also calls `0x004101C0`, which calculates two outputs from model tables.
The source recovers this dependency as `model_damage_totals_004101c0` with the original `cdecl` argument convention.
The recovered model-total function closes this caller's source linkage through all gameplay dependencies.
That function depends on `0x00547EC0`, `0x00567610`, and `0x004F5970`.
The source also recovers the getter at `0x00547EC0` through `0x00547EC6`.
It reads the mutable float at `0x00BEF700` into `ST(0)`.
This address lies in the zero-filled tail of the original `.data` section.
The section spans `0x0071B000` through `0x00FAFFFF`, with file data only through `0x00760FFF`.
Thus, the source gives this float an initial value of zero.
The setter at `0x00547E90` changes this float from a table at `0x006F57A0`.
That setter and its dependency at `0x00567280` remain unrecovered.
The last function selects a record from the array at `0x00ACCA30` with a stride of `0x2214` bytes.
Its runtime initialization remains unrecovered.
Static comparison of the compiled caller confirms its instruction sequence and dependency relocations.
The focused check calls the complete source chain with explicit fixture data.
No runtime check uses a substitute dependency body.

## Model damage totals

`src/physics/model_damage_totals.cpp` contains the complete function at `0x004101C0` through `0x0041027F`.
The function reads eleven coefficients and two arrays of paired floats.
Coefficient `2.0f` selects the second value in each pair.
Other coefficients multiply the first value in each pair.
Each iteration stores both totals as floats.
After the loop, the function multiplies each total by the damage scale.
The function limits a scale less than `0.5f` to `0.5f`.
The original unordered comparison does not select this limit.

| Evidence | Address or offset | Observation |
| --- | --- | --- |
| Model record getter | `0x004F5970` through `0x004F598A` | Returns base `0x00ACCA30` plus the index times `0x2214`. |
| Damage record getter | `0x00567610` through `0x00567622` | Adds `0x1327` to the model record. |
| Coefficient cursor | `0x0041020F` | Adds `0x10` to the damage record. |
| Array descriptor | Car offset `0x58A` | Supplies array pointers at offsets `0x138` and `0x13C`. |
| Record index | Car offset `0x5B2` | Supplies the model record index. |
| Scale limit | `0x006EA44C` | Float `0.5f` |
| Secondary-value selector | `0x006EA4A0` | Float `2.0f` |

The original record array contains 48 records of `0x2214` bytes.
The initializer at `0x004F5990` advances a cursor from `0x00ACDBB2` toward `0x00B33F72` with that stride.
This cursor starts at offset `0x1182` in the first record.
The loop therefore visits 48 records.
The array spans `0x00ACCA30` through `0x00B32DEF` in the zero-filled `.data` tail.
The source preserves its initial zero bytes with an aligned array of the same size.
It supplies no inferred runtime values for these records.
The runtime initializer now has source in `src/physics/model_initialize.cpp`.
Later record writes remain unrecovered.

The focused check covers both coefficient branches, all eleven iterations, both scale branches, and the first and last record getters.
It then calls `update_damage` through all three condition routines and the model-total function.
It covers both values of the condition-disable byte.
The fixture restores the coefficient data and global damage scale after the check.

## Model record initializer

`src/physics/model_initialize.cpp` recovers the initializer at `0x004F5990` through `0x004F5A14`.
Its first loop writes four fields in each of the 48 main records.
Its second loop initializes 48 auxiliary records, each with a stride of `0x32C` bytes.
The source reuses the existing main record array and defines the auxiliary array at `0x00B32E20`.
Both arrays retain their original zero-filled initial storage.
The initializer preserves all fields that its instructions do not write.

| Source body | Binary range | Behavior |
| --- | --- | --- |
| `initialize_model_records_004f5990` | `0x004F5990` through `0x004F5A14` | Initializes both record arrays and stores the task rate and its reciprocal. |
| `initialize_model_aux_0059fa90` | `0x0059FA90` through `0x0059FAC7` | Writes seven observed fields in one auxiliary record. |
| `set_model_aux_value_005f5f80` | `0x005F5F80` through `0x005F5F8E` | Stores the 32-bit value `1` at object offset `0x1A0`. |

| Main record offset | Value |
| --- | --- |
| `0x59A` | Byte `0` |
| `0x1182` | Byte `0` |
| `0x5B2` | The record index from `0` through `47` |
| `0x138F` | 32-bit value `0` |

The auxiliary initializer stores float `1.0f` at offset `0x278`.
It clears the 32-bit fields at offsets `0xC8`, `0x268`, `0x31C`, `0x320`, and `0x324`.
It passes the address at offset `0xCC` to the recovered setter.
As a result, this setter writes `1` at auxiliary offset `0x26C`.
The main initializer then stores the index at offset `0x270` and `5000` at offset `0x328`.
The source does not infer the original names of these fields.

The initializer calls the existing networking function `nr2003::network::task_rate_005f7c50`.
This function recovers the same original `taskGetRate` body at `0x005F7C50`.
The physics source does not define another getter or another copy of its mutable globals.
The original bytes give both task configuration globals an initial value of zero.
Later task configuration remains a separate dependency.

The source preserves the x87 integer conversion and float stores for the task rate.
It stores the rate at `0x00B32E1C` before the division.
It divides float `1.0f` from `0x006E97D8` by that stored rate.
It stores the reciprocal at `0x00B32E18`.
The original initializer does not guard against a zero rate.

The focused check first fills both arrays with `0xA5`.
It calls the full initializer with the actual task-rate getter.
It checks every byte of every record against the observed writes.
It checks both task-rate branches and their reciprocal stores.
It restores both arrays, both rate globals, and both output floats after the check.
The combined Win32 build and focused check passed.

The initializer does not supply the damage coefficients that later game code writes.
No fixture value becomes an inferred gameplay default.
No original executable or DLL ran.

## Damage classification caller

`src/physics/damage_classification.cpp` recovers three complete bodies.
The source retains their x87 operations, integer comparisons, packed fields, and original calling conventions.
The caller reuses the recovered model damage getter and mechanical drag routine.
It does not use substitute dependency bodies.

| Source body | Binary range | Behavior |
| --- | --- | --- |
| `classify_damage_0052fad0` | `0x0052FAD0` through `0x0052FE39` | Calculates damage aggregates, updates grip and drag, and stores a damage level. |
| `damage_slip_grip_0051f8d0` | `0x0051F8D0` through `0x0051F9A2` | Stores the damage adjustment and returns grip with a minimum of `0.25f`. |
| `damage_flag_00548420` | `0x00548420` through `0x0054842D` | Returns bit 28 from the 32-bit field at damage offset `0x0C`. |

The caller stores level zero, one, or two at car offset `0x1B33`.
It reads the model damage record through the car index at offset `0x5B2`.
It copies six record floats before the dependency calls.
It combines four float fields at damage offsets `0x3C`, `0x40`, `0x44`, and `0x48`.
It also combines four two-bit fields from each of the first two record words.
The original multiplier at `0x006EA674` is `0.33f`. The source does not replace it with one third.
Bits 29 and 30 at record offset `0x0C` contribute to level one.
The final bit-28 getter can also select level one.

The grip dependency reads the car angle at offset `0x197E` and multiplies the original double at `0x006F49E8`.
The double value is `1.2732395447359333`.
It stores that product as a float before the four condition branches.
The branches compare the exact bits of float `1.0f` against fields at `0x1D1A`, `0x1D1E`, `0x1CFE`, and `0x1D02`.
Each branch stores its adjustment as a float at car offset `0x1D56`.
The source retains the base grip product on the x87 stack throughout those stores.
The final unordered comparison preserves a NaN instead of the minimum grip value.

| Coefficient | Binary float address | Original key | Initial value |
| --- | --- | --- | --- |
| `suspension_problem_slip_angle_adj` | `0x0074AD08` | `suspension_problem_slip_angle_adj` | `0.15f` |
| `tire_problem_slip_angle_adj` | `0x0074AD68` | `tire_problem_slip_angle_adj` | `0.15f` |

The coefficient names come from the original configuration records, eight bytes before each float address.
The source retains the mutable floats and their original initial values.
Their configuration writes remain unrecovered.

| Constant address | Retained float value |
| --- | --- |
| `0x006E981C` | `0.7f` |
| `0x006EA504` | `0.6f` |
| `0x006ED020` | `0.9f` |
| `0x006ED6C8` | `0.75f` |
| `0x006EA49C` | `0.0022686f` |
| `0x006EE4C4` | `0.15f` |
| `0x006EF640` | `0.3f` |
| `0x006F4130` | `0.0007562f` |
| `0x006EA50C` | `0.25f` |

Calls at `0x00409A2D` and `0x0040A555` reference the classification caller.
Calls at `0x0051EB79` and `0x0052FC6B` reference the grip dependency.
Calls at `0x0054809E` and `0x0052FE1D` reference the bit getter.
The selected instruction exports remain in `.local/physics/selected`.
`damage-status.log` records the read-only Ghidra export of all three bodies.

The focused source check covers all three classification levels and both packed-word aggregates.
It covers a float aggregate, a severe record field, all three flag bits, and an unordered record value.
It also covers the minimum grip and all four coefficient branches.
The fixture uses the actual recovered model getter and mechanical drag routine.
It restores the model record and both coefficients after the check.
No fixture data becomes an inferred gameplay default.
The MSVC Win32 build and focused classification check passed on October 13, 2026.
The check executable contains no original DLL imports.

## Model damage input and condition transfer

This batch adds five original physics bodies and increases the physics source count from 17 to 22.
The source files are `damage_condition_input.cpp` and `model_damage_input.cpp`.
The transfer function reuses the existing 48 main model records and complete damage update chain.
It does not supply an approximate damage model or replacement dependency.

| Source body | Binary range | Behavior |
| --- | --- | --- |
| `apply_damage_conditions_0052e270` | `0x0052E270` through `0x0052E4DB` | Transfers packed damage states and floats into the car, then calls `update_damage`. |
| `receive_model_damage_005675c0` | `0x005675C0` through `0x0056760A` | Selects the actual model record and transfers unequal damage data for an active record. |
| `damage_prefix_equal_00547f20` | `0x00547F20` through `0x00547F45` | Compares the first 16 bytes and returns equality in `AL`. |
| `snapshot_model_damage_00567630` | `0x00567630` through `0x0056765F` | Copies 104 damage bytes into the original snapshot array. |
| `restore_model_damage_00567660` | `0x00567660` through `0x005676E1` | Restores the damage bytes, records the task interrupt count, and sets the original context mask. |

The transfer receives the car in `ECX` and two words on the stack.
The first stack word is unused.
The second word addresses the damage record.
The source preserves this layout with an unused `EDX` parameter and removes both stack words before return.
It retains the original x87 instructions and unordered comparisons.

The packed tire states occupy four two-bit fields in the word at damage offset two.
The packed suspension states occupy bits six through 13 of the first damage word.
The source uses the four original mutable lookup tables.
Their values come from the executable bytes, not from a test fixture or inferred configuration.

| Table address | Values | Car outputs |
| --- | --- | --- |
| `0x0074BC1C` | Float values `1.0`, `0.95`, `0.87`, `0.7` | Offsets `0x1D62` through `0x1D6E` |
| `0x0074BC2C` | Integer values `0`, `2`, `4`, `4` | Offsets `0x1CEA` through `0x1CF6` |
| `0x0074BC3C` | Float values `1.0`, `0.98`, `0.93`, `0.85` | Offsets `0x1D72` through `0x1D7E` |
| `0x0074BC4C` | Integer values `0`, `2`, `2`, `4` | Offsets `0x1D0A` through `0x1D16` |

The transfer copies damage floats at offsets `0x58`, `0x5C`, `0x54`, `0x4C`, and `0x50` into five condition fields.
It preserves the zero, intermediate, and severe state branches around float `0.5f`.
An unordered value selects the severe branch in this function.
This result differs from the previously recovered classification caller and follows the original instruction flags.
The source also preserves the negative-zero bits in each copied float.

The transfer stores bit 28 of the word at damage offset `0x0C` into the condition-disable byte at car offset `0x1D9A`.
It preserves the bit-24 branch and subsequent state-bit cleanup at car offset `0x1D2A`.
It averages damage offsets `0x3C`, `0x40`, `0x44`, and `0x48` in that order.
Each addition stores a float before the next addition.
Then it multiplies the stored sum by `0.25f` and calls the complete recovered update function.

The input caller reads the low seven bits of the word at input offset four as the model index.
It requires a valid model index, as the original caller does.
It ignores inactive model records and equal 16-byte prefixes.
For a changed prefix, it transfers the incoming condition values into the actual model record.
It does not copy the incoming bytes into the stored damage block.
The source preserves this distinction.

The snapshot array starts at `0x00C53500` and contains 48 records of 104 bytes.
Each snapshot contains model offsets `0x1327` through `0x138E`.
The restore function copies these bytes before it reads the actual shared task interrupt count.
It stores that count at model offset `0x1323` and clears both context mask words at offsets `0x131B` and `0x131F`.
For a valid context at model offset `0x138F`, it sets the corresponding mask bit.
Context index 43 sets bit 11 of the second word.

The restore dependency adds one genuine network body at `0x005C2CF0`.
This function checks the original unsigned context address range and the remainder after division by `0x128D`.
It uses the existing relocated 44-record context storage.
No callback or test substitute supplies this dependency.

| Instruction address | Evidence |
| --- | --- |
| `0x0052E271` | Reads the damage pointer from the second stack word. |
| `0x0052E2D3` | Reads the tire state table with the packed two-bit index. |
| `0x0052E30C` | Reads the suspension state table with the packed two-bit index. |
| `0x0052E3A0` | Stores the condition-disable byte from damage bit 28. |
| `0x0052E3E1` | Clears state bit one after state bit two is present. |
| `0x0052E47A` | Stores each partial sum as a float. |
| `0x0052E4D4` | Calls the recovered damage update function. |
| `0x005675CA` | Masks the incoming model index to seven bits. |
| `0x005675E6` | Reads the active byte at model offset `0x59B`. |
| `0x00567600` | Passes the actual model record in `ECX` to the transfer function. |
| `0x00547F31` | Compares 16 bytes through `REP CMPSB`. |
| `0x0056765B` | Copies 26 words into the snapshot record. |
| `0x00567687` | Copies 26 words from the snapshot record. |
| `0x00567689` | Calls the original task interrupt getter. |
| `0x005676A9` | Calls the genuine context validation function. |
| `0x005676DC` | Sets the context mask bit. |

The transfer instruction evidence is `.local/physics/condition-input/0052e270.asm`.
The other four bodies have complete decompiler output in `.local/main/exports/NR2003.exe/functions`.
Read-only LLVM disassembly confirms their argument order, copy sizes, register transfers, and return instructions.
The executable address ranges in the table identify the exact disassembly spans.

The focused checks use actual recovered model records with temporary synthetic field values.
They cover all packed table entries, state thresholds, negative zero, NaN, disable flags, and float-store order.
The input check covers inactive and equal-prefix branches, snapshot bytes, restore timing, and both mask words.
It also covers an invalid pointer within a context record.
The checks restore the model record, snapshot, and task interrupt count afterward.
The condition check calls the complete recovered update chain and uses no replacement function bodies.
The Win32 build, condition check, and integrated snapshot and input check passed.
No original executable or DLL ran.
The coefficient configuration loader and full race damage path remain incomplete.

## Model wear update

This batch adds eight original bodies and increases the physics source count from 22 to 30.
`model_wear.cpp` contains the complete model-wear update body.
`model_iteration.cpp` contains four direct dependencies.
`model_wear_state.cpp` contains three getters and their actual mutable state.
`model_data.cpp` separates the existing main record storage from its other consumers.
This separation adds no recovered body or inferred gameplay value.

| Source body | Binary range | Behavior |
| --- | --- | --- |
| `update_model_wear_0052f430` | `0x0052F430` through `0x0052F761` | Iterates enabled records, updates tire wear and history fields, then calls `update_damage`. |
| `next_model_record_004f5f40` | `0x004F5F40` through `0x004F5F69` | Advances the actual main record cursor by `0x2214` bytes. |
| `next_enabled_model_004f5f70` | `0x004F5F70` through `0x004F5F96` | Skips records with a zero byte at offset `0x59A`. |
| `ModelLapRecords::lap_count_005443c0` | `0x005443C0` through `0x005443D9` | Reads the first word of a `0x10`-byte entry, or returns `-1` for a negative index. |
| `ModelLapFlags::lap_flag_005438c0` | `0x005438C0` through `0x005438DD` | Selects a word through the original shifted index and returns bit 28. |
| `track_tire_wear_value_00510080` | `0x00510080` through `0x00510086` | Returns the mutable track wear value in `ST(0)`. |
| `model_interface_00538ab0` | `0x00538AB0` through `0x00538AB5` | Reads the pointer at `0x00BE0E28`. |
| `race_interface_00538ae0` | `0x00538AE0` through `0x00538AE5` | Reads the pointer at `0x00BE0E34`. |

The update has 818 instruction bytes in `.local/physics/model-update/0052f430.asm`.
The companion C output gives the field and branch map.
LLVM disassembly supplies the complete iterator, getter, and method evidence for the other address ranges.
The registration at `0x0050EDD6` supplies the update function address.
The original names of the interface types and history fields remain unproven.

The update uses the existing 48 main records, not a replacement collection.
The iterator preserves its cursor address in `EDX` across the direct dependency call.
The first iterator returns a Boolean in `AL` with address residue in the higher register bytes.
The second iterator returns zero or one in the full register.
The source preserves both register behaviors.
Their C++ callers consume the Boolean result.

The update requires a second active byte at record offset `0x59B`.
It stores the difference between the current time and the stored time at offset `0x1CAA`.
It then replaces the stored time.
The wear calculation preserves every original x87 operation and float store.
It uses the fields at offsets `0x1862`, `0x1872`, `0x1972`, `0x1992`, and `0x199E`.
It does not substitute a new tire model or a power function.

| Mutable coefficient | Original address | Initial float bits | Initial value |
| --- | --- | --- | --- |
| `base_tire_wear` | `0x0074AF78` | `0x3A0AEFB3` | `0.00053f` |
| `ai_tire_wear_left` | `0x0074B158` | `0x3F333333` | `0.7f` |
| `ai_tire_wear_right` | `0x0074B170` | `0x3F333333` | `0.7f` |
| `ai_arcade_tire_wear` | `0x0074B1D0` | `0x3ECCCCCD` | `0.4f` |
| `track_tire_wear` | `0x0074B9D8` | `0x3F800000` | `1.0f` |

The first four names come from the configuration record key pointers eight bytes before each value.
The track wear initializer at `0x0050FBD0` supplies the fifth connection.
The source preserves these values as mutable floats.
The pointer globals at `0x00BE0E28` and `0x00BE0E34` start at zero in the original data tail.
The source supplies no replacement virtual table or interface object.
Their original initialization remains a genuine dependency.

The update writes four wear floats at offsets `0x1CAE` through `0x1CBA`.
Only tire states zero and one accept the update.
Each accepted tire receives state one and a wear limit of `1.0f`.
The original x87 comparisons preserve their unordered branches.
After the lap-dependent history writes, the update calls the existing complete `update_damage` source chain.
It retains the unusual read at `0x1CBE + 4 * ESI` after the four-tire loop.

The two lap methods use the original `__thiscall` convention.
Their object pointers arrive in `ECX`, and they remove four or eight argument bytes from the stack.
The update calls these methods through four-byte member pointers.
Clang does not support naked member definitions.
These pointers contain the real recovered method entries, not callback substitutes.
The original dynamic calls at virtual table offsets `0x30` and `0x38` remain unchanged.

The lap-count object stores its entry pointer at offset `0x10`.
The lap-flag object stores its shift word at offset eight and entry pointer at offset `0x0C`.
The flag index uses `(model << (shift & 31)) + lap`, with original 32-bit wrap.
The methods require valid entry arrays, as the original code does.
No new bounds check changes their behavior.

The focused check covers all 48 cursor positions, the end cursor, skipped records, and nonzero enable values.
It restores every changed enable byte afterward.
It also covers the negative lap index, the `0x10`-byte stride, shift-count masking, and bit-28 extraction.
The check uses the actual record storage and real recovered methods.
It imports only `KERNEL32.dll` and runs only rebuilt source.
The strict Win32 source compile and the focused check pass.
Static comparison matches all 219 ordered update instructions after address, branch, and call relocation normalization.
The explicit x87 operands preserve the original multiply, add-pop, and divide-pop instruction bytes.

The complete update body has no runtime check.
Its genuine time, race-mode, configuration, and virtual-method dependencies remain unresolved.
The source retains declarations for `0x00509A20`, `0x005099B0`, and `0x00544BF0`.
No original executable, library, or update loop ran.
The full coefficient configuration loader remains incomplete.
The original power intrinsic now has recovered source, without a host CRT replacement.

## Coefficient loader evidence

The coefficient loader entry is `0x0050EE70`.
The instructions through `0x0050F004` contain 405 bytes and end with a jump to `0x004FFE10`.
Ghidra combines this jump target with the loader and reports a 660-byte function body.
The local decompiler output is `.local/main/exports/NR2003.exe/functions/0050ee70.c`.
LLVM disassembly supplies the separate instruction spans and jump evidence.
This section records evidence only and adds no recovered function body.

The loader registers 144 coefficient records.
Their original table starts at `0x0074AA70` and uses a stride of `0x18` bytes.
The final record starts at `0x0074B7D8`.
The loop uses the original section, key, description, and float pointers.
It does not read an inferred schema from a new configuration parser.

| Record offset | Original field |
| --- | --- |
| `0x00` | File identifier passed to `ProfileValue::Initialize`. |
| `0x04` | Section string pointer. |
| `0x08` | Key string pointer. |
| `0x0C` | Description string pointer. |
| `0x10` | Mutable float value. |
| `0x14` | Additional word, not read by this loader. |

The loader uses float profile wrappers with a stride of `0x2E` bytes.
The general wrappers start at `0x00B91618`.
The per-track wrappers start at `0x00B8FBF8`.
Each wrapper stores its destination pointer at offset `0x22` and its two value fields at offsets `0x26` and `0x2A`.
The per-track values start at `0x00B93050`, and their enable bytes start at `0x00B8FB20`.
These addresses lie in the original zero-filled data tail.

| Instruction | Evidence |
| --- | --- |
| `0x0050EEC2` | Starts the metadata cursor at the first section pointer, `0x0074AA74`. |
| `0x0050EEE2` | Calls native `ProfileValue::Initialize` at `0x005CFCC6`. |
| `0x0050EF01` | Stores the actual coefficient value address as the wrapper destination. |
| `0x0050EF07` | Calls original CRT comparison `0x006C6530` for section `ai_track`. |
| `0x0050EF35` | Writes sentinel bits `0xCCEB79A3` to a per-track override. |
| `0x0050EF69` | Compares the wrapper byte cursor against `0x19E0`, which is 144 times `0x2E`. |
| `0x0050EF87` | Loads `papy_ai.ini` through native `ProfileManager::Load`. |
| `0x0050EF8C` | Calls the additional coefficient loader at `0x00529B90`. |
| `0x0050EFAC` | Loads `track.ini` after the directory changes. |
| `0x0050EFCE` | Compares the per-track override bits with the exact sentinel. |
| `0x0050EFD5` | Writes a non-sentinel override to the original coefficient value. |
| `0x0050EFDD` | Uninitializes the per-track wrapper. |
| `0x0050EFE8` | Uninitializes the general wrapper. |
| `0x0050EFF4` | Confirms 144 coefficient records. |
| `0x0050F000` | Jumps to the genuine pit-lane initialization body at `0x004FFE10`. |

The loader creates section `ai_track_` plus the current category name from `0x0056C0F0(-1)`.
It registers per-track wrappers only for records whose section compares equal to `ai_track`.
It changes to the native home directory before it loads `papy_ai.ini` with file identifier `0x42`.
Then it calls `0x00529B90`, changes to `tracks`, changes to the requested track directory, and loads `track.ini` with identifier `0x45`.
It does not replace these native directory calls with platform filesystem operations.

The native dependencies are `ProfileValue::Initialize` at `0x005CFCC6` and `ProfileValue::Uninitialize` at `0x005CFCC0`.
Other native dependencies are `ProfileManager::Load` at `0x005CFD26`, `fileGetHomeDir` at `0x005CFD1A`, and `fileChDir` at `0x005CFD14`.
The additional loader at `0x00529B90` uses the same coefficient table and two profile wrappers for each of five sections.
Its metadata, wrapper lifecycle, and initial section pointers now have source in the category dependency module.
The tail target also uses genuine original CRT exit registration at `0x006C4F40`.
No modern `atexit` replacement supplies this dependency.

Source recovery must relocate all 144 metadata records and connect their values to the existing mutable physics coefficients.
It must preserve the native wrapper methods, sentinel-bit comparison, directory order, and complete tail target.
The source does not use a replacement parser.
No loader, profile wrapper, or original library ran for this evidence work.

## Canonical coefficient table and loader source

This batch adds eleven original bodies and increases the physics source count from 30 to 41.
The complete loader entry now has source in `coefficient_loader.cpp`.
`float_profile.cpp` supplies ten original float-profile bodies.
The new C++ constructor and snapshot helpers are source support, not additional recovered entry points.
The category loader and pit-lane tail target now have complete source bodies.
The loader source calls both entries in their original order.

`coefficient_table.cpp` contains all 144 original records in their original order.
The record size remains `0x18` bytes, and the value remains at offset `0x10`.
The source retains both file identifiers, every section and key string, all initial float bits, and every final word.
All description pointers are null, and all final words are zero in the original table.
The source defines 288 separate string objects from the 288 original non-null pointers.
Repeated text from different original pointers retains separate source storage.

| Section | Records |
| --- | --- |
| `physics` | 22 |
| `ai_track` | 32 |
| `car` | 2 |
| `mechanical` | 32 |
| `behavior` | 5 |
| `driver` | 25 |
| `strategy` | 8 |
| `ASC` | 14 |
| `magic` | 3 |
| `debug` | 1 |

Twelve existing coefficient names now refer to the actual table values.
The aliases in `coefficient_aliases.cpp` use C++ references instead of separate mutable floats.
The x87 consumers read the table fields directly, not the stored reference pointers.
The loader and the existing physics routines therefore use the same storage.
No shadow copy supplies a recovered coefficient.

| Original value address | Table row | Existing consumer alias |
| --- | --- | --- |
| `0x0074AD08` | 27 | `suspension_problem_slip_angle_adj` |
| `0x0074AD20` | 28 | `suspension_problem_pitch_adj_coeff` |
| `0x0074AD38` | 29 | `suspension_problem_roll_adj_coeff` |
| `0x0074AD68` | 31 | `tire_problem_slip_angle_adj` |
| `0x0074AD80` | 32 | `suspension_mechanical_drag_coeff` |
| `0x0074AD98` | 33 | `tire_failure_mechanical_drag_coeff` |
| `0x0074ADE0` | 36 | `tire_cond_decel_scaling` |
| `0x0074ADF8` | 37 | `suspension_cond_decel_scaling` |
| `0x0074AF78` | 53 | `base_tire_wear_0074af78` |
| `0x0074B158` | 73 | `ai_tire_wear_left_0074b158` |
| `0x0074B170` | 74 | `ai_tire_wear_right_0074b170` |
| `0x0074B1D0` | 78 | `ai_arcade_tire_wear_0074b1d0` |

The loader defines both original arrays of 144 float-profile wrappers.
Each wrapper has a `0x22`-byte native base and three fields at offsets `0x22`, `0x26`, and `0x2A`.
Its source constructor calls the recovered constructor at `0x004FFAC0`.
This constructor clears only the observed base fields and selects the genuine float-profile table.
It does not initialize additional fields that the original constructor preserves.

| Original body | Address | Source behavior |
| --- | --- | --- |
| Coefficient loader | `0x0050EE70` | Registers the complete table, loads both files, applies overrides, releases registrations, and calls the tail target. |
| Float-profile constructor | `0x004FFAC0` | Clears observed base fields and installs the original table. |
| Deleting destructor | `0x00422FF0` | Calls the native destructor and conditionally calls the native memory release. |
| Typed initialization | `0x00402980` | Calls native initialization, stores the destination, and snapshots both float values through x87. |
| Default reset | `0x004029C0` | Copies destination bits to the default field. |
| Text value input | `0x004029D0` | Calls the original scanner, restores the default after failed input, and conditionally stores parsed bits. |
| Default restore | `0x00402A10` | Copies default bits to the destination. |
| Default comparison | `0x00402A20` | Uses the original x87 comparison and parity rule. |
| Current value text | `0x00402A40` | Promotes the destination float through x87 and calls the original formatter. |
| Default value text | `0x00402A70` | Promotes the default float through x87 and calls the original formatter. |
| Parsed value text | `0x00402AA0` | Promotes the parsed float through x87 and calls the original formatter. |

The float-profile table at `0x006ED6E8` has thirteen entries.
`float_profile_table.cpp` preserves their exact order and supplies true member addresses.
It reuses the existing base initialization, cleanup, and found-flag methods.
It does not use a replacement virtual table or runtime callback.
The original `%f` string is at `0x0071E864`.
All three text methods require a capacity of at least 20, as the original methods do.

The loader uses native `ProfileValue::Initialize` and `ProfileManager::Load`.
It does not use a new INI parser or platform directory rules.
Its wrapper snapshots preserve the original x87 load, retained store, and final store.
Its override transfer compares integer bits with `0xCCEB79A3`, not floating-point equality.
The source retains the unchecked 64-byte category-section buffer and ignores native load and directory return values.
It adds no new error branch or inferred coefficient value.

The local function outputs and LLVM address spans supply evidence for all eleven bodies.
The table evidence comes from the 3,456 original bytes at `0x0074AA70` and their referenced string bytes.
The isolated table check covers every file identifier, string byte, initial float bit, and final word through a fixed hash.
It also checks all twelve alias addresses and a write through the actual canonical table.
It checks that all 288 relocated section and key pointers remain distinct.
The check executable imports only `KERNEL32.dll`.
The existing integrated physics checks pass with the new shared table and consumer operands.

The loader and float-profile source pass the strict Win32 compile.
No native profile method, scanner, formatter, category loader, or pit-lane target ran.
The category loader at `0x00529B90` and pit-lane target at `0x004FFE10` now use the actual metadata and native profile methods.
The original scanner and formatter dependencies remain explicit.
The shutdown of the general and per-track wrapper arrays remains outside this batch.
The original power intrinsic now has recovered source, without a host CRT replacement.
The full configuration chain still has no runtime equivalence check.

## Category and pit-lane profile dependencies

This batch adds three original bodies and increases the physics source count from 41 to 44.
`category_coefficients.cpp` contains the complete category loader at `0x00529B90` through `0x00529C6F`.
`pit_lane_profiles.cpp` contains initialization at `0x004FFE10` through `0x004FFF0E` and shutdown at `0x004FFF10` through `0x004FFF2B`.
`profile_dependency_data.cpp` contains their exact metadata and shared storage.
The source closes both direct gameplay dependencies of the coefficient loader.
It does not replace the native profile methods or original CRT exit registration.

| Original address | Storage | Initial data |
| --- | --- | --- |
| `0x0071E840` | Five category section pointers | `SAFETY`, `CUP`, `GNS`, `CTS`, `PTA` |
| `0x0074BC14` | Two mutable coefficient indices | `23`, `24` |
| `0x00BD79E0` | Five pairs of category floats | Zero-filled storage |
| `0x00748D80` | Fifteen pit-lane parameter records, stride `0x18` | Original metadata and float values |
| `0x00B6F480` | Two pit-lane records, stride `0x40` | Zero-filled storage |
| `0x00B6F508` | Two section buffers, stride `0x20` | Zero-filled storage |
| `0x00B6F560` | Thirty float-profile wrappers, stride `0x2E` | Raw zero-filled storage before construction |
| `0x00B6F468` | Construction flag byte | Zero |
| `0x00B6FAC8` | Registration flag byte | Zero |

The category section strings reside at `0x0071E828`, `0x0071E830`, `0x0071E834`, `0x0071E838`, and `0x0071E83C`.
Coefficient index 23 selects `nominal_max_accel`, and index 24 selects `braking_efficiency_coeff`.
The loader reads these indices from the mutable source array.
It copies each selected default through x87 into the next category output float.
It registers two stack wrappers for each category with file identifier `0x48`.
Then it calls the native loader for `papy_ai.ini`.

For each category, cleanup uninitializes wrapper zero before wrapper one.
Native destruction then runs for wrapper one before wrapper zero.
The next category receives a new pair of stack wrappers.
The source preserves these construction and cleanup orders.
It does not copy the category values back into the general coefficient table.

Each pit-lane record contains an index word at offset zero and fifteen floats at offsets four through `0x3C`.
The initializer writes the floats and preserves the index word.
It does not infer initial lane index values of zero and one.
Both original index words start at zero.
The later index writer at `0x004FFF30` now has source in the pit-lane query module.

| Pit-lane key | Original value address | Initial value |
| --- | --- | --- |
| `begin_stall_entry_offset` | `0x00748D90` | `18.0f` |
| `begin_stall_approach_offset` | `0x00748DA8` | `30.0f` |
| `begin_pacestall_entry_offset` | `0x00748DC0` | `18.0f` |
| `begin_pacestall_approach_offset` | `0x00748DD8` | `30.0f` |
| `stall_exit_goal_dlong_offset` | `0x00748DF0` | `12.0f` |
| `stall_exit_goal_dlat_offset` | `0x00748E08` | `-3.5f` |
| `pacestall_exit_goal_dlong_offset` | `0x00748E20` | `12.0f` |
| `pacestall_exit_goal_dlat_offset` | `0x00748E38` | `-3.5f` |
| `pit_lane_start_dlong` | `0x00748E50` | `0.0f` |
| `pit_lane_end_dlong` | `0x00748E68` | `0.0f` |
| `pit_at_end_of_track` | `0x00748E80` | `1.0f` |
| `merge_from_pit_line_dlong` | `0x00748E98` | `0.0f` |
| `merge_to_pit_line_dlong` | `0x00748EB0` | `0.0f` |
| `merge_to_pit_line_length` | `0x00748EC8` | `100.0f` |
| `slow_pit_line_dlat_offset` | `0x00748EE0` | `3.5f` |

All fifteen metadata records retain file identifier `0x45`, section `ai_track`, null descriptions, and zero final words.
The source preserves their thirty distinct section and key string objects.
The pit-lane initializer uses the original `pit_lane_%d` string at `0x00748EE8` to create two section names.
It copies each default as integer bits before the native initialization and x87 wrapper snapshots.
It preserves the one-time registration flag.
Every call still loads `track.ini`, even after registration is complete.

Before the first construction, the wrapper array is raw zero-filled storage.
The construction guard retains other flag bits and sets bit zero before it constructs the thirty wrappers.
Placement construction calls the existing recovered float-profile constructor.
Then the initializer calls the actual `register_exit_006c4f40` entry with the recovered shutdown function.
It does not call modern `atexit`.
The shutdown function calls the native base destructor for all thirty wrappers in reverse order without additional resets.

The category evidence is `.local/main/exports/NR2003.exe/functions/00529b90.c` and its complete LLVM address span.
The pit-lane decompiler evidence is in the tail of `.local/main/exports/NR2003.exe/functions/0050ee70.c`.
LLVM disassembly establishes the separate 255-byte initializer and 28-byte shutdown bodies.
The metadata comes from the original bytes at `0x00748D80` through `0x00748EE7` and their referenced strings.
The original data section proves the zero-filled storage states.

The isolated dependency-data check covers all five category labels, both indices, every pit-lane metadata field, and the zero-filled arrays and flags.
Its metadata hash is `0x08CE8C2A`.
The check executable imports only `KERNEL32.dll` and runs only rebuilt source.
All three new source bodies pass the strict Win32 compile.
The category loader, pit-lane initializer, shutdown callback, and native profile methods did not run.
No fixture callback or substitute loader supplies a runtime check.

The original CRT exit-registration body has recovered core source.
Its genuine heap and lock dependencies still require their original behavior.
The native profile, scanner, formatter, and complete configuration runtime remain unverified.

## Pit-lane query and active-model selection

This batch adds seven original bodies and increases the physics source count from 44 to 51.
`pit_lane_query.cpp` contains four bodies on the actual lane-selection path.
`model_select.cpp` contains its active-model caller and both direct fallback checks.
The source reuses the existing two pit-lane records and the existing 48 main model records.
It does not define another lane array or a substitute model iterator.

| Source entry | Binary range | Original behavior |
| --- | --- | --- |
| `initialize_pit_lane_indices_004fff30` | `0x004FFF30` through `0x004FFF44` | Writes index zero and index one into the actual lane records. |
| `pit_lane_record_004fff50` | `0x004FFF50` through `0x004FFF6C` | Selects the lane segment and returns the shared record with stride `0x40`. |
| `PitLaneSegment::count_00535c30` | `0x00535C30` through `0x00535C33` | Reads the signed word at segment offset four. |
| `PitLaneMap::select_00536180` | `0x00536180` through `0x005361DA` | Preserves the sentinel branch and the signed count-subtraction loop. |
| `select_active_model_00401850` | `0x00401850` through `0x004018A5` | Selects an enabled active model, checks the original fallback, and calls the index writer. |
| `default_model_ready_00500800` | `0x00500800` through `0x0050081A` | Returns one only if both original readiness fields are nonzero. |
| `check_default_model_00502460` | `0x00502460` through `0x0050247A` | Requires readiness and the nonzero word at `0x00B8E59A`. |

Each entry has local decompiler output at `.local/main/exports/NR2003.exe/functions/{address}.c`.
Complete LLVM disassembly confirms the argument transfers, field widths, signed branches, return instructions, and tail calls.
The main caller at `0x004018A1` jumps directly to the index writer.
The query at `0x004FFF5F` calls the actual map selector through `ECX`.
The original initializer at `0x005360C0` visits two segments with a stride of `0x394`.
This initializer supplies evidence for the map extent, not replacement initialization behavior.

The map at `0x00BDBD98` contains a twelve-byte header and two `0x394`-byte segments.
The map extent is `0x734` bytes.
The header field at offset eight supplies the selected segment for sentinel input `0x7FFFFFFF`.
Each segment contains its original table pointer at offset zero and signed count at offset four.
The source preserves the other segment bytes without inferred field names.
The map starts as zero-filled storage in the original data tail.

For sentinel input, the selector returns the stored selection and preserves the remainder output.
For other inputs, it stores the input in the remainder and starts at segment zero.
While the current count is not greater than the remainder, it subtracts that count and advances by `0x394` bytes.
It returns the resulting segment index.
The source preserves both count reads and 32-bit subtraction wrap.
It does not add a segment limit, a clamp, or a fallback for uninitialized counts.

The caller must supply initialized segment counts and a valid query domain, as the original code requires.
The later map population batch supplies the original initializer, table, access methods, and count-population bodies.
The next batch supplies its original refresh method and frame helper.
The selector and count getter retain `ECX` object arguments.
The selector removes eight argument bytes from the stack.
Its C++ source keeps the remainder as an explicit pointer instead of reliance on Ghidra's hidden `EDX` value.

The index writer changes only the first word in each `0x40`-byte pit-lane record.
It preserves all thirty parameter floats.
The query uses the actual map state and computes its record address with the original six-bit shift.
No index check changes this address calculation.

The active-model caller uses the existing enabled-model iterator at `0x004F5F70`.
It selects the first enabled record with a nonzero active byte at offset `0x59B`.
If no such record exists, it preserves the previous selected pointer at `0x00760B38`.
If that pointer is zero, it calls the original default-model check but ignores its result.
This call does not assign a default model pointer.
The selected pointer starts at zero in the original file bytes.

The readiness fields at `0x00B8F15C` and `0x00B70DB0` have widths of one byte and four bytes.
The final enabled field at `0x00B8E59A` has a width of four bytes in this check.
The instruction at `0x00502469` reads the complete word, not only its first byte.
All three fields start at zero in the original data tail.
Their other writers and the complete default-model object layout remain unknown.
The source does not infer their larger object structures or new initialization values.

The isolated check covers index-only writes, both lane records, the sentinel branch, exact count boundaries, negative input, and a zero leading count.
It calls the real query through the actual map state.
It also calls the complete active-model path through the real iterator and both fallback bodies.
It covers disabled records, enabled inactive records, an active record, and preservation of the previous pointer.
The high-bit enabled-word assertion distinguishes the original word read from an incorrect byte read.
The fixture restores every changed field and model flag afterward.

The strict Win32 build and isolated check pass.
The check executable imports only `KERNEL32.dll` and runs only rebuilt source.
No profile method, virtual table callback, or original executable ran.
The later coordinate batch checks safe branches of the actual virtual count-population path.
The complete physics runtime remains unverified.

## Pit-lane map initialization and population

This batch adds twelve complete bodies.
The physics area contained 63 recovered bodies after this batch.
The source files are `pit_lane_population.cpp` and `pit_lane_table.cpp`.
The existing query header declares their original object methods.

| Body | Original address range | Behavior |
| --- | --- | --- |
| `clear_entries_00535c40` | `0x00535C40` through `0x00535C7B` | Clears count and the first two entry floats through real virtual methods. |
| `populate_count_00535c80` | `0x00535C80` through `0x00535CC9` | Counts the valid leading entries and calls the original refresh slot. |
| `capacity_00535d00` | `0x00535D00` through `0x00535D05` | Returns fifty. |
| `reset_00535d10` | `0x00535D10` through `0x00535D78` | Calls entry clearing and writes the original reset fields. |
| `entry_00535d80` | `0x00535D80` through `0x00535D9C` | Returns a twelve-byte entry or the sentinel entry. |
| `distance_00535da0` | `0x00535DA0` through `0x00535DAD` | Reads the indexed float at segment offset `0x29C`. |
| `special_entry_00536010` | `0x00536010` through `0x00536016` | Returns the segment address plus `0x364`. |
| `reset_005360c0` | `0x005360C0` through `0x005360F4` | Resets both segments through table slot four, then clears selection. |
| `populate_00536100` | `0x00536100` through `0x0053615F` | Populates both counts and sums the nonempty leading segments. |
| `segment_00536260` | `0x00536260` through `0x00536276` | Returns the indexed segment with stride `0x394`. |
| `initialize_pit_lane_tables_00536d10` | `0x00536D10` through `0x00536D14` | Transfers control to the original table installer. |
| `install_pit_lane_tables_00536d20` | `0x00536D20` through `0x00536D38` | Installs the original table into both shared segments. |

The evidence folder is `.local/physics/map-population`.
Each body has selected Ghidra disassembly and decompiler output there.
The disassembly supplies the original calls, offsets, signed branches, and return cleanup.
The table references also identify the exact five virtual entries.

| Table slot at `0x006F5388` | Original method |
| --- | --- |
| Zero | `0x00535D80` |
| One | `0x00535DA0` |
| Two | `0x00535DB0` |
| Three | `0x00535D00` |
| Four | `0x00535D10` |

The installer writes this table into `0x00BDBDA4` and `0x00BDC138`.
The source preserves this explicit installation step.
It does not install the table in the zero-filled map declaration.
All object methods retain their `ECX` arguments and original stack cleanup through `__thiscall`.

Each segment contains fifty twelve-byte entries at offset `0x44`.
The separate fifty-float array starts at `0x29C`.
Four special twelve-byte entries start at `0x364`.
The entry getter maps sentinel index `0x7FFFFFFF` to the first special entry.
Ordinary entry and segment getters preserve unchecked 32-bit address arithmetic.

The entry clear method writes bit pattern `0xC3FA0000`, which represents negative five hundred.
It preserves each entry's third float and all unrelated bytes.
The segment reset writes the same pattern to the exact original ordinary and unaligned fields.
It writes `0xBF800000`, which represents negative one, only at offset `0x2B`.
It does not replace these writes with a whole-record reset.

The count scan accepts only leading entries whose first float is strictly greater than negative five hundred.
The source retains the original x87 comparison against the double constant at `0x006ED748`.
Equal values, smaller values, and NaN values stop the scan.
The scan always calls virtual slot two afterward.
It calls this slot even when capacity or the resulting count is zero.

Map population calls the real count scan for both segments.
It then clears header fields zero and four.
It counts and sums only the nonempty leading segments, with repeated signed count reads and 32-bit addition wrap.
It stops at the first empty segment and preserves the selected field.
The actual track loader at `0x00537D90` and its fallback at `0x00537CF0` call this population body.
Their parser and coordinate-writing bodies remain unrecovered.

The next batch supplies the refresh method at `0x00535DB0` and its three direct dependencies.
The later coordinate batch supplies the deeper calculation at `0x005150FA` and both direct helpers.
No stub, fake table, callback fixture, or replacement coordinate calculation supplies these dependencies.

Both implementation files pass strict Win32 Clang compilation.
The integrated MSVC Win32 build and both focused checks pass.
The query fixture adds direct checks for entry addresses, the sentinel branch, capacity, distance reads, and both segment addresses.
These checks do not call the refresh method or supply a replacement table.
The isolated query check imports only `KERNEL32.dll`.
The compiled comparison retains `FLD`, `FCOMP` with a double operand, and `FNSTSW`.
The later coordinate batch runs safe branches of the virtual reset and population chain.
No original executable or DLL ran.

## Pit-lane segment refresh

This batch adds four complete bodies.
The physics area now contains 67 recovered bodies.
The source files are `pit_lane_refresh.cpp`, `track_frame.cpp`, and `track_frame_data.cpp`.

| Body | Original address range | Behavior |
| --- | --- | --- |
| `refresh_pit_lane_segment_00535db0` | `0x00535DB0` through `0x0053600C` | Refreshes the per-entry float array and the unaligned interval fields. |
| `calculate_track_frame_005f5960` | `0x005F5960` through `0x005F59EB` | Calls the original coordinate calculation and updates the actual frame fields. |
| `track_refresh_enabled_0050f7e0` | `0x0050F7E0` through `0x0050F7E5` | Returns the original byte at `0x00BCF730` in `AL`. |
| `track_length_00516e1a` | `0x00516E1A` through `0x00516E20` | Returns the original float at `0x00BAD918` through the x87 stack. |

The refresh evidence remains in `.local/physics/map-population/00535db0.asm` and its corresponding decompiler file.
The direct dependency evidence is in `.local/physics/segment-refresh`.
The original data tail supplies zero-filled storage for the byte and float globals.
The source defines these exact globals without a replacement track object.
The other track fields and their writers remain unrecovered.

The refresh body preserves all 216 original instructions and its `0x168`-byte local stack allocation.
It uses the actual segment table for entry and distance reads.
It copies the original 22-word frame blocks with `REP MOVSD`.
It preserves the original uninitialized local bytes rather than supplying new frame initialization.

For each counted entry, the refresh body calls the real byte getter.
With a zero byte, it stores ten in the indexed float array at offset `0x29C`.
With a nonzero byte, it calls the real frame helper for available neighboring entries.
The original x87 subtraction, multiplication, square root, status masks, and parity branches select the stored value.
The source does not replace these operations with a standard distance or minimum function.
It preserves the original comparisons against one hundred and the ten-value fallback branch.

For a positive count, the final block writes the floats at unaligned offsets `0x0B` and `0x0F`.
It reads the real track length and preserves the original wrap calculations.
It then writes the interval flag at offset `0x0A` through the original x87 status test.
For a nonpositive count, this block preserves these fields.
The literal x87 instructions preserve intermediate precision, stores, NaN branches, and rounding behavior.
The three read-only constants retain original bit patterns `0x42C80000`, `0x00000000`, and `0x40400000`.

The naked free function retains the original hardware calling convention.
It takes the segment in `ECX`, has no stack arguments, and preserves the original register saves and plain return.
Its C++ declaration uses a one-argument `__fastcall` because Clang rejects naked member functions.
This declaration does not add an `EDX` argument or adapter body.
The original table slot points directly to this recovered body.
The existing slot caller still passes the segment through `ECX`.
The old unresolved member declaration has no remaining source callers.

The frame helper keeps all 56 original instructions and its four stack arguments.
It calls the original fourteen-argument coordinate routine at `0x005150FA` through a genuine forward declaration.
This routine returns a packed coordinate identifier in `EAX`.
Its final input is the packed word from frame offset `0x54`, not a new interpreted floating-point value.
The frame helper retains the original x87 additions and both calls to the recovered legacy `ftol_006c5018` body.
No modern conversion or coordinate model replaces these operations.

The next batch supplies the coordinate routine at `0x005150FA` and its helpers at `0x005195D0` and `0x00513EAA`.
The source supplies none of these dependencies with a stub.
These source bodies resolve the actual virtual refresh chain at link time.
The later initialization batch supplies the original array initializer and full record-builder body.
Its deeper field and link builders remain unrecovered.

Static comparison matches every original and rebuilt instruction offset, length, mnemonic, and normalized operand in both main bodies.
The refresh body remains 605 bytes, and the frame helper remains 140 bytes.
Normalization applies only to call relocations, data relocations, and internal branch base addresses.
All x87 instruction bytes match the original bytes.
Equivalent register-only instruction encodings can differ.
The comparison record is `.local/physics/segment-refresh/static-comparison.txt`.

Strict Win32 Clang compilation and the integrated MSVC Win32 build pass.
Both integrated focused checks pass.
The isolated data check calls both real leaf getters and restores their original globals.
It covers zero and high-bit byte values, a positive float, and a negative float.
Its executable imports only `KERNEL32.dll`.
The later coordinate check runs safe virtual refresh branches but not the initialized track-coordinate path.
No original executable or DLL ran.

## Original track-coordinate calculation

This batch adds three complete bodies.
The physics area now contains 70 recovered bodies.

| Original address range | Source body | Behavior |
| --- | --- | --- |
| `0x005150FA` through `0x005155B7` | `calculate_track_coordinates_005150fa` | Reads actual track records, calculates coordinate outputs, and returns the packed cache identifier. |
| `0x005195D0` through `0x00519616` | `track_boundary_nonnegative_005195d0` | Applies the original linear or projected boundary test. |
| `0x00513EAA` through `0x00514121` | `adjust_track_surface_00513eaa` | Applies the original surface interpolation or indexed noise adjustment. |

The evidence folder is `.local/physics/track-coordinates`.
Complete selected disassembly and decompiler output supply the bodies and their direct call graph.
The original spans contain 1,214, 73, and 632 bytes respectively.
The source files are `track_coordinates.cpp`, `track_boundary.cpp`, and `track_surface.cpp`.
`track_coordinate_data.cpp` supplies their actual shared data.
The coordinate declaration in `track_frame.h` now has its real implementation.

The coordinate function retains all 404 original instructions and its fourteen stack arguments.
The first eleven arguments are output pointers.
The next two arguments are floats, and the final argument is the original packed cache word.
The source preserves all cache masks, signed record comparisons, backward and forward scans, and final packed return bits.
It does not replace the cache word with an interpreted floating-point argument.
The existing frame helper calls this source body directly.

The function reads the actual segment count at `0x00BAD920` and segment pointer at `0x00BCF734`.
The original track length remains the shared float at `0x00BAD918`.
The pointer and count start at zero in virtual-only data.
The source creates no track records or initialization fallback.
The original initializer must supply the valid records and track length before this coordinate path can run.

| Proven record region | Offset or stride | Evidence |
| --- | --- | --- |
| Track segment | Stride `0x1550` | The coordinate body advances and retreats by this amount. |
| Boundary records | Offset `0x578`, stride `0x24` | The coordinate body scans these records and passes their addresses in `ECX`. |
| Polynomial records | Offset `0x68`, stride `0x48` | The coordinate body selects and evaluates their original coefficients. |
| Surface data fields | Offsets `0x1538` through `0x154C` | The surface helper reads the original sample counts and pointers. |

These offsets do not define a replacement track model.
The source keeps the segment pointer opaque and uses the original assembly offsets.
The boundary extent is thirty-six bytes, as the original record stride requires.
The source does not assign unproven names to its other fields.

The coordinate body preserves its original distance-wrap loops and the complete straight and curved calculation branches.
It retains `FSINCOS`, polynomial evaluation, the reciprocal-square-root seed, and all four original refinement steps.
It retains each x87 store, status mask, parity branch, and NaN decision.
No standard trigonometric, square-root, clamp, or interpolation function replaces these operations.
The body still requires the original valid data domain.
It adds no null-table fallback, zero-length guard, or new record bound.

The boundary helper retains all 23 original instructions.
Its return value is the original zero or one in `EAX`.
The original caller consumes its low byte.
The helper takes the boundary pointer in `ECX` and removes sixteen float-argument bytes from the stack.
Its naked C++ free declaration uses `__fastcall` with one pointer and four floats.
Only the pointer occupies `ECX`, and all floats remain on the stack.
This declaration preserves the original hardware convention without an invented `EDX` argument or adapter.

The surface routine preserves its original eight-byte selector table at `0x0051412C`.
Its bytes are `0, 0, 0, 0, 1, 1, 1, 1`.
The two pointer entries at `0x00514124` target original case entries `0x00513EC7` and `0x005140CD`.
The source relocates those entries into private naked machine-entry blocks.
These blocks are parts of the one recovered surface body, not extra counted functions or substitute callbacks.
The dispatcher retains the unsigned range test, byte lookup, and indirect jump.

This split preserves the actual table without unsupported inline-assembly pointer directives.
It does not add a call frame or adapter between the dispatcher and either block.
The default branch uses the original plain return operation in the dispatcher.
Cases one through four use the complete original coefficient and sample interpolation block.
Cases five through eight use the complete original indexed noise block.
The surface caller supplies seven stack arguments, although this body reads only the first six.

The noise block keeps both float stores before the original `FISTP` integer conversions.
It masks each resulting index with fifteen and addresses the original sixteen-by-sixteen table.
`track_surface_noise_006f41d8` preserves all 256 original float bit patterns as read-only words.
Its bytewise FNV-1a hash is `0x2E52DBA2`.
The assembly reads these words as the original floats.

The mutable scale at `0x0074C36C` starts with bit pattern `0x3F800000`, which represents one.
The surface resolution at `0x00BBA5A0` starts at zero in virtual-only data.
These fields have single shared source owners.
The earlier 144-record coefficient table does not cover the scale address.
The larger scale object, surface-sample generation, and later scale writers remain unrecovered.
The source does not invent their metadata or a configuration loader.

The immutable scalar values retain original bits `0x3F800000`, `0x3F000000`, `0x00000000`, `0x3FC00000`, and `0x40A00000`.
They correspond to addresses `0x006E97D8`, `0x006EA44C`, `0x006EA454`, `0x006EA494`, and `0x006EA514` respectively.

Static comparison matches every instruction offset, length, mnemonic, and normalized operand in the coordinate and boundary bodies.
It also matches these properties in the original 518-byte and 85-byte surface case blocks.
All x87 opcode and operand bytes match after data relocation normalization.
The record is `.local/physics/track-coordinates/static-evidence.txt`.
The dispatcher's default return target and case-entry addresses relocate because its blocks are separate machine entries.
The selector bytes and the complete original case operations remain unchanged.

Strict Win32 Clang compilation and the shared MSVC Win32 build pass.
Both focused checks pass without original game DLL imports.
The isolated coordinate fixture imports only `KERNEL32.dll`.
It checks the complete noise-table hash and the actual default, case-five, and case-eight branches.
These branches do not require or synthesize track geometry.

The fixture also calls the real pit-lane table installer, reset, count-population, and refresh bodies.
It checks an empty map and one counted entry with geometry refresh disabled.
It checks the ten-value distance result and exact interval outputs ninety and one hundred three.
It uses the actual five-entry table and all original callback bodies, not a replacement table.
It restores the map, refresh flag, track length, and surface scale afterward.
The original track loader, initialized geometry path, curved interpolation branch, and complete frame calculation did not run.
No original executable or DLL ran.

## Original track-array initialization and lifecycle

This batch adds seven complete bodies.
The physics area now contains 77 recovered bodies.
The evidence folder is `.local/physics/track-initialization`.

| Original address range | Source body | Original span |
| --- | --- | --- |
| `0x00510B70` through `0x00510EFB` | `initialize_track_segments_00510b70` | 908 bytes |
| `0x00510F00` through `0x005113B9` | `initialize_track_segment_00510f00` | 1,210 bytes |
| `0x005108F0` through `0x00510A73` | `allocate_track_surface_samples_005108f0` | 388 bytes |
| `0x00510A80` through `0x00510AF7` | `free_track_surface_samples_00510a80` | 120 bytes |
| `0x00510B00` through `0x00510B66` | `free_track_segments_00510b00` | 103 bytes |
| `0x0056772E` through `0x0056775C` | `save_track_fpu_0056772e` | 47 bytes |
| `0x0056775D` through `0x00567766` | `restore_track_fpu_0056775d` | 10 bytes |

Each entry has complete selected disassembly and decompiler output in the evidence folder.
`track_initialization.h` declares the original bodies, shared fields, and genuine forward dependencies.
The implementation files retain every original instruction in these spans.
All seven functions retain their original C calling convention.

The actual caller at `0x0050F786` enters the track-array initializer.
The initializer reads the source record-pointer array at input offset `0x0C` and signed source count at offset `0x10`.
It passes the original count-times-`0x1550` allocation size and shared pointer address to the native allocator.
After successful allocation, it stores the count at `0x00BAD920` and clears the shared track length at `0x00BAD918`.
The shared segment pointer remains the same field at `0x00BCF734` that the coordinate routine reads.
The source does not allocate an alternate track collection or replace the input record format.

The initializer saves the complete x87 environment and applies rounding mode one with precision mode three.
It then calls the actual record builder for every original source record.
Each builder return updates the shared track length through the original float store.
The initializer preserves both boundary-point calculations, all extent comparisons, and the derived scalar and integer writes.
It also preserves the actual legacy integer-conversion call at `0x006C5018`.
After it calls the original link builder for every segment, it restores the saved x87 environment and returns one.

The allocation-failure branch returns zero before the environment save and record loop.
It adds no host allocation, cleanup callback, validation, or new fallback.
The original size arithmetic and signed count tests remain unchanged.
The source preserves the original `PUSH OFFSET` instruction for the shared output-pointer address.

The record builder reads the original packed source fields and writes the actual destination record with stride `0x1550`.
It keeps all 376 original instructions and its original local stack layout.
It preserves the straight and curved geometry calculations, x87 intermediate precision, and all float stores.
It writes the original empty surface-pointer and count fields at offsets `0x1540`, `0x1544`, `0x1548`, and `0x154C`.
It does not clear the entire allocated record or invent the remaining fields.
It then calls the real field builders in their original order and retains their original loops.

The record builder returns its accumulated endpoint through `ST0`.
Its naked C++ declaration uses the Win32 `double` return convention to expose that hardware register.
The assembly does not convert the result to a stored C++ double.
The original initializer consumes it through the original float store.
The source therefore preserves the extended intermediate value until that store.

The actual surface allocator is called at `0x0050F79A`.
It writes the shared surface resolution at `0x00BBA5A0` from the original float spacing constant at `0x006F45D8`.
It retains each original `FISTP` conversion for global and per-record sample counts.
For each segment, it allocates the original twenty-byte surface records and their eight-byte samples.
It retains the original minimum surface-count branch and optional thirty-two-byte adjustment allocation.
It clears the allocated storage with the original `REP STOSD` and `REP STOSB` instructions.
It then clears the actual surface counts until their later population step.

On allocation failure, this function calls the actual surface teardown and returns zero.
That teardown frees each nonnull surface allocation and clears its pointer and count fields.
The segment teardown walks the original eight-byte linked nodes at record offset `0x1C` before it frees the array.
It clears the shared array pointer afterward but does not change the segment count or track length.
The original caller at `0x0050F7C0` calls surface teardown before segment teardown at `0x0050F7C5`.

Allocation and free calls reuse the existing native bindings for `0x005CFCE4` and `0x005CFCCC`.
The later [allocator boundary repair](runtime.md#main-allocator-import-boundary-repair) supplies the exact six-byte allocator jump in both build configurations.
These bindings call the original imported `_memAlloc` and `_memFree` functions.
The source does not substitute host `malloc`, host `free`, a container, or synthesized storage.
The allocation and teardown paths remain unexecuted because they require the original native runtime.

`track_initialization_data.cpp` supplies the proven new scalar and integer fields.
Their addresses are `0x00BCF6F8`, `0x00BAD934`, `0x00BA7218`, `0x00BAD910`, and `0x00BCF6F0` for floats.
The integer addresses are `0x00B9CBB4`, `0x00B9CF58`, `0x00BB3F54`, and `0x00BA724C`.
All these fields start at zero in virtual-only image data.
Their source names retain their addresses instead of inferred larger-object names.
The existing segment, length, and surface-resolution fields retain their single canonical owners.

The thirteen additional immutable constants retain their exact original four-byte or eight-byte patterns.
The source stores these patterns as one-word or two-word arrays that the assembly reads with its original operand sizes.
This method preserves the original float spacing and double angle constants without decimal-rounding changes.
It also preserves the double constant at `0x006F4640`, whose value matches the original converted float spacing.

The next batch supplies the field builders at `0x005113BA`, `0x005114AA`, `0x005115EA`, `0x0051172A`, `0x0051177A`, and `0x005117BA`.
The later edge batch supplies the remaining field builders at `0x0051193A`, `0x00511ACA`, and `0x00511C9A`.
The segment-link builder at `0x0051208A` also remains unresolved.
The three original x87 math helpers at `0x006C6EA0`, `0x006C6DF0`, and `0x006C6D40` remain unresolved.
Their assembly callers preserve the original `ST0` input and output transfers.
No standard math function, fake builder, replacement parser, or partial geometry model supplies these dependencies.

The FPU save helper uses the original `FNSAVE` instruction to write 108 bytes and reset the active x87 state.
It masks both supplied mode words with three, constructs the original control word, and loads it through `FLDCW`.
The control word masks the six x87 exceptions and retains the requested rounding and precision bits.
The restore helper uses the original `FRSTOR` instruction to restore the saved environment and register stack.
The source treats this environment as an opaque 108-byte record.

The isolated FPU fixture calls both actual rebuilt bodies for all four rounding modes.
It checks argument masking, the active control bits, signed integer results, and restoration of the saved control word and stack value.
It restores the existing caller state rather than installing a new permanent FPU state.
The fixture imports only `KERNEL32.dll` and does not link the importing initialization objects.
No allocator or track-builder callback supplies this fixture with a replacement implementation.

The primary MSVC Win32 build and both focused checks pass without original game DLL imports.
Six bodies and the new data object also pass strict Win32 Clang compilation.
Clang 22 crashes on a minimal `PUSH OFFSET` pointer example and on the initializer's same instruction.
The source keeps that original instruction, which MSVC compiles successfully.
It adds no register adapter to work around this secondary compiler defect.

Static comparison matches every original instruction offset, length, mnemonic, and normalized operand across all seven full spans.
The initializer comparison uses its MSVC object, and the other six comparisons use their Clang objects.
All x87 opcode and operand bytes match after absolute data relocation normalization.
The self-add instruction at `0x00511191` retains its exact `DC C0` encoding through two emitted bytes.
The comparison record is `.local/physics/track-initialization/static-evidence.txt`.
The track initializer, record builder, native allocator, teardown paths, initialized geometry, and original runtime remain unexecuted.
No original executable or DLL ran.

## Original polynomial and boundary field builders

This batch adds seven complete bodies.
The physics area now contains 84 recovered bodies.
The six field builders connect directly to the earlier record builder at `0x00510F00`.
The boundary builder also calls the complete material-ID mapper at `0x00579D60`.
The source files are `track_polynomial_fields.cpp`, `track_boundary_fields.cpp`, and `track_material.cpp`.

| Original address range | Role | Span and instruction count |
| --- | --- | --- |
| `0x005113BA` through `0x005114A7` | First polynomial record | 238 bytes, 68 instructions |
| `0x005114AA` through `0x005115DB` | Final polynomial record | 306 bytes, 80 instructions |
| `0x005115EA` through `0x0051171C` | Indexed polynomial record and adjacent differences | 307 bytes, 93 instructions |
| `0x0051172A` through `0x0051176A` | First boundary sentinel | 65 bytes, 11 instructions |
| `0x0051177A` through `0x005117AB` | Final boundary sentinel | 50 bytes, 15 instructions |
| `0x005117BA` through `0x0051192B` | Indexed boundary record | 370 bytes, 120 instructions |
| `0x00579D60` through `0x00579DEC` | Complete material-ID mapping | 141 bytes of original code, with both dispatch tables |

The evidence folder is `.local/physics/track-fields`.
Each body has complete selected disassembly and decompiler output there.
The material mapping also uses the exact original dispatch data at `0x00579DF0` and `0x00579E24`.
All six field bodies retain their full original instruction spans and C calling convention.
The earlier genuine forward declarations now resolve directly to these source bodies.

The polynomial builders read the actual packed source pointer array at offset `0x4E`.
They retain the original unaligned double and float reads within each source record.
The first builder reads the first array entry.
The final builder selects the entry from the destination polynomial count at offset `0x54`.
The indexed builder selects the supplied one-based entry and writes the original seventy-two-byte destination record.
It also updates the original differences from the adjacent record.

All three builders preserve the original straight and curved record branches.
They retain the hardware `FPTAN` operations, stack pops, polynomial expressions, and intermediate float stores.
They do not replace these operations with a standard tangent or a newly derived polynomial.
The negative and positive sentinel values keep their original raw words `0xE753C21C` and `0x6753C21C`.
The original coefficient multiplications use bit pattern `0x40400000` from address `0x006EA62C`.

The source preserves all nine original `DC C0` self-add encodings through emitted instruction bytes.
The default assembler otherwise selects the equivalent `D8 C0` encoding for these expressions.
This choice keeps the original x87 bytes without an arithmetic adapter or new operation.
The field constants have exact read-only owners in `track_field_data.cpp`.
The source creates no destination arrays or replacement track records.

The first boundary builder writes the original nine-word sentinel at destination offset `0x578`.
The final boundary builder uses the destination count at offset `0x58` and writes the original positive sentinel after the indexed records.
Both bodies preserve their exact field writes and leave all other destination bytes unchanged.
They do not initialize or clear a synthesized object.

The indexed boundary builder reads the actual packed pointer array at source offset `0x52`.
It uses the original thirty-six-byte boundary stride.
It maps the source identifier, copies the original secondary word, and calculates the original endpoint and difference fields.
It retains both straight and curved calculation branches and their exact x87 instructions.
It writes the source mode byte as the original zero-extended word.
The coordinate routine and boundary predicate then read these same records.

The mapper takes one signed thirty-two-bit argument and returns the full original word in `EAX`.
It has no external calls, global state, or x87 operations.
The original code partitions inputs at `0x800` and applies unsigned bounds to both dispatch domains.
The low-domain table covers zero through twelve with thirteen entries.
The second table covers `0x801` through `0x80B` with eleven entries.
Every other input, including negative inputs and `0x800`, returns zero.

The mapper's C++ switch preserves all twenty-four original table results.
Repeated input groups retain their shared original return values.
The source does not assign unproven material names to those numeric identifiers.
This source recovery claims exact input and return behavior, not identical compiler-generated mapper instructions.
The indexed boundary builder retains the real direct call to this mapper.
The call at `0x00511CE1` in the later field builder also enters the original mapper.

Static comparison matches every instruction offset, length, mnemonic, and normalized operand across all six full field spans.
All x87 opcode and operand bytes match after absolute data relocation normalization.
The comparison excludes only relocated call targets, data addresses, and internal branch base addresses.
The record is `.local/physics/track-fields/static-evidence.txt`.
The original mapping tables and their target-return instructions supply complete evidence for the mapper's finite domains and default result.

Strict Win32 Clang compilation and the shared MSVC Win32 build pass.
Both focused checks pass without original game DLL imports.
The isolated mapper and constant check imports only `KERNEL32.dll`.
It covers all twenty-four original table entries, both signed extremes, negative input, range boundaries, and a higher-bit lookalike.
It also checks that the mapper preserves a live x87 stack value and the existing control word.
The fixture uses no track record, fake helper, callback table, or allocated geometry.

The next edge batch supplies the remaining field builders at `0x0051193A`, `0x00511ACA`, and `0x00511C9A`.
The segment-link builder and three original legacy x87 math helpers also remain unresolved.
The new polynomial and boundary calculation paths did not run.
The native allocator, original track loader, and complete initialized geometry path remain unexecuted.
No original executable or DLL ran.

## Original edge fields and curve coefficients

This batch adds four complete bodies.
The physics area now contains 88 recovered bodies.
All nine field-builder definitions called by the original record builder at `0x00510F00` now have complete source bodies.

| Original address range | Source body | Span and instruction count |
| --- | --- | --- |
| `0x0051193A` through `0x00511AC8` | `build_track_field_0051193a` | 399 bytes, 89 instructions |
| `0x00511ACA` through `0x00511C94` | `build_track_field_00511aca` | 459 bytes, 123 instructions |
| `0x00511C9A` through `0x00512085` | `build_track_field_00511c9a` | 1,004 bytes, 304 instructions |
| `0x005F65A0` through `0x005F6A48` | `build_track_curve_005f65a0` | 1,193 bytes, 346 instructions |

The complete selected evidence is in `.local/physics/track-edges`.
The source files are `track_edge_fields.cpp`, `track_curve.cpp`, and `track_edge_data.cpp`.
The header is `track_edges.h`.
Each body preserves its complete original instruction span and C calling convention.

The first field builder tests the original source byte at offset `0x41`.
Its active branch increments the destination count at offset `0x5C` and writes the original first edge record.
It calls the actual curve helper twice with the original offset inputs, mode words, and coefficient pointers.
It copies the actual polynomial coefficients into the original destination fields and retains the original constant and zero writes.
Its inactive branch preserves the destination completely.

The final field builder tests the original source byte at offset `0x40`.
Its active branch calculates the original final boundary and polynomial addresses from their counts.
It increments the edge count, calls the actual curve helper twice, and writes the original final edge record.
It preserves the indexed previous-record pointer and its final limit writes.
Its other branch retains the original signed-count test and pointer selection without new field initialization.

The indexed field builder reads the original source pointer array at offset `0x56`.
It updates the actual edge counts and cached indices at destination offsets `0x5C`, `0x60`, and `0x64`.
It uses the original `0x108`-byte edge-record stride and the original destination field addresses.
It calls the actual material mapper for the packed source identifier.
It then keeps the original curve-helper calls, backward polynomial scan, `FPATAN` operations, trigonometric operations, and coefficient differences.
It adds no scan bound, fallback polynomial, replacement edge record, or new geometry interpretation.

The three field bodies retain every original double-to-float store, arithmetic order, x87 comparison, and branch.
Their direct dependencies now resolve to the actual material mapper and full curve-coefficient helper.
They do not call a host geometry library or a substitute interpolation function.
The source and destination record pointers remain opaque outside their proven instruction offsets.

The shared curve helper takes a source pointer, two double inputs, one mode stack word, and two output pointers.
Its original source reads include the double fields at offsets `0x10`, `0x18`, `0x20`, `0x28`, `0x30`, and `0x38`.
It uses the original geometry flag at source offset `0x0C` and only the low mode byte at stack offset `0x1C`.
The source keeps the mode as a complete word so original callers can retain their upper register residue.
It does not convert the incoming word to a C++ Boolean value.

Each output contains five floats, with a proven extent of twenty bytes.
`TrackCurveCoefficients` records only this proven output layout.
Compile-time assertions protect its extent and the four-byte float width.
The header defines no synthetic track object, input geometry, or allocated record collection.

The helper preserves both original calculation branches and their actual coefficient writes.
It retains the aligned local stack, `FSINCOS`, `FSIN`, `FCOS`, `FSQRT`, angle-wrap calculation, and all original temporary stores.
It has no external calls and does not depend on the unresolved legacy CRT math helpers.
The source retains its original NaN status masks, rounding points, and arithmetic direction.
The field callers pass their original pointer and stack arguments directly to this body.

The four new read-only constants retain their original patterns.
Address `0x006ECFC8` contains float word `0x41A00000`.
Address `0x006EA668` contains double words `0x00000000` and `0x3FE00000`.
Address `0x006E9838` contains double words `0x00000000` and `0x40080000`.
Address `0x006F3E2C` contains float word `0x40C00000`.
The source reuses the existing immutable owners for all other constants in these bodies.

Two self-add encodings and twenty-one explicit-zero-displacement x87 encodings retain their original bytes through emitted instructions.
This method preserves the original operand sizes and instruction lengths when the assembler selects a shorter equivalent form.
It adds no instructions, stack adapter, register conversion, or changed arithmetic operation.
Comments identify each preserved instruction form.

Static comparison asserts every original instruction offset, length, mnemonic, and normalized operand across all four full spans.
All x87 opcode and operand bytes match after absolute data relocation normalization.
Only call relocations, data relocations, and internal branch base addresses change in the comparison.
The evidence record is `.local/physics/track-edges/static-evidence.txt`.

Strict Win32 Clang compilation and the shared MSVC Win32 build pass.
Both existing focused checks pass without original game DLL imports.
No new numeric geometry fixture supplies invented source records or callback implementations.
The compile-time layout assertions and full-span static comparisons cover this literal source batch.
The four new calculation bodies did not run.

The original segment-link builder at `0x0051208A` remains a genuine unresolved declaration.
Its complete selected evidence is available for the next bounded batch.
It calls original geometric helpers at `0x00512DEA`, `0x005125BA`, and `0x0051236A`, plus the native allocator.
The three legacy x87 math helpers called by the record builder also remain unresolved.
The track allocator, loader, initialization chain, and complete initialized geometry path remain unexecuted.
No original executable or DLL ran.

## Original link predicates and scalar math

This group adds six complete bodies.
The physics area now contains 94 recovered bodies.

| Original address range | Source body | Span and instruction count |
| --- | --- | --- |
| `0x0051236A` through `0x005123BC` | `track_bounds_overlap_0051236a` | 83 bytes, 42 instructions |
| `0x005123CA` through `0x005124E6` | `track_line_bounds_overlap_005123ca` | 285 bytes, 105 instructions |
| `0x005124EA` through `0x005125AE` | `track_segments_intersect_005124ea` | 197 bytes, 62 instructions |
| `0x00512D7A` through `0x00512DDA` | `track_line_intersection_00512d7a` | 97 bytes, 31 instructions |
| `0x00519540` through `0x005195CA` | `calculate_track_point_00519540` | 141 bytes, 46 instructions |
| `0x005F6A70` through `0x005F6AD4` | `normalize_track_vector_005f6a70` | 101 bytes, 39 instructions |

The source files are `track_link_predicates.cpp` and `track_link_math.cpp`.
The shared header is `track_links.h`.
The evidence directory is `.local/physics/track-links`.
The complete selected exports record every original instruction and the original callers.

The first predicate reads the original signed vertex count and separate coordinate blocks.
It retains the signed remainder operation that selects each next vertex.
The line predicate retains both original side flags and its original empty-count result.
Its complete body calls the actual scalar segment predicate.

The scalar segment predicate preserves the original determinant and two parameter calculations.
For ordinary finite inputs, its accepted parameter ranges include both zero and one.
The line-intersection helper writes both output coordinates only after the original nonzero-determinant branch.
It does not restrict the intersection to either segment.
Both bodies retain their original x87 comparison masks and NaN branches.

All four predicate declarations expose the low return byte that their original callers consume.
The literal bodies retain every original upper-register value.
No conversion changes an original return instruction or clears its upper bits.

The point writer reads its original object pointer from ECX and removes sixteen argument bytes on return.
Its naked fastcall declaration reserves the unused EDX argument without a wrapper.
The actual callers retain their original ECX, four stack words, and direct call instruction.
Its straight and curved branches retain every original field offset and trigonometric operation.
The source does not define a new track object layout.

The vector helper reads and writes the original three floats.
It retains the original squared-length calculation, square root, threshold branch, and reciprocal calculation.
The fallback writes the original vector `(1, 0, 0)`.
It uses no host vector or math library.

The read-only data owner is `track_link_data.cpp`.
It contains exact patterns for nine original constant addresses.
The header reuses the existing zero, one, and one-half owners.
It creates no new mutable track state.

| Original address | Original words |
| --- | --- |
| `0x006ED098` | `D2F1A9FC 3F50624D` |
| `0x006F4650` | `47AE147B BF847AE1` |
| `0x006EF4C8` | `47AE147B 3F847AE1` |
| `0x006EC6D8` | `3F0CCCCD` |
| `0x006EA508` | `3D4CCCCD` |
| `0x006F465C` | `BD4CCCCD` |
| `0x006F4658` | `3EE66666` |
| `0x006EFAD8` | `3F866666` |
| `0x006F8B88` | `1E3CE508` |

The first three constants retain their original double width.
The remaining constants retain their original float width.
The two point-writer stack instructions retain their explicit zero-displacement bytes through emitted instructions.

Strict Win32 Clang compilation passes.
Full-span comparison matches every instruction offset, length, mnemonic, and normalized operand.
Every x87 opcode and operand byte matches after absolute data relocation normalization.
A separate symbol check matches each call and data relocation to its actual source owner.
The evidence record is `.local/physics/track-links/static-evidence.txt`.

The small check is `track_link_math_check.cpp`.
It uses the actual scalar intersection and normalization bodies.
It covers parallel lines, unchanged outputs, an ordinary crossing, an unbounded intersection, both endpoints, and the outside range.
It also checks the zero-vector fallback and the original three-four-five normalization.
A live x87 value and the control word remain unchanged.
The check creates no track record, geometry collection, callback table, or native allocation.
The isolated rebuilt check passes and imports only `KERNEL32.dll`.

The original upper-limit branch accepts an equal parameter of one.
The `TEST AH,0x41` result has odd parity for equality and a smaller parameter.
Its `JP` branch rejects a larger parameter.
The fixture retains both inclusive endpoints and rejects an outside parameter.

The bounds predicates and object point writer remain unexecuted.
The full initialized geometry path remains unexecuted.
No original executable or DLL ran.

## Original segment bounds, edge planes, and links

This group adds three complete bodies.
The physics area now contains 97 recovered bodies.

| Original address range | Source body | Span and instruction count |
| --- | --- | --- |
| `0x005125BA` through `0x00512D6C` | `build_track_bounds_005125ba` | 1,971 bytes, 606 instructions |
| `0x00512DEA` through `0x00513704` | `build_track_edge_planes_00512dea` | 2,331 bytes, 637 instructions |
| `0x0051208A` through `0x00512364` | `build_track_links_0051208a` | 731 bytes, 245 instructions |

The source files are `track_bounds.cpp`, `track_edge_planes.cpp`, and `track_links.cpp`.
All three bodies retain their original C calling convention and complete instruction spans.

The bounds writer reads the original segment record and writes its original temporary output block.
The original caller reserves sixty-eight bytes for this block.
The writer retains its original count field and separate coordinate regions.
The source keeps both pointers opaque instead of defining a new polygon or track record.
It retains every straight, positive-curve, and negative-curve branch.
Its real dependencies now resolve to the actual intersection helper and object point writer.

The edge-plane writer reads the original edge coefficients and both adjacent segment records.
It retains its original polynomial evaluations, coefficient derivatives, cross products, plane offsets, and flag writes.
All eight original normalization calls target the complete vector helper at `0x005F6A70`.
It preserves every single-precision temporary store and every x87 comparison mask.
The source adds no alternate plane calculation, new threshold, or geometric fallback.

The link builder uses the existing count at `0x00BAD920` and segment pointer at `0x00BCF734`.
It preserves the original `0x1550`-byte segment stride and next-segment wrap.
It first clears the current segment's low adjacency flags.
It retains the original boundary comparisons, next-segment flags, and paired boundary-index writes.
Its edge loop calls the actual edge-plane writer and retains the original paired edge-flag selection.

The builder then calls the actual bounds writer for the current segment.
Its later-segment loop retains the original circular-distance exclusion and actual bounds-overlap predicate.
Each successful native allocation creates the original eight-byte link node.
The builder stores the original segment index and previous link pointer in each node.
It preserves the independent allocation failures and original list-head writes for both directions.
No replacement allocator, container, parser, or geometry object changes this path.

All genuine dependencies of `build_track_links_0051208a` now have complete source or the existing exact native allocation binding.
The previously unresolved segment-link declaration now resolves to this original body.
The initializer and record builder still retain the genuine unresolved legacy x87 CRT helpers.
This batch does not replace those helpers with host math.

Strict Win32 Clang compilation passes for all three writers and their data owner.
The shared MSVC Win32 build and both focused checks pass.
The import inspection finds no original game DLL imports.
Full-span comparison matches every original instruction offset, length, mnemonic, and normalized operand.
Every x87 opcode and operand byte matches after absolute data relocation normalization.
The symbol check matches every direct call and absolute data reference to its actual owner.
The evidence directory and comparison record are `.local/physics/track-links`.

The writers and complete initialized geometry path did not run.
The fixture supplies no synthesized segment, bounds object, edge record, link node, or callback.
No original executable or DLL ran.

## Original x87 entries used by the record builder

This batch adds three complete physics entry bodies.
The physics area now contains 100 recovered bodies.
It also adds nine complete shared CRT bodies under `nr2003::core`.
Those nine bodies belong to the core count, not the physics count.

| Original address range | Physics entry | Span and instruction count |
| --- | --- | --- |
| `0x006C6EA0` through `0x006C6EB3` | `track_x87_006c6ea0` | 20 bytes, 6 instructions |
| `0x006C6DF0` through `0x006C6E03` | `track_x87_006c6df0` | 20 bytes, 6 instructions |
| `0x006C6D40` through `0x006C6D53` | `track_x87_006c6d40` | 20 bytes, 6 instructions |

The physics source is `track_x87.cpp`.
The three original callers remain in `track_segment_build.cpp` at addresses `0x00511014`, `0x0051113E`, and `0x0051114C`.
Each entry retains its incoming x87 value in ST0 and stores the original cached double argument on the stack.
It calls the actual classifier and corresponding square-root, cosine, or sine engine.
It returns the original result through ST0.
No wrapper calls a host math function or replaces the original exceptional-value path.

| Original address | Shared CRT body | Span and instruction count |
| --- | --- | --- |
| `0x006CFF08` | `crt_x87_classify_006cff08` | 22 bytes, 7 instructions |
| `0x006C6D5D` | `crt_x87_sin_006c6d5d` | 145 bytes, 43 instructions |
| `0x006C6E0D` | `crt_x87_cos_006c6e0d` | 145 bytes, 43 instructions |
| `0x006C6EBD` | `crt_x87_sqrt_006c6ebd` | 157 bytes, 41 instructions |
| `0x006CFE95` | `crt_x87_set_precision_006cfe95` | 23 bytes, 6 instructions |
| `0x006CFEAC` | `crt_x87_nan_006cfeac` | 25 bytes, 7 instructions |
| `0x006CFF1E` | `crt_x87_control_exit_006cff1e` | 13 bytes, 5 instructions |
| `0x006CFF2B` | `crt_x87_math_exit_006cff2b` | 42 bytes, 16 instructions |
| `0x006CFE37` | `crt_x87_error_frame_006cfe37` | 60 bytes, 23 instructions |

The shared header is `core/crt_x87.h`.
The source files separate the classifier, engines, support entries, error frame, and original data.
The internal entries use incoming registers, flags, ST0, and an existing math stack frame.
Their declarations do not define ordinary C++ call interfaces for that private ABI.
Every call and cross-entry branch retains the original instruction and genuine target.
The source adds no argument adapter, new stack frame, or synthesized return value.

The classifier reads the cached double's high word.
For a finite exponent, it returns the masked exponent in EAX.
For an all-ones exponent, it returns the original high word and retains the zero flag.
The engines consume that actual flag and cached argument.
They preserve the original NaN, infinity, negative-zero, and negative-input branches.

The sine and cosine engines retain their original `FSIN`, `FCOS`, and large-angle `FPREM1` loops.
They load the original ten-byte reduction constant instead of a host double approximation.
The square-root engine retains the original `FSQRT` and precision helper.
All engines keep their original control-word saves, comparison masks, waits, error codes, and exit branches.
The two exit entries restore the actual saved control word under their original conditions.

The original data owner is `core/crt_x87_data.cpp`.
The four-byte flag at `0x00F9F1CC` retains its proven initial zero state in BSS.
BSS is the executable section that supplies zero-initialized memory.
The source does not initialize this flag to a new mode for a check.

The immutable double at `0x006FFF80` retains words `00000000 3FF00000`.
The control word at `0x006FFF88` retains bytes `7F 02`.
The extended reduction constant at `0x006FFF8A` retains bytes `35 C2 68 21 A2 DA 0F C9 3E 40`.
The initialized extended NaN at `0x0075D5A0` retains bytes `00 00 00 00 00 00 00 C0 FF FF`.
The actual sixteen-byte names at `0x0075CC40`, `0x0075CC50`, and `0x0075CC60` retain `sin`, `cos`, and `sqrt`, with zero padding.
No new metadata table or exception callback replaces this data.

The error-frame body preserves its original local values, cached argument fields, control-word restoration, and result reload.
It calls the genuine error dispatcher at `0x006D7209`.
That dispatcher's exception, math-error, and thread-data dependency graph remains unresolved.
The source declares this dependency without a host `matherr` or exception replacement.
Thus, the initialized track chain remains unavailable for runtime verification.

The complete selected evidence is in `.local/physics/track-x87`.
The comparison record is `.local/physics/track-x87/static-evidence.txt`.
All twelve bodies match every original instruction offset, length, mnemonic, and normalized operand.
Every x87 opcode and operand byte matches after absolute data relocation normalization.
The original wait prefixes retain their separate LLVM instruction counts.
A separate symbol check matches direct calls, external branches, and data references to their actual owners.

Strict Win32 Clang compilation passes for all twelve bodies and their data owner.
The shared MSVC Win32 build and both focused checks pass.
The import inspection finds no original game DLL imports.
The isolated check is `core/crt_x87_classifier_check.cpp`.
It passes for eleven raw double patterns and checks both EAX and the zero flag.
It covers signed zeros, ordinary finite values, a subnormal value, the largest finite exponent, infinities, and both NaN classes.
It also checks a live x87 value and the control word.
The isolated rebuilt executable imports only `KERNEL32.dll`.

The classifier is the only new calculation body that ran.
The engines, special-value math paths, error frame, and complete initialized geometry path remain unexecuted.
No original executable or DLL ran.

## Original x87 error-dispatch chain

This batch adds eleven complete shared CRT bodies.
The physics area remains at 100 recovered bodies.
The new bodies close the direct math-error dependencies of the original track record builder.
They belong to the core count, not the physics count.

| Original address | Shared CRT body | Span and instruction count |
| --- | --- | --- |
| `0x006D7209` | `crt_x87_error_dispatch_006d7209` | 208 bytes, 94 instructions |
| `0x006D7206` | `crt_x87_default_matherr_006d7206` | 3 bytes, 2 instructions |
| `0x006CCFBF` | `crt_x87_raise_record_006ccfbf` | 691 bytes, 258 instructions |
| `0x006CD272` | `crt_x87_handle_masked_006cd272` | 535 bytes, 189 instructions |
| `0x006CD785` | `crt_x87_raise_flags_006cd785` | 86 bytes, 38 instructions |
| `0x006CD59D` | `crt_x87_set_exponent_006cd59d` | 41 bytes, 16 instructions |
| `0x006CD684` | `crt_x87_decompose_006cd684` | 193 bytes, 72 instructions |
| `0x006CD762` | `crt_x87_control_006cd762` | 35 bytes, 16 instructions |
| `0x006CD745` | `crt_x87_status_006cd745` | 14 bytes, 8 instructions |
| `0x006CD753` | `crt_x87_clear_status_006cd753` | 15 bytes, 8 instructions |
| `0x006CD511` | `crt_x87_set_errno_006cd511` | 40 bytes, 12 instructions |

The shared header is `core/crt_x87_error.h`.
The source files separate dispatch, exception records, masked handling, mantissa calculations, status control, and errno writes.
The original dispatcher now resolves from the actual error frame at `0x006CFE37`.

The dispatcher retains its original error-code selection, control-word input, argument fields, and callback condition.
The default math-error entry contains the actual original `XOR EAX,EAX` and `RET`.
These three bytes are original source evidence, not a new callback stub.
The actual initialized selector at `0x00760470` retains DWORD `0x00002694`.
The source does not change this selector to bypass a branch.

The masked handler retains every original flag condition, rounding-mode branch, overflow limit, and underflow bit loop.
Its original flag helper uses the exact extended constants and original x87 operations to set hardware exception status.
No host scaling, exponent, exception, or math-error function replaces these instructions.

The exception-record body retains every original field offset, packed flag, argument copy, status read, and post-exception update.
Its record pointer remains opaque.
The source does not define a replacement record layout or exception callback.
The indirect `RaiseException` call retains the actual Windows import and calling convention.
The fixture does not call it.

The errno writer uses the existing canonical getter at `0x006D0586`.
That getter's full source remains in `network/crt_thread_error.cpp`.
Its actual thread-data getter remains in `network/crt_thread_tls.cpp`.
This batch adds no host errno pointer, fake thread data, or new TLS implementation.
TLS means thread-local storage.

The two mantissa entries retain their original double and integer or pointer stack arguments.
Their low-level declarations use a private ST0 result instead of an ordinary C++ return declaration.
ST0 is the top x87 register.
The actual callers consume this register directly.
This declaration prevents a compiler-generated prefix without an argument or return adapter.

The exact data owner is `core/crt_x87_error_data.cpp`.
The immutable zero at `0x006FFAB8` retains eight zero bytes.
The initialized infinity at `0x0075D560` retains words `00000000 7FF00000`.
The initialized finite limit at `0x0075D570` retains words `FFFFFFFF 7FEFFFFF`.
The extended constant at `0x0075D588` retains bytes `00 00 00 00 00 00 00 80 10 44`.
The extended constant at `0x0075D594` retains bytes `01 00 00 00 00 00 00 80 00 30`.
The mutable owners preserve their original initialized values and exact widths.

The complete selected evidence is in `.local/physics/x87-error`.
The final comparison record is `.local/physics/x87-error/static-evidence.txt`.
The proof uses the latest MSVC Win32 objects for all eleven bodies.
It covers 1,861 bytes, 713 instructions, 94 x87 instructions, and 36 call or data targets.
Every original instruction offset, length, mnemonic, and normalized operand matches.
Every x87 opcode and operand byte matches after absolute data relocation normalization.
The Windows exception import resolves to the real `__imp__RaiseException@16` symbol.

Four emitted instruction forms preserve the original full-width immediate and three register-test encodings.
They add no instructions or changed arithmetic.
Ten bodies also compile with strict Win32 Clang settings.
The large exception-record block exceeds Clang's inline-assembly register allocation, but the complete MSVC object passes the same static proof.

The small check is `core/crt_x87_error_primitives_check.cpp`.
It uses the actual control, status, exponent, and mantissa bodies.
It covers masked control-word changes, zero, positive and negative values, and the smallest double subnormal.
It also checks the status-clear result, a live x87 value, and full saved-state restoration.
The final live-value assertion uses integer bits after the original environment returns.
The isolated rebuilt executable imports only `KERNEL32.dll` and passes.
The shared MSVC Win32 build and both focused checks pass.
The import inspection finds no original game DLL imports.

The direct math-error bodies now have complete source.
The genuine thread, error-writer, stream, locale, and heap-resize dependency graph still requires its own link work.
No substitute bypasses that graph.
The dispatcher, exception-record, flag-raising, errno, and thread-initialization paths did not run.
The original track loader and complete initialized geometry path remain unexecuted.
No original executable or DLL ran.

## Original locale mapping dependencies

This batch adds two complete shared CRT bodies.
The physics area remains at 100 recovered bodies.
These functions remove the two locale source blockers in the track and CRT dependency graphs.
They belong to the core count, not the physics count.

| Original address range | Shared CRT body | Complete span |
| --- | --- | --- |
| `0x006D02C4` through `0x006D04E7` | `locale_map_006d02c4` | 548 bytes, 193 instructions |
| `0x006D67BF` through `0x006D6907` | `locale_character_type_006d67bf` | 329 bytes, 123 instructions |

The sources are `core/locale_map.cpp` and `core/locale_character_type.cpp`.
The header is `core/locale_native.h`.
The existing declarations in `core/crt_locale.h` remain unchanged.

The mapping function retains its original wide-API probe and ANSI fallback.
It keeps the original positive input-length limit, codepage selection, strict query flag, and final conversion flags.
Its wide branch retains both stack allocations and all conversion failure returns.
The sort-key branch retains its original byte-count query, destination-size condition, and direct wide-API output.
No host locale object, Unicode library, or replacement mapping function changes this path.

The character-type function retains its independent wide-API probe and ANSI fallback.
It uses the original codepage and locale defaults when the corresponding argument is zero.
Its wide branch retains the actual zero-fill, stack allocation, conversion, and native classification calls.
Both functions retain the original C calling convention, stack arguments, register saves, and return values.

The actual native imports remain `LCMapStringW`, `LCMapStringA`, `MultiByteToWideChar`, `WideCharToMultiByte`, `GetStringTypeW`, and `GetStringTypeA`.
The source retains each original indirect import call.
The code reuses the actual length routine at `0x006D04E8`, stack probe at `0x006C5AF0`, and fill routine at `0x006D5D40`.

Both functions retain their literal structured exception handling, or SEH.
They register the canonical original handler at `0x006CA5D0`.
They do not use a host-language exception wrapper.
The complete contiguous bodies contain six original private filter or recovery entries.
These entries remain inside their original primary bodies and add no duplicate recovered-body count.

The original mapping scope table at `0x006FFFD8` contains two twelve-byte records.
Their fields are `(-1, 0x006D03D4, 0x006D03D8)` and `(-1, 0x006D0488, 0x006D048C)`.
The character-type scope table at `0x00700A58` contains `(-1, 0x006D68B8, 0x006D68BC)`.
The data source uses the shared `CrtSehScope` layout and verified function-interior offsets.
The source creates no synthetic filter, callback, cleanup function, or substitute scope table.

The original data owner is `core/locale_native_data.cpp`.
The codepage at `0x00F9F3B8` and probe states at `0x00F9F3C0` and `0x00F9F558` retain their four-byte BSS zero state.
The empty ANSI and wide probe strings at `0x006FFFD0` and `0x006FFFD4` each retain four zero bytes.
The source reuses the existing locale-identifier owner at `0x00F9F3A8`.

Both data objects retain twelve BSS bytes and forty-four immutable bytes.
The six exact function relocations retain addends `0x110`, `0x114`, `0x1C4`, `0x1C8`, `0xF9`, and `0xFD`.
Neither compiler creates a dynamic initializer or metadata adapter.
The data source also passes strict Win32 Clang compilation.

The full selected evidence is in `.local/core/locale-map`.
The final comparison record is `.local/core/locale-map/static-evidence.txt`.
The Ghidra primary bodies omit thirty-seven and eleven embedded SEH bytes.
The source retains these bytes in the complete 548-byte and 329-byte spans.

The latest MSVC objects match every original instruction offset, length, mnemonic, and normalized operand.
The symbol check covers thirty-seven helper, import, global, and immediate-pointer targets.
All six `FS:[0]` registration, read, and restoration instructions match the original bytes.
This batch contains no x87 instructions.

The native check is `core/locale_native_check.cpp`.
It uses the genuine linked functions, English locale, and codepage 1252.
It covers output-length queries, uppercase and lowercase output, positive-length truncation, a short destination, sort-key output, and character-type flags.
It also checks the original relocated scope entries and exception-chain restoration.
The check does not force either probe mode or replace a callback.
The shared MSVC Win32 build and both checks pass, including this complete native fixture.
The import inspection finds no original game DLL imports.

The recovered-library consumers require `/INCREMENTAL:NO`.
Incremental linking can expose a function thunk while an interior scope relocation addresses the actual body.
The fixture detected this address difference before any native API call.
The build setting keeps direct function addresses without a pointer adapter or metadata change.
The linked PE SafeSEH table also contains the actual handler RVAs.
SafeSEH records the permitted exception-handler addresses in the executable.

The exception filters, stack-failure recovery, and original initialized geometry path remain unexecuted.
No original executable or DLL ran.

## Linked track math runtime check

This batch adds no recovered body or production data.
The physics area remains at 100 recovered bodies.
The new fixture is `track_x87_runtime_check.cpp`.
Its entry is `check_track_x87_runtime()`.

The fixture requires the caller's actual initialized Windows heap, CRT locks, and thread-local storage.
The caller runs it inside `check_crt_heap_resize()`, before that caller frees its owned runtime state.
The fixture does not initialize or free those globals.
It uses the real errno pointer from `thread_errno_006d0586()`.

The fixture saves the complete 108-byte x87 environment and loads control word `0x027F`.
It then calls the actual three track entries directly through assembly.
Square root of four returns the exact double bits for two.
Cosine of zero returns the exact double bits for one.
Sine of zero returns zero bits.
The finite calls preserve the actual thread errno value.

The fixture also checks the original masked negative-square-root path.
The engine at `0x006C6EBD` loads its actual extended NaN and sends error code one to the original error frame.
The dispatcher at `0x006D7209` selects flag eight.
The handler at `0x006CD272` sees the invalid-operation mask in the saved control word.
It calls the actual flag helper, clears the remaining flag, and returns full EAX equal to one.

Thus, the dispatcher skips its exception-record and `RaiseException` calls.
The flag helper's invalid integer store remains masked by control word `0x027F`.
The actual errno writer at `0x006CD511` writes 33 through the real thread-data getter.
The result retains the original quiet-NaN double bits `FFF8000000000000`.
The fixture does not change the math-error selector or force a math mode.

The fixture restores the original errno value and complete FPU environment.
It also checks the live x87 value, unchanged control word, and actual invalid-operation status bit.
Its final assertions use integer bits after state restoration.
It uses no host math routine, substitute callback, temporary thread model, or fake heap.

The fixture passes strict Win32 Clang compilation.
The static branch evidence is `.local/physics/track-x87/runtime-fixture-evidence.txt`.
The shared MSVC Win32 build and both focused executables pass with this fixture inside the actual heap and TLS lifetime.
The SafeSEH table proof and original-DLL import gate also pass.
The masked check runs the actual error frame, dispatcher, flag helper, and errno writer without Windows exception dispatch.
Unmasked exceptions, Windows exception dispatch, large-angle reduction, and complete initialized geometry remain outside this check.
No original executable or DLL runs.

## Original track surface population

This batch adds five physics bodies, for a physics total of 105.
Four shared random-number bodies also join the core area.
The population method supplies the sample storage that `adjust_track_surface_00513eaa()` reads.
No replacement surface model, parser, random generator, or callback enters this path.

| Address | Complete body | Bytes | Instructions |
|---|---|---:|---:|
| `0x00510100` | Sample values and zero tail | 189 | 48 |
| `0x005101C0` | Recursive subdivision | 282 | 90 |
| `0x005102E0` | Midpoint and derivative | 190 | 54 |
| `0x005103A0` | Scaled normal offset | 541 | 139 |
| `0x005105C0` | Segment sample population | 814 | 249 |

The population method walks the actual segment array with a `0x1550`-byte stride.
It writes counts and pointers at offsets `0x1540`, `0x1544`, `0x1548`, and `0x154C`.
The input descriptor retains its original unaligned counts and pointers at offsets `0x5A`, `0x5E`, `0x62`, and `0x66`.
The first headers occupy `0x14` bytes, with eight-byte samples.
The second headers occupy `0x20` bytes.
The second pass writes the original differences between adjacent records and samples.

The recursive method retains its original split threshold, shared output index, and zero-tail behavior.
The midpoint method retains the original clamp branches and derivative calculation.
The offset method retains every length interval, interpolation branch, normal draw, and extended-precision result.
All five methods preserve the original x87 instruction order and status-word branches.
Their storage fields remain opaque where the original use does not prove a name.

The shared random methods are `0x005F5650`, `0x005F5670`, `0x005F56B0`, and `0x005F56E0`.
Their actual two seed words occupy eight bytes at `0x00F6EAE4`.
An unsigned index less than two selects its word with a four-byte stride.
All other indices select the first word.
The uniform result uses the original odd integer and scale `2^-31`.
The normal method retains both rejection branches and its literal `FYL2X` calculation.

The physics scratch data occupies 40 loader-zero bytes at the original five addresses.
The original default record at `0x006F45E0` contributes 48 read-only bytes.
Six scalar constants contribute another 24 read-only bytes.
The shared random data adds eight loader-zero bytes and 40 read-only bytes.
The normal method reuses the existing constant owner at `0x006EA668`.
PE section bounds prove these zero states and read-only records.

The MSVC objects match all 2,261 original bytes across 654 instructions.
The proof covers 227 x87 instructions and 119 call/data relocations, including each array addend.
The physics portion covers 2,016 bytes, 580 instructions, and 104 targets.
The core portion covers 245 bytes, 74 instructions, and 15 targets.
Six literal encodings preserve two original self-add instructions and four zero-displacement stack operations.
The local evidence is `.local/physics/track-surface-population/static-evidence.txt`.

The fixture entry is `check_track_surface_population()` in `track_surface_population_check.cpp`.
It checks both actual seed slots, index fallback, the exact uniform result, and normal acceptance with deterministic repetition.
It also calls the actual recursive builder, midpoint method, offset method, and empty population branch.
The sample check covers the clamp, eight-byte stride, zero tail, live x87 value, and control word.
The fixture saves and restores all changed data and the complete 108-byte FPU environment.
It uses no track object, substitute allocator, or mock callback.

The initial normal-sign assertion used an incorrect `2^-32` scale in its derivation.
The original constant proves `2^-31`, so the second draw exceeds one-half and the result is positive.
Only that fixture assertion changed.
The recovered instruction bodies did not change.

The strict Win32 Clang compile, shared MSVC build, and both focused executables pass.
The original-DLL import inspection and linked SafeSEH table proof also pass.
The nonempty segment population path and native game allocator remain unexecuted.
No original executable or DLL runs.

## Track allocation and startup rollback

This batch adds three complete physics bodies, for a physics total of 108.
They connect the original allocation, sample population, and cleanup calls.
They do not implement a replacement track loader or scene.

| Address | Complete body | Bytes | Instructions |
|---|---|---:|---:|
| `0x0050F780` | Track allocation and rollback | 61 | 21 |
| `0x0050F7C0` | Track storage release | 18 | 4 |
| `0x00573010` | Track startup and partial cleanup | 199 | 64 |

The allocation method calls the actual segment builder first.
After segment success, it sets the shared refresh flag and allocates the actual surface samples.
If sample allocation fails, it frees the segments and clears the flag.
If segment allocation fails, it clears the flag without a second allocation.
Its success and failure results retain the original full EAX values.

The release method frees the surface samples before the segments.
Then it clears the same refresh flag.
It retains the original two cleanup calls and their storage ownership.
The actual callers are `0x00572F86` and `0x00573C7B`.
The allocation caller is `0x00572E89`.

The startup method retains its path, material, graphics, sample, directory, section, environment, camera, view, and scene calls.
It stores the original track-name pointer and installs the actual failed-load callback.
Each failure enters the original partial cleanup sequence.
Success clears the callback and returns one.
Failure clears the callback where required, frees the path resources, and returns zero.
The actual caller is `0x00572F1E`.

The new global at `0x00C721D4` owns the original four-byte track-name pointer.
Its PE section offset exceeds the raw data size and remains inside the virtual section.
Thus, its initial state is the original loader-zero state.
The existing refresh-flag owner at `0x00BCF730` remains unchanged.
No new track object, geometry buffer, or substitute allocator enters the path.

Sixteen scene call targets and the callback at `0x00572FD0` remain genuine unresolved declarations.
The callback declaration retains its integer argument, enum result, and original calling convention.
The native boundary at `0x005CFF24` retains the exact `fileSetFailedLoadCallback` import.
No mock callback, replacement virtual method, or partial scene body enters the archive.
The startup methods retain the original stack arguments and full-register success branches.

The full-span MSVC proof covers 278 bytes, 89 instructions, and 30 call/data relocations.
Every instruction offset, length, local branch, and non-relocated byte matches.
Every relocated call or data target also matches, including the callback address.
The local evidence is `.local/physics/track-startup/static-evidence.txt`.

Win32 Clang compiles the allocation, release, and data sources.
Clang cannot encode the original function-address relocation in the startup method's literal `PUSH OFFSET` instruction.
The MSVC source retains that instruction without an address adapter.
The shared MSVC build, both focused executables, import inspection, and linked SafeSEH table proof pass.
The exact native callback binding also passes a link-only export check, without original DLL execution.
No runtime fixture calls the unresolved scene graph.
The nonempty allocation, rollback, startup, and cleanup paths remain unexecuted.
No original executable or DLL runs.

## Track material profile and shared values

This batch adds four complete physics bodies, for a physics total of 112.
The loader and writer use the same tire values as the recovered tire condition and model wear methods.
The material getters read the actual shared grip table and auxiliary table.
No host profile parser, formatter, or scene model enters these bodies.

| Address | Complete body | Bytes | Instructions |
|---|---|---:|---:|
| `0x0050FBD0` | Track material profile loader | 1,123 | 273 |
| `0x00510040` | Material and tire record writer | 61 | 17 |
| `0x005100C0` | Material grip getter | 24 | 7 |
| `0x005100E0` | Material auxiliary getter | 24 | 7 |

The loader retains eight single profiles and two arrays of twenty profiles.
Each profile occupies the original packed `0x2E`-byte span.
Its destination pointer, default value, and current value retain offsets `0x22`, `0x26`, and `0x2A`.
The loader registers all profiles, calls the actual native load method, and unregisters all profiles.
It retains the original series-specific section, scalar overrides, material overrides, and final scale multiplication.
It also retains the original x87 sentinel comparisons and integer sentinel comparisons.

The native profile calls retain their real `__thiscall` declarations and ECX object pointers.
The loader keeps its literal string scans, copies, and zero/value fills.
The section copy retains the original unchecked buffer behavior.
The native load path remains unexecuted.
No replacement native callback or parsing method hides a missing dependency.

The 48 profile objects retain 2,208 bytes of original loader-zero storage.
The material overrides, section buffer, and four scalar overrides add 160 loader-zero bytes.
The later initializer batch recovers all ten original initializer bodies.
This four-body batch leaves table assignment and destructor registration to their separate original paths.
No host static constructor or `std::atexit` registration replaces that lifecycle.
The loader is source-complete, but its original lifecycle is not yet runnable.

The metadata preserves twenty key pointers and twenty description pointers.
The final description pointer is null in the original image.
The description sequence also differs from the key sequence.
The source preserves both details without a correction.
The metadata contains 53 strings with 1,357 bytes and 192 pointer bytes.
The object proof checks all 47 non-null pointer targets and the original null slot.

The new numeric data contains 84 writable bytes and 164 read-only bytes.
This includes the original heat value, twenty grip values, twenty scale values, twenty auxiliary values, and the sentinel.
The source reuses the existing tire wear, wear-loss, and wear-exponent owners.
Each stored word matches the original PE bytes.
The metadata and profile storage stay separate from the numeric data.
Thus, the numeric fixture does not pull the native profile loader into its executable.

The record writer copies twenty grip words and four tire words without a floating conversion.
The tire words retain input offsets `0x50`, `0x54`, `0x58`, and `0x5C`.
Both getters use the original unsigned index branch.
If the index exceeds nineteen, the grip getter returns one and the auxiliary getter returns zero.
Both results retain the original extended value in ST0, the top x87 register.
There is no C++ return adapter.

The MSVC proof covers 1,232 bytes, 304 instructions, 25 x87 instructions, and 162 call/data relocations.
Every instruction span, branch, target, and array addend matches.
The data proof also checks 2,368 loader-zero bytes and 1,797 initialized bytes, excluding compiler padding.
The local evidence is `.local/physics/track-profile/static-evidence.txt`.
The separate data proof is `.local/physics/track-profile/check-data.ps1`.

The fixture entry is `check_track_material_profile()` in `track_material_profile_check.cpp`.
It calls the real record writer and both getters for indices zero, nineteen, twenty, and `0xFFFFFFFF`.
It checks all 24 words, the null description, the last key, the scale bits, and the sentinel.
It saves and restores every changed value and the complete 108-byte FPU state.
It also checks control word `0x027F` and the live x87 value.
The fixture does not call the native loader or initialize substitute profiles.

Win32 Clang compiles the three numeric bodies, data, and fixture.
Clang rejects the literal non-static member calls in the loader.
MSVC compiles those actual calls without an ABI bridge.
The latest shared MSVC build and both focused executables pass, including the numeric fixture.
The original-DLL import inspection and linked SafeSEH table proof also pass.
No original executable or DLL runs.

## Original material profile initializers

This batch adds ten complete physics bodies, for a physics total of 122.
The new sources are `track_material_profile_initialize.cpp` and `track_material_arrays_initialize.cpp`.
They initialize the existing raw storage for 48 original profile objects.
They do not add a host constructor, a replacement table, or new profile data.

| Address | Original object | Count |
|---|---|---:|
| `0x0050F800` | Tire wear profile at `0x00BA72B8` | 1 |
| `0x0050F860` | Wear-loss profile at `0x00BCF6FC` | 1 |
| `0x0050F8C0` | Wear-exponent profile at `0x00BC0BC8` | 1 |
| `0x0050F920` | Tire heat profile at `0x00BA7288` | 1 |
| `0x0050F980` | Material profiles at `0x00B9CBC0` | 20 |
| `0x0050F9F0` | Wear override at `0x00BB3F60` | 1 |
| `0x0050FA50` | Wear-loss override at `0x00BA7250` | 1 |
| `0x0050FAB0` | Wear-exponent override at `0x00BCF6C0` | 1 |
| `0x0050FB10` | Heat override at `0x00BA721C` | 1 |
| `0x0050FB70` | Material overrides at `0x00BC0BF8` | 20 |

Each body occupies exactly 43 original bytes.
Each scalar body contains nine instructions.
Each array body contains fourteen instructions, with the original count of twenty and `0x2E`-byte stride.
The array sources also contain compile-time checks against the proven `PhysicsFloatProfile` span.
These checks do not require a substitute table or native execution.

The bodies assign the actual table at `0x006ED6E8`.
They clear the original DWORD fields at offsets `0x08`, `0x0C`, `0x10`, and `0x1E`.
They also clear the original byte fields at offsets `0x1C` and `0x1D`.
The destination pointer, default value, and current value remain unchanged.
The other opaque fields also remain unchanged.
There is no whole-object reset or new default value.

The existing constructor at `0x004FFAC0` writes the same table and fields.
However, the ten original bodies contain direct writes, not a call to that constructor.
The source preserves those direct writes and all original instruction spans.
No new constructor call changes the register results or original code structure.
All ten declarations now resolve to their actual initializer bodies.

The original startup wrappers call these initializers and then enter separate exit-registration methods.
The wrappers start at `0x0050F7F0`, `0x0050F850`, `0x0050F8B0`, `0x0050F910`, and `0x0050F970`.
The other wrappers start at `0x0050F9E0`, `0x0050FA40`, `0x0050FAA0`, `0x0050FB00`, and `0x0050FB60`.
The later lifecycle batch recovers those wrappers, registration methods, and native destructor callbacks.
No modern `std::atexit` call replaces the original registration path.
The complete startup lifecycle remains outside the runnable checks.

The full-span MSVC proof covers 430 bytes, 100 instructions, and 68 data relocations.
Every instruction offset, length, local branch, source object, table target, and array addend matches.
The local evidence is `.local/physics/track-profile/initializer-static-evidence.txt`.
Both sources pass strict Win32 Clang compilation.
The current shared MSVC build, both focused executables, import inspection, and linked SafeSEH table proof also pass.
No new production data or counted helper joins this batch.

No runtime fixture calls these initializers.
Their real table requires the actual native profile bindings, which can pull original DLL imports into an executable.
The checks do not use a fake table to avoid that dependency.
The initializer paths and native profile load path remain unexecuted.
No original executable or DLL runs.

## Original profile startup and exit chain

This batch adds thirty complete physics bodies, for a physics total of 152.
Each of the ten original profile groups has a startup wrapper, an exit registration, and a destructor callback.
The sources are `track_material_profile_startup.cpp`, `track_material_profile_register.cpp`, and `track_material_profile_destroy.cpp`.
Their declarations are in `track_material_profile_lifetime.h`.
No host constructor, replacement table, or modern exit registration enters this chain.

| Profile group | Startup wrapper | Exit registration | Destructor callback |
|---|---|---|---|
| wear | `0x0050F7F0` | `0x0050F830` | `0x0050F840` |
| loss | `0x0050F850` | `0x0050F890` | `0x0050F8A0` |
| exponent | `0x0050F8B0` | `0x0050F8F0` | `0x0050F900` |
| heat | `0x0050F910` | `0x0050F950` | `0x0050F960` |
| materials | `0x0050F970` | `0x0050F9B0` | `0x0050F9C0` |
| wear override | `0x0050F9E0` | `0x0050FA20` | `0x0050FA30` |
| loss override | `0x0050FA40` | `0x0050FA80` | `0x0050FA90` |
| exponent override | `0x0050FAA0` | `0x0050FAE0` | `0x0050FAF0` |
| heat override | `0x0050FB00` | `0x0050FB40` | `0x0050FB50` |
| material overrides | `0x0050FB60` | `0x0050FBA0` | `0x0050FBB0` |

Each startup wrapper calls its actual initializer and tail-jumps to its actual exit registration.
Each registration pushes the original callback address and calls `register_exit_006c4f40()`.
That method uses the recovered original CRT array and lock path.
The source does not call the host `std::atexit` function.
The original register values, stack cleanup, and tail calls remain unchanged.

The eight scalar callbacks load their real object address into ECX and tail-jump to the actual base destructor.
The two array callbacks destroy twenty original objects in reverse order.
They retain the exact `0x2E`-byte stride, twenty-step loop, and saved registers.
Their end pointers retain the original array addend `0x398`.
The destructor calls keep the real `__thiscall` target at `0x005CFCD2`.
No object argument enters a replacement C calling convention.

The original C++ startup table contains these ten wrapper addresses at `0x0071D198` through `0x0071D1BC`.
The static evidence checks those forty original bytes and the Ghidra references.
The source does not define a partial replacement for that wider table.
The existing 48 profile objects, vtable, and initializers remain shared with the loader.
This batch adds no production data.

The full-span MSVC proof covers 356 bytes, 100 instructions, and sixty call/data relocations.
The wrappers contribute 100 bytes and twenty instructions.
The registrations contribute 120 bytes and forty instructions.
The scalar callbacks contribute eighty bytes and sixteen instructions.
The array callbacks contribute 56 bytes and twenty-four instructions.
Every instruction span, branch, target, and array addend matches.

The local evidence is `.local/physics/track-profile-lifetime/static-evidence.txt`.
The startup source passes strict Win32 Clang compilation.
The registration and destructor sources retain the actual function-address and non-static member references for MSVC.
No ABI adapter replaces the original callback or destructor target.
The final shared Win32 Debug build, both focused checks, import inspections, and linked SafeSEH table proof pass.
The Release library also compiles successfully.

No runtime fixture calls this chain.
The real vtable and destructor bindings require original native profile imports.
The checks do not replace those imports or table entries to make the chain run.
The native profile loader, startup wrappers, registrations, and destructor callbacks remain unexecuted.
No original executable or DLL runs.

## Native RTS profile lifecycle

This batch adds five complete `rts.dll` bodies, for a physics total of 157.
These addresses belong to RTS, not the main game executable.
The sources retain the literal instructions and original calling conventions.
The existing native import bindings at `0x005CFxxx` remain unchanged.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| profile initialization | `0x100127B0` | 72 | 24 | 2 |
| profile uninitialization | `0x10012800` | 8 | 4 | 1 |
| profile destructor | `0x10012810` | 14 | 5 | 2 |
| profile registration | `0x10010500` | 941 | 307 | 44 |
| profile unregistration | `0x10010A20` | 303 | 123 | 17 |

The three lifecycle methods use the existing packed `core::SeriesProfileValue` and its original `__thiscall` ABI.
The header adds nonvirtual declarations only and retains the exact `0x22`-byte layout.
Initialization unregisters the object, stores its six arguments, clears byte `+0x1C` and DWORD `+0x1E`, then registers the object.
It does not clear byte `+0x1D`.
The destructor restores the actual native base table before unregistration.

Registration retains the deferred path, allocation branches, tree insertion, balancing, name comparisons, and file/section cache updates.
Unregistration retains its null/initialization branches, tree searches, node deletion, cache changes, and native exit registration.
Both status declarations expose the original AL byte.
The literal bodies also preserve the original upper EAX register residue.
No full-width status equivalence is claimed.

The MASM source defines two readonly tables with twelve static DIR32 relocations.
The base table at `0x100251E8` contains eleven entries and occupies 44 bytes.
Its six abstract entries point to the genuine unresolved native purecall at `0x10016732`.
The file table at `0x10025420` contains one entry and occupies four bytes.
The next table at `0x10025424` belongs to `cProfileDefaultSet`, as its constructor at `0x10012820` shows.
No C++ initializer or replacement table enters this path.

The data source retains nineteen original zero-initialized bytes and five original mutable strings that occupy 139 bytes.
The zero state includes flags, the file/section cache, and the destructor-registration guard.
The two source-path strings and two manager labels retain separate original addresses despite their equal text.
The opaque helper tag describes only the calling convention and creates no replacement object layout.
All unresolved allocation, tree, comparison, deferred-registration, and native CRT callees remain genuine declarations.
The native exit registration at `0x100167B9` is not the host `std::atexit` or the main executable's CRT routine.

The full-span MSVC proof covers 1,338 bytes, 463 instructions, and 66 call/data relocations.
Every instruction offset, length, non-relocation byte, branch, and target matches.
No instruction normalization or alternative encoding enters the proof.
The data proof checks 139 string bytes, nineteen zero-state bytes, 48 readonly table bytes, and all twelve table targets.
The local evidence is `.local/physics/rts-profile/static-evidence.txt`.
The repeatable checks are `check-bodies.ps1` and `check-data.ps1` in the same directory.

MSVC compiles the naked non-static member bodies directly.
Clang rejects naked member definitions, so its frontend does not replace the primary MSVC proof.
The final shared Win32 Debug build, both focused checks, import inspections, and four-handler SafeSEH table proof pass.
The Release library also compiles successfully.
No runtime fixture calls this unresolved native lifecycle graph.
The source does not define missing methods or abstract entries to make that graph link.
No original executable or DLL runs.

## Native RTS deferred profiles

This batch adds three complete RTS bodies, for a physics total of 160.
That total contains 152 main executable bodies and eight RTS bodies.
The existing native import boundaries remain unchanged.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| deferred head accessor | `0x10010340` | 6 | 2 | 1 |
| profile name validator | `0x100108B0` | 163 | 70 | 5 |
| deferred registration | `0x10010960` | 191 | 83 | 5 |

The head accessor returns the address of the original four-byte state at `0x1004CE70`.
It does not allocate or initialize a list.
The PE places this state beyond the raw data, within the writable virtual data section.
Its section offset is `0x21E70`, with raw size `0x5000` and virtual size `0x2F39C`.
The source retains the original loader-zero value.

The name validator rejects null pointers, empty names, and names with whitespace at either end.
It rejects punctuation except underscores, control characters, nonprintable characters, and semicolons.
Its four native character-classification callees remain genuine unresolved declarations.
The source preserves signed character extension and the original AL result.
The source does not replace the native locale tables or classification rules with a host parser.

Deferred registration uses the existing packed `core::SeriesProfileValue` layout.
It retains name checks, the signed file-ID subtraction, native name comparisons, and list insertion through the unaligned field at `+0x1E`.
Equal names retain the original traversal behavior.
The source does not allocate replacement nodes or define a second profile layout.
The native comparator at `0x100180E0` remains unresolved.

The full-span MSVC proof covers 360 bytes, 155 instructions, and eleven call/data relocations.
Every instruction offset, length, non-relocation byte, branch, target, and zero relocation addend matches.
No equivalent instruction encoding or normalization enters the proof.
The sources pass direct MSVC compilation with `/W4`.
The local proof files are `.local/physics/rts-profile/deferred-body-evidence.json` and `check-deferred-bodies.ps1`.
The existing `check-data.ps1` also checks the four-byte head, for 23 total native zero-state bytes.

No runtime fixture calls this unresolved native graph.
The native classifiers and comparator remain unexecuted.
No original executable or DLL runs.

## Native RTS name comparison and locks

This batch adds three complete native RTS bodies, for a physics total of 163.
That total contains 152 main executable bodies and eleven RTS bodies.
The existing import boundaries remain unchanged.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| case-insensitive name comparison | `0x100180E0` | 208 | 88 | 9 |
| native CRT lock | `0x1001A7EC` | 97 | 37 | 9 |
| native CRT unlock | `0x1001A84D` | 21 | 7 | 2 |

The comparator retains both original paths.
The default path compares bytes and folds ASCII uppercase letters.
The locale path retains the atomic reader counter, writer check, native lock, and native lowercase calls.
The source preserves every branch, register, stack operation, and return value.
Five byte-register instructions retain their literal original encoding because MSVC selects a different equivalent encoding.

The lock routine retains lazy allocation, allocation failure, recursive lock seventeen, and the original allocation race.
It allocates 24 bytes through the genuine native CRT allocator.
The race loser calls the genuine native CRT free routine.
The native Windows critical-section calls retain their exact IAT targets.
Unlock reads the same original pointer table and calls native `LeaveCriticalSection`.

The original lock table at `0x1002CAE0` contains 48 writable pointer entries.
The cleanup routine at `0x1001A780` walks that exact range through the exclusive end at `0x1002CBA0`.
Entries one, nine, thirteen, and seventeen point to four separate original static critical sections.
Their addresses are `0x10058BA8`, `0x10058BD8`, `0x10058BF0`, and `0x10058BC0`.
The source retains all 44 null entries and all four static pointer relocations.
These static critical sections retain their original loader-zero bytes, not a forced initialized state.

The six locale IDs at `0x10058C1C` occupy 24 original loader-zero bytes.
The native locale setter at `0x1001B725` restricts the category index to zero through five.
The reader and writer counters at `0x10059254` and `0x10059250` each occupy four original loader-zero bytes.
The source does not share these owners with the main executable or renderer CRT.

The full-span MSVC proof covers 326 bytes, 132 instructions, and twenty call/data targets.
Every original instruction offset, length, non-relocation byte, branch, target, and zero relocation addend matches.
No equivalent instruction encoding or normalization enters the accepted proof.
The data proof checks 128 loader-zero bytes, 192 mutable table bytes, four static pointer targets, and three native KERNEL32 IAT names.
The local checks are `.local/physics/rts-profile-compare/check-bodies.ps1` and `check-data.ps1`.
The sources pass direct MSVC compilation with `/W4`.

No runtime fixture calls this native graph.
The genuine native allocator, free routine, fatal handler, and lowercase routine remain unresolved.
The native critical-section startup producer also remains unrecovered.
No original executable or DLL runs.

## Native RTS lowercase and lock lifetime

This batch adds five complete RTS bodies, for a physics total of 168.
That total contains 152 main executable bodies and sixteen RTS bodies.
The main executable and renderer CRT state remain separate.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| lowercase conversion | `0x100179D7` | 203 | 78 | 7 |
| native malloc entry | `0x100191BE` | 18 | 6 | 2 |
| native allocation retry | `0x100191D0` | 44 | 16 | 2 |
| static lock startup | `0x1001A757` | 41 | 12 | 5 |
| native lock teardown | `0x1001A780` | 108 | 34 | 12 |

The lowercase routine retains the default ASCII path and the native locale path.
Its locale path preserves character classification, lead-byte checks, source-byte assembly, native text mapping, and result-byte assembly.
It uses the existing native locale IDs.
The native classifier at `0x10019E2B` and native text mapper at `0x1001BD9E` remain unresolved.
No host lowercase routine or main-executable CRT routine replaces either callee.

The native malloc entry reads its real new-handler mode and calls the actual allocation retry.
The retry routine retains the unsigned size limit, allocation failure, optional new-handler call, and retry loop.
Its real backend at `0x100191FC` and new-handler routine at `0x1001E61A` remain unresolved.
The source does not redirect these calls to a host allocator.

Static lock startup initializes the four actual static critical sections through their original pointer-table entries.
The order remains seventeen, thirteen, nine, and one.
Teardown walks all 48 entries and skips these four static entries during the first pass.
It deletes each dynamic critical section and calls the genuine unresolved native free routine at `0x1001A9B6`.
Then it deletes the four static critical sections in the original order.
The source retains every pointer addend and native Windows IAT call.

The native character table at `0x1002C638` contains 257 mutable WORD entries and occupies 514 bytes.
The original classifier permits indices minus one through 255 at `0x10019E32` through `0x10019E43`.
The pointer owner at `0x1002C630` retains its original table-plus-two-byte target.
The maximum multibyte width at `0x1002C83C` retains its original value of one.
This width is not a codepage identifier.
The new-handler mode at `0x10058D54` retains four original loader-zero bytes.

The full-span MSVC proof covers 414 bytes, 146 instructions, and twenty-eight call/data targets.
Every instruction offset, length, non-relocation byte, branch, target, and pointer addend matches.
No equivalent instruction encoding or normalization enters the proof.
The data proof checks the 514 table bytes, four width bytes, four pointer bytes, four loader-zero bytes, and one DIR32 relocation.
It also checks the native KERNEL32 IAT names for critical-section initialization and deletion.
The sources pass direct MSVC compilation with `/W4`.

The local proof files are `.local/physics/rts-profile-locale/check-bodies.ps1` and `check-data.ps1`.
No runtime fixture calls this native graph.
Native allocation, new-handler dispatch, locale mapping, and full lock lifetime remain unexecuted.
No original executable or DLL runs.

## Native RTS heap allocation and exception handling

This batch adds seven complete RTS bodies, for a physics total of 175.
That total contains 152 main executable bodies and twenty-three RTS bodies.
The native RtlUnwind import bridge is separate and does not increase the recovered-body count.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| native heap allocation | `0x100191FC` | 252 | 89 | 13 |
| native free | `0x1001A9B6` | 233 | 83 | 13 |
| native exception handler | `0x1001E730` | 189 | 73 | 4 |
| global unwind | `0x1001E638` | 32 | 18 | 2 |
| unwind guard | `0x1001E658` | 34 | 9 | 0 |
| local unwind | `0x1001E67A` | 104 | 33 | 2 |
| debugger notification | `0x1001E70E` | 24 | 10 | 1 |

Allocation retains both original small-heap modes, native lock nine, scope changes, failure fallback, and the Windows heap path.
Free retains its null-pointer branch, both original small-heap modes, native lock nine, and Windows heap fallback.
All six native small-heap callees remain genuine unresolved declarations.
The source does not redirect those calls to the main executable, renderer, or host CRT.

The allocation span includes both embedded cleanup entries and the three-byte instruction at `0x100192BF`.
Its second scope callback starts at that instruction, before the direct cleanup call target at `0x100192C2`.
The first allocation callback starts at `0x10019263`.
The free span includes its original cleanup entries at `0x1001AA20` and `0x1001AA78`.
These four embedded entries do not add four more recovered bodies.
The sources retain the physical spans and original interior addresses.

The five native exception bodies retain frame access, scope traversal, filter calls, cleanup calls, nested guard registration, and debugger notification.
They use their real native state and callees, not the main executable's exception handler.
The scope records reuse the existing twelve-byte `core::CrtSehScope` type without a second record layout.
Their actual native arrays remain separate.
The original RtlUnwind bridge at `0x10024DF8` retains its six-byte IAT jump.

The allocation and free scope arrays occupy 48 readonly bytes at `0x10025598` and `0x10025600`.
Their four DIR32 callbacks retain addends `0x67`, `0xC3`, `0x6A`, and `0xC2`.
The native threshold, heap handle, and heap mode retain twelve loader-zero bytes at `0x10059244` through `0x1005924F`.
The old-heap threshold at `0x1002EF44` retains its initialized value of `0x1E0`.
The sixteen-byte notification array at `0x1002EF48` retains its initial first DWORD of `0x19930520`.
Its remaining three DWORDs retain zero.

The notification array has its own source file.
This separation lets the linker select the closed native exception chain without selecting unresolved heap scope callbacks.
The MASM file records the actual native handler and guard in SafeSEH metadata.
SafeSEH identifies valid exception handlers in the recompiled Windows image.
Its force-link marker is `_rts_profile_seh_safe_handlers`.

The seven-body full-span proof covers 868 bytes, 315 instructions, and thirty-five call/data targets.
The uncounted native bridge adds six bytes, one instruction, and one target to the proof.
Every instruction offset, length, non-relocation byte, branch, target, and resume-label offset matches.
The data proof checks twelve loader-zero bytes, twenty initialized bytes, 48 scope bytes, and all four scope callbacks.
It also checks both SafeSEH object entries and three native KERNEL32 IAT names.
MSVC compiles the sources with `/W4` and reports the expected C4733 warning for inline exception-frame writes.

The local checks are `.local/physics/rts-profile-heap/check-bodies.ps1` and `check-data.ps1`.
No runtime fixture calls the native heap or exception graph.
The six small-heap callees and real heap startup remain unresolved.
Native allocation, native free, and exception dispatch remain unexecuted.
No original executable or DLL runs.

## Native RTS heap startup and selection

This batch adds eight complete RTS bodies, for a physics total of 183.
That total contains 152 main executable bodies and thirty-one RTS bodies.
The sources retain the native heap owners and do not use the main executable or renderer CRT.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| image linker-version reader | `0x1001C5BD` | 45 | 17 | 1 |
| native heap selector | `0x1001C5EA` | 328 | 115 | 11 |
| native heap initialization | `0x1001C732` | 93 | 30 | 8 |
| native heap teardown | `0x1001C78F` | 168 | 56 | 13 |
| small-heap producer | `0x1001CE5C` | 72 | 17 | 8 |
| old-region producer | `0x1001DDC5` | 324 | 102 | 17 |
| native stack probe | `0x10016BD0` | 47 | 17 | 0 |
| native byte fill | `0x1001E930` | 88 | 40 | 0 |

The selector retains OS-version selection, the original environment key, module-name matching, separators, native integer parsing, and image linker-version fallback.
The image helper clears its output and reads the original two linker-version bytes after its original DOS-header checks.
The selector retains its four genuine native string callees as unresolved declarations.
It does not use a host parser, environment override, or forced heap mode.
The stack probe retains its original EAX input, page touches, stack movement, saved ECX, and return-address transfer.

Heap initialization retains its original heap-create options, initial size, native selector, small-heap branches, and failure cleanup.
The small-heap producer allocates the actual `0x140`-byte table from the native heap.
It stores that real pointer, clears the actual counters, stores the actual threshold, and sets the original initial capacity to sixteen.
No replacement table or fixed-capacity host allocator enters this path.

The old-region producer retains its static-region branch, dynamic-region allocation, linked-list updates, virtual-memory reservation, commit, and failure cleanup.
Its allocation size is the original `0x2020` bytes.
It initializes all 1,024 original eight-byte entries and the sixteen initially committed pages.
The source retains the actual native byte-fill callee.
The byte-fill body preserves alignment handling, DWORD stores, byte stores, and the original destination return value.

Heap teardown retains both original small-heap paths.
It releases actual virtual regions, frees actual native table storage, and destroys the actual native heap.
All native Windows call targets remain unchanged.
The six allocation, lookup, and free backends for these small heaps remain unresolved.

The five new small-heap state owners retain twenty original loader-zero bytes.
The two readonly selector strings retain 44 bytes, including both null terminators.
The original static old region at `0x1002CF20` occupies `0x2020` bytes.
The current-region pointer at `0x1002EF40` occupies the next four bytes.
The producer's allocation size and the next state address prove the region extent.
The source uses raw DWORD storage, not a replacement object class.

The MASM data retains the four original self-pointers and the actual current-region pointer.
Their original targets are the region base, its `+0x18` interior address, and the region base again.
The remaining initialized words retain both minus-one values, `0xF0`, `0xF1`, and 2,048 zero DWORDs.
The source preserves all 8,228 mutable region and pointer bytes after the five address relocations.
No guessed capacity or forced initialization flag replaces this state.

The full-span MSVC proof covers 1,165 bytes, 394 instructions, and fifty-eight call/data targets.
Every instruction offset, length, non-relocation byte, branch, target, and original data addend matches.
No original image address remains as an unrebound address operand.
The data proof checks twenty loader-zero bytes, 44 readonly string bytes, 8,228 mutable bytes, and five DIR32 pointer targets.
It also checks ten original KERNEL32 IAT names.
The current sources pass direct MSVC compilation with `/W4`.

The local checks are `.local/physics/rts-profile-heap-startup/check-bodies.ps1` and `check-data.ps1`.
No runtime fixture calls this native heap graph.
The four native string callees and six native small-heap backends remain unresolved.
Native heap selection, initialization, allocation, and teardown remain unexecuted.
No original executable or DLL runs.

## Native RTS small-heap backends

This batch adds six complete RTS bodies, for a physics total of 189.
That total contains 152 main executable bodies and thirty-seven RTS bodies.
The existing native heap caller declarations remain unchanged.

| Original RTS function | Address | Bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| small-heap allocation | `0x1001D1F8` | 777 | 275 | 9 |
| old-heap allocation | `0x1001E0BD` | 520 | 180 | 11 |
| small-heap lookup | `0x1001CEA4` | 43 | 14 | 2 |
| small-heap free | `0x1001CECF` | 809 | 265 | 23 |
| old-heap lookup | `0x1001E021` | 87 | 34 | 1 |
| old-heap free | `0x1001E078` | 69 | 19 | 3 |

Small-heap allocation retains size alignment, bitmap searches, region selection, group selection, block splits, free-list updates, and allocation failure.
Small-heap lookup retains the actual twenty-byte record traversal and original unsigned one-megabyte range check.
Small-heap free retains block-state checks, adjacent-block coalescing, bitmap updates, free-list updates, group release, and region deletion.
It retains the native virtual-memory and heap calls.
The native record-table move helper remains unresolved.

Old-heap allocation retains circular region traversal, page selection, native slot allocation, virtual-memory commit, and allocation failure.
Its region-creation path calls the recovered actual old-region producer.
Its memory-write path calls the recovered actual byte-fill routine.
Old-heap lookup retains its strict address range, sixteen-byte alignment, page offset, and two original output writes.
Old-heap free retains the native size-byte updates, page counters, empty-page threshold, and native collection call.
No host allocator or replacement free-list model enters these paths.

The sources reuse the actual native heap state, raw static region, and current-region pointer.
No second object layout or guessed allocator capacity enters this batch.
The group state at `0x1005922C` and empty-page counter at `0x10058D4C` add eight original loader-zero bytes.
Both owners remain separate from main-executable and renderer CRT state.

Five genuine native helpers remain unresolved.
They are region creation at `0x1001D501`, group commit at `0x1001D5B2`, and record-table movement at `0x1001F3A0`.
The other two are old-slot allocation at `0x1001E2C5` and old-page collection at `0x1001DF5F`.
The source retains their actual calls and does not define substitute callbacks to make this graph link.

The full-span MSVC proof covers 2,305 bytes, 787 instructions, and forty-nine call/data targets.
Every instruction offset, length, non-relocation byte, branch, target, and relocation addend matches.
No alternative instruction encoding or normalization enters the proof.
The original image-address operand search finds only address comments in the six body sources.
The data proof checks the eight loader-zero bytes and three native KERNEL32 IAT names.
The current sources pass direct MSVC compilation with `/W4`.

The local checks are `.local/physics/rts-profile-heap-backends/check-bodies.ps1` and `check-data.ps1`.
No runtime fixture calls the native heap graph.
Native allocation, lookup, free, coalescing, and page collection remain unexecuted.
No original executable or DLL runs.

## Native RTS heap region and page helpers

This batch adds six complete RTS bodies, for a physics total of 195.
That total contains 152 main executable bodies and forty-three RTS bodies.
The six native allocation, lookup, and free backends now have their actual region and page helpers.

| Original RTS function | Address | Physical bytes | Instructions | Call/data targets |
|---|---|---:|---:|---:|
| small-region creation | `0x1001D501` | 177 | 53 | 15 |
| small-group commit | `0x1001D5B2` | 251 | 85 | 1 |
| old-slot allocation | `0x1001E2C5` | 292 | 125 | 0 |
| old-page collection | `0x1001DF5F` | 194 | 66 | 5 |
| old-region release | `0x1001DF09` | 86 | 27 | 7 |
| native memory move | `0x1001F3A0` | 821 | 231 | 46 |

Small-region creation retains record-table growth through native HeapReAlloc, bookkeeping allocation, virtual reservation, failure cleanup, and the original state updates.
Small-group commit retains bitmap selection, circular free-list initialization, virtual commit, page markers, bitmap updates, and the original group result.
Both functions reuse the actual native heap state.
No replacement region class or fixed-capacity host allocator enters this path.

Old-slot allocation retains the actual page scan, size bytes, free-slot scan, bounds, and failure result.
Old-page collection retains the backward region traversal, empty-page checks, decommit calls, page counters, and region-release call.
Old-region release retains virtual release, current-region updates, circular-list updates, native HeapFree, and the static-region reset.
These functions reuse the actual raw region storage and current-region owner.
This batch adds no global data owners.

The native memory-move body retains forward and backward overlap paths, alignment handling, DWORD copies, byte copies, and direction-flag restoration.
Its complete physical span contains 664 instruction bytes, 120 pointer-table bytes, and 37 padding bytes.
The six inline tables contain thirty original pointer entries.
The sixteen indexed address operands retain their exact original code-relative offsets.
The source does not use a host memory-move routine.

Later range analysis corrects the initial unsafe classification of two index bases.
The forward operand at `0x1001F3F4` uses the biased base `0x1001F4F8`.
The preceding subtraction by four and carry branch supply only indices from minus four through minus one.
Those indices reach the complete four-entry table at `0x1001F4E8`, not the instruction bytes at the biased base.
The backward operand at `0x1001F562` follows word-count negation.
Its indices from minus seven through zero select the complete eight-entry table at `0x1001F614` through `0x1001F630`.

The forward indexed operand retains a DIR32 relocation to the native move owner with addend `0x158`.
The bytes at that interior offset remain `8B 45 08`, the original `MOV EAX,[EBP+8]` instruction.
The proof checks the original raw PE bytes and the compiled operand separately.
The earlier exact-byte check did not include these index ranges.
The later move-closure section supplies the complete range proof and readable translation.
At this checkpoint, no runtime fixture called the native memory-move body or native heap graph.

The five C++ bodies contribute 1,000 bytes, 356 instructions, and twenty-eight call/data targets.
The MASM memory-move proof covers all 821 bytes, 231 instructions, and forty-six DIR32 targets.
Those targets include all thirty table entries and all sixteen indexed address operands.
The combined proof covers 1,821 physical bytes, 587 instructions, and seventy-four targets.
Every instruction byte, branch, pointer-table entry, padding byte, target, and original addend matches.
No alternate instruction encoding or table-base correction enters the proof.

The data check retains the original five KERNEL32 IAT names.
MSVC compiles the C++ sources with `/W4`.
MASM compiles the memory-move source with `/safeseh`.
The local checks are `check-bodies.ps1`, `check-move.ps1`, and `check-data.ps1` in `.local/physics/rts-profile-heap-helpers`.
Their default object directory is the shared Debug build, not the private compile directory.

The native selector's four string callees remain unresolved.
This batch does not run native heap selection, allocation, free, page collection, or either narrow-copy path.
No original executable or DLL runs.

## Native RTS heap selector and integer parser

This batch adds ten readable RTS bodies, for a physics total of 205.
That total contains 152 main executable bodies and fifty-three RTS bodies.
The sources use the recovered CRT names with an `rts_` prefix.
CRT means C runtime library.

| Recovered name | Original address | Original instruction bytes | Original instructions |
|---|---|---:|---:|
| `rts_strncmp` | `0x10016900` | 56 | 31 |
| `rts_strstr` | `0x100178E0` | 128 | 66 |
| `rts_strchr` | `0x10016C70` | 193 | 89 |
| `rts_strtol` | `0x10021A31` | 23 | 7 |
| `rts_strtoxl` | `0x10021A48` | 517 | 195 |
| `rts_toupper` | `0x1001779E` | 111 | 44 |
| `rts_toupper_lk` | `0x1001780D` | 204 | 71 |
| `rts_isctype` | `0x10019E2B` | 117 | 46 |
| `rts_errno` | `0x1001A9A4` | 9 | 3 |
| `rts_getptd` | `0x1001C072` | 103 | 38 |

These bodies use ordinary C++.
No inline assembly, naked function, or MASM source implements this batch.
The original disassembly and exact-byte evidence remain in the ignored local evidence folder.
The readable compiled bodies do not claim byte identity with the original instructions.

The bounded comparison retains its first-string scan and its minus-one, zero, or plus-one result.
Text search retains its one-character delegation and two-character comparison loop.
Character search retains its initial byte scan, aligned DWORD loads, zero-byte masks, and ordered byte checks.
A DWORD is a 32-bit value.
The original DWORD load can read past a terminator.
The readable source retains that load and does not claim a safer memory-access contract.

The original character-search body includes a five-byte return tail at `0x10016C60`.
The evidence covers that tail, eleven padding bytes, and the entry span through `0x10016D2B`.
The readable C++ uses an ordinary return for the shared tail.
The original text-search jump to `0x10016C76` becomes a call to `rts_strchr`.
No compiled code-interior address or original padding enters the readable source.

The integer parser retains whitespace, signs, base selection, hexadecimal prefixes, digit conversion, overflow flags, and end-pointer updates.
Unsigned arithmetic retains the original 32-bit accumulation and negation behavior.
Invalid bases and absent digits retain the original end-pointer rules.
The error-number path calls the actual native thread-data lookup.
No host parser or host error-number owner enters these paths.

Uppercase retains the native locale reader and writer counters, lock calls, character table, and locale mapping call.
Character classification retains the single-byte table path and actual multibyte string-type call.
These sources reuse the existing native character, locale, and lock owners.
No duplicate table or guessed locale state enters this batch.

Thread-data lookup retains last-error preservation, native TLS lookup, native allocation, TLS registration, thread initialization, and fatal allocation failure.
TLS means thread-local storage.
The actual TLS index at `0x1002CE88` adds four initialized bytes with original value `0xFFFFFFFF`.
No new loader-zero state enters this batch.
The allocator at `0x1001F6DE` and initializer at `0x1001C05F` remain genuine unresolved callees.
The locale mapper at `0x1001BD9E` and string-type provider at `0x1001EA46` also remain genuine unresolved callees.
The source does not replace these callees with callbacks or host routines.

Original static evidence covers 1,472 physical bytes, 590 instructions, and forty-two address operands.
Those physical bytes contain 1,461 instruction bytes and eleven padding bytes.
The readable-source audit compares the original control flow, state accesses, call targets, flags, and return values.
The compiled-symbol check requires the recovered owners and their actual native dependencies.
This check does not prove runtime equivalence.
The data check retains the four TLS-index bytes and seven original KERNEL32 IAT names.
IAT means import address table.
The local checks are `check-readable.ps1` and `check-data.ps1` in `.local/physics/rts-profile-selector`.
Their default object directory is the shared Debug build.

No runtime fixture calls this native selector, parser, TLS path, or heap graph.
At this checkpoint, the native memory-move body remained unchanged and unexecuted.
No original executable or DLL runs.

## Native RTS thread allocation and partial initialization

This batch adds three readable RTS bodies, for a physics total of 208.
That total contains 152 main executable bodies and fifty-six RTS bodies.

| Recovered name | Original address | Original physical bytes | Original instructions |
|---|---|---:|---:|
| `rts_calloc` | `0x1001F6DE` | 317 | 111 |
| `rts_initptd` | `0x1001C05F` | 19 | 4 |
| `rts_callnewh` | `0x1001E61A` | 27 | 13 |

Native allocation retains the original 32-bit multiplication without a new overflow check.
It retains zero-size handling, sixteen-byte rounding, heap-mode selection, native thresholds, and the two existing heap backends.
Small-heap clearing uses the original requested size.
Old-heap clearing uses the rounded size.
Fallback allocation calls the actual native HeapAlloc import with its zero-memory flag.
Failure retains the actual new-handler mode, callback result, and retry loop.
This function does not add an error-number write.

The complete allocation span includes two fourteen-byte exception cleanup paths.
Their scope entries are `0x1001F772` and `0x1001F7FB`.
Each path begins with five register-setup bytes before its nine-byte unlock helper.
Normal cleanup calls enter those helpers at `0x1001F777` and `0x1001F800`.
Those register-setup bytes are instructions, not padding.
The original full-span evidence covers 363 instruction bytes and 128 instructions across the three bodies.

The readable source uses two MSVC `__try` and `__finally` blocks to retain lock release after a structured exception.
SEH means structured exception handling.
The compiler supplies its own SEH handler and scope records.
These generated records do not claim identity with the original native handler or table.
No handwritten assembly or invented recovered handler enters this batch.

The partial initializer retains only the original table-pointer write at offset `0x50` and seed write at offset `0x14`.
It does not clear or construct a guessed thread-record layout.
The default exception-action table at `0x1002F708` adds 120 exact initialized bytes.
The actual signal consumer at `0x10021CED` copies 120 bytes and uses ten records with a twelve-byte stride.
The native new-handler pointer at `0x10058D50` adds four original loader-zero bytes.
The callback helper reads that owner once and returns zero or one from the actual callback result.

The compiled-symbol check requires three readable owners and fourteen actual native dependencies.
The data check covers the table, new-handler pointer, original table bounds, native HeapAlloc IAT name, and both original cleanup scopes.
The original-byte check covers every instruction, including both cleanup prefixes.
These checks do not prove compiled byte identity or runtime equivalence.

The small own-source check uses the 116-byte extent from the actual thread-data allocation call.
It checks both initializer writes and all 108 untouched bytes.
It also checks the actual null-handler path with the saved and restored native callback owner.
It supplies no replacement callback or allocator.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-profile-thread-allocation`.
The compiled-object checks default to the shared Debug build.
The safe own-source check passes in both private and shared Debug builds.
Native allocation, TLS lookup, heap backends, and exception cleanup remain unexecuted.
At this checkpoint, the native memory-move body remained unchanged.
No original executable or DLL runs.

## Native RTS locale API wrappers

This batch adds three readable RTS bodies, for a physics total of 211.
That total contains 152 main executable bodies and fifty-nine RTS bodies.

| Recovered name | Original address | Original physical bytes | Original instructions |
|---|---|---:|---:|
| `rts_crtLCMapStringA` | `0x1001BD9E` | 548 | 193 |
| `rts_crtGetStringTypeA` | `0x1001EA46` | 329 | 123 |
| `rts_strncnt` | `0x1001BFC2` | 43 | 20 |

The locale wrappers retain their separate first-probe and cached API-selection paths.
Each probe tries the original wide Windows API before its narrow fallback.
The cache values remain zero for an unresolved choice, one for the wide API, and two for the narrow API.
The sources use the actual native SDK functions, not host locale routines.

Text mapping retains positive-count truncation, the native default codepage, and both multibyte conversion passes.
Its first conversion query uses flags one or nine.
The actual conversion uses flag one.
The wide mapping query retains the sort-key path and the second temporary-buffer path.
The final narrow conversion retains flags `0x220`.
The sort-key path retains the queried byte count rather than the second API result.

Character classification retains its own cached choice and narrow-path locale fallback.
The wide path clears its temporary buffer through the existing native byte-fill routine.
It passes the actual second conversion count to the wide classification API.
Both wrappers retain their original zero result after conversion, mapping, or allocation failure.

The sources use `_alloca` for the original stack buffers.
Their allocation arguments retain the original 32-bit calculation `(count * 2 + 3) & 0xFFFFFFFC`.
The protected blocks use MSVC `__try` and `__except(EXCEPTION_EXECUTE_HANDLER)`.
The classification block also protects its native byte-fill call.
No heap buffer, stack-reset call, or narrower exception filter replaces these paths.

The original mapping span includes thirty-seven bytes of allocation-filter and handler instructions.
The classification span includes eleven such bytes.
All three filters use the actual four-byte sequence `6A 01 58 C3` and accept every structured exception.
These bytes are instructions, not padding.
The complete original evidence covers 920 instruction bytes and 336 instructions.
The compiler generates the readable source's SEH records.
These records do not claim identity with the original native handler or scope tables.

The codepage at `0x10058C34` and caches at `0x10058C3C` and `0x10058D58` add twelve original loader-zero bytes.
The empty probe inputs at `0x10025670` and `0x10025674` add one narrow byte and two wide bytes.
The data check also covers the three original alignment bytes between these probe owners.
The sources reuse the canonical native locale IDs and byte-fill provider.

The bounded-count helper retains its final byte read after a zero or exhausted count.
The final read is volatile so that Release optimization does not delete it.
The own-source check uses valid bounded storage for ten cases.
It calls only the recovered bounded-count helper.

The compiled-symbol check requires three readable owners and eighteen actual native dependencies.
The data check covers the five owner extents, three catch-all scope entries, and six original KERNEL32 IAT names.
The original-span check covers every instruction, including all filter and handler bytes.
These checks do not prove compiled byte identity or runtime equivalence.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-profile-locale-wrappers`.
The compiled-object checks default to the shared Debug build.
The shared Debug bounded-count check and Release archive build pass.
No check calls either native locale wrapper or forces stack overflow.
At this checkpoint, the native memory-move body remained unchanged.
No original executable or DLL runs.

## Native RTS profile constructors and manager startup

This batch adds three readable RTS bodies, for a physics total of 214.
That total contains 152 main executable bodies and sixty-two RTS bodies.

| Recovered entry | Original address | Original bytes | Original instructions |
|---|---|---:|---:|
| parameterized `ProfileValue` constructor | `0x10012760` | 77 | 25 |
| default `ProfileValue` constructor | `0x10002E80` | 29 | 10 |
| `ProfileManager::Begin` | `0x100103B0` | 60 | 19 |

The original PE exports identify both constructors and manager startup.
PE means portable executable.
The constructors use the existing packed 34-byte `SeriesProfileValue` record and eleven-slot native table at `0x100251E8`.
No second profile layout or replacement table enters this batch.

The parameterized constructor retains its six original stack arguments.
It stores the file ID, three text pointers, and both save options.
It clears both found flags and the next-value link.
It assigns the actual native table, calls the existing native registration body, and returns the original object.
It does not call the reinitialization or unregister path.

The default constructor clears only the original text pointers, found flags, and link before it assigns the table.
It leaves the file ID at offset `0x04` and options at offsets `0x14` and `0x18` untouched.
It returns the original object without registration.
No whole-record clear or guessed default value replaces this partial initialization.

The readable constructor entries use the x86 `__fastcall` member-ABI equivalent.
ABI means application binary interface.
ECX carries the canonical object, and the unused EDX parameter adds no stack argument.
The parameterized entry retains twenty-four bytes of callee stack cleanup.
The default entry retains zero bytes of stack cleanup.
No shared core declaration or original import binding changes in this batch.

Manager startup retains the original initialized guard and initializing flag.
It obtains the actual deferred-list owner and calls native registration for each value.
It reads the next link after each registration call, not before it.
It retains the final initializing-zero and initialized-one writes.
It does not clear the deferred-list owner or add a loop limit.

The original-span check covers all 166 instruction bytes and fifty-four instructions.
The compiled-symbol check requires three readable owners and seven actual native table, state, and registration dependencies.
The export and data check retains the three native export addresses, six existing loader-zero bytes, and all eleven table targets.
This batch adds no data owners.
These checks do not prove compiled byte identity or runtime equivalence.

The default-constructor check uses the actual canonical record, table owner, and byte canaries.
Its assertions cover the returned object, table identity, eighteen cleared bytes, twelve untouched field bytes, and sixteen surrounding guard bytes.
The check compiles but does not run.
The shared link reports thirty-one genuine unresolved symbols in the canonical table, lifecycle, and registration graph.
These include deleting destructors, found-flag setters, purecall, file deletion, pool and file-tree providers, and exit registration.
No fake table, callback, allocation provider, or registration body closes this graph.
The genuine graphics constructor import remains unchanged.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-profile-construction`.
The compiled-object checks default to the shared Debug build.
All three checks pass against current primary objects.
The constructor check remains compile-only.
No runtime check calls either constructor, manager startup, or native registration.
No original executable or DLL runs.

## Native RTS table methods and runtime error path

This batch adds seventeen RTS bodies, for a physics total of 231.
That total contains 152 main executable bodies and seventy-nine RTS bodies.
Sixteen new bodies use readable C++.
The nine-byte purecall entry uses a necessary application binary interface bridge that retains the original EAX return register.

| Recovered entry | Original address | Original bytes | Original instructions |
|---|---|---:|---:|
| scalar deleting `ProfileValue` destructor | `0x10002F50` | 34 | 13 |
| found-in-file setter | `0x10002EA0` | 10 | 3 |
| found-on-command-line setter | `0x10002EB0` | 10 | 3 |
| `_purecall` | `0x10016732` | 9 | 4 |
| `_amsg_exit` | `0x10017DA5` | 48 | 12 |
| `_FF_MSGBANNER` | `0x1001C83D` | 57 | 18 |
| `_NMSG_WRITE` | `0x1001C876` | 339 | 100 |
| `__crtMessageBoxA` | `0x10021C64` | 137 | 50 |
| native `strlen` | `0x10019DB0` | 123 | 44 |
| native `strcpy` entry | `0x1001CAF0` | 7 | 3 |
| native `strcat`, including shared copy tail | `0x1001CB00` | 224 | 84 |
| native `strncpy` | `0x10016800` | 254 | 109 |
| native `_exit` | `0x10018CA1` | 17 | 6 |
| native `_doexit` | `0x10018CD0` | 163 | 51 |
| exit lock wrapper | `0x10018D75` | 9 | 4 |
| exit unlock wrapper | `0x10018D7E` | 9 | 4 |
| `_initterm` | `0x10018D87` | 26 | 12 |

The native table retains all eleven original targets and the existing packed 34-byte `SeriesProfileValue` record.
The setters write only offsets `0x1C` and `0x1D`.
The deleting destructor calls the existing native destructor before it tests deletion bit zero or the object pointer.
Its allocation provider remains the genuine custom free function at `0x1000C5B0`.
The native CRT free function does not replace that provider.

Purecall passes native error 25 to the actual fatal path.
The fatal path retains its console-mode predicate, banner callback, message lookup, and exit code 255.
The actual exit-function owner at `0x1002C600` initially points to native `_exit` at `0x10018CA1`.
No host abort or simplified process-exit call replaces this chain.
The original fatal indirect call has no return continuation.
Its callback is not tested with a fabricated returning provider.

The native runtime-message table at `0x1002CE90` contains eighteen eight-byte pairs and remains writable.
The eighteen text pointers retain their exact original strings.
The final comparison still reads the adjacent canonical old-region owner at `0x1002CF20` when no table entry matches.
If that comparison matches, the original text-pointer read also comes from the old-region owner.
No extra table entry, sentinel, or safe lookup replaces those reads.
This unsafe path remains unexecuted.

The message writer retains the original 260-byte filename buffer and 160-byte message buffer.
It retains the unchecked native string operations, filename truncation, and console `WriteFile` output.
The message-box helper retains its three lazy function-pointer caches and actual `LoadLibraryA` and `GetProcAddress` names.
It does not free the loaded module or substitute a host message provider.
Native API and fatal paths remain unexecuted.

Native string operations retain byte, word, and double-word access widths.
A double word contains four bytes on this x86 target.
Volatile accesses preserve the original repeated loads and partial stores when the compiler optimizes the code.
Length and append operations repeat their word read only after the original zero-byte probe succeeds.
The copy tail and bounded copy operation perform both original word reads before that decision.
The seven-byte `strcpy` entry and `strcat` share one readable copy helper for the original tail at `0x1001CB61`.

The exit path retains lock 13, process-exit flags, reverse exit callbacks, and both actual termination-table ranges.
The twelve-byte pretermination owner at `0x1002B0F4` contains null, actual callback `0x1001A41C`, and null.
Its exclusive range ends at the final null slot.
The four-byte termination owner at `0x1002B100` contains the actual null slot.
The native file-stream callback at `0x1001A41C` remains genuinely unresolved.
No guessed file-stream state, allocation provider, or callback closes that graph.

The original-span check covers all 1,476 bytes and 520 instructions in seventeen complete spans.
The compiled-object check requires every recovered owner, canonical dependency relocations, and eight actual original import-table API identities.
It rejects retained original image-address operands and checks the nine-byte purecall bridge and its fatal-call relocation.
The data check covers eleven loader-zero owners with 41 field bytes, twenty pointer relocations, and 764 exact string bytes.
It also checks the 144-byte message table, sixteen termination-table bytes, and four-byte exit pointer.
These 969 data bytes exclude compiler padding and reuse the existing old-region owner.

The safe own-source check passes 84,504 operation cases with byte canaries.
These cover 260 length cases, 84,240 copy and append cases, and four setter combinations.
The check uses bounded storage and calls only the recovered pure string operations and setters.
Private Debug and optimized Release runs pass.
It does not call native allocation, registration, fatal handling, process termination, or any native API.
The canonical default-constructor check remains compile-only until its genuine table and lifecycle dependencies close.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-profile-table-lifecycle`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug` and pass against current primary objects.
These checks do not prove compiled opcode identity or runtime equivalence.
At this checkpoint, the native memory-move body remained unchanged.
No original executable or DLL runs.

## Native RTS custom memory release

This batch adds fourteen readable RTS bodies, for a physics total of 245.
That total contains 152 main executable bodies and ninety-three RTS bodies.
Custom memory release remains separate from the native CRT heap graph.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| exported `_memFree` | `0x1000C5B0` | 124 | 33 |
| direct custom release | `0x1000C200` | 107 | 34 |
| actual global-memory release backend | `0x1000CB10` | 12 | 4 |
| large-block release | `0x1000B500` | 85 | 28 |
| small-block release | `0x1000B710` | 133 | 49 |
| region lookup | `0x1000B860` | 35 | 12 |
| region block release | `0x1000BD50` | 182 | 74 |
| region release | `0x1000B410` | 32 | 14 |
| adjacent-block coalescing | `0x1000BAA0` | 677 | 252 |
| size-class selector | `0x1000B3F0` | 30 | 11 |
| actual default unavailable predicate | `0x10014650` | 3 | 2 |
| actual default dispatch predicate | `0x10014660` | 3 | 2 |
| actual default direct predicate | `0x10014670` | 3 | 2 |
| actual default dispatcher | `0x10014680` | 1 | 1 |

The complete original bodies contain 1,427 instruction bytes and 518 instructions.
Their physical evidence spans contain another six alignment bytes, for 1,433 bytes in total.
The six bytes at `0x1000C5EA` through `0x1000C5EF` are original no-operation instructions between the release entry and its dispatch tail.
They do not increase the recovered instruction-byte count.
No production assembly replaces these readable bodies.

The exported release entry retains all three actual predicate calls and their original order.
The sixteen-byte callback owner initially points to the four original default callbacks.
Those callbacks return zero, zero, and one, followed by an actual one-byte return body.
They are original defaults, not invented providers.
The configured path retains its seven-word operation record and actual dispatcher callback at `0x1000C110`.
That ten-operation callback remains genuinely unresolved.

Direct release retains its null guard, global-mode branch, and both original allocation tags.
The twelve-byte header starts with `0xBEEFF00D` and retains the original counter and backend arguments.
The `0x0ABCDEF0` tag selects the actual large-block header twenty bytes before the user pointer.
The remaining path uses the real small-block region and free-list helpers.
Only the actual backend at `0x1000CB10` calls `GlobalFree`.
Native CRT free and host allocation functions do not replace this backend.

The canonical custom-region owner at `0x1003F010` contains 256 packed 97-byte records.
The original high tag byte selects the record, and the original lookup uses a 97-byte stride.
The complete 24,832-byte owner ends at the existing global-mode address `0x10045110`.
The PE section and original field references establish this extent.
PE means portable executable.
No guessed pool size, extra class, or dynamic capacity enters this batch.

Block release clears the allocation bit, stores the original footer, inserts the block, coalesces adjacent free blocks, then decreases the allocation count.
Coalescing retains both original unsigned region-bound comparisons and byte-wide allocation-bit reads.
It retains the original next-block and previous-block merge paths.
Size-class minus one still reads the actual region field at offset `0x15`.
No added sentinel or size guard replaces that access.

The source review retains the original read and store order within both unlink variants.
The current-block variant keeps its next pointer across the first neighbor store.
The adjacent-block variant reads that next pointer again after the store.
Volatile byte and double-word accesses retain these operations when the compiler optimizes the source.
Footer writes use the cached new tag, while insertion reads the tag again after the footer store.
Tag merges retain the original masks, unsigned wrap, and high tag byte.

The data check covers seven loader-zero owners with 24,850 bytes.
It also covers the sixteen callback-pointer bytes, four actual pointer relocations, and four-byte empty-region limit of three.
These owners contain 24,870 bytes, excluding compiler padding.
The original-span check covers every body byte and all six alignment bytes.
The compiled-object check covers actual owner symbols, canonical dependencies, the original `GlobalFree` import identity, and member stack cleanup.
It also rejects original image-address operands and checks twenty-three raw branch and store-order anchors against readable source sequences.

The safe own-source fixture covers eighty-five class-boundary checks, four actual default callbacks, and six bounded coalescing inputs.
The coalescing inputs cover no merge, each individual merge, both merges, a single-block boundary, and class-minus-one access.
Assertions cover tags, footers, list links, class entries, allocation counts, and byte guards.
Private Debug and optimized Release runs pass.
The shared Debug fixture also passes.
No fixture calls custom free, the configured dispatcher, a native allocation provider, or `GlobalFree`.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-memory-release-file`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug` and pass against current primary objects.
These checks do not prove compiled opcode identity or complete runtime graph equivalence.
The native pretermination callback at `0x1001A41C` and its stream dependencies remain unresolved for the next bounded batch.
At this checkpoint, the native memory-move body remained unchanged.
No original executable or DLL runs.

## Native RTS pretermination and stream helpers

This batch adds fifteen readable RTS bodies, for a physics total of 260.
That total contains 152 main executable bodies and 108 RTS bodies.
The stream graph uses its actual native data and low-level I/O dependencies.
No host `FILE` record, callback, or allocation provider replaces those owners.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| existing pretermination callback | `0x1001A41C` and `0x1001F81B` | 149 | 54 |
| `_flushall` | `0x10016F86` | 9 | 4 |
| stream-table flush operation | `0x10016F8F` | 164 | 66 |
| `fclose` | `0x10017207` | 49 | 20 |
| `_fclose_lk` | `0x10017238` | 76 | 30 |
| stream lock | `0x1001A430` | 47 | 17 |
| stream unlock | `0x1001A482` | 47 | 17 |
| indexed stream lock | `0x1001A45F` | 35 | 13 |
| indexed stream unlock | `0x1001A4B1` | 35 | 13 |
| `_fflush_lk` | `0x10016EFC` | 46 | 22 |
| `_flush` | `0x10016F2A` | 92 | 40 |
| `_freebuf` | `0x1001AB7F` | 43 | 17 |
| `_close` | `0x1001AA9F` | 93 | 32 |
| `_commit` | `0x1001A4D4` | 147 | 52 |
| `_doserrno` | `0x1001A9AD` | 9 | 3 |

The original-span check covers 1,041 instruction bytes and 400 instructions across sixteen complete code ranges.
The pretermination callback contains a twenty-byte entry and its actual 129-byte noncontiguous tail.
No unrelated code between those ranges enters the recovered body.
This batch adds no alignment or padding bytes.
All fifteen bodies use readable C++.

Pretermination first calls the actual flush-all path.
If the callable-exit byte is zero, it returns that flush count.
Otherwise, it retains the original close loop from stream index three and the actual stream-table limit.
Dynamic streams retain their native critical-section deletion, CRT release, and table-entry clear.
The source reads the table again after each native operation at the original read positions.
The existing pretermination table retains its actual callback binding at `0x1001A41C`.

The canonical `RtsFile` record contains the actual eight four-byte fields and occupies 32 bytes on x86.
The writable static owner at `0x1002C860` contains twenty records, for 640 bytes.
Its first record retains flags `0x101`, a 4,096-byte buffer size, and both pointers to the actual stdin buffer at `0x10059380`.
The next two records retain their original flags and descriptors.
The other seventeen records retain their original zero bytes.
No dynamic stream or descriptor table receives a guessed capacity or fabricated initial pointer.

The actual stdin buffer contains 4,096 loader-zero bytes and ends at `0x1005A380`.
The native descriptor-page owner at `0x10059260` contains sixty-four loader-zero pointers.
The actual low-level descriptor limit, stream-table pointer, and stream limit retain their original loader-zero values.
Together, these five owners contain 4,364 bytes.
The static stream owner adds 640 bytes and two actual stdin-buffer relocations, for 5,004 data bytes in this batch.
Startup providers remain separate from these proven data owners.

Stream locks retain the original unsigned pointer range from the first record through the last record start at `0x1002CAC0`.
The upper bound is not the end of the complete 640-byte owner.
Static streams retain native locks 28 through 47.
Dynamic streams retain the critical section at offset 32.
Indexed locks retain the original signed comparison against twenty.
No extra pointer validation changes these original boundaries.

The flush operation retains both original modes, return counts, error flags, and buffer reset order.
The source reads flags and table entries again after native calls where the original code does so.
Buffer release retains its two-byte flag update, then its original cursor, base, and count stores.
Other flag operations retain their original byte or four-byte access width.
Volatile accesses retain these read and store positions when the compiler optimizes the code.
Temporary-name release still occurs only after successful descriptor close.

Descriptor operations retain the original signed page shift, 36-byte entry stride, and byte flag at offset four.
Commit reads that flag again after the actual descriptor lock call.
It retains `FlushFileBuffers`, `GetLastError`, and the original native error writes.
The new `_doserrno` getter reuses actual thread data at offset twelve.
The existing native `errno` getter remains unchanged.
No host error slot, descriptor handle, or file provider replaces this chain.

The compiled-object check requires all fifteen owner symbols and their actual native dependencies.
It checks five original import-table API identities and rejects retained original image-address operands.
Thirty-six raw instruction anchors cover the noncontiguous tail, lock boundary, flag widths, table reads, error path, and thread-data offset.
Ordered source checks cover flush, close, free-buffer, pretermination, and commit reads and stores.
The data check covers complete owner bounds, writable static bytes, both pointer relocations, and the existing pretermination target.
These checks do not prove compiled opcode identity or runtime graph equivalence.

The actual write, locked descriptor close, descriptor locks, and handle getter remain genuine unresolved callees.
Their original addresses are `0x1001A567`, `0x1001AAFC`, `0x1001FBA3`, `0x1001FC02`, and `0x1001FABA`.
No stream fixture runs while this provider graph remains unresolved.
No fake callback or table makes that graph runnable.
No runtime check calls the new stream, low-level I/O, or thread-error helpers.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-stdio`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug` and pass against current primary objects.
The shared Debug archive, both existing focused checks, original-DLL import gates, and six linked SafeSEH entries pass.
At this checkpoint, the native memory-move body remained unchanged.
No original executable or DLL runs.

## Native RTS lower I/O providers

This batch adds nine readable RTS bodies, for a physics total of 269.
That total contains 152 main executable bodies and 117 RTS bodies.
These bodies use the existing canonical descriptor-page pointers, descriptor limit, application type, and native thread-error getters.
They do not create descriptor pages or replace startup providers.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| `_write` | `0x1001A567` | 101 | 34 |
| `_write_lk` | `0x1001A5CC` | 395 | 135 |
| `_close_lk` | `0x1001AAFC` | 131 | 52 |
| `_lock_fhandle` | `0x1001FBA3` | 95 | 34 |
| `_unlock_fhandle` | `0x1001FC02` | 34 | 10 |
| `_get_osfhandle` | `0x1001FABA` | 66 | 19 |
| `_free_osfhnd` | `0x1001FA3B` | 127 | 48 |
| `_dosmaperr` | `0x1001A931` | 115 | 37 |
| `_lseek_lk` | `0x1001B057` | 115 | 41 |

The original-span check covers all 1,179 bytes and 410 instructions in nine complete contiguous bodies.
These code ranges contain no embedded data or alignment gaps.
They contain no original structured-exception registration or handler scope.
The readable source adds no catch, cleanup handler, or fabricated exception table.
An exception from native critical-section initialization retains the original propagation behavior.

The `RtsLowIo` record is a 36-byte view over the existing descriptor storage.
It retains the four-byte handle, byte flags, four-byte initialization count, and native critical section at offset twelve.
The page index retains the original signed shift by five.
The record index retains the original mask and 36-byte stride.
No replacement page, handle table, or data instance enters this batch.

Descriptor locking retains native lock seventeen and both original initialization-count reads.
It retains the initialization call, count increment, and native lock release order.
The final critical-section entry reads the actual descriptor-page pointer again.
Descriptor unlock retains its separate page read and native critical-section offset.
Volatile fields retain the original byte and four-byte access widths.

The writer retains descriptor validation, native lock calls, append seek, text-mode selection, and binary writes.
The append path ignores the original seek result rather than adding a new failure return.
The translation buffer occupies 1,028 bytes within the original 1,044-byte local allocation.
Its loop threshold is 1,024 bytes, but an inserted carriage return permits a 1,025-byte chunk.
Each input line feed adds a carriage return before the original byte.
Volatile byte reads and stores retain those original access widths.

The original short-write comparison is signed, while input progress and byte totals retain their unsigned arithmetic.
The returned count subtracts all inserted carriage returns, including those from an unwritten final chunk.
The source does not correct that original partial-write behavior.
Zero-byte writes retain the original early return within the locked helper.
The device control-Z case, error-five special case, disk-full error, and native error-map path retain their original order.
No host writer or newline converter replaces this algorithm.

Locked close retains its original repeated handle reads.
For standard output and standard error, it reads descriptor two before descriptor one and avoids closing a shared handle.
It still releases the native handle state and clears the descriptor flag byte after a failed `CloseHandle` call.
Standard-handle release retains the original application-type guard and descriptor-page read after `SetStdHandle`.
Seek retains the null high-offset pointer and does not clear the previous native last-error value before `SetFilePointer`.
Its successful path retains the byte-wide descriptor-flag update.

The new writable error-map owner at `0x1002CBA0` contains forty-five eight-byte pairs, for 360 bytes.
Its exclusive end is `0x1002CD08`.
Both original error-six entries remain in order, so the first match retains priority.
Error mapping stores the native OS error before the table search.
On a match, it obtains the actual native error slot before it reads the mapped table value.
The original fallback ranges and error values remain unchanged.

The compiled-object check requires nine actual C-declaration owners and exact native target relocations.
It checks eight original import-table API identities and rejects retained original image-address operands.
Thirty-eight raw instruction anchors cover the translation extent, partial writes, page reads, handle order, initialization, seek, and error mapping.
Ordered source checks retain the original branch, read, and store sequences.
The data check covers every new map byte, writable flags, duplicate-entry order, complete bounds, and reused canonical descriptor and application owners.
This batch adds no data-pointer relocations or loader-zero owners.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-lowio`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All three checks pass against current primary objects.
The shared Debug archive also passes.
These checks do not prove compiled opcode identity or runtime graph equivalence.
No lower I/O fixture runs while actual descriptor, heap, and thread startup remain unresolved.
No fabricated provider or table makes the native graph runnable.
No original executable or DLL runs.

## Native RTS descriptor and stream startup

This batch adds three readable RTS bodies, for a physics total of 272.
That total contains 152 main executable bodies and 120 RTS bodies.
The producers reuse the actual descriptor and stream owners from the previous batches.
No replacement page, stream table, startup callback, or allocation provider enters this batch.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| `_ioinit` | `0x1001ADE2` | 444 | 150 |
| `_ioterm` | `0x1001AF9E` | 84 | 33 |
| `_initstdio` | `0x1001A374` | 168 | 60 |

The original-span check covers all 696 instruction bytes and 243 instructions in three complete contiguous bodies.
The bodies contain no data, alignment gaps, or original structured-exception registration.
The readable source adds no exception handler.
The original initializer pointer at `0x1002B0E8` targets `_initstdio` at `0x1001A374`.
The source does not invent a replacement initializer table.

Descriptor startup first obtains the actual 1,152-byte page from native CRT malloc.
It retains the original error-27 fatal call if that allocation fails.
The producer assigns the first canonical page pointer and descriptor limit of thirty-two before it initializes the page.
Each 36-byte record retains only the original flag-byte clear, invalid handle, zero initialization count, and line-feed byte at offset five.
Other descriptor bytes remain untouched.
Both original page loops read their actual page owner again after each record.

Startup retains the native `GetStartupInfoA` record size of 68 bytes and reserved-field offsets fifty and fifty-two.
The original inherited-input guard checks only a nonzero reserved-byte count and a nonnull pointer.
It does not check whether that count covers the inherited data.
The handle-array offset uses the original raw descriptor count before the signed clamp to 2,048.
Negative signed counts retain the original skipped allocation and copy loops.
No new length check, unsigned clamp, or corrected input layout replaces this unsafe behavior.

Additional pages retain their actual allocation size, descriptor-limit increments, and field initialization order.
If an additional allocation fails, the inherited-copy limit becomes the current actual descriptor limit.
The source does not free prior pages or add a new failure return.
Inherited flag and handle reads retain their original widths and read positions around `GetFileType` and descriptor stores.
Inherited pipe flags retain the original file-type bypass.
The unchecked inherited-data path remains unexecuted.

The first three descriptors retain their original standard-handle queries, text flag, device flag, and pipe flag.
Existing inherited handles receive the original text flag.
The producer retains the final native `SetHandleCount` call.
Descriptor teardown scans all sixty-four canonical page pointers and deletes only the original initialized critical sections.
It reads page pointers again during each page loop, calls actual native CRT free, then clears the page pointer.
It does not reset the descriptor limit.

Stream startup retains the original signed stream limit, default of 512, and minimum of twenty.
It uses actual native calloc with four-byte pointer elements.
If the first allocation fails, it retains the twenty-element fallback and error-26 fatal call.
The source binds exactly twenty actual static stream records and reads the canonical table pointer for each store.
The first three stream descriptors retain the original invalid-handle or null-handle marking.
No guessed stream count or host `FILE` initialization replaces these writes.

This batch adds no data owners or data relocations.
The data check reuses all 5,004 proven stream-owner bytes and both actual stdin-buffer pointer relocations.
It also checks the original initializer-pointer target and rejects new writable producer storage.
The compiled-object check requires three void, no-argument C-declaration owners and their actual native allocator and state bindings.
Five original import-table API identities and thirty raw instruction anchors cover the complete producer paths.
Ordered source checks cover partial allocation, inherited layout, read widths, fallback, page reloads, and teardown.

Release inlines the canonical descriptor accessor in two producer files.
Its proof checks the actual page-owner relocations, decoded accessor mask, shift, stride, and inlined handle and flag stores.
It does not require a nonexistent call relocation to that private accessor.
Debug retains its actual accessor-call relocations.
These checks do not prove compiled opcode identity or runtime graph equivalence.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-io-startup`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All checks pass against current primary Debug and Release objects.
The shared Debug archive, both existing focused checks, original-DLL import gates, and six linked SafeSEH entries pass.
No startup fixture runs while actual heap, thread, and higher-level DLL startup remain unresolved.
No original executable or DLL runs.

## Native TLS lifecycle recovery

This batch adds three real RTS thread-local storage functions in readable C++.
Thread-local storage, or TLS, holds a separate thread-record pointer for each thread.
The physics count becomes 275 bodies: 152 main-image bodies and 123 RTS bodies.
No replacement TLS provider, thread record, heap, lock table, or exception-action table enters this batch.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| `_mtinit` | `0x1001BFED` | 84 | 32 |
| `_mtterm` | `0x1001C041` | 30 | 8 |
| `_freeptd` | `0x1001C0D9` | 160 | 62 |

The original-span check covers all 274 instruction bytes and 102 instructions in three complete bodies.
The bodies contain no alignment gaps, data, or original structured-exception registration.
The new source adds no exception frame or handler.
The actual DLL startup caller at `0x10017C2F` supplies the process and thread lifecycle calls.
That caller remains outside this batch.

Thread startup initializes the actual native locks before it allocates a TLS slot.
It stores the slot index in the canonical owner at `0x1002CE88`.
It allocates one 116-byte thread record through actual native calloc.
It reads the current canonical index again for `TlsSetValue`, then calls the actual thread initializer.
It stores the invalid thread handle at offset four before it stores the current thread identifier at offset zero.
The handle update retains the original volatile four-byte read, OR operation, and write.
Each failure returns zero without freeing the record, slot, or initialized locks.

Thread teardown destroys the actual locks before it captures the TLS index once.
If that captured index is valid, it calls `TlsFree` and sets the canonical index to the original invalid value.
That update retains the original post-call volatile four-byte read, OR operation, and write.
It ignores the API result, as the original does.
The source does not add cleanup retries or error handling.

Thread-record release returns immediately if its captured TLS index is invalid, even with a nonnull record argument.
If the argument is null, it obtains the record through `TlsGetValue` with that captured index.
It conditionally frees pointers at offsets `0x24`, `0x28`, `0x30`, `0x38`, `0x40`, and `0x44`, in that order.
Each volatile pointer load occurs after the prior release and retains the original four-byte width.
It does not clear those fields or add pointer validation.

The pointer at offset `0x50` is exempt only when it equals the actual exception-action table at `0x1002F708`.
Other values, including null, reach actual native CRT free.
The record itself then reaches the same native free function.
The final `TlsSetValue` call reloads the current canonical index after all native releases.
A null record still reaches that final slot-clear call.

This batch adds zero data bytes and zero data relocations.
The data proof compares the existing four-byte TLS initializer and writable 120-byte exception-action table with the original raw bytes.
The original table-size and record-count owners prove ten twelve-byte records.
The source reuses the existing lock, native calloc, thread initializer, and native free owners.
It does not substitute a read-only table or a host CRT provider.

The current-object proof checks three C-declaration ABIs, all canonical operand bindings, and five original native API import identities.
Twenty-seven raw instruction anchors and ordered source checks cover allocation, failure, index capture, field order, table exclusion, and release order.
Decoded current Debug instructions retain the actual private buffer-release helper.
Decoded current Release instructions inline all six original conditional release sequences and retain the final canonical-index reload.
These checks do not claim compiled opcode identity or runtime graph equivalence.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-tls-startup`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All three checks pass against current primary Debug and Release objects.
The higher-level DLL graph still needs actual command-line, environment, argument, initializer, and termination closure.
No TLS, heap, descriptor-startup, stream-startup, or original-module fixture runs.
At this checkpoint, the native move paths remained unchanged and unexecuted.

## Native DLL startup control recovery

This batch adds eight actual RTS startup-control bodies in readable C++.
The physics count becomes 283 bodies: 152 main-image bodies and 131 RTS bodies.
The full DLL startup graph remains unresolved and unexecuted.
The source does not replace the original CRT entry, callback tables, environment, argument parser, or native allocation providers.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| `_CRT_INIT` | `0x10017C2F` | 217 | 57 |
| `__crtGetEnvironmentStringsA` | `0x1001C48B` | 306 | 132 |
| `_setenvp` | `0x1001C185` | 185 | 71 |
| `_setargv` | `0x1001C23E` | 153 | 62 |
| `parse_cmdline` | `0x1001C2D7` | 436 | 187 |
| `_cinit` | `0x10018C63` | 45 | 12 |
| `_cexit` | `0x10018CB2` | 15 | 6 |
| `__initmbctable` | `0x10021A15` | 28 | 7 |

The complete original-span proof covers 1,385 instruction bytes and 534 instructions.
These eight bodies contain no gaps, embedded data, or structured-exception registration.
The readable source adds no exception frame or handler.
The actual `_CRT_INIT` ABI removes twelve argument bytes from the stack.
Its module and reserved arguments remain unused, as the original does.

Process attachment retains the actual version query, heap initialization, version-field writes, and TLS initialization order.
The minor-version read retains its original byte width.
The version shift and attachment-count updates retain their original four-byte read-modify-write accesses.
Heap failure returns zero without new cleanup.
TLS failure destroys only the heap before it returns zero.

Successful attachment retains command-line capture, environment copying, descriptor initialization, argument setup, environment setup, and callback initialization, in that order.
Only then does it increase the actual attachment count.
Process detachment retains the signed nonpositive-count return and actual conditional callable exit.
It destroys descriptors, TLS locks and slot, then the heap.
Thread detachment calls actual thread-record release with a null argument.
Other reasons return one without new initialization.

The environment-copy helper retains its first successful Unicode or narrow API selection and the original cached values zero, one, and two.
An unknown cached value returns null.
The Unicode path scans actual two-byte characters and retains the signed character-count calculation.
Both conversion calls use the original zero codepage and zero flags.
Allocation and conversion failures retain their actual native free and environment-release paths.
The narrow path calls the genuine unresolved native copy body at `0x1001B3F0`, not a host copy function.

Environment setup retains both scans, native length calls, and exclusion of entries that start with an equals sign.
The pointer-count allocation retains original 32-bit overflow behavior.
Each copied entry uses actual native allocation and string copy.
The producer frees the canonical environment block, clears that pointer, writes the final null entry, then sets the original ready flag.
It does not add a null-block guard, partial-allocation cleanup, or a new fatal-return check.
The original null-block failure path remains unexecuted.

Argument setup retains the actual 260-byte module-name buffer and a null module argument for `GetModuleFileNameA`.
It does not create a substitute module handle.
The command-line fallback and both original parser passes remain intact.
The combined allocation retains the original four-byte pointer elements, 32-bit size arithmetic, error-eight fatal call, and final argument count.
No host argument parser or replacement `argv` fixture enters this batch.

The parser retains its separate program-name path, whitespace rules, quote state, backslash parity, doubled quotes, and actual multibyte-table lookups.
The quote state persists across arguments.
Byte loads and stores retain their original order around possible aliases.
Counter increments retain unsigned four-byte wraparound.
Zero terminators and the final null pointer retain their original volatile read-modify-write accesses.

The quoted program-name count pass retains the original lead-byte behavior.
That path counts an extra byte but advances past the lead byte only when an output buffer exists.
The source does not normalize the count pass to the copy pass.
The actual classifier owner at `0x10059120` contains 257 bytes, and each character lookup uses its original offset of one.
Static producer bytes at `0x10021858` prove sixty-four four-byte clears and one final byte clear.
No guessed classification table replaces this owner.

The original C++ initializer range is `0x1002B000` through `0x1002B0DC`, with the end address excluded.
Its complete 220-byte owner contains one null entry and fifty-four actual game callbacks.
The original CRT initializer range is `0x1002B0E0` through `0x1002B0F0`, with the end address excluded.
Its sixteen-byte owner contains null, actual onexit initialization, actual stream initialization, and actual multibyte initialization.
The floating-point callback owner at `0x1002C5E8` retains its actual target `0x10016BFF`.
No callback table becomes empty or shorter to hide unresolved dependencies.

Callback initialization calls the actual floating-point pointer, then both complete original ranges through canonical `_initterm`.
Callable exit retains actual `_doexit(0, 0, 1)`.
Multibyte initialization calls the genuine backend at `0x1002162D` with minus three, ignores its result, then sets the ready flag.
The native copy, multibyte backend, floating-point setup, onexit initialization, and game callbacks remain genuine unresolved providers.
This batch does not claim complete startup closure or a runnable native DLL graph.

The data proof covers 813 new owner bytes and fifty-eight actual pointer relocations.
Sixteen original zero or loader-zero owners contain 573 bytes.
The two initializer tables and floating-point pointer contain 240 bytes.
The proof checks complete raw table bounds, every original target, and each compiled pointer relocation with its actual zero addend.
Existing heap, TLS, stream, exit, and onexit owners remain canonical.

The current-object proof checks all eight original ABIs, actual state bindings, and eight original `KERNEL32.dll` API identities.
Seventy raw instruction anchors and ordered source checks cover the complete control, environment, and parser paths.
Compiled evidence checks the actual twelve-byte stack cleanup, initializer-range end addends sixteen and 220, and both parser call sites.
Debug retains four classifier branch bindings with the original offset of one.
Release merges two classifier branches but retains three actual offset-one bindings, byte rereads, and zero-update reads.
These checks do not claim compiled opcode identity or runtime graph equivalence.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-crt-startup`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All three checks pass against current primary Debug and Release objects.
No native startup, environment, argument, heap, or original-DLL fixture runs.
At this checkpoint, the native move paths remained unchanged and unexecuted.

## Native multibyte and onexit startup recovery

This batch adds six actual RTS startup dependencies in readable C++.
The physics count becomes 289 bodies: 152 main-image bodies and 137 RTS bodies.
The source closes the original multibyte producer and onexit initialization behind the recovered CRT startup tables.
The full native DLL startup graph remains unresolved and unexecuted.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| `__onexitinit` | `0x100167CB` | 47 | 14 |
| `_setmbcp` | `0x1002162D` | 429 | 143 |
| `GetCodePage` | `0x100217DA` | 74 | 15 |
| `CPtoLCID` | `0x10021824` | 51 | 19 |
| `setSBCS` | `0x10021857` | 41 | 17 |
| `setSBUpLow` | `0x10021880` | 389 | 124 |

The complete original-span proof covers 1,031 instruction bytes and 332 instructions.
These six bodies contain no alignment gaps, embedded data, or structured-exception registration.
The readable source adds no exception frame or handler.
The two original native API tails remain ordinary calls with the same calling convention and results.
The source does not substitute a host codepage, locale, case table, or exit-callback provider.

Onexit initialization allocates the actual 128-byte block through native CRT malloc.
It stores that pointer in the existing canonical begin owner before it checks for allocation failure.
The error-twenty-four path retains its actual fatal call and subsequent begin-pointer reload.
The first callback entry retains its original four-byte zero read-modify-write.
The end pointer then receives the current canonical begin pointer.
No allocation, fatal, or callback fixture runs.

Codepage selection first clears the original default flag with a four-byte read-modify-write.
Minus two selects the native OEM codepage, and minus three selects the native ANSI codepage.
Minus four reads the existing canonical locale-codepage owner.
Each of these choices sets the original default flag to one.
Other arguments retain their original 32-bit value.
No guessed locale or codepage replaces an API result.

The multibyte producer acquires actual lock twenty-five before it selects a codepage.
An unchanged codepage returns zero without a new classification or case-map reset.
Every return releases that same native lock.
The source retains the original five-record search, forty-eight-byte stride, and excluded end address at `0x1002F888`.
Each record contains a codepage, three four-byte information fields, and four eight-byte range groups.

Known codepages retain all original range-pair reads, range flags, and byte-sized OR updates at classification offset one.
The producer clears exactly sixty-four four-byte classification words and the final byte.
It sets the actual multibyte state and codepage before it obtains the original locale identifier.
The information-field transfer retains two four-byte writes, the locale-identifier write, then the final four-byte write.
Volatile source and target views preserve that original transfer order.
No record, flag, or range becomes shorter to hide a dependency.

Unknown codepages retain the actual `GetCPInfo` call and its comparison with exactly one.
Successful probes retain the real `CPINFO` size of twenty bytes and lead-byte offset six.
The source preserves the single-byte and multibyte branches, original lead-byte ranges, and trailing-byte flags for character values one through 254.
Failed explicit probes return minus one without new state cleanup.
Failed default probes retain the original single-byte reset and case-map rebuild.
The single-byte reset does not clear the separate case-map owner.

Case-map setup retains the actual 256-byte input, lower, and upper arrays and the 256-element two-byte classification array.
The original local payload also includes the twenty-byte `CPINFO` record.
Lead-byte substitution retains four-byte space writes followed by the original trailing byte writes.
The three calls use the existing native string-type and mapping wrappers with their original codepage, locale, flags, counts, and order.
The source ignores all three results, as the original does.
It does not initialize partial local arrays or add failure checks.

The successful probe path retains two-byte classification reads, original byte flags, and byte case-map results.
The failed probe path retains the original ASCII upper-case and lower-case ranges.
Unclassified characters retain the original byte-sized zero read-modify-write.
No host case conversion or fabricated classification table enters this batch.
The native API and partial-local failure paths remain unexecuted.

The data proof covers 528 new owner bytes with zero pointer relocations.
Six actual zero or loader-zero owners contain 284 bytes.
The four writable range flags at `0x1002F790` and five complete writable records at `0x1002F798` contain 244 raw bytes.
The record codepages remain 932, 936, 949, 950, and 1361.
The source reuses the canonical 257-byte classifier, four-byte locale codepage, and eight bytes of onexit pointer state.
It does not duplicate these existing owners.

The current-object proof checks six C-declaration ABIs and all actual native state and provider bindings.
Three original `KERNEL32.dll` import identities prove `GetCPInfo`, `GetACP`, and `GetOEMCP`.
Fifty-eight raw instruction anchors and ordered source checks cover selectors, records, ranges, resets, locks, partial locals, and onexit state.
Decoded Debug and Release evidence checks the 48-byte record stride, complete classification clear, information-field write order, and onexit zero-update read.
Compiled record operands retain the actual codepage, information-field, and range offsets.
These checks do not claim compiled opcode identity or runtime graph equivalence.

The local checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1` in `.local/physics/rts-native-multibyte`.
The compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All three checks pass against current primary Debug and Release objects.
Floating-point setup, native copy, and fifty-four game initializer callbacks remain genuine unresolved providers.
No native DLL startup, codepage, locale, heap, onexit, or original-module fixture runs.
At this checkpoint, the native move paths remained unchanged and unexecuted.

## Native copy and floating-point startup recovery

This batch adds eleven actual RTS bodies.
The physics count becomes 300 bodies: 152 main-image bodies and 148 RTS bodies.
The source closes native copy and the floating-point startup, processor probe, control-word mapping, and initial trap bodies.
The five real conversion providers and fifty-four game callbacks remain unresolved.
The full native DLL startup graph remains unexecuted.

| Recovered entry | Original address | Instruction bytes | Original instructions |
|---|---|---:|---:|
| Native copy | `0x1001B3F0` | 664 | 231 |
| Floating-point startup | `0x10016BFF` | 23 | 6 |
| Install conversion vectors | `0x10016C17` | 56 | 8 |
| Processor-feature lookup | `0x10019EF0` | 41 | 13 |
| FDIV hardware probe | `0x10019EB2` | 62 | 24 |
| Default precision update | `0x10019EA0` | 18 | 6 |
| `_controlfp` | `0x1001EBEB` | 22 | 8 |
| `_control87` | `0x1001EBB6` | 53 | 24 |
| `_abstract_cw` | `0x1001EC2C` | 146 | 58 |
| `_hw_cw` | `0x1001ECBE` | 137 | 53 |
| `__fptrap` | `0x1001F6D5` | 9 | 4 |

The complete original-span proof covers 1,231 instruction bytes and 435 instructions.
The physical spans contain 1,388 bytes.
Native copy contains 120 inline-table bytes and 37 alignment bytes in addition to its 664 instruction bytes.
All ten floating-point bodies contain only their 567 instruction bytes.
No selected body contains an original structured-exception frame.
The source adds no exception handler.

Native copy remains ordinary readable C++ with volatile byte and four-byte accesses.
Its unsigned 32-bit address arithmetic retains the original overlap test and wraparound.
The source retains forward and backward alignment paths, the eight-word threshold, unrolled small-word paths, and byte-tail order.
It does not use a host copy provider.
The original destination pointer remains the return value.

The inline-table proof precedes the source branch implementation.
It compares all thirty original pointers in six complete tables and requires each target to be an actual instruction entry.
The forward narrow path retains evidence for subtraction by four and the original biased base at `0x1001B548`.
The backward small-word path retains evidence for word-count negation and its biased base at `0x1001B680`.
Unsigned 32-bit indexing reaches the original table entries without a corrected base or clipped table.
The physical proof also compares all twenty alignment spans byte for byte.

The copy ABI requires a clear direction flag, or DF, at entry on Windows x86.
The forward and short backward paths do not change DF.
The completed backward path with eight or more words retains an explicit `CLD` instruction.
The source does not add an entry or unconditional `CLD`.
Non-ABI entries and faults during the original `STD` and repeated-copy sequence are outside the proven equivalence.
At this checkpoint, the older native move body at `0x1001F3A0` remained unchanged and unexecuted.

The own-buffer check covers 66,564 overlap, alignment, length, guard-byte, return-pointer, and DF cases plus null-zero input.
Lengths range from zero through 128, with four source alignments and displacements from minus sixty-four through sixty-four.
Only the expected fixture buffer uses host `memmove`.
The actual fixture buffer uses the new compiled native copy body.
The fixture does not call a native heap, module initializer, or original DLL.

Floating-point startup retains the actual vector installation, processor-feature result store, precision update, and final non-waiting exception clear.
Its complete writable vector owner contains six four-byte fields at `0x1002C848`.
All six original initial pointers target actual `__fptrap` at `0x1001F6D5`.
That trap retains the actual native error-two fatal call.
No fabricated callback replaces a slot.

The installer retains crop, conversion, assignment, forced decimal point, sign check, and repeated conversion slots.
It preserves the original write order, including the crop slot before the first conversion slot.
That startup batch leaves all five real provider entry addresses as genuine unresolved declarations.
The conversion slots use a void C-declaration function with five stack arguments.
The original caller at `0x10018803` removes twenty argument bytes and uses the output buffer, not a returned EAX value.
The source does not infer a pointer-return contract from incidental EAX contents.

The processor query retains `GetModuleHandleA`, the original `KERNEL32` name, and the actual `IsProcessorFeaturePresent` symbol.
The dynamic query uses the native calling convention and feature zero.
Its integer result remains unchanged.
Missing module or symbol results reach the actual hardware probe.
No host CPU model or guessed processor flag enters this batch.

The hardware probe retains the original double constants, local stores, and extended-precision x87 division, multiplication, and reverse subtraction.
Its final double store, x87 comparison, status-word read, and flag-based return remain intact.
Control-word operations retain the waiting two-byte x87 read and actual two-byte hardware write.
Readable integer code preserves every exception, rounding, precision, and infinity-control field mapping, including reserved precision behavior.
The original `_controlfp` mask still excludes denormal-mask updates.
The default precision wrapper changes only the original precision mask.

Small inline-assembly blocks are necessary for these x87 effects and the completed backward-copy `CLD`.
They do not replace readable integer, pointer, or callback control code.
No host floating-point CRT, SSE arithmetic substitute, reset, or exception model enters the production source.
No processor probe, floating-point startup, trap, or conversion fixture runs.
These native state and failure paths remain unexecuted.

The data proof covers 87 new owner bytes and six actual pointer relocations.
The complete vector table contains twenty-four bytes, and the original loader-zero processor flag contains four bytes.
Three raw double constants contain twenty-four bytes, and the exact API and library names contain thirty-five bytes.
The source reuses the existing canonical startup pointer and actual native fatal provider.
The native copy body adds no state owner or native import.

The local copy checks are `check-original.ps1` and `check-readable.ps1` in `.local/physics/rts-native-copy`.
The floating-point checks also include `check-data.ps1` in `.local/physics/rts-native-floating-startup`.
Compiled-object checks default to `build/nr2003_recovered.dir/Debug`.
All checks pass against current primary Debug and Release objects after the conversion-signature correction.
Decoded evidence checks the actual x87 arithmetic and control-word instructions, complete typed vector offsets, and completed-copy `CLD`.
These checks do not claim compiled opcode identity or full native runtime graph equivalence.

The shared Debug own-source checks pass with the new bounded copy fixture after the original-DLL import gate.
Original-DLL import checks and all six linked SafeSEH entries pass.
No original executable, DLL, asset, or native startup graph runs.

## Native floating conversion front and vector closure

This batch defines eighteen complete native bodies in `rts.dll`.
The physics total is 318 bodies: 152 main-image bodies and 166 native RTS bodies.
The five conversion-vector providers now have actual readable definitions.
Four larger native conversion backends remain genuine forward dependencies.
This batch does not make the native formatter or startup graph runnable.

| Body | Original address | Instruction bytes | Instructions |
| --- | --- | --- | --- |
| `_cfltcvt`, void dispatcher | `0x1001A2C9` | 81 | 29 |
| `_cropzeros` | `0x10019F73` | 78 | 38 |
| `_fassign` | `0x10019FD9` | 62 | 29 |
| `_forcdecpt` | `0x10019F19` | 90 | 37 |
| `_positive` | `0x10019FC1` | 24 | 11 |
| Native `tolower` wrapper | `0x10017968` | 111 | 44 |
| Exponent format front | `0x1001A017` | 97 | 42 |
| Fixed format front | `0x1001A13A` | 85 | 37 |
| General format front | `0x1001A236` | 147 | 66 |
| Exponent format tail | `0x1001A078` | 194 | 91 |
| Fixed format tail | `0x1001A18F` | 167 | 73 |
| String insertion | `0x1001A31A` | 37 | 18 |
| Digit rounding | `0x1001F210` | 119 | 57 |
| Decimal-digit producer front | `0x1001F287` | 92 | 41 |
| Double parser front | `0x1001F188` | 45 | 21 |
| Float parser front | `0x1001F1E3` | 45 | 21 |
| Double descriptor wrapper | `0x1001F0E2` | 22 | 6 |
| Float descriptor wrapper | `0x1001F0F8` | 22 | 6 |

The proof covers 1,518 instruction bytes and 667 instructions across eighteen unique body owners.
The physical spans also contain 1,518 bytes, with no alignment gap or inline table.
Raw PE bytes, Ghidra instruction boundaries, and independent LLVM instruction boundaries agree throughout every span.
No selected body contains a native structured-exception frame.
The readable source adds no exception handler.

The formatter fronts keep the original 24-byte digit scratch area and sixteen-byte result record.
The digit producer keeps its twelve-byte temporary slot and twenty-eight-byte decimal result.
The outgoing native extended argument reserves twelve stack bytes but copies only ten initialized bytes.
Debug copies four, four, and two bytes; Release copies eight and two bytes without writing the final two bytes.
The source does not initialize the temporary slot, decimal record, or parser output before its actual native producer.
Static layout checks preserve every record extent and accessed field offset.

The digit result retains its status store, signed byte read, sign store, signed word read, and decimal-point store.
The actual native string copy precedes the final digit-pointer store.
Volatile result views preserve this read and write order in both compiled configurations.
Parser fronts pass their own by-value string parameter object as the output end pointer.
Both parser fronts return the genuine descriptor-wrapper status in EAX; assignment ignores that result.
Release inlines the wrappers but retains their distinct archive definitions, actual descriptors, backend calls, and unchanged status return.

The format dispatcher retains separate exponent, fixed, and default-general branches.
Its five-argument conversion contract remains void.
Readable integer code retains signed precision tests, wrapping exponent arithmetic, carry handling, and original negative-count behavior.
The general format path retains the byte operation before the old terminator after a rounding carry.
Exponent output retains the complete six-byte template and the original three decimal exponent digits.
No host formatter, parser, floating conversion, or locale provider replaces an original call.

Forced-decimal insertion keeps signed-byte character arguments and the original low-byte classification-table read.
It calls the actual lowercase wrapper, not the uppercase wrapper.
The source retains the byte read after each shifting store.
Zero cropping captures the decimal byte before its first string read and retains the original duplicate reads and tail-copy order.
Volatile byte operations retain the original read-modify-write zeroing and increment operations.
No buffer validation, count clamp, or corrected string operation changes these bodies.

Small inline x87 blocks retain each front's double load and store before its native digit call.
The positive predicate keeps its x87 comparison and non-waiting status read.
It accepts both signed zeros and rejects unordered comparisons.
No host comparison or SSE arithmetic replaces these effects.
The lowercase wrapper reuses actual locale state, reader and writer counters, lock nineteen, and native interlocked imports.
Original IAT evidence identifies both imports as `KERNEL32.dll` functions.

The new data proof covers five complete owners and 66 bytes.
The writable decimal-point DWORD at `0x1002C840` starts at `0x2E`.
The readonly double zero at `0x100255F0` contains eight bytes, and the exponent template at `0x100255F8` contains six bytes.
The double descriptor at `0x1002EF60` and float descriptor at `0x1002EF78` each contain six actual signed DWORD fields.
All original bytes and section permissions are proven before the definitions.
The canonical six-slot conversion vector remains unchanged and binds all five real providers.

String insertion and digit rounding still call the original native move body at `0x1001F3A0`.
Its biased dispatch bases remain original. The later range proof shows that both select complete tables.
The source does not redirect either call to the newer recovered copy body.
The real backends at `0x1001F2E3`, `0x10022750`, `0x10022243`, and `0x1001EF76` remain unresolved.
This batch does not run a formatter, numeric parser, native floating startup, or memory-move graph.
No fabricated table, callback, or converter closes that graph.

The separate own-source check runs twelve guarded ordinary-string zero-cropping cases.
Literal expected outputs cover absent decimals, decimal-only endings, zero and nonzero tails, both exponent cases, and another decimal byte.
The check compares all forty-eight buffer bytes, including guards and untouched bytes after the new terminator.
It saves and restores the actual decimal-point DWORD and checks that cropping does not change it.
It calls no formatter, parser, native backend, or original module.
The check adds no recovered-body count.

The local proof directory is `.local/physics/rts-native-float-conversion`.
Its checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1`.
Compiled checks default to the primary Debug directory; `-ObjectDirectory build/nr2003_recovered.dir/Release` selects primary Release objects.
All checks pass in both configurations after the parser-return and narrow-read-order corrections.
Current object evidence covers all actual original address bindings, native imports, public calling conventions, packing, and critical access sequences.
These checks do not claim identical compiled opcodes or full native runtime equivalence.

The shared archive gate finds each of the eighteen body owners and five complete data owners exactly once in Debug and Release.

The shared Debug recovery and pixel checks pass after the original-DLL import gates, including all twelve new crop cases.
All six linked SafeSEH entries pass.
No original executable, DLL, asset, or native startup graph runs.

## Native binary conversion and IEEE packing closure

This batch defines ten complete native bodies in `rts.dll`.
The physics total is 328 bodies: 152 main-image bodies and 176 native RTS bodies.
It closes the double-to-extended backend and the extended-to-IEEE backend with all their actual direct helpers.
The decimal-digit producer and string parser remain genuine forward dependencies.
The batch adds no state owner, native import, or exception handler.

| Body | Original address | Instruction bytes | Instructions |
| --- | --- | --- | --- |
| Double bits to ten-byte extended value | `0x1001F2E3` | 182 | 70 |
| Twelve-byte extended value to IEEE bits | `0x1001EF76` | 364 | 138 |
| Fraction rounding | `0x1001EE1B` | 140 | 71 |
| Forward three-word copy | `0x1001EEA7` | 27 | 13 |
| Three-word clear | `0x1001EEC2` | 12 | 8 |
| Three-word zero predicate | `0x1001EECE` | 27 | 13 |
| Two-pass fraction shift | `0x1001EEE9` | 141 | 64 |
| Discarded-bit zero predicate | `0x1001ED7C` | 73 | 36 |
| Fraction increment with carry | `0x1001EDC5` | 86 | 43 |
| Actual unsigned add-with-carry provider | `0x100220A2` | 33 | 15 |

The complete proof covers 1,085 instruction bytes and 471 instructions across ten unique body owners.
The physical spans contain the same 1,085 bytes, with no alignment gap or inline data.
Every raw byte and instruction boundary agrees between the original PE, Ghidra, and independent LLVM decoding.
Every original direct call reaches an actual body in this batch.
No selected body contains a native import operand, floating-point instruction, or structured-exception frame.

Double conversion reads the original sign word, high fraction DWORD, and low fraction DWORD in that order.
It retains separate zero, subnormal, normal, and special-exponent branches.
The original zero branch writes high DWORD, low DWORD, and exponent word without preserving the sign of negative zero.
The normalization loop retains its low-word read, low-word store, high-word store, and wrapping exponent adjustment.
The backend writes exactly ten output bytes and leaves the two-byte temporary padding unchanged.
It uses integer bit operations, not a host floating converter or x87 approximation.

The packer reads twelve-byte input fields with the original two-, four-, four-, and two-byte widths.
It reuses both complete canonical descriptors at `0x1002EF60` and `0x1002EF78`.
Each descriptor still contains its six original signed DWORD fields.
The proof compares all forty-eight canonical bytes, permissions, bounds, and caller bindings.
No copied, reduced, or fabricated descriptor enters this batch.

The packer retains zero, underflow, subnormal, normal, rounding-carry, and overflow paths.
It preserves signed threshold comparisons, masked x86 shifts, wrapping exponent arithmetic, and the original status values.
The overflow path reads the descriptor bias before its maximum exponent.
Separate volatile loads prevent C++ argument evaluation from reversing these original reads.
The fraction flag changes remain byte-width read-modify-write operations.
Double output keeps the high-DWORD store before the low-DWORD store, and float output writes only one DWORD.

The rounding helper retains the original discarded-bit predicate and carry propagation.
An exact midpoint without lower discarded bits does not increment the retained fraction.
This rule does not become a host nearest-even conversion.
The packer maps special extended exponents to its original overflow-infinity result and status one.
This result also applies to NaN inputs.
No standard-library conversion changes these results.

The fraction helpers keep volatile DWORD accesses, forward copy order, and both passes of the original right shift.
The carry helper compares the wrapped sum against both original operands before its output store.
The increment helper returns the actual final carry rather than an invented void result.
Signed division and masked variable shifts retain the original behavior without count validation or clamping.
The original repeated clear requires the normal Windows x86 clear-direction-flag ABI.
Non-ABI entries and fault timing during original repeated instructions remain outside the proven equivalence.

The separate own-source check uses twelve literal double-bit patterns and seventeen extended records with both actual descriptors.
The thirty-four packed-output calls cover signed zero, normal and subnormal values, underflow, overflow, NaN, midpoint rounding, and carry.
Guards cover input records, output buffers, untouched float-output bytes, and ten-byte output padding.
Additional assertions cover carry, word shifting, rounding overflow, zero detection, clear, and forward overlapping copy.
The expected outputs are independent hexadecimal literals, not host conversion results or fabricated providers.
These integer-only functions do not touch x87 state.

The isolated own-source check passes after its original-DLL import inspection.
It calls no original DLL, formatter, numeric string parser, TLS provider, or native startup graph.
The decimal backends at `0x10022750` and `0x10022243` remain unresolved.
At this checkpoint, the move at `0x1001F3A0` and its biased dispatch bases remained unchanged and unexecuted.
No new caller redirects that move to another provider.

The local proof directory is `.local/physics/rts-native-numeric-backends`.
Its checks are `check-original.ps1`, `check-readable.ps1`, and `check-data.ps1`.
Compiled checks default to the primary Debug directory and accept the primary Release directory through `-ObjectDirectory`.
The compiled proof covers all ten C-declaration signatures, real caller bindings, narrow accesses, store order, and Release helper inlining.
Distinct archive definitions remain actual body owners when Release inlines a helper call.
The proof does not claim identical compiled opcodes or an executable native formatter graph.

All original, readable-code, and canonical-data proofs pass against the final primary Debug and Release objects.
The compiled proof includes the corrected bias-before-maximum descriptor read order and actual inlined helper operations.
The shared Debug recovery and pixel checks pass with the new binary fixture after the original-DLL import gates.
All six linked SafeSEH entries pass.
No original executable, DLL, asset, or native startup graph runs.

### Native decimal word dependencies

Four additional RTS bodies supply genuine dependencies for the remaining decimal backends.
They contain 384 instruction bytes and 156 instructions.
The batch adds no data owner, import, power table, or native startup path.

| Original address | Bytes | Recovered body |
| --- | ---: | --- |
| `0x100220C3` | 94 | `rts_add12_100220c3` |
| `0x10022121` | 46 | `rts_shl12_10022121` |
| `0x1002214F` | 45 | `rts_shr12_1002214f` |
| `0x1002217C` | 199 | `rts_digits12_1002217c` |

These decimal helpers use low-first DWORD order, unlike the binary fraction helpers.
The addition body calls the existing canonical carry helper at `0x100220A2`.
It reloads each source word after earlier destination writes.
Exact aliasing and partial overlap therefore retain the original results, not a host integer-addition replacement.
The shift bodies keep the original DWORD access order and wrapped carries.

The digit body multiplies the accumulated integer by ten through three shifts and two additions.
Each signed input byte enters the low DWORD only.
The normalization keeps the original wrapping exponent changes and final WORD store at offset ten.
Zero accumulated input retains the original nonterminating normalization loop.
No new count clamp, zero guard, decimal parser, or host floating converter changes this behavior.

The guarded-buffer check covers ten shift calls, carry overflow, exact aliasing, partial overlap, and nine nonzero digit records.
Its expected results are hexadecimal literals, not host floating conversions or fabricated providers.
Input guards, input contents, and both output guards remain unchanged.
The isolated own-source Debug check passes after the original-DLL import gate.
It does not run zero normalization or either remaining native decimal backend.

The private evidence directory is `.local/physics/rts-native-decimal-words`.
Its `check.ps1` compares every original instruction boundary with Ghidra, LLVM, and the original PE bytes.
The current Debug and Release checks pass against the primary objects and archives.
They cover actual C-declaration signatures, canonical carry bindings, signed byte loads, and the final narrow exponent store.
The Release check also covers the original access order and actual inlined shift and addition operations.
All four distinct archive bodies remain present when Release inlines their callers.

The decimal formatter at `0x10022750` and string parser at `0x10022243` remain unresolved.

### Native decimal multiplier and power tables

Two more RTS bodies close the shared decimal scale dependencies.
The formatter and string parser remain unresolved.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x10023A6C` | `rts_multiply12_10023a6c` | 544 |
| `0x10023C8C` | `rts_scale10_10023c8c` | 124 |

The multiplier uses integer arithmetic on the native 12-byte extended format.
It retains the five upper convolution diagonals, the native normalization, and the sticky bit during underflow.
Its rounding condition includes the exact midpoint and low-bit rule.
The original overflow path produces the signed infinity record, including for nonfinite inputs.
The source preserves the final WORD, DWORD, DWORD, WORD access widths and write order.
It calls the existing carry and decimal shift helpers.

The scale function reads the complete native tables at `0x1002FA30` and `0x1002FB90`.
Each writable table contains 29 records of 12 bytes, for 696 bytes in total.
Four groups contain seven powers each. The last record supplies the power of 4096.

The base-eight exponent loop advances 84 bytes per group.
The parser accepts scale exponents from -5200 through 5200.
Its reachable indices cover all 29 records, including the final record.

The formatter derives its exponent with the original linear integer expression.
Its endpoints produce scale exponents from -4933 through 4932.
Both callers therefore fit the complete tables. The scale function adds no new range guard.
A factor with a low WORD of at least `0x8000` uses a local copy and decrements its DWORD at offset two.
This equality case comes from the original unsigned branch, not the decompiler expression.
An exponent of zero returns before the optional low-WORD clear.

The focused buffer check covers 13 literal products, exact self-aliasing, and every table record with both low-WORD modes.
It also covers the zero-exponent no-op, low-WORD clear, mixed exponent, and both accepted exponent limits.
The check uses ordinary guarded buffers and the actual recovered integer bodies.
It does not call a host floating converter or run the unresolved decimal formatter or parser.

Private evidence remains in `.local/physics/rts-native-decimal-words` and `.local/physics/rts-native-numeric-backends`.
The scale check compares all 668 original instruction bytes at 229 Ghidra and LLVM boundaries.
It checks all 696 table bytes, writable permissions, complete reachable indices, current calling conventions, canonical dependencies, and exact-once archive owners.
The current Debug and Release checks pass. The independent Debug buffer check passes after the original-DLL import gate.

This batch raises the physics total to 334, including 182 RTS bodies and 152 main-executable bodies.
At this checkpoint, the move at `0x1001F3A0` remained unchanged and unexecuted.
No original executable, DLL, asset, or native startup graph runs.

### Native decimal formatter and parser closure

Two more RTS bodies supply the actual decimal formatter and string parser.
Their callers now bind to the recovered bodies, not unresolved native providers.
All shared numeric dependencies retain their existing owners.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x10022750` | `rts_ldtoa_10022750` | 659 |
| `0x10022243` | `rts_strgtold12_10022243` | 1185 |

The formatter accepts the actual packed ten-byte extended argument in its twelve-byte stack slot.
It uses the native integer exponent estimate, decimal scaler, multiplier, shifts, and additions.
It retains the maximum of 21 requested digits, the original carry through nines, and the trailing-zero removal.
Negative precision retains the original unchecked buffer access. The focused check does not run that path.
The byte at offset three now has its actual name, `digit_count`, with no layout change.

Four complete readonly strings add 26 data bytes.
They occupy `0x1002609C`, `0x100260A4`, `0x100260AC`, and `0x100260B4` in the original DLL.
The formatter copies `1#QNAN`, `1#INF`, `1#IND`, or `1#SNAN` through the existing canonical string-copy body.
Its original sign, diagnostic choice, decimal point, digit count, and return status remain separate outputs.
No host floating converter supplies these results.

The parser retains all twelve native states and their rollback positions.
It accepts the original four leading whitespace bytes, decimal-point byte, D/E exponent markers, and optional implicit signed exponents.
The source reloads the actual character-table pointer and multibyte width for each classification.
The end-pointer store precedes numeric conversion, as in the original body.
The final output stores retain offsets six, two, ten, and zero with widths four, four, two, and two bytes.

The native digit limit has an unusual rule.
After 25 stored digits, the parser checks digit 24 against five and increments that same digit.
It then discards digit 25. It does not round digit 24 from digit 25.
The source retains this rule, including the value ten that an incremented nine produces.

The output also retains the original wide read across the exponent WORD and two untouched local frame bytes.
Only the low WORD reaches the output.

The focused check makes 109 calls to actual recovered bodies.
It covers 43 parser records through both character-width paths, one alternate decimal point, and 22 formatter records.
Literal expected results cover signed zeros, rollback, default exponents, implicit exponents, exponent limits, digit truncation, rounding, nonfinite values, and binary limits.
The parser checks input contents and guards. The formatter checks output guards and untouched trailing bytes.
The check saves and restores the actual decimal-point and character-width globals.
This buffer check does not call the memory-move body or a native startup provider.

The private `check-providers.ps1` compares 1844 original instruction bytes at all 649 Ghidra and LLVM boundaries.
It checks all twelve original dispatch targets across 48 bytes, all 17 direct calls, and all 26 readonly string bytes.
The current Debug and Release checks cover the actual calling conventions, canonical dependencies, caller bindings, and exact-once archive owners.
The Release check also covers the native digit rule, wide local reads, output widths, locale reads, and signed terminator offset.
Both checks pass. The independent Debug buffer check passes after the original-DLL import gate.

This batch raises the physics total to 336, including 184 RTS bodies and 152 main-executable bodies.
This batch leaves the move at `0x1001F3A0` unchanged and unexecuted.
This batch does not run the larger formatting graph that reaches this move.
No original executable, DLL, asset, or native startup graph runs.

### Native move range correction and extended conversion

The new range proof corrects the earlier unsafe classification of the move at `0x1001F3A0`.
The original operands need no correction or redirection.
All sixteen indexed dispatches reach complete original tables, and all thirty entries target actual instruction boundaries.

The forward short-copy path subtracts four before its carry branch.
Lengths zero through three therefore supply indices from minus four through minus one.
The biased base `0x1001F4F8` then selects `0x1001F4E8` through `0x1001F4F4` with 32-bit wrapped indexing.
The backward small-word path negates word counts zero through seven.
Its biased base `0x1001F630` therefore selects `0x1001F614` through `0x1001F630`.
Neither path reads a table pointer from instruction bytes.

The proof covers the complete 821-byte original move span.
That span contains 664 instruction bytes, 120 inline-table bytes, and 37 padding bytes.
It checks all 231 Ghidra and LLVM instruction boundaries across 21 separate code intervals.
The original copy at `0x1001B3F0` has the same 637 nonrelocation bytes and all 46 matching body-relative address operands.
The two original functions remain distinct recovered bodies.

Readable C++ replaces the earlier MASM move source.
It retains 32-bit address arithmetic, overlap direction, alignment bytes, DWORD access order, short-copy fallthrough, return pointer, and completed backward-copy `CLD`.
It does not call the other copy body or a host memory-move provider.
This translation does not claim the original instruction encoding or retain raw pointer tables as fabricated C++ storage.
The Windows x86 calling convention requires a clear direction flag at entry.
Nonstandard entry states and faults during the original repeated-copy sequence remain outside the proven equivalence.

Two new integer conversion bodies add 182 instruction bytes and 72 instructions.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x1001F10E` | `rts_ld12told_1001f10e` | 122 |
| `0x10022714` | `rts_strgtold_10022714` | 60 |

The packed conversion reads the original WORD, DWORD, DWORD, and WORD inputs in order.
It calls the canonical 96-bit rounder with precision 64 and retains its original midpoint rule.
Its writes retain the high DWORD, exponent WORD, and low DWORD order.
The parser wrapper retains the actual seven-argument parser call and combines the native statuses with bit two.
Both distinct archive owners remain present when Release inlines the packed conversion into its wrapper.
The batch adds no global data owner or native import.

The focused buffer check makes 521 top-level calls.
It covers 449 move calls, thirteen packed conversions, twenty parser-wrapper calls, and thirty-nine full formatter calls.
Move cases cover four alignments, seven overlap displacements, sixteen lengths, null-zero input, complete buffer contents, return pointers, and the direction flag.
The numeric cases use literal expected bits and retain untouched output padding.
The full formatter cases use three x87 precision modes and save and restore the complete x87 state.
They now exercise the actual recovered move through the original formatting callers.

The private evidence directory is `.local/physics/rts-move-closure`.
Its current checks compare complete compiled move code sections, relocation targets, helpers, and compiler tables with the separately proven identical copy algorithm.
They also check the two new bodies, calling conventions, return instructions, canonical dependencies, packed accesses, status combination, and exact-once archive owners.
Debug and Release checks pass. The independent Debug buffer check passes after the original-DLL import gate.
The older heap-helper move check now selects this readable-source proof, not its historical exact-MASM comparison.

The physics total is now 338, including 186 RTS bodies and 152 main-executable bodies.
The native heap, descriptor startup, fatal-message lookup, and original DLL graphs remain unexecuted.

### Native scanner bodies and genuine descriptor boundary

This batch recovers sixteen complete RTS scanner, input, and shared classification bodies.
Their original spans contain 4,178 instruction bytes and 1,494 instructions.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x10016938` | `rts_sscanf_10016938` | 52 |
| `0x10016A3F` | `rts_profile_isspace_10016a3f` | 40 |
| `0x100192F8` | `rts_input_100192f8` | 2,597 |
| `0x10019D1D` | `rts_scan_hex_digit_10019d1d` | 55 |
| `0x10019D54` | `rts_scan_get_10019d54` | 26 |
| `0x10019D6E` | `rts_scan_unget_10019d6e` | 23 |
| `0x10019D85` | `rts_scan_skip_space_10019d85` | 36 |
| `0x1001B0CA` | `rts_filbuf_1001b0ca` | 220 |
| `0x1001E9D8` | `rts_ungetc_1001e9d8` | 110 |
| `0x1001E808` | `rts_mbtowc_1001e808` | 93 |
| `0x1001E865` | `rts_mbtowc_lk_1001e865` | 201 |
| `0x1001A340` | `rts_multiply64_1001a340` | 52 |
| `0x1001E990` | `rts_shift_left_1001e990` | 31 |
| `0x1001B1A6` | `rts_read_1001b1a6` | 101 |
| `0x1001B20B` | `rts_read_lk_1001b20b` | 473 |
| `0x1001CC5B` | `rts_getbuf_1001cc5b` | 68 |

The private evidence directory is `.local/physics/rts-scan`.
The original check compares every instruction byte and boundary with complete Ghidra and LLVM output.
It then maps all 125 actual call, data, and import operands to their main-runtime equivalents.
Every remaining byte matches the corresponding original main-runtime body.
This complete identity supports the readable scanner algorithm already recovered in `src/core`.
The RTS implementations retain separate native owners and dependencies.
The whitespace classifier also supplies the genuine dependency already declared by the profile-name reader.

The complete parser retains integer, floating-point, string, scanset, wide-character, literal, suppression, width, and character-count branches.
It retains `I64`, `h`, `l`, `L`, `w`, `N`, and `F` modifiers.
Floating-point assignment uses the actual volatile dispatch slot at `0x1002C850`.
It does not use a host parser, host converter, replacement callback, or main-runtime function.
The empty-format stack read, missing-bracket unchecked walk, failed string pushback, and native rollback rules remain unchanged.
These unchecked input paths are not new safety guarantees.

The multiply retains its original 52 bytes, `EDX:EAX` result, and sixteen-byte callee stack cleanup.
The shift retains its original 31 bytes and `EDX:EAX` and `CL` register inputs.
A typed shift bridge supplies those registers and adds no recovered body.
Other translated bodies retain their actual typed calling conventions, not a claim of identical generated instructions.
The scanner stores native WORD, DWORD, and low-then-high DWORD integer outputs.
Its character classifiers retain BYTE table reads and signed native width comparisons.

The input bodies retain descriptor locks, native TLS errors, text translation, control-Z handling, and CR/LF lookahead.
They preserve the ignored seek result and the failed multibyte conversion fallback.
Buffer allocation retains the request counter and two-byte stream-local fallback.
These bodies use actual recovered descriptor, heap, locale, and lock providers.
Their native file and allocation paths remain unexecuted.

Three complete data owners add twelve bytes.
The six-byte set at `0x1002C618` and two-byte set at `0x1002C620` retain their original terminators and writable storage.
The request counter at `0x10058BA0` retains its aligned, loader-zero DWORD storage.
The batch adds no clipped descriptor object.

The native fallback descriptor base is `0x1002CD08`.
The refill body reads its flags BYTE at base plus four, or `0x1002CD0C`.
That field is not a separate one-byte object.
The raw initialized bytes and current consumers do not prove the complete fallback object's extent.
The implementation therefore declares the genuine base as an incomplete external byte array and supplies no owner.
The proven 36-byte layout of allocated descriptor entries does not establish this separate object's extent.

Debug and Release checks pass for all sixteen typed owners and all three data owners.
They check canonical calls, actual SDK import signatures, exact math bytes, scanner branches, output widths, and the native sentinel's base-plus-four relocation.
They also check every current object for an invented sentinel owner and confirm exact-once archive ownership.
The direct canonical call targets each have a distinct current archive owner.

The full scanner runtime remains unexecuted because its genuine sentinel dependency remains unresolved.
This direct dependency check does not prove complete startup closure for the existing heap, locale, descriptor-lock, or TLS graphs.
No substitute linker provider, alternate refill body, reduced parser, or scanner fixture bypasses that boundary.
The earlier closed numeric buffer checks remain separate evidence.

The physics total is now 354, including 202 RTS bodies and 152 main-executable bodies.
No original executable, DLL, descriptor startup, or native file graph runs.

### Native exit registration and heap resizing

Six recovered providers add 2,124 original instruction bytes and 748 instructions.
They close the genuine exit-registration dependency already declared by the profile cleanup path.
The original startup callbacks also use this native registration entry.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x1001673B` | `rts_onexit_1001673b` | 126 |
| `0x100167B9` | `rts_register_exit_100167b9` | 18 |
| `0x10018DA1` | `rts_reallocate_10018da1` | 815 |
| `0x100190D0` | `rts_heap_size_100190d0` | 238 |
| `0x1001D6AD` | `rts_resize_small_block_1001d6ad` | 758 |
| `0x1001E3E9` | `rts_resize_old_small_block_1001e3e9` | 169 |

Readable C++ implements the two registration bodies.
The append body retains both heap-size queries, sixteen-byte growth, unsigned capacity comparison, and signed pointer-offset reconstruction.
It retains the native global reload order and volatile callback store.
A null callback still consumes an entry before the wrapper reports minus one.
Allocation failure still unlocks the exit array without an append.

The heap-size and reallocation bodies retain their native structured exception handling (SEH) frames.
The two metadata resize bodies retain the original carry and signed branches, partial writes, and equality-failure result.
Typed C++ functions with literal assembly preserve these four complete original bodies.
The reallocation body calls the actual copy at `0x1001B3F0`, not the separate move at `0x1001F3A0`.
The native heap, lock, allocation, free, and new-handler providers remain canonical.
The code uses the actual `HeapAlloc`, `HeapReAlloc`, and `HeapSize` imports only at their original call sites.

Two complete SEH tables add 48 bytes at `0x10025568` and `0x10025580`.
Each table contains two twelve-byte entries with previous state minus one, a null filter, and an actual handler address.
The native frame producers select only states zero and one after their initial minus-one state.
The existing native SEH consumers use the proven twelve-byte stride and terminate the previous-state chain at minus one.
These producers and consumers prove each complete table's extent without an adjacency assumption.

The reallocation handlers start at `0x10018F24` and `0x10019074`.
The heap-size handlers start at `0x10019137` and `0x100191B2`.
Each entry includes its original register-restore prefix before the shared unlock tail.
The complete prefixes and tails remain within the two parent spans and add no separate recovered count.
No body, cold handler, or table entry is clipped.

The private evidence directory is `.local/physics/rts-onexit`.
The original check covers all 748 instruction boundaries against complete Ghidra output, LLVM decoding, and the original bytes.
It also checks every branch target, all four handler entries, the actual state producers, and both existing SEH consumers.
The current check compares all 1,980 literal-body bytes except 53 fully checked canonical address operands.
It checks every table byte, handler offset, calling convention, return instruction, direct dependency, and exact-once archive owner.

Debug and Release checks pass.
The Release check also covers the readable append body's actual query order, pointer reads, callback store, failure unlock, and wrapper status.
No heap or registration fixture runs, and no original runtime graph runs.
The scanner's genuine incomplete descriptor sentinel remains unchanged and undefined.
The existing profile and startup graphs still contain their other explicit native dependencies.

The physics total is now 360, including 208 RTS bodies and 152 main-executable bodies.

### Shared normalization owner correction

The original normalizer at `0x005F6A70` has one canonical owner in `track_link_math.cpp`.
The graphics vertex visitor now uses this physics owner through a namespace using-declaration.
This declaration adds no adapter, thunk, replacement algorithm, or recovered count.
The correction removes the separate graphics implementation and its two private scalar copies.
The physics count remains 360, including 208 RTS bodies and 152 main-executable bodies.

Both former implementations matched the complete 101-byte original body and all 39 instructions, including thirty x87 instructions.
They used the same stack argument, `void __cdecl(float*)` declaration, comparison mask, fallback writes, and two plain returns.
Their two scalar operands contained the same original bits.
The retained providers are `track_link_constant_006f8b88` in `track_link_data.cpp` and `track_one_006e97d8` in `track_coordinate_data.cpp`.
Their readonly DWORD values are `0x1E3CE508` and `0x3F800000`.

The complete caller audit finds 25 original direct references to this same native function.
Nine current native call sites comprise eight plane-builder calls and one graphics vertex-visitor call.
The two existing focused checks each retain two normalization calls.
Each deleted graphics scalar had one relocation reference, within the deleted duplicate body.
The existing shared one constant has 36 current code references across physics, menus, core logic, and networking.
Other readonly copies in texture and wave sources remain outside this correction.

The private evidence directory is `.local/physics/normalize-owner-audit`.
Its checks compare both original Ghidra exports, complete LLVM bytes, actual scalar storage, calling conventions, caller offsets, and archive ownership.
This is a correction to unique ownership, not an additional recovered function.
Debug and Release checks pass for the single owner and all nine current native call sites.
Both existing buffer checks pass in the shared Debug driver after the original-DLL import gate.
No original executable, DLL, or native startup graph runs.

### Native deferred-profile text loader

Eleven recovered RTS providers add 1,075 original instruction bytes and 480 instructions.
They connect the deferred profile list, text parsing, name validation, and native tokenizer dependencies.
The initialized profile-tree and file-loading paths remain separate recovery work.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x10011070` | `rts_find_deferred_file_10011070` | 41 |
| `0x100110A0` | `rts_find_deferred_section_100110a0` | 75 |
| `0x10011310` | `rts_find_deferred_value_10011310` | 98 |
| `0x100116C0` | `rts_parse_deferred_text_100116c0` | 196 |
| `0x10011870` | `rts_parse_deferred_section_10011870` | 152 |
| `0x100119A0` | `rts_parse_deferred_assignment_100119a0` | 161 |
| `0x10017B04` | `rts_strtok_10017b04` | 164 |
| `0x10017BB0` | `rts_strspn_10017bb0` | 62 |
| `0x10016A67` | `rts_profile_ispunct_10016a67` | 40 |
| `0x10016ABD` | `rts_profile_isprint_10016abd` | 46 |
| `0x10016B19` | `rts_profile_iscntrl_10016b19` | 40 |

The lookup bodies use the existing packed 34-byte profile layout.
They read the signed file identifier at offset four, section pointer at eight, key pointer at twelve, and unaligned next pointer at thirty.
They retain the native ordered comparisons and early stops.
The three classification bodies close the existing name validator's genuine dependencies.
They retain the signed multibyte-width check, unmasked scaled character index, and actual BYTE or WORD table access.

The tokenizer calls the canonical native thread-data provider.
It reads and writes the actual tokenizer cursor at thread-record offset 24.
Its complete local bitmap covers all 256 BYTE values and includes the delimiter terminator.
The span helper retains its separate complete 256-bit local bitmap and excludes the terminator from the accepted set.
No host tokenizer, host span helper, private cursor, or replacement TLS object supplies these operations.
An uninitialized tokenizer cursor retains the original unchecked behavior.

The text parser removes semicolon comments and uses the three original delimiter objects without merging them.
Section and key trimming modifies the caller's buffer before name validation.
The assignment parser passes the untrimmed value after the original equals sign.
The native validation failures and partial buffer changes remain unchanged.
The next token still uses actual thread state, including changes from reentrant callbacks.

The assignment path retains virtual slots `0x0C`, `0x24`, and `0x28` with the native member-call convention.
It reloads the actual object table before each call.
The first mode word retains the matched profile pointer's upper three bytes and the result of the native low-byte zero comparison.
The second call receives the DWORD one, and the final call receives the complete original mode word.
The implementation adds no virtual table, callback provider, or synthetic profile instance.

Three complete writable delimiter owners add eleven bytes at `0x1002BAF8`, `0x1002BAFC`, and `0x1002BB04`.
Their spans contain two, seven, and two bytes, including the original NUL terminators.
The first and continuation newline objects remain distinct writable storage.
No descriptor sentinel, allocator-pool object, or inferred array extent enters this batch.

The private evidence directory is `.local/physics/rts-deferred-loader`.
The original check covers every byte and instruction boundary against complete Ghidra exports, LLVM decoding, and the native image.
It checks all 31 external call and data operands, every internal target, all three strings, and the raw virtual argument instructions.
The current checks cover all eleven typed calling conventions, plain returns, canonical dependencies, existing validator callers, and exact-once archive owners.
They also check the complete writable storage and the readable algorithms' packed fields, branches, and side effects.

Debug and Release checks pass.
The Release check covers BYTE and WORD classifiers, signed list comparisons, local bitmaps, TLS cursor accesses, and destructive trimming.
It also covers all three actual member calls, table reloads, and raw mode-word operations, including the inlined text-parser path.
The C++ translations do not claim identical generated instruction encodings.
The native TLS, tokenizer, profile callback, and full loader graphs remain unexecuted.
The genuine incomplete descriptor sentinel remains unchanged and undefined.

The physics total is now 371, including 219 RTS bodies and 152 main-executable bodies.

### Native initialized-profile text loader

Seven recovered RTS providers add 967 original instruction bytes and 403 instructions.
They connect the existing deferred parser to the initialized profile-tree path.
The existing profile registration and unregistration bodies now use the two actual tree lookups.
The TLS lifecycle providers already exist and receive no additional recovered count.

| Address | Recovered function | Original bytes |
| --- | --- | ---: |
| `0x100110F0` | `rts_find_profile_file_100110f0` | 130 |
| `0x10011180` | `rts_find_profile_section_10011180` | 214 |
| `0x100112A0` | `rts_find_initialized_value_100112a0` | 106 |
| `0x10011790` | `rts_parse_profile_text_10011790` | 216 |
| `0x10011910` | `rts_parse_initialized_section_10011910` | 136 |
| `0x10011A50` | `rts_parse_initialized_assignment_10011a50` | 153 |
| `0x10012250` | `RtsProfileOpaque::section_tree_end_10012250` | 12 |

Five bodies use readable C++.
The dispatcher reads the actual initialization byte and calls the existing deferred parser when that byte is zero.
The initialized path uses the actual file tree, tokenizer, span helper, section lookup, and profile callbacks.
The continuation token still uses native TLS state after each callback.
The source supplies no host tokenizer, callback provider, private cursor, or synthetic tree.

The file lookup retains signed identifier comparisons and both actual tree-provider calls.
It calls the native local-key destructor before it reads the selected payload.
The section lookup retains both nullable-name comparisons and the repeated key-name read.
It captures its selected payload before the native local-key destructor.
The two local keys retain all three original DWORD fields and their original store order.
These twelve-byte local producers add no global data owner or inferred class layout.

The section-end helper retains its native member-call convention and four-byte stack cleanup.
It writes the actual tree pointer plus four into the supplied output pointer.
The existing opaque ABI tag supplies no replacement C++ tree instance.
Section trimming still changes the caller's buffer before name validation.
Its whitespace classification retains the original signed BYTE conversion.

The value lookup and assignment retain two complete native assembly bodies totaling 259 bytes.
The successful lookup returns the value-slot pointer in ECX and the matched profile pointer in EAX.
The assignment changes only CL before it passes the complete first mode word to virtual slot `0x0C`.
The pointer's upper three bytes therefore remain part of the original stack argument.
An ordinary Boolean conversion does not preserve this native register dependency.

The assignment reloads the actual object table before each member call.
It passes the DWORD one to slot `0x24` and the original complete mode word to slot `0x28`.
The literal bodies retain destructive key trimming, validation failures, all three native member calls, and their original stack words.
Neither body uses a substitute callback or table.

Three complete writable delimiter owners add eleven bytes at `0x1002BB06`, `0x1002BB08`, and `0x1002BB10`.
Their spans contain two, seven, and two bytes, including their original terminating zeros.
The first and continuation newline objects remain distinct from each other and from the existing deferred-parser owners.

The existing complete file table at `0x10025420` remains canonical.
The section table at `0x1002541C` remains an unsized unresolved declaration.
The two native local-key destructors also remain genuine unresolved boundaries, without replacement bodies or additional recovered counts.
The existing native file-tree provider also remains unresolved.
Its guarded tree and exit lifecycle remain separate recovery work without inferred storage in this batch.

The private evidence directory is `.local/physics/rts-initialized-loader`.
The original check covers every raw byte and Ghidra instruction boundary against LLVM decoding and the native image.
It checks 25 direct calls, three actual member calls, one deferred tail, and all 32 external call or data operands.
The current check covers complete calling signatures, actual return cleanup, canonical dependencies, distinct writable storage, and unique archive owners.
It also checks all 259 literal-body bytes except six fully checked canonical call operands.

The current checks retain the existing registration and unregistration caller bindings.
They also cover signed tree comparisons, nullable names, cleanup ordering, destructive trimming, and the initialized/deferred dispatcher.
The final shared Debug and Release archives pass these complete original and current checks.
The readable C++ bodies do not claim identical generated instruction encodings.
No native TLS, tokenizer, tree, profile callback, or full loader fixture runs.
The genuine incomplete descriptor sentinel remains unchanged and undefined.

The physics total is now 378, including 226 RTS bodies and 152 main-executable bodies.

## Native profile tree lifecycle

Seventeen complete RTS bodies add 1,041 original bytes.
The physics total is now 395, including 243 RTS bodies and 152 main-executable bodies.
This batch closes the initialized loader's file-tree provider, local-key destructors, and section table.
It does not define the native pool storage owners.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `100024A0` | 19 | Find the leftmost node, with the input in ECX |
| `10010190` | 209 | Destroy a section key and its owned values and nodes |
| `10010270` | 206 | Destroy a file key through actual value deletion callbacks |
| `10010350` | 73 | Initialize and return the guarded file tree |
| `100103A0` | 13 | Clear the file-tree root and count at exit |
| `10011EC0` | 34 | Destroy a section key and apply the deletion flag |
| `10011EF0` | 34 | Destroy a file key and apply the deletion flag |
| `10011FA0` | 25 | Initialize the three-word section key |
| `10011FC0` | 24 | Initialize the five-word section tree |
| `100124D0` | 139 | Delete section-tree nodes recursively |
| `10012560` | 139 | Delete file-tree nodes recursively |
| `100126A0` | 41 | Register section-pool exit cleanup and return its native address |
| `100126D0` | 41 | Register file-pool exit cleanup and return its native address |
| `10012700` | 41 | Register node-pool exit cleanup and return its native address |
| `10012730` | 1 | Return from node-pool exit cleanup |
| `10012740` | 1 | Return from file-pool exit cleanup |
| `10012750` | 1 | Return from section-pool exit cleanup |

All seventeen functions use readable C++.
The native pool exit callbacks contain only `RET`. Their C++ bodies are empty.
The compiler can inline cleanup and traversal operations.
Each actual native function still has one complete, typed archive definition.
The generated instruction encodings need not match the original encodings.

The key destructors capture the tree before they restore the native table pointer.
The section destructor frees each value directly.
The file destructor calls each value's actual table slot zero with the DWORD deletion flag one.
Both destructors visit values before they delete the nodes.
They retain both pool-provider calls before the root free and count decrement.

Volatile field accesses retain native memory widths and ordering.
Cleanup reads the right-child pointer before it clears the left-child pointer.
Recursive cleanup reads its guard before it clears the right-child pointer.
It checks that guard again after exit registration, because registration can change native state.
The source adds no host atomics, extra locks, null guards, or replacement allocator.

Four complete writable owners add 23 bytes.
The file tree at `1004CE58` contains five DWORDs, as written by its complete guarded producer.
Its end-node pointer targets the second word inside that same owner.
The separate file-tree, file-pool, and node-pool guards occupy `1004CE6C`, `10058F35`, and `10058F37`.
The existing section guard at `10058F36` remains canonical.

The complete read-only section table at `1002541C` adds four bytes.
The actual section constructor and key cleanup install this table.
The actual value-deletion consumer uses slot zero, which points to the native section deleting destructor at `10011EC0`.
The existing file table at `10025420` still points to the actual file deleting destructor at `10011EF0`.
No adjacent table or class layout supplies an inferred extent.

The pool addresses `10058EE0`, `10058F00`, and `10058F20` remain undefined, unsized external owners.
Their getters prove the address identities, not their complete storage sizes.
The single-byte native exit callbacks do not prove any pool layout.
This batch adds no one-byte stand-in, guessed 32-byte pool, tree sentinel, or host constructor.

The private evidence directory is `.local/physics/rts-tree-lifecycle`.
The original check covers all 1,041 raw bytes and 374 instruction boundaries against Ghidra, LLVM, and the native image.
It covers 33 direct calls, one virtual call, and all 68 external operands.
Current Debug and Release checks cover complete signatures, return cleanup, table relocations, storage owners, and compiled cleanup ordering.
The earlier initialized-loader check now requires these exact canonical definitions instead of treating them as unresolved boundaries.

Private Debug and Release compilations and static checks pass.
The final shared Debug and Release archives pass the lifecycle and updated initialized-loader checks.
No new runtime fixture is necessary for this bounded static batch.
The native tree, allocator, exit-registration, pool, and profile callback paths remain unrun.
The incomplete descriptor sentinel remains unchanged and undefined.

## Native profile insertion and node allocation

Nine complete RTS bodies add 1,407 original bytes without new data owners.
The physics total is now 404, including 252 RTS bodies and 152 main-executable bodies.
These providers supply the existing profile registration path's node allocation, tree insertion, rotations, and end-node output.
The native memory backend remains a genuine unresolved boundary.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `100027C0` | 43 | Allocate a node and apply the native success result |
| `100027F0` | 16 | Clear the four base-node words and return the input pointer |
| `1000AB10` | 29 | Allocate a profile record through the native memory provider |
| `10011F20` | 57 | Rotate a node to the left |
| `10011F60` | 57 | Rotate a node to the right |
| `10012010` | 573 | Insert a value and restore the tree colors and links |
| `10012260` | 593 | Insert a section with native nullable-name comparisons |
| `100124C0` | 12 | Write the end-node pointer and return the output pointer |
| `10012680` | 27 | Clear the base-node words before it reads and stores the value |

All nine functions use readable C++.
The two insertion bodies contain the same native color and link fixup.
The source shares that fixup in a private C++ function, without another recovered-body count.
It reuses the actual rotation methods where the original insertion bodies inline matching operations.
The compiled code can inline operations without proof-only compiler attributes.

The node allocator clears its local output before it calls `1000C530`.
It checks the complete native result word, not only AL.
It returns null on failure and the actual output pointer on success.
The profile allocator initializes its output word with the requested byte count before the same native memory call.
Both functions retain their actual stack arguments, including the unused native arguments.

The native node allocator ignores ECX and its final two stack arguments.
The insertion callers pass the pool pointer plus `0x14` in ECX.
That address calculation does not prove a pool field or a complete pool size.
The existing pool anchors at `10058EE0`, `10058F00`, and `10058F20` remain undefined and unsized.
This batch adds no pool storage, substitute allocator, or inferred sentinel.

Each insertion requests twenty bytes with the original count argument and the existing native node-name owner.
Allocation failure writes the tree's embedded end-node pointer to the supplied output.
The successful path initializes the node before it captures the value and searches the actual tree.
The search caches the requested name, retains repeated candidate-name reads, and sends equal names to the right.
The section path retains both native null-name tests without an added validation guard.

Volatile DWORD accesses retain the original pointer loads and stores.
Each rotation reloads the moved child after the preceding child-link store.
It reloads the parent after the preceding parent-link store.
The shared fixup retains both mirrored rotation cases, repeated parent reads, and uncle recoloring.
It clears the actual root color before it increments the tree count.
Each insertion writes its output after that count store and returns the supplied output pointer.

The source retains the opaque ABI tag without a replacement C++ tree instance.
The tree and node initialization functions retain their actual ECX input and EAX pointer return.
The node initializer reads the supplied value only after all four base-word stores.
This order preserves an input value that aliases those words.

The private evidence directory is `.local/physics/rts-profile-insertion`.
The original check covers all 1,407 bytes and 500 Ghidra instruction boundaries against LLVM and the native image.
It checks ten direct calls, all twelve external operands, exact return cleanup, and the identical native fixup instruction sequences.
The current check covers complete signatures, canonical dependencies, compiled rotations, insertion paths, and registration caller bindings.
The readable functions do not claim identical generated instruction encodings.

Private Debug and Release compilations and static checks pass.
The final shared Debug and Release archives pass the complete insertion check.
No runtime fixture enters this batch.
The actual heap, tree, pool, locale, and profile callback paths remain unrun.
At this checkpoint, `1000C530` and the three unsized pool owners remain unresolved.

## Native memory allocation and operation dispatch

Five complete RTS bodies add 766 instruction bytes.
The physics total is now 409, including 257 RTS bodies and 152 main-executable bodies.
The profile insertion path now binds the actual allocator at `1000C530`.
Deeper region and block providers remain genuine unresolved functions.

| Native address | Instruction bytes | Function |
| --- | ---: | --- |
| `1000B5E0` | 291 | Select large, existing-region, or new-region allocation and update the counters |
| `1000C050` | 167 | Select the actual custom or Windows allocation backend |
| `1000C110` | 187 | Dispatch all ten native memory operations |
| `1000C530` | 107 | Select direct allocation or the native operation callback |
| `1000CB00` | 14 | Call `GlobalAlloc(0, bytes)` and ignore the second argument |

The source files are `rts_custom_memory_allocate.cpp`, `rts_custom_memory_allocate_region.cpp`, and `rts_custom_memory_operation.cpp`.
The fourth file, `rts_custom_memory_allocate_data.cpp`, defines three complete writable DWORD owners.
`rts_custom_memory.h` retains the existing packed region and block layouts.
It declares the actual unresolved backend functions and the two native region methods.
This batch adds no host allocation substitute, dynamic global constructor, runtime fixture, or proof-only compiler attribute.

The native allocation entry spans `1000C530..1000C550` and `1000C560..1000C5A9`.
Its fifteen internal padding bytes do not count as instructions.
The five aligned physical spans contain 864 bytes in total.
They contain 766 instruction bytes, forty switch-table bytes, and 58 padding bytes.
The switch table at `1000C1CC` contains exactly ten native case addresses.
The table and padding do not count as new global owners.

| Writable owner | Bytes | Initial DWORD | Extent evidence |
| --- | ---: | ---: | --- |
| `1002B49C` | 4 | `00080000` | Complete profile producer `1000AF80` and DWORD allocation consumers |
| `1002B4A4` | 4 | `00020000` | Complete profile producer `1000B080` and DWORD threshold comparison |
| `10045128` | 4 | `00000000` | Complete initialization at `1000B1F0` and both DWORD peak-counter updates |

The three owners add twelve writable bytes.
The two profile producers retain each owner's address and copy its DWORD into both native profile value slots.
Their complete 67-byte bodies are evidence only, with no recovered-body count.
The source reuses the existing 256-region array, flags, counters, and mutable callback pointers.
No adjacent profile object receives an inferred definition.

The custom allocation coordinator retains every bit of each helper result.
It calls the first-block method only when region creation returns exactly one.
It retains the original nonzero-result path without an added safety guard.
Both accounting paths read the allocated counter before the block size or tag.
They then read the peak counter before either counter store.
Each path always writes the peak counter, including an unchanged maximum.
The output-pointer load occurs after those stores.

The region mode occupies one native byte.
The original coordinator pushes a DWORD from a local slot whose upper three bytes have no initializer.
The full region-create body reads only the mode byte, never the upper bytes or their address.
Its only two actual callers are `1000B1F0` and `1000B5E0`.
The typed boundary therefore uses a byte parameter without a fabricated initialized DWORD.
The source retains the complete caller flags word until the actual backend consumes it.

The direct allocator reads both native byte flags before its branch.
Its tagged Windows path retains unsigned alignment wrap, the late byte-count reload, and the native header-store order.
It stores the output before the global allocation counter update.
The operation callback retains all ten cases and the full result word.
Case zero preserves the operation pointer's upper 24 bits in its actual mode argument.
Case eight reads offsets sixteen, twelve, eight, and four in that order.

The allocation entry produces a seven-DWORD operation buffer and returns the status word without Boolean normalization.
The native entry passes its actual first argument word to the dispatcher.
The current Release object instead passes a local copy. The later audit records this gap.
The existing default dispatcher does not change that word.
The native direct route uses a tail jump. Current inlining does not prove its stack or fault-state equivalence.

The private evidence directory is `.local/physics/rts-memory-allocation`.
The original proof covers all 766 instruction bytes and 259 complete Ghidra and LLVM instruction boundaries.
It checks 22 calls, 34 external operands, every padding byte, the complete control table, and the actual Windows import.
It also checks the complete downstream signatures, both mode callers, and all owner producers against native bytes.
The two additional producer-export commands end with exit code one after the script's completion marker.
Their complete written Ghidra instruction bounds and independent native-byte checks remain the evidence, not a claim of launcher success.

Private Debug and Release compilations pass.
The shared Debug and Release archives pass the earlier static allocator checks.
The current proof checks full typed signatures, return cleanup, all current instruction bytes, and unique archive owners.
It checks each compiled switch-table entry against its actual case provider.
It retains the accounting, callback, field-width, and reload checks in both configurations.
The prior insertion proof also passes in both configurations with the exact new allocator binding.

The three pool anchors at `10058EE0`, `10058F00`, and `10058F20` remain undefined and unsized.
The node allocator does not read its ECX pool input, so the existing callers cannot prove any pool extent.
Thirteen deeper backend functions remain typed unresolved boundaries.
The native heap, Windows calls, operation dispatcher, profile callbacks, and thread interleavings remain unrun.

### Later built-provider audit

The Main import repair does not qualify its RTS allocator dependency at `1000C530`.
Both current archives uniquely select the expected objects, but their physical entry and dispatch states differ from native code.
Debug fills its scratch area before the first predicate call, which changes incoming ECX to zero.
Native code calls that live predicate immediately, without this overwrite.
Release copies the output argument before the predicates and passes local word `[EBP-24h]` as the dispatch status address.
Native code passes its original entry-stack argument word instead. A callback can distinguish these addresses and read times.
Both configurations retain the full DWORD result. This gap is not a Boolean-width error.

The separate direct provider at `1000C050` also differs at the output-store fault stage.
Release normalizes EAX before the store and retains the allocation pointer in EDX, unlike the native register state.
Its prefixed route also inlines the original `1000CB00` helper call.
These differences leave exact provider composition unqualified, despite the retained high-level allocation effects.

Evidence remains in `.local/physics/rts-allocator-provider-gap-v1/REPORT.md` and its complete current-body and archive records.
The report SHA-256 is `4fe6552049254deb245860033eb79133b695682a7e69555cbda5dcc79fc7c352`.
Independent inspection matches all twenty current input and artifact identities. This is not a before/after capture claim.
No compiler, new native extraction, linker, or runtime runs for this audit. The recovery count does not change.

## Native region allocation and block splitting

Five complete RTS bodies add 957 original bytes without new data owners.
The physics total is now 414, including 262 RTS bodies and 152 main-executable bodies.
This graph closes four actual backends of the existing allocation coordinator.
It also supplies their complete native block-splitting dependency.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `1000B2B0` | 318 | Find an unused region, allocate its memory, and initialize the actual producer fields |
| `1000B560` | 114 | Search matching regions and free blocks with the native byte flag |
| `1000B930` | 364 | Unlink a free block, split its remainder, and insert the remainder into the native lists |
| `1000BE10` | 100 | Search a region for the first block that fits the aligned request |
| `1000BE80` | 61 | Allocate the selected block, write its footer, and increment the block count |

The source files are `rts_custom_region_create.cpp`, `rts_custom_block_allocate.cpp`, and `rts_custom_block_split.cpp`.
The existing header adds the actual split method to the canonical packed region class.
The source reuses the complete 256-region owner with its native `0x61` stride.
It adds no region array, pool storage, inferred field initialization, or host allocation backend.

The region producer rounds the requested size with native DWORD wrap.
Allocation failure retries with one page less only when the actual mode byte permits that path.
The source retains the native page limit and the real `1000CB00` Windows backend.
It writes the overlapping DWORD fields at offsets five and thirteen.
It does not replace those stores with guessed initialization of other region fields.

Region initialization retains the existing block tag's unrelated bits.
It writes the next and previous links in their native order.
It stores the region end before the metadata read and the region begin before the block-tag read.
The initial tag store precedes the first-free and last-free stores.
The producer then writes the final tag and region-index byte before it reloads the tag for the footer.
Each populated class slot receives a fresh first-free pointer read.

The final region flags consume the actual caller flag byte and mode byte.
The old region flag lies between those two native parameter reads.
The output-pointer load precedes the final flag store and the optional output store.
The free search also reads only the caller flag byte.
It retains the full requested size, class-minus-one address, repeated block-tag reads, and native output behavior.

The complete existing size-class helper at `1000B3F0` preserves EDX.
The first-block caller retains its aligned request in that register.
The split caller retains its original block tag and later fragment pointer across separate calls to the same helper.
The readable source captures those actual values explicitly.
It does not depend on an unsupported register-preservation assumption about the new compiler output.

Block splitting retains the original tag before any unlink stores can change aliased memory.
The neighbor unlink caches the next pointer and reloads the previous pointer after the first neighbor store.
The split limit uses the native wrapped unsigned arithmetic.
The source writes the first footer before it reloads the block tag for the fragment address.
It copies the actual region-index byte and reloads the fragment tag before each native footer or size operation.

The fragment insertion retains both ordered-list paths and the class-slot update loop.
After the preceding pointer stores, it reloads the fragment links and the region's first-free and last-free pointers.
The selected-block provider clears both links before its tag read.
Its footer store precedes the block-count read and increment.
The first-block provider writes its output only after that allocation operation.
Release can inline the selected-block body without another recovered count or a forced call boundary.

The private evidence directory is `.local/physics/rts-region-allocation`.
The original proof covers all 957 bytes and 371 complete Ghidra and LLVM instruction boundaries.
It checks eight actual calls, five external operands, every branch target, and the native member or cdecl return cleanup.
The additional complete thirty-byte size-class helper remains evidence only, without another recovered count.
The Support export writes all six complete instruction files and its completion marker.
Its launcher returns exit code one, which this record does not describe as successful termination.

Private Debug and Release compilations and static checks pass.
The current proof includes complete compiled bodies and the split function's late insertion block after its return instruction.
It checks actual pointer widths, footer stores, captured values, alias-sensitive reloads, and exact typed archive owners.
The previous allocator proof now requires the four complete canonical region providers.
The final shared Debug and Release archives pass the complete region and prior allocator checks.

Nine deeper allocator or operation backends remain genuine unresolved functions.
The pool anchors at `10058EE0`, `10058F00`, and `10058F20` remain undefined and unsized.
No new runtime fixture enters this batch.
The actual Windows allocation, native heap, profile, callback, and thread paths remain unrun.

## Large allocation and remaining direct memory operations

Eight complete RTS bodies add 311 original bytes without new data owners.
The physics total is now 422, including 270 RTS bodies and 152 main-executable bodies.
This graph closes six remaining backends of the actual allocation and operation providers.
Initialization, shutdown, and the memory-capacity query remain genuine unresolved functions.

| Native address | Bytes | Function |
| --- | ---: | --- |
| `1000B480` | 116 | Allocate and link a large block with the native header |
| `1000B890` | 33 | Visit each active region in the canonical array |
| `1000BEC0` | 1 | Return without another operation |
| `1000C270` | 26 | Select the native Windows or custom small-block release path |
| `1000C290` | 96 | Allocate with the native flagged custom fallback |
| `1000C2F0` | 5 | Tail to the canonical direct release provider |
| `1000C300` | 13 | Read and rewrite the argument DWORD before the region-visitor tail |
| `1000C310` | 21 | Call the direct allocator and return the complete value zero |

The source files are `rts_custom_memory_large_allocate.cpp`, `rts_custom_memory_backends.cpp`, and `rts_custom_memory_visit.cpp`.
The header adds the actual region visitor and its member receiver.
The source reuses the existing large-list head, region array, flag bytes, and canonical allocation or release providers.
It adds no pool object, inferred field, replacement callback, or host allocation substitute.

The large allocator retains unsigned wrap when it adds twenty bytes and rounds to the native page boundary.
It captures the list head before its first block-header store.
The block-size store precedes the original byte-count argument reload.
The magic tag, argument word, previous link, and next link retain their native store order.
The output-pointer load occurs before the global head store.
Both successful and failed allocation paths write their actual output pointer.

The alternate allocation path reads the heap byte before it captures the output pointer and byte count.
Only the inactive-heap path reads the global-mode byte.
A failed Windows allocation stores null before the actual custom fallback.
The fallback retains the minimum request, complete result check, and native flag value one.
The alternate release path calls the real `GlobalFree` import or the canonical small-block provider without another null guard.

The native `1000C300` body reads and rewrites the same argument DWORD.
The source retains both accesses before it reaches the visitor.
The four-argument allocation operation consumes only its first two caller arguments.
It reads the byte count before the output pointer and returns zero after the actual direct allocation call.
These bodies retain their existing canonical names and native addresses.

The complete native member at `1000BEC0` is exactly one `RET` byte.
Its ordinary empty C++ body has a standalone typed archive owner.
Release can inline that body into the visitor without a proof-only compiler attribute.
The compiled visitor still reads the actual volatile begin pointer of each region.
Its complete loop retains the canonical 256-region extent and `0x61` stride.
No native callback or hardware path runs for this proof.

The private evidence directory is `.local/physics/rts-memory-backends`.
The original check covers all 311 bytes and 118 complete Ghidra and LLVM instruction boundaries.
It checks six actual calls, fourteen external operands, the exact one-byte member boundary, and both native Windows import identities.
The complete written Ghidra exports include their script completion marker.
The launcher returns exit code one, without a claim of successful termination.

Private Debug and Release compilations and static proofs pass.
The current proof includes complete compiled bodies, including release tails after earlier return instructions.
It checks full signatures, cdecl cleanup, every current instruction byte, unique owners, and actual caller bindings.
It also checks header-store order, argument reloads, allocation fallback, the argument self-store, and the unchanged region extent.
The prior allocator proof now requires all ten actual backend bindings.
Final shared Debug and Release checks pass for this batch and the updated prior allocator proof.

The three remaining backends at `1000BF10`, `1000BF40`, and `1000BF70` remain typed unresolved functions.
The three existing pool anchors remain undefined and unsized.
No new runtime fixture enters this batch.
The actual Windows calls, native heap, callbacks, profile path, and thread interleavings remain unrun.

## Native memory-capacity query graph

Five complete RTS bodies add 678 instruction bytes and 234 native instructions.
The physics total is now 427, including 275 RTS bodies and 152 main-executable bodies.
The sources are `rts_memory_capacity.cpp` and `rts_memory_windows_query.cpp` with declarations in `rts_custom_memory.h`.
This graph supplies the actual capacity-query operation for the existing memory dispatcher.
It does not replace that dispatcher or its callbacks.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `1000BF70` | 188 | Select the native capacity query by memory type |
| `1000C100` | 13 | Query type fifteen through the public entry |
| `1000C410` | 202 | Select the direct or callback query and optional output store |
| `1000C830` | 178 | Walk Windows memory regions with `VirtualQuery` |
| `10014B60` | 97 | Return the actual Windows version category |

The public entry at `1000C410` has three code ranges of 59, 58, and 85 bytes.
They belong to one complete function, not three recovered bodies.
Two selector maps and two jump tables occupy another 54 bytes.
The physical spans also contain 25 padding bytes.
The complete physical evidence therefore covers 757 bytes, with only 678 bytes counted as instructions.
The native code contains thirteen calls.

The source adds two complete writable DWORD owners, eight bytes in total.
`10045114` contains the reserved-byte value and starts at zero.
The complete profile producer at `1000B180` binds that separate DWORD as its four-byte output and default value.
The complete initializer at `1000B1F0` scales that value with DWORD arithmetic.
It also writes physical memory bytes to `10045118` from the actual `GlobalMemoryStatus` structure.
The complete getter at `1000C510` reads that second DWORD.
These three supporting functions contribute 232 evidence bytes but no recovered-body count.
Their references prove the two separate scalar owners without another profile object or pool allocation.

The capacity query retains both native address ranges for each Windows version category.
The first region walk writes its result into the actual type argument slot.
The second region walk writes the unused local result without an invented initial value.
The code reads physical bytes before reserved bytes, then reloads the first result.
It retains unsigned wrap and the native comparison before subtraction.
The type-two path retains the actual recursion through `1000C100` and `1000C410`.

The public entry retains its argument self-store, both predicates, and all seven actual callback-frame words.
After the callback, it reads the output argument before the rewritten result argument.
The region walker retains its limit self-store and the late start, end, record, capacity, and output reads.
It advances before each Windows query and retains the signed record-capacity comparison.
It writes each record address and size before it increments the count.
The SDK structures retain their complete native sizes: 28 bytes and 148 bytes.
The source adds no region limit, allocator substitute, or fake callback.

The private evidence directory is `.local/physics/rts-memory-lifetime`.
The original proof checks all code bytes, Ghidra bounds, LLVM instructions, both control maps, and all physical padding.
It checks the actual RTS export identities and three real Windows import identities.
The final producer and query export completes with its marker and launcher exit code zero.
Earlier exploratory exports stop at incorrect interior addresses and do not claim completion.

Private and final shared Debug and Release static proofs pass.
The current proof checks whole compiled bytes, cdecl cleanup, exact typed owners, and every compiled selector-map outcome.
It checks complete initialized SDK structures and the actual argument reloads and callback bindings.
Release can inline the public query into the thirteen-byte wrapper without a compiler constraint.
The updated prior allocator and eight-backend proofs also pass in both configurations.
They now require the unique actual capacity provider instead of an unresolved symbol.
No new runtime fixture enters this batch.

Initialization at `1000BF10` and shutdown at `1000BF40` remain genuine unresolved functions.
The three pool anchors remain undefined and unsized.
The Windows APIs, native heap, callbacks, and thread interleavings remain unrun.

## Native heap startup, shutdown, and page reads

Nine complete RTS bodies add 831 code bytes and 257 native instructions.
The physics total is now 436, including 284 RTS bodies and 152 main-executable bodies.
The sources are `rts_heap_lifecycle.cpp` and `rts_memory_touch.cpp`.
Their declarations and complete record layouts are in `rts_custom_memory.h`.
This graph supplies the previously unresolved startup and shutdown entries.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `1000BF10` | 43 | Initialize direct memory operations |
| `1000BF40` | 36 | Shut down direct memory operations |
| `1000B1F0` | 159 | Start the custom heap |
| `1000B290` | 24 | Stop the custom heap |
| `1000B430` | 35 | Release the canonical regions |
| `1000B460` | 28 | Release the large-block list |
| `1000C8F0` | 51 | Initialize page-read state |
| `1000C930` | 11 | Disable page reads |
| `1000C940` | 444 | Read pages and update the actual counters |

Six complete writable owners add 4,137 bytes.

| Native address | Bytes | Owner |
| --- | ---: | --- |
| `1002B5D4` | 9 | The `core.ini` string, including its terminator |
| `1003DF58` | 4 | Page-read enable DWORD |
| `1003DF5C` | 4 | Signed region count |
| `1003DF60` | 4,096 | 512 complete eight-byte region records |
| `1003EF64` | 12 | Initial page and timestamp counters |
| `1003EF70` | 12 | Incremental page and timestamp counters |

The actual region-query caller passes capacity `0x200` and the canonical record and count addresses.
The complete producer writes both record DWORDs before it increments the count.
These references prove the full record array, not a partial queue or guessed allocation.
The four-byte gap at `1003EF60` remains unowned.
The source retains the native writable permission of the profile string.

Startup preserves the input mode byte without normalization.
The direct path saves the complete heap-start result and initializes page reads even when that result is zero.
The custom heap uses the actual directory getter, directory change, and profile loader.
It scales the reserved-byte DWORD with native wrap, then clears only the two proven pointer fields in each canonical region.
It retains the native `MEMORYSTATUS` size and initializes only its length before `GlobalMemoryStatus`.
The region-size read precedes the physical-memory read and store.
Shutdown preserves the optional report, region-release, and large-list-release order.
The large-list loop reloads the canonical head after each release.

The page-read body uses the existing timer at `10012F00` in `network/crc32.cpp`.
All three actual timer calls remain, including the discarded middle result.
That provider adds no recovered body or duplicate owner.
The source retains the initial-byte reads before selection and after the final timer call.
It captures the signed region count after the middle call.

The sixteen-word address cache starts with the first record's base address, not zero.
Each record reads its byte count before its base address.
The page count retains signed division by 4,096 and DWORD wrap.
The loops retain all four static volatile byte-read sites, the cache wrap, and the final sixteen iterations.
The two counter records retain their separate page maxima and timestamp words.
The code reads the previous timestamp high word before the elapsed-time subtraction.
It updates the low word before the high word.
No host atomics, memory barriers, address guards, or inferred field initialization enter these bodies.

The private evidence directory is `.local/physics/rts-heap-lifecycle`.
The original proof checks all 831 bytes, complete Ghidra bounds, 257 LLVM instructions, and eighteen native calls.
Five complete supporting providers add 285 evidence bytes and 96 instructions but no recovered-body count.
The proof checks the real Windows import, full record capacity, scalar references, writable permissions, and timer identity.
The Ghidra export reaches its completion marker and terminates with exit code zero.
The Support project lease is released.

Private and final shared Debug and Release static proofs pass.
The current proof checks all nine typed cdecl owners, complete compiled bytes, return cleanup, and unique archive ownership.
It checks all six data sizes, the initializer stores, three canonical timer calls, and four byte-read sites.
Release can inline startup and shutdown dependencies without a compiler constraint.
The refreshed allocator, eight-backend, and capacity-query proofs also pass in both configurations.
They require the actual startup and shutdown providers instead of undefined symbols.

The directory getter, directory change, profile loader, and peak-report writer remain genuine typed unresolved providers.
The report flag at `10045120` remains an undefined, unsized anchor; its byte read does not prove its enclosing owner.
All three pool anchors remain undefined and unsized.
No runtime fixture enters this batch.
Startup, native directories and profiles, Windows APIs, heap cleanup, page reads, timers, and thread interleavings remain unrun.

## Native heap startup providers

Seven complete RTS bodies add 467 code bytes and 176 native instructions.
The physics total is now 443, including 291 RTS bodies and 152 main-executable bodies.
The sources are `rts_startup_directory.cpp`, `rts_startup_profile_load.cpp`, and `rts_startup_peak_report.cpp`.
The canonical helper declarations are in `rts_startup_providers.h`.
These bodies supply all four direct providers previously missing from the heap startup graph.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10008040` | 6 | Return the actual startup-directory address |
| `10007EE0` | 101 | Select the native directory operation |
| `10010B50` | 98 | Load a profile file and apply native command-line values |
| `10011380` | 130 | Read a complete file into the native profile buffer |
| `1000B8C0` | 53 | Write the native peak-memory report |
| `100172B5` | 19 | Open a stream with the actual sharing value |
| `10017033` | 60 | Format text through the actual locked stream |

The directory selector has two code ranges, totaling 101 bytes.
The physical span also contains nine padding bytes, which do not enter the code-byte count.
Its predicates compare AL with one, not with an arbitrary nonzero value.
The direct path returns the complete actual directory result.
The unavailable path calls the canonical provider before it returns zero.
The callback path retains the actual five-word frame and the pointer to the path argument.
It leaves the separate result slot uninitialized until the actual dispatch provider writes it.

The outer profile loader restores defaults before it reads the filename argument.
The filename argument slot then receives the actual open-file pointer.
The source reloads that slot after the load or default-reset call, before it closes the file.
It applies the actual command-line provider even when the open operation fails.
Its return word remains the file-load result, not the command-line result.

The file-buffer loader captures the incoming file pointer before it reuses that argument slot for the allocation output.
It preserves the zero-length success case and the wrapping size-plus-one request.
It reads the allocation output only after the actual allocation result permits that read.
After the file read, it reloads the mode before the identifier.
It writes the terminator after those argument reads and before the actual parser call.
The successful and failed read paths both release the real allocated buffer.

Three complete writable report literals add 41 bytes.

| Native address | Bytes | Content |
| --- | ---: | --- |
| `1002B5DE` | 2 | `w` and its terminator |
| `1002B5E0` | 13 | `memstats.txt` and its terminator |
| `1002B5F0` | 26 | `Max memory allocated: %d`, a newline, and its terminator |

The original `.data` section has flags `C0000040`.
The new `char` arrays retain write permission and their exact native lengths.
Adjacent padding does not enter these owners.
The report reads the canonical peak DWORD only after the actual open operation succeeds.
It calls the real print provider before the existing canonical `fclose` body.
The open entry reads the mode before the filename and retains sharing value `0x40`.
The print entry retains both native stream locks, both temporary-buffer calls, the actual variable arguments, and the complete formatter result.
It reuses the networking declaration of native formatter `10018459`; no host formatter replaces that provider.

The existing Main bridge at `005CFD26` now calls the actual physics load provider.
The original six-byte thunk jumps through IAT address `006E96B8`.
That import names `rts.dll` export `?Load@ProfileManager@@SA?AW4success@@HQBD@Z`, whose original RVA is `10B50`.
This routing change adds no new recovered Main body or forwarding adapter.
The other original import bridges remain unchanged.

The private evidence directory is `.local/physics/rts-startup-providers`.
The original proof covers every code byte, complete Ghidra bounds, 176 LLVM instructions, and 24 native calls.
Eleven complete supporting providers contribute 2,181 evidence bytes and 751 instructions without another recovered-body count.
The callback at `10005290` has no current Ghidra owner.
Its actual operation-one table entry, argument loads, native call, and result store remain bounded evidence only.
They do not count as a recovered callback or complete callback export.
The final Support exports reach their completion markers and terminate with exit code zero.
The earlier exploratory export stops at the unowned callback and does not claim completion.
The Support lease is released.

Private Debug and Release compilations and static proofs pass.
The checks cover whole current bodies, typed cdecl signatures, return cleanup, branch targets, complete literal bytes, and unique owners.
They retain actual argument-slot reuse, callback words, late loads, full return values, and canonical Main import identity.
Release can inline the file-buffer loader and stream-open entry without a compiler constraint.
The prior heap-lifecycle proof now requires only the exact four new startup owners instead of undefined symbols.
Final shared Debug and Release checks and the refreshed heap-lifecycle regression checks pass.
The current Main bridge has one canonical owner and one actual load-provider relocation.
Its complete compiled body contains no original Load import or foreign provider.

The larger directory, file, profile-default, command-line, parser, and stream backends remain genuine typed unresolved providers.
The startup-directory anchor at `1003C608`, report-flag anchor at `10045120`, and all three pool anchors remain undefined and unsized.
No runtime fixture enters this batch.
Native directory changes, profiles, file I/O, callbacks, heap startup, and thread interleavings remain unrun.

## Damage snapshot return contract

The existing snapshot provider at `00567630` now returns its native destination pointer.
The 48-byte native body copies 26 DWORDs forward and leaves that destination in EAX.
The source uses the same copy width and returns the canonical snapshot slot.
The session damage-event caller uses this result as its input buffer.
The existing isolated check also checks the returned pointer.
This correction adds no recovered function or storage owner.

## Native profile default restoration

Two complete RTS bodies add 404 code bytes and 151 native instructions.
The physics total is now 445, including 293 RTS bodies and 152 main-executable bodies.
The new source is `rts_profile_restore_defaults.cpp`.
The declarations remain in `rts_startup_providers.h`.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10010EE0` | 385 | `ProfileManager::RestoreDefaults` |
| `10011FE0` | 19 | Return the leftmost node from ECX |

The original export names `ProfileManager::RestoreDefaults(int)` at RVA `10EE0`.
The deferred path gets the canonical list before it reads the incoming identifier.
It compares the signed identifier at offset four and calls virtual slot `0x10` for each match.
The next pointer at offset `0x1E` loads after each actual callback.

The initialized path constructs the actual three-word file key in native store order.
It searches the canonical file tree with signed identifier comparisons.
The incoming argument slot then holds the selected node or the actual tree-end result.
The code calls the tree provider again before it reloads that slot.
It retains both nested tree traversals and the actual virtual restore calls.
The key destructor runs after traversal, including the missing-file and missing-tree paths.

Value links load after each callback.
The value-tree end pointer remains captured across those calls.
The section traversal retains the distinct native helper at `10011FE0`.
After each section advance, the code reloads the file argument slot and the canonical section-tree end.
If a section has no value tree, the native path does not advance that section.
The source retains this behavior without an added null guard or host container.

The startup file-buffer loader now calls the existing canonical parser `rts_parse_profile_text_10011790`.
Its actual mutable buffer matches the canonical `char*` parameter.
The old unresolved alias `rts_profile_parse_text_10011790` no longer enters that path.
This routing correction adds no recovered function, wrapper, or data owner.
No new data owners enter this batch.

The private evidence directory is `.local/physics/rts-profile-defaults`.
The original proof checks complete Ghidra bounds, all 404 raw code bytes, and all 151 LLVM instructions.
Five complete supporting providers add 316 evidence bytes without another recovered-body count.
The Support export reaches its completion marker, saves the project, and terminates with exit code zero.
The Support lease is released.

Private Debug and Release compilations and static proofs pass.
The proofs cover whole compiled functions and fragments, bounded branches, actual return cleanup, typed signatures, and canonical providers.
They check callback order, argument-slot reuse, signed comparisons, key stores, tree reloads, and the native missing-value-tree branch.
Release can inline the section traversal helper without a compiler constraint.
The refreshed startup proof requires the actual mutable parser signature and rejects the old alias.
Its final shared check also requires one canonical parser owner in `rts_initialized_parse.obj`.

Final shared Debug and Release builds and both default-restoration proofs pass.
The compiled proofs cover 459 Debug instructions and 200 Release instructions, including the complete current fragments.
Both archive checks find exactly one owner for each new native body.
The refreshed startup proof also passes against both final shared archives.
It finds the actual mutable parser reference and its unique canonical owner.
The combined final proof process terminates with exit code zero.

The larger directory, file, command-line, and stream backends remain unresolved dependencies of the startup graph.
No runtime fixture enters this batch.
Native profile restoration, tokenizer callbacks, filesystem operations, and thread interleavings remain unrun.

## Native profile command-line path

Four complete RTS bodies add 993 code bytes and 369 native instructions.
The physics total is now 449, including 297 RTS bodies and 152 main-executable bodies.
The sources are `rts_profile_command_line.cpp`, `rts_profile_command_option.cpp`, `rts_profile_command_strings.cpp`, and `rts_profile_command_data.cpp`.
The new declarations are in `rts_profile_command_line.h`.
The existing startup declaration now names a complete recovered command-line provider.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10011410` | 352 | Apply the actual command-line profile values |
| `10011570` | 326 | Convert an inline option to native profile text |
| `100172D0` | 58 | Find the first byte in the actual delimiter set |
| `10018240` | 257 | Compare a bounded prefix through the actual locale |

The command-line body calls the actual `GetCommandLineA` import at IAT address `10025060`.
It rejects a null or empty command line before the first delimiter search.
It captures the requested identifier only after that search succeeds.
Each iteration advances past the actual marker and compares the three-byte option prefixes.
Separate 64-byte format buffers and 1,024-byte text buffers retain the native frame capacities.

Both scan formats come from the canonical formatter at `100166E0`, with the actual width argument 1,023.
Both scans use the canonical scanner at `10016938` and require exactly two assignments.
Inline values use the actual parser at `10011570` after their identifier matches.
File values use the actual open, file-buffer, and close providers.
The file-buffer call retains mode one and reads the file pointer before the scanned identifier.
The close call reloads that file slot after the load call.

The inline-option parser uses the canonical tokenizer at `10017B04` for section, key, and value fields.
It retains the native signed length comparisons and wrapping capacity arithmetic.
The local output capacity is 1,024 bytes.
Each append repeats the actual source and destination scans, then copies DWORDs and the remaining bytes.
The separator remains an actual mutable WORD load and WORD store.
The final parser call reloads the incoming identifier and retains mode one.

The marker search uses the complete local 256-bit bitmap.
It retains unsigned byte indexes and returns the actual matching address or zero.
The bounded comparison returns before any locale read when its count is zero.
Its ASCII path reads both bytes before the null checks and changes only uppercase ASCII bytes.
Its locale path retains all three inline locked counter instructions and the signed writer-count comparison with zero.
It converts the second byte before the first through the canonical lowercase provider.

Each locale result remains a complete DWORD across iterations.
The next byte load replaces only the low byte, as the original AL and BL writes require.
The full-DWORD null checks and unsigned ordering remain intact.
The code retains the actual lock number 19 and its matching unlock or reader-count decrement.
No host string comparison, argument parser, scanner, formatter, or tokenizer replaces these providers.

Eleven complete writable literals add 62 bytes.
The original `.data` permission remains writable in the new arrays.
Equal text at different native addresses remains in separate owners.
Alignment bytes do not enter these owners.

| Native address | Bytes | Content |
| --- | ---: | --- |
| `1002BAB4` | 2 | First minus marker and terminator |
| `1002BAB8` | 4 | `ko"` and terminator |
| `1002BABC` | 18 | Inline-option scan-format template and terminator |
| `1002BAD0` | 4 | `kf"` and terminator |
| `1002BAD4` | 18 | File-option scan-format template and terminator |
| `1002BAE6` | 2 | Next minus marker and terminator |
| `1002BAE8` | 2 | Section colon and terminator |
| `1002BAEC` | 6 | `[%s]`, newline, and terminator |
| `1002BAF2` | 2 | Key colon and terminator |
| `1002BAF4` | 2 | Value newline and terminator |
| `1002BAF6` | 2 | Assignment equals sign and terminator |

The private evidence directory is `.local/physics/rts-profile-command-line`.
The original proof checks complete Ghidra bounds, every raw code byte, 369 LLVM instructions, and 22 native calls.
Two complete existing formatter and scanner bodies add 134 evidence bytes without another recovered-body count.
It checks all complete literal bytes, write permissions, and the actual Windows import identity.
The Support export reaches its completion marker, saves the project, and terminates with exit code zero.
The Support lease is released.

Private Debug and Release compilations and static proofs pass.
The current proofs cover 674 Debug instructions and 489 Release instructions, including all compiled fragments.
They check complete COFF bytes, bounded branches, typed cdecl signatures, exact call relocations, and literal owners.
They retain actual scan widths, assignment counts, late reloads, signed capacities, partial-register behavior, and inline counter operations.
The shared proof also requires unique canonical formatter, scanner, tokenizer, and profile-parser owners.
No compiler constraint or runtime fixture enters this batch.

Final shared Debug and Release builds and command-line proofs pass.
Both archive checks find unique owners for all four new bodies and all eleven literals.
The actual formatter, scanner, tokenizer, and profile parser each have one canonical owner.
The startup-provider and default-restoration regression proofs also pass in both configurations.
The combined proof process terminates with exit code zero.

The larger directory and file backends remain unresolved dependencies of the startup graph.
Native command-line parsing, file operations, locale interleavings, and nested profile callbacks remain unrun.

## Native profile file operations

Six complete RTS bodies add 374 code bytes and 113 native instructions.
The physics total is now 455, including 303 RTS bodies and 152 main-executable bodies.
The new sources are `rts_profile_file_dispatch.cpp` and `rts_profile_file_direct.cpp`.
The direct-provider declarations are in `rts_profile_file_operations.h`.
The existing startup header retains the canonical public declarations.
This batch supplies the actual read, size, and close providers for profile loading.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10005BF0` | 101 | Select the actual file-close operation |
| `10006680` | 111 | Select the actual exact-read operation |
| `100069F0` | 101 | Select the actual file-size operation |
| `10005640` | 32 | Close through the native virtual interface and conditionally delete |
| `10005AB0` | 20 | Read through the native virtual interface |
| `10005B20` | 9 | Return the native virtual size result |

Each public selector has two complete code ranges.
The three nine-byte alignment gaps do not enter the recovered code-byte total.
The direct and callback predicates compare AL with one, not with arbitrary nonzero values.
The unavailable path calls the canonical unavailable provider before it returns zero.
The direct paths retain the actual typed providers and complete DWORD results.

The callback frames retain four argument-pointer words followed by the actual operation DWORD.
The frame size is 20 bytes, and the operation offset is 16.
Close uses operation six, exact read uses operation 23, and size uses operation 28.
Close and size retain three zero pointer words after the file-argument pointer.
Exact read retains pointers to the incoming file, output, and byte-count slots, followed by one zero pointer word.
Each operation passes its separate uninitialized result slot to the canonical dispatcher.

The source uses the actual pointer fields instead of an opaque integer array.
This representation also keeps the incoming argument slots intact under the normal MSVC security configuration.
The compiled proofs reject pointer reads before the first native predicate completes.
Both configurations retain the actual incoming-slot addresses in their callback frames.
After dispatch, each body reads the same result slot that the dispatcher received.
No guessed physical stack layout or compiler-option exception replaces these checks.

The direct close body captures its file pointer before the actual close callback at virtual offset four.
Only the complete result one permits deletion through virtual offset zero.
The source reloads the current virtual table after close and uses the same captured file pointer for deletion.
The original close result survives the delete callback and remains the function result.

The direct read body captures the byte count, file pointer, and output pointer in native order.
It uses virtual offset eight with ECX as the file pointer and two stack arguments.
The size body uses virtual offset `0x24` and retains the complete EAX result.
Its original body is a complete nine-byte indirect tail entry, not an invented provider.
Release also emits an indirect tail call without a compiler constraint.
No host file, stream, handle, or virtual table enters these bodies.

The private evidence directory is `.local/physics/rts-profile-file-operations`.
The original proof checks complete Ghidra bounds, all 374 raw code bytes, 113 LLVM instructions, and fifteen native calls.
It checks all 27 excluded padding bytes separately.
The Support export reaches its completion marker, saves the project, and terminates with exit code zero.
The Support lease is released.

The callback at `10005290` still has no complete Ghidra owner.
Its actual operation-six, operation-23, and operation-28 table entries remain bounded evidence only.
The proof checks each argument dereference, direct-provider call, and shared result-store path in those cases.
The size case writes its full saved EBP result, while close and read write their full saved ESI results.
Neither these cases nor the original switch table enter the recovered-function or data-owner count.

Private Debug and Release compilations and static proofs pass.
The current proofs cover 347 Debug instructions and 183 Release instructions, including the complete private method fragment.
They check whole COFF bytes, bounded branches, cdecl cleanup, typed call relocations, virtual arguments, frame identities, and callback-result reads.
No new storage owner, replacement provider, or runtime fixture enters this batch.

Final shared Debug and Release builds and file-operation proofs pass.
Both archives contain one canonical owner for each of the six recovered bodies.
The unowned dispatcher remains an unresolved provider, not an invented function body.
The inherited startup and command-line checks also pass in both shared configurations.

The larger file-open and directory providers remain unresolved.
The shared callback dispatcher, concrete file-object methods, and original virtual tables still need complete recovery.
Native file operations, dispatch callbacks, destruction, and thread interleavings remain unrun.

## Native profile file-open paths

Eight complete RTS bodies add 1260 code bytes, 409 native instructions, and 36 calls.
The physics total is now 463, including 311 RTS bodies and 152 main-executable bodies.
The new sources are `rts_profile_file_open.cpp` and `rts_profile_file_open_dispatch.cpp`.
The provider declarations are in `rts_profile_file_open.h`.
The existing startup header retains the canonical public open declaration.
This batch adds no data owner.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10008340` | 5 | Public profile-open bridge |
| `10008720` | 5 | Shared-open bridge |
| `10009430` | 700 | Shared-open attempts, archive fallback, and callback retry |
| `100064C0` | 105 | Actual raw-open selector |
| `10005A70` | 5 | Direct raw-open bridge |
| `100073E0` | 321 | Native raw-file allocation and open path |
| `100063D0` | 101 | Failed-load callback selector |
| `10006340` | 18 | Direct callback getter |

The two selectors each contain two complete code ranges.
Their nine-byte alignment gaps do not enter the code-byte total.
Both predicates compare AL with one. The unavailable paths call the canonical unavailable provider and return zero.
The raw-open callback uses operation 20 with pointers to both logical incoming argument slots.
The callback getter uses operation five with one argument-slot pointer and three zero pointer words.
Both callbacks return through the same separate uninitialized result slot that the dispatcher receives.

The shared-open path captures the filename after the callback getter, not before it.
Each raw-open attempt reloads the output argument after its drive-selection callback.
The archive attempt captures the primary drive, reloads the output argument, stores the archive object, and calls its real open method.
Failure reloads the output argument, captures the saved drive, clears the output, and restores that drive.
The filename remains the same captured pointer through all retries.

The failed-load callback receives the current attempt DWORD.
Result one repeats that callback and increments the attempt DWORD each time.
Result zero ends the outer retry loop. Other nonzero results permit another complete open attempt.
The source retains the saved attempt count across those attempts.
The first callback path pushes the directory once. Both terminal paths pop it only after that push.
The source reloads the callback pointer for each call and retains the full DWORD callback result.

The archive fallback retains both drive attempts, the virtual path update at offset `2C`, and the optional buffer call after success.
Its failed open deletes the captured archive object before it clears the caller output.
The raw-file path retains the native allocation request `922` and the archive path retains request `129` (hexadecimal).
Those requests do not define complete source object extents.
Both source tags provide only the real thiscall method signatures, without inferred member layouts or host instances.

The raw-file path retains unaligned DWORD fields at offsets `111`, `115`, and `119`, and BYTE fields at `110` and `921`.
It reloads the output argument between the pointer-field stores and the final zero-field stores.
It stores the file pointer before the actual logging and prepare calls.
Only the initial open result one permits those success-side changes.
Only a final result zero permits deletion. Other nonzero results survive unchanged.
The source retains partial output state and does not add cleanup after allocation or constructor failure.

The path fragments retain the native bounded REP scan and the DWORD-then-BYTE REP copy.
The source preserves separate source and destination scans, WORD separator stores, prefix lengths, and original call order.
It adds no bounds policy, overlap-safe copy, host filename operation, or replacement file backend.

Normal MSVC security instrumentation copies pointer parameters before callbacks in both buffer-owning functions.
Narrow x86 assembly loads the actual incoming words at their native capture points instead.
The private proof requires EBP-based frames, two late filename loads, and five late output loads across those two functions.
It rejects incoming argument reads before the first native callback and retains the security-cookie checks.
The rest of both bodies uses readable C++. No compiler-option exception disables the security instrumentation.
The selector frames describe logical argument objects, not an asserted identical physical stack layout.

All nine new data views remain unsized extern declarations.
The views identify the callback at `1003BDF0`, drives at `1003DEEC` and `1003DEF4`, and BYTE state at `1003DEF0` and `1003DEF8`.
The other views identify the real log string at `1002B310` and separator words at `1002B30C`, `1002B42E`, and `1002B430`.
Neither these views nor the original callback switch creates a guessed storage owner.
The allocation calls use the existing canonical `1000C530` body.

Private evidence is in `.local/physics/rts-profile-file-open`.
The complete Ghidra exports cover the eight recovered bodies and their real directory and archive call boundaries.
The final export reaches its completion marker, saves the Support project, and terminates with exit code zero.
The Support lease is released.
The original proof checks every native code byte and instruction address and all 18 excluded padding bytes.
It also checks the actual operation-five and operation-20 switch cases as bounded evidence, without a recovered callback-owner claim.

Private Debug and Release compilations and static proofs pass.
The proofs cover 797 Debug body instructions and 537 Release body instructions, plus 111 and 100 compiled fragment instructions, respectively.
They cover complete COFF bytes, branch targets, cdecl returns, bridge tails, exact typed call relocations, and undefined native data views.
They also cover native predicate widths, callback retry results, late argument loads, field-store order, and virtual call arguments.
Shared Debug and Release builds and archive checks pass.
The inherited file-operation, startup-provider, and command-line regression pairs also pass against both shared archives.

The concrete raw-file methods, archive methods, directory providers, original virtual tables, and complete dispatcher still need recovery.
No original binary, file operation, allocator callback, archive method, replacement provider, or runtime fixture ran for this batch.
These unresolved native providers and live filesystem state still prevent runtime closure.

## Concrete raw and archive file state

Seven complete RTS bodies add 839 code bytes, 265 native instructions, and eight calls.
The physics total is now 470, including 318 RTS bodies and 152 main-executable bodies.
The sources are `rts_concrete_file_construct.cpp`, `rts_concrete_file_stream.cpp`, and `rts_concrete_file_data.cpp`.
The declarations are in `rts_concrete_file.h` and the existing `rts_profile_file_open.h`.
The existing file-open paths now use these actual concrete method owners.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10006CF0` | 73 | Construct the actual stream-file base state |
| `10007350` | 62 | Construct the actual raw-file state |
| `10006E80` | 318 | Select the mode and open the actual native stream |
| `10007110` | 107 | Read the actual native stream and return its error status |
| `100078A0` | 128 | Retain or refill the actual raw-file buffer |
| `100085B0` | 113 | Construct the actual archive-file state |
| `10008660` | 38 | Allocate and store the archive's one-byte buffer |

The constructors retain their original table transitions without complete C++ object layouts.
The base and archive constructors capture the name before the first table store.
Both call the canonical bounded string provider for 255 bytes, then reload the prefix argument.
The source does not add a terminator after that copy.
The raw constructor captures the prefix before the name, then calls the complete base constructor.
All constructors retain their native DWORD and BYTE initialization order, including the unaligned raw fields.

The stream-open method accepts only native state zero, one, or two.
It reads the low force BYTE before it clears the eight-byte local mode buffer.
The ordinary path copies the default mode before it captures the flags DWORD.
The source retains the original `201`, `202`, `2`, `A`, and `8` mask priority (hexadecimal).
The `A` branch remains after the earlier `2` branch, without a rewritten append policy.
The text flag calls the canonical character-search provider and changes only the matching local `b` BYTE to `t`.

The filename argument load follows mode selection and that optional character callback.
A narrow x86 load keeps this late capture under the normal MSVC security instrumentation.
The method calls the canonical native stream-open body, stores its complete pointer, and returns a complete DWORD zero or one.
The source uses no host stream, OS handle, or replacement filesystem provider.

The raw-read method captures the byte count, stream pointer, and output-buffer pointer in native order.
It calls the genuine native CRT read boundary at `1001748D` with an element size of one.
A nonzero read reloads the count-output argument and stores the complete returned count before it returns one.
A zero read examines only the stream's flag BYTE at offset twelve.
It captures the error predicate before it reloads the count-output argument and stores zero.
The return value is one unless that BYTE contains bit `20` (hexadecimal).

The buffer method retains the wrapped end-address calculation and unsigned comparison.
An existing buffer returns the complete DWORD one unless the low force BYTE equals one.
Refill passes the address of that same force argument as the read-count output word.
Only a complete read result one permits the buffer-pointer, count, end-pointer, and EOF stores.
The source captures the returned count before those stores and preserves the original read result.
Failure sets the EOF BYTE and returns that complete result, without normalization or extra cleanup.

The archive buffer method initializes its allocation-output word with the receiver pointer.
It requests one byte from the existing canonical memory allocator.
After the call, it reads that same output word even on failure.
It masks the word with zero or all ones according to the complete allocation result, then stores the DWORD at offset `11C`.
The Release object retains the native NEG, SBB, AND sequence.

Seven complete mutable mode strings add 25 initialized data bytes.
The identical `w+b` strings retain distinct owners and original addresses.
All seven original owners are in a writable PE section with flags `C0000040`.

| Native address | Bytes | Mode |
| --- | ---: | --- |
| `1002B2DC` | 4 | `w+b` and terminator |
| `1002B2E0` | 3 | `rb` and terminator |
| `1002B2E4` | 3 | `wb` and terminator |
| `1002B2E8` | 4 | `w+b` and terminator |
| `1002B2EC` | 4 | `r+b` and terminator |
| `1002B2F0` | 4 | `a+b` and terminator |
| `1002B2F4` | 3 | `ab` and terminator |

The four real table addresses `100252B8`, `10025284`, `10025250`, and `100252EC` remain unsized extern views.
These declarations add no guessed table extent or fake storage owner.
The source reuses the canonical string-copy, character-search, stream-open, and allocation bodies.
The actual CRT read provider remains undefined, not a host adapter or a counted stub.

Private evidence is in `.local/physics/rts-concrete-file`.
The complete Support export reaches its completion marker, saves the project, and terminates with exit code zero.
The Support lease is released.
The original proof checks every native instruction byte and address for all seven complete bodies.
The complete 47-byte CRT read export adds eighteen evidence instructions, not another recovered-body count.

Private Debug and Release compilations and static proofs pass.
The proofs cover 615 Debug body instructions and 348 Release body instructions, plus 63 and 57 compiled fragment instructions, respectively.
They cover complete COFF bytes, branch targets, typed calls, RET0/4/8/12, field widths, late captures, mode priority, and the shared count word.
The Release checks include the complete inlined base-constructor and raw-read paths.
The data checks cover every literal byte, mutable storage, exact native references, and all four unsized table declarations.
Final shared Debug and Release builds and archive checks pass.
Each archive contains one canonical owner for each of the seven bodies and seven distinct writable literal owners.
The four original table views and native CRT read boundary remain undefined, without invented providers.
The file-open, prior file-operation, startup-provider, and command-line regression pairs also pass against both final shared archives.
The combined shared proof process terminates with exit code zero.

The complete directory dispatcher, directory providers, archive-open graph, original tables, and native CRT read backend still need recovery.
No original binary, file operation, allocator callback, virtual method, host provider, or runtime fixture ran for this batch.
These native dependencies and live filesystem state still prevent runtime closure.

## Native CRT stream-read backend

Two complete RTS bodies add 279 code bytes, 110 native instructions, and six native calls.
The physics total is now 472, including 320 RTS bodies and 152 main-executable bodies.
The source is `src/physics/rts_native_stream_read.cpp`.
The declarations use the existing `rts_concrete_file.h` header and its canonical read name.
This batch closes the CRT read boundary that remained undefined at the previous checkpoint.
It adds no data owner, replacement stream, or host filesystem adapter.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `1001748D` | `1001748D` through `100174BB` | 47 | Lock, read, unlock, and return the complete element count |
| `100174BC` | `100174BC` through `100175A3` | 232 | Copy buffered bytes, read blocks, refill, and report complete elements |

The wrapper captures the stream before the lock call.
After the call, it reloads the stream, element count, element size, and output pointer in native order.
It reloads the stream again for the unlock call and preserves the complete read result.
The existing raw-file read method now reaches this actual canonical provider.

The backend multiplies the size and count with native DWORD wraparound.
A zero product returns zero without reading the stream.
The source uses WORD flag tests with mask `10C` (hexadecimal).
An existing buffer supplies the initial capacity. Otherwise, the initial capacity is 4096.
The buffer count, remaining count, capacity comparisons, and divisions use unsigned DWORD values.

The buffered path captures the smaller of the remaining count and the current buffer count.
After the canonical copy call, it reloads the buffer count before subtraction.
It then reloads the cursor before addition, which retains changes from an overlapping output buffer.
The source does not cache either stream field across that call.

The direct path rounds the request down to a capacity multiple unless the capacity is zero.
The zero-capacity path sends the complete remaining request without division.
A zero read sets the DWORD EOF flag `10`. A negative-one read sets the DWORD error flag `20`.
Other results update the remaining count and output address with native DWORD arithmetic.

The refill path uses the actual character provider.
A negative-one character stops the read without another flag change.
The source stores the character BYTE before it reloads the capacity from the stream.
That order retains changes when the output aliases the capacity field.
Complete reads return the late element-count argument. Partial reads divide the completed byte count by the late element-size argument.

The source reuses five existing canonical native providers.
They are lock `1001A430`, unlock `1001A482`, copy `1001B3F0`, descriptor read `1001B1A6`, and refill `1001B0CA`.
The existing concrete-file proof now requires one actual CRT read owner from `rts_native_stream_read.obj`.
It still rejects duplicate owners and invented original table storage.

Private evidence is in `.local/physics/rts-native-stream-read`.
The fresh Support export reaches its completion marker, saves the project, and terminates with exit code zero.
The Support lease is released, with no active physics process.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and instruction address, complete compiled bodies, branch targets, typed calls, and cdecl returns.
The Debug and Release objects contain 211 and 262 body instructions, respectively.

The Release compiler also places the complete backend in the wrapper.
The proof covers that body and its two exclusive unlock call sites without adding a recovered-body count.
The checks retain WORD flag reads, post-copy stream reloads, post-store capacity reads, unsigned division, and full DWORD results.
The shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each recovered body and each canonical dependency.
The concrete-file, file-open, file-operation, startup-provider, and command-line regression proofs also pass in both configurations.

The directory dispatcher, directory providers, archive-open graph, and original tables still need recovery.
No original binary, file operation, lock callback, memory callback, host provider, or runtime fixture ran for this batch.
The static checks do not establish runtime filesystem closure.

## Directory and drive state

Ten complete RTS bodies add 668 code bytes, 196 native instructions, and 25 native calls.
The physics total is now 482, including 330 RTS bodies and 152 main-executable bodies.
The source files are `src/physics/rts_directory_dispatch.cpp` and `src/physics/rts_directory_state.cpp`.
The existing file-open graph now reaches actual directory and drive providers.
This batch adds no host filesystem adapter.

| Native address | Code bytes | Function |
| --- | ---: | --- |
| `10005880` | 25 | Get the directory through the native CRT provider |
| `10005A40` | 18 | Get the zero-based drive |
| `10005B00` | 20 | Set the zero-based drive |
| `10006140` | 101 | Dispatch the directory query |
| `100062C0` | 101 | Dispatch the drive query |
| `10006980` | 101 | Dispatch the drive change |
| `10007E60` | 61 | Save the directory at the next stack index |
| `10007EA0` | 47 | Restore the directory at the current stack index |
| `10007F50` | 97 | Dispatch the directory save |
| `10007FC0` | 97 | Dispatch the directory restore |

The five dispatchers compare each native predicate BYTE with one.
Their direct paths preserve full DWORD return values.
Their callback paths retain separate result slots and five-word argument frames.
The directory and drive arguments use addresses of the actual incoming slots.
The operation values are `F`, `12`, `1B`, `2`, and `3` (hexadecimal), respectively.
The unavailable path calls the actual provider, then returns zero.

The direct directory query requests `403` bytes (hexadecimal) from the existing canonical CRT provider at `10017F78`.
The drive query reloads its output pointer after the CRT call, stores the result minus one, and returns one.
The drive change adds one with DWORD wraparound and converts the complete native result to zero or one.

The directory save uses a signed comparison against seven.
It stores the next index before the directory call and uses a 513-byte stride with native DWORD arithmetic.
A failed directory call decrements the live counter with one native read-modify-write instruction.
The directory restore rejects negative indices, calls the actual directory-change provider, then reloads and decrements the live counter.
It preserves the complete callback result.

The writable counter at `1002B3C4` has one four-byte owner, initially negative one.
All six native references use DWORD accesses.
The directory buffer at `1003CED8` remains an unsized reference because its complete storage extent remains unproven.
The native CRT drive providers at `10017128` and `1001716B` remain genuine undefined dependencies.
The CRT directory provider and direct directory-change provider also remain undefined, without substitute implementations.

Private evidence is in `.local/physics/rts-directory-state`.
The fresh Support export completes, saves the project, and terminates with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native instruction byte and address, all complete compiled bodies, branch targets, typed relocations, and cdecl returns.
They cover all five callback frames, argument-slot addresses, native predicate values, and the counter owner.
The Debug and Release objects contain 473 and 266 body instructions, respectively.
Forty-five padding bytes remain outside the recovered bodies.
Four complete dependency exports supply 899 bytes and 317 instructions of evidence, without another recovered-body count.
The shared Debug and Release builds and archive proofs pass.
The file-open proof requires each of the five directory providers to have one actual owner in `rts_directory_dispatch.obj`.
The file-open, concrete-file, stream-read, startup-provider, and command-line regression proofs also pass in both configurations.

No original binary, filesystem operation, directory callback, host provider, or runtime fixture ran for this batch.
The remaining directory dispatcher, archive-open graph, original tables, and CRT providers still prevent runtime filesystem closure.
The main-executable `fileGetDir` declarations in `src/runtime/rts.h` and `src/graphics/main_image.cpp` still use the original DLL import.
Those callers do not yet bind the actual provider from this batch.

## Native CRT directory graph and main-image binding

Five complete RTS bodies add 489 code bytes, 173 native instructions, and 22 native calls.
The physics total is now 487, including 335 RTS bodies and 152 main-executable bodies.
The source files are `src/physics/rts_directory_crt.cpp` and `src/physics/rts_directory_crt_path.cpp`.
The graph uses the actual Win32 imports and existing canonical CRT providers.
It adds no data owner, host directory adapter, or replacement allocator.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `10017128` | `10017128` through `1001716A` | 67 | Get the one-based CRT drive number |
| `1001716B` | `1001716B` through `100171DD` | 115 | Set the one-based CRT drive number |
| `10017F78` | `10017F78` through `10017F9E` | 39 | Lock, get the directory, and unlock |
| `10017FC8` | `10017FC8` through `1001809C` | 213 | Get or allocate a directory string |
| `1001809D` | `1001809D` through `100180D3` | 55 | Inspect the native drive type |

The drive query uses a 260-byte local buffer and the actual `GetCurrentDirectoryA` import.
It requires a nonzero result and a colon at the second BYTE.
It passes the unsigned first BYTE to the canonical `toupper` provider and subtracts `40` (hexadecimal).

The drive change accepts signed values one through 31.
Invalid values set the CRT error to 13, then the DOS error to 15, and return negative one.
The valid path captures the drive before the canonical lock call.
It writes the directory string into the actual incoming argument word, without a replacement path buffer.
It clears BYTE two, writes the captured drive letter and colon, then calls the actual `SetCurrentDirectoryA` import.
A failed operation passes `GetLastError` to the canonical error mapper.
Both operation paths unlock and preserve the complete native result.

The directory wrapper reuses the existing canonical startup name for `10017F78`.
It reloads both incoming arguments after the lock call and preserves the complete pointer through the unlock call.
The shared backend retains the native argument-word path for nonzero drives and the actual drive-type query.
An invalid drive sets the DOS error before the CRT error, in the opposite order from the drive-change body.

The backend uses `GetFullPathNameA` or `GetCurrentDirectoryA` with a 260-byte local buffer.
Its length increment retains DWORD wraparound, followed by the native unsigned size limit.
It reloads the original output-pointer word only after the Win32 call and length checks.
One small native register fragment prevents the compiler's security cookie code from substituting an entry-time pointer copy.
The capacity comparisons remain signed, including the allocation-size choice.
The actual CRT allocator and string-copy providers retain their canonical owners.
The allocation and range errors remain 12 and 34, respectively.

The main-image binding now closes the import boundary from the previous checkpoint.
The native entry at `005CFD20` contains six bytes and jumps through IAT slot `006E96BC`.
That slot belongs to `rts.dll` and names `?fileGetDir@@YA?AW4success@@PAD@Z`.
RTS export ordinal 177 points to the actual provider at `10006140`.
The 249-byte main-image caller at `005D7A40` calls that import entry at `005D7A4F`.
Both complete bodies supply 105 instructions of binding evidence, without another recovered-body count.

The public declaration now uses a scoped linker alias to the existing actual physics provider.
The duplicate DLL-import declaration in `main_image.cpp` is removed.
The compiled caller uses a direct relative call and contains the exact alias directive, without an original DLL-import reference.
The Release compiler also places that caller in the existing decode body, and the proof covers both call sites.
No forwarder, substitute body, or new recovered function represents this binding.

Private evidence is in `.local/physics/rts-directory-crt`.
The fresh Main and Support exports complete, save their projects, and terminate with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native instruction byte and address, complete compiled bodies, branch targets, typed relocations, and cdecl returns.
They retain the actual Win32 import names, native argument-word strings, signed capacities, late reads, and error order.
The Debug and Release objects contain 344 and 225 body instructions, respectively.
The shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each recovered body and each canonical dependency.
The directory-state, file-open, concrete-file, stream-read, startup-provider, and command-line regression proofs also pass in both configurations.

No original binary, Win32 directory call, allocator callback, host provider, or runtime fixture ran for this batch.
The remaining directory dispatcher, direct directory-change body, archive-open graph, and original tables still prevent runtime filesystem closure.

## Directory operation and change checkpoint

Four complete RTS bodies add 1739 code bytes, 637 native instructions, and 53 native calls.
The physics total is now 491, including 339 RTS bodies and 152 main-executable bodies.
The three source files are `rts_directory_operation.cpp`, `rts_directory_change.cpp`, and `rts_directory_change_crt.cpp` in `src/physics`.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `10005290` | `10005290` through `100055B3` | 804 | Dispatch all 33 directory operations |
| `10007BB0` | `10007BB0` through `10007E55` | 678 | Change the native and alternate directory |
| `100181B0` | `100181B0` through `10018235` | 134 | Change the CRT directory and environment |
| `1001CBE0` | `1001CBE0` through `1001CC5A` | 123 | Convert a single-byte or multibyte character to uppercase |

The dispatcher retains every selector, raw DWORD argument, and native result width.
Case zero writes only a BYTE. Other cases write a DWORD through the late output-pointer read.
The 132-byte native switch table supplies evidence, without a new source data owner.
Unrecovered operation providers remain declarations, not replacement bodies.

The directory change retains signed drive-letter tests, alternate-root comparisons, bounded scans, and forward DWORD and BYTE copies.
It reuses the canonical network drive-prefix declaration and the existing directory and drive providers.
The alternate-directory paths remain unsized views, without invented buffer extents.
The only new data owner is the writable six-byte string `chdir` at `1002B3CC`.
The logging providers at `10007A70` and `10007A80` retain their existing network owners and add no body count.

The CRT backend uses the actual Win32 imports and a 261-byte directory request.
Its environment name occupies the actual incoming argument word, including under the Release compiler's security-cookie transformation.
The multibyte backend retains the original character tables, eight-argument conversion call, and mapped-byte order.

Private evidence is in `.local/physics/rts-directory-change`.
Fresh Support exports complete, save the project, and terminate with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and instruction address, complete compiled bodies, four private helpers, branch targets, and typed relocations.
The compiled objects contain 1089 and 684 instructions, respectively.
All 33 cases and two unsigned defaults pass symbolic argument, result-width, and late output-pointer checks.
Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each new body and the six-byte literal.
The directory-CRT, directory-state, file-open, concrete-file, stream-read, startup-provider, and command-line regression proofs pass in both configurations.

No original binary, Win32 directory operation, allocator callback, or runtime fixture ran.
The remaining directory-operation providers, archive graph, and original tables still prevent complete filesystem closure.

## File-mutation provider checkpoint

Six complete RTS bodies add 194 code bytes, 76 native instructions, and 12 native calls.
The physics total is now 497, including 345 RTS bodies and 152 main-executable bodies.
The source files are `src/physics/rts_file_mutations.cpp` and `src/physics/rts_file_mutations_crt.cpp`.
The graph closes three dispatcher operations with their actual CRT and Win32 providers.
It adds no data owner, host filesystem adapter, or replacement error mapper.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `10005670` | `10005670` through `10005687` | 24 | Convert the rename result to native success |
| `10005690` | `10005690` through `100056A2` | 19 | Convert the delete result to native success |
| `100058A0` | `100058A0` through `100058B2` | 19 | Convert the directory-create result to native success |
| `1001706F` | `1001706F` through `1001709C` | 46 | Rename with the actual `MoveFileA` import |
| `1001709D` | `1001709D` through `100170C6` | 42 | Delete with the actual `DeleteFileA` import |
| `100170D2` | `100170D2` through `100170FD` | 44 | Create a directory with the actual `CreateDirectoryA` import |

The CRT providers retain the original source, destination, and null security-attribute arguments.
A failed Win32 call reads `GetLastError` and passes a nonzero error to the canonical DOS error mapper.
A zero last-error value follows the native success path, even after a failed Win32 call.
Each dispatcher backend returns a complete DWORD, not a partial BYTE result.

Private evidence is in `.local/physics/rts-file-mutations`.
Fresh Support exports complete, save the project, and terminate with exit code zero.
Private Debug and Release compilations and static proofs pass.
The proofs cover every native byte and address, complete compiled bodies, branch targets, typed relocations, import identities, and argument order.
The compiled objects contain 182 and 87 instructions, respectively.

Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each new body and the canonical DOS error mapper.
The directory-change, directory-CRT, directory-state, file-open, concrete-file, stream-read, startup-provider, and command-line regression proofs pass in both configurations.

No original binary, filesystem operation, Win32 provider, or runtime fixture ran.
Eighteen dispatcher providers, the archive graph, and the original tables remain unresolved.

## Directory search and recursive-removal checkpoint

Twenty-two complete RTS bodies add 1580 code bytes, 577 native instructions, and 52 native calls.
The physics total is now 519, including 367 RTS bodies and 152 main-executable bodies.
The sources are the four `rts_directory_find` translation units and `src/physics/rts_directory_remove.cpp`.
The graph connects directory filtering, path-list searches, recursive removal, and the actual Win32 providers.

| Native address | Complete range | Code bytes | Function |
| --- | --- | ---: | --- |
| `100056B0` | `100056B0` through `100056DA` | 43 | Start a file search |
| `10005800` | `10005800` through `1000582F` | 48 | Start a directory search |
| `10005830` | `10005830` through `1000584D` | 30 | Continue a file search |
| `10005850` | `10005850` through `1000586D` | 30 | Continue a directory search |
| `100056E0` | `100056E0` through `100057FF` | 288 | Filter native search results |
| `10005E30` | `10005E30` through `10005E43` | 20 | Reset the search mode and close the finder |
| `100058C0` | `100058C0` through `10005A36` | 375 | Remove files and subdirectories recursively |
| `1000D0D0` | `1000D0D0` through `1000D0DC` | 13 | Close the finder handle |
| `1000D0E0` | `1000D0E0` through `1000D10D` | 46 | Start a single-pattern search |
| `1000D110` | `1000D110` through `1000D1AB` | 156 | Advance a semicolon-separated search path |
| `1000D1B0` | `1000D1B0` through `1000D266` | 183 | Start a multi-path search |
| `1000D270` | `1000D270` through `1000D2FD` | 142 | Continue the complete single-path or multi-path search |
| `1000D300` | `1000D300` through `1000D30E` | 15 | Read the attributes, with the native default |
| `1000D310` | `1000D310` through `1000D316` | 7 | Read the filename pointer |
| `10014CB0` | `10014CB0` through `10014CCD` | 30 | Close and invalidate the Win32 search handle |
| `10014CD0` | `10014CD0` through `10014D02` | 51 | Call the actual `FindFirstFileA` import |
| `10014D10` | `10014D10` through `10014D23` | 20 | Call the actual `FindNextFileA` import |
| `10014D70` | `10014D70` through `10014D7D` | 14 | Assign the native handle field |
| `10014D80` | `10014D80` through `10014D83` | 4 | Read the native handle field |
| `10014D90` | `10014D90` through `10014DA0` | 17 | Compare the handle with its invalid value |
| `10014DD0` | `10014DD0` through `10014DD5` | 6 | Set the invalid handle value |
| `100170FE` | `100170FE` through `10017127` | 42 | Call the actual `RemoveDirectoryA` import |

The search mode has one complete four-byte owner at `1003BDE8`.
Six distinct writable literals add 16 bytes at `1002B278`, `1002B27C`, `1002B280`, `1002B284`, `1002B286`, and `1002B288`.
The finder object at `1003BD78` remains an unsized view.
The four attribute DWORDs remain unsized read-only views, without invented scalar or table owners.

The search backend overwrites its actual incoming pattern word with the initial result.
Its cleanup condition reads that word again after later finder calls.
It captures the mode after the first finder call and reads the output pointer after the filename call.
Directory filtering retains the separate native comparisons for dot and parent entries.
The path-list backend reloads its cursor after the canonical bounded copy and retains forward BYTE copies.
The Win32 backend overwrites the actual incoming data-pointer word and invalidates the handle after a failed close.

Recursive removal captures its input only after the directory query.
It closes each search before deletion or recursion, then restarts the search.
The native failure paths restore the saved directory where required.
The final directory removal retains the CRT zero-last-error success behavior.
The existing directory-change, delete, string-search, bounded-copy, and DOS error providers retain their canonical owners.

Private evidence is in `.local/physics/rts-directory-remove`.
Fresh Support exports complete, save the project, and terminate with exit code zero.
Private Debug and Release compilations and static proofs pass.
They cover every native byte and address, all complete compiled bodies and helpers, branch targets, typed relocations, and native return cleanup.
Debug contains 1108 body instructions and 182 helper instructions. Release contains 678 body instructions and 136 helper instructions.

Ten symbolic native/current traces cover early failures, search restarts, dot filtering, recursion, directory restoration, and final removal results.
The traces change the incoming path after the directory query to check the native late read.
A changed failure branch fails the workflow comparison.
No newly compiled filesystem function or opaque provider runs during these checks.

Shared Debug and Release builds and archive proofs pass.
Both configurations retain one actual owner for each new body and each of the seven data objects.
The finder and attribute views remain unowned.
The file-mutation, directory-change, directory-CRT, directory-state, file-open, concrete-file, stream-read, startup-provider, and command-line regression proofs pass in both configurations.

No original binary, Win32 filesystem operation, search callback, or runtime fixture ran.
Thirteen dispatcher providers, the finder initialization graph, the four attribute views, and the archive graph still prevent complete filesystem closure.

## Raw-file creation and cleanup

This batch adds eight complete RTS bodies, with 549 native bytes, 193 instructions, and 18 calls.
The physics total is 527 bodies, with 375 RTS bodies and 152 Main bodies.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `10005660` | `10005660` through `10005664` | 5 | Tail-jump to the creator |
| `10006DF0` | `10006DF0` through `10006E7A` | 139 | Create and register a stream object |
| `10007940` | `10007940` through `100079C4` | 133 | Insert into the native file pool |
| `100079D0` | `100079D0` through `100079F5` | 38 | Remove all matching active entries |
| `10006D40` | `10006D40` through `10006D5F` | 32 | Close and destroy the stream base |
| `10006D60` | `10006D60` through `10006DE7` | 136 | Close the native stream and remove its entry |
| `10007B20` | `10007B20` through `10007B3F` | 32 | Delete the base object |
| `10007B40` | `10007B40` through `10007B61` | 34 | Destroy and delete the stream object |

Four writable literals at `1002B2CC`, `1002B2D4`, `1002B338`, and `1002B380` have complete owners, with 148 bytes.
The file pool and virtual tables retain their canonical unsized views.
The allocator, constructor, opener, formatter, logger, stream close, and memory release retain their canonical providers.

The creator retains late reads of the actual filename and output words.
Its dispatcher entry retains the native tail-jump, without an extra argument copy.
Pool exhaustion does not change successful file creation.
A failed stream close clears the stream pointer but retains the active flag and registry entry.
Destruction retains both virtual-table transitions and the late deletion-flags BYTE read.

Private evidence is in `.local/physics/rts-file-create`.
The fresh Support export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 424 body instructions and 35 helper instructions. Release contains 282 body instructions and 32 helper instructions.
Twenty-one native/current instruction traces cover creation, cleanup, registry exhaustion, duplicate entries, callback changes, and failure paths.
A changed allocation branch fails the comparison in both configurations.

Shared Debug and Release archive proofs pass, with one actual owner for every new body and data object.
The dispatcher, file-open, concrete-file, mutation, directory-CRT, directory-state, removal, stream-read, startup-provider, and command-line regression proofs pass in both configurations.
No original binary, filesystem provider, allocator, formatter, or runtime fixture ran.
Twelve dispatcher providers, the finder initialization graph, the attribute views, and the archive graph still prevent complete filesystem closure.

## Finder startup and destruction

This batch adds twelve complete RTS bodies, with 237 native bytes, 87 instructions, and 11 calls.
The physics total is 539 bodies, with 387 RTS bodies and 152 Main bodies.
It adds no data owner. The canonical finder state remains an unsized view.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `10005200` | `10005200` through `10005209` | 10 | Initialize the finder and register its finalizer |
| `10005210` | `10005210` through `10005219` | 10 | Construct the actual global finder |
| `10005220` | `10005220` through `1000522B` | 12 | Register the actual finalizer with the CRT |
| `10005230` | `10005230` through `10005239` | 10 | Destroy the actual global finder |
| `1000D060` | `1000D060` through `1000D091` | 50 | Allocate and construct the finder state |
| `1000D0A0` | `1000D0A0` through `1000D0CA` | 43 | Release the data buffer and handle object |
| `10014CA0` | `10014CA0` through `10014CAD` | 14 | Construct the finder handle |
| `10014DE0` | `10014DE0` through `10014DF0` | 17 | Construct the handle wrapper |
| `10014D30` | `10014D30` through `10014D46` | 23 | Initialize the handle and conditional sentinel |
| `10014D60` | `10014D60` through `10014D60` | 1 | Retain the actual empty access destructor |
| `10001850` | `10001850` through `1000186C` | 29 | Allocate through the actual incoming size word |
| `10001830` | `10001830` through `10001841` | 18 | Retain the native null check and release tail |

The native CRT pointer at `1002B00C` names `10005200`.
The existing compiled initializer table binds that entry to the new body through its exact relocation.
The allocator, memory release, and exit-registration providers retain their canonical owners.
The finder constructor retains both allocations and the original partial-failure state.
The access constructor leaves the sentinel word unchanged for ordinary nonzero handles.

The destructor reads the handle pointer after the data-release callback.
It frees both allocations without adding a search-close operation or clearing the stored pointers.
The allocation helper retains the actual incoming size word as its output word.
The native delete helper retains its argument-word store and direct release tail.

Private evidence is in `.local/physics/rts-finder-lifecycle`.
The fresh Support export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 207 body instructions and 12 helper instructions. Release contains 136 body instructions and 12 helper instructions.
Twenty-eight native/current instruction traces cover startup, partial allocations, sentinels, late handle changes, deletion, and registration.
A changed constructor branch fails the comparison in both configurations.

Shared Debug and Release archive proofs pass.
Every new body and each canonical code provider retain one actual owner. The finder view remains unowned.
The removal, directory-change, file-create, mutation, directory-state, directory-CRT, CRT-data, and CRT-readable regression proofs pass in both configurations.
No original binary, filesystem provider, allocator, exit callback, or runtime fixture ran.
Twelve dispatcher providers, the finder storage view, the attribute views, and the archive graph still prevent complete filesystem closure.

## Native stream positioning and writes

This batch adds 21 complete RTS bodies, with 1494 native bytes, 576 instructions, and 36 calls.
The physics total is 560 bodies, with 408 RTS bodies and 152 Main bodies.
It adds no data owner. The canonical stream virtual table remains an unsized view.

| Address | Complete native range | Bytes | Provider |
| --- | --- | --- | --- |
| `1001730A` | `1001730A` through `1001732B` | 34 | `rts_tell_stream_1001730a` |
| `1001732C` | `1001732C` through `1001748C` | 353 | `rts_tell_stream_locked_1001732c` |
| `100175A4` | `100175A4` through `100175CF` | 44 | `rts_seek_stream_100175a4` |
| `100175D0` | `100175D0` through `1001765C` | 141 | `rts_seek_stream_locked_100175d0` |
| `1001765D` | `1001765D` through `1001768B` | 47 | `rts_write_stream_1001765d` |
| `1001768C` | `1001768C` through `10017795` | 266 | `rts_write_stream_locked_1001768c` |
| `10006FC0` | `10006FC0` through `10006FEF` | 48 | `position_10006fc0` |
| `10007180` | `10007180` through `100071C8` | 73 | `read_exact_10007180` |
| `100071D0` | `100071D0` through `10007206` | 55 | `seek_current_100071d0` |
| `10007210` | `10007210` through `10007248` | 57 | `seek_end_10007210` |
| `10007250` | `10007250` through `10007286` | 55 | `seek_start_10007250` |
| `10007290` | `10007290` through `100072FD` | 110 | `size_10007290` |
| `10007300` | `10007300` through `10007348` | 73 | `write_exact_10007300` |
| `10007AA0` | `10007AA0` through `10007AA3` | 4 | `name_10007aa0` |
| `10007AB0` | `10007AB0` through `10007AD6` | 39 | `set_name_10007ab0` |
| `10007AE0` | `10007AE0` through `10007AEA` | 11 | `suffix_10007ae0` |
| `10005870` | `10005870` through `10005878` | 9 | `rts_directory_raw_10005870` |
| `10005A90` | `10005A90` through `10005AA8` | 25 | `rts_directory_raw_10005a90` |
| `10005AD0` | `10005AD0` through `10005ADE` | 15 | `rts_directory_raw_10005ad0` |
| `10005AE0` | `10005AE0` through `10005AEE` | 15 | `rts_directory_raw_10005ae0` |
| `10005B30` | `10005B30` through `10005B43` | 20 | `rts_directory_raw_10005b30` |

The graph recovers CRT tell, seek, and write operations, ten concrete-file methods, and five directory virtual dispatchers.
The wrappers preserve captured or late argument reads across lock callbacks.
Tell retains its actual incoming scratch word, fixed newline-scan limit, and late low-level page reload.
Seek retains the actual distance-word update after tell and its late read after flush.
Write retains the initial WORD flag read, later DWORD reads, signed character input, and late buffer changes.

The two locked providers retain separate native call boundaries to prevent compiler inlining from merging incoming argument words.
The concrete-file methods retain every failure gate and the captured stream across size queries.
All five dispatchers match their complete native bytes, including the position tail jump and full result values.
Existing lock, low-level seek, write, character, copy, and read providers retain their canonical owners.

Private evidence is in `.local/physics/rts-stream-operations`.
The fresh Support export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 1120 body instructions and 28 helper instructions. Release contains 707 body instructions and 24 helper instructions.
Sixty-four native/current instruction traces cover failures, callback changes, actual incoming scratch words, locking, and virtual-call composition.
A changed negative-result branch fails the comparison in both configurations.

Shared Debug and Release archive proofs pass, with one owner for each body and canonical code provider.
The file-create, stream-read, concrete-file, file-mutation, finder, runtime-startup, formatter-output, and startup-provider regression proofs pass in both configurations.
No original binary, filesystem provider, allocator, formatter, or runtime fixture ran.
The stream-table view, remaining dispatcher providers, attribute views, and archive graph still prevent complete filesystem closure.

## Remaining non-archive file dispatcher paths

This batch adds six complete RTS bodies, with 345 native bytes, 134 instructions, and 16 calls.
The physics total is 566 bodies, with 414 RTS bodies and 152 Main bodies.
It adds no data owner. Three literal views, the callback view, and the file-pool view remain unsized and unowned.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `10005A60` | `10005A60` through `10005A64` | 5 | Retain the mode-two creation tail |
| `10005A80` | `10005A80` through `10005A84` | 5 | Retain the mode-eight creation tail |
| `10006FF0` | `10006FF0` through `1000707A` | 139 | Construct and register a mode-two stream file |
| `10007080` | `10007080` through `1000710A` | 139 | Construct and register a mode-eight stream file |
| `10005E50` | `10005E50` through `10005E79` | 42 | Open and close a file with its native partial-EAX result |
| `10006330` | `10006330` through `1000633E` | 15 | Set the actual failed-load callback |

Both creation paths retain allocation, construction, open, registry insertion, active-state publication, and optional logging.
Failure uses the actual virtual deleting-destructor slot.
The name remains captured after allocation. The output pointer remains a late read after registry callbacks.
Registry exhaustion does not change native success.

The file-exists path retains all close-result bits except AL, which becomes one.
Both tail entries and the complete file-exists body match the original bytes after exact canonical relocation binding.
The setter updates the existing callback view without a new storage owner.
All code dependencies retain their canonical providers.

Private evidence is in `.local/physics/rts-file-dispatch-closure`.
The fresh Support export saves the project and terminates with exit code zero.
Private Debug and Release compilations and whole PE, Ghidra, and COFF proofs pass.
Debug contains 243 body instructions and 12 helper instructions. Release contains 147 body instructions and 12 helper instructions.
Forty-four native/current instruction traces cover failure paths, callback changes, argument aliases, full results, logging, and tail composition.
A changed allocation-success branch fails the comparison in both configurations.

Shared Debug and Release archive proofs pass, with one owner for every new body and canonical code provider.
The file-create, directory-dispatch, profile-open, and runtime-startup regression proofs pass in both configurations.
No original binary, filesystem provider, allocator, logger, virtual destructor, or runtime fixture ran.
Only the three archive-enumeration dispatcher targets remain unresolved. Their complete archive-manager, parser, string, and tree dependencies remain separate work.
The original tables and storage views still prevent complete filesystem closure.

## Archive key storage and ordered-tree prerequisite

This batch adds 24 complete RTS bodies, with 2206 native bytes, 877 instructions, and 32 calls.
The physics total is 590 bodies, with 438 RTS bodies and 152 Main bodies.
The batch adds no data owner. Four allocator, guard, and literal views remain unsized and unowned.

| Address | Complete native range | Bytes | Purpose |
| --- | --- | --- | --- |
| `1000A9A0` | `1000A9A0` through `1000A9D8` | 57 | Copy the key record |
| `1000A9E0` | `1000A9E0` through `1000A9F8` | 25 | Copy the shared key |
| `1000AA00` | `1000AA00` through `1000AB0D` | 270 | Construct text storage |
| `1000AB30` | `1000AB30` through `1000AB58` | 41 | Clear the key |
| `1000AB60` | `1000AB60` through `1000AB73` | 20 | Return terminated text |
| `1000AB80` | `1000AB80` through `1000ABDF` | 96 | Compare key equality |
| `1000AC30` | `1000AC30` through `1000AC42` | 19 | Copy a buffer reference |
| `1000AC50` | `1000AC50` through `1000AC7E` | 47 | Assign a buffer reference |
| `1000AC80` | `1000AC80` through `1000ACA0` | 33 | Clear a buffer reference |
| `1000ACB0` | `1000ACB0` through `1000ACC8` | 25 | Release shared storage |
| `1000ACD0` | `1000ACD0` through `1000ACD0` | 1 | Retain the genuine empty buffer hook |
| `1000ACE0` | `1000ACE0` through `1000ACF8` | 25 | Measure text |
| `1000AD00` | `1000AD00` through `1000AD22` | 35 | Copy forward in DWORD and BYTE units |
| `1000AD30` | `1000AD30` through `1000ADE9` | 186 | Allocate and copy text |
| `1000ADF0` | `1000ADF0` through `1000AE9D` | 174 | Order signed key bytes |
| `1000AEA0` | `1000AEA0` through `1000AEB0` | 17 | Retain shared storage |
| `1000AEC0` | `1000AEC0` through `1000AEFA` | 59 | Initialize and fill storage |
| `1000A580` | `1000A580` through `1000A5AD` | 46 | Find the first tree node |
| `1000A5B0` | `1000A5B0` through `1000A5BB` | 12 | Return the tree sentinel |
| `1000A5C0` | `1000A5C0` through `1000A6AB` | 236 | Find a key by lower bound |
| `1000A6B0` | `1000A6B0` through `1000A8EB` | 572 | Allocate, insert, and rebalance a tree node |
| `1000A8F0` | `1000A8F0` through `1000A997` | 168 | Recursively clear tree nodes |
| `1000ABE0` | `1000ABE0` through `1000AC08` | 41 | Acquire the guarded allocator view |
| `1000AC10` | `1000AC10` through `1000AC10` | 1 | Retain the genuine empty exit callback |

Readable C++ retains reference-count changes, forward copies, signed ordering, wrapped allocation sizes, tree rotations, and recursive teardown.
The comparison results retain the native pointer-derived upper EAX bytes.
The constructor and copy allocator retain their actual incoming fill and reference words.
A narrow parameter-lifetime guard prevents Release from reusing readonly incoming key words for local pointer storage.
The two empty callbacks match their complete native one-byte RET bodies.
All allocator, node initializer, free, registration, and node-name dependencies retain their canonical providers.

Private evidence is in `.local/physics/rts-archive-key-tree`.
The fresh Support export saves the project and terminates with exit code zero.
Private Debug and Release compilation and whole PE, Ghidra, and COFF checks pass.
Debug contains 2536 body instructions and 400 helper instructions. Release contains 1016 body instructions and 200 helper instructions.
The 110 bounded native/current instruction traces compare provider tuples, complete non-stack memory, results, and actual incoming words.
The cases cover failures, signed bytes, partial EAX results, forward-copy overlap, callback changes, insertion rotations, lookup, and reentrant teardown.
Changed allocation size, signed comparison, and root-color instructions each fail the comparison.
These bounded checks do not establish exhaustive runtime equivalence.

Shared Debug and Release builds and archive checks pass, with one exact definition for each body and canonical code provider.
The file-create, directory-dispatch, profile-open, and runtime-startup regression pairs also pass.
No original binary, filesystem provider, allocator, callback, or runtime fixture ran.
The next section recovers the archive manager, parser, and three archive-enumeration dispatcher bodies.
The original tables and storage views still prevent complete filesystem closure.

## Archive enumeration and manager lifecycle

This batch adds 25 complete RTS bodies, with 4890 native bytes, 1677 instructions, and 135 calls.
The physics total is 615 bodies, with 463 RTS bodies and 152 Main bodies.
Seven source files contain the manager lifecycle, parser, lookup, registration, enumeration, logging, and public file dispatch.
The batch adds no data owner. Twelve new manager, iterator, pattern, mode, and text views remain unsized and unowned.

| Address | Bytes | Purpose |
| --- | --- | --- |
| `10008360` | 38 | Start enumeration and publish its exact-success byte |
| `10008390` | 129 | Dispatch archive enumeration with directory fallback |
| `10008420` | 16 | Continue enumeration |
| `10008430` | 25 | Finish enumeration and return the full value one |
| `10008740` | 643 | Open or reuse an archive and find its first matching entry |
| `100089D0` | 245 | Filter and advance the archive iterator |
| `10009330` | 246 | Build the archive name from the selected directory |
| `10009950` | 775 | Register a file, normalize names, and parse its entries |
| `10009C60` | 281 | Release a file, its names, and its entry tree |
| `10009D80` | 58 | Find an active file record |
| `10009DC0` | 548 | Find an archive by drive and normalized names |
| `1000A030` | 1150 | Parse fixed-size and variable-size archive records |
| `100091F0` | 119 | Format and write a lower-case entry name |
| `10009270` | 40 | Write measured log text |
| `1001699A` | 40 | Test the original upper-case character flag |
| `10006760` | 27 | Read a signed two-byte value with exact-success testing |
| `100067E0` | 27 | Read a four-byte value with exact-success testing |
| `10007A50` | 3 | Retain the genuine partial-AL logging result |
| `10009870` | 63 | Initialize all twenty manager records |
| `100098B0` | 42 | Release files selected by the global active bytes |
| `100098E0` | 107 | Destroy the records in reverse order |
| `10009FF0` | 29 | Reset active flags, references, and record fields |
| `1000A010` | 27 | Check whether every record is inactive |
| `100060D0` | 101 | Dispatch the public file-position request |
| `10006A80` | 111 | Dispatch the public file-write request |

The file-position body has complete ranges `100060D0` through `100060F6` and `10006100` through `1000613D`.
The file-write body has complete ranges `10006A80` through `10006AA6` and `10006AB0` through `10006AF7`.
Their narrow entry shells retain the original direct tail frames and their actual incoming words.
Each first fifteen-byte sequence matches the native bytes after exact canonical relocation binding.
The appended tails enter readable C++ slow helpers without creating another argument frame. These implementation helpers add no recovered-body count.

Readable C++ retains the 61-byte record stride, reference counts, eviction order, forward copies, wrapped allocation sizes, and recursive teardown.
The parser retains its overlapping 108-byte scratch frame, signed two-byte counts, metadata widths, and late callback reads.
Enumeration retains the native failure cleanup, successful drive retention, first-result repetition, and iterator-allocation fault path.
Explicit incoming-word views prevent compiler security instrumentation from replacing late argument reads with private pointer copies.
The logging predicate matches its complete three-byte partial-AL body.

Private evidence is in `.local/physics/rts-archive-manager`.
The fresh Support exports save the project and terminate with exit code zero.
Private Debug and Release compilation and whole PE, Ghidra, and COFF checks pass.
Debug contains 3915 body instructions and 1166 helper instructions. Release contains 1819 body instructions and 637 helper instructions.
All local transitive includes receive object-freshness checks.

The 128 bounded workflow cases pass in both configurations.
They compare callback tuples, results, complete non-stack memory, and the actual argument words after each top-level invocation.
Cases cover fixed and variable records, allocation and read failures, late count changes, registration, eviction, lookup, enumeration, and cleanup.
Registration binds its local key-reference argument to the actual text constructor result plus four before comparing the referenced value.
The native key-reference location also matches the original entry stack pointer minus four.
These bounded checks do not establish exhaustive runtime equivalence or every possible stack alias.

Ten supplemental cases statically trace the canonical 39-byte last-character search body in both configurations.
Its compiled bytes match the complete RTS body. The existing exact linker alias retains the Main provider without another implementation.
Changed record allocation size, predicate width, and full read-result comparison each fail the bounded checks in both configurations.
The declaration audit finds one canonical dispatcher caller of `10008430`. It ignores the returned value, as the original caller does.
Both private configurations recompile that caller with the corrected four-byte result declaration.

The successor declaration at `100024C0` now aliases the existing menu-tree provider after complete ABI and node-layout review.
This reuses its complete 43-byte native body without adding another implementation or recovered-body count.

Shared Debug and Release builds and complete archive proofs pass, with one exact definition for each body and canonical provider.
Both configurations pass all 128 workflow cases, six direct canonical-successor cases, and three changed-instruction rejection checks.
The five affected Debug and Release regression pairs pass for keys, trees, file creation, directory dispatch, profile opening, and runtime startup.
No original binary, filesystem provider, allocator, callback, or runtime fixture ran.
Archive-backed file opening and reading remain unrecovered. The original manager, tables, and storage views remain unowned.
This batch does not establish complete filesystem closure.

## Archive-backed file reads and native decompression

Forty complete bodies add 6,393 native bytes, 2,195 instructions, and 136 calls.
The physics total becomes 655 bodies, with 503 RTS bodies and 152 Main bodies.

| Address | Bytes | Function |
| --- | ---: | --- |
| `100092A0` | 138 | `open_100092a0` |
| `10008DF0` | 1021 | `open_entry_10008df0` |
| `10008AD0` | 239 | `read_at_most_10008ad0` |
| `10009810` | 93 | `synchronize_10009810` |
| `10008690` | 108 | `close_10008690` |
| `10008630` | 41 | `destroy_10008630` |
| `1000A4E0` | 34 | `delete_1000a4e0` |
| `10008BC0` | 338 | `read_exact_10008bc0` |
| `10008DC0` | 5 | `reject_write_10008dc0` |
| `10008D90` | 46 | `seek_start_10008d90` |
| `10008D60` | 48 | `seek_end_10008d60` |
| `10008D20` | 58 | `seek_current_10008d20` |
| `10008700` | 19 | `position_10008700` |
| `10008DD0` | 19 | `size_10008dd0` |
| `10006600` | 111 | `rts_archive_read_at_most_10006600` |
| `10003340` | 77 | `construct_10003340` |
| `10003390` | 234 | `rts_archive_buffer_acquire_10003390` |
| `10003480` | 39 | `destroy_10003480` |
| `100034B0` | 130 | `rts_archive_buffer_release_100034b0` |
| `10003540` | 260 | `remove_10003540` |
| `10003710` | 78 | `reserve_10003710` |
| `10003760` | 282 | `activate_10003760` |
| `10003880` | 16 | `rts_archive_cached_bytes_10003880` |
| `10003A30` | 18 | `rts_archive_release_compressed_10003a30` |
| `10003A50` | 247 | `rts_archive_read_compressed_10003a50` |
| `10003B50` | 67 | `rts_archive_decode_input_10003b50` |
| `10003BA0` | 52 | `rts_archive_decode_output_10003ba0` |
| `10003BE0` | 220 | `rts_archive_read_compressed_exact_10003be0` |
| `10003F70` | 532 | `insert_10003f70` |
| `10004250` | 41 | `rts_archive_cache_allocator_10004250` |
| `10004280` | 1 | `rts_archive_cache_exit_10004280` |
| `10016020` | 373 | `rts_explode_10016020` |
| `100161A0` | 250 | `rts_explode_expand_100161a0` |
| `100162A0` | 426 | `rts_explode_token_100162a0` |
| `10016450` | 126 | `rts_explode_distance_10016450` |
| `100164D0` | 144 | `rts_explode_bits_100164d0` |
| `10016560` | 58 | `rts_explode_lookup_10016560` |
| `100165A0` | 244 | `rts_explode_literals_100165a0` |
| `100166A0` | 55 | `rts_explode_copy_100166a0` |
| `10005C60` | 105 | `rts_archive_create_report_10005c60` |

The source retains cached and new archive opens, name normalization, log creation, entry lookup, reads, seeks, and release.
Exact reads retain the original partial-read success rule for oversized requests. Negative seek values retain the native signed comparisons.
The cache retains allocation failures, ordered-tree changes, eviction, reference counts, and low-byte results.
The sixteen-byte cached-buffer function preserves the caller's live EDX as the returned high word.

The eight decompression bodies implement the original PKWARE decoding path, including lookup tables, bit refill, token expansion, copies, and error results.
They do not call a replacement decompression library.
The compressed-read scratch region retains its sixteen-byte callback packet beside the 12,596-byte decoder work area.
The output callback publishes progress between the DWORD copy and BYTE tail.
The initializer captures all four original input words before the first work-field store.
Explicit incoming-word views keep their own frames in optimized code. Allocation failure does not read an unwritten output slot.

Two existing dispatchers at `10005BF0` and `10006680` also retain their original incoming words and adjacent result packet.
These corrections add no body count. The size dispatcher at `100069F0` remains unchanged.

The new create dispatcher at `10005C60` reuses the canonical raw creator.
The six-byte Main import at `005CFE04` resolves through import slot `006E9624` to the 249-byte RTS removal body at `10012AF0`.
An exact linker alias reuses the existing menu-tree implementation and its 638-byte fixup. Neither receives another body count.

Evidence remains in `.local/physics/rts-archive-file`.
Independent source and native instruction review covers all forty bodies and the affected canonical dispatch and tree providers.
The checks compare original PE bytes, complete Ghidra streams, compiled COFF bodies, calling conventions, cleanup, and provider identities.
All new archive state, strings, decoder tables, and cache storage remain undefined and unsized. No new data owner enters the count.

Private Debug and Release builds and complete-body checks pass, including forty-nine existing canonical manager and key dependencies.
Each configuration passes 244 bounded native/current instruction comparisons.
They cover decoder modes, table construction, refill, dispatch, allocation failures, cache trees, file modes, reads, seeks, opens, and cleanup.
The decompression cases load the exact eight native table spans. Earlier comparisons with missing table data are excluded.

Two changed compiled instructions reject lost EDX packing and an incorrect low-byte dispatch comparison.
Two changed native-instruction cases reject a late input reload and a read from an unwritten allocation output.

Shared Debug and Release builds and all 244-case proofs pass, including unique archive owners for new and reused dependencies.
Six scoped regression pairs pass for archive management, file creation, directory dispatch, profile operations, profile opening, and runtime startup.
File-operation checks retain six native bodies, three direct providers, both corrected raw tails, and all thirty-six interface routes.
Successful composed decode cases also verify literal A and a produced count of one.

Read-only string and decoder-table reads reject missing fixture bytes.
The native archive-log predicate returns zero, so the report-writing branch is not traversed by the open cases.

These bounded static checks do not establish general integer equivalence, arbitrary stack aliases, operating-system faults, or runtime equivalence.
No original binary, filesystem provider, allocator, callback, or new runtime fixture runs.
The public existence path and decode-cache startup remain separate unresolved dependencies. This batch does not establish complete filesystem closure.

### Native Archive transferBytes bridge

The missing provider `10001E20..10001E56` contains 55 bytes and 21 instructions.
The adopted vertex serializer reaches it through Main call `005E0C07`, thunk `005CFF5A`, and import cell `006E970C`.
The actual RTS export is `?transferBytes@Archive@@QAE?AW4success@@PAXI@Z`, ordinal 278.

The first read samples a full unaligned DWORD at receiver byte offset five.
Zero selects genuine read provider `10006680`. Every other DWORD selects genuine write provider `10006A80`.
Each route samples the public count before the public buffer.
The read route pushes that count before it samples the receiver's file word, at ESP S minus four.
The write route samples the file word before any outgoing push, at ESP S.
These orders differ when the receiver aliases an outgoing stack word.

Both providers enter at S minus sixteen with `(file, buffer, count)` and the retained mode TEST flags.
Their EAX, ECX, and EDX roles differ between routes.
Each continuation retains raw provider EAX, sets return flags with ADD ESP,twelve, and returns through actual stack memory with RET eight.
The existing native file-provider declarations and definitions remain genuine dependencies, without host file substitutes.

The receipt is `.local/physics/rts-archive-transfer-bytes-contract-v1/contract-01.json`.
Its SHA-256 is `e165a7c1a4a108f0f9e5cc1ca89774ca1fd14bbe7fd47e9e35b09675f7f1461b`.
All 44 input identities remain unchanged. Fifty-five changed-input controls fail.
Independent inspection agrees with the original bytes, direct edges, import/export chain, provider packets, aliases, and flags.
The annotations describe this fixed native sequence, not an independent x86-semantics proof or executable provider model.

The first readable source hypothesis remains private and unqualified.
No canonical implementation, complete Archive type, storage owner, normal build, runtime execution, or recovery credit follows.

### First private Archive transferBytes check

The first fixed compiler pair passes, but equal byte counts do not establish a native match.
Both actual bodies contain 55 bytes and 23 instructions, rather than the native 21 instructions.
The added ESI save precedes the mode read. The count push precedes the branch and buffer sample.
Both file samples occur at S minus eight, instead of native S minus four or S.
The providers enter at S minus twenty, instead of S minus sixteen.

For matching samples, the read-provider EAX, ECX, EDX, and mode TEST flags match.
The write-provider registers differ. Its EAX, ECX, and EDX hold count, buffer, and file instead of buffer, file, and count.
The actual epilogue adds twelve to ESP before a separate saved-ESI read.
Its ADD flags differ generally from native flags. At entry ESP `1000h`, native AF is one and actual AF is zero.
Both RET eight instructions retain their preceding ADD flags.

The receipt is `.local/physics/rts-archive-transfer-bytes-compile-v1/observation-01.json`.
Its SHA-256 is `830048dd708db7ed71a43f2da40655190ed1358fbbae446d970e9ec1d772d53f`.
All 325 receipt identities and three nested source identities match.
The complete objects contain 21,440 Debug bytes and 2,103 Release bytes, with ten physical regions each.
Twenty-six native controls fail. Per configuration, 36 object controls and nine physical controls fail.
Independent inspection agrees with the complete objects, genuine provider bindings, fixed instruction ledgers, and stated matches and differences.

The initial SDK-comment scanner failure and separate corrected preparer remain intact. Neither changes the compiler context or native acceptance requirements.
No source variant, compiler retry, canonical implementation, normal build, runtime execution, or recovery credit follows.

### Native failed-load callback setter

RTS export `fileSetFailedLoadCallback`, ordinal 205, occupies `10006360..10006386` and `10006390..100063CD`.
The complete union contains 101 bytes and 28 instructions. Nine intervening NOP bytes remain excluded.
The adopted track-startup caller reaches it through Main thunk `005CFF24` and IAT cell `006E950C`.

Both predicates compare only AL with exactly one. Every reached indirect call reads its actual mutable provider cell freshly.
The direct route tail-jumps to existing backend `10006330` without another return word.
The unavailable route calls its provider, then clears full EAX.
The dispatch route passes operation `10005290`, a result pointer, and a five-word argument frame containing operation four.
Its provider enters at S-40, where S is setter entry ESP.

The frame contains the address of the public callback word, not an early callback-value snapshot.
The result slot at S-24 receives no local initialization. The body reads its actual bytes after the provider returns.
An unwritten slot does not imply zero or success. Provider EAX is not the setter's dispatch result.
Provider-left registers, flags, memory, and state remain unresolved except where a local instruction changes them.
The final ADD supplies dispatch-return arithmetic flags.

The native receipt is `.local/physics/rts-set-failed-load-callback-frontier-v1/audit-v2-01.json`.
Its SHA-256 is `18bcad1b28f2dae177539be75ca52394d10bcb492a20a82633bd65a2f3ece281`.
All 57 original audit identities match. Ninety-three changed-input controls fail, and independent static inspection agrees.
The separate corrective-driver receipt retains six own identities, without adding them to the original audit ledger.
Its SHA-256 is `e371b23b5dc1d309801e86f7ab00d554d67c78fabae38eb1965c17b75cbdbcfc`.

The first audit stopped at a mistyped reader hash before native checks. Its files remain unchanged.
The reviewed wrapper corrects that literal and redirects only the three receipt-name references.
The native checks and controls remain unchanged. Their annotations are not an independent x86 emulator or provider proof.
No source implementation, new owner, normal build, component replacement, or recovery credit follows.

## Archive existence and cache lifecycle

Fifteen complete bodies add 1,674 native bytes, 533 instructions, and sixty-five calls. The physics total becomes 670 bodies.

| Address | Function | Bytes |
| --- | --- | ---: |
| `10008350` | Public archive existence tail | 5 |
| `10008730` | Archive existence bridge | 5 |
| `100096F0` | Archive existence search | 283 |
| `10005E80` | Physical file existence dispatch | 97 |
| `10005B50` | File initialization getter | 6 |
| `10006B00` | Public cache flush tail | 5 |
| `10008110` | Archive startup | 89 |
| `10008170` | Archive configuration | 367 |
| `100082E0` | Archive shutdown | 94 |
| `10003890` | Decode-cache startup | 172 |
| `10003940` | Decode-cache flush | 20 |
| `10003960` | Buffer-chain cleanup | 108 |
| `100039D0` | Decode-cache shutdown | 93 |
| `10003650` | Cache entry and tree cleanup | 191 |
| `100041C0` | Recursive cache-tree deletion | 139 |

The public existence path now reaches physical and archive-backed searches through genuine native tails.
The search retains the original incoming name word, drive selection, alternate-drive gates, 304-byte scratch region, cleanup, and partial-byte result.
The physical dispatcher retains its actual incoming pointer and adjacent BYTE-result packet.
The initialization getter changes only AL and retains the upper return bits.

Archive startup calls decode-cache startup before configuration. Archive shutdown calls cache cleanup and the existing canonical file and manager providers.
The cache retains both allocation attempts, publication order, LRU and tree cleanup, late guard reload, and late buffer-head reload.
The shutdown path retains the native dangling cache word. The source adds no repair or extra lifetime policy.
Configuration parsing retains the contiguous character, file-handle, and count scratch region.
The canonical string, character, home-directory, and directory-change providers read none of the unused pending argument words.
The bounded read-footprint audit supports their normal calls without a physical-frame identity claim.

The existing 41-byte destructor at `10008630` also receives a full-return correction, without another body count.
The new existence caller consumes its upper EAX bits. A narrow capture retains the actual free result before the final table store.
All new state, cache, and string views remain undefined and unsized. No new data owner enters the count.

Private evidence remains in `.local/physics/rts-archive-exists` and `.local/physics/rts-archive-file`.
Complete source and native instruction review passes. Private Debug and Release PE, Ghidra, COFF, typed-interface, tail, and provider checks pass.
Each configuration passes 109 bounded comparisons with composed native and compiled bodies.
Constant oracles cover complete getter, existence, and destructor returns, repeated exit registration, and both buffer chains after callback changes.
Four changed compiled instructions fail the same checks. They affect return width, result adjacency, character adjacency, and the destructor return capture.
The preceding forty-body, 244-case regression pair also passes after the destructor correction.
These checks do not prove general integer equivalence, arbitrary stack aliases, operating-system faults, or complete runtime filesystem behavior.
No original binary, filesystem provider, allocator, callback, or new runtime fixture runs.
Shared Debug and Release builds and all fifteen body proofs pass, including 109 cases and four compiled-instruction mutation checks per configuration.
The directory-change, file-dispatch-closure, profile-file-open, and runtime-startup regression pairs also pass against the shared objects.

## Implode table owners

Seven complete writable tables add 944 initialized bytes from `rts.dll`.
This data-only batch adds no recovered function. The physics total remains 670 bodies.

| Native range | Source owner | Bytes |
| --- | --- | ---: |
| `1002BCD0..1002BD0F` | `rts_implode_distance_lengths_1002bcd0` | 64 |
| `1002BD10..1002BD4F` | `rts_implode_distance_codes_1002bd10` | 64 |
| `1002BD50..1002BD5F` | `rts_implode_extra_lengths_1002bd50` | 16 |
| `1002BD60..1002BD6F` | `rts_implode_length_lengths_1002bd60` | 16 |
| `1002BD70..1002BD7F` | `rts_implode_length_codes_1002bd70` | 16 |
| `1002BD80..1002BE7F` | `rts_implode_literal_lengths_1002bd80` | 256 |
| `1002BE80..1002C07F` | `rts_implode_literal_codes_1002be80` | 512 |

The complete native initializer at `10015540..100156DB` proves the consumed table lengths.
Calls at `100156B1` and `100156C4` each copy exactly 64 bytes from the two distance tables.
The loop ending at `100156A4` reads sixteen entries from each length table.
The literal loop reads 256 lengths and 256 WORD codes. Its explicit comparison at `10015626` ends the code span at `1002C080`.
These observations support data boundaries, not another recovered-body claim.

The all-byte reference audit covers the complete table range and both neighboring regions.
Only the native initializer references these tables. Their writable section flags remain intact in the source objects.
The neighboring 193-byte string, preceding padding, and unrelated console fields remain excluded.
The workspace views at `1002FE08` and `10032F40` remain undefined and unsized because their complete extents remain unproven.

Private evidence remains in `.local/physics/rts-public-compressed`, including `ownership.txt`, the complete initializer export, and `check-data.ps1`.
The read-only ownership export completes without a project write.
Both shared configurations match every initialized PE byte, typed array symbol, exact extent, and writable section flag.
The objects contain no startup code, data relocation, extra owner, or owned padding.
Each shared archive contains exactly one definition of each table.

Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
The compression function drafts remain outside this batch until their complete checks pass.
This batch does not prove complete compression behavior, arbitrary table mutations, workspace ownership, or runtime equivalence.
No original binary, provider, or new runtime fixture runs.

## Explode table owners

Eight complete writable tables add 976 initialized bytes from `rts.dll`.
This data-only batch adds no recovered function. The physics total remains 670 bodies.

| Native range | Source owner | Bytes |
| --- | --- | ---: |
| `1002C148..1002C187` | `rts_explode_distance_lengths_1002c148` | 64 |
| `1002C188..1002C1C7` | `rts_explode_distance_codes_1002c188` | 64 |
| `1002C1C8..1002C1D7` | `rts_explode_extra_lengths_1002c1c8` | 16 |
| `1002C1D8..1002C1F7` | `rts_explode_length_bases_1002c1d8` | 32 |
| `1002C1F8..1002C207` | `rts_explode_length_lengths_1002c1f8` | 16 |
| `1002C208..1002C217` | `rts_explode_length_codes_1002c208` | 16 |
| `1002C218..1002C317` | `rts_explode_literal_lengths_1002c218` | 256 |
| `1002C318..1002C517` | `rts_explode_literal_codes_1002c318` | 512 |

The existing decoder at `10016020..10016194` supplies exact copy counts of 256, 64, 32, and sixteen bytes.
Its lookup calls supply counts of 64 and sixteen for the matching code tables.
The existing literal builder at `100165A0..10016693` reads WORDs from `1002C516` through `1002C318`, inclusive.
That reverse walk proves the complete 512-byte literal-code span.
These observations add no body count and do not infer array sizes from nearby labels alone.

The all-byte reference audit covers `1002C140..1002C53F`.
Only the decoder and literal builder reference the eight tables.
The preceding string and padding, following 196-byte string, and all workspace views remain excluded.
The source retains distinct writable owners even when encoder and decoder values match.
It reuses the declarations in `rts_archive_file.h` without another alias or header.

Private evidence remains in `.local/physics/rts-public-compressed/decoder-ownership.txt` and the complete `.local/physics/rts-archive-file` exports.
The read-only ownership export completes without a project write.
Both shared configurations match all 976 PE bytes, exact extents, typed array symbols, and writable section flags.
The new object contains no startup code, relocation, extra owner, or owned padding.
Each shared archive contains one definition of each table.

The preceding forty-body PE, Ghidra, COFF, interface, dependency, and canonical-provider checks pass in both shared configurations.
No decoder function or existing declaration changes in this batch.
The earlier 244-case comparisons used these exact PE table bytes. This data-only batch does not repeat those comparisons.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.
Workspace ownership, arbitrary table mutations, complete provider behavior, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

## Implode compression and public compressed reads

Fourteen complete bodies add 3,142 native bytes, 1,060 instructions, and 29 calls.
The physics total becomes 684 bodies, with 532 RTS bodies and 152 Main bodies.
No data owner enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `100030D0..1000312F` | `rts_file_compressed_size_100030d0` | 96 |
| `10003130..1000317E` | `rts_public_implode_input_10003130` | 79 |
| `10003180..10003192` | `rts_public_implode_count_10003180` | 19 |
| `10003250..100032AF` | `rts_file_read_compressed_10003250` | 96 |
| `100032B0..100032F2` | `rts_public_explode_input_100032b0` | 67 |
| `10003300..1000333F` | `rts_public_explode_output_10003300` | 64 |
| `10015540..100156DB` | `rts_implode_10015540` | 412 |
| `100156E0..10015A53` | `rts_implode_encode_100156e0` | 884 |
| `10015A60..10015D92` | `rts_implode_match_10015a60` | 819 |
| `10015DA0..10015E2A` | `rts_implode_bits_10015da0` | 139 |
| `10015E30..10015E66` | `rts_implode_copy_10015e30` | 55 |
| `10015E70..10015EDD` | `rts_implode_fill_10015e70` | 110 |
| `10015EE0..10015F5A` | `rts_implode_flush_10015ee0` | 123 |
| `10015F60..10016012` | `rts_implode_index_10015f60` | 179 |

The encoder retains its native modes, dictionary sizes, match search, prefix links, lazy selection, bit output, and window moves.
Readable C++ carries the control flow. Narrow incoming-word reads retain the actual public packet where aliases make it observable.
The initializer reads its actual data word after the dictionary-size store at work offset 0x18.
The index builder clears hash counts before it captures its input range, then retains the native late lower-bound read.
The match routine retains signed WORD prefix links and wrapping offsets.

The compressed-size wrapper retains its 28-byte scratch layout, with dictionary, mode, context, and count at the native relative positions.
The encoder refill count remains adjacent to its live phase and end words.
The flush callback can change its count, neighboring carry byte, work cursor, bit count, and carry-buffer bytes before their native reloads.
The public read wrapper checks its late expected-output word after actual decoder callbacks.
Its output callback stores the cursor between the DWORD copies and trailing byte copies.
Copies remain forward operations, not overlap-safe host replacements. The count callback reads a full DWORD without reading its buffer.

The seven writable encoder tables and eight writable decoder tables remain the existing canonical owners.
The workspace views at `1002FE08` and `10032F40` remain undefined and unsized.
The complete ownership limits in the preceding sections still apply.

Private evidence remains in `.local/physics/rts-public-compressed`, including all fourteen complete native exports and `shared.md`.
Both shared configurations pass complete native PE/Ghidra-address, current code, helper, return-cleanup, dependency, and zero-owner checks.
The fourteen exact decorated interfaces and their canonical archive definitions pass in both configurations.
The existing forty-body archive graph also passes its complete structural checks.

The original Debug comparison process finishes with exit code zero after all 119 cases and three detected mutations.
Release also finishes with exit code zero for the same complete selection.
Both comparisons use actual decoded codec bodies and their helpers, including the existing decoder for roundtrips.
Every new native and compiled body has positive instruction coverage. This is not exhaustive instruction, branch, or input coverage.
Cases cover both encoding modes, three dictionary sizes, invalid settings, long matches, 4,098-byte windows, callback changes, and bounded packet aliases.
They compare ESP, actual inputs, callback traces, selected bytes, and the defined integer results.

The native encoder emits `00 04 01 FF` for empty input.
The native decoder rejects input lengths of four bytes or less and returns its error, which the public wrapper maps to zero.
The checks retain this native failure instead of imposing a successful empty roundtrip.
Nonempty bounded roundtrips check decoded bytes directly.

Three decoded-row mutations alter the late data capture, full count load, and forward-copy guard.
Detection accepts a changed observation or an interpreter rejection. It does not prove normal return for every mutation.
The mutations do not change physical COFF bytes. No original machine code executes.
The proof does not independently vary and assert saved-register seeds.
General read traces, arbitrary private-frame aliases, invalid pointers, operating-system faults, arbitrary table mutations, and runtime equivalence remain unproven.

An input snapshot preserves the exact comparison objects, archives, PE-backed scripts, and table objects before unrelated shared builds.
Every current bank object and script retains its snapshot hash after those builds. Both current shared structural gates pass again.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, codec, IO provider, or new runtime fixture runs.

## Compressed writes and PIFF chunks

Nine complete bodies add 574 native bytes, 226 instructions, and nineteen calls.
The physics total becomes 693 bodies, with 541 RTS bodies and 152 Main bodies.
No data owner or imported provider enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `100031A0..10003214` | `rts_file_write_compressed_100031a0` | 117 |
| `10003220..1000324B` | `rts_public_implode_write_10003220` | 44 |
| `10006C70..10006C8A` | `rts_file_write_int32_10006c70` | 27 |
| `10006CD0..10006CEA` | `rts_file_write_uint32_10006cd0` | 27 |
| `1000D330..1000D36C` | `rts_piff_pad_1000d330` | 61 |
| `1000D370..1000D3BA` | `rts_piff_header_1000d370` | 75 |
| `1000D3C0..1000D3E7` | `rts_piff_start_1000d3c0` | 40 |
| `1000D3F0..1000D453` | `rts_piff_end_1000d3f0` | 100 |
| `1000D460..1000D4B2` | `rts_piff_write_1000d460` | 83 |

The compressed writer retains one physical 28-byte scratch record and six pending arguments.
Three readable helpers perform the initial captures, ordered field stores, and late output-count store.
A fixed entry shell retains the callback-visible frame and original 52-byte cleanup.
The callback returns the count-pointer value on zero length without reading the buffer or context words.
For nonzero length, it returns the full file-write result. Only exact DWORD one advances the produced count.
Both scalar writers pass the address of the actual incoming value word to the canonical file dispatcher.

The PIFF header reloads each later value after the preceding write callback.
The start function retains the position argument below its later header packet.
At native `1000D3D3` and `1000D3D5`, zero and version enter the pending packet before the bookmark store at `1000D3D6`.
The actual identifier read follows that store at `1000D3D8`.
The first private draft reversed these epochs. The corrected source and focused alias case retain the native order.

The end function retains the pending position word until its first seek and original twelve-byte cleanup.
Bookmark-plus-eight and end-minus-start-minus-twelve retain 32-bit wrapping.
The end function returns the raw padding result. The whole-chunk function instead requires exact DWORD one.
The payload pointer reload follows the complete header call, while the captured payload size remains unchanged.
Existing file, position, seek, memory-dispatch, encoder, and table providers remain canonical.
The public workspaces remain undefined and unsized.

Private evidence remains in `.local/physics/rts-public-write-audit`, including complete native exports, root reviews, `freeze.txt`, and `shared.md`.
The native audit checks all nine full bodies, four complete Main callers, eight exports, and six exact typed Main import thunks.
Those evidence callers and thunks add no new recovery count.
Both shared configurations pass complete current code/helper, reachable-flow, return-cleanup, relocation, exact-interface, and zero-owner checks.
Thirteen write/dispatch providers remain unique in their canonical archive members.
The compressed entry retains its exact shell bytes and eight typed relocation targets.

Each shared configuration passes 78 composed comparisons and detects five changed compiled-instruction rows.
The cases cover every native instruction site and every checked public-body instruction in both configurations.
Two cases compose the genuine encoder for empty input and byte 65. Thirteen cases use an explicit codec boundary.
File methods and memory-dispatch callbacks remain bounded proof providers, not production replacement bodies.
The comparisons cover EAX, final ESP, actual incoming words, callback traces, and selected bytes.

The five mutations cover full-DWORD equality, the actual scalar address, scratch position, the late header read, and the late output-pointer read.
They change decoded rows, not physical COFF bytes. Detection accepts a different observation or an interpreter rejection.
The proof does not independently assert preserved registers with varied initial seeds.
General read traces, arbitrary compiler-frame aliases, fault order, concurrency, and runtime equivalence remain unproven.

Both full 38-body streaming checks pass with shared selection, alongside eight comparisons of the actual shared seek object per configuration.
The existing forty-body archive and fourteen-body codec graphs retain their complete shared structural checks and exact codec interfaces.
Every preserved codec input retains its snapshot hash after the build.
Both shared builds, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
No original executable, DLL, codec, IO provider, or new runtime fixture runs.

## Raw-register transport correction

This correction changes existing allocator bodies. It adds no recovered function, data owner, import, or CMake entry.
The public function types remain unchanged.

The six free entries retain their native `EAX`, `ECX`, and `EDX` transitions across the configured callbacks.
Their native addresses are `1000C5B0`, `1000C200`, `1000CB10`, `1000B500`, `1000B710`, and `1000B410`.
The four default leaves at `10014650`, `10014660`, `10014670`, and `10014680` retain their exact partial-register effects.
The ten-case operation entry at `1000C110` retains its late output-pointer read.

Readable helpers retain the branches and loops. Small assembly shells transport the three registers and preserve the actual incoming words.
Each shell reserves the native 28-byte dispatch record before it saves the registers.
The free dispatch retains the three native tail transfers and one level of callback reentry in the comparison.
The existing allocator state retains all 24,870 bytes and its four default-pointer relocations.

The archive destructor at `10008630` captures `ECX` and `EDX` immediately after its canonical close call.
Its marker path restores those values and the actual marker in `EAX` before the free call.
Both Main bridges at `005CFCCC` retain their genuine six-byte import tail.

Private evidence remains in `.local/menus/group-destruction/raw-free-route`.
The separate `shared/actual-pair-20261016` receipt binds the actual sources, headers, compiler inputs, objects, and archives.
The original private freezes remain unchanged. Only the five exact source replacements receive new canonical hashes.
Both shared configurations pass 291 composed comparisons and sixteen normally returning decoded mutations with different observations.
These mutations change decoded instructions, not physical COFF bytes.
Cases visit 252 of 258 selected native instructions and all 46 conditional directions. Only six native NOPs remain unvisited.
Other composed helpers retain explicit coverage gaps.

Whole-object checks cover 3,549 Debug instructions and 1,547 Release instructions.
Typed metadata supplies exact Debug function ranges. Separate COMDAT sections supply the Release ranges.
All eighteen selected entries retain unique canonical archive members. Separate ABI assertions use production headers only.
The earlier allocator checks retain all ten cases, thirteen backend bindings, accounting order, and the actual profile caller.
The Release checks retain every coalescing anchor and its unchanged complete snapshot.
Both builds, import-gated Debug checks, SafeSEH, archive and codec structure, preserved codec inputs, and repository privacy pass.

The proof supplies equal results at the Win32 and nine deeper operation boundaries. It never runs their original providers.
The archive close boundary supplies equal post-call registers. Its actual residual-register behavior remains unproven.
The deleting wrapper at `1000A4E0` and other caller-input obligations remain outside this repair.
Arbitrary callback frames, flags, aliases, faults, threads, unwinding, DLL packaging, and runtime equivalence remain unproven.

## Raw allocator support correction

This correction extends raw-register transport through four existing RTS bodies.
It adds no recovered function, data owner, import, interface, or CMake entry.

| Native address | Complete bytes | Instructions | Existing behavior |
| --- | ---: | ---: | --- |
| `1000B860` | 35 | 12 | Find the block's region and retain the rejected lookup registers |
| `1000BD50` | 182 | 74 | Release the block and retain the coalescing result before the late count read |
| `1000BAA0` | 677 | 252 | Coalesce neighbors and retain the captured end, cursor, and successor |
| `1000B3F0` | 30 | 11 | Find the size class, clear ECX, and retain incoming EDX |

The branches, loops, and aliased memory accesses remain readable C++.
Narrow entry and return shells retain the actual `EAX`, `ECX`, and `EDX` values.
The small-free entry at `1000B710` now composes those providers and retains its actual counter and scan results.
Operation case five at `1000C110` captures the real free backend's registers before the late output-pointer read.
The actual Main caller at `00609BD0` and genuine import tail at `005CFCCC` remain in the composed proof.

Evidence remains in `.local/menus/group-destruction/register-closure`.
The separate version 3 receipt binds actual MSBuild inputs, all eleven source units, both archives, and production-header ABI assertions.
Both shared configurations pass 414 comparisons, sixteen normally returning decoded controls, and five normally returning physical copied-object controls.
Each control produces a different observation. Both recursive controls change the next callback input.
Cases visit all 349 corrected support instructions and all 116 associated conditional directions.
The other selected native bodies visit 270 of 276 instructions and all 48 conditional directions. Only six NOPs remain unvisited.

Whole-object checks bind 4,100 Debug instruction rows and 1,784 Release instruction rows.
The separate physical padding check retains all 684 Debug trap rows in 82 unowned alignment gaps.
It does not treat a trap as a harmless instruction or a flag definition.
The unchanged flag walk still rejects a reached trap.
The actual audit finds no internal consumer for ten native, 97 Debug, and sixteen Release questionable producer-flag pairs.
The three consumed defined-shift results use only ZF. This is not a general EFLAGS contract.

Both builds, import-gated Debug checks, six SafeSEH entries, eighteen unique canonical archive entries, and compatibility guards pass.
Writable owners and Windows SDK import names remain unchanged. All preserved codec inputs retain their hashes.
`actual-build-snapshot-v3` preserves 107 actual source, header, object, tlog, and archive copies, plus 178 proof artifact hashes.
The total remains 3,873. The seven menu destruction bodies remain unimplemented and uncounted.
Nine deeper operation backends and archive close still use explicit bounded register boundaries.
Arbitrary callback flags, private frames, aliases, faults, threads, unwinding, DLL packaging, and runtime equivalence remain unproven.

## Remaining scalar writers

Six complete RTS bodies add 162 native bytes, 72 instructions, and six calls.
The physics total becomes 699 bodies, with 547 RTS bodies and 152 Main bodies.
No owner, import, source unit, or CMake entry enters this batch.

| Native range | Source body | Bytes |
| --- | --- | ---: |
| `10006BF0..10006C0A` | `rts_file_write_double_10006bf0` | 27 |
| `10006C10..10006C2A` | `rts_file_write_float_10006c10` | 27 |
| `10006C30..10006C4A` | `rts_file_write_int8_10006c30` | 27 |
| `10006C50..10006C6A` | `rts_file_write_int16_10006c50` | 27 |
| `10006C90..10006CAA` | `rts_file_write_uint8_10006c90` | 27 |
| `10006CB0..10006CCA` | `rts_file_write_uint16_10006cb0` | 27 |

Each writer passes the actual incoming value address to the existing canonical file writer.
The transfer uses one, two, four, or eight raw bytes without a floating-point conversion.
The return requires exact full-DWORD equality with one. The file pointer remains the original capture across callbacks.
The two existing DWORD writers retain their exact source prefix and interfaces.

Private evidence remains in `.local/physics/rts-scalar-write-plan` and `.local/physics/rts-scalar-write-shared`.
The native audit binds complete PE bytes, Ghidra instruction addresses, exports, and all 36 renderer scalar call sites.
The renderer's physical imports resolve stale Ghidra names. Its existing screenshot source already uses the correct interfaces.

Both actual shared configurations pass 3,488 decoded-body comparisons and four normally returning physical copied-object mutations.
Cases visit every native and compiled scalar instruction, including both existing DWORD writers.
The composed graph visits 171 native sites, 434 Debug sites, and 255 Release sites.
The actual file writer, raw dispatcher, slow helpers, and operation case 29 remain composed bodies.
Deeper query, task, and virtual file methods remain explicit bounded proof boundaries.

Cases cover raw floating bits, narrow-slot upper bytes, callback changes, full result words, and two saved-register seed sets.
Actual popped return continuations, stack cleanup, RTC equality, and GS cookies receive separate checks.
Physical mutations change double width, the incoming address, full-DWORD equality, and float width.
All four return normally with different observations. Separate structural rejections receive no semantic credit.
Complete object checks distinguish executable code, alignment, two typed RTC regions, and the complete 33-entry operation table.
Typed CodeView and RTC relocation checks also cover every non-executable relocation in the actual shared objects.

All eight scalar providers remain unique in their canonical archive member in both configurations.
The earlier write, seek, archive, and codec checks retain their separate scope and limits.
Both builds, import-gated Debug checks, all six SafeSEH entries, preserved codec inputs, and repository privacy pass.
No original executable, DLL, codec, IO provider, or new runtime fixture runs.
Arbitrary private-frame aliases, general read traces, faults, threads, unwinding, deeper provider behavior, and runtime equivalence remain unproven.

## Private descriptor-open code-generation probe

Both isolated configurations compile the private candidate for `1001FC3B` without errors.
Their complete 825-byte code sections match, with 261 instructions and 22 code relocations.
At object offset `+175`, the attribute OR precedes one unlocked BYTE memory OR at `+17B`.
The false edge skips both updates. This matches the local order at native `1001FD8C` and `1001FD92`.
The earlier split BYTE load/OR/store counterexample no longer applies to this probe.

Independent inspection checks fourteen packet identities and all 813 current preservation records.
Private evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-scoped-codegen-inspection-v1`.
The report SHA-256 is `1165f8a074f1686dae6b63fd7a4648df60b5f579d3cd6211dbac6bb35c08b313`.
The changed frame, private options accesses, aliases, faults, providers, and complete function behavior remain unproved.
The candidate remains private and uncounted. No original runtime runs.

The next private probe removes only the volatile qualifier from the local options value.
Both isolated compiler calls succeed, and both objects emit the same 818-byte code section.
However, object offset `+1B2` reads the public flags BYTE again after the DWORD capture at `+156`.
Native `1001FDA9` uses the captured register instead. This probe fails the required captured-value access pattern.

The local Access32 update order remains intact. The candidate remains private and uncounted.
Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-options-register-proposal-v1`, including `root-rejection.md`.
The separate inspection report SHA-256 is `57fc291216f103fa282dd671030016f7bddcaea37f1f4e0aa1dc525f8730ae02`.
All twelve inspection artifacts and all 824 current preservation identities match during independent inspection.

A separate compiler-barrier probe emits the same 818 code bytes and 24 code relocations in both configurations.
It does not remove the public flags BYTE reread at `+1B2`. The captured-value requirement still fails.
Independent inspection matches all 855 preservation identities and all 289 instruction/relocation rows per configuration against the failed parent.
The report SHA-256 is `b6fe47b8435e74c4b3744cf02ccb9df134cc5455451af8cdf56546c192355b16`.

The first wrapper attempt fails before compilation. Its failed receipt remains separate from the corrected wrapper's two successful compiler calls.

A later volatile-parameter probe also emits the same 818 code bytes and retains the unwanted public read.
Independent inspection matches all 867 preservation identities, twelve output pins, and both physical code hashes.
Its report SHA-256 is `1c129697904f1103876b6c8bd9f2a27721dd871ca33e4caa8c1ddb3725432835`.
The parameter qualifier does not repair this capture mismatch.

The next one-line probe maps captured O10 to its attribute bit, while O20 retains precedence.
Both isolated compiler calls succeed. Both complete code sections contain 796 identical bytes, 258 instructions, and 22 code relocations.
The O10 mapping now uses captured EBX, without another public flags read or a private O carrier.
Guarded M/P reads and the attribute-before-single-BYTE-OR order remain intact.

The source change also alters machine effects. The final attribute OR changes allocator-entry flags even on the zero-bit route.
The Access32 base store follows the sharing read, and a conditional DWORD reload precedes allocation instead of following it.
Private file-flags spills and the complete frame also differ. The candidate remains private and uncounted.
Independent inspection matches all 896 current preservation identities, twelve output pins, and 280 instruction/relocation rows across configurations.
Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-options-bitmapping-inspection-v1`.
Its report SHA-256 is `29dd261ff970c21edc01d780cb8d098c98816c939efe6dd3425d33163450f0a4`.
No original code, provider, behavioral fixture, or recovered runtime runs.

The next private probe makes Access32 volatile and captures its DWORD value before the successful filename read.
Both isolated compiler calls succeed. Both complete code sections contain 781 identical bytes, 266 instructions, and 24 code relocations.
The base DWORD stores now precede sharing. The guarded attribute update still precedes one unlocked BYTE memory OR.
Allocation failure skips both late reads. Success reads Access32 before filename, without an extra Access32 read or captured-value spill.
Captured O10 and O20 precedence remain intact.

This result covers access categories and order, not the native argument-push stage or complete machine state.
Native `1001FDE8` and `1001FDEB` read through PUSH instructions; the candidate uses MOV and stages arguments later.
The full frame, private file-flags DWORD spills, allocator-entry flags, and provider behavior still differ or remain unqualified.
The candidate remains private and uncounted. It is not a recovered function or drop-in replacement.
Independent inspection matches all 924 preservation identities, twelve output pins, and 290 instruction/relocation rows across configurations.
Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-access-capture-inspection-v1`.
Its report SHA-256 is `be7286ffa4b6b2e5a48d84d099223f9e1ac2713f745f2934e4dafd792dc2a317`.
No original executable, provider, or recovered runtime runs.

### File-flags entry memory

The native false arm at `1001FC61` reads and clears one BYTE before the Security BOOL store at `1001FC65`.
The true arm stores the BOOL at `1001FC58` before its first carrier write at `1001FC5B`.
A volatile BYTE declaration alone does not preserve both sequences.

Two inspected callers leave the future carrier byte without a prior local write.
At call `1001ACE9`, that byte is caller `EBP-2D` (hexadecimal).
The readable mode string `r\0` reaches the false arm without another call or a store to that byte.
The thin wrapper at `1001FC24` also supplies no initializer for its future carrier at entry `ESP-19`.
These are selected caller observations, not an exhaustive caller inventory.

Native entry memory does not establish a defined C++ local initializer or object lifetime.
An uninitialized C++17 `&= 0` is not a valid source correction.
The machine-to-source relation, full frame, faults, aliases, and provider effects remain unresolved.
No implementation or recovery count follows from this design.

Private evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-file-flags-entry-slot-design-v1`.
The design SHA-256 is `086761074cafaa80ce2f16e1531c76c573f0d311c0fbaeea33d64d7bf0a73b59`.
All ten selected evidence identities match before and after preparation. Earlier captures remain unchanged.

### Private BYTE-carrier arm update

A defined volatile BYTE carrier and exhaustive branch assignments replace the earlier adjacent BOOL and carrier statements.
Both isolated compiler calls pass. Both complete code sections contain 765 identical bytes, 252 instructions, and 24 code relocations.
The true arm stores BOOL0 before BYTE10. The false arm stores BYTE0 before BOOL1.
All three conditional carrier ORs remain single BYTE memory instructions.
The final carrier read now follows the handle setter, without a DWORD carrier spill or reload.
Access32 capture order, guarded attribute/BYTE updates, and captured-options consumption retain their preceding bounded results.

These are local properties, not a native-byte match or recovered function.
The native false arm still performs an old-BYTE AND-zero operation instead of a zero MOV.
A separate page/value memo identifies a conditional composition route. Its frame, observer, and fault obligations remain unproved.
The post-setter read also precedes pending argument cleanup, unlike the native read.

The sharing scratch path has another concrete difference before the read provider.
Native `1001FEA4` performs one AND-zero RMW before its argument pushes, with ZF=1 at call `1001FEAF`.
The candidate uses a separate BYTE read and zero MOV. Its successful-position path retains ZF=0 at that call.
Its first push also precedes the zero store, so partial-fault stack states differ.
The allocator-call flags, native EBP frame, private aliases, and provider composition remain unresolved.
No recovery count changes.

Private evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-file-flags-arm-inspection-v1`.
The report SHA-256 is `8cb47e7a0ed59d2c6b81bd4316bc34ce88abeb0ed87c4135c2b40b0d613d3646`.
Independent inspection matches 119 selected input identities, seventeen retained artifacts, and both complete physical code hashes.
The prior 924-record capture remains unchanged, without a new full-array audit.
No compiler retry, original executable, provider, behavioral fixture, or recovered runtime runs.

### Private persistent-frame probe

The next private variant explicitly retains EBP and reserves the native 28 local bytes.
Both compiler calls pass. Both complete bodies contain 745 identical bytes, 250 instructions, and 22 code relocations.
The Security fields, initial sharing slot, BYTE carrier slot, and final restore/LEAVE sequence match their native positions.
The earlier BOOL order, BYTE memory ORs, and guarded access observations remain present.

The complete frame still differs. Access32 and disposition occupy swapped slots.
Later owner-index and offset spills replace native register values and seek-result storage.
The post-setter carrier read still precedes pending argument cleanup.
The first-carrier read, scratch RMW, allocator flags, read-provider flags, and argument-push differences remain unresolved.
This partial frame match does not qualify the function or change the recovery count.

Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-full-frame-inspection-v1`.
The report SHA-256 is `76a8894d0b615af5bf8478bcff75ab711a07a9773849818f34480f6fefbc2694`.
Independent inspection matches 154 current input identities, all retained artifact sizes and hashes, and both physical 745-byte code spans.
The historical 924-record capture remains unchanged, without a new full-array audit.
No original component or recovered runtime runs.

### Private result-lifetime probe

The next source variant assigns failure results immediately before all five failure gotos instead of initializing the result earlier.
Both compiler calls pass. Both complete bodies still contain 745 bytes, 250 instructions, and 22 code relocations.
Only nineteen instruction operands change, exchanging ESI and EDI after allocation.
The early sentinel, swapped local slots, owner-index spill, offset spill, and instruction positions remain unchanged.
No new post-provider failure assignment appears in either object.
The native post-close OR and its cleanup-call flag effects remain absent.

This experiment rejects the intended lifetime improvement. It does not qualify the function or change the recovery count.
Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-result-lifetime-inspection-v1`.
The report SHA-256 is `dca6539138d0516b32f568488051fe7d1c398ec31b6773ceac86b1d4662df398`.
Independent inspection matches 195 current input identities, seventeen retained artifacts, and both complete physical code hashes.
The historical 924-record capture remains unchanged, without a new full-array audit.
No original component or recovered runtime runs.

### Native provider flag prefixes

The original allocator overwrites incoming ZF at `1001F8A4` before its first ordinary consumer.
The original read provider does the same at `1001B20E`.
Thus the two incoming-ZF differences do not persist through normally completed native prefixes.
This result follows from actual instructions, not an assumption about ABI flags.
Earlier PUSH faults, saved register words, frame aliases, other flags, and replacement-provider binding remain separate obligations.
The complete lower-open function remains unqualified.

Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-provider-entry-composition-design-v1`.
The memo SHA-256 is `a91306470845b6ede012ad7f7b7c1364e235fddeeea3c074a1901b989d502e07`.
Independent inspection matches all fifteen selected input identities. No compiler or runtime runs for this analysis.

### Actual lower-open providers

A later audit inspects the current library providers rather than transferring the original native prefix proof by symbol name.
Neither archive contains the required allocator symbol as a definition or reference. Its implementation remains private and outside CMake.
Both archives contain one `read_lk` definition, and each archive member matches its standalone object.
The original body contains 473 bytes. Current Debug contains 943 bytes. Release contains 574 bytes.
Both current prefixes overwrite incoming ZF, but neither reproduces the complete native prefix.

The Debug body adds a DF-dependent stack fill and RTC calls.
Both configurations change frame layout and skip the native output-argument read on selected early returns.
Release also uses the high byte of its public count word for a temporary BYTE.
These differences require separate provider, frame, alias, and fault relations.
The allocator's direct project dependencies exist, but that fact does not provide the missing allocator implementation.
No source, recovery count, or component qualification changes from this audit.

Evidence remains in `.local/physics/rts-stream-open-preparation-20261016/lower-current-provider-inspection-v1`.
The report SHA-256 is `dbe1acdcc9555e9d5111e24105becbca2be8050b377a613c087502e42a90a9fd`.
Independent inspection matches 26 retained artifacts and fifteen selected input identities.
No compiler, linker, original component, or recovered runtime runs for this audit.

### Private RTS timestamp boundary

The native RTS export `rdtsc`, ordinal 316, spans `10012F00..10012F1A` with 27 bytes and ten instructions.
A private hardware-boundary candidate retains all ten operations in both configurations.
It saves incoming EDX at entry ESP minus twelve and stores the timestamp halves at entry ESP minus eight and minus four.
It restores EDX transiently, reloads both timestamp halves, and retains the final stack-ADD arithmetic flags.
Ordinary intrinsic-only bodies do not supply that physical trace.

Both actual objects contain 26 code bytes without helpers, code relocations, undefined providers, writable state, or RTC contributions.
The low-word load uses a shorter encoding without the redundant zero displacement.
The original 27 bytes remain unchanged and separately recorded. Byte identity is false.
An explicit instruction mapping matches data-memory accesses, stack positions, registers, and flags at corresponding operations.
That relation couples timestamp results and external interference at corresponding stages.
It does not establish instruction-fetch boundaries, absolute exception addresses, debugging traps, code-byte observers, or final layout.

The report remains in `.local/physics/rts-timestamp-readable-candidate-v2/inspection-v1`.
Its SHA-256 is `afb85fe92578897bf769e8982aee8b4a947f033cb2e79cc50299cde62e318387`.
Root independently matched eleven artifacts, 69 selected inputs, all nine object sections, and both complete code spans.
The original hardware boundary still needs export publication and component composition.
No shared provider, caller, build target, or recovered-body count changes. No original component or recovered runtime runs.

## Private allocator split-tail check

The allocator at `1000C530..1000C550` routes dispatch to the secondary range `1000C560..1000C5A9`.
A private C++ variant moves only the packet block into an internal, non-inline source function.
Both configurations compile once. Each emits a 34-byte routing body and an 87-byte packet body.
Debug adds fourteen INT3 padding bytes. Release places the bodies in separate code sections.

The routing body reserves no local space and reads no public argument before either predicate.
Its direct route uses a conditional tail jump. Its dispatch route uses an unconditional tail jump without argument copies or another return word.
This result establishes the intended stack transition, not the original unconditional direct-jump instruction shape.
The dispatcher status address remains original entry ESP plus four. The return reloads all 32 bits from that word.
The packet body now uses one final `ADD ESP,28` hexadecimal, without the earlier split-cleanup difference.

The candidate still loads predicate slots into EAX before calls, unlike the native memory-indirect calls.
Packet zero writes, register use, and store/push order also differ. The complete allocator remains unqualified and private.
The source split adds no recovered function, shared provider, or recovery credit.

Evidence remains in `.local/physics/rts-allocator-entry-split-tail-compile-prep-v1/inspection-01/result.json`.
Its SHA-256 is `0bc7b652b3cc848e76ac541602a2da26a2535b69f0b339fd237cedc4a4ccda69`.
Independent inspection matches all 163 selected inputs and both complete object representations.
The capture retains full physical coverage, symbols, auxiliary records, and strings, without complete metadata-semantic qualification.
No original component or recovered runtime runs. Native providers, state ownership, and component composition remain separate obligations.

### Private allocator plain-slot check

A later variant changes only the three slot-call expressions to the existing plain global-pointer syntax.
Both configurations compile once and now use memory-indirect `FF15` for both predicates and the dispatcher.
No preceding slot load replaces EAX. The 32-byte routing body still preserves tail transfers and original argument slots.
The 87-byte packet body retains the original status address, full DWORD reload, and single final stack cleanup.

Packet zeroing still uses immediate stores rather than native XOR. Callback flags and the EDX packet-address value therefore remain different.
Pushes also interleave packet stores differently. These concrete gaps reject the complete provider, despite the improved call forms.
The variant remains private and adds no recovery credit. Removing volatile access requirements does not establish thread safety or native read timing.

Evidence remains in `.local/physics/rts-allocator-entry-plain-slot-compile-prep-v1/inspection-01/result.json`.
Its SHA-256 is `cf34d7651e3d821efa1b833a363ca4cbdfa456db173c34a24e4cf86e81bf54d7`.
Independent inspection matches all 175 selected inputs and both complete object representations.
No original component or recovered runtime runs.

The next private variant changes only `gty` to `gsy`. Both configurations compile once and retain the complete 32-byte routing entry.
The helper shrinks from 87 to 66 bytes. XOR and four register stores now precede every argument push.
However, an added EBP frame moves the packet four bytes and changes cleanup to `ADD ESP,0Ch` followed by `LEAVE`.
EDX still lacks the native packet address, and operation 4 still enters its word before the native push stage.
The smaller body therefore remains unqualified and private, without recovery credit.
The inspection receipt is `.local/physics/rts-allocator-entry-size-control-compile-prep-v1/inspection-01/result.json`.
Its SHA-256 is `6d7d390698d5cf0d05b2b5af5da935fe7edd094ee05f5bc6919cc2d1db51d855`.
Independent inspection matches all 195 selected inputs and 21 final artifacts. No original component or recovered runtime runs.

## Physical-memory export

`mem_total_physical.cpp` supplies RTS body `1000C510..1000C515`, six bytes and two instructions.
The original global C++ name is `unsigned long __cdecl memTotalPhysical()`.
The native bytes `A118510410C3` load the stored DWORD at `10045118` into EAX, then return.
The body preserves flags and all other registers. Its scalar read precedes the return-slot read, without a frame or stack write.
It returns all stored bits without a system query, heap predicate, clamp, or initialization precondition.

Raw PE inspection finds the exact decorated export `?memTotalPhysical@@YAKXZ`, ordinal 245, at RVA `C510`, without a forwarder.
One native HIGHLOW relocation targets its address operand at `1000C511`.
Main thunk `005CFD6E` contains `FF2588966E00` and jumps through slot `006E9688`.
The original ordinary import descriptor binds that slot to the exact named RTS export.
These observations establish native identities, not publication in a replacement DLL.

The existing `rts_memory_capacity.cpp` owns `rts_custom_physical_bytes_10045118`.
Native initializer `1000B1F0` writes the physical-memory result to that field at `1000B26D`.
The recovered initializer already targets the same owner. Its complete lifecycle remains a separate qualification requirement.
The new narrow header repeats the identical extern declaration without the broader header's unrelated aliases.
This change adds no owner, initializer, adapter, assembly, or recovered Main thunk.

The private pair compiles once in each configuration. Both normal Debug and Release library builds also pass.
Each actual object contains only `A100000000C3`, with one DIR32 relocation at offset one to the existing scalar.
Applying the native scalar address to that operand reproduces all six original bytes.
Each object retains the original public symbol and only that scalar as an undefined dependency.
The complete physical inspection finds no helper, instrumentation, writable data, or additional function.

Each normal archive contains 1,705 members and one getter provider. Removal of the new member restores all previous member names and order.
All 1,693 old non-MASM payloads remain byte-identical. Eleven named assembler payloads differ only in their four-byte COFF timestamps.
The scalar retains one unchanged owner in `rts_memory_capacity.obj`, at BSS offset four within that object.
The generated project adds only the new C++ source and retains every previous source selection in order.
Private-to-normal section-content changes affect only recorded debug/checksum metadata. Symbol changes affect only associated section auxiliary records.
The result retains complete object bytes, physical coverage, headers, sections, relocations, symbols, auxiliary records, and strings.

The private qualification is `.local/physics/rts-total-physical-inspection-v1/inspection-01/result.json`.
Its SHA-256 is `42021820789a49e9f1889f804afb4af9576fa671c312fd8bf46aac24e217f062`.
Independent inspection matches all 72 private input identities afterward.
The normal qualification is `.local/physics/rts-total-physical-normal-prep-v1/normal-qualification-01.json`.
Its SHA-256 is `9287015ee89b519df9b43a3fdbf6125beb08c9fcacb385fab98d21e9677599a2`.
Independent inspection matched all 91 normal input identities at that checkpoint.

The pre-build snapshot retains 3,953 files. Independent inspection matches all 7,906 source/copy identities before the shared edit.
Its receipt SHA-256 is `5129985ac6736ec82a2d38a10b996dd7cf961d10562b1cad07dd9d6f214f4011`.
This bounded snapshot does not establish complete external-write coverage or transient behavior.

The physics total becomes 701 bodies: 549 RTS bodies and 152 Main bodies. The project total becomes 3,914.
Final scalar placement, lifecycle, replacement import binding, DLL publication, and complete metadata semantics remain unqualified.
No original component or recovered runtime runs. Original binaries and private evidence remain local and untracked.

## Current-allocation export

`mem_current_allocated.cpp` supplies the original global `unsigned long __cdecl memCurrentAllocated()` identity.
The RTS body at `1000AF60..1000AF65` contains six bytes and two instructions.
It reads one DWORD from `10045124` into EAX, then returns without argument cleanup.
The load changes only EAX and leaves flags unchanged.
The function adds no memory write, helper, frame, or private scratch slot.
The scalar read precedes the return-slot read, including their distinct fault stages.

The original DLL exports `?memCurrentAllocated@@YAKXZ` at ordinal 241 and RVA `AF60`, without a forwarder.
Its HIGHLOW relocation at RVA `AF61` covers the scalar operand.
No Main thunk or import follows from this export evidence.
The existing `rts_custom_allocated_bytes_10045124` definition remains the sole scalar owner.
Existing allocator, release, and heap-lifecycle sources use that same counter.
The getter adds neither a counter allocation nor a host-memory query.

The readable source follows the existing physical-memory getter's narrow header and scoped compiler controls.
The private pair compiles once in each configuration. Both normal library builds also pass.
All four complete objects match the native six-byte body after one DIR32 binding at offset one.
Each object defines only the original public function and references only the existing scalar.
The directives contain only the expected CRT and OLDNAMES defaults, without instrumentation or additional executable code.

Each normal archive contains 1,708 members and one getter provider.
All 1,696 old non-MASM payloads remain byte-identical and retain their prior order.
Eleven named assembler members differ only in their four-byte COFF timestamps.
The unchanged scalar owner remains in `rts_custom_memory_data.obj`, at BSS offset 24,840 within that object.
Private-to-normal differences affect only recorded debug/checksum metadata and associated section auxiliary records.

The combined receipt is `.local/physics/rts-current-allocated-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `e4d0ac7787c11ea84d1e65eb28e440a0a4e19bc0fdccbf098aab34132fef6d59`.
Independent inspection matched all 77 input identities after the check, including 41 distinct compile inputs and fourteen compiler outputs.

The pre-build snapshot retained 3,959 files. Independent inspection matched all 7,918 source/copy identities before the shared edit.
The snapshot receipt SHA-256 is `dbbf50c44326ae021768981226bb13e7f585dcebcfc2201a3af39547caff9a7d`.
This bounded evidence does not establish complete metadata semantics, archive indexes, or external-write coverage.

The physics total becomes 702 bodies: 550 RTS bodies and 152 Main bodies. The project total becomes 3,917.
Final scalar placement, aliases, lifecycle, concurrency, DLL publication, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## CPU capability exports

`rts_cpu_capability_exports.cpp` supplies three original global C identities, each with a complete six-byte RTS body.

| Export | Ordinal | Native range | Byte address |
| --- | ---: | --- | --- |
| `mmxOk` | 310 | `10012F40..10012F45` | `1004D294` |
| `sseOk` | 330 | `10012F50..10012F55` | `1004D295` |
| `sse2Ok` | 329 | `10012F60..10012F65` | `1004EA40` |

Each function reads one byte into AL and returns without Boolean normalization.
The body preserves EAX's upper 24 bits, the other registers, and all flags.
The byte read precedes the return-slot read. No helper, frame, scratch write, or hardware query occurs.
Original PE checks match each export name, ordinal, body, and HIGHLOW operand relocation.
All three flags occupy loader-zero bytes in the original writable data section.

The functions reuse the separate volatile-byte owners in `network/rts_runtime_startup_data.cpp`.
That member remains their sole provider. Its existing CPU-producer references and complete payload remain unchanged.
The new header repeats the existing declarations without an array, storage definition, `dllimport`, or linker alias.
The existing CPU producer remains unchanged and outside this getter qualification.

Main already imports `rts.dll!mmxOk` through slot `006E953C`. Server imports the same name through `006E853C`.
The original Main bridge at `005CFEA6` and all five listed original CALL encodings pass raw PE checks.
The shared bridge, PCM-copy, and PCM-add members retain their complete old payloads.
The bridge still references undefined `__imp__mmxOk`. No new Main thunk or replacement import binding enters this change.
These edges do not qualify complete audio callers or CPU initialization.

The private unit compiles once per configuration. Both normal library builds also pass without warnings or errors.
All four complete physical objects retain the three native bodies, with one executable DIR32 binding per body.
Debug allocates 38 code bytes, including two ten-byte CC padding gaps. Release uses three separate six-byte COMDAT sections.
The objects add only the three C providers and three undefined scalar references.
Private-to-normal differences stay within recorded debug/checksum metadata and associated section auxiliary fields.
The complete physical checks cover ten regions per Debug object and eighteen per Release object.

Each normal archive grows from 1,710 to 1,711 members and contains one provider per new function.
All 1,699 old non-MASM payloads remain byte-identical and retain their names and order.
Eleven named MASM members differ only in their four-byte timestamps.
The old scalar-symbol and relocation maps remain exact. Only the new query member adds scalar references.

The combined receipt is `.local/physics/rts-cpu-capability-exports-combined-gate-v1/qualification-01.json`.
Its SHA-256 is `290c5f9fc86e63dde0782fcad65841946b68ea887cf75ed5e17e87a6387d4f35`.
Independent inspection matches all 92 current input identities, including 55 distinct compile inputs and fourteen compiler outputs.
Separate changed-instruction and changed-owner checks reject both mutations in each configuration.

The pre-edit snapshot retains 3,965 build files. Independent inspection matches all 7,930 source/copy byte identities before the edit.
Its receipt SHA-256 is `4c907c4c2ec6639eba177b9193a410a66f7d74935b7c62e39103982e00dc334b`.
These bounded checks do not establish complete metadata semantics, archive indexes, or external-write coverage.
The physics total becomes 705 bodies: 553 RTS bodies and 152 Main bodies. The project total becomes 3,924.
Final export publication, scalar placement, initialization, owner lifecycle, and drop-in compatibility remain unqualified.
No original component or recovered runtime runs. Original files and private evidence remain local and untracked.

## Shared stream-open wrapper: rejected readable candidate

The missing wrapper `10017284..100172B4` connects current file, existence, report, and option paths to the real stream selector and parser.
The complete native body contains 49 bytes and three direct calls. Independent original-byte reads match that body and its nineteen-byte caller at `100172B5`.
The native calls target selector `1001AD1A`, parser `1001ABAA`, and unlock `1001A482`.
The selector and parser remain missing source providers. This candidate supplies neither body nor a state owner.

One isolated readable candidate removes the old frame, scratch initialization, and runtime-check calls through existing compiler controls.
It also replaces three captured argument values with direct volatile argument expressions.
Both fixed compiler commands return zero, with unchanged inputs. That compile result does not qualify the source.

Both objects contain the same 52 executable bytes, not the native 49 bytes.
They retain the selected pointer in EDI and the parser result in ESI, opposite to the native registers.
They also preload the share argument into EAX before the native save-and-push stages.
The parser and unlock relocation fields occur at offsets 32 and 40, not native offsets 29 and 37.
These differences change provider-entry and fault state. They reject complete native qualification despite the intended logical arguments.

The full-object inspection is `.local/physics/rts-stream-open-wrapper-inspection-v1/inspection-01.json`.
Its SHA-256 is `333a214162a9c915846863ea64943dd390a9bb3122734274d06ab3ab9d483d01`.
The inspection retains both complete objects, metadata, physical regions, relocations, rejected obligations, and unnormalized byte differences.
It checks 64 distinct input identities, including 43 compile inputs and fourteen compiler outputs.

Inspection success describes evidence capture only. Both exact-native body checks fail without a relaxed expectation or another variant.
The candidate remains private. No shared source, recovered-function count, runtime fixture, or component claim changes.

## RTS stream default-flags boundary

The parser at `1001ABAA` reads the complete DWORD at `10058D5C` before its first mode-byte read.
It retains that sample across descriptor open and writes the complete result to stream offset `0Ch` on success.
Mode processing changes only bits in mask `4083h`. All other sampled bits survive, including high bits.
The initial loader-zero bytes do not prove that the word remains constant or has an independent scalar owner.
Its exact address operand has an original HIGHLOW entry at `1001ABB3`.

The original 368-byte RTS parser matches Main parser `006D3B74` outside exactly three four-byte operand fields.
Those fields bind separate default flags, descriptor-open calls, and request counters.
The original 200-byte RTS selector matches Main selector `006D3CE4` outside fifteen original operand fields.
Ten fields bind absolute addresses and five bind direct calls. Independent original-byte comparisons cover both complete bodies.
This correspondence establishes shared native algorithms, not shared state or emitted C++ equivalence.

The current Main sources provide readable algorithm references, not qualified machine templates.
Their actual Debug objects contain frames, scratch reservations, and runtime-check references absent from the original bodies.
The Release parser loads flags into a different register and uses separate counter reads and writes instead of the native memory INC.
The Release selector saves different registers before its first lock call.
The private inspection retains four complete COFF records and one exact archive provider for each inspected function in each configuration.

Evidence remains in `.local/physics/rts-stream-default-flags-contract-v1`.
The report SHA-256 is `fe6378c6944e0d7131b34d07081865ce9984bc1081de10854741984115a431b7`.
Independent inspection matches all 35 input identities. This check does not claim complete metadata semantics or whole-provider equivalence.
Main's existing `crt_default_stream_flags_00f9f568` owner cannot replace the separate RTS address.
RTS ownership, aliases, lifetime, lower descriptor providers, and complete component behavior remain unqualified.
No owner, source candidate, compiler attempt, recovery credit, or runtime execution follows from this boundary review.

## Native descriptor-open correspondence

The complete RTS descriptor opener at `1001FC3B..1001FF09` contains 719 bytes and 241 instructions.
Main `006D7752..006D7A20` matches all 635 bytes outside exactly 21 four-byte address fields.
Independent original-byte checks cover every instruction row and both complete spans.
The fields comprise fourteen direct-call operands and seven original RTS HIGHLOW operands.
The HIGHLOW operands bind three data addresses and four imported calls.

The data bindings remain separate between components.
Default mode uses RTS `10058DE8`, not Main `00F9F58C`.
The permission mask uses RTS `10058B5C`, not Main `00F9F1FC`.
Descriptor pages use RTS `10059260`, not Main `00FAEB80`.

The Main source in `src/core/crt_descriptor_open.cpp` remains an algorithm reference, not a qualified RTS replacement.
Its local scratch byte replaces a byte in the original filename argument.
Its cached file kind also replaces a later native scratch-byte read after provider calls.
RTS allocator `1001F89C`, handle setter `1001F9BF`, and resize `10022A3C` still require qualified providers.
The allocator must return a reserved descriptor with its actual lock held.

The wider default-flags scan still proves no complete owner for `10058D5C`.
It scans every raw DWORD position and finds only one direct reference to that exact address, at `1001ABB3`.
This result does not exclude computed pointers, indirect writes, or overlapping objects.
The 54-entry native game-initializer sequence matches the existing source, but that match does not prove complete initialization behavior.

Evidence remains in `.local/physics/rts-stream-owner-lifecycle-v1/evidence-v2.json`.
Its SHA-256 is `0e2e44198aa79b12904db269a02ea25b9f786936b060fa7d9e373783fd0a57c1`.
Independent inspection matches all 23 input pins and derives the 21 fields from original instructions and relocation records.
The earlier report miscounts these fields as thirteen direct calls and eight HIGHLOW operands.
The frozen evidence remains unchanged. `CORRECTION.md` records the corrected fourteen/seven split.

No source adoption, compiler attempt, state owner, or recovery credit follows from this comparison.
The project total stays 3,926. No original component or recovered runtime runs.

### Complete lower-dependency comparisons

Four further complete RTS bodies match their Main counterparts outside the original binding fields.
Independent checks cover every instruction row, both raw spans, and the original CALL and HIGHLOW fields.

| Dependency | RTS entry | Main entry | Bytes / instructions | CALL / HIGHLOW fields |
| --- | --- | --- | --- | --- |
| Descriptor allocator | `1001F89C` | `006D7A21` | 291 / 103 | 6 / 7 |
| Handle setter | `1001F9BF` | `006D7B44` | 124 / 47 | 2 / 4 |
| Locked resize | `10022A3C` | `006D90B4` | 293 / 103 | 14 / 2 |
| Locked mode | `10023D61` | `006D9BED` | 97 / 31 | 1 / 1 |

These native matches do not qualify existing source templates or permit shared data owners between images.
The smallest direct dependency, the handle setter, already has a rejected readable candidate.
The locked-mode helper also has an existing private compile attempt, so this comparison supplies no reason to repeat that source route.
Allocator lock ownership, genuine memory read-modify-write operations, caller scratch bytes, and resize stack probing remain native obligations.

Evidence remains in `.local/physics/rts-stream-dependency-selection-v1/evidence.json`.
Its SHA-256 is `c3772ca690afe5a8dda0bdb0fddc6f18951782b141a03fe02950afe8b8b6d38b`.
Independent inspection matches all 23 current input pins and finds no residual byte differences outside the recorded fields.
No compiler, source adoption, recovery credit, or runtime execution follows from these comparisons.

## Private model-mask setter check

The missing Main setter at `0052BEA0..0052BEB5` contains 22 bytes and six instructions.
It reads the complete public DWORD, shifts one by its low five bits, and performs one unlocked memory OR at receiver offset `16BAh`.
EAX retains the receiver, ECX retains the complete index, and EDX retains the shifted mask.
The final OR supplies the defined arithmetic flags. Both memory accesses occur without a stack frame or saved register.

The existing `core::SessionTrackModel` view declares the adjacent mask consumer at `0052BEE0`.
The private proposal reuses that view without a data owner or new object extent.
Its native capture also covers the clearer, two complete 146-byte caller bodies, and a separate damage-scale setter.
Independent original-byte checks match all five complete instruction spans and all 24 capture inputs.
The retained catalog lists twelve distinct callers, not a complete indirect-call inventory.

One fixed compile pair succeeds, but both objects contain the same 27-byte body.
The compiler replaces the native memory OR with a field load, register BTS, and separate store.
It reads the public argument before the receiver capture, rather than afterward.
At the field-read fault, EDX still holds its incoming value instead of the native shifted mask.
On completion, ECX holds the receiver instead of the index, and EDX holds the updated field instead of the mask.
These concrete access and register differences reject both candidates. No additional BTS-flag claim is necessary.

The full-object receipt is `.local/physics/model-mask-set-0052bea0-compile-v1/inspection-01.json`.
Its SHA-256 is `7cb6b192bb9473dda3d1d6692bbe74f55cfb2e75f9aee4cc2614f82e6baffb4a`.
It retains 68 unchanged inputs, including 52 compile inputs and fourteen outputs, plus both complete physical objects.
Each object has nine contiguous physical regions. Complete metadata semantics remain unqualified.
The native positive control passes. Changed opcode, relocation, and extra-code controls fail, as do both actual objects under the unchanged gate.
The independent review receipt retains 71 unchanged identities and has SHA-256 `43db9040ed2ddfd7d629ed04fcde5b844018a7dcb290fd2160e1cffde0e659da`.

The candidate remains private and rejected. No variant, source adoption, state owner, normal build, recovery credit, or runtime execution follows.

## Private track-directory dependency check

The recovered startup caller at `0057304C` calls missing provider `change_track_directory_00572760` before section loading.
The complete provider spans `00572760..0057279C`, with 61 bytes and 21 instructions.
It changes directories through the real home-directory result, original string `tracks`, and a late read of its public name argument.
Each directory call receives one pointer. Its immediate cdecl cleanup precedes the full-EAX success check.
Every nonzero provider result counts as success. The native adds no null check, retry, or directory restoration.

The private C++ candidate reuses the existing Main home and directory thunks.
It leaves string address `0074F4EC` as an undefined, unsized character view, without a literal or storage owner.
Six complete native spans cover the provider, three callers, and both import thunks.
Independent inspection matches all 581 instruction rows and the original string bytes.
The capture is `.local/physics/track-change-directory-00572760-v1/capture-01/evidence.json`.
Its SHA-256 is `02c6bc3df24d870c1e0e9eec9489edef8f2420abf8bc9ee25f9560d744af8a25`.

One fixed private compile pair succeeds, but both complete objects contain 58 bytes.
The five intended call and string bindings retain their native field offsets.
The calls, public-argument read, and stack-cleanup instructions remain unchanged. Two earlier branch displacements shrink with the shorter epilogue.
The native final TEST, conditional branch, and MOV-one sequence becomes NEG, SBB, and NEG.
On successful return, the candidate's final NEG sets CF. The native final TEST clears CF.
This concrete flag difference rejects both candidates under the unchanged native-body check.

The full-object receipt is `.local/physics/track-change-directory-00572760-compile-v1/inspection-01.json`.
Its SHA-256 is `463233b9c8c96c5ec714afec9bf51c00f13eed32651be78841a400c3cbe74122`.
Independent inspection matches all 63 input identities, including 47 compile inputs and fourteen outputs.
The receipt retains complete physical objects, symbols, auxiliary records, strings, metadata, and native positive and negative controls.
Complete metadata semantics remain unqualified. No variant, source adoption, new owner, normal build, or recovery credit follows.
No original component or recovered runtime runs.

## Private track-view startup check

The recovered startup caller reaches missing provider `0043E9B0` at `00573081`, between camera startup and scene loading.
The complete wrapper spans `0043E9B0..0043E9C6`, with 23 bytes and eight instructions.
It calls guard `004531B0`, tests full EAX, and conditionally calls setup thunk `00451540`.
The actual original guard returns one. The setup thunk tail-jumps to `00450BB0`.
The packet retains that larger provider's 543 raw bytes without complete instruction qualification or a recovered setup claim.

One fixed private compile pair succeeds. Both complete objects contain 21 bytes rather than 23.
The compiler replaces the native zero-route XOR and RET with an early RET after the result TEST.
On that zero route, EAX and the defined arithmetic flags match. AF remains undefined in both sequences.

That route remains unreachable through the actual original return-one guard.
The second CALL moves one byte later. Under the same mapped entry, its return address changes from entry plus fourteen to entry plus fifteen.
The unchanged native-body check rejects both objects. Final placement, instruction fetch, and complete provider behavior remain unqualified.

The full-object receipt is `.local/physics/track-view-startup-0043e9b0-v1/inspection-01.json`.
Its SHA-256 is `c50365ed32b42da9b6eb67d4b67f391fabb6091a2b26c151581d1ce4cf4ca9e6`.
Independent inspection matches all 71 inputs, including fifty compile inputs and fourteen outputs.
Both physical objects contain one public body, two unresolved actual providers, and no helper body or storage owner.
The receipt retains all metadata, symbols, auxiliary records, strings, bindings, and native positive and negative controls.
The existing header aliases and standard-library directives remain metadata, not new provider bodies.

No variant, source adoption, normal build, recovery credit, or runtime execution follows.

## Track-environment startup boundary

The actual startup caller reaches missing initializer `00593150` at `00573065`, before models, camera, view, and scene loading.
The initializer spans `00593150..0059317A`, with 43 bytes and nine instructions.
It calls the actual profile provider, clears EAX, writes three DWORDs and two bytes in order, and returns full EAX one.
Every store retains EAX zero and the defined XOR-zero arithmetic flags. The final MOV-one does not change those flags.
The private proposal preserves the source-level write widths and order, but the complete object check rejects its machine-state differences.

The provider spans `00593180..005933C1`, with 578 bytes and 186 instructions.
The catalog splits its initial six-byte CL read from the remaining 572 bytes. This entry is not a six-byte thunk.
It constructs sixty profile prefixes once, registers an actual exit callback, and loads the original `CrowdSound` profile through genuine RTS imports.
A signed check after the first load selects an early destructor route for counts outside zero through fifty-nine.

The second load precedes later count reads without another bound. Uninitialization and parse loops reread count after actual provider calls.

Two static LLVM reads succeed. Independent inspection matches all eighteen capture inputs, all 621 bytes, and all 195 instruction rows.
The native capture is `.local/physics/track-environment-00593150-v1/capture-01/evidence.json`.
Its SHA-256 is `924c5a58a568d5a5360f741cabdb017a47ba41886d0dab5b03b8817ff81c26f1`.
The private contract checks local branch targets, stack merges, return depths, five original RTS import bindings, and complete startup caller evidence.

The contract receipt is `.local/physics/track-environment-00593150-v1/contract-03.json`.
Its SHA-256 is `d6e893f191df2bb8d827bd9bd9041279ea69063d026122b8f939eb4a1ef878b4`.
Its literal-address audit checks 2,336 source files without an environment-state owner match. Computed aliases and complete state ownership remain unproved.

### Private initializer compile check

One fixed private compile pair succeeds. Both objects contain 55 bytes and eight instructions, not the native 43 bytes and nine instructions.
The native XOR is absent. At the first store fault, EAX and arithmetic flags retain the actual provider's residue.

The compiler then sets EAX to one before the four remaining zero stores.
At those later store faults, EAX is one instead of native zero. The return retains provider flags instead of the native XOR-zero state.

The full-object receipt is `.local/physics/track-environment-00593150-compile-v1/inspection-01.json`.
Its SHA-256 is `c21c95583f67acbad073e81e842c5bd07654519a71cf2dc9f51643c709191374`.
Independent inspection matches all 86 inputs, including 65 compile inputs and fourteen outputs.
Each complete object has ten physical regions, one canonical public body, six unresolved providers or views, and no helper body or storage owner.
The receipt retains all metadata, symbols, auxiliary records, strings, bindings, and native positive and negative controls.

The unchanged native check rejects both objects. No variant, compiler retry, source adoption, or normal build follows.

The physics recovery count remains unchanged. Complete metadata semantics and drop-in component compatibility remain unqualified.

No original component or recovered runtime runs. No provider body, storage owner, shared implementation, or recovery credit enters the project.

### Track-environment reached dependencies

Three further static reads cover helper `005933D0`, exit callback `00593450`, and immediate provider `005F58D0`.
Independent inspection matches all 276 bytes, all 98 instruction rows, and 36 current input identities.
The helper accepts signed negative counts, rereads count after the provider, and writes three record fields before the incremented count.
The callback destroys sixty profiles in reverse order through actual thunk `005CFCD2`, not uninitialization thunk `005CFCC0`.
The original import binds `rts.dll!??1ProfileValue@@UAE@XZ` through IAT `006E96F0`.

The frozen pre-read plan incorrectly names the callback callee. The original plan and capture receipt remain unchanged.
The versioned contract supersedes that callee interpretation and checks every direct transfer against original bytes.
It also checks the immediate provider's seventeen-word packet, including pointers to both mutable public argument words.
Two late FLD instructions sample those words around packet cleanup before calls to actual conversion helper `006C5018`.
The larger `0051370A` provider, floating-point dependencies, complete record layout, and storage ownership remain unproved.

The corrected contract receipt is `.local/physics/track-environment-dependencies-v1/contract-v2-01.json`.
Its SHA-256 is `74494d675cdaf7caff0cadede084861ec2edd00ee4d45692510047defab4646c`.
The native capture receipt has SHA-256 `7160b3d26bdefb9a24d38b734c79132648bd2e90a41b91928ba82c01015907b2`.
No additional decoder read, compiler run, source proposal, source adoption, or recovery credit follows.

### Private track-environment exit compile check

One fixed Debug and Release pair checks callback `00593450..0059346E` through the existing genuine profile-destructor declaration.
Both compiles succeed, but both emitted bodies contain 37 bytes instead of native 31 bytes.
The undefined region operand correctly retains its `26E8h` addend. The destructor call operand moves from offset 21 to offset 25.

The candidate adds a four-byte NOP before the first cursor subtraction.
Its backward branch targets the subtraction after that NOP. The NOP occurs once, not once per profile.
The candidate uses `SUB EDI,1` instead of native `DEC EDI`.
The final SUB clears CF, while native DEC retains CF from the final destructor.
The matching reverse receiver sequence does not remove this return-state difference.

The full-object receipt is `.local/physics/track-environment-profile-exit-compile-v1/inspection-01.json`.
Its SHA-256 is `07a2c440824332eb0b622663440ad24fb401e46f673eee731431c2ccfa46945b`.
Independent checks match all 89 input identities and both complete objects, including ten contiguous physical regions per object.
The receipt retains metadata, symbols, auxiliary records, strings, relocations, a native positive control, and eleven rejected mutation controls per object.

The original receipt incorrectly states that the NOP repeats. The original evidence remains unchanged.
The separate correction checks the actual backward-branch displacement and preserves the valid CF rejection.
Its receipt is `.local/physics/track-environment-profile-exit-compile-v1/correction-01.json`.
Its SHA-256 is `3ae9c7d8915cfe09b12d747369db81c8882d49c28c4fd0646493711d3b6fbcc2`.
All 92 correction inputs remain unchanged. No inspector rerun or source variant follows.

Neither body qualifies for source adoption. No normal build, recovery credit, original component, or recovered runtime follows.
Complete metadata semantics, storage lifetime, and final component mapping remain unqualified.

### Private environment-append compile check

The first readable proposal for `005933D0..00593441` calls existing canonical provider `write_track_position_005f58d0`.
It adds no duplicate provider or state owner and retains raw coordinate words, signed-negative counts, and unsigned offset wraparound.

The first isolated Debug compile fails because its header context includes Winsock before Winsock2.
It emits no object, and Release does not start. This failure does not establish a native-body mismatch.
The failed receipt, diagnostics, partial PDB, source, and original packet remain unchanged.

A separate reviewed pair adds only the normal CMake definitions `WIN32=1` and `WIN32_LEAN_AND_MEAN`.
It uses the unchanged source. Both compiles succeed, but each emitted body contains 164 bytes instead of native 114 bytes.
The compiler adds a security-cookie read and two security-check call sites.
It also allocates the stack before the first count read and stores local Z before the argument pushes, unlike native code.
The fresh count read still precedes provider-packet cleanup. That matching order is not a rejection reason.

The failed-attempt audit is `.local/physics/track-environment-append-normal-context-v1/failed-audit-01.json`.
Its SHA-256 is `88a182f155038aa5cac3e746e3669be90be2cb118eb21c06c93f19f62793800b`.
The complete-object receipt is `.local/physics/track-environment-append-normal-context-v1/inspection-01.json`.
Its SHA-256 is `fc064be6b5f78ff0d49165d34d236d94ffc13c2754097a4a905e732b40729a36`.
It retains 376 input identities, both complete objects, the native positive control, and fourteen rejected mutation controls per object.
The native check requires all 114 bytes and nine bindings, including each actual region addend.

The unchanged native check rejects both emitted bodies. No source adoption, normal build, recovery credit, or runtime execution follows.
Complete metadata semantics, pointer domains, arbitrary stack aliases, and final component mapping remain unqualified.

### Environment-volume consumers

Three static reads cover consumer `00593990..005939F4`, query `00593A00..00593A18`, and wrapper `004ED190..004ED1A5`.
The capture contains 148 bytes and 51 instructions. An independent audit checks all 39 current evidence inputs.
Its receipt is `.local/physics/environment-volume-consumer-frontier-v1/contract-01.json`.
Its SHA-256 is `0c4cef065daf4d80a1a837e60b34aee8f928a761d8113690fd0f7cc4b8630258`.

The consumer uses signed counts without a sixty-entry clamp. It reads count again after each actual provider call.
Zero mode multiplies a fresh scale by the public float through x87, then stores the rounded outgoing float.
Nonzero mode passes a fresh raw word from `00D8C314` without a float conversion.

The query loads original constant `3F800000`, subtracts `00D8C314`, multiplies by `00D8C318`, then adds a second fresh `00D8C314` sample.
It returns the extended result in ST0 without an intermediate single-precision store.
The current build settings and checked readable source patterns do not establish equivalent assembly-free x87 behavior.
No approximate SSE expression enters the project.

The wrapper dereferences its holder in ECX. A null target returns with `RET 4` without a public-word read.
A nonnull target reads and rewrites that public word, then tail-jumps to actual provider `004F0790`.
The self-write retains a distinct possible fault stage. The complete target behavior remains unqualified.
No source implementation, normal build, runtime execution, or recovery credit follows from these reads.

### Actual environment-volume provider

The wrapper's nonnull route reaches complete provider `004F0790..004F07D1`, with 66 bytes and seventeen instructions.
One static read captures the body. A separate path-spelling correction precedes that read, without another decoder invocation.
The original command packet remains unchanged.

Two x87 comparisons read fresh public float words and the original zero and one globals.
FNSTSW writes AX after each comparison. The first branch tests AH parity, while the second masks EAX with `4100h`.
The lower route stores positive zero and retains incoming EAX's upper half with the first status word in AX.
The upper route stores one and returns EAX zero.
The raw route reads the public word a third time and stores that exact word.
All three routes return with `RET 4`, which also establishes the nonnull wrapper's cleanup.

With stable input and normally completed masked comparisons, the raw route preserves negative zero and the original NaN payload.
These cases do not establish a general host clamp or SSE substitute.
FNSTSW is nonwaiting. Pending state and unmasked exceptions do not imply that every later integer store or return is prevented.

The independent contract receipt is `.local/physics/environment-volume-provider-frontier-v1/contract-01.json`.
Its SHA-256 is `338f2f03588c867d025504bc3c12ea463e6e3a816566c523ee9215bc13837bd5`.
All 33 current inputs match. The audit checks every instruction, seventeen rejected mutations, and four bounded status-bit cases.
No source implementation, compiler run, normal build, runtime execution, or recovery credit follows.
Complete floating-point environment behavior, constructor behavior, state ownership, and final component mapping remain unqualified.

### Environment-volume constructor contract

The complete constructor `004F05F0..004F06E0` contains 241 bytes and 77 instructions.
Both return routes use `RET 28h`, which removes ten public DWORDs.
The fifth word supplies the actual volume-provider argument. The constructor pushes it before many later initialization stores.
The provider, not a direct constructor store, writes receiver field `20h`.

The seventh public word supplies an initial byte at receiver `153h`.
After three optional virtual calls, the constructor overwrites that public DWORD with the final provider result before its conversion branch.
The numeric route uses FILD from that scratch word, a fresh global multiply, and FSTP at receiver `18h`.
The minus-one route restores EDI before its floating-point store, then restores ESI and EBX afterward.
The first public word is a fresh optional-interface read after the volume call, not an entry-time cached value.

The independent contract checks all original bytes, 28 current evidence inputs, ten public-word equations, and 77 rejected instruction mutations.
Its receipt is `.local/physics/environment-volume-constructor-frontier-v1/contract-01.json`.
Its SHA-256 is `d09f0b28db3bf3410e647ac8fe72fa18f35243048f20dda0cf83a2ac14709880`.
The native table publication and ordered stores do not establish a complete allocation owner or a bulk-zero initialization model.
Actual virtual targets, caller behavior, complete floating-point exception behavior, and final component mapping remain unqualified.
No source implementation, compiler run, normal build, runtime execution, or recovery credit follows from this capture.

### Environment-volume getter contract and private check

The complete getter `004ED1B0..004ED1C0` contains seventeen bytes and seven instructions.
It captures the holder's first DWORD once into EAX, then tests that target.
A nonnull target causes FLD from target plus `20h`. A null target causes FLD from actual global `006EA454`.
That global matches existing canonical `nr::physics::track_zero_006ea454`, not a new constant owner.

Both routes return through ST0 with plain RET and preserve the TEST flags, ECX, EDX, and nonvolatile registers.
Neither route performs arithmetic or an intermediate float store. Native x87 state and exception behavior remain applicable.
The holder itself has no null check.

The native contract receipt is `.local/physics/environment-volume-getter-frontier-v1/contract-01.json`.
Its SHA-256 is `a7a43dbc104ae23941b71566cf9b1dbf9c0e9f88e05c524e2458d2c10f39aa08`.
The pure audit checks 31 current inputs and seven rejected instruction mutations.
The partial source views establish only the accessed fields, not allocation size, ownership, or lifetime.

The first readable C++ proposal compiles once in Debug and Release, but each actual body contains forty bytes.
It pushes ECX before the holder read, then copies the float through MOVSS, a stack store, and FLD.
The native body directly loads the float with FLD and performs no initial stack write.
The added scratch accesses and earlier stack write change the access sequence and possible fault boundaries.
Ordinary float results do not remove those differences. Both proposals fail the complete native-body check.

The complete-object receipt is `.local/physics/environment-volume-getter-frontier-v1/inspection-01.json`.
Its SHA-256 is `b7e884364c8327173238e0fa2c670a05fb0326fbe98721b503884330376ef64a`.
It retains 83 current input identities and both complete physical objects, with ten regions per object.
The native positive fixture passes, and twelve mutation controls fail per object.
No source variant, compiler retry, canonical implementation, normal build, runtime execution, or recovery credit follows.

### Getter IA32 context and return-type limit

A separate fixed compiler pair uses the unchanged getter source with only `/arch:IA32` added to its compiler flags.
The first SSE-default rejection and its complete objects remain unchanged.
Both IA32 compiles pass, but each body contains 32 bytes instead of seventeen.
IA32 removes SSE instructions, but retains the initial stack write and FSTP/FLD scratch sequence before each return.
The global relocation moves to offset twenty. The unchanged native-body check rejects both objects.

The IA32 receipt is `.local/physics/environment-volume-getter-ia32-compile-v1/inspection-01.json`.
Its SHA-256 is `8c38167fbede899a7643fab5c593e19f68f2d8eacea86566cbe4f97d779c0fa2`.
It retains 114 input identities, both complete objects, all first-attempt evidence, and twelve rejected mutation controls per object.
No global project option, source variant, canonical implementation, normal build, runtime execution, or recovery credit follows.

The retained getter decompile declares `float10`, and caller `00563BD0` uses a `float10` local before multiplication and comparison.
Those decompiler observations do not establish the original C++ return type or the caller's native instruction sequence.
The current source's C++ `float` return remains an unproved representation of the direct-FLD/ST0 boundary.
The later caller read checks that native boundary. It does not establish an original C++ return declaration.

### Native volume-getter caller boundary

One decoder read covers caller `00563BD0..00564A73`, with 3,748 bytes and 1,187 instruction rows.
Its complete entry-based partition identifies the genuine getter call at `0056460C`, not a guessed E8 byte occurrence.
The pure audit checks all bytes, direct transfers, internal branch starts, and the selected forty-byte boundary.
Its receipt is `.local/physics/environment-volume-caller-frontier-v1/contract-01.json`.
Its SHA-256 is `aa4525d6999c9d729cb041f618842b00e6d7f7047ec1961af49ef191db65171d`.
All 54 current inputs match, and 21 mutation controls fail.

The caller tests the holder's target, then passes the holder address in ECX without a public argument push.
The getter still reads the holder freshly. Its plain RET restores the caller's pre-call ESP.
FMUL DWORD `0074E914` immediately consumes ST0 at `00564611`.
FCOMP DWORD `[ESP+14h]` follows at `00564617`, without an intervening store, conversion, or stack adjustment.
No intermediate binary32 store occurs between the call and comparison. FMUL uses the current x87 control state.

FNSTSW AX, TEST AH,05h, and JP distinguish completed ordered less-than from the other completed comparison outcomes.
The audit does not assume universal exception masking or delivery timing.
The selected boundary does not prove all caller paths, providers, storage lifetime, or an original C++ return declaration.
No compiler, source implementation, runtime execution, or function credit follows from the caller read.

### Private wider-return check

The private double-return view retains the IA32 context and both volatile float reads.
Both compiler runs pass, but each emits the same 32-byte scratch-store path as the earlier float-return view.
The native getter contains 17 bytes and no scratch store. The return declaration alone does not explain the difference.

The first observer stops before output because its external-symbol assertion omits the actual undefined `__fltused` marker.
A separate observer records that marker without changing the native acceptance rule.
Its receipt is `.local/physics/environment-volume-getter-wide-return-v1/inspection-v2-01.json`.
Its SHA-256 is `0918fb599e19f2f1cfbd2fc1a94df5fa6dd75703265bba2844def72bd0688d7b`.
All 170 input identities match. Both complete objects remain native rejections.
No marker owner, canonical getter, normal build, runtime execution, or function credit follows.

### Private ordinary-read getter check

The next proposal changes only the selected float field and zero-global access from volatile reads to ordinary reads.
It retains the double-return ABI view, volatile holder-pointer capture, IA32 context, and all existing pragmas.
Both fixed compiler runs pass. Their complete instruction bodies match the native seventeen bytes after the genuine zero-global binding.
The objects contain 4,000 bytes in Debug and 959 bytes in Release, with ten physical regions each.

The separate observer retains all object bytes, metadata, symbols, auxiliary records, strings, and relocation records.
Its receipt is `.local/physics/environment-volume-getter-ordinary-read-v1/observation-01.json`.
Its SHA-256 is `580963b3d826033503883e33b0edfffb82f71a4c55ef126dce7cb8f87d3d4536`.
All 202 current input identities match. Fourteen changed-input controls fail per object.

Both actual objects retain the undefined `__fltused` marker alongside the genuine zero global.
The observer separates the instruction match from that unresolved dependency. It does not change the earlier native acceptance rule.
No marker owner, whole-object qualification, canonical getter, normal build, runtime execution, or function credit follows.
These ordinary reads do not establish immutable memory, a concurrency contract, or the original C++ declaration.

### Getter compiler-marker provider

The installed x86 `msvcrtd.lib` and `msvcrt.lib` each contain an actual `fltused.obj` provider for `__fltused`.
Both decoded providers define four data bytes, `75 98 00 00`, with no executable section or other external symbol.
The installed `crt/src/vcruntime/fltused.cpp` defines the matching value `0x9875`.
The private getter objects already request those CRT libraries through their actual directives. Neither object has a relocation to the marker.

Both inspected normal archives contain 79 undefined, value-zero marker entries and no marker definition or relocation.
All 1,725 regular COFF members in each normal archive receive symbol inspection.
The installed libraries also contain unsupported member formats, so their raw-string checks do not prove exhaustive symbol coverage.

The receipt is `.local/physics/getter-float-marker-frontier-v1/evidence-01.json`.
Its SHA-256 is `357009aea02c5f43b1772e97582fa49c6b1012b70046bd05b94bc4083edbf248`.
All ten input identities match before and after the read. Both normal archive hashes remain unchanged.
Independent reads also match the complete installed provider objects and their data definitions.

This evidence establishes an available provider and an existing archive pattern, not a completed link or original-game marker identity.
The next adoption check can retain this explicit compiler dependency without a new owner or symbol suppression.
No getter adoption, normal build, runtime execution, or function credit follows from the marker read.

### Volume getter normal adoption

The canonical source now supplies `environment_volume_004ed1b0` for Main `004ED1B0..004ED1C0`.
Both normal objects match all seventeen native bytes after the genuine zero-global binding at `006EA454`.
The direct FLD paths retain the captured target, TEST flags, untouched ECX and EDX, and plain returns.
The double return remains a source ABI view, not an original C++ declaration.
The header defines accessed fields, not their owners or full object lifetimes.

Only this source receives `/arch:IA32`. Actual Debug and Release compiler traces show the option, with every old command group unchanged.
Both library builds pass without warnings or errors. No behavioral test or recovered runtime runs.
The normal Debug object contains 3,820 bytes. The Release object contains 919 bytes.
All ten physical regions match each complete object.
Private-to-normal differences remain within the unchanged house debug and checksum metadata rule.

The normal receipt is `.local/physics/environment-volume-getter-normal-gate-v1/qualification-01.json`.
Its SHA-256 is `3549620621f2eaca2406e4ca5aac063e694d74a524c3991bf50f7a5ed87a6b9b`.
All 412 current input identities match. Eighteen changed-input controls fail per configuration.
The generated projects differ only through the new source item and its source-specific metadata.
The protected checks retain 133 files, ten source proofs, sixteen added proofs, and four existing output-root counts.

Each archive grows from 1,725 to 1,726 members, with one getter provider and the unchanged existing zero-global provider.
All 1,714 old non-MASM payloads retain their exact bytes, names, and order.
Eleven named MASM members differ only in their four-byte timestamps.
The compiler marker stays undefined and unrelocated. Its reference count changes from 79 to 80 through the new getter alone.
No marker owner enters the archive. Its matching installed CRT providers remain explicit dependencies, not a completed final-link result.

The earlier marker survey retains its ten original identities without a refresh.
Eight inputs remain current. Fresh baseline copies retain the two historical archive byte identities.
Each source and copy timestamp matches its own receipt. Only bytes and hashes must agree across source and copy.
The fresh `root-26` snapshot contains 4,001 copies. Root checks all 8,002 source/copy identities before adoption.
Its receipt SHA-256 is `9a69686fcadb6119408dc83122cd25a27abd784c7924cd2ca6e6377c58b2cb24`.

This audio getter adds one menu body, not a physics body. The menu total becomes 976, and the project total becomes 3,941.
Final-link resolution, complete metadata semantics, archive-index semantics, state lifetime, and drop-in component compatibility remain unqualified.
All original files and private evidence remain local and untracked.

### Native audio-holder construction bridge

The complete body at `004ED0D0..004ED15D` contains 142 bytes and sixty instructions.
The pure audit checks all instruction bytes, seven direct edges, ten-word forwarding, and `RET 28h` cleanup.
Its receipt is `.local/physics/environment-audio-holder-frontier-v1/contract-01.json`.
Its SHA-256 is `cf3c64281f43b7a5b3577395532152f80f7885eb6750e9468e56b9b21da3f932`.
All 102 input identities match, and 137 changed-input controls fail.

The bridge samples its first public word before it clears the holder target.
It samples the remaining words after the allocation call, at their distinct native stack positions.
The constructor receives all ten words in order. Its fifth word reaches the genuine volume provider.
The registration tag retains the third public-word sample from before construction.

After construction, the bridge samples the reference word before it publishes the target through the holder.
It then writes three distinct reference values: N+1, N+2, and N+1, with 32-bit wraparound.
The final DEC flags select a virtual call only for initial N equal to `FFFFFFFF`.
The later registration receives the holder address and captured tag, not a fresh target sample.

The initial clear and later target writes can alias incoming words, outgoing packets, and saved-register slots.
The native reads and POP instructions consume the actual bytes at their respective stages.
An intact-slot or immutable-packet assumption does not replace those effects.
Allocator `004F0710` and the conditional virtual provider remain unresolved dependencies.
This contract adds no storage owner, complete type, source implementation, normal build, or function credit.

### Private audio allocation-provider check

The first readable proposal for `004F0710..004F0726` compiles in both fixed configurations.
Both emitted bodies contain 28 bytes instead of native 23 bytes.
The genuine external pointer-cell relocation remains at offset two, without a storage definition.

The emitted body captures the global pointer in EDX, then saves ESI before its first pointer-based read.
Native code captures the pointer in ECX and creates no saved slot.
Later data faults therefore use ESP S-4 instead of native S.
The added PUSH and POP also introduce stack accesses and saved-slot alias effects.
The emitted return paths retain different ECX and EDX values.

For matching samples, the ordinary success comparison retains the same first-minus-last flags.
Both empty routes retain the same full-EAX zero and defined XOR flags.
Those matching flags and ordinary return values do not repair the register, stack, alias, and fault differences.

The receipt is `.local/physics/environment-audio-allocator-compile-v1/observation-01.json`.
Its SHA-256 is `48f690a524e85cff7adaf483b642a60114fa96281505bc45571c3a3d85875154`.
All 174 input identities and three nested observer-source identities match.
The complete objects contain 4,065 Debug bytes and 972 Release bytes, with ten physical regions each.
Eight shared native controls reject changes.
Eleven object controls and eight physical controls reject changes per configuration.
No source variant, compiler retry, canonical implementation, owner, normal build, runtime execution, or function credit follows.
