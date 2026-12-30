# il-analyst-Q5, report 1 (S19 session 2)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2, W = the worktree.

## Outcome

Part B is in W with points 2 to 6; frozen build `S/frozen/b3` (snapshot `refs/tmp/s19-s2-b3` = 7c267ac7ee7d; `src/` and `include/` in W equal it; env `S/b3-wt/build/env.sh`, keep `b3-wt`).

**STOP for you (one): the regeneration differs in 5 programs, not 2.** Besides `heldgroup_lend_two_cells_lit.c` and its wrong twin also `tests/memory/fnptr_str_static_init.c`, `negative/fnptr_str_static_init_wrong.c`, `negative/fnptr_str_global_vacuity.c` (same cause: a literal held and a call lending two places; Audit A's scan missed them).
What changes: the amounts are now named, in steps (`mn__`) and capped with `amt_j` (items 1 to 3), where the old gap rule wrote them out.
Evidence: `tools/unname.py` applied to all 10 new `.vpr` (with maps) gives the base's text back byte for byte (`s1/base/vpr`); the 5 programs run through Silicon as their expect lines say (22 passed, 0 failed, native-ok included; `S/q5/silicon3.log`).
My recommendation: accept; it is the repair doing what record 0086 item 4's last paragraph says.

## Comparison

`S/b3` (proof.sh, REJ=0, 8 jobs): 20,085 programs written, 0 missing. `python3 S/q5/cmp3.py S/b3/vpr` (`S/q5/cmp.log`): 40,170 files; 176 identical to `c1new`, 39,754 to `a2`, 20 differ (the 5 programs above), 220 only new (tests and the doc example added since), 8 only in a2/c1new (the two tests renamed by 2236). Maps included.
Self-test: 6276 lowering, 2038 rejection cases, 0 problems; the frozen binary's files are identical to the worktree build's (`S/q5/st4` = `S/b3/st`).

## Commands

- `flock W/build/s19/build.lock cmake --build W/build/cmake`; `scripts/format.sh --check`: 192 files conform.
- `S/q5/ptr/` (gen.py, one.sh, table.sh; a2.txt = Part A, b3.txt = now): 28 element shapes by 7 to 9 positions.
- `python3 S/q5/accept.py W/build/cerastes`: tests-b, 132 runs, 0 not as expected (front end only, no Silicon).
- `python3 S/q5/rejcmp.py` (`rejcmp.log`): 172 rejection tests about quantifiers or do-once, a2 against b3, 328 runs.

## Places changed (new tree)

- `src/backend/encode.cpp`: `member_argument_text` 2235 (names do-once); `mark_forall_positions` 38034 (flag `opened`; a `!forall` on the left now gets the position's text); `forall_opened_` 37901; `member_reads_under_binder` 38755 (not in do-once) and `kMemberReadInCodeQuantifierText` below it; `do_once_invariant` 38922; `forall_reads_pointer` 38928; `forall_loop_body_ok` 38957 (texts for do-once); memory-argument text 39756; the refusals in `forall_site_read` 39229 (left of `||`), the position text below it, 39517 (2235), 39528 (`check_clause || do_once_invariant()`).
- `src/vir/check.cpp`: `clause()` 8562; `forall_reads_pointer` 8645; `forall_opened_` 8730 to 8743, 17292; `mark_forall_positions` 8731; left-of-`||` text 8764; `forall_shape` 9151 and 9204 (do-once flag); 9626 to 9645 (three texts and the 2235 refusal); the two calls 10611, 10866.
- `src/vir/lower.cpp`: `unname_gapped_lends` 23180 (at 23205: what is read grows with each name's assignment).
- `include/cerastes.h`: 113 to 117.
- `src/viper/selftest_cases120.inc`: 16 rejection and 6 lowering cases added; the 6 lowering cases pass Silicon (`silicon1.log`, `silicon2.log`).

## What is accepted and what a message says now

- A pointer read (element, pointer member, object or function pointer, `const`, typedef, one level more, member array `w.p`, nested structure member, global array) is refused in every opened position: right of `||` and arms in a loop invariant and a `check`, left of `||` anywhere, do-once. Today's positions accept what they did (inv top, contract right of `||`, function pointers in a `check`).
- **Function pointers:** the base accepts them in a `check` too (VIR types them as integers), and their objects never end, so the reason of 2235 does not reach them; they are refused in the new positions as the briefing says.
- **A plain pointer argument beside the array** (`forall(p, a, n, q)`, `a != q` in the body): loop invariant, `check` and do-once refuse it in every position, on the base and now ("a pointer argument used as a value"). A contract accepts it right of `||` on the base and now, and left of `||` now (the same claim the other way round; no wrong program found that only the position refused). A pointer argument that reads memory (`*pp`) is refused everywhere. Not decided by me; nothing to report as urgent.
- 2235 text: "a quantifier over pointer elements under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` (M8, record 0086 item 8: in the invariant of a `while` or `for` loop it stands as a top-level `&&` conjunct)"; in a contract "... on the left of `||` (... write the plain condition first, `g || cerastes_forall(...)`)" (tried: accepted).
- `!forall || g` (and `==`, `g || !forall`): "in a position other than a conjunct, ... a negated quantifier has no form: claim the negation for one element, written out, as `a[k] < 0` for elements that are not negative". Tried on a `check`, a do-once, a loop invariant and a `requires`: verified (`S/q5/way/one.c`). An application `!f(k, a, n)` does NOT work (the function has no `requires`), so the text does not say that.
- `forall || <second forall, atom, instance>` and a lambda: "on the left of `||` where the right side holds ..., or given a lambda there"; it names no way out.
- do-once: a member quantifier and a member-array or memory argument now say that a do-once invariant is not among the places (tags unchanged but for the new test `forall_reject_do_while_member_and_load.c`, which already expects the new tag).
- Rejection tests, a2 against b3: status or tag differ only in Part B's new tests (exit 3 before, exit 2 now; and the one above); 111 runs differ in text only (M4.8 to M8, the texts above).
- Checker: the two texts that named the opened positions no longer do.

## Point 5

`probes/two-places-literal`: `e19_m9_lit`, `f14_global_lit` verified; `e19_wrong_m9_lit`, `f14_wrong_put2_lit` `permission` at the marked line (`S/q5/two`).

## Open, not run

- Lint: refuses a `forall` under a guard that reads memory (`fqp_check_heap_guard*.vpr`, 3 to 4 problems on the lint as it stood at my run): lint-owner's. Forms: `S/part-b-forms.md`.
- Not run: tests-b through Silicon (test-mutator's), check.sh, run_tests.py as a whole, run_selftests.py, mutants of my own lines. No counsel calls.
- Not mine but seen: `run_contracts` not touched.
