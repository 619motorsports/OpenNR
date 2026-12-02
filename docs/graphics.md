# Graphics

`src/graphics` builds `rendserv.dll`, `rend_ogl.dll`, and `rend_dxg.dll` in the original game folder layout.
It also supplies Main and Server model rendering and texture helpers.
See [component status](components.md) for export counts and build boundaries.

## RenderServer DLL

`rendserv.dll` builds from C++ with all 50 export names and ordinals, both export aliases, and its version resource.
An isolated host loads `rendserv.dll` with rebuilt `rts.dll`, creates a named world and a Scene, and unloads the DLL.
Full dedicated-server startup remains untested.

Key recovered subsystems in `rendserv.dll` include:

- CRT and runtime: private heap, thread data, streams, exit list, locks, 167 C++ initializer slots, and 18 diagnostic messages at `0x1002E449` and `0x1002E482`.
- Random and math: four random functions using both stock seed words (`0x10029090`), private `acos` (`0x10029470`), quaternion methods, and shared Euler matrix math (`0x10028370`).
- Renderer services: concrete table (`0x100344A8`, 134 slots), base table (`0x100346C0`, 132 slots), GDI mode selection, 24-bit drawing, and present timer (`0x10006240`).
- Scene graph: cameras, lights, `CompiledTSO`, `CompiledGfxObject`, portals, switches, `AnimatedTransform`, `Billboard`, `SelfLighting`, `TrackDetail`, `Segment`, `Scene` (59 methods), and `SunFX` (19 methods).
- Pixel formats and textures: texture slots 59 to 63, pixel loading in slots 67 to 69, and four 16-bit and 24-bit pixel formats.

## OpenGL renderer

`rend_ogl.dll` builds from C++ with all 41 matching exports and its version resource.
Isolated hosts load `rend_ogl.dll` with rebuilt `rts.dll` and create and release a Scene in a real OpenGL context.

Key recovered routines in `rend_ogl.dll` include:

- Shared Euler matrix math (`0x10058300`), auxiliary-vector dispatch (`0x1001E4A0`), and transform deletion adjustors (`0x10022B90`, `0x10023530`).
- Byte-aligned character search (`0x1005C640`) preserving low-byte targets, DWORD probes, and match-before-NUL order.
- Noise overlay (`0x100135E0..0x10013751`) using separate `FCOS` and `FSIN` instructions and extended intermediate arithmetic.
- Texture cache, material state, depth state, capability probe (`0x1000AA40`), and texture unit reset (`0x10012950`).

## DirectX renderer

`rend_dxg.dll` builds from C++ with all 41 matching exports, both export aliases, and its version resource.
The Release frame timer calls the named RTS import `rdtsc`.
Isolated tests load the DLL, run `ParseString`, and compile shader effects with rebuilt `dxcompiler.dll` and `dxil.dll`.
Full Direct3D frame drawing remains untested.

## Main and Server rendering helpers

`src/graphics` also supplies shared and per-image rendering helpers linked into `NR2003.exe` and `server.exe`:

- Quad codec read-only constants (`0x006F7424`, `0x006F7428`, `0x006F687C`) and particle emitter (`0x005835B0`).
- Renderer mode selector (`0x005D3600`) and style tables (`0x006F5D30..0x006F5DA3`).
- Crew texture selection and caching at Main `0x00574840` and Server `0x00574350` call loader `0x004288E0`.
- Model suspension (`0x00560550`) and wheel height (`0x00551890`) return results in the x87 `ST0` register.

## Known limits

Isolated Scene tests and effect compilation do not prove full in-game rendering compatibility.
Live Direct3D 8 and OpenGL runtime testing, full-screen mode transitions, and race rendering remain untested.
Original renderer DLLs never run during recovery.
