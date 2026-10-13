# Core game logic

The source recovers sixteen function bodies from `NR2003.exe`.
Seven functions read the series root, series count, selected index, or series records.
One function checks the allowed car classes for a series.
One function selects the first allowed class from class numbers 1 through 4.
Two functions expose and search the registry of car classes.
Five more functions change the selected series, search its directory, change the profile series, or return directory strings.

The series access methods and class query share `series_state`, which represents the original global state.
The class query also retains its explicit-state form for local checks.
It does not contain the series loader or a complete game loop.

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
| `0x00C5C2EC` | Unnamed state and profile data | `0x74` bytes |
| `0x00C5C360` | `records` | 16 records of `0x6C` bytes |
| `0x00C5CA20` | `count` | 4 bytes |
| `0x00C5CA24` | `car_count_address` | 4 bytes |
| `0x00C5CA28` | `car_counts` | Four four-byte counters |
| `0x00C5CA38` | `class_counts` | 32 four-byte counters |
| `0x00C5CAB8` | `category_value` | 4 bytes |
| `0x00C5CABC` | Unnamed profile data | `0x38` bytes |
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

The source calls `CategoryState::set_category_005995a0` on the unresolved object `category_state_00d9568c`.
The member declaration preserves the original `__thiscall` convention.
This convention passes the receiver in `ECX` and removes the four-byte argument during return.
The source declares the cleanup call and category setter without substitute definitions.
The object layout and validator remain unresolved.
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
| Loader `0x0056BD60` | Profile initialization, profile loading, profile cleanup, and filesystem methods. |
| Selection body `0x0056C050` | Car cleanup `0x0056C870`, category receiver, and virtual category setter `0x005995A0`. |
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
The two profile car objects and their methods remain unresolved.
The declarations do not invent their field layouts or define empty method bodies.

The same file recovers the getter at `0x00445140` (file offset `0x00045140`).
This getter returns the profile directory storage.
It also recovers the getter at `0x004FE250` (file offset `0x000FE250`).
The original second getter returns `cars` at address `0x00748A48`.
The data bytes at file offset `0x00348A48` are `63 61 72 73 00`.
The source uses an equivalent string at its relocated address.

The profile body still needs the game filesystem, filename getter, fallback selector, and car resource methods.
The selection body still needs car cleanup and category state.
The two new source files compile as 32-bit objects with their real unresolved symbols.
No runtime check or mock call substitutes for these dependencies.
The existing synthetic checks cover only the independent registry and series access functions.
