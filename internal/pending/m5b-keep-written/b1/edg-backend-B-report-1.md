# edg-backend-B, report 1: Step 0 of half B (base 9a224d16f2 against tip 27b2162025 on cerastes 96b99e7772)

**Outcome: nothing the base refuses verifies at the tip, and no .vpr changes (so no Silicon run). The tip does fail the expect lines of 9 test files; 8 are half A's, 1 is new.**

- Identical: VIR self-test (11382 files); .vpr and .map (35818); exit and output of all 17909 verified and error runs; 195 other rejected runs; golden and frontend-* tests (1230 passed, 0 failed at both); walker oracle (136 goldens, 0 failed).
- The 62 wrong programs: base accepts 33, tip accepts 0 (58 exit 2; rows 27, 29, 47, 48 exit 3 internal_inconsistency).
- Differ: rejection texts 18 of 6720 (9 diagnostics, 9 message only); walker listing 4 of 25023; raw readings 3 tests of 25023 runs (comparison result still equal).
- Probes (1476 files): 0 newly accepted, 141 newly refused, 132 other diagnostics, 9 exit status, 81 text only; 51 walker listings.

**Stop-list items**
1. NEW, not in half A's lists: tests/memory/negative/const_stat_reject_constant_dropped.cpp reports only terse_static_assert@L169 (compare is 1 now); its 13 unsupported_expression lines vanish. Each unit alone is still refused (L168's by the static assert).
2. reject_constant_dropped_bound_wrong: #175@L36 hides the other lines. Its L60 unit alone (typedef char Row[DIFF]) is EXIT 3 (internal_inconsistency). Probes x1, y1 (A: audit-x m2, m4) are exit 3 too, like rows 27/29/47/48.
3. Lines also gone in converted (L239), mode_query_names (54, 55, 69, 73), mode_query_dropped_bound (13, 14), statement_expression_dropped (19 -> 20): checked for names (each unit) and converted (each line): still refused alone; the other two keep a refusal in the same function.
4. User-visible, intended (0044, Audit M F3): a C `_Generic` that picks an enumerator verified at the pin and is refused at the tip (enk_c11_generic; probes f3/g2, h1, h2). No test of the tree has it.
- Text only: system_pragma_macro_tail_operand_macro.c now gets the back end's refusal (the macro SF_OP), not the driver's (cause 8f77e97627, inferred).

**Files** (under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1): step0/differences.md (every row, with my guess of the fork commit; probe rows' commits are heuristic, for il-analyst), step0/wrong-rows.tsv, step0/probes.tsv, step0/masked*.txt, tools/ (s0.py, step0.sh, cmp0.py, classify.py, isolate.py, probes_cmp.py).
**How:** own base and tip builds (S/base-wt, S/tip-wt, S/frozen/); M4.5e3's base was not used. Readings: raw annotated and erased per run, arguments taken per (mode, options, suffix) group and checked on 258 sample files; the probe driver only for the 3 differing tests.
**Not run:** Silicon; full check; lints; fork suites; run_tests.py on verify tests; proof-c1.sh (re-pointed, not adapted or run). No repository file changed; no commit. Counsel calls: 0 of 3.
**Left:** unit cerastes-kwb-watchdog running (ends by itself; stop: systemctl --user stop cerastes-kwb-watchdog); S is 15 GB (two worktrees under it, kept for Commit 1's proof). The tools grep has one hit: step0.sh's input path internal/pending/m5b/p1/probes. Processes of frozen/dev9 running under S are not mine.
