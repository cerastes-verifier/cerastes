# edg-backend-c, report 1 (S15 session 1): proofs for Commit 1, the owning gate, the C++ copy from `const`

**Outcome.** All three done. Proofs pass, over l1 (`9f58a80e9f`) and again over l2 (`69cbcfd38b`; `src/vir` and `selftest_cases105.inc` were edited by others after that snapshot, so those edits are not covered; `src/backend` is as in l2): [R] `$S/proof-l1.md`. No existing program's Viper changes but for frozen locals; no newly
refused existing program; the rejection corpus differs from the base only by the 7 approved flips. No commit, no counsel call. `format.sh --check`: 166 files conform.

## 1. Proofs
- self-test 0 problems, every baseline file byte-identical; `unfreeze.py`: 40 changed files, 24 programs, all explained with their maps.
- **T-L is 24 programs, not 16** [R]: the 16 predicted plus 8 in `tests/run_contracts/` (not scanned by the prediction). Each has a `const` local; all 8 `verified` with base and l1. Not a STOP by the briefing's rule.

## 2. The owning gate [R: `$S/edg-backend-c/own/`, `own*.log`]
Removed from `encode.cpp`. Base against the new build, c23 and c++20, **same verdict, tag, line and text in every variant**: freed, used (and its wrong post), returned, declared in a loop (and leaking there) verify or fail as
they should; leaked, leaked on a return, freed in one branch: `leak`; freed twice: `invalid-free`; read after free: `permission`.
- Two variants fail the same way in base and new, so I do not count them as evidence of an accepted form: handing `p` to an `owning` parameter gives `leak`; `peek(&p)` with `reads(*q)` gives `lifetime`, for a
  non-`const` `p` too. Not looked into. il-analyst-c's self-tests cover both in VIR.
- `set(&p)` with `owns(*q)` (il-analyst-c's note) has no C spelling before Part C.

## 3. The C++ copy (`const_copy_source`, `encode.cpp` beside `copy_struct`) [R]
Accepts exactly: compiler-generated `eok_lvalue_adjust`, one operand that is an lvalue, same structure type, operand's qualifiers exactly `const` and the result's none, operand a variable, member, subscript or `*p`.
- `const_obj_local_copy.c` verified, its twin `check @ L18`, `const_objects.c` verified, all c++20. `*cp`, `cp[0]`, `cp->s`, a member of a `const` structure, a `const` by-value parameter pass the encoder; a `*cp` program verifies and its wrong twin fails at `check`.
- **Existing refusal pins moved: none.** Existing Viper changed: none (section 1's l2 comparison).
- `static_cast<S>(c)` and `(S)c` are now accepted too: the IL has the same node, nothing tells them from `S m = c;`. `volatile` sources are refused by the front end itself.
- internal/encoding.md: a bullet in "`const` objects"; its owning line updated.

## Decisions needed
1. **`const S m = n;` from a non-`const` source is still refused in c++20** (`$S/edg-backend-c/probe/c/m5_add.cpp`): the same node adds `const`, and the order said "dropping only const". It is record 0078 item 2's own
   form (a `const` structure local initialized by a copy), and C accepts it. Not a lost program (the base refuses the declaration). Fix: also accept result `const`, operand unqualified, one condition in
   `const_copy_source`. I would build it.
2. **`T t = {c, 3};` is not this node's doing:** `T t = {n, 3};` from a non-`const` `n` is refused the same way, at the base too (record 0044 item 15, M8). C accepts `{c, 3}` because the front end folds `c`. Nothing built.

## For the close
`base-wt`, `l1-wt`, `l2-wt` (git worktrees), `frozen/`, refs `refs/tmp/s15-s1-l1` and `-l2`. My processes: none left. The watchdog (pid 1379958, a predecessor's) still runs.
