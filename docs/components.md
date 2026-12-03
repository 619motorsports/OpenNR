# Component replacement status

The target covers 26 original game executables and dynamic-link libraries (DLLs).
A replacement `binkw32.dll` is out of scope for this project.
No component qualifies as a full drop-in replacement yet.
A drop-in replacement must keep the original interfaces and runtime behavior with existing assets and other components.

## Component inventory

Static analysis of the local stock installation lists 27 32-bit x86 Portable Executable (PE) files with 1,314 export records.
A PE file is the standard Windows format for executables and DLLs.
The inventory records 3,621 ordinary imports and seven delay imports.

| Component files | Export records |
| --- | ---: |
| `NR2003.exe`, `server.exe` | 287 each |
| `config.exe` | 18 |
| `rts.dll` | 333 |
| `rend_ogl.dll`, `rend_dxg.dll` | 41 each |
| `rendserv.dll` | 50 |
| `binkw32.dll` | 81 |
| `ogg.dll`, `vorbis.dll`, `vorbisfile.dll` | 43, 29, 25 |
| `SierraPt.dll` | 32 |
| `psapi.dll` | 19 |
| `dxcompiler.dll`, `dxil.dll` | 2 each |
| Eight `paintkit` DLLs | 3 each |
| `PapyRes.dll`, `oggenc.exe`, `SierraUp.exe`, `validate.exe` | 0 |

The eight Paintkit DLLs are `convert.dll`, `filetool.dll`, `play50.dll`, `script.dll`, `soundext.dll`, `spriteeng.dll`, `sprstuff.dll`, and `vectorgfx.dll`.
Zero exports do not remove a component from the replacement target.
Across the inventory, 579 imports match bundled exports, and 116 external import descriptors come from Windows system libraries.

## Current build boundaries

The default Win32 Release build produces all 26 in-scope executables and DLLs from source in the original folder layout.
The build does not copy stock binaries into any output slot.
Each component keeps its private resources in `.local` when original resource payloads are needed.

| Component | Current build boundary |
| --- | --- |
| `NR2003.exe`, `server.exe` | Both link cleanly in Win32 Release with zero unresolved symbols and all 287 named exports. Full runtime behavior remains untested. |
| `config.exe` | Source-built executable with 18 matching exports, nine local resources, and 42 named RTS imports. Dialog execution remains untested. |
| `rts.dll` | Source-built DLL with 333 matching exports, including 19 data exports. Isolated tests cover loading, version queries, shared profile state, and stream lifecycle. |
| `rendserv.dll` | Source-built DLL with 50 matching exports and one version resource. Isolated tests cover startup, named world and Scene creation, and shutdown with rebuilt RTS. |
| `rend_ogl.dll` | Source-built DLL with 41 matching exports and one version resource. Isolated tests load the DLL with rebuilt RTS and create and release a Scene in OpenGL. |
| `rend_dxg.dll` | Source-built DLL with 41 matching exports and one version resource. Isolated tests cover loading, `ParseString`, and effect compilation. Direct3D drawing remains untested. |
| `PapyRes.dll` | Source-built DLL with private resource bundle and image data. Runtime compatibility remains untested. |
| `ogg.dll` | Source-built DLL with 43 matching exports, original ordinals, and eight imports from `MSVCRT.dll` and `KERNEL32.dll`. Full runtime behavior remains untested. |
| `vorbisfile.dll` | Source-built DLL with 25 matching exports and 44 imports bound to original providers and Ogg ordinals. Full playback behavior remains untested. |
| `vorbis.dll` | Source-built DLL from historical codec source with 29 matching exports, including four data arrays. Compiler math lowering differs from stock. |
| `psapi.dll` | Source-built DLL with 19 matching exports, one version resource, and seven delay imports from `IMAGEHLP.dll`. Hardware profiling remains untested. |
| `binkw32.dll` | Out of scope. `NR2003.exe` and `server.exe` link against `binkw32_imports.lib` generated from `src/runtime/binkw32_imports.def` and load the original `binkw32.dll` at runtime. |
| `SierraPt.dll` | Source-built DLL with 32 matching exports and 54 resource payloads. Isolated tests cover patch inspection and loopback downloads. |
| `SierraUp.exe` | Source-built executable with nine resources. Isolated tests cover wizard dialogs, checksum dialog, and queued HTTP, passive FTP, and WON requests. |
| `validate.exe` | Source-built console executable. Isolated tests pass with synthetic files. |
| `oggenc.exe` | Source-built encoder from public Xiph releases. Stereo encoding passes with synthetic audio. |
| `dxcompiler.dll`, `dxil.dll` | Source-built 32-bit DLLs from the pinned public DirectX Shader Compiler revision. Shader compile passes in isolation. |
| `paintkit/convert.dll`, `paintkit/soundext.dll` | Source-built DLLs with three matching exports each. Isolated hosts cover selected commands and host calls. |
| `paintkit/script.dll` | Source-built DLL with three matching exports and one version resource. An isolated host runs synthetic bytecode. |
| `paintkit/filetool.dll` | Source-built DLL with three matching exports and one version resource. Isolated tests cover file operations with rebuilt Script and Convert. |
| `paintkit/play50.dll` | Source-built DLL with three matching exports and 20 resource payloads. An isolated host covers built-in startup and text with rebuilt Script. |
| `paintkit/spriteeng.dll` | Source-built DLL with three matching exports. Isolated tests cover 42 message registrations, stock Paintkit bitmaps, and drawing through rebuilt Play50. |
| `paintkit/vectorgfx.dll` | Source-built DLL with three matching exports. An isolated host covers path drawing, curve sampling, and replay. |
| `paintkit/sprstuff.dll` | Source-built DLL with three matching exports and 20 resources. Isolated tests cover raster paths and BMP, TGA, and JPEG decoding. |

## Shared loading-head state

Config, Main, Server, `rendserv.dll`, `rend_ogl.dll`, and `rend_dxg.dll` import RTS getter `0x10001AC0` at ordinal 224.
An ordinal is the numeric index of an exported symbol in a DLL.
That getter returns the shared address `0x1002FD8C`, not the value stored at that address.
The rebuilt `rts.dll` owns this shared storage so components do not allocate separate copies.

## Main, Server, and Config layout

Main and Server each keep a separate 8,712,192-byte zero-initialized range.
The Main range starts at `0x00761000`, and the Server range starts at `0x00760000`.
Each executable also keeps a separate range of file-backed startup zeroes before that address.
Typed address views share this storage and do not define object sizes.

Server uses its own process entry at `0x006C6110` and `WinMain` at `0x005F4C90`.
Main and Server build separate audio rate and pan objects, and Server links with zero Main object dependencies.
The Server build maps 249 local resources.
Config links its startup tables, descriptor functions, 18 exports, nine local resources, and 42 named imports to rebuilt `rts.dll`.

## Third-party and utility components

Several standalone utilities and support libraries build from recovered C++ or pinned public releases:

- `validate.exe` implements the stock SHA-1 file validator in C++ and accepts synthetic manifest files.
- `oggenc.exe` builds from pinned public Xiph source archives (`libogg`, `libvorbis`, and `vorbis-tools`) stored under `.local/oggenc-build`.
- `dxcompiler.dll` and `dxil.dll` build from a pinned public DirectX Shader Compiler Git revision using Visual Studio ATL and the DIA SDK.
- `SierraPt.dll` and `SierraUp.exe` build from recovered C++ with local resource payloads. Live remote update servers remain untested.
- `binkw32.dll` is out of scope. The build generates only an import library (`binkw32_imports.lib`) for the original `binkw32.dll`.
