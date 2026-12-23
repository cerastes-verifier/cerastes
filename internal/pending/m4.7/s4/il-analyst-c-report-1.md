# il-analyst-c report 1 (M4.7 s4): strings in a contract type's contract, the `src/vir` / `src/viper` half

## Outcome
Built and proved in `$S/sidestr`. Nothing entered `$W`. The encoder half is not done, so no C program exercises it yet (not run).
The lint refuses the new text today; the lint-owner has to learn it (below).

## Changes [R] (`git -C $S/sidestr diff HEAD`; patch: `$S/il-analyst-c/str.patch`)
- `src/vir/check.cpp` (+53): `FnRules::passes_strings`, applied to every call of a dispatcher. One `StrArg` per string parameter of the callee; `OwnParam`; the root is the dispatcher's own formal
  of the SAME parameter; the dispatcher holds a string atom of the same kind there (the implementer's subset rule, reported at the conversion site); the trusted call passes all of K's.
- `src/viper/selftest_cases82.inc` (new, 27 lowering cases `fnptr_str_*`, 10 rejections `fnptr_strrej_*`) and two lines in `selftest.cpp`.
- `src/vir/lower.cpp`, `vir.h`, `vir.cpp`: unchanged. The lowering already gives both methods the ghost formals and bound rows, marks the string rows `type-clause`, writes a direct call's string block in
  each branch and at the tail, and rewrites a branch's rows to `function-type` (cases `fnptr_str_compare_broken`, `fnptr_str_owned_cut`).

## Proof [R]
- Earlier self-test output: 9942 files of the pre-edit binary's output, 0 differing or missing.
- `cerastes-vir-selftest`: 4998 lowering cases, 1525 rejections, 0 problems (before: 4971 / 1515).
- Silicon (`run_tests.py -j 2` over my `.vpr` only): first run 21 pass, 2 fail; both were errors in my twins (an `ensures` that claimed `strlen(x) - 1` for `x + 2`; a `wipe` whose `ensures`
  stated no value, so both rows of the branch failed). Fixed, those 2 rerun: PASS. The other 21 files are byte-identical after the fix and the formatting, so their PASS stands. Log: `$S/il-analyst-c/sil.log` (first run).
  4 more vacuity twins were added after it (`fnptr_str_literals_vacuity1/2`, `_buffers_vacuity1/2`): run, 4 PASS; the 23 files before them did not move.
- With `passes_strings` disabled, 9 rejection cases fail; in 4 of them `check_program` accepts the program outright (a branch or the tail passing another parameter's string, the strings swapped, an
  implementer with `owns_string` where the type gives `string`). Restored and rebuilt.
- Vacuity: `check(false)` first in each implementer and caller (`use`, `over`, `lits`, `bufs`), after the calls in `same`, after the call through the pointer (with implementers and with none). Each fails at that check.
  Not covered: a `check` inside the dispatcher itself (its shape is pinned); its branches are shown reachable by the broken-implementer twins.
- clang-format (pinned) clean on my three files. `scripts/format.sh`, `check.sh`: not run.

## For the orchestrator
1. Landing order: the side base has Part C plus the predicate commit's `src/vir`. `git -C $W apply --check` on the patch today: `check.cpp` applies (offset 1), `cases82` applies,
   `selftest.cpp` FAILS only because `$W` has no `selftest_cases81.inc` yet. Apply after the predicate commit, or add the two lines by hand (`#include "selftest_cases82.inc"`,
   `define_fnptr_str_cases();`). `$W`'s `check.cpp`, `lower.cpp`, `vir.h` differ from the side base, so rerun the byte-identity comparison there after landing.
2. The lint-owner (section "For the lint-owner" of `$S/interface-notes-str.md`): today 3632 problems in the 27 files, nearly all because it takes `sl_a1__1` for the pointer. With only that fixed in a
   scratch copy: 154, of two kinds (the unmarked ghost bound row on the two methods; the string block at the dispatcher's calls). It should pin the same-parameter pairing.
3. The edg-backend: the same notes, upper sections. The encoder refuses the subset rule first; `check_program` stands behind it.
4. A choice made to the record's letter: an implementer with `cerastes_string` where the type gives `cerastes_owns_string` is refused (semantically it would be safe; record item 5 says same kind).
   An implementer with no string atom where K has one is accepted.
