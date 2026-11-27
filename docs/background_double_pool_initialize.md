# Protected double-pool initializer

The Main routine at `0040C1F0` clears the pool header, then checks the signed remaining size. For a positive size, it reads the home slot, initializes 12-byte bucket records, and links 8-byte cells into bucket heads in round-robin order.

The recovered `__fastcall` entry delegates to shared C++ logic. The helper keeps the home-slot read after the header clear and size check.

The Release object build passed. The rebuilt code is not byte-identical to the stock routine. Full executable linking and runtime behavior remain unverified.

Evidence: `.local/core/background-double-pool-initialize-0040c1f0-evidence.txt`.
