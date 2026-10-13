# Graphics recovery

The first graphics source contains two complete pixel functions from `rend_ogl.dll`.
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
The source gives no meaning to the first 12 bytes of the object.
The caller must supply valid memory. Neither binary function performs bounds checks.

## Local evidence

The Ghidra project and reports remain in `.local/graphics`.
`small-functions.txt` contains instructions, references, and decompiler output for functions of 96 bytes or fewer.
`analysis.log` records the successful import and analysis. `export.log` records the successful export.
`tools/graphics/ExportGraphics.java` exports this evidence and restricts its output to `.local`.

Ghidra rejects project path components that start with a period.
The junction `H:/OpenNR2003LocalGraphics` points to `H:/OpenNR2003/.local/graphics`.
The project files remain physically inside `.local`.

## Verification and remaining work

`tools/graphics/pixels_check.cpp` covers all 65536 possible RGB565 pixels.
The check covers color expansion, round trips, the return pointer, row strides, unaligned access, and adjacent bytes.
It also covers color truncation and ignored alpha.
The MSVC Win32 Debug build succeeded on October 13, 2026. The exhaustive `pixels_check.exe` check passed.
This check runs only newly compiled source.

The OpenGL context, textures, geometry, and renderer interface remain unrecovered.
Static analysis and full function exports for `rend_dxg.dll` and `rendserv.dll` are complete.
Their exports remain in `.local/graphics/full`, with the full OpenGL export.
Their renderer source remains unrecovered.
No original executable or renderer DLL ran during this work.
