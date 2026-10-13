# Core game logic

The source recovers two functions from `NR2003.exe`.
The first function checks the allowed car classes for a series.
The second function selects the first allowed class from class numbers 1 through 4.
The source uses explicit arguments for the original global state.
It does not contain the series loader or a complete game loop.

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
`SeriesRecord` preserves this layout and leaves the other fields unnamed.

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
