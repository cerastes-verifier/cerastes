# il-analyst-l2 report 1 (audit L1's S4: the narrow predicate's scope pinned)

Outcome: **S4 closed.** Six cases (and their six vacuity twins) in `src/viper/selftest_cases72.inc` pin that a local cell, a heap place and a global's place keep the plain snapshot text beside a held group. The mutant `place_beside_groups` returning `true` fails all twelve. Real tree: self-test 0 problems; new files only; `format.sh --check` clean; `frozen/l1b` written. No `src/vir/lower.cpp` change (no gap). All [R].

## Cases (`define_mb_cases`, after `mb_cell_int_ro`; helper `beside_prog(k, kind, ro)`, `beside_check(k, kind, ro)`)
`void f()` holds a literal `"x"` (or the read-only `const int K[2]`: `ro`); a loop (`i < 3`, invariant/decreases) reads one place; `check(s[0] == 'x')` / `check(K[0] == 1)` after it.
- `mb_beside_cell_lit`, `mb_beside_cell_ro`: place = an address-taken local `int x` (`k.cell`), `t = x`.
- `mb_beside_heap_lit`, `mb_beside_heap_ro`: place = `*p` of `p = malloc()` (inside `if (p != NULL)`, freed after the loop).
- `mb_beside_global_lit`, `mb_beside_global_ro`: place = global `int g` with `requires/ensures(reads(g))`, `t = *&g`.
Each is `lcv` (a vacuity twin `..._vacuity` with `check(false)` last). Each case asserts (a) `has` the whole plain liveness snapshot line to end of line (e.g. `kl_v_x__1__0 := perm(lvloc(block_of(v_x__1)).lv)\n`, `kl_h1__0 := ...v_p__1...`, `kl_GB_g__0__0 := perm(lvloc(block_of(loc(GB_g__0(), 0))).lv)\n`; index `0` for the `ro` variants, `1` for the literal ones), so `lacks` cannot pass vacuously on a renamed variable; (b) `lacks` `? (write`. Header line 4 now says "the `mb_beside_*` cases pin it".
- That the loop really carries the group and the place: `st/mb_beside_cell_lit.vpr` line 83 (`kl_v_x__1__0 := perm(lvloc(block_of(v_x__1)).lv)`, `kv_`, `kd_` plain) and the group invariant at 101 (`... acc(loc(block_of(LIT_1()), k).v_schar, write / 2)`); same pattern in the heap (kl at 101, group at 126), global (79, 97) and ro files (e.g. `mb_beside_global_ro.vpr` 76, group `GB_K__1()` at 94).

## Mutant [R]
Scratch copy `$S/il-analyst-l2/mut/lower_mut.cpp` = `src/vir/lower.cpp` with `place_beside_groups` replaced by `return true;` (and `/*pl*/` for -Werror); compiled with the project's own compile command for lower.cpp, linked with the real `selftest.o` and libs into `mut/selftest-mut`. `src/` was never touched, so nothing to restore.
- `mut/selftest-mut st`: `4701 lowering cases written, 1323 rejection cases checked, 12 problems`: all twelve `mb_beside_*` (cell, heap, global; lit, ro; each plus vacuity). Message of the first failing check, e.g. `mb_beside_heap_lit: the Viper lacks kl_h1__0 := perm(lvloc(block_of(v_p__1)).lv)`; the Viper shows `kl_h1__0 := perm(...) - ((lvloc(block_of(v_p__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)`; for the ro heap and global files also `kv_`/`kd_` with the cell-range term. No other case failed.
- Checks independently: a second scratch self-test (`lo/`, `has` removed) on the mutant: the same 12 FAIL with `the Viper has ? (write and must not`; the same binary without the mutant: 0 problems. So both `has` and `lacks` kill it.

## Real tree [R]
- `cmake --build ... -j 6` (flock): selftest, `cerastes`, `cerastes-fe` rebuilt after the last edit. `$S/il-analyst-l2/st`: `4701 lowering cases written to st, 1323 rejection cases checked, 0 problems`.
- `diff -rq $S/il-analyst-l1/st $S/il-analyst-l2/st`: 24 lines, every one `Only in .../il-analyst-l2/st: mb_beside_*.vpr[.map]` (12 cases x 2); no file differs.
- Silicon directly on the 12 `.vpr` (`$S/il-analyst-l2/stv/`, l1's `sil.sh`): the six verify (exit 0); each vacuity twin fails once at its `check(false)` (`Assertion false might not hold`, lines 124, 121, 121, 116, 171, 168), exit 1. (Not through `run_tests.py`: these are self-test cases.)
- `scripts/format.sh --check`: first run flagged `selftest_cases72.inc` (il-analyst-l1's lines, not only mine); `scripts/format.sh` reformatted only that file (whitespace; 7 hunks); then "137 files conform".
- Only `src/viper/selftest_cases72.inc` changed since frozen/l1 (`find src -newer frozen/l1/cerastes`).

## frozen/l1b
`$S/frozen/l1b/` (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`, `SHA256`, `README` last). src tree sha256 `89ef5b50ba19eb146876f73a7453d6354aac963f29da174819b1a9ec7c209973`. **`cerastes` and `cerastes-fe` are byte-identical to frozen/l1's** (`c7f97e74...`, `16971239...`, same SHA256 lines); `cerastes-vir-selftest` differs (`53f17dce...` vs `5f7dda43...`), as expected. So every probe, run and verdict taken on frozen/l1's `cerastes` stands for l1b.

## Notes
- `lower.cpp` untouched; `selftest.cpp` untouched (registration was l1's). The file needs `git add -N` already (the orchestrator knows: `A` in status).
- Nothing running; scratch `mut/` and `lo/` hold the mutant source/binaries (objects deleted).
