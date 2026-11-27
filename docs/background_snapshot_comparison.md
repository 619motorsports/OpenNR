# Background snapshot pair comparison

Main `0056EA60` compares two 16-bit fields in order, then compares a Float32 field with x87. Unordered float values count as different.

The low return byte is zero only when all fields match; otherwise it is one. The Release object emits `FLDS`, `FCOMPS`, and `FNSTSW AX`, then returns with a four-byte stack pop.

Native evidence: `NR2003.exe`, SHA-256 `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`. Function `0056EA60` is 45 bytes and is called from `0056E810`.

The saved Ghidra dossier and native assembly are in `.local/core/background-pair-difference-0056ea60-evidence.json`. Evidence ID: `ev_174c053c14b2c7d7096050ded67c1b7732acb2a0b462f64d6be80890edef3e00`.
