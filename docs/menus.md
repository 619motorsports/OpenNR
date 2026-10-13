# Core game menus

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
An executable that calls these methods still needs the unresolved dependencies below.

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

| Original address | Unresolved dependency | Evidence |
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
The resource methods have declarations, without replacement implementations.
No synthetic callback replaces an original dependency.
No original game executable ran.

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
