# mutator-a2 report 1: tests of Part A2 (drafts only; nothing written into W/tests or W/doc)
A = S/mutator-a2. Binary: frozen o1 (S/o1-wt/build/env.sh). Runner A/run.sh (memrun, --timeout=600), native A/native.sh
(run_tests.py's native-ok command, gcc-16 and clang-21, both languages). Load 44 to 78 during all runs.

## 1. Result
No must-fail verified. Every row of the 8 drafts (both modes) and of the tutorial pair came out as written, with two changes of mine
described in section 3. Headers parse with run_tests.parse_header; every positive is named by an error twin; native compile clean for all.

## 2. Files (A/drafts/, negative/ under it): the four f1b drafts unchanged, plus four new (8 files, the cap)
| file (forall_struct_old_loop omitted before the suffix) | expect (both modes) | c23 / c++20 s |
|---|---|---|
| (base).c | verified (4 functions), native-ok | 30 / 29 |
| _wrong.c | invariant-preserved L33 L47 L61 L75; invariant-entry L89 | 36 / 33 |
| _reject.c | rejected unsupported_annotation L47 L60 L73 L86 | 0 / 1 |
| _reject_roots.c | rejected unsupported_expression L17 L22 (exactly two) | 0 / 0 |
| _state.c (new) | verified (7 functions), native-ok | 25 / 16 |
| _state_wrong.c (new) | invariant-entry L64 (inner loop) L86 (second loop) L100 (call); postcondition L123 (break) L135 (return); permission L148 (count raised: the framing row alone); uninitialized L163 | 33 / 22 |
| _pairs.c (new) | verified (2 functions), native-ok: p[k+1].y == old(p[k].y) after a shift; old(q[k].y) through a second parameter that agrees at entry, while q's y is cleared | 44 / 37 |
| _pairs_wrong.c (new) | invariant-preserved L30 (shift from the bottom); invariant-entry L43 (no agreement) | 86 / 50 |

## 3. What I changed, and why
- My first _state.c failed (invariant-entry at the second loop's invariant): its first loop did not keep y in its invariant. The tool was
  right; the first loop now has kept_y. In the wrong file the first loops say y == 7 below i and kept above, so the write is the only reason.
- _pairs_wrong.c, timing (question 1982, fails closed; the right category and line, only slow). Over two ranges: the false entry claim with
  `n <= 4` took 251 s, a false "writes the compared member" row 326 s (above the driver's 300 s). The second row is dropped (_wrong.c's
  writes_y already breaks a claim by writing the compared member, over one range); the first is now `n == 1` with q under reads_range (54 s
  alone). Probes and times: A/probe/, A/out/times.txt.

## 4. Tutorial (A/tut/)
- arrays_items_clear.c needed no correction: native clean, both modes verified (18 / 14 s). The tool prints:
  `arrays_items_clear.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)`
- arrays_items_clear_error.c (new; the loop also writes p[i].value = 0): both modes exactly one line, no note:
  `arrays_items_clear_error.c:28: error: invariant-preserved: this loop invariant may not be preserved by an iteration`
  Line 28 holds with its two comment lines; a changed header moves it.

## 5. Carrier for rule (d)'s limit (rules.md (e) (3)): A/carriers/ (plant_old.py, old_dropped.vpr + map, .verdict, two .lint)
| fault | file, planted lines (change) | test that turns red, its `expect:` | before -> after |
|---|---|---|---|
| (3) `old` of a leaf's value read dropped | forall_struct_old_loop_wrong (c23), L465-466 of f_claims_x: `old(T ? R.v_int : 0)` -> `(T ? R.v_int : 0)`; flag lines and framing rows stay | negative/forall_struct_old_loop_wrong.c (claims_x), `invariant-preserved @ L75` | L75 lost (L33 L47 L61 L89 stay): carrier |
Lint: rule (d) is not built, so "lint-clean" is NOT shown. Today's W lint refuses 15 lines of the original and 13 of the planted file, all
with the one text "`old(..)` of a member ... with Part A2 alone"; the two planted lines draw nothing else. Re-run it once (d) stands.

## 6. Not run
run_tests.py itself (the twin paths do not exist in W/tests yet); --check-headers in the tree; mutate.py / viper_mutate.py; the lint
on the new drafts' Viper (kept in A/vpr/). No counsel call. No process of mine left. No `cd`, nothing outside A/ but this report and the state file.
At landing: a tests/README.md mention is for whoever lands them; the doc pair goes to doc/modules/ROOT/examples/tutorial/.

## 7. Landing (after COMMIT 3 IS CUT, 82d0ce86ce)
- The 8 drafts are in W/tests/memory and negative/ (git add -N), byte-identical to A/drafts/. --check-headers: 15186 of 15186 ok, 0 orphans.
  No count pin of scripts/test_run_tests.py counts these files; it was not edited and not run.
- The tutorial pair changed on the orchestrator's word: struct item {int count; int value;}, count_zero, clear_counts, p[i].count = 0.
  Line numbers unchanged (invariant 27 and 28). (A/tut/ holds the earlier bool version.)
- One runner, A/land/run_o2_tests.py (frozen o2, S/frozen/o2/env.sh: differs from S/o2-wt/build/env.sh in CERASTES_ROOT alone), -j 3, the ten files,
  both modes, native-ok: 40 passed, 0 failed, 76 s. Load 5 to 11. Longest verify: _pairs_wrong c23 43.3 s; none over 60 s. A/land/run.log.
- Native compile of both tutorial files: clean (gcc-16, clang-21, both languages). Printed:
  arrays_items_clear.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
  arrays_items_clear_error.c:28: error: invariant-preserved: this loop invariant may not be preserved by an iteration
- Without `&& cerastes_forall(value_kept, p, n)` in the INVARIANT only (A/tut/noinv.c, both modes): one error,
  `error: postcondition: the postcondition of `clear_counts` may not hold` at the function's closing brace (line 33 in the doc file; the probe has one
  header line fewer and says 32), with `note: this is the postcondition` at the ENSURES (line 24 in the doc file; 23 in the probe).

## 8. After LINT A2 FINAL (W/scripts lint_viper.py 6094e5c78656)
- Carrier of section 5: now REFUSED by the lint. No limit. (Section 5's "lint-cleanness not shown" is settled by this.)
- New limit, one `old` of two dropped: `two_reads` added to negative/forall_struct_old_loop_wrong.c (with `zero`, `was_one`), pre-registered
  `invariant-preserved @ L112`; one comment line folded into the Pins line so that L33..L89 keep their lines. Both modes as written. The `old` dropped is the
  one of the `== 1` read (dropping the `>= 0` one's keeps the claim false, so it can carry nothing). Plant lint clean; its Silicon run loses L112 alone:
  a limit with its carrier. Rows in S/carriers-1.md.
- Final run, the ten files, frozen o2 (src/ and include/ of W unchanged against it), -j 2, both modes, native-ok: 40 passed, 0 failed, 236 s,
  20:25 to 20:29 New York, load 68 to 79. Over 60 s: _pairs_wrong.c c23 80.1 s (43.3 s at load 5 to 11 in section 7's run). A/land/run-final.log, .time.
- --check-headers after the edit: see the handback. State: S/mutator-a2-state.md. No process of mine left.

## 9. Three additions before Commit 4 (counsel report 4, points 1, 5, 12)
- New: negative/forall_struct_old_loop_rows_wrong.c (git add -N): `adds` invariant-preserved L51, `raised` permission L65 (pre-registered from
  the framing row, seen so), `writes_kind` (enumeration member) invariant-preserved L78. forall_struct_old_loop_state.c
  gained `keeps_kind` with `enum kind` (8 functions). `raised` writes p[i].x = m, not 0, so that m is used (no set-but-unused warning).
- Both files, frozen o2, both modes, native-ok, -j 2: 12 passed, 0 failed, 51 s, longest 25.3 s, load 68. A/land/run-rows.log.
- Plants (A/carriers/plant_rows.py): old added in `adds` and old rows dropped in `raised` both lint clean (6094e5c78656); each Silicon run loses its
  own line alone. Two limits with their carriers; rows in S/carriers-1.md. (Blank lines in place of the dropped rows are refused by the lint, so the
  lines are deleted and the map renumbered.)
- --check-headers over the tree: A/headers.txt.

## 10. Audit OL blocking 1 (c), (d)
- negative/forall_struct_old_loop_rows_wrong.c gained `swaps` (invariant-preserved L101) and `two_clauses` (permission L115), pre-registered; L51, L65,
  L78 unmoved (the two new header rows are paid for by folding the Pre-registered line into Pins and `KIND_A, KIND_B` onto one line).
- Both modes on frozen o2 (-j 2): 2 passed, 55 s, longest 28.4 s, load 69. --check-headers for the file: ok.
- A/carriers/plant_two_more.py (the auditor's two faults on this text): lint clean; one Silicon run loses L101 and L115 and keeps L51, L65, L78.
  Rows in S/carriers-1.md. The vpr lines cited by the earlier rows of this file did not move.
