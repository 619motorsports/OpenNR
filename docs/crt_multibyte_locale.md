# Multibyte locale mapping

The routine at `006D61C8` maps four code pages to locale identifiers. Other values return zero.

| Code page | Locale identifier |
| --- | --- |
| 932 | `0x411` |
| 936 | `0x804` |
| 949 | `0x412` |
| 950 | `0x404` |

The replacement uses a C++ `switch`. The Release `nr2003_recovered` target built, and the rebuilt function contains all four return values and the zero default. The generated code is not byte-identical to stock. Full executable linking and runtime behavior remain unverified.

Evidence: `.local/core/crt-multibyte-locale-006d61c8-evidence.txt`.