# Graphics recovery

The graphics source contains four complete pixel functions and two complete surface memory functions from `rend_ogl.dll`.
The names in the new source describe the observed behavior. The original class name remains unknown.
These functions do not provide a complete renderer.

## Binary identity

The source file is `NR_stock/Papyrus/NASCAR Racing 2003 Season/rend_ogl.dll`.
Its SHA256 is `73A3EAF2875023E9B7A6057E299F0FA1FAC99D32DE6EFB0A07E9724C27682840`.
The file contains 516096 bytes. Ghidra uses `x86:LE:32:default:windows` and image base `0x10000000`.

Ghidra 12.1.4 completed static analysis. Its function list contains 1354 entries in the image address range.
This count includes library functions and import thunks. A thunk transfers control to another function.
The count does not measure renderer completeness.

## Recovered functions

| Source method | Binary address | Size | Evidence |
| --- | --- | --- | --- |
| `PixelSurface::read_rgb565` | `0x10003a30` | 86 bytes | The function reads one 16-bit pixel and returns the output pointer. |
| `PixelSurface::write_rgb565` | `0x10003e10` | 71 bytes | The function converts a color and writes one 16-bit pixel. |
| `PixelSurface::read_color` | `0x10011990` | 578 bytes | The function selects the pixel format and returns a four-byte color. |
| `PixelSurface::write_color` | `0x10003bc0` | 501 bytes | The function selects the pixel format and writes a packed color. |
| `create_surface` | `0x10001250` | 372 bytes | The function allocates the surface and pixels, then updates the memory counter. |
| `release_surface` | `0x10001f50` | 63 bytes | The function frees the surface and pixels, then updates the memory counter. |

RGB565 stores red in five bits, green in six bits, and blue in five bits.
The output color stores blue, green, red, and alpha in that byte order.
Alpha describes opacity. The getter always sets alpha to 255.
The setter ignores alpha and discards the low color bits.

Both functions read a row stride at object offset `0x0c` and a pixel pointer at offset `0x10`.
A row stride is the byte distance between adjacent rows.
Both functions calculate the pixel address as `pixels + stride * y + 2 * x` with 32-bit arithmetic.
Both use the x86 `thiscall` convention. This convention passes the object pointer in register `ECX`.

The getter reads the pixel at `0x10003a48`.
Instructions from `0x10003a50` through `0x10003a78` expand the color fields with repeated high bits.
The instruction at `0x10003a7b` sets alpha to 255. The instruction at `0x10003a7f` sets the return pointer.
Calls at `0x10001963`, `0x100071ed`, `0x100084d2`, `0x1000887d`, and `0x10010789` reference this function.

The setter reads the color at `0x10003e10`.
Instructions from `0x10003e15` through `0x10003e3e` select and pack the color fields.
The instruction at `0x10003e50` writes the 16-bit pixel.
Calls at `0x100026ef`, `0x10002dca`, `0x10002ed5`, `0x10002fd9`, `0x100030cf`, `0x10003232`, and `0x10003326` reference this function.

The source retains the object offsets and the 32-bit address arithmetic.
It uses `memcpy` for unaligned pixel access. The binary uses unaligned x86 word access.
The caller must supply valid memory. Neither binary function performs bounds checks.

## Surface layout and format dispatch

The allocator at `0x10001250` requests 24 bytes at `0x10001259`.
It writes the format, width, and height at `0x1000137a`, `0x1000137c`, and `0x1000137f`.
It writes the pixel allocation size at `0x1000134e` and the pixel pointer at `0x10001370`.
The source retains all six fields and their original offsets.
The first field contains a format number. It does not contain a virtual function table.
`create_surface` recovers the allocator at `0x10001250` (372 bytes).
`release_surface` recovers the release function at `0x10001f50` (63 bytes).
Both functions call the original memory imports from `rts.dll`.
The imports use the C++ symbols `?_memAlloc@@YA?AW4success@@PAPAXK@Z` and `?_memFree@@YAXPAX@Z`.
The source declarations retain the original `cdecl` convention and the global `success` enum type.
The Win32 object retains these import dependencies. The source does not replace them with another allocator.

The allocator rounds rows to four bytes for formats 3 through 6, 8, 9, 12, 13, 15, and 17.
For two-byte formats, its exact expression is `(width * 2 + 2) & 0xfffffffc`.
For three-byte formats, its exact expression is `(width * 3 + 3) & 0xfffffffc`.
Formats 7, 14, and 16 use `width * 4` bytes per row.
Format 10 uses half the greater of width and four. Its allocation uses the greater of height and four.
Format 11 uses the greater of width and four. Its allocation uses the greater of height and four.
The source retains 32-bit wraparound arithmetic and signed dimension comparisons.

The allocator writes the allocation size at `0x1000134e` before its second memory request at `0x10001359`.
If that request fails, it frees the surface and clears the output pointer.
The unsupported-format branch at `0x100013b3` passes the output pointer address to `_memFree`.
The source retains that unusual behavior. Callers must use a supported format.
The allocator adds the pixel allocation size to the counter at `0x10075c14` after success.
The counter starts at zero in the original image. The new source names this counter `allocated_surface_bytes`.

The release function clears the allocation size at `0x10001f5e` and decreases the counter at `0x10001f65`.
It frees a non-null pixel pointer at `0x10001f75`, clears that pointer, and frees the surface at `0x10001f85`.
It does not accept a null surface pointer.
Calls at `0x10001ebe`, `0x10010625`, `0x100118f1`, `0x10011926`, and `0x100355d0` reference this function.
The allocator references appear in `.local/graphics/selected/10001250.asm`.
The release instructions and references appear in `.local/graphics/small-functions.txt`.

| Format number | Pixel storage | Read behavior | Write behavior |
| --- | --- | --- | --- |
| 3 | RGB565 | Expand five-bit and six-bit fields. Set alpha to 255. | Discard low color bits. Ignore alpha. |
| 4 | ARGB1555 | Expand five-bit fields. Expand the alpha bit to 0 or 255. | Store the high alpha bit and high five color bits. |
| 5 | ARGB4444 | Repeat each four-bit field to fill one byte. | Store the high four bits of each channel. |
| 6 | RGB bytes | Reverse red and blue. Set alpha to 255. | Store red, green, and blue in that order. |
| 7 | BGRA bytes | Copy blue, green, red, and alpha. | Store blue, green, red, and alpha in that order. |
| 8 | One intensity byte | Copy intensity to all color channels. Set alpha to 255. | Store the red channel. |
| 9 | One alpha byte | Set all color channels to 255. Copy alpha. | Store the alpha channel. |

ARGB1555 uses one alpha bit and five bits for each color channel.
ARGB4444 uses four bits for each channel, including alpha.
The returned color always uses blue, green, red, and alpha byte order.
Unsupported formats return opaque black. Writes to unsupported formats leave pixel memory unchanged.
These functions retain the original behavior for formats 10 and 11, which do not decode pixels here.

The read function selects its branch at `0x100119a1`.
The RGB branch reverses red and blue at `0x100119c7` through `0x100119d5`.
The write function selects its branch at `0x10003bd4`.
The RGB branch writes its three bytes at `0x10003c04`, `0x10003c0b`, and `0x10003c11`.
The original color constructor at `0x100039d0` reverses its red and blue arguments into BGRA byte order.
The color copy at `0x10003ba0` preserves all four bytes before the write dispatch packs them.
The recovered source uses the same byte order and packing operations without those temporary copies.

A call at `0x10010f8e` references `read_color`. A call at `0x10003391` references `write_color`.
These caller function boundaries need further analysis. The full export does not identify their containing functions.

## Local evidence

The Ghidra project and reports remain in `.local/graphics`.
`small-functions.txt` contains instructions, references, and decompiler output for functions of 96 bytes or fewer.
`analysis.log` records the successful import and analysis. `export.log` records the successful export.
`tools/graphics/ExportGraphics.java` exports this evidence and restricts its output to `.local`.
`.local/graphics/selected` contains instructions, references, and decompiler output for both dispatch functions and the allocator.
It also contains the original color constructor and color copy evidence.
`tools/ghidra/RecoverSelected.java` exported these functions from the renderer project in read-only mode.

Ghidra rejects project path components that start with a period.
The junction `H:/OpenNR2003LocalGraphics` points to `H:/OpenNR2003/.local/graphics`.
The project files remain physically inside `.local`.

## Verification and remaining work

`tools/graphics/pixels_check.cpp` covers all 65536 possible RGB565 pixels.
The check covers color expansion, round trips, the return pointer, row strides, unaligned access, and adjacent bytes.
It also covers color truncation and ignored alpha.
The dispatch check covers all 65536 pixels for each 16-bit format.
It covers all 256 channel values for the byte formats, alpha thresholds, row strides, and adjacent bytes.
It also covers unsupported formats with a null pixel pointer.
The MSVC Win32 Debug build succeeded on October 13, 2026. The exhaustive `pixels_check.exe` check passed.
This check runs only newly compiled source.

The surface memory source compiled as a Win32 object with `clang-cl` on October 13, 2026.
The object contains both original decorated memory import names and the zero-initialized allocation counter.
The allocator and release function received an instruction comparison against the local evidence.
Their runtime behavior remains unchecked because these functions require the original memory imports.

The OpenGL context, textures, geometry, and renderer interface remain unrecovered.
Static analysis and full function exports for `rend_dxg.dll` and `rendserv.dll` are complete.
Their exports remain in `.local/graphics/full`, with the full OpenGL export.
Their renderer source remains unrecovered.
No original executable or renderer DLL ran during this work.
