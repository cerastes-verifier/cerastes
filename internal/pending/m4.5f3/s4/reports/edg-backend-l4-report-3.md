# edg-backend-l4 report 3: frozen/l2b

2026-12-14. Nothing committed; none of my processes running. [R] = output produced this session.
- Build: `flock build/m4.5f3/build.lock cmake --build build/cmake` once; `frozen/l2b/` cut (cerastes 8f611894..., cerastes-fe a783f9ea..., cerastes-vir-selftest 713f768a..., SHA256 beside). Only encode.cpp changed since l2 (the `ghost_routines_read_` insertion before `check_signature` in the main loop) [R].
- VIR self-test: 4435 + 1162, 0 problems; `diff -rq l2/selftest l2b/selftest`: identical [R].
- Regen into `l2b/vpr` (10493 written, 0 missing, 91 s); `vprdiff.py l2/vpr l2b/vpr`: 10493 identical, 0 differences [R].
- rejections --base l1: 0 MISMATCH (the 7 are gone); differences from l1 = 2 retired pins removed + 99 new lemma/seq test files added (169 "added" lines), 0 existing test with a changed row, `l2b/rejections.txt` differs from `l2/rejections.txt` only by removing the 7 spurious `cerastes-ghost` rows of those tests [R].
- rejtexts vs l1: 169 added (all lemma), 4 removed (retired pins), 4 changed = `seq_macro_define_ghost.c`/`_lemma.c` x 2 modes (header line number in warning #47, accepted); vs l2 only the 7 tests above changed [R].
- GCC 15 compile of encode.cpp and annotation_checks.cpp: rc 0; clang-format --dry-run -Werror on the three files: clean; `--check-headers` ok (see run output) [R].
