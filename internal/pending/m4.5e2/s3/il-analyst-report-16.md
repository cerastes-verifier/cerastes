VIR has a constant evaluator: `eval_const` (src/vir/check.cpp:61, in the anonymous namespace; `ConstVal`, `fits`; it folds Const, Convert, ToBool, BoolToInt, Unary, Cond and every Binary operator over integers of at most 64 bits, and answers "unknown" for a variable, a call, an overflow or an enumeration). Used today at check.cpp ~L3505 only, for the `do ... while (0)` condition (LoopForm::DoOnce). Item 4 calls it (see 4).

# il-analyst report 16 (M4.5e2 session 3, audit round C-b's fixes, items 1 to 7)

All runs "local" (this workstation): build `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8`; self-test `build/cerastes-vir-selftest <dir>`; Silicon `CERASTES_JOBS=8 flock build/m4.5e2/local-run.lock python3 scripts/run_tests.py -v -j 8 <dir>`. `uptime` after the Silicon run: load 20.8 (my own jobs; times of single files 4 to 18 s). No commit. No background job left (ps: 0). Files touched: src/vir/lower.cpp, src/vir/check.cpp, src/viper/selftest.cpp, src/viper/selftest_cases43.inc, build/m4.5e2/il/c3-mutations.md, files under build/. format.sh changed only my files (src/backend/encode.cpp's mtime is unchanged).

## 0. Snapshots (names e2-il73, e2-il74)
| ref | commit | what |
|---|---|---|
| refs/tmp/e2-il73 | 07cdb786 | items 1, 2, 3, 4, 7 (the five conditions below) |
| refs/tmp/e2-il74 | c11cf422 | + item 5 (the wording) |
Next free name e2-il75. `git show <ref>:<f> | cmp - <f>` same for lower.cpp, check.cpp, vir.h, vir.cpp, selftest.cpp, selftest_cases43.inc (e2-il74 == the worktree). Copies: build/m4.5e2/il/c5/final/ (il73) and final2/ (il74).

Five conditions for e2-il74 (those that did not change between il73 and il74 carry over; I name which):
- (a) build: no error; `scripts/format.sh` then `--check`: "99 files conform" (selftest_cases43.inc formatted by hand with build/tools/clang-format-23.1.3/clang-format --style=file:src/.clang-format).
- (b) `build/cerastes-vir-selftest build/e2s16-c/vir` (no SKIP_TEXT): "4080 lowering cases written, 698 rejection cases checked, 0 problems", exit 0 (e2-il72: 4046/695/0). With `CERASTES_SELFTEST_SKIP_TEXT=1`: the summary ends "THE TEXT CHECKS WERE SKIPPED (CERASTES_SELFTEST_SKIP_TEXT is set): this run is NOT a pass" and the exit status is 1 (ran).
- (c) Silicon verdicts: the 30 files of il73's build (build/e2s16-k.log: 30 passed, 0 failed), the 2 result files re-written for il73 (build/e2s16-k2: 2 passed), the 7 files of il74 (build/e2s16-k3: 4 new e2cb_msg_* and the 3 e2c3b3_msg_call_* whose messages changed: 7 passed). Between il73's and il74's output only .map message lines changed, plus the 4 new cases (diff -rq build/e2s16-b/vir build/e2s16-c/vir).
- (d) `diff -rq <local baseline>/build/e2s3-base/vir build/e2s16-c/vir`: 0 files differ, 0 only-in-base (7,476 files = 3,738 cases), only-in-new = the new cases. The zero form's text did not change by one byte. (il73: build/e2s16-d.txt, 0 differ.)
- (e) mutations: item 2 section 2 and the F1 rows; item 5 is needle-only (not mutated, see 5).

## 1. Item 1 (F1, BLOCKING): fixed
The three sites are `block_call_rows` (lower.cpp:9319, `oroot`), `block_entry_checks` (:20256) and `block_returns` (:20420). In each the loop variable `o` runs over EVERY atom of the contract (`fa.sites[0..nreq)`, or `fa.sites` filtered `in_ensures`), not over the block site; the comment named `o` as an `owns_block` site. What each row compares (read in the code): `block_call_rows`: `live_cell(bs[i].ptr) != live_cell(oroot)` (a permission row at the call, "passes ... may be the same object"); `block_entry_checks`: `live_cell(ptr[i]) != live_cell(site_root(o))` under `g[i] && site_guard(o)` (an `internal` assert at entry); `block_returns`: `live_cell(rs[i].ptr) != live_cell(site_root(o))` (a `permission` row at the return). `live_cell(x)` is `lvloc(block_of(x))`: the block, never a slot, so the offset is not read; `site_root(o, true, ...)` returns the same `place_of(env, site_key(o))` as the zero offset (site_root does not add the offset itself; its callers do). Changed: `false` -> `true` and the comment at all three (one line each).

Cases (selftest_cases43.inc, `define_e2cb_cases`; verdicts all PASS in Silicon). What the audit's programs printed before: exit 3 "a range permission atom at an offset reached site_root" (x19, x20, x22, x25, b07, b11 at the audit's snapshot; reproduced by my `false` mutants, below).
- x19 (entry rows, return rows): `e2cb_block_param_ok` (g(struct N *b, int *p, int n) requires(owns_block(b) && owns_range(p + 1, n)) ensures(same) { p[1] = 0; b->v = 1; }), zero twin `e2cb_block_param_zero_ok`.
- x22 (element atom): `e2cb_block_element_param_ok` (count 1, offset the parameter `i`).
- x20 (call rows): `e2cb_block_call_ok`, `_zero_ok`, `_element_ok`, each with a `_vacuity` twin (caller holds the block and `owns_range(p, n)` and calls the trusted `g(b, p, 2)`).
- x25 and b07 (result block site): `e2cb_block_result_ok` (+ `_zero_ok`): `ensures(r, owns_range(p + 1, n) && (r == NULL || owns_block(r)))`, body `owning int *v = malloc(); if (v != NULL) { *v = 1; } return v;`. b07's `CERASTES_OWNING` is `ensures(r == NULL || owns_block(r))` merged by the encoder (encode.cpp:6339, decision 0047 item 5): the same VIR as this case; x25 writes the atom without the `r == NULL ||`, the same block site.
- b11 (free): `e2cb_block_free_ok` (frees b, promises only the range at the offset).
- Must-fail twins: the call row: `e2cb_block_call_alias_fail` (a caller that owns only `owns_range(p, n)` passes p as the block `b` of g's `owns_block(b)` beside `owns_range(p + 1, n)`: permission at the call; Silicon fails the 9th of 14 rows at the call line, the "passes a pointer and another object ... may be the same object" row (fail_only index 8)); the return row: `e2cb_block_free_still_promised_fail` (the callee frees b and still promises it: one permission at the return, the 8th of 12 rows, the block's token row). Entry rows: the row is an `internal` assert provable from the requires, so no user program fails it; the pin is the mutation F1b-eq (below).
- Mutations (c3-mutations.md "C5 rows"): `Ne` -> `Eq` at each site: F1a (7 of 7 changed files FAIL in Silicon), F1b (11 of 11), F1c (9 of 12); and the original bug (`true` -> `false`) at each site: the self-test reports "a range permission atom at an offset reached site_root" for named cases at each (call: 5 files; entry: 4; return: 4).

Re-read of EVERY other site that instances 10 to 12 settled as a guard "by reading" (the comment names one variable, the loop runs over another), read by me in lower.cpp, one line each:
- :8514 `block_ptr`: `s` is a block site at every caller (all loop over `blocks_of(...).sites` / `fb.sites`: 8975, 8995, 9258, 12674, 12688, 16600, 20235, 20337, 30745, 30799): holds.
- :9752 `site_cells(s, env)`: no caller: holds.
- :10503-10532 (`cov_of`): `k` is tested `is_output` at every call of cov_of (11014, 11170, 12780, 12784, 19234; `closure_cover`:20289 filters `is_output` on `j`) and a range atom's partner is a range atom (`atom_partners`: `a.atom != b.atom` is false for kind mixes, vir.cpp:2133) so an output range atom would be partnerless, which check.cpp refuses; `j` is implicit: holds. (The comment said "both callers"; corrected: six calls.)
- :10587/10606 (`leaf_cover_read`): its only caller filters `is_output(fa, s)` (12780): holds.
- :10848 (`atom`): `is_range_atom` returns to `range_atom_value` first: holds.
- :10891-11038 (`atom`, `o`/`partner`/`rs`): `o` is filtered `AtomKind::Owns` at 10866; a partner has the atom's own kind (same fact): holds.
- :18806 (`given_result_splits`): `gs` is filtered `amount >= nreq` (an output atom): holds.
- :18836 `site_var(site, true)`: reads liveness cells: holds (the auditor's reading).
- :18916: after `if (!site_takes_cell(site)) continue` (false for a range atom: 10282): holds.
- :18980, :19008: after `if (s.via.empty()) continue`; a range atom's base is a pointer parameter, `via` empty: holds.
- :19038 `p(i)` in `entry_checks`: its uses are after `site_takes_cell(a)` (L~19092) and the `AtomKind::Owns` filter (L~19117): holds.
- :19189 (`ens_amount` callback): `ens_amount` returns early at `site.via.empty()` (10405) so the callback is reached for a site through a load only; its `rs` has the same kind as `site` (10418): holds.
- :19654 (`E()` for `range_quant`, array part): the loop is filtered `site_has_arrays(site)` (19614), false for a range atom (9696): holds.
- :21054 (`range_places`): `site_has_arrays(site) && ...` guards the call: holds.
- :12601, :12619, :15623, :16449, :16549, :19906 (`site_ref(..., false /* not a range atom */)`): each after a `continue` for range sites, or filtered `Reads`/`site_takes_cell`/`site_has_arrays`: hold.
- :29250 and the four `range_count` GUARDs (:29477, :29844, :30006, :30407): the callee's OWN atom of a `pure` function, refused at an offset by check.cpp (the `pure`-contract rule): holds (auditor r33 to r35).
No other mistaken guard found: the three block_* sites were the only ones.

## 2. Item 2 (F2): five pins, mutants run
Cases (all local Silicon PASS on the unmutated build; each wrong function fails with ONE `overflow` at the sum, each twin verifies):
- M6: `e2cb_m6_cell_below_range_fail` (w_m6: requires(reads_range(p + 1, n) && owns(*q) && q == p && 1 <= n <= 100 && 0 < p[0] < 100) ensures(r, ... && p[0] + 1 > -2147483647) { *q = INT_MAX; }), twin `e2cb_m6_cell_inside_range_ok` (p[1]).
- M7: `e2cb_m7_leaf_below_range_fail` (the same over struct P with p[0].x and `q->x = INT_MAX`), twin `e2cb_m7_leaf_inside_range_ok`.
- R3: no new case: the auditor's c3_r3.c IS `e2c4b_r3_below_overflow_fail` (instance 15; the same program); the R3 mutant was rerun against it by me.
- R5: `e2cb_r5_sign_class_fail` (w_r5: `*(p - 1) < 100 && *(p + 1) + 1 > -2147483647`, p == r + 2), twin `e2cb_r5_same_key_ok`.
- R4: `e2cb_r4_post_state_fail` (w_r4: ensures `*(p + 1) + 1 > -2147483647` after `p[1] = INT_MAX`), twin `e2cb_r4_old_state_ok` (`old(*(p + 1))`).
(The twins carry `p[i] > 0` bounds: the audit's ok_m6 postcondition `p[1] + 1 > -2147483647` is false at INT_MIN, as the auditor said; my first twins failed for that reason and were fixed.)
Mutant builds (runner build/m4.5e2/il/c5/mut.py; each ONE rebuild of lower.cpp; lower.cpp restored and rebuilt, cmp'd):
| mutation | result (build/e2s16-mut/<name>/si.txt) |
|---|---|
| M6 (wf_method #3 offset operand -> E()) | `e2cb_m6_cell_below_range_fail`: "expected errors, but the program verified"; `_inside_range_ok` fails too |
| M7 (wf_method #2) | `e2cb_m7_leaf_below_range_fail`: "expected errors, but the program verified"; `_inside_range_ok` fails too |
| R3 (Sub slot written as Add) | `e2c4b_r3_below_overflow_fail`: "expected errors, but the program verified" (the mutant file is the only one changed) |
| R4 (old key shared with post) | `e2cb_r4_post_state_fail`: "expected errors, but the program verified"; `e2cb_m6_cell_below_range_fail` and `e2cb_m7_leaf_below_range_fail` fail under it too |
| R5 (sign class ignored) | `e2cb_r5_sign_class_fail`: "expected errors, but the program verified" |
The table's five rows are "Silicon", and the reason ("f__wf asserts nothing that consumes it") is corrected in each: the tie is an assumption of f__wf, which the ensures' overflow row consumes (audit C-b F2).

## 3. Item 3 (F3): done
selftest.cpp: the summary line ends "; THE TEXT CHECKS WERE SKIPPED (CERASTES_SELFTEST_SKIP_TEXT is set): this run is NOT a pass" and `main` returns 1 whenever the variable is non-empty. Read: no `build/m4.5e2/il/*/mut*.py` tests the status (they grep 'FAIL|cerastes-vir' and end in `true`); the new text sits on the `cerastes-vir-selftest:` line they print. Ran: exit 1 with the variable, exit 0 without (section 0 (b)).

## 4. Item 4 (W1 backstop): built with `eval_const`
check.cpp (range atom's offset block, ~L2084): `if (const ConstVal cv {eval_const(*e.c)}; cv.ok && !cv.is_bool && cv.v < 0)` replaces the `Const`-kind test, same text. Rejection cases (in the 698): `e2cb_offset_negative_expression` (`p + (0 - 1)`; the same VIR as `&p[0 - 1]`: the encoder hands a range atom an offset), `e2cb_offset_negative_unary_expression` (`-(2 - 1)`), `e2cb_offset_negative_element_atom` (`owns(p[0 - 1])`, count 1). Positives (Silicon PASS): `e2cb_offset_expression_ok` (`p + (2 - 1)`, `p[1] = 0`), `e2cb_offset_expression_three_ok` (`p + (3 - 1)`), twin `e2cb_offset_expression_below_fail` (`p[0] = 0` below `p + (2 - 1)`: permission at the store). Still accepted: a symbolic offset (`p + (k - 1)`: its shape row states `0 <= k - 1`, as for any symbolic k), an unsigned wrap `0u - 1` (unknown: the arithmetic row reports the overflow). The record needs no amendment for constants. Not written: a positive with a symbolic `p + (k - 1)` (the `k` forms are the C0/C1 cases).

## 5. Item 5 (wording): done
lower.cpp: `element_place_text` (the atom's text without `owns(`/`reads(` and the closing paren) and `element_written_deref` (new, after `range_atom_is_element`); `range_place_text` takes `deref`; (a) `site_text` returns an element atom's place as written (`*(p + i)`, `p[i]`); `range_call_text` spells a call's element `*(q + n)` when the callee wrote `*(...)` (any `*(...)` form, so `*(i + p)` is respelled `*(q + n)`: the one respelling), `q[n]` otherwise; (b) the must_init postcondition says "returns without initializing `p[i]`, which ..." and the call's `uninitialized` row "needs `a[1]` to have a value" for an element atom (the member form says "the element"); (c) the `uninitialized` row at a call names the CALLER's place for a range at an offset and for an element atom (`site_call_text`; the callee's spelling when the call spells no part of it; the zero form unchanged: (d) 0 files differ). Needles (cases, all PASS in Silicon): `e2cb_msg_deref_call_fail` ("which needs to own `*(q + n)`, without owning it"), `e2cb_msg_deref_return_fail` ("`*(p + i)`"), `e2cb_msg_must_init_element_fail` ("returns without initializing `p[i]`, which"), `e2cb_msg_uninitialized_element_fail` ("needs `a[1]` to have a value"). Existing needles all kept; three older .map outputs changed as intended: e2c3b3_msg_call_element_fail ("needs `q[n]`", was "every element of `p[i]`"), e2c3b3_msg_call_range_symbolic_fail ("every element of `q[j..j + m)`", was `p[k..k + n)`), e2c3b3_msg_call_range_two_numbers_fail ("every element of `q[1..4)`", was `p[1..1 + n)`). Not mutated (message needles).

## 6. Item 6: c3-mutations.md
Backup c5/c3-mutations-before-16.md. M6, M7, R3, R4, R5 -> Silicon with the corrected reason; X7 "never verified (auditor; shown)"; X3a, X3b-1, X3b-2, X-flags, X-type, X-lens-member, M4, G2b, L-in-range "never verified (auditor; not run)" with the auditor's reason; GR, L-entry-split "no verdict can become wrong (auditor)" (case split is the no-op `if (e) { }`, lowered.h:224); GD-readers marked refuted at the three block_* sites; new "C5 rows" (F1a/b/c eq and false, W1-check). Counts of the 62 rows (counted from the table): Silicon 39 (34 before), needle only 5 (15), guard (shown) 4, guard (read, not shown) 2, never verified (auditor; not run) 9, (shown) 1, no verdict can become wrong 2, unobserved 0 (7).

## 7. Item 7: two cases (in define_e2c4b_cases)
- `e2c4b_forall_arg_out_of_bounds_fail`: `int a[4]; check(forall nonneg(a + 5, 1))`: ONE `out-of-bounds` at the argument (PASS). Twin `e2c4b_forall_arg_one_past_ok` (`a + 4`, count 0: verifies).
- `e2c4b_forall_check_global_ok` (+ `_vacuity`): `static int g[4] = -1, 2, 3, 4; check(forall nonneg(g + 1, 3))` in main verifies; `e2c4b_forall_check_global_fail` (g[1] == -1): the check fails.

## 8. Questions
None blocking. (fail closed) `p + (k - 1)` with a symbolic k stays accepted and a function whose requires cannot hold is vacuous: the shape row states `0 <= k - 1` for callers. Item 5: a `*(i + p)` element is respelled `*(q + n)` at a call: say if "as written" must keep the commuted order (I would not).

## 9. Runs (all "local")
Builds (7 mutant builds + 4 proof builds) as above; self-tests: build/e2s16-a, -b, -c; Silicon: build/e2s16-k.log (30), e2s16-k2 (2), e2s16-k3 (7), mutation runs build/e2s16-mut.log and e2s16-mut2.log with per-mutation si.txt.

## 10. Token count
Well over 300k by my own estimate (the context was compacted by the harness at no point; the work ran about 2 hours wall).
