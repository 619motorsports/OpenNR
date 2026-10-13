# Project rules

Keep original game files in `NR_stock`.
Keep binary extracts and decompiler output in `.local`.
Keep new Ghidra projects in `analysis-local`. Ghidra rejects directory names that start with a dot.
The existing renderer project uses a junction to `.local/graphics`.
Never upload these folders or original game assets.
Keep changes small and use short comments.
Use static analysis. Do not run the original game executables.
Record binary addresses and evidence for each recovered function.
Do not describe a stub or an approximate model as a recovered function.
Use the simple-english skill for documentation.
