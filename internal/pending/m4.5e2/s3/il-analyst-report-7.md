# il-analyst report 7 (M4.5e2 session 3): B1 proved in Silicon, and the element read `*(p +- i)` in a contract

Worktree .claude/worktrees/m4.5e2-s3. Box down: every run below is "local (fallback)", at most 8 jobs, under `flock build/m4.5e2/local-run.lock`.

## 0. Snapshots
| ref | content |
|---|---|
| refs/tmp/e2-il56 | candidate of instance 6 (B1); its lowering is UNCHANGED by this instance |
| **refs/tmp/e2-il57** (e471d5b4) | **B1 PROVED**: e2-il56 + two test-only edits (the guard-return case's expectation; `CERASTES_SELFTEST_SKIP_TEXT` in selftest.cpp). lower.cpp, check.cpp byte-identical to e2-il56 |
| **refs/tmp/e2-il58** (75139448) | **Task 2**: the element read `*(p + i)` / `*(p - i)` in a requires and an ensures (+ the 19 cases e2c3r_*). Includes il57 |
Next free name: e2-il59. Lane il not touched (box down). The worktree's src/vir + src/viper = e2-il58 (checked file by file with `git show refs/tmp/e2-il58:<f> | cmp`).

## 1. Task 1: B1 in Silicon
Ran (local fallback): `python3 scripts/run_tests.py -v -j 8 --expect-passed 19 build/e2s7-c3b1b` (CERASTES_JOBS=8, under the lock) over a directory holding exactly the 19 `e2c3b1_*.vpr/.map` pairs of the self-test output. Result: **19 passed, 0 failed** (build/e2s7-c3b1b.log). First run (build/e2s7-c3b1.log): 18 passed, 1 failed.

| case | expected | seen | change |
|---|---|---|---|
| e2c3b1_owns_rw_ok, _owns_partnerless_ok, _reads_ok, _write_inside_ok, _contract_read_inside_ok, _negative_k_vacuous_ok, _struct_rw_ok, _struct_reads_ok, _element_atom_ok, _cell_beside_reads_range_ok | verified | verified | none |
| _owns_rw_post_wrong_fail | postcondition at the return | same | none |
| _reads_write_fail | permission at the store | same | none |
| _write_below_fail, _struct_write_below_fail | one permission at the store | same | none |
| _write_past_fail | two errors at the store (the guess) | the two errors, as stated | none (the guess held) |
| _contract_read_outside_fail | permission at the read | same | none |
| _negative_k_one_fail | check fails | same | none |
| _element_atom_neighbor_fail | as written | same | none |
| _negative_k_vacuous_ok | verified (the vacuous negative k) | verified | none |
| **_return_guard_not_implied_fail** | ONE permission at the return (index 0 of 6 rows) | **TWO permission errors**: at the return (`returns without owning p[0..n)`) and at the ensures atom, from f__wf (`the contract of f returns p[0..n) on a path where its requires did not take it`, Viper line 90) | **expectation corrected, lowering is right**: the second row is record 0037's check that an ensures atom's partner is not guarded when the requires atom is; it is the same without an offset: `build/e2s7-probe/g0.c` (`requires(... (k == 5 || owns_range(p, n))) ensures(owns_range(p, n))`) gives through `build/cerastes verify` exactly these two `permission` errors (return line 6, contract line 4). The case now says `fail_only(return, 6, 0)` plus `fail("permission", <the ensures atom's line>)`; Spec got an out field `req_loc` (the ensures atom's position). The case's description was reworded |
No positive failed to verify; no lowering fix was needed.

### Mutations through Silicon (nine of build/m4.5e2/il/c3-mutations.md)
Runner build/m4.5e2/il/b1_mut_si.py: applies the mutation to lower.cpp, rebuilds, runs the self-test with `CERASTES_SELFTEST_SKIP_TEXT=1` (new, selftest.cpp: skips the `needs` text checks so that the mutant's Viper is written and Silicon gives the verdict), then Silicon over the 19 cases. Log: build/e2s7-mut2.log, per mutation build/e2s7-mut2/Mn/si.txt. (A first run without the env var, build/e2s7-mut-first.log, wrote no file for the case whose needle failed; that is why the env var exists.)
| M | mutation | fails in Silicon | named case in the set |
|---|---|---|---|
| M1 | range_atom_value: quantifiers lose the offset | 17 of 19 | e2c3b1_owns_rw_ok: fails |
| M2 | range_atom_value: shape loses the offset | 18 of 19 | owns_rw_ok: fails |
| M3 | range_returns: `lo` loses the offset | 12 of 19 | owns_rw_ok: fails |
| M4 | range_returns: the shape row loses the offset | **0 of 19: needle only** | reason: the row restates a shape fact that the callee's own entry inhales and the block's length never changes, so the weakened row holds as well as the correct one; a verdict could differ only for an ensures atom whose offset differs from its partner's, which I did not try to build |
| M5 | contract_read: framing `in_range` loses the offset | 6 of 19 | owns_rw_ok: fails |
| M6 | wf_method #3 (reads tie) loses the offset | **0 of 19: needle only** | the tie is a fact assumed in f__wf, which asserts nothing that consumes it; its consumer is a caller of a reads_range callee (callers are not in this instance) |
| M7 | wf_method #2 (leaf tie) loses the offset | **0 of 19: needle only** | same reason |
| M8 | atom_returns #1: the cell beside the range ignores the range's offset | 1 of 19 | cell_beside_reads_range_ok: fails (named) |
| M9 | entry_checks' root: `true -> false` | n/a: the loud guard fires (internal error at lowering, the case is not written); not a Silicon verdict | by the guard |
Needle-only rows M4, M6, M7 stay covered by the text needles (they fail their named case by the needle, 0 problems otherwise).

### (d)
`diff -rq build/e2s3-a-local/vir build/e2s7-b1fin/vir`: 0 files differ, 0 only-in-a-local; only `e2c3b1_*` (38 files) new. build/e2s3-a-local is the local output of e2-il53 (proved identical to the box baseline); the comparison against the box's own baseline is **NOT RUN**.

## 2. Task 2: the element read `*(p + i)`, `*(p - i)`, `*(i + p)` and `old(...)` of each, in a requires and an ensures
What path: record 0060 item 5's `p[e]` path (contract_read's `elem` branch): key by place and state, ghost value `hv_e<n>_pre/_post` in f__wf, permission row in f__wf ("reads ... without owning it"), framing by the cell atoms, the ranges and the ranges at an offset (the interval of Step B1), a marked range never framing a pre-state read.

### Built
check.cpp:
- `contract_arith_element(e)`: the Deref `e` is `*(p +- i)` over a Formal with a scalar pointee (no structure, no array) and a base that holds no arithmetic itself.
- The Deref refusal ("a read through `p + i` or `p - i` in an annotation is not accepted yet") is lifted for ctx Requires/Ensures outside a quantifier (`cur_forall_ == nullptr`) when `contract_arith_element`; its text now says what is built and what is not. Still refused: a loop invariant, a measure, a quantifier's body, a member of the element (`(p + 1)->x`), a structure or array element.
- The `old` rule (was check.cpp ~4074): `old(*(p + i))` is accepted when the Deref is `contract_arith_element` and the index holds no new pointer form; `old(p + 1)` (the pointer VALUE), a difference and an ordering are still refused, text amended ("`old(*(p + i))`, the read of one element, is accepted").
lower.cpp:
- `contract_arith_element(e)` (same shape; modes Method, Wf, Call, Ret; never Inv, never under `fq_`); `deref`'s `arith_form_chain` backstop is bypassed only for it (every other chain, `(p + 1)->x` included, still reaches the internal error).
- `elem_slot(base, idx, form)`: `Sub` is `loc(block_of(base), offset_of(base) - idx)`, the exact difference (never `+ (-idx)`: an unsigned operand has no negation; the operand is the element COUNT as an Int, never wrapped). Passed the node's form at three sites: contract_read's `elem` branch (the cell read, hence its framing and the Method/Call/Ret reads), `elem_ref` (wf_place: f__wf's alias ties and the keep-facts), and f__wf's quantifier-ghost tie (b) (`low::bin(Sub|Add, offset_of(formal), index)`).
- **Key**: `elem_key` compares the sign class: `Sub` is a key of its own; `Subscript` and `Add` are ONE key (the same slot). So `p[1]` and `*(p + 1)` are one ghost value (not an equality of two ghosts): shown by e2c3r_two_spellings_one_ghost_ok (needle: `hv_e1_pre` absent). `p - 1` and `p[-1]` (Neg index) are two keys, hence two unrelated ghost values for one cell: a false alarm at worst (fail closed), not unsound.
- The spelling of a read whose node has no text: `*(p + i)` / `*(p - i)` (not `p[i]`).
selftest_cases40.inc: `e2a_a2b_read_through_sum_refused` and `_reaches_lowering` (which asserted the refusal of `*(p + 1)` in a requires) re-pointed to the MEMBER read `(p + 1)->x` / `(p - 1)->x` (same texts): the refusal and the backstop they pin are still real. The invariant refusal `e2c1_read_through_sum_in_invariant_refused` is unchanged and passes.

### Loop invariant (asked)
`*(p + i)` in a loop invariant takes `inv_deref` -> `inv_elem` (the loop's framing disjuncts over the loop range places: Part D's, `loop_range_place` is still loud), not contract_read. **Not the same path: its refusal stays** (check.cpp: ctx Annot with in_invariant_, and lower.cpp's backstop for Inv).

### Cases (selftest_cases43.inc `define_e2c3r_cases`, 19 lowering cases) and Silicon
Ran (local fallback): `python3 scripts/run_tests.py -v -j 8 --expect-passed 19 build/e2s7-r5c` -> **19 passed** (build/e2s7-r5c.log; the files are byte-identical to the final build's). Earlier runs: build/e2s7-r1c.log (16 cases, 9 failed: my own case bugs: int functions with an empty body reached `assert false`; `p == r + 2` stood before the atom that gives `r != null`; fixed in the cases, not in the lowering), build/e2s7-r2c.log (16 passed).
Add form (`int f(int *p, int n)`, `3 <= n <= 100`, `owns_range(p, n)`):
- e2c3r_add_inc_ok: `requires(*(p + 1) < 100) ensures(*(p + 1) == old(*(p + 1)) + 1)`, body `p[1] = p[1] + 1`: verifies. Twins: _add_inc_wrong_fail (adds 2: postcondition at the return), _add_inc_other_slot_fail (writes p[2]: postcondition).
- e2c3r_call_inc_ok / _call_inc_vacuity / _call_inc_wrong_fail: `int a[3] = {0,5,0}; f(&a[0], 3); check(a[1] == 6)`; vacuity: `check(false)` after fails; wrong: `check(a[1] == 7)` fails. (A caller of a callee with the new read lowers in Call mode: it works.)
- e2c3r_add_past_fail: `*(p + n)` one past `owns_range(p, n)`: ONE permission at the read. _add_at_offset_ok / _add_below_offset_fail: `owns_range(p + 2, n)`, `*(p + 2)` verifies, `*(p + 1)` one permission.
Sub form (`int g(int *p, int *r, unsigned i, int n)`, `p == r + 2`, `owns_range(r, n)`, `6 <= n <= 100`; `p - 1` is r[1]):
- _sub_read_ok (needles: one `hv_e0_pre`, one `hv_e0_post` formal: two states of one read), _sub_write_hit_fail (body `r[1] = 5`: postcondition at the return), _sub_write_far_ok (body `r[3] = 5`: verifies; the sign is not dropped), _sub_below_fail (`*(p - 3)` = r[-1]: ONE permission; with the sign dropped it would be r[5], inside), _sub_unsigned_ok (`*(p - i)`, `unsigned i == 1`), _sub_unsigned_below_fail (`i == 3`: one permission; the operand is the count 3, not a wrapped number and not a negation), _sub_and_add_two_keys_ok (`*(p - 1)` and `*(p + 1)`: two keys, needles `hv_e1_pre` present, `hv_e2_pre` absent).
One element, two spellings: _two_spellings_one_ghost_ok (`p[1]` and `*(p + 1)`: one ghost).
Alias tie of f__wf: _alias_tie_two_cells_ok (`*(p - 1) == 1 && *(p + 1) == 0 && *(r + 4) == 0`: three cells; verifies) and _alias_tie_below_fail (`*(r - 1)`: ONE permission, so the requires is not vacuous).
`*(i + p)` is the same node as `*(p + i)` (the encoder's spelling; ElemForm::Add): not a separate case in VIR.

### Mutations of Task 2 (build/m4.5e2/il/r_mut.py, r_mut2.py; logs build/e2s7-rmut.log, e2s7-rmut2.log)
| R | mutation | result |
|---|---|---|
| M0 | none | 17 of the then 17 cases passed (baseline) |
| R1 | contract_read: the slot ignores the form (the framing interval reads the index without its sign) | **fails in Silicon**: _sub_write_hit_fail, _sub_write_far_ok, _sub_below_fail, _sub_unsigned_below_fail |
| R2 | elem_ref (wf_place) ignores the form | **fails in Silicon**: _alias_tie_below_fail (f__wf assumed `hv(p - 1) == hv(p + 1)`, made the requires contradictory and hid the read below the range) |
| R3 | f__wf quantifier-ghost tie (b): `Sub` slot written as `Add` | **not caught by any case** (no case holds a quantifier over the parameter; needle: none). A case needs `cerastes_forall` plus `*(p - 1)` in one contract: not written (the quantifier is not in this instance's scope) |
| R4 | the old-state key shared with the post-state (`GKey{k, path, false}`) | **needle only** (the `hv_e0_post` needles of _sub_read_ok and older B1 cases fail); no verdict in f__wf reads it |
| R5 | elem_key ignores the sign class (`p - 1` and `p + 1` one key) | **needle only** (_sub_and_add_two_keys_ok's `hv_e1_pre`) |

### Five conditions of e2-il58
(a) ran: `flock build/m4.5e2/build.lock cmake --build build/cmake` (no warning, -Werror), `scripts/format.sh --check` "99 files conform" (check.cpp was formatted by `scripts/format.sh`; selftest_cases43.inc by build/tools/clang-format-23.1.3/clang-format, no diff).
(b) ran: "cerastes-vir-selftest: 3811 lowering cases written to build/e2s7-fin/vir, 683 rejection cases checked, 0 problems" (3792 + 19 new; rejection 683 unchanged: 2 re-pointed, none removed).
(c) ran: Silicon over the 19 e2c3r cases passed (above); the 19 e2c3b1 cases are byte-identical to the output Silicon passed in Task 1 (`diff -rq build/e2s7-b1fin/vir build/e2s7-fin/vir`: only e2c3r_*).
(d) ran locally: `diff -rq build/e2s3-a-local/vir build/e2s7-fin/vir`: 0 differ, only e2c3b1_* and e2c3r_* new. Against the box's baseline: **NOT RUN**.
(e) ran locally: R1 to R5 above; B1's M1-M9 above.

## 3. Every run (local (fallback))
All with `export TMPDIR=$PWD/build/m4.5e2/tmp; . build/env.sh`, CERASTES_JOBS=8, `flock build/m4.5e2/local-run.lock python3 scripts/run_tests.py -v -j 8 [--expect-passed n] <dir>`: build/e2s7-c3b1 (19, 18/19), build/e2s7-c3b1b (19, all), build/e2s7-r1c (16), -r2c (16), -r5c (19); mutations: build/m4.5e2/il/b1_mut_si.py (M1-M9), r_mut.py (M0, R1-R5; R2-R5 repeated with the alias cases by r_mut2.py), each = one build + the self-test + (M1-M8, M0, R1, R2) Silicon over the cases; one probe `build/cerastes verify build/e2s7-probe/g0.c`. No tests/ directory, no full run. To repeat on the box: ship e2-il58, `build il --fast`, run_tests --expect-passed 38 over the 19+19 cases.

## 4. Questions (fail closed unless stated)
1. `p[-1]` (Subscript with a Neg index) and `*(p - 1)` are two keys for one cell: a false alarm at worst, fail closed. Say if you want an equality between them (needs a normal form of the index).
2. R3 (the Sub slot of f__wf's quantifier tie) has no case; the tie is only reached when a quantifier reads the same parameter. Fail closed to the extent that a wrong slot there only adds ties in f__wf (assumptions of the well-formedness method), but it is an unobserved line: a case with `forall` + `*(p - 1)` belongs to the instance that builds the quantifier's offset argument.
3. M4, M6, M7 and R4, R5 are needle-only; M6 and M7 need a caller case of a reads_range callee (callers: next instances).
4. `(p + i)->x` and a structure element read through the forms stay refused (check.cpp text says so); item 7 lists `(p + i)->m` among the forms, so Part C is not finished for structures.
5. selftest.cpp now has `CERASTES_SELFTEST_SKIP_TEXT` (a mutation-testing aid; harmless in normal runs).

## 5. Files / state
Edited: src/vir/check.cpp, src/vir/lower.cpp, src/viper/selftest.cpp, selftest_cases40.inc, selftest_cases43.inc. Final copies: build/m4.5e2/il/r_final/. State: build/m4.5e2/il-analyst-state.md (current). No background jobs left.

## 6. Tokens: about 450k by my estimate (over the briefing's budget).
