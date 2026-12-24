# Audit J (the join of S12 and M4.7): report

Audit worktree: `$S/audit-J1-wt` at a800bc4467 (parent: the merge b86eb42329). Binaries: `$S/frozen/new3`. [R] read or run, [I] inferred.

## Verdict: pass (no blocking finding; nothing unsound shown). Two should-fix, four notes, and a list of what the 30 minutes did not reach.

## What I ran and what came out
- **Lint, 15 mutants of `scripts/testdata/q76_place/loop_returns.vpr`** (`$J/m/`, one lint run, output `$J/m/lint.out`): the original is clean; all 15 are refused. [R]
  Refused by the rule that names the fault: snapshot missing from a landing (0076 item 16, "stands 0 times"), doubled ("2 times"), left in the loop before `goto l_ret__1` (0 times + the names rule at the loop line),
  moved to the other landing (0 times + 2 times), before the instance's rows, after `label l_end` (names rule + 0067 item 15), `? null : null`, another field, a condition over another field (0038 item 9a (4) + names rule),
  inside an `if` of the landing (9a (4)), missing from both landings, separation row missing from landing 2, held row missing from landing 1, a landing emptied.
  One mutant (`assert false` at the head of a landing, m14) is refused only by position-map rules; that text fails closed in Silicon anyway.
  Limit: the mutants keep the unshifted map, so each also carries map noise; I attributed each refusal by its rule text, not by the count.
- **Wrong programs** (`$J/p/`, one run at a time through memrun):
  - `w2.c`: a list over `*n`, the loop carries the cell, `*n = NULL; return i;` in the loop, `return 0;` after it. Exit 1: `permission` at L36 (the return in the loop: "does not hold it"), and two `permission` at L40. Refused. [R]
  - `w1.c`, two forms: `CERASTES_FOLD(nodes(*n))` in the loop, then `CERASTES_FOLD(nodes(NULL))` in the loop. Exit 2 both times (`cerastes-unsupported_statement`; the second is record 0071 item 11's loop rule). The "replaced, with a fresh instance folded in the loop" program cannot be written: fail closed. [R]
  - `w3.c`: `acc = s->cb(acc); if (n == 50) return acc;` in a loop under `ensures r == 0`. Exit 1: `postcondition` at L25. Refused. [R]

## What I read
- `src/vir/lower.cpp` `ret()` (23186-23269), the epilogue (34961-35012), `instance_returns` (11023-11179), `leak_row` / `predicate_leak_rows` (24865-25075). [R]
  The landing takes everything after the value: scope exits, the noreturn row, the result rows, `postconditions` (so M4.7's separation row and the `exm_P` assignment), and a dispatcher's `leak_row`.
  The leak rows after `label l_end` read `exm_P` (25032). Every `goto l_end` follows a `postconditions` call or an `assert false`; the emitted fixture shows the assignment at all three exits (lines 105, 122, 137) and the read at 142-143. [R]
  I did not read `postconditions` above its call of `instance_returns` (25527) for an early exit: that the assignment is reached on every path through it is [I].
- The lint's diff (`lint_viper.py` 9269-9283, 21215-21217, 25958-25959). [R] The new landing statement is exact: `PLACE_SNAP_ASSIGN_RE` is anchored and `c == l` is demanded; that the cell is the method's own place is judged by `lint_place_rows`' names rule (9466-9476), as m8 and m9 show.
  `method_exits` skips one line only (`landings.fall`) and only after a literal `assert false`; with malformed landings nothing is skipped.

## Findings
1. **should fix (invariant 2; not determined beyond a grep).** I found no test under `tests/` that pins a list over `*n` handed back at a `return` inside a loop; the only text of the combination is the lint fixture `scripts/testdata/q76_place/loop_returns.c`, whose `// expect: verified` I did not run. A must-verify and a must-fail twin in `tests/memory/` would settle it (`w2.c` fails at two lines, so it is not a twin as it stands).
2. **should fix (evidence).** `scripts/check.sh:164` raises `VIR_CASES_MIN` 4928 -> 5182. Raising it fails closed, but I did not reproduce 5182: one run of `$S/frozen/new3/cerastes-vir-selftest <scratch dir>` settles it.
3. **note (M4.7's own, fail closed, no scenario).** `place_exm_` is never cleared (`list_exm_.clear()` at 34480, 36454, 36998 has no twin). The names are numbered over the program and keyed by the instance node; a node lowered in two methods would get no second `var` (a Viper type error, and the lint's "declared 0 times"). Whether any node is lowered twice: not determined.
4. **note.** A dispatcher with a loop would put an `assert forperm` in a landing; `LANDING_ROW_RE` (25917) refuses it, so it fails closed. That a dispatcher's body never holds a loop is [I] (it is synthesized in `encode.cpp` `fn_dispatcher`; my grep of it was inconclusive).
5. **note.** `w2.c`'s two errors at L40 are a false alarm of the loop's modular view (the loop writes the cell, no invariant restates it): an over-refusal, as `pred_place_loop_nulls_cell.c` already pins.
6. **note.** The "consumed in the loop" and "leaked in the loop" programs need a predicate loop, which `tests/memory/negative/pred_place_reject_predicate_loop.c` pins as rejected; I read the pin and did not run it.

## Not checked
- `lint-owner-report-8.md` did not exist; I did not run `test_lint_viper.py` or the battery, did not read the three new twins, and did not go through the rules M4.7 added one by one for blindness to a landing. Settled by report 8's list and one landing fixture per rule.
- A contract-typed callback that takes `owns(*p)` and gives nothing back, called in a loop before a `return` under `ensures owns(*p)` (briefing item 2, second half): not run; `w3.c` covers only the result's value.
- Silicon's state at a `goto` out of a loop (the frame joined back): taken from audit A, not re-established.
- The whole of `git diff a2c6abbe f472e4b3 -- src/vir/lower.cpp`; `leak_exemption`; nested loops; a `return` in a loop of a `void` function with a place list.
