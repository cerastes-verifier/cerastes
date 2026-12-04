# il-analyst report 18 (M4.5e2 session 3, question 543: a `pure` application at an offset of a callee with a quantified clause is rejected)

All runs "local" (this workstation, `uptime` after the Silicon run: load 2.56). Session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3`. Snapshot `refs/tmp/e2-il76` (a9a623bc, temporary index, `scripts/box_lane.sh snap e2-il76 HEAD -- src/vir src/viper`; worktree src/vir + src/viper cmp-equal to it). Nothing committed. Next free name e2-il77.

## 1. What changed
- **check.cpp `apply()`**: the refusal. `clause_unindexed_read` (instance 17's walk) and its block at the end of `apply()` are removed. The new block (end of `apply()`, only when no argument was already refused by the older per-argument rules): if any argument is an `ElemAddr` of pointer type (`p + c`, `&p[c]`, `p - c`, any element address) AND a `cerastes_forall` occurs anywhere in a `requires` or an `ensures` clause of the callee (a presence test, no read of the clause is classified), one error at the application's line (`e.loc`): "the application of 'g' passes a pointer at an offset (`p + c`, `&p[c]`), and the contract of 'g' holds a `cerastes_forall` (line N): a function whose contract holds a quantified clause cannot be applied to a pointer at an offset (record 0065 item 10; M8). Apply it to a pointer parameter or variable that equals the offset pointer instead (in a contract `q == p + 1 && g(q, ...)`; in a `check` or an invariant a pointer variable `q` set to `p + 1`)". `read_not_indexed_by_bound` stays (it is `forall_shape`'s rule); its comment no longer names the removed walk.
- **lower.cpp**: only the loud guard, at the top of `apply_site_forall` (12 lines, comment names the checker rule): an internal error at `app.loc` if any `app.args` is an `ElemAddr` of pointer type. Nothing else in lower.cpp changed.
- **check.cpp text only (S2)**: (a) V1's message now says what to write (a number, an arithmetic expression of numbers (`2 - 1`), a macro for one, or a `constexpr` or `const` integer object), that a shift and a 128-bit operand are not computed, and "in C++ an enumerator cannot be used in an offset"; (b) for an element atom (`e.c_text` starts with `owns(` or `reads(`) the same message says "the index of an element permission atom". Only V1's message changed; the other offset texts and the zero form are untouched (what is accepted is unchanged).

## 2. The lowering's entries and the checker condition for each

The only function that instantiates a callee's quantified clause at an application is `apply_site_forall` (lower.cpp, ~L29693: `pf_lines(g)` lines of kind `Quant`, which are the top-level `Forall` conjuncts of `g.requires_`, with `subst_formals` over the application's arguments). Three callers, each of which loops over `pf_lines(g)` and calls it:

| entry (lower.cpp, by function) | positions it serves | checker condition that covers it |
|---|---|---|
| `apply_node`, loop over `pf_lines(g)` with `apply_site_forall` (CMode Method/Wf, including `f__wf` and the facts of `wf_apps_`) | a contract (`requires`, `ensures` of an ordinary function), a measure's context if allowed, a `pure` function's own guard, `f__wf`; the callee's requires clause under `\|\|` or in a `?:` arm or in a second `requires` (audit x03a-c) | `apply()`: an `ElemAddr` pointer argument and a `Forall` anywhere in `g.requires_` (superset of the top-level conjuncts; `pf_lines` itself reports an internal error for a non-top-level one) |
| `apply_inv`, loop over `pf_lines(g)` with `apply_site_forall` | loop invariant and do-once (`do ... while (0)`) invariant (x07w, x05s) | same condition (the checker's `in_check` covers `in_invariant_` and `in_once_invariant_`) |
| `apply_check`, loop over `pf_lines(g)` with `apply_site_forall` | a `check` (b5b, x05m global array plus constant) | same condition |
| `apply_conjuncts` / `wf_keep_facts` / `apply_frame` | skip `AtomQuant`/`Quant` lines (the quantifier is `apply_site_forall`'s) | not an entry of a quantified clause |
| a clause in the callee's `ensures` | NOT instantiated at an application (the fact (ii) path skips an ensures with `has_forall`, lower.cpp ~L30520) | covered by the checker anyway: the scan includes `g.ensures_` because record 0065 item 10 and the briefing say "the contract" (x02a verified at an offset before; now rejected; the case `e2c4b_rej_quant_callee_ensures` is an ensures-only callee, which never reaches the lowering, so for it the guard is not the backstop and the mutation M1 shows "got 0: (none)" only) |
| a callee of the callee | a `pure` function's body or own `requires`/`ensures` with pointer arithmetic is refused by the encoder (probes n1_body.c, n2_requires.c, exit 2, M4.5f1 text); an application inside a pure body/requires with a bare argument is the older path (untouched) | not an offset at the outer application: nothing to cover |

An application with every pointer argument bare is not touched (b5e verifies; b5c and x07n/x07x print exactly what the pre-change build prints, see 5).

## 3. Cases changed, removed, added (selftest_cases43.inc; no file of tests/ touched)
- **Removed by name (verdict `lc`/`lcv` cases that applied a quantified-clause callee at an offset and verified or failed in Silicon), 5 cases and 1 vacuity twin** (instance 15 and 17): `e2c4b_quant_clause_check_ok` (lcv) with `e2c4b_quant_clause_check_ok_vacuity`, `e2c4b_quant_clause_check_nofact_fail`, `e2c4b_clause_value_at_offset_ok`, `e2c4b_clause_value_at_offset_fail`. The (d) listing shows exactly these 5 `.vpr` (10 files with maps) gone: 688 new files of snapshot il75 -> 678. They became rejection cases: `e2c4b_rej_quant_callee_check_fnn`, `_check_fnn_nofact`, `_value_same`, `_value_differ`.
- **Renamed, needle changed** (instance 17's five X1 cases `e2c4b_rej_clause_unindexed_{contract,check,invariant,star_contract,subscript_check}`): now `e2c4b_rej_quant_callee_{contract,check,invariant,star_contract,subscript_check}`, needle "cannot be applied to a pointer at an offset" (same programs).
- **Added, rejection cases**: `e2c4b_rej_quant_callee_subscript_contract` (`&p[1]` in a contract), `_global_check` (`minfirst(g + 1, 3)` over a global array in a check of main), `_ensures` (clause in the callee's `ensures`, x02a's shape; first draft had a permission atom in the ensures and was refused at the definition for another reason: re-built with the quantifier alone, and M1 shows it reaches "got 0"), `e2cc_offset_text_range_what_to_write` and `e2cc_offset_text_element_index` (the new V1 texts, with `owns(p[-1 >> 1])` carrying c_text).
- **Stay positive**: `e2c4b_clause_unindexed_bare_ok` (b5e), every `e2c4b_noread_*`, `e2c4b_check_*`, `_req_apply_*`, `_ens_*`, `_inv_*`, `_r3_*`, `_forall_*` (callees with no quantified clause, or quantifiers written at the site). Silicon, 6 of them (see 4c): pass.
- Self-test: 4082 -> 4077 lowering cases (-5), 708 -> 717 rejection cases (+9), 0 problems.
- Cases of older instances that applied a quantified-clause callee at an offset and verified: found by running the self-test with the rule on: exactly the 10 that failed (5 lc, 5 rc), listed above; no other case fails. (The `grep` of e2c4b/c names above matches the same set.)

## 4. The five conditions (all local)
- (a) build `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8` ok; `scripts/format.sh --check`: "99 files conform" (check.cpp reformatted by the pinned clang-format, `--style=file:src/.clang-format`; the untracked selftest_cases43.inc formatted the same way by hand).
- (b) `flock build/m4.5e2/local-run.lock build/cerastes-vir-selftest build/e2s18-f/vir`: "4077 lowering cases written to build/e2s18-f/vir, 717 rejection cases checked, 0 problems".
- (c) Silicon `CERASTES_JOBS=1 python3 scripts/run_tests.py -v -j 1 build/e2s18-k` (single files, unlocked; 20 s real, load 2.56): "6 passed, 0 failed, 0 skipped" for e2c4b_clause_unindexed_bare_ok, e2c4b_r3_above_ok, e2c4b_noread_requires_ok, e2c4b_check_array_ok, e2c4b_req_apply_ok, e2c4b_forall_check_global_ok (the positives kept next to the rejected construct). No new lowering case exists to run.
- (d) `diff -rq /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir build/e2s18-f/vir > build/e2s18-d2.txt`: differ 0, only-in-base 0, only-in-new 678 (7,476 base files = 3,738 cases, all identical). The same diff against il75's tree (build/e2s17-f) differs only by the five removed cases.
- (e) mutations (table rows Q543-M1, M2, V1 in build/m4.5e2/il/c3-mutations.md; logs build/e2s18-m/):
  - M1, the rule off (`if (false && quantified_clause != nullptr)`): self-test 12 problems = the 12 `e2c4b_rej_quant_callee_*` rejection cases ("got 0: (none)"). With that build, from C, b5a, b5b, b5d, b5f, x15a contract and invariant, x07a, x07w, x02a, x05m, x05a all end in exit 3 (internal error, not a verdict); every one that reaches an application prints the new guard text ("a quantified clause of a callee instantiated at an application whose pointer argument is at an offset reached lowering") at the application line (some also print the older backstops first). b5e exit 0.
  - M2, the guard off with the rule in place (`false &&` in the guard): self-test 4077/717/0 problems, the 4077 files identical to the unmutated build (diff -rq empty); b5a exit 2, x07a exit 2, b5e exit 0: nothing changes.
  - Both restored from build/m4.5e2/il/c7/final and rebuilt; the snapshot is of the restored files.

## 5. C probes after the fix (`build/cerastes verify <file> --std=c23` and `--std=c++20`; exit status; line of the rejection)
Files under build/m4.5e2/audit-C-c/b/ and audit-C-d/x/ (outputs build/e2s18-c/p1.txt, p2.txt):
| file | c23 | c++20 | |
|---|---|---|---|
| b5a (contract) | exit 2, L5 | exit 2, L5 | new text |
| b5b (check, array + 1) | exit 2, L5 | exit 2, L5 | |
| b5d (invariant) | exit 2, L6 | exit 2, L6 | |
| b5f (value use, verified before) | exit 2, L5 and L6 | exit 2, L5 and L6 | two applications, two errors |
| x15a_contract (L7), x15a_inv (L7) | exit 2 | exit 2 | |
| x07a_two_ok (check, L5), x07w (do-once, L6) | exit 2 | exit 2 | |
| x02a_ensures_clause (L6) | exit 2 | exit 2 | clause in the callee's ensures |
| x05a (`&p[1]`, L5), x05m, x05n (global + constant in a check, L6), x05o (static local), x05r (invariant), x05s (do-once), x05t (ensures position), x03a/b/c (`\|\|`, `?:`, second requires), x15f (check) | exit 2 | exit 2 | every one one error at the application line |
| x05u (under a binder) | exit 2 (older `call_in_annotation`) | same | unchanged text |
| x05v (written quantifier) | exit 2 (older forall_shape text) | same | unchanged |
| b5e (bare, contract), x15a_bare | exit 0 verified | exit 0 | positive |
| b5c, x07n, x07x (bare, check/do-once: the older N1 exit 3) | exit 3 "a read the bound variable does not index in a quantifier of a `check` reached lowering" | same | byte-identical to the lane's e2-j42 binary output for all 6 runs (`diff` of full stdout+stderr: "same") |
Mine (build/e2s18-c/): w1_contract.c (`q == p + 1 && minfirst(q, n - 1)`, q a parameter): verified, both modes; w2_check.c (`const int *q = a + 1; mn(q, 3)`, indexed-only clause): verified; w3_noquant_offset.c (callee without a quantified clause at `p + 1` in contract and check): verified, and its wrong twin (check `>= 100`) fails `check` at L3, both modes; n3 (bare, check): verified. V1: v1_range.c, v1_elem.c (C, C++) and v1_enum.cpp print the new texts ("the offset of a range permission atom ..." / "the index of an element permission atom ...", both modes).

## 6. Not done / notes
- The ensures-only callee: the rule rejects it although the lowering does not instantiate the ensures clause (fail closed, per the record's "contract"). If the orchestrator wants it narrower, the scan of `g.ensures_` in check.cpp is the one place.
- The rule rejects any element-address pointer argument, also one the callee never names (`g(p + 1, ...)` where the pointer is only an unused parameter), when the callee holds a quantified clause. Fail closed.
- `p - c` and a variable offset with a quantified callee still draw the older per-argument texts first (the new text is reported only when no per-argument text fired).
- Not run: `check.sh`, `run_tests.py` over tests/. tests/ files that WILL change (found by a heuristic grep of tests/ and doc examples for a `CERASTES_PURE` function whose `requires` holds `cerastes_forall` and an application with `+ c` or `&p[c]`, 19 files, each run once with `build/cerastes verify` for the new text; lists in build/e2s18-testlist.txt and build/e2s18-tests-hit.txt; not a proof that no other file is hit): `tests/memory/ptr_spec_apply_offset_quant.c` (expect: verified; now 7 rejections at L34, 41, 46, 55, 64, 89, 105), `tests/memory/ptr_spec_loop_offset_apply.c` (verified; now 1 rejection at L77), `tests/memory/negative/ptr_spec_apply_offset_quant_check_wrong.c` (2 hits), `ptr_spec_apply_offset_quant_contract_wrong.c` (3), `ptr_spec_apply_offset_quant_caller_wrong.c` (2), `ptr_spec_loop_offset_apply_wrong.c` (1, at L92; its `expect:` rows are verdicts at L40, 52, 65), all `tests/memory/`; `tests/memory/negative/ptr_spec_reject_apply_unindexed_read.c` stays a rejection and still gives `unsupported_expression` at its expected lines L22, L33, L41 (only the message text changed). No doc/ example is hit. The other 12 listed files give no new text.
- The old table rows C-c-X1, X1b, X1c are marked SUPERSEDED, with the rows Q543-* appended.

Token count: about 120k.
