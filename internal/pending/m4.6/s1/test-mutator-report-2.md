# test-mutator, M4.6 session 1, report 2: Commit R's test lines; the no-terminator measurement; Part A revised

Outcome: **Commit R's test lines are done in the working tree (not committed).** 21 files under `tests/`, one comment line
each (`git diff --stat -- tests`: 21 files changed, 21 insertions, 21 deletions; every file is 1/1 so no line is added or
removed) [R]. No `expect:` line touched (`git diff -U0 -- tests | grep expect:` is empty) [R]. `doc/modules/ROOT/examples/`
has no line naming M4.6, nothing to change there. `python3 scripts/run_tests.py --check-headers`: 9385 of 9385 headers ok,
0 orphan golden files [R]. No verifier run; no process left. The script that did it, with every (file, old, new) triple
and a count and line-count assertion per file: `build/m4.6/s1/test-mutator/commit_r.py`; the diff lines:
`build/m4.6/s1/test-mutator/commit-r.diff` (the 42 changed lines), `commit-r.stat`.

## The edits (old fragment -> new fragment; all in line 4 unless noted)

| File (under `tests/memory/`) | Home | Change |
|---|---|---|
| `negative/array_literal_reject_const.c` | S15 | `audit B2: M4.6` -> `audit B2; `const` objects: S15` |
| `negative/array_rows_reject_const.c` (L6) | S15 | `2026-11-26; M4.6` -> `2026-11-26; `const` objects: S15` |
| `negative/heap_array_char16.cpp`, `negative/heap_array_wchar.cpp` | M8 | `a character element type, M4.6 (or M8)` -> `a character element type (a wide or UTF one: M8)` |
| `own_payload_char.c` (two occurrences), `negative/own_payload_char_leaks.c` | M8 | `a string payload, M4.6)` -> `a string payload: M8)` |
| `negative/own_payload_reject_string.c` | M8 | `"Not built" (home M4.6)` -> `"Not built" (home M8: a string payload)`; the two mechanism mentions in L4 and L5's `(M4.6)` kept (Part H lifts them) |
| `negative/pred_reject_body_range.c` | M8 | `(home M8: ranges in a body; M4.6's planning may take one for strings)` -> `(home M8: ranges in a body, strings in a predicate included)` |
| `negative/reject_address_of_const_global.c`, `negative/reject_case_const_address_taken.cpp` | S15 | `const objects as cells are modelled by M4.6, which re-expects it` -> `const objects as cells: S15, which re-expects it` |
| `negative/reject_free_const.c` | S15 | `(M4.6)` -> `(const objects: S15)` |
| `negative/reject_marker_const_pointee.c` | S15 | `(M4.6 lifts const objects as cells, not this)` -> `(S15 lifts const objects as cells, not this)` |
| `negative/static_local_const.c` | S15 | `rejected, naming M4.6` -> `rejected, naming S15 (`const` objects)` |
| `negative/struct_array_reject_members.c` (L11) | S15 | `a const array (M4.6)` -> `a const array (const objects: S15)` |
| `negative/reject_struct_const_member.c`, `_const_object.c`, `_const_pointee_contract.c`, `_global_const.c`, `_literal_const_address.c`, `_static_const_local.c`, `_value_const_param.c` | S15 | `(M4.6)`-style phrase -> `(const objects: S15)` (each keeps the rest of its line) |

Still naming M4.6 (all for a form this row builds; `grep -rn 'M4\.6' tests/`): `annotations/seq_char.c`,
`seq_range_to_seq.c`, the 15 `viper-smoke/memory/s60_*.vpr` lines, `annotations/pp_raw_string_harmless.cpp` (U1: kept),
`memory/negative/{reject_string_literal_pointer,array_reject_const_array,array_reject_string_array,global_array_reject_qualifiers,
heap_array_signed_char,heap_array_unsigned_char,reject_malloc_count_char}.c`, and `own_payload_reject_string.c` L4 (two
mechanism mentions) and L5 [R].

The `rejections.py`/`rejtexts.py` proof is the edg-backend's (it needs the reworded `encode.cpp`); mine is string-only
comments, so no rejection text or tag can change from these lines.

## The no-terminator measurement (`char s[3] = "abc";`, C only)

Measured [R: `build/m4.6/s1/test-mutator/nt4.c`, `-x c -std=c23`, `-c`]: **gcc-16.0.1 (the pinned `CERASTES_GCC_CC`),
clang-21.1.8 (the pinned `CERASTES_CLANG_CC`), and gcc-15.2, clang-23: no warning with no flag, no warning with `-Wall`;
two warnings (`-Wunterminated-string-initialization`) with `-Wall -Wextra`** (the flags `native-ok` uses). So record 0020
item 5's union rule (the `-Wall` tier) does **not** refuse it: it stays accepted, not a pin. The finding for **record 0075
item 2**: the "longer in C: no terminator" case is accepted but can have **no must-verify positive** (a positive needs
`native-ok`, which is `-Wextra`); it is covered by must-fail twins only. `nonstring` is not used (your ruling).

## Part A list revised (`build/m4.6/s1/test-mutator/part-a-tests.md`)

20 positives (P21 and P22, the `nonstring` ones, dropped), 29 twins (dropped: N05, N11, N21, N27, N31, N33, N36), 5 pins =
**54 files**. **One deviation from your list, say if wrong:** I kept **N35** (`char_strinit_nonterminated_read_terminator.c`:
`char s[3] = "abc"`, the three bytes checked, then `s[3]` read fails `out-of-bounds`, c23 only) although it was one of the
eight, because it is the twin you ask for for the no-terminator case. It has no no-terminator positive to twin; its
`twin:` names P18 (`char_strinit_local.c`, the exact-fit positive in the same storage). A twin of a differently-shaped
positive is the only way the harness's twin rule is met; if you want it as a pin instead, say so.

## Noted for Part C's run (the six frontend-only files, your ruling)

`tests/annotations/statements/invariant_range_for.cpp`, `tests/annotations/negative/invariant_range_for_var.cpp`,
`.../invariant_shadowed_by_range_for_variable.cpp` (a `const` local array), `tests/annotations/macros/unrelated_macros.cpp`,
`.../negative/macro_in_active_group.cpp`, `.../negative/macro_not_in_a_string.cpp` (a global `const char *` from a literal):
golden or `frontend-error`, expected unchanged; check them in the first `run_tests.py` after Part C.

Stopped here. Waiting for record 0075 and a named build (Part A's files).
