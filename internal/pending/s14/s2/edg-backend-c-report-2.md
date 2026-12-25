# edg-backend-c, report 2 (S14 session 2, 2026-12-25): constants in `CERASTES_KEEPS`, three texts

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2`, D = `S/edg-backend-c`. No counsel call. Nothing staged or committed.

## Outcome
Both parts built (`src/backend/encode.cpp`; the diff against what I found is `D/encode.diff`); built, `format.sh --check` 166 files conform. md5: encode.cpp `33b9737b`, cerastes.h `cd8a725b`, vir.h `89e597d1`, encoding.md `a02c7e56`
(lower.cpp as I built it: `8fbab12d`).

- **Fold** (`keeps_constant`, called at the end of `expr` while a condition is read, so bottom-up and before `ghosts`): a conversion, unary `+` or `-`, `+ - *` of integer constants whose value fits the node's type becomes a `Const`.
  Overflow, a value outside the type, an enumeration type or a type over 64 bits: left as written. check.cpp is untouched.
- **Refusal** (`keeps_false_constant` in `keeps_split`): a zero divisor of `/` `%`; a shift count negative or not less than the width; a negative left operand of a signed `<<`; a negative index into a sequence.
  Each with its own text ending "(record 0077 item 11: M8)".

## Measured [R] (30 clause forms, `D/probe/gen.py`; before = frozen f2)
- Before: internal error (exit 3) for guarded `/ 0`, `% 0`, `>> 32`, `>> 40`, `<< 32`. `-1` as count, index or left operand, and `/ (1+1)`, `/ -2`, `/ +2`, `/ (short)2`, `len / 2`, `long / 2`: refused "no constant".
- After: no exit 3 in the 30. The false constants are refused; the others reach Silicon and end verified or with an ordinary error.
- `take`/`drop` by `-1`: **not refused** (not in your list): accepted now, ends in `invariant-entry` (exit 1; their row holds the getter, so no exit 3).
- Still "no constant": a constant built by another operator (`1 << 4`, `4 / 2`, `true ? 2 : k`), and `len / -2` (`-2` does not fit `size_t`).
- `len / 2` in arithmetic needs the length bounded (record 0074 item 6's conversion row, reported as `invariant-entry`): the positive pin guards it with `len >= 100 ||`.

## Effect on the tests in W
Every test and doc example with `CERASTES_KEEPS` (136 files, 270 runs, no-Silicon hook), f2 against the new build: exit, output, Viper and map equal **but `negative/pred_walk_count_when_weak.c`** (both modes, Viper and map):
its `INT_MAX - 1` is now the literal `2147483646` and one ghost is gone. With Silicon it gives the same error at line 56 in both modes; its Viper lints clean. The `pred_keeps_reject_*` (40) and `pred_walk_reject_*` (17) keep tag and line.

## Drafts (`D/tests/`, move as they are; 6 runs through memrun, as predicted; Viper of the 4 verifying runs lints clean; the positive compiles with gcc, clang, g++)
- `negative/pred_walk_reject_keeps_zero_divisor.c` (rejected @ L38; divisor `1 - 1`, behind a guard).
- `pred_walk_clause_folded_constant.c` (verified, native-ok: `len / 2`, `% 2`, `/ (1 + 1)`), and its twin `negative/pred_walk_clause_folded_constant_false.c` (`invariant-entry` @ L37).

## The three texts
- `include/cerastes.h:128`: the false sentence replaced by "It may stand on a `while` or `for` loop whose invariant holds one instance `P(v)` of a list's predicate." Same line count. `cerastes_run.h` says nothing of the kind.
- `src/vir/vir.h:814`: says what accepts the clause now.
- `internal/encoding.md`, K2 section, edited in W (Commit 3's text): the constant rule and the refusals; every ghost of a guard by itself, the closed obligations (`closed_truth`), `buries_ghost`. `encoding-e.patch` still applies.

## For you
- Record 0077 item 11 and `annotations.adoc` `#keeps`: "a constant" is now this rule, and the four false constants are refused.
- Not run: `run_tests.py`, the self-tests, the regeneration of the whole corpus, the lint suites.
