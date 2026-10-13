# Physics recovery

The physics work uses static analysis of `NR2003.exe`.
The executable remains in `NR_stock/Papyrus/NASCAR Racing 2003 Season`.
Its SHA-256 is `ABE08CA80B2EB94E571A2E5228A5F16CF226C140A5FBCA0E9A893E6A2D43A6F2`.
The image base is `0x00400000`.
Addresses in this document are virtual addresses in that image.

## Mechanical drag candidate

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

The callers at `0x0052EEA0` and `0x0052FAD0` remain unrecovered.
They call this routine at `0x0052EEB1` and `0x0052FC77`.
The original object at offset `0x5AE` supplies a float at offset `0x44` and an index at offset `0x4C`.
Without that object, the routine uses float zero and index one.

## Configuration references

The AI configuration uses records with a size of `0x18` bytes.
The first record starts at `0x0074AA70`.
Its section pointer is at offset `4`, key pointer at offset `8`, and float value at offset `16`.
The parser at `0x005AEF50` advances the key pointer by `0x18` bytes.
The parser stops at `0x0074B7F8`.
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

Recover the two callers and the configuration loader.
Then connect their state and configuration to the recovered routine.
