# Graphics

The build supplies `rendserv.dll`, `rend_ogl.dll`, and `rend_dxg.dll` in the original game folder. See [component status](components.md).

## RenderServer DLL

Both builds match all 50 export names and ordinals, both export aliases, and the version resource. An isolated host loads each DLL with rebuilt RTS, builds a named world and a Scene, then unloads it. Full server startup is not tested. Evidence is `.local/rendserv-component-verified.json`.

C++ supplies 12 archive and loader export bodies. An isolated program checks archive cleanup and the shared loading head with rebuilt RTS.
The render server keeps its own heap, thread data, streams, exit list, and locks. The argument and environment readers use that heap. Both builds check those paths with real Win32 handles. Evidence is `.local/rendserv-crt-resources-verified.json`.
The CRT runs math setup, the C initializers, and all 167 nonempty C++ slots in order. Both builds check the six math hooks, callback order, and 111 startup ratios.
The CRT banner and error writer at `1002E449` and `1002E482` match all 18 messages on standard error. The dialog path is mapped but untested. Evidence is `.local/rendserv-crt-diagnostics-verified.json`.
All four random functions use the two stock seed words. The normal sampler at `10029090` keeps its extended result. Both builds match 3,084 finite samples each across 12 x87 settings. Evidence is `.local/rendserv-random-verified.json`.
C++ supplies the profile methods and both renderer binding functions. The string parser keeps the stock whitespace rules, including signed bytes. A test window checks the GDI mode choice and 24-bit drawing surface.
The three control services keep their table slots and the raw third scale value. Evidence is `.local/rendserv-services-verified.json`.
The viewport and scale accessors keep the original stores, including wrapped bounds and shared output pointers. Evidence is `.local/rendserv-state-verified.json`.
The line, fill, and bitmap text callbacks write a real 24-bit GDI surface. Tests check clipping, alpha, and color reads. The original font stays private. Evidence is `.local/rendserv-viewport-draw-verified.json`.
The present callback at `10006240` uses the rebuilt RTS clock and a 120-frame window. Isolated checks cover timer wrap, diagnostics, and the Win32 surface path. Evidence is `.local/rendserv-present-verified.json`.
The GDI mode callbacks create a window selection, restore the previous mode after a failed resize, and return a driver-name list. Evidence is `.local/rendserv-selection-mode-verified.json` and `.local/rendserv-driver-names-verified.json`.
Renderer slots 39–41 create point lights, infinite lights, and session objects. Both builds check their fields and lifetime through the rebuilt RTS heap. Evidence is `.local/rendserv-object-callbacks-verified.json`.
Renderer slots 42–48 keep the options block, both option masks, and the detail scale. The frame counter flag shares that block but sits outside the 28-byte copy. Evidence is `.local/rendserv-options-verified.json`.
The concrete renderer callbacks keep the three state-provider words at `10006CB0` and forward calls through slots 23, 24, and 50. Evidence is `.local/rendserv-renderer-callbacks-verified.json`.
Slots 59–63 manage retained textures. Slots 67–69 open pixel assets from decoded packets or allocate a new surface. Tests cover cache ownership, clipped draws, and alpha on a real GDI bitmap.
Four pixel formats keep their five read, write, and fill methods. Both builds check every 16-bit input word, pitch, and the original 24-bit copy order. Evidence is `.local/rendserv-pixel-formats-verified.json`.
Slots 74–77 and 79–80 look up scene objects, track list references, and transform bounding-box corners. Evidence for both resource groups is `.local/rendserv-crt-resources-verified.json`.
Slots 37 and 38 build perspective and orthographic cameras with both method tables. Tests cover default windows, clipping, mirroring, and reference counts. Both cameras use the private `acos` at `10029470`. A separate test checks its invalid-operation handler and replacement result.
The quaternion and inverse-angle methods keep their float stores and use extended intermediate values. The descriptor cache keeps borrowed pointers and retains results on lookup, including after a nested compile.
Slot 72 builds and releases a static scene. Recovered factories include Empty, TSO, Texture, lights, Group, Transform, AppNode, Shape, and the triangle and vertex-list types.
Slot 73 builds and links a `CompiledTSO` and its transform. Tests cover child references, translation, and removal through the scene list.
Portal names use the scene's name tree. The LOD and State switches select visible children. AnimatedTransform copies its keys; TSOReference copies and places the source lights. Both builds check these paths, Billboard and SelfLighting, and startup name-tree cleanup. Evidence is `.local/rendserv-scene-descriptor-families-verified.json`.
Appearance objects share materials and keep their own texture references. Slot 78 builds the four TrackDetail vertices and returns the original root+8 view. The Segment factory builds six geometry and material groups. Tests cover straight and curved patches, allocation failure, and cleanup. Evidence is `.local/rendserv-component-verified.json`.
Slot 70 builds a `CompiledGfxObject` and its two method tables. If transform allocation fails, the rebuilt code releases the bundle once. Tests cover this case in the factory and clone.
Slot 71 creates the Scene with its 59 methods. Both builds check array growth and failure, name lookup, object tree insert and remove, scratch updates, and teardown. The preview writes the two dedicated-server lines to a real GDI surface. Evidence is `.local/rendserv-world-scene-ratios-verified.json`.
The SunFX state keeps all 19 methods. Both builds check the sample grid and Scene glare and flare controls. Evidence is `.local/rendserv-sun-effects-verified.json`.
RenderServer `10028370` and OGL `10058300` share the same Euler matrix code. Each passes 73,056 finite bit and x87 status comparisons in both builds. Evidence is `.local/renderer-camera-scene-paintkit-verified.json`.
The archive and profile tables share one fatal-call entry at `10029160`. Evidence is `.local/rendserv-profile-objects-verified.json`.
The concrete table at `100344A8` keeps all 134 slots. The base table at `100346C0` keeps all 132. Both builds check the concrete slot order and bind the real table.

## Checked source

The OGL interface windows `100662E4..10066334` and `10066334..10066390` have exclusive ends. Their readonly bytes and typed pointer targets have bounded ownership checks. They do not establish the surrounding tables or complete objects.

The auxiliary-vector entry at `1001E4A0` uses C++ with its real thiscall interface. It captures the auxiliary receiver before dispatch. Its null route writes output words in native order.

Debug and Release each pass 3,192 finite comparisons. The proof permits only the declared same-value argument transport. It does not qualify arbitrary private frames, asynchronous observation, the target method's algorithm, or full renderer behavior.

The transform deletion entries at `10022B90` and `10023530` use genuine thiscall C++. The target reads the actual flag byte after destruction. The adjustor changes the receiver by `30` hexadecimal and tail-transfers without a new call frame.

Both configurations pass 3,780 finite root comparisons and 1,890 terminal-tail packet checks. The eighteen other ordinary providers, auxiliary code, two checked record windows, and genuine helper bindings remain intact. Destructor and free algorithms receive no new qualification from these boundary checks.

The Main quad codec uses three read-only words at `006F7424`, `006F7428`, and `006F687C`. The Release object keeps their original bytes and ten four-byte x87 reads. See `.local/startup-integration-check/main-quad-codec-constant-owners.json` and `.local/startup-integration-check/release-replay-contact-closure-coff.json`.

Main's particle emitter at `005835B0` uses the four-byte spacing value at `006F6878`. Release keeps the square root, multiply, and conversion in that order.
The renderer mode selector at `005D3600` reads the eight-byte aspect limit at `006F85D0`. Release keeps the divide and comparison without a store between them. The second native reader at `00613B0C` remains unbound. See `.local/startup-integration-check/release-render-sound-stage-coff.json`.

Main `00565830` and `00565840` use four read-only style tables from `006F5D30` through `006F5DA3`. The Release object matches the table bytes and preserves the first store before the late argument reads. See `.local/startup-integration-check/release-render-protocol-context-coff.json`.

Main `005D3E50` and `005D3E80` keep their single memory increment. The C++ version compiled to a separate load and store. The final Release object matches the eight stock bytes at each entry.

Main `00574840` and Server `00574350` select and cache the crew texture for a replay row. Both call the loader at `004288E0`. The Release objects keep the live signed divide, the 32-bit x87 timestamp stores, and the timestamp restore after the bind call. On failure, the loader queries the shared texture at Main `00BD786C` or Server `00BD68DC`. See `.local/startup-integration-check/release-paired-crew-texture-final-coff.json`.

The loader reads a float through renderer slot `+0xF0` before it adjusts the timestamp. The stock DirectX and OpenGL tables read their texture priority values. The dedicated renderer table returns zero. The configuration selects the DLL. The static check does not establish which DLL the game uses or that the bind runs. See `.local/paired-crew-texture-renderer-slot-native.json`.

## Character search

The C++ search at `1005C640` preserves byte alignment, low-byte targets, DWORD probes, repeated reads, and match-before-NUL order. The native packet contains 193 instruction bytes and eleven unreachable alignment bytes.

| Configuration | Finite cases | Scalar cases |
| --- | ---: | ---: |
| Debug | 77,276 | 76,656 |
| Release | 77,277 | 76,657 |

Every reachable byte is visited. Separate byte-derived control-flow proofs account for impossible semantic paths; they are not padding. Evidence is `.local/graphics/character-search-readable-v1/actual-{Debug,Release}.json`. Prior string providers remain unchanged.

## Noise overlay

C++ replaces `100135E0..10013751` with a genuine thiscall member and a coordinate helper. The MSVC root keeps the extended angle through separate FCOS and FSIN instructions. The Clang helper keeps extended arithmetic and raw GL argument words.

Both configurations pass 122 finite comparisons. They cover every reachable root/helper instruction, real native RNG bytes, seed updates, GL calls, import changes, live public homes, wrapping coordinates, and masked floating-point state.

The packet stays 24 bytes at the native position. RNG arguments remain distinct, but their private stack addresses differ. These checks do not qualify arbitrary private-frame observation, C1, unmasked traps, or a complete renderer.

Evidence is `.local/graphics/noise-overlay-cpp-v2/accepted-current.json`.

## Evidence and limits

The auxiliary proof is in `.local/graphics/auxiliary-vector-readable-v1`. Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/graphics.md`.
Deletion evidence is in `.local/graphics/transform-delete-tail-readable-v1`. Its unowned transform table fragments remain separate from the checked records.

## Main model frames

The routine at `00560550` returns a float in x87 ST0, as its caller at `00551890` expects. Index 0 reads view `00c084c0`. Index 1 reads view `00c08310`.
Indices 2 and 3 combine two view fields with the scalar at `00c0869c`. Index 2 adds the scalar, and index 3 subtracts it. Other indices load `track_zero_006ea454`.
The C++ source keeps the native x87 operations. Static evidence is in `.local/graphics/model-frame-suspension-00560550.txt`.
The Release Main archive builds. Its C++ object defines the symbol, and the assembly object references it.

`00551890` calculates each wheel height. It calls `00560550`, adds the saved value in the wheel argument slot, and returns the result in ST0, the x87 result register.
It compares the result with zero and `track_response_positive_scale_006f52cc`. The caller at `00551990` stores the result in the model height field.
Static evidence is in `.local/graphics/model-frame-height-00551890.txt`.

## OpenGL renderer

The renderer has 135 concrete slots at `100659F8` and 132 base slots at `10065C18`. Win32 object checks match every slot and the constructor stores. The export list records 41 names and two shared entries. The CRT thread data keeps all ten exception records at `100750B0`.

An isolated program checks straight and curved path projection, span clipping, signed-zero rotation, and x87 stack balance. Evidence is `.local/ogl-renderer-boundaries-verified.json`.

Both Win32 recovery archives build. Their object checks match 79 camera and scene table entries and all 190 startup slots at `1006A000`. Evidence is `.local/ogl-startup-child-interfaces-verified.json`.

The track compiler at `1003C960` and both builders compile into the recovery archives. Their two curve tables match 26 native entries. A separate Win32 program checks both section normals, grouped and degenerate gaps, and polynomial sampling. It does not run the full track compiler. Evidence is `.local/ogl-track-curves-verified.json`.

The scene controller at `1017A788` has 22 native table entries, plus two for its child object. Win32 object checks match all 24 entries. A separate program checks gamma color averaging at `10001830`, including RGB565 and transparent pixels. It does not run scene drawing or DLL startup. Evidence is `.local/ogl-scene-and-color-verified.json`.

The two texture caches and ten scratch banks now have single owners. Win32 checks cover all 1,280 scratch rows, the cache sentinels, and exit registration. Separate checks cover the shared configuration block and texture budget bounds, including signed zero and NaN. Evidence is `.local/ogl-cache-scratch-verified.json`.

The recovery source for both game EXEs and all three renderers shares one random sampler. Each keeps separate seed storage. Isolated Win32 checks cover stream selection, uniform values, and a normal sample that rejects three pairs. Evidence is `.local/game-renderer-random-verified.json`.

OpenGL startup builds 33 identity matrices, resets 512 sentinel entries, and registers a cleanup callback. The material cache starts with 15 known defaults. Isolated checks cover startup, cleanup, and cache reset. Evidence is `.local/ogl-scene-matrices-verified.json` and `.local/ogl-renderer-link-boundaries-verified.json`.

OpenGL uses its own vector normalizer at `10057E50` and imports the RTS heap by name. The DLL link no longer pulls Main's archive objects. The vector check covers signed zero, the fallback threshold, and NaN.

Both endpoint routines at `10043740` and `10044430` use C++ with small x87 helpers. Checks cover exact thresholds, shared input and output, signaling NaN, and denormal values. They do not cover the full curve sampler. Evidence is `.local/ogl-atlas-endpoints-verified.json`.

The material cache at `100DC384` frees children before their parent. A five-node check verifies order, count, and one-time shutdown. Object checks match all ten effect names, including their padding. Evidence is `.local/ogl-material-teardown-verified.json`.

The texture descriptor at `10036C50` handles both new and cached textures. A separate check covers binding flags and when a cached texture needs an update. Evidence is `.local/ogl-texture-descriptor-verified.json`.

The draw-state cells at `10179DE4..10179E40` have verified loader-zero storage. Object checks cover 23 words and one byte. Evidence is `.local/ogl-expanded-draw-state-verified.json`.

Material draw and depth atlas share scratch at `10179E48` and lighting at `10072430`. Debug and Release checks match the native offsets and initial values. Fog updates at `1004C610` copy the three color words without changing alpha. Evidence is `.local/ogl-draw-atlas-data-verified.json`.

Each cache keeps its guard in the same storage as its allocator. Debug and Release checks cover startup, one-time registration, and child-first resource cleanup at `10006420`.

The Empty and TSO factories at `1002DBA0` and `100227D0` use C++. Checks cover all 19 Empty method slots, retained deletion, and TSO dispatch through renderer slot `0x120`.

The texture dimension lookup at `10010410` uses a C++ table generated at build time. Object checks match all 4,097 native entries.

The drawable and pbuffer tables have 11 verified slots. The drawable constructor at `10006690` keeps its original four-byte pixel-format read in C++.

Ten named-resource tables match all 52 native method slots. The C++ retain method at `10005F30` emits the original four bytes in both Win32 build modes.

The perspective camera factory at `10004200` uses C++. Debug and Release checks cover its packed output, both allocation failures, and all 162 slots in nine camera tables.

Five material tables and the white texture reference table match 34 native slots. Isolated checks cover texture ownership, filter rejection, and pass callbacks. The math error lookup at `1005DA26` matches all 27 names.

The transform setters at `1001FEA0` and `1001FF30` use C++. Debug and Release checks cover all 36 slots in five tables, axis and angle output, and the matrix built from the raw quaternion.

The AppNode factory at `10022810` matches 19 method slots. Isolated checks cover payload allocation failure, callback order, and child release.

The base resource table at `100672B0` matches all 57 slots. The primary and alternate Scene tables match 59 and 3 slots at `100671C0` and `100671B0`.

The box tests at `1004B670` and `1004B7C0` use C++ for the plane checks. Debug and Release checks cover both corners, all eight sign choices, and the saved inside flag. Small x86 bridges preserve the full return register.

Scene sorting at `10051660` and `10051870` uses separate pools. Debug and Release checks cover culling, depth order, duplicate keys, full pools, and record reuse. Evidence is `.local/ogl-scene-depth-trees-verified.json`.

The alpha atlas at `1006A4D0` matches the local Render Server bitmap font byte for byte. The build keeps generated assets under `.local`. Debug and Release also match the noise texture loop across five x87 control settings.

The triangle strip, fan, list, and progressive modification factories at `1002DB00` through `1002DB60` match 79 method slots. Debug and Release checks cover allocation, draw callbacks, and release order. Evidence is `.local/ogl-geometry-factories-verified.json`.

The progressive mesh factory at `1002DA40` and its clone at `10016AE0` match 41 table entries. Debug and Release checks cover failed loads, mesh detail changes, material callbacks, and reference ownership. The environment pass sets and clears the shared material hook. Evidence is `.local/ogl-progressive-mesh-verified.json`.

The shape, plain vertex, and geometry factories at `1002DA20`, `1002DA60`, and `1002DB80` match 87 table entries. Debug and Release checks cover failed loads, reference ownership, and vertex bounds with signed zero and NaN. The plain vertex stage method at `1002DEA0` reads the shared material pass. Evidence is `.local/ogl-shape-and-vertices-verified.json`.

The sphere and depth coordinate paths at `10026D30` and `10026F20` use C++. Debug and Release checks cover six x87 settings and the resulting UV and color bytes. Evidence is `.local/ogl-generated-coordinates-verified.json`.

The group factory at `100226F0` matches 20 table entries. Checks cover bounds, child references, draw lists, and material grouping. Evidence is `.local/ogl-group-and-tso-verified.json`.

The TSO reference factory at `100227F0` uses the planar and banking path solvers. Both builds check path wrapping, scene clock updates, cached text loading through RTS, and cleanup. Evidence is `.local/ogl-tso-reference-factory-native.json`.

The LOD switch at `10022710` matches 19 table entries. Checks cover stable sorting, nested blends, detail bias, and child references. The instance shadow pass owns the active scene pointer used by the combined draw. Evidence is `.local/ogl-lod-descriptor-native.json`.

The spanning vertex factory at `1002DA80` matches 72 table entries. Checks cover both paths, the weight cutoffs, and reader transforms. Neither path builds bounds. Evidence is `.local/ogl-spanning-vertex-native.json`.

The LOD and state morph factories at `1002DAA0` and `1002DAE0` match 71 table entries. Checks cover frame loading, failed allocations, stage selection, and x87 interpolation. Evidence is `.local/ogl-morph-vertex-native.json`.

RegionMorph at `1002DAC0` matches 24 table entries. A Win32 OpenGL context checks the base and working vertex arrays, packed and direct weights, and color binding. The code shares its named state lookup with other scene code. Evidence is `.local/ogl-region-morph-vertex-native.json`.

SelfLighting at `100227B0` matches both method tables. Its draw methods save and restore one light bank, and the bounds check updates the child, not the parent. Evidence is `.local/ogl-self-lighting-descriptor-native.json`.

StateSwitch at `10022730` matches 19 table entries. Checks cover nested draws, property changes, and periodic state values in all 12 x87 modes. The factory rejects a terminal edge that would move a child past the end of its array. Evidence is `.local/ogl-state-switch-native.json`.

Transform and AnimatedTransform at `10022750` and `10022770` use the shared C++ vector normalizer. Checks cover all 65 table cells, archive bounds, key rounding, quaternion blending, and child references. Evidence is `.local/ogl-transform-descriptors-native.json`.

Billboard at `10022790` matches 19 table entries. A Win32 OpenGL context checks camera-facing draws, matrix state, and the capture path. Evidence is `.local/ogl-billboard-native.json`.

Portal at `1001A080` keeps the vertex indices and both views. Its outer pass projects the clip rectangle and restores the GL state. The inner frame at `1004D440` uses C++. Local OpenGL checks cover the primary and Portal branches, environment hook, and two strip passes. Evidence is `.local/ogl-portal-descriptor-native.json` and `.local/ogl-scene-frame-native.json`.

Track, Segment, and TrackDetail use C++ factories at `10042730`, `10042750`, and `10042770`. Both builds check references, failed loads, Track associations, Segment offsets, and draped detail strips. Checks also cover both seam directions and both strip indexes. Evidence is in the track, segment, and detail records under `.local`.

The instance light code at `10051CF0`, `10051FD0`, `10052060`, and `10052190` uses C++. Both builds check point and directional lights, x87 math, and real OpenGL save and restore behavior. Evidence is `.local/ogl-scene-instance-lighting-native.json`.

Checks cover material queues, sorted instance shadows, track marks, and screen overlays in a real OpenGL context. They use generated data, not a loaded race.

`rend_ogl` builds both Win32 DLLs in the original layout. They keep 41 exports, both aliases, and the version resource. Both load with rebuilt RTS, open a drawable, create an empty Scene, and check record insertion, pool exhaustion, and teardown. Eleven stock file imports are still absent. Evidence is `.local/ogl-current-link-obligations.json`.

## DirectX renderer

The binding functions at `10009560` and `100095D0` preserve pool and renderer ownership. An isolated check covers failure paths and child deletion on the last release. Evidence is `.local/dxg-renderer-module-verified.json`.

The clock pool at `10026D40` and `10026EE0` has all eight method tables. Debug and Release checks cover partial allocation, exact rate scaling, and retained references. Evidence is `.local/dxg-pool-lifecycle-native.txt`.

The CRT failure handler at `10086CCA` matches the native console and dialog paths. Isolated checks also cover exit order at `1008662E`, exception filters, and thread data.

The CRT stream code at `1008673B`, `10089311`, and `10089FD8` uses the DirectX stream table and float hooks. Both builds check native scan and format rules, DBCS text, bounded output, and a real file round trip.

The descriptor code reads inherited handles at `1008B31E`. Both builds check real files and pipes, CRLF translation, Ctrl-Z handling, seek, and thread error fields on failed reads and writes. Evidence is `.local/dxg-crt-descriptors-verified.json`.

The CRT uses its own Windows heap and both small-block heaps. Debug and Release checks cover allocation, resize, size reporting, block merging, and release of empty regions. Evidence is `.local/dxg-crt-heap-verified.json`.

Heap selection at `1008CD5B` checks the Windows version, then legacy overrides, then the process image's linker version. Debug and Release checks cover that order and numeric overflow.

The DLL entry at `10086C2D` and the argument and environment code use C++. Debug and Release checks cover startup order, rollback, display restore, and parsing. Evidence is `.local/dxg-crt-startup-verified.json`.

The code page selector at `1009244B` uses the five native byte tables and Windows case mapping. Debug and Release checks cover all five pages, ANSI fallback, and DBCS argument parsing.

The float startup at `10085BCC` installs six callbacks and sets x87 precision. Checks cover control state, decimal conversion, and the FDIV probe. Evidence is `.local/dxg-crt-float-startup-native.json`.

The archive code at `10001100` and `10001170` keeps the native RTS calls and frees both trees in order. The loading record shares the RTS list head. Evidence is `.local/dxg-archive-lifecycle-native.json`.

The table at `100A3000` matches all 202 native slots. Checks cover 141 ratio callbacks, 18 static data callbacks, and 27 descriptor registrations. Both EmptyNode factory paths are built from source. Evidence is `.local/dxg-cpp-initializers-native.json`.

The resource reader startup at `10006F40` registers cleanup at `10006F90`. Both builds check node free order, live tree state during free, and that cleanup leaves cached resources alone. Evidence is `.local/dxg-resource-reader-lifetime-native.json`.
The reader at `10007060` and its alternate share the same cache. Checks cover nested builds of one descriptor, failed cache allocation, and removal through the rebuilt RTS DLL.

Five other startup callbacks build and clear resource trees. The two keyed trees free the copied names and leave the stored values alone. Both builds check callback order and shared guard bits. Evidence is `.local/dxg-cpp-startup-trees-native.json`.

Startup slots 50, 76, and 77 set the texture defaults, device defaults, and frame timer. Slots 154–157 install four pixel tables. Both builds check all 20 pixel methods, every packed 16-bit value, and the format lookup at `1003A0B0`. Evidence is `.local/dxg-cpp-initializers-native.json`.

AppNode at `100276C0` keeps its own payload and shares the recovered reader cache. Its alternate at `10027790` returns null. Checks cover all 20 table entries, child references, and callback order. Evidence is `.local/dxg-application-node-native.json`.

Slots 143 and 198 install the frame and Scene tables. Both builds check all 48 table entries, frame replay order, packed sample points, and Scene cleanup with rebuilt RTS. Evidence is `.local/dxg-frame-startup-table-native.json` and `.local/dxg-scene-startup-table-native.json`.
The effect loader at `100392C0` reads generated text through rebuilt RTS and groups names without regard to case. The mip reader at `10018840` checks generated PIFF, level order, cache hits, and cleanup on failure.
Scene checks cover sample placement at `10038D00`, the back-buffer mask at `1003A100`, intensity at `1003A390`, and the flare and glow packets at `10039AD0` and `1003AF60`. They check exact pixels, vertices, indices, and call order without running a D3D8 driver.
Texture selection at `1003D170` and upload at `1003C6B0` check capability flags, raw mip copies, scaled RGB565 rows, and DXT1 and DXT3 blocks. Evidence is `.local/dxg-texture-upload-native.json`.
The light factories at `10017040` and `10017210` check direction, point bounds, and reference counts. The world methods now publish the active light list. Both builds check that child release comes before light release.
The TSO factory at `10021D40` returns the root of the archive view from the world compiler at `100216D0`. Both builds check TSO and Portal together, including registration in an enclosing tree and cleanup of the world.

The base and auxiliary renderer tables keep 132 and 13 native slots. Context checks cover device retry, depth and texture format selection, adapter mode order, real Windows messages, and texture removal through rebuilt RTS. The debug font stays in the private build folder. Evidence is `.local/dxg-renderer-context-native.json`.
The concrete table at `10097018` keeps all 136 slots. Evidence is `.local/dxg-renderer-main-table-native.txt`.
The screenshot method at `1000C55A` writes TGA files through rebuilt RTS. Both builds check the three pixel formats, signed row pitch, and scene restart with a test device.
The noise overlay at `1000B6F6` submits a four-vertex fan. Both builds check solid and textured draws, the random stream, and both buffer lock failures with a test device.
Frame presentation at `10009D50` updates the 120-frame timer before testing for a context. Both builds check the device and swap chain paths, text overlay, clear, scene resume, and buffer rotation with a test device. Evidence is `.local/dxg-context-present-reset-native.json`.
Context reset at `10009D30` checks cache rejection, depth setup, observer changes, and the active device. Both builds check window messages and the reset helpers. Evidence is `.local/dxg-context-reset-native.txt`.

Display setup at `1001D990` and `1001DA00` reads the RTS profile, checks cached formats, and restores the prior mode on failure. Both builds check the INI and viewport changes. Uncached modes call the benchmark at `1001ED40`.

The reset helper at `10029330` sets up effects and shaders. Both builds check argument order, failure paths, and cleanup with a test device. The build reads seven program inputs from the local stock DLL and verifies their bytes. No DirectX driver runs in these checks. Evidence is `.local/dxg-device-resources-native.txt`.

Generated textures at `10018180` use C++. Both builds check pixels, row padding, names, and allocation failures. The resampler at `10001BF0` keeps the native precision steps and alpha cutoff. Both builds check the filter weights and the exact pixels in three smaller levels.
Scene traversal at `10055D50` has a C++ entry. Both builds check nested passes, target switching, timed effects, projection restore, split bounds and strips, related-instance drawing, and scene vector updates. Evidence is `.local/dxg-scene-traversal-native.txt`.

View refresh at `1005D360` follows changes to the live attachment list. Both builds check callback order, the raw position and basis values, and the matrix field left untouched.

Track visibility at `10027340` and `10049C00` uses C++. Both builds check null tracks, straight and curved bands, the packed cache word, and clip order. They also check that unused output bytes stay untouched.

The late scene pass at `10054E50`, `10054ED0`, and `10054FC0` uses C++. Both builds check packed ambient color, reverse tree drawing, and the effect clock. The detail pass restores the six original view words and the saved transform.

The top view at `100581E0` sets the renderer state, texture filters, and fog. Both builds check seven cases through the frame table and renderer predicate, including a renderer change during filtering. The Scene table calls the fog setter at `100549F0`.

The directional light at `1005A2D0` updates the 26-word light packet and enables light zero. Both builds check the packet, NaN handling, and optional color outputs that can share storage.

The primary queue at `10055130` walks attachments in both directions. Both builds check child resets, temporary lighting, empty queues, and the order of light restore and fog updates.

The two split walkers at `1005FDB0` and `1005FE70` use the same C++ path with separate draw methods. Both builds check contained and rejected branches, null leaves, and scope restore when a draw changes the active scope.

The depth collectors at `10059EC0` and `1005A0D0` build separate draw queues. Both builds check exact depth bits, equal and NaN sort keys, and what happens when either 1,024-node pool fills.

Item lighting at `1005A4F0` fills the item packet from point or directional lights. Both builds check the guards, packet bytes, split-tree fallbacks, and mixed-precision point weight. Evidence is `.local/dxg-scene-item-preparation-native.txt`.

The final scene pass at `100117A0` and `100119A0` builds and draws world and screen batches. Both builds check failed locks, retained texture coordinates, depth and tie order, clipping, texture changes, and a visible split leaf. Evidence is `.local/dxg-final-scene-native.txt`.

The overlay at `100556E0` follows live draw links. The view cache sweep at `1004C620` keeps rows used this frame and frees the rest. Both builds check changes during overlay draws, cache hits, resize, and expiry through rebuilt RTS.

The primary overlay at `10055A90` keeps the original draw packet and restores the projection on the active renderer. Strip preparation at `100592B0` walks the reverse list and submits visible strips at `10051940`. Both builds check projection bytes, state order, copied vertices, index offsets, and buffer failures.

Track marks at `100342C0` reject distant or hidden marks before copying vertices. Both builds check the fade cutoff, exact packet bytes, and lock, unlock, and draw failures.

The late scene pass at `100599E0` draws from the source queue. Both builds check the saved next item, changes made by callbacks, exact stencil color, and frame state restore.

The track path sampler at `1000AC50` shares its packed path math with OpenGL at `10013B40`. Both builds preserve the tested straight and curved path bytes and the extended-precision return.

The compiled track slots at `1000AC30` and `1000B454` use the scene's track list. Both builds check reader rejection, the tree built from list order, and the exact result after a missing or removed track.

Track at `1003FAD0` reads segments and resources, calls the mesh compiler at `10044970`, and builds details through `1003FDB0`. The stitcher at `10040A20` joins adjacent segments in a loop that wraps from the last to the first.
The strip builders at `1003FE70` and `10040230` publish two strip chains. Each chain owns its appearance references. Each index borrows strips from its chain.

Segment at `10045660` normalizes texture offsets in the source. It uses the low signed word of the truncated first offset and leaves offsets within the threshold alone. Its archive and secondary interfaces share one reference count. The destructor releases owned rows and removes view records from the shared cache.

TrackDetail at `100496F0` builds four track corners and a textured strip. Both builds check bounds, vertex order, normals, texture coordinates, and references. Appearance has separate primary and alternate factories at `1002B9E0` and `1002C030`.

Group factories `100224B0` and `10022600` use the DirectX reader cache. Both builds check nested groups, child bounds, and release order. Finalization at `10019250` checks child replacement and material grouping. Bounds projection at `100298A0` uses the live light and world transform.

LOD switch factories at `10022F00` and `100230D0` keep equal distance keys in source order. Both builds check the 18-slot table, the child cache, blend and bias rules, and material wrapping. The combined slot uses the active scene distance. The full scene pass is not part of the check.

The perspective factory at `10004240` and the orthographic factory at `100052C0` supply both view tables. Both builds check device transforms, viewport retry, and release through rebuilt RTS. The perspective check also covers clipping and the six scene-plane calls.

Texture lookup at `1003DB40`, the budget pass at `1003D4C0`, and mip shrink at `1003D680` use C++. Both builds check folded names, priority order, reference release, and byte counts with test surfaces. Surface copy at `10065478` handles device copies, staging, and lock rectangles.

The software copy at `1006EC3D` copies matching packed rows and DXT blocks. It also handles equal-size conversion, unscaled copy, and nearest-neighbor sampling. Both builds check all 37 codecs at `10073DC5`, including both YUV byte orders and all five DXT formats. The DXT checks cover row caches, block decoding, and exact encoded bytes. Evidence is `.local/dxg-highcolor-yuv-native.txt`, `.local/dxg-dxt-surface-native.txt`, and `.local/dxg-dxt-kernels-native.txt`.

Both builds check the 2D and 3D box, linear, and area filters. The checks cover weights, row reuse, allocation failures, float rounding, odd-size trims, and packed RGB565. The 2D linear filter writes only slice zero, even for a volume. Evidence is `.local/dxg-box-filters-native.txt`, `.local/dxg-linear-filters-native.txt`, and `.local/dxg-area-filters-native.txt`.

The texture factory at `1003DC50` retains an existing record or calls the active renderer to create one. Both builds check the request flags, reused record, upload rejection, and alternate callback at `1003DD10`.

Texture slots 61 and 63 add, retain, reload, and evict compiled textures. Both builds check case-folded lookup, the two name trees, callback order, device byte counts, and a failed reload.

Resource slots 67–69 create and find compact, split, and atlas textures. Both builds check texture reuse, row padding, and the split border. A 7×5 image checks atlas page order, UVs, and cleanup when a region exceeds the image. Draw checks cover clipping, filter changes, and a failed buffer lock. Evidence is `.local/dxg-current-link-obligations.json`.

Texture warmup at `1000BC2B` walks the live texture trees and draws five quads. Both builds check the packet bytes and a renderer change during failed format setup.

PlainVertexList factories `1002ED90` and `1002F130` use the managed vertex cache. Both builds check reference release, static and dynamic draws, and color changes. The projection checks cover exact UV and color bytes, overlapping buffers, and the live camera and mode gate. Evidence is `.local/dxg-plain-vertex-native.txt`.

SpanningVertexList at `1002F560` and `1002F7B0` packs one selected span per vertex and uploads the result. The original normal path rejects vertices that need blended spans. RegionMorphVertexList at `10031390` and `10031840` combines region changes for the color draw. The other two draw methods read each change from the base vertex.

The Portal factory at `1001D1F0` uses rebuilt RTS allocation and the shared child cache. Both builds check indices, bounds, observer cleanup, and named-state insertion at `100264A0`. The world methods publish and clear the active tree.

The Portal draw at `1001CAA0` checks visibility, projects the bounds, draws two masks, and restores the view. Both builds pass nine cases with a test device. Evidence is `.local/dxg-portal-draw-native.txt`.

The primary world method at `10021360` builds a Scene at `10027A70` and attaches the world at `10027550`. Both builds check construction, attachment, cloning, and reference release. The checks do not run the stock attachment-rejection path, which can release the world twice. Evidence is `.local/dxg-compiled-scene-native.txt`.

Scene resource slot 71 builds the scene, its default view, and its reference tables. Both builds check empty scenes, unknown descriptors, track materials, and key insertion when the node pool runs out. The finalizer checks stable track distances and builds the attachment tree.

The portal hierarchy at `1005B3C0` groups portals in list order and alternates the split axis. Both builds check rotated bounds, tied splits, and cleanup when allocations fail. Evidence is `.local/dxg-current-link-obligations.json`.

Skidmark slots update strips and replace the last two samples. Both builds check join rules, strip length, wraparound, and fading. Drawing uses the separate existing traversal path.

CompiledTSO instances at `10021840` retain the source resource and their scene attachment. Both builds check insertion, removal, child calls, and release through rebuilt RTS.

The forced display test at `1001ED40` measures the texture budget and draw rate. Both builds use a recording device to check timed draws, texture cleanup, the profile write through RTS, and priority restore. These checks do not measure a real GPU.

DirectX and RenderServer share the x87 quaternion and angle conversions at `100608E0` and `10060F60`. Both builds check overlap, normal rotations, both singular branches, and NaN.

The seven SceneAttachment draw methods apply their native flags and restore the world transform after each child call. Both builds check the scope tiles, plane order, and the raw child return byte. Evidence is `.local/dxg-attachment-draw-native.txt`.

DirectX SelfLighting at `10026120` shares the scene reader and saves one light bank around each draw. Both builds check all 26 light words, child bounds, reference counts, and draw flags. Evidence is `.local/dxg-current-link-obligations.json`.

StateSwitch at `100239C0` and `10023BD0` shares named state with the clock objects. Both builds check the two input formats, bounds, child cleanup, and selection with a zero period. The nonzero path calls the private remainder at `1008691A`.

The queue flush at `1004D1F0` drains texture buckets and restores the light state. The bump methods at `10051E40` and `10052760` reuse cached rows. The weighted method inserts extra samples through `1004EB30`.
The queue item methods at `10051460`, `100515D0`, and `100518F0` reuse sampled geometry and group strips by texture. Two of the methods also submit quads.
The primary draw at `10055430` restores the view after each pass. The extra draw at `100593F0` filters the queue by plane and restores the world matrix. Shadow targets at `10055B50` and `100557C0` share the tile renderer at `1000CFA4`.

The queue uses matrix multiply at `10062724` and roll at `10063220`. Both builds check the x87 and SSE paths, including overlapping matrices and signed zero. The 3DNow path has static evidence only.

Billboard at `100256E0` uses the live scene scope to face the camera. Both builds check two camera bases, draw gates, exact matrix calls, and child release.

TriList, TriStrip, and TriFan each have indexed and shadow factories. Both builds check winding, device reset, shadow edges, and observer cleanup with a recording device.

Geometry at `1002B750` and `1002B810` takes bounds from the vertex list. Both builds check both readers, clone and release order, and which cache entries remain after failure.

Transform at `100244A0` and `100246A0` uses the original named state and reader cache. Both builds check duplicate names, bounds, the matrix stack, and release.

AnimatedTransform at `10024E10` and `100250A0` reads integer key times and uses named state as the clock. It samples before each draw and rebuilds the world matrix from the new translation and orientation. The method tables start at `10097C50`.

The track mesh at `10044970` builds the section and overlay sample lists. The clipped overlays at `10044210` and `100442A0` keep separate sample layouts and trim the two ends of a strip.

An isolated Release check covers animation, vertex factories, track samples, queue links, and shadow record order. It checks the two clipped overlay layouts, shader buffer lifetime, debug shader comments, diagnostics, and C locale requests. It does not run the game, render on a GPU, or build a full track. Evidence is `.local/dxg-build/descriptor-native-ranges.txt` and `.local/dxg-build/locale-ranges-native.txt`.

Shape at `1002B4B0` and `1002B610` keeps separate normal and car tables. Both builds check the reader routes, lane checks, bounds, and material references.

The projected, lightmap, and car shader routines upload constants at `100296F0`, `10028FC0`, and `100065E0`. Both builds check the packets, late state reads, and two filter modes with recording interfaces. The checks do not run shaders on a GPU.

The shader assembler at `1006523C` packs tokens and diagnostics. The effect wrapper at `1006B151` reads the binary header or passes text to the parser. The parser drivers at `10067E10` and `1006AB79` use the native grammar tables. A Release check matches reduction order, syntax errors, and stack overflow for both. Evidence is `.local/dxg-build/parser-ranges-native.txt`.

The Release check for locale lookup `1008FE75` covers the last language and country aliases, ANSI page selection, rejection of an unsupported page, and resetting to `C`. Evidence is `.local/dxg-build/locale-qualifier-ranges-native.txt`.

The shader lexer at `10066FC1` reads line markers, comments, numbers, and mnemonics. A Release check covers vertex and pixel tokens, modifiers, line numbers, and EOF. It also checks the effect diagnostic list at `10068A94`.

The shader actions at `100674D9` turn parsed registers, constants, and instructions into bytecode. A Release check assembles VS 1.1 and PS 1.1 programs, compares the output words, and checks an invalid-register error. It skips device validation. Evidence is `.local/dxg-build/shader-actions-ranges.txt`.

The effect lexer at `1006952A` reads keywords, numbers, quoted strings, and embedded shader text. A Release check covers source spans, string escapes, and unterminated input. Evidence is `.local/dxg-build/parser-ranges-native.txt`.

The effect object at `100772F4` has 38 methods. The FX81 reader builds parameters, techniques, passes, and bindings. Release checks with test interfaces cover the getters and setters, value conversion, shared state, binding order, capability limits, and shader constant uploads. Evidence is `.local/dxg-build/effect-object-ranges.txt`.

Release checks compile a generated effect through the FX81 parser and read its values from the effect object. They also check declaration bytecode, FVF expansion, mapped errors, and all nine value types. The declaration compiler writes hex values in bounds and omits the stock unwritten word after an FVF end token. Evidence is `.local/dxg-build/effect-action-helpers-ranges.txt` and `.local/dxg-build/effect-value-factory-ranges.txt`.

Both DLLs match 41 export names and ordinals, both aliases, and the version resource. Both load with rebuilt RTS, call `ParseString`, and unload. Drawing on a DirectX device remains untested. Evidence is `.local/dxg-build/verified-renderer-module.json`.

Original graphics assets stay in `NR_stock`. Binary extracts and decompiler output stay private. Recovery does not run original game code.
