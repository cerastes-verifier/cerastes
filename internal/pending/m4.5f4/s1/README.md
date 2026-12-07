# M4.5f4 session 1 (2026-12-07): details behind the status entry

The status entry (`internal/status.md`, "M4.5f4, session 1") is the summary; this file holds the details. The
orchestrator's full log was `build/m4.5f4/s1/orchestrator-state.md` (git-ignored; kept in the worktree for
session 2, see the handoff).

## Commits

| Commit | What | Audit |
|---|---|---|
| `61b20ca2` Step 0 | record 0071 filed (P89 and S58 in its facts table; question 563); P89's chapter in `internal/il-inventory.md` | the advisor (checkpoint after P89 and S58) |
| `c4c71f7e` T | Silicon's `--exhaleMode=2` for Viper files that declare a predicate (driver, `run_tests.py`, `viper_mutate.py`); record 0070's two-chunk limit lifted; S58's 24 fixtures filed | Audit T (no blocking; F1, N1, N2, N4, N5 fixed; the fix diff re-read inside Audit A, check 8) |
| `5a779e7e` 1a | A1: the VIR's `inserted` flag and list-predicate kind; a loud branch at every survey site | Audit A1 (no blocking; its should-fix items taken in A2/A3) |
| Commit 1 | A2, A3, the lift, the tests, the lint, the pages (F1, F2) | Audit A (no blocking), Audit AL (two blocking, fixed), re-reads A-2 and A-3 (no blocking) |

## Deviations (each in the orchestrator's log with its time)

- **D1** S58 (e)(ii)'s harness ran at `-j 6` (the test-mutator's idle share lent to the il-analyst).
- **D2** S58 (e)'s spike: a java wrapper plus an out-of-tree driver build under `build/m4.5f4/s1/spike-e/`; no
  tracked file changed (the wrapper is kept here as `s58/spike-e-java-wrap.sh`).
- **D3** During Part T the edg-backend had 4 runs (the il-analyst's 3 lent while it only read).
- **D4** A1's site map and the lint-owner's Part A rules ran beside Part T (disjoint files); A1's edits waited for
  Part T's test runs.
- **D5** Part T's VIR self-test through Silicon covered the 76 predicate files only (the full 4,242 projected 2.5 h);
  a file without a predicate keeps its command line byte for byte (unit test and identical regeneration).
- **D6** Part T's tests: `pred_two_chunks_fold_nested.c` expects two user errors (the store of the unheld pointer is a
  genuine `lifetime` error first); `pred_two_chunks_alias.c` does not discriminate (the ternary splits into two
  paths), so `pred_two_chunks_disjunct.c` was added as the positive that needs the option.
- **D7** Audit T's fix diff (scripts and tests only) was committed before its re-read; the re-read ran inside Audit A
  (check 8: holds, one nit).
- **D8** The planning's suspected `close_source` defect (a written clause on a non-list owning sibling dropped the
  list instance) is refused at the atom, M4.8, instead of being pinned as a silent weakening; `check.cpp` refuses
  any site over a list-holding pointee without its instance.
- **D9** The mutation lane ran beside Audit A; the auditors probed one run at a time (the owner's rule: no probe
  batch beside a `run_tests.py` or `viper_mutate.py` run).

## Audits and what was done with each finding

- **Audit T** (`audits/auditor-report-T1.md`): no blocking. F1 (the Silicon gate's decorator moved onto the new test
  class) fixed; F2 (two expected errors) recorded; N1, N2, N4, N5 fixed; N3 (no shared test of the driver's and the
  harness's key) and N6 (the mutation tools' runs were not in S58 (e)(ii)) carried (handoff).
- **Audit A1** (`audits/auditor-report-A1-1.md`): no blocking; SF1 to SF4 and N1 to N3, N5, N6, N8 taken in A2/A3.
- **Audit A** (`audits/auditor-report-A-1.md`, 90 minutes, ~50 probes, no wrong verification): SF1 (separation rows
  before the fold on demand), SF2 (a marked list leaf), SF3 (a non-list owning sibling), SF4 (a predicate loop in a
  list program: refused naming Part C), SF5 (value-rule tests) and N1 to N3, N5 to N7 taken; N4, N8 noted.
- **Audit AL** (`audits/auditor-report-AL-1.md`): **two blocking** lint admissions, B1 (a leaf snapshot's position was
  not read) and B2 (two snapshots over one leaf), both shown by hand-edited Viper of a must-fail test that lints
  clean and verifies (cerastes's own output never has either form); fixed by the return-tail rule; SF1 to SF5, N1,
  N2 taken; N3 noted; N4 = Audit A's SF4.
- **Re-read A-2** (`audits/auditor-report-A-2.md`): no blocking; B1 and B2 closed. S1 (the marked-leaf refusal
  depended on declaration order) fixed by a second refusal in `close_source`; S2 (an unset leaf also fails its
  separation row) accepted and recorded; **S3 not taken** (the lint refuses the encoder's output for a `return`
  inside an ordinary loop of a function whose `ensures` hands back a list; no such test exists; Part C's loop lint
  rules close it); **S4 not taken** (no C test of the Part C refusal: the record's "Inside the row" rule gives such
  refusals no pin); nits N1, N2 done, N3 (a fold message's wording) to Part B.
- **Re-read A-3** (`audits/auditor-report-A-3.md`): no blocking; SF1 (pin the new refusal) and SF2 (record the
  order-dependent limit, pin the accepted side) taken.
- **The null fold's first guard** (found by the advisor from a test the test-mutator had dropped, confirmed by the
  il-analyst, report 9): its last conjunct `perm(P(null)) < write` let one null instance serve two hand-overs at one
  call, so `both(s, n)` over an empty stack and a node failed or not by the order of its sites; the conjunct was
  removed before Commit 1 (record 0071 item 8; tests `own_list_call_requires_next_null*.c`,
  `own_list_call_two_null_folds.c`).
- **Re-read A-4** (`audits/auditor-report-A-4.md`): no blocking; two null folds at one call or return hide nothing (13
  adversarial probes); its should-fix items (a positive that separates the two guards; the headers of four corrected
  tests) and nits taken in the tests' text.

## First-run corrections of new tests (question 160)

All in new tests; no `expect:` line of an existing test changed (F1 retired `reject_owning_field_recursive.c`; F2
changed only `reject_owning_field_mutual.c`'s `Pins:` line). Test-mutator reports 6, 7, 9 and 10 give each with its
run's output:
- `own_list_is_empty.c`, `negative/own_list_is_empty_main_inverted.c`: `if (stack_is_empty(s))` is refused (calls
  of such a function stand alone, record 0071 item 4); the program assigns first; the error moves one line.
- `negative/own_list_reject_tree.c`: one error, at the second owning member (item 1).
- `negative/own_list_reject_marker_with_site.c`: both clauses that hold the site (item 4, "at the atom").
- `negative/own_list_contract_reads_below_head.c`: `permission` at the read and a `postcondition` at the end.
- `negative/own_list_push_next_unset.c`: `uninitialized`, `permission` and `leak` at one line.
- `negative/own_list_reject_cycle_by_value.c`: at the owning field the reader meets first (L11).
- `negative/own_list_store_offset.c`: 0064 item 2's rejection of `n + 1` (item 7's offset conjunct has no C route;
  `tests/viper-smoke/memory/s58_value_rule_offset_fail.vpr` holds it).
- `negative/own_list_store_unheld.c`: `permission` and `lifetime` (`cerastes_live(m)` is refused beside a list).
- `own_list_node_reader.c`: `node_value`'s `ensures` gained the frame `n->next == cerastes_old(n->next)`;
  `stack_probe` rewritten as a correct program; `negative/own_list_node_reader_list_moved.c` ends with `abort()`.
- `negative/own_list_create_next_unset.c` (`leak` removed: item 12's exemption), `own_list_create_head_unset.c`,
  `own_list_store_through_alias.c`, `pred_two_chunks_alias_unheld.c` (the separation row or `lifetime` added):
  confirmed by the orchestrator (record 0071 item 4 as amended).

## Mutation evidence (an expectation correction)

The plan expected every new check row killed by a must-fail test. `viper_mutate.py` on the Viper after Audit A's
fixes (c23, the 38 must-fail `own_list_*` tests and one `pred_two_chunks_*`): 1,263 mutants, 80 killed; of 109
(class, row) groups, 22 were new and unkilled. Two were then killed by `own_list_post_head_not_null.c`; for the other
20 the test-mutator gives an argument each (report 9, section 3): the offset conjunct has no C route (its Viper
fixture fails); a cell's permission and the next block's liveness leave only with the token on `free`, whose row
fails first at the same line; `block_of(res->head) != block_of(res)` has no C route (a pointer cast between
structures is refused); the held row after a fold on demand cannot fail alone; the two-site leak rows (twins written,
`own_list_leak_two_sites_block.c` and `_list.c`, their kill not measured); an ordinary `requires` conjunct beside two
sites; the well-formedness row of a read below the head is premise-insensitive. The run was not repeated after the
null fold's conjunct was removed (that change removes one conjunct of one guard; no other row moved).
`s58/value_rule_offset_mutant_verifies.vpr` is the offset conjunct's mutant, which Silicon verifies (the fixture
`tests/viper-smoke/memory/s58_value_rule_offset_fail.vpr` holds the unmutated row, which fails).

## Files kept and removed

`s58/` holds the spike's generators and runners; `s58/e2-set.txt` lists (e)(ii)'s predicate files by their paths in
the Step 0 baseline `build/m4.5f4/s1/base/`, which was deleted at the close: to rerun (e)(ii), regenerate the
baseline at `66e2201a` (`scripts/regen_vpr.py` and the VIR self-test, as the plan's Step 0 does). Other paths under
`build/m4.5f4/s1/` that tests, fixtures and audit reports cite as their provenance were scratch and are deleted
(`fa/`, `fb/`, `t/`, `c1/`, `s1fix/`, `spike-e/`, `lint-owner-a/`, `base/`): the null fold's probes `fa/diag/A.c`,
`As.c` and `B.c` were filed as the three tests that cite them (`own_list_call_requires_next_null.c`, `_swapped.c`,
`own_list_call_stack_and_node_both_empty.c`), and `fa/offset/off_mut.vpr` is `s58/value_rule_offset_mutant_verifies.vpr`
here. What stays on this workstation is listed in the handoff's §1.
