# CRT heap-size helper

`crt_heap_size_006cc3be` at `0x006CC3BE` reports the size of an allocation.

- In heap mode 3, it finds the modern small-heap owner. For a match, it returns the 32-bit value four bytes before the allocation, minus 9.
- In heap mode 2, it finds the legacy small block. For a match, it returns the metadata byte times 16.
- If the small-heap lookup misses, or another heap mode is active, it calls `HeapSize`.

Both small-heap paths hold lock 9 during lookup and release it in `__finally`, including on exceptions. The original function has two noncontiguous instruction ranges. Static evidence and object details are in `.local/core/crt-heap-size-006cc3be-evidence.txt`.

The i686 object compiled and its disassembly confirmed both lookup paths, the `HeapSize` fallback, and lock cleanup. The existing heap-resize check source compiled after removing assertions tied to the old fixed scope-table offsets. No runtime check was run; the stock executable was not run.