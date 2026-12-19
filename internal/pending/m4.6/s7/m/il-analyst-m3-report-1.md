# il-analyst-m3 report 1 (Audit M should-fix 2)

Outcome: DONE. Four `marej_*` cases added to `src/viper/selftest_cases71.inc` (the only file I changed; `check.cpp` unchanged: no check was missing). Each of the three field cases kills its mutant; the predicate case kills only a mutant that drops both of its two guards (finding below).

## Cases [R] (src/viper/selftest_cases71.inc, before `marej_p0_long` and `marej_trusted`)
- `marej_offset`: the real clause but atom's third operand `c` = `1` (`range_atom(..., N(k,"1"))`).
- `marej_string_atom`: the real clause (via `hand`) with `string_atom = true` set by `const_cast` (shape otherwise exact, so only that disjunct can refuse it).
- `marej_implicit_atom`: same with `implicit_atom = true`.
- `marej_predicate`: `good(k)` (the real entry) with `predicate = true`.
All four expect `the one `reads_range(argv, argc + 1)` clause` (entry()'s own text).

## Proof [R]
- Self-test (my scratch copy of src/vir + src/viper, compiled with the project's flags, clang++-21 -std=c++20 -Wall -Wextra -Werror; the live tree not built): `cerastes-vir-selftest: 4665 lowering cases written to .../il-analyst-m3/st, 1323 rejection cases checked, 0 problems` (m2: 1319; +4). Log `$S/il-analyst-m3/st.log`.
- `diff -r $S/il-analyst-m3/st $S/il-analyst-m2/st`: no output (identical, 9330 files; the new cases are rejection cases and write no file).
- `scripts/format.sh --check`: names only `src/backend/encode.cpp` (edg-backend-m2's file, mid-edit); none of mine.

## Mutants [R] (script `$S/il-analyst-m3/mutate.sh`; each mutates a copy of check.cpp, recompiles it, relinks, runs the self-test; diffs in `$S/il-analyst-m3/mut/<name>/mutation.diff`)
- m1 drop `a.c != nullptr ||` (entry_args_clause): `FAIL (rejection) marej_offset: expected a diagnostic containing "the one `reads_range(argv, argc + 1)` clause", got 0: (none)`; 1 problem. Killed.
- m2 drop `a.string_atom`: `FAIL ... marej_string_atom ... got 2: `cerastes_string` in a `pure` function, a predicate, a lemma or the entry function (record 0075 item 3: M8)`; 1 problem. Killed (another check, `atoms`, still refuses the program, with its own text, so a wrong verdict is not possible either way; the case pins entry()'s own rule).
- m3 drop `a.implicit_atom`: `FAIL ... marej_implicit_atom ... got 2: an implicit range permission atom (record 0060 item 3)`; 1 problem. Killed (same remark).
- m4a drop `!m->predicate` from entry()'s `ok`: 0 problems. SURVIVES, and is an equivalent mutant: `ok` also has `m->verified()`, and `Function::verified()` is `!pure && !predicate && body != nullptr` (vir.h:1222-1225), so `!m->predicate` (and `!m->pure`) in entry() are redundant with it.
- m4b drop `m->verified()` and `!m->predicate` together: `FAIL ... marej_predicate ... got 5: the predicate 'main' is also a `pure` function, has a body, ...`; 1 problem. Killed (the pure case still passes because `!m->pure` stays).
Finding (not a bug, no change made): the predicate and pure guards in entry() are doubly guarded; the case is a real regression guard for the pair, not for `!m->predicate` alone.

## Not done / deviations
None. Processes: none left running. Scratch: `$S/il-analyst-m3/` (src copy, obj, st, mut).
