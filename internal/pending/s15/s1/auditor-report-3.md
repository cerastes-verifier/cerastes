VERDICT: no unsound finding in the diff l3 -> l4 (`src/`). Two correct programs that the base verifies are refused (fail closed): one by this diff (F1), one by Part L itself since l1 (F2). Neither has a small repair I can see; both have the same natural way out, `cerastes_owns(*c)`. Pin both as limits.

Audit L, second re-read (Opus), S15 session 1, 2026-12-25, 13:10 to 13:22 New York. a5842056de against c356258773. [R] = run or read by me; [I] = inferred. Probes `audit-l3/p/`, verdicts `out/*.res`, altered Viper `mut/` (with Silicon's output), self-initializers `self/`. c23 unless said.

## Findings
F1. [R] should fix (fails closed, NEW in l4). `p/r5.c`: `int *c = &x;`, a loop under `reads(*c)` with the body `if (c != kp) { *c = i; } c = &y;`, beside `const int k` with its address in `kp`. Base rc 0, l3 rc 0, l4 rc 1 at the store (c23; c++20 l4 rc 1 too).
  Cause: `c` is on an automatic place at the entry, so the amount is `write / 2` although the body writes through `c` (lower.cpp:29378 and 29750). In a later iteration `c` is, for the invariant, on no place, and the atom holds only that half.
  Way out: `cerastes_owns(*c)`: l4 verifies (`p/r5owns.c`).
F2. [R] should fix (fails closed, NOT from this diff). `p/r2.c`, the same without the `if`: base rc 0, l1, l3 and l4 rc 1 at the store. With the clamp taken out of l4's Viper (`mut/r2_held.vpr`) the same row still fails: the invariant lets `c` be at `k`, which is held at `write / 2`. So no choice of amount repairs it; it follows from the freeze.
  Ways out, verified in l4: `cerastes_owns(*c)` (`r2owns.c`), or `(c == &x || c == &y)` beside the atom (`r2way.c`). If `k` is no cell (`r3.c`), or `c` is not assigned in the loop (`r4.c`), the program verifies as before.
  Neither F1 nor F2 is named in record 0078 item 2, and neither shape is in the existing tests by proof-l4.md (it reports no newly refused program; I read it, I did not rerun it).
F3. [R] note. The text at both stores says that the object "may have ended, or `c` may be one past the end of its object"; the real reason, that `c` may be at a `const` object or that `reads` gives only a share, is not said.

## The questions
1. Lost share, cell not held, wrong value: none found. [R read] The diff only chooses the ghost amount `aw`; every row that uses it is an `assert` or an `invariant`, and the two back-edge rows are unconditional again. [R] No `inhale` or `assume` statement in the l4 Viper of five probe files.
   [R] Wrong programs, each fails at the wrong claim: the value after the loop when `c` moved to `k`; a store or an `owns` call through an alias inside the loop; the same store in an inner loop; two atoms on one cell; a write by name; `check(0 == 1)` in and behind the loop (`bad.c` in c23 and c++20, `s1.c` to `s4.c`). `bad.c` gives the base's lines in c23.
   [R] Correct: a value kept across a loop whose body lends `*c`, then a store (`s3.c` m4, `ord3.c` keeps).
2. Unset snapshot: never assumed. [R read] The snapshot exists only for a pointer the loop does not move (lower.cpp:29263). [R] With the snapshot's assignment removed from `cof_kept_survives`, Silicon reports the value row "might not hold on entry" (`mut/survives_unset.vpr`; the unaltered file verifies). I did not find a C program in which a clamped entry with an unset snapshot reaches that row.
3. "No write of the loop can reach the value" is `a.reach` (29267): any store through a pointer, or a callee's `owns`, of the atom's field anywhere in the loop, inner loops included, or any write of a cell by name. It is by field, so aliases are covered. It does not count globals written by name, `free`, `fold` or `unfold`.
   [I] A wrong "no" cannot make a program verify: it only lowers the amount (a write then fails) or states a value row that Silicon must prove. [R] `free(c)` in the loop, and an inner `owns(*c)` under an outer `reads(*c)`, verify in both builds (`fc.c`).
4. Unchanged programs: [R] his claim reproduced: l4's self-test 5457 + 1712, 0 problems; all 10,734 files of `base/st` identical, the 180 new ones are `cof_*`.
   Ordinary loops: 15 functions in `ord1.c`, `ord2.c`, `ord3.c`, `fc.c` (bounds, moves between parameter and local, nested, `break`, `switch`, calls, a freed block). 14 have the base's verdict. `ord3.c`'s `calls` fails in both, in l4 at the call that writes through `c` (F1 and F2's class), at the base at its last `check`; without that write (`ord3b.c`) both verify.
   A maximum search with a pointer to the best ELEMENT fails at the base too, same lines (`ord2.c`): an older limit, one of its three with an internal check (rc 3).
5. `encode.cpp`: [R] `const struct S m = m;` now has the user's text (l3: the internal one). `sizeof` of itself is still accepted; `const struct N n = {&n, 1}` (legal C) is refused as in l3, as the record says; the base refused every `const` structure.

## Not reached
`snap.c` (a place that moves under an unmoved pointer): 240 s time limit in both builds, no verdict; the smaller `s1.c` stands for it. Structure atoms, the lint, `run_tests.py`, and the self-test cases in Silicon but `cof_kept_survives`.
