# lint-owner-1 state (M4.5e2 session 1), 17:30 UTC
Files held: scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/**, scripts/lint_mutate.py, scripts/lintcmp.py. NO edit made yet.
Report 1 WRITTEN: build/m4.5e2/lint-owner-report-1.md (reference + first reading of il-analyst's drafts). Handed back to the orchestrator.
## Lane lint (~/cerastes-e1e2/lint, at b9a35f5c, git status clean; only untracked build/ files added)
- build/e2-base/{regen,vir}: copy of the baseline (7643 + 3644 .vpr, with .map)
- build/e2-ref/ref.{0,1}.*: reference outputs (all empty: 0 problem lines over 11,287 files)
- build/lint-base-b9a35f5c/{scripts,internal/decisions}: frozen BASE lint for lintcmp --base (survives a ship)
- build/lint-owner/read_fixtures.py (copy of build/m4.5e2/lint-owner/): lints hand fixtures with synthetic maps
- build/fx, fx_b, fx_cd: il-analyst's S51 drafts (39 files); checksums build/m4.5e2/lint-owner/s51-drafts.sha1; raw/quiet outputs build/fx-raw.txt, build/fx-q.txt
## Facts
- Lint self-tests at base: test_lint_viper 1482 OK (146 s), test_lint_mutate 33 OK, test_lintcmp 12 OK.
- No lint rule keyed on the `permission` row text (Flips P); map-keyed rules: not_invalidating mark, loop-leak row, forperm leak category, pure fn entries, marked-row reason.
## Next (Task 2, only when the orchestrator names lowering snapshot refs and the end-to-end probe's .vpr)
1. ship snapshot to lane lint (refs/tmp/e2-<role><nn>, new name), `git status --short` empty.
2. lintcmp --base build/lint-base-b9a35f5c --new . over the snapshot's self-test output + probes' Viper; read the problem lines.
3. Rules only from real text; twins in scripts/test_lint_viper.py; lintcmp; lint_mutate (--base frozen); report 2. Never loosen amount/guard/kept-flag/offset-zero rules.
4. Re-run read_fixtures on the landed tests/viper-smoke/memory/s51_*.vpr and diff against the drafts' sha1.
## 18:45 UTC Task 2 (Part A): report 2 written (build/m4.5e2/lint-owner-report-2.md)
- Lint unchanged; nothing to admit (e2-il07 vir 3674 + e2-a01 13 real files: 0 problems). Added class PartAPointerArithmeticTests (8 tests OK) + scripts/testdata/part_a (18 files). Lane snapshot refs/tmp/e2-lint05 shipped in lane lint (on e2-il07).
- PENDING: (1) Flips P check on the final A5 snapshot (e2-il10 expected, not e2-il08): self-test .vpr byte-identical, maps differ only in the clause, lintcmp; (2) update scripts/testdata/lint_step/*.vpr.map message text from real cerastes verify output (sources in lane lint build/audit-L3/pe, audit-A1/lintsrc, e1e2e-lint3/probes; h3c.c missing); (3) Part B text when a B snapshot lands; (4) optional body-row rule for p - q rows if the orchestrator asks. Run full test_lint_viper.py at preflight (not re-run after my additions).
J1 COPIED 19:19 UTC: lane lint build/e2-j1/{e2-j1-regen,e2-j1-vir} (cp -a from lane work; removed my e2-base, e2-il07-vir, fx*, e2-a01, e2a-new)
## 19:35 UTC Task 3 (Part A joined proof, e2-j1): report 3 written (build/m4.5e2/lint-owner-report-3.md)
- lintcmp over e2-j1 regen (7696): 0 lines; vir (3695): 3 lines in base AND new = the three e2a_a2c_copy_* cases (slot root with `-`/nested base, ELEMENT_SLOT_RHS_RE); test_lint_viper 1490 OK. Plain lint over regen NOT obtained.
- BOX: at ~19:27 UTC ~/cerastes-e1e2/{edg,work,audit} dirs and lane lint's build/ vanished (not by me). Lane lint = checkout of e2-j1, no build/, no J1 copy, no frozen base lint (restore: git archive b9a35f5c scripts internal/decisions).
- Waiting for the orchestrator: options (a)/(b) for the 3 cases; rebuild/regen for the plain-lint run, Flips P (e2-il12), lint_step map update.
19:40 UTC: orchestrator: owner's cleanup deleted the lanes; edg-backend-2 rebuilds. No box run of mine going. On "LINT LANE READY" (at e2-j1): regen_vpr.py + VIR self-test in my lane (6 jobs), recreate frozen base lint (git archive b9a35f5c scripts internal/decisions -> build/lint-base-b9a35f5c), redo Task 3 (lintcmp both corpora, plain lint over regen, test_lint_viper).
## 19:55 UTC: which C program reaches the refused copy shape (READ from src/backend/encode.cpp ~23340-23530 `stable`/whole-structure copy and src/vir/lower.cpp `copy_relation` ~7283; NOT run)
- Refused by the lint: the SOURCE slot of a guarded array-member copy (ArrayCopy under `if (t_d != t_s)`) when the source slot local is `t := loc(block_of(Y), offset_of(Y) - k)` (Sub) or has a nested-`loc` base. The DESTINATION by a difference (`e2a_a2c_copy_destination_by_difference`) lints clean; only the source is judged (3 refused: source_by_difference, ..._wrong_fail, copy_two_sums_one_element).
- The nested base is VIR-only: the encoder's `stable()` evaluates any element base that is not a constant, an `AddrOf`, or a non-address-taken Local into a `copy_base` temporary (a Local), so `*((p + 1) - 1)` reaches the lowering as `Sub(copy_base, 1)` with a Local base. The `-` sign is what a C program reaches.
- C programs that reach it (accepted by check as written, by reading; nothing in the 7,696-file regeneration does): a whole-structure copy `*d = *s` or `d[i] = *s` of a structure that has an ARRAY member of scalars (record 0063 item 13), with the SOURCE spelled `*(q - k)` (or `q[-k]` not: that is a Subscript `+ (-k)`, not read), q a pointer local or parameter (not address-taken) or a named/static array of such structures decayed (`*(v - 0)`). Needs the function to hold permission at the source slot: a contract atom cannot name `q - k` until Part C (so a parameter q gets no permission for q[-1]); so in practice only a LOCAL (or global) array of such structures: e.g. `struct P { int n; int a[3]; }; void f(void) { struct P v[2] = {0}; struct P *p = &v[1]; v[1] = *(p - 1); }` (also with `*p = *(p - 1)`, in C and C++). Fail closed (lint refuses, check.sh fails if a test holds it); no test does.
- Rejecting upstream would take: the encoder's whole-structure copy (`stable`, when a source/destination `root` is an ElemAddr with `elem_form == Sub` and the structure has an array leaf) a `reject(Diag::unsupported_expression, ...)`, or the lowering's `copy_relation` Maybe branch for a Sub element.
20:05 UTC: LINT LANE READY at e2-j1; frozen base lint recreated (build/lint-base-b9a35f5c, md5 ok). Waiting for e2-j2 (Task 3 again: regen+vir in own lane or from work, lintcmp, plain lint with MANIFEST, test_lint_viper; report 4). Do NOT regenerate e2-j1.
J2 COPIED 20:07 UTC: lane lint build/e2-j2/{e2-j2-regen,e2-j2-vir} (cp -a from lane work)
20:25 UTC: Task 3 on e2-j2 DONE: report 4 build/m4.5e2/lint-owner-report-4.md (lintcmp 0/0 over 7708+3695, plain lint clean both, test_lint_viper 1490 OK). Pending: Flips P check + lint_step map update (flip snapshot to be named), Part B text.
FP1 COPIED 20:21 UTC: lane lint build/e2-fp1/{e2-fp1-regen,e2-fp1-vir}; removed build/e2-j2
21:30 UTC: Task 4 Flips P DONE: report 5. lintcmp 0/0 over fp1 7708+3698; plain lint clean; test_lint_viper 1490 OK; testdata maps: lint_step 1 line (real_garr_calls), part_a 2 lines. Other dirs untouched (20 verified matches possible). Pending: Part B (e2-jb1).
JB1 COPIED 20:38 UTC: lane lint build/e2-jb1/{e2-jb1-regen,e2-jb1-vir}
22:10 UTC: Task 5 Part B (jb1) DONE: report 6. lintcmp 0/0 over 7746+3725; plain lint: only MANIFEST-missing ptr_step_owning_member x2; test_lint_viper 1490 OK. Flips P testdata change set 21 lines/6 files (18 part_d/e applied).
22:40 UTC: Task 6 DONE: report 7 (5 part_a maps -> e2-il18 text, 23 lines; test_lint_viper 1490 OK). Waiting for e2-jb2 (final Part B lint).
JB2 COPIED 21:42 UTC
22:25 UTC: Task 7 DONE: report 8 (jb2: lintcmp 0/0 over 7784+3725; plain lint clean; test_lint_viper 1490 OK). Nothing pending except optional items.
23:50 UTC: Task 9 DONE: report 9 (24 t19 files clean, run 20261202T234137Z-bf2a13df; lintcmp 0/0). copy_cond clean because base local v_copy_base__4 := t__9 is opaque (S9 admission, q484).
