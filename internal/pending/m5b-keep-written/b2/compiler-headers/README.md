# Question 2040: the headers that each compiler brings itself (found by re-read T3, 2026-12-28; the C++ library row closes it)

cerastes reads Clang's copies (`clang-21 -print-resource-dir`/include); GCC has its own (`gcc-16 -print-file-name=include`).
- `auditor-report-t3.md`: the whole report; T3-1 and T3-2 are this question.
- `programs/`: each verifies on `main` (`w1.c`, `w2.cpp`, `s1.c`, `pku.c` run again by the orchestrator with Silicon and both compilers); the numbered ones pass the encoder (hook). `k1.c` is the control.
- `twenty-five.txt`: the constants of `<xmmintrin.h>` and `<pmmintrin.h>` whose type differs (`unsigned` in Clang's copy, `int` in GCC's), made with `-dM -E`.
- `tools/ifdef.py` prints the names that one copy alone defines, per header; `tools/mk.py` compared 722 macros of 21 such headers by type and value (C). Both have the auditor's paths in them.
Not compared: the C++ macros of the x86 headers as a whole, other targets.
