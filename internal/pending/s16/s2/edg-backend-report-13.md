# edg-backend report 13 (S16 session 2; agent edg-backend-6): Merge M's proof, and the box prepared

**Outcome: Merge M holds [R].** At 4a2a19c0 the merged binaries emit session 1's joined Viper for every test whose source M4.6 did not
edit. 14 entries of abc1 are not "there and identical" (6 differ, 8 absent); all 14 come from M4.6's edits of those tests (section 3), none
from the compiler. Self-test identical, rejections identical, lint 0 refused. The box lane is bootstrapped; check.sh is NOT started.
No Silicon run (the regeneration kills Silicon at once through the hook). No repository file edited.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16, S2 = W/build/s16/s2, O = S2/edg-backend-6, A = W/build/s16/s1/edg-backend-4/abc1.
"Paths normalized" means /home/mborland/ -> /home/matt/ (and, in raw rejection texts, session 1's lane-c worktree -> W and the program's
path in the command line ignored).

## 1. Freeze [R]
`flock W/build/s16/build.lock cmake --build W/build/cmake`: "ninja: no work to do." (a `-n` dry run before it lists steps; that is the
dry run's treatment of the glob check, the real build did nothing and left the three mtimes). S2/frozen/m: cerastes, cerastes-fe,
cerastes-vir-selftest, SHA256SUMS, README; 01:55:45Z. Re-checked at the end: OK, and W/build's three are still the same bytes.

## 2. Self-test [R]
4890 lowering cases, 1418 rejection cases, 0 problems. 9780 files, `diff -rq` against A/st: 0 differences.

## 3. Regeneration [R]
`regen_vpr.py -j 5`: files expected 13074, written 13074, missing 0 (488 s). vprdiff (HEAD's) against A/vpr, paths normalized
(O/vprdiff.txt): 13082 entries, 12988 in both, **12982 identical, 6 differ; 8 only in abc1; 86 only new.** Un-normalized
(O/vprdiff-raw.txt) the 3755 .map files that name a /home path differ too; no .vpr holds a path.

**Differ (6 entries, 3 tests under tests/long/memory, both modes):** merge_sort_array.c, negative/merge_sort_array_flip.c,
negative/merge_sort_array_wrong.c. M4.6 renamed `mergesort` -> `merge_sort` (e11f7819, question 682). The .vpr are identical after the
rename; in the maps the only other change is column +1 on the two recursive-call lines (O/mapcmp.py).

**Only in abc1 (8 entries, 4 tests, all under tests/memory):**
- Now refused (4): lit_has_paste_not_a_file_query.c and negative/..._wrong.c, `rejected cerastes-config_macro_read @ L9, L15`,
  re-expected by M4.6 session 10 (question 673, the owner's answer (a)). Not S16's tests (first added by 9453aa23, question 647).
- Moved to tests/long/memory/negative (4), Viper exists there: insertion_sort_array_wrong.c (identical after the path);
  heldgroup_lend_strcpy_into_range_param_wrong.c (M4.6 also reads the byte into `const char c`: the .vpr differs by exactly
  `var v_c__2`, its assignment and the assert naming it, both modes; the map, after the line shift, by one entry's column).

**Only new (86 entries, O/only-new.txt), none unexplained:**
- Commit 2m (4): tests/memory/heap_loop_null_root_receiver_cell_place.c and negative/..._wrong.c.
- The moved two (4).
- M4.6's new accepted tests (78 entries, all files the merge adds): tests/scalar/config_*.c and source_*.{c,cpp},
  tests/annotations/{config_own_macro_cpp.cpp, pp_va_opt_comma.c, negative/pp_va_opt_comma_precondition.c, source_*},
  doc/modules/ROOT/examples/verifying/config_macro_fixed.c.

## 4. Rejections [R]
`rejections.py`: 5063 runs, 7221 lines, 0 MISMATCH lines in the log. It exits 1 against the raw abc1 record (the added lines, and
string_reject_fortified.c [c23] shown "changed" for the home directory only). Against the normalized record: **0 of the 6873 lines
missing or changed; 348 added**, from 181 files: 180 the merge adds and lit_has_paste_not_a_file_query_wrong.c (section 3). Tags:
ambiguous_source_text 200, config_macro_read 128, preprocessor_scan_incomplete 14, preprocessor_state_change 4, exp_identifier 2
(config_read_linux_identifier.c, a new test). `rejtexts.py`: 5063 runs; **the 4731 runs both have: 0 differ** (O/rejtextcmp.py);
332 new; none lost.

## 5. Lint [R]
The 86 .vpr not in abc1 (O/lint-files.lst): `lint_viper: 86 files clean`, with W/scripts/lint_viper.py (no diff against HEAD, nor
internal/decisions), CERASTES_JOBS=1. A first run from a copy of HEAD's scripts/ alone said "154 problems in 86 files" (axiom lines):
that copy had no internal/decisions, which the lint reads. The self-test's files were not linted (step 2 found no difference).

## 6. The box [R]
Before anything (01:56Z): load 0.54, 241 GB available, df 400G free (52%), zombies 0 (ours 0); containers runner,
cerastes-vlibc-shim, cerastes-vlibc-shim-ref, fedora (not ours); no cerastes check, no EDG suite.
Tools: S2/tools/{box.sh, box_remote.sh, box_pair_times.py}, read whole; changes against session 1's: S -> S2, REF
refs/tmp/s16-s2-box, BUNDLE under O; shellcheck clean. The lane takes its submodules from GitHub (no reference repository is used);
the EDG pin f6ef17b29e is on the pushed `cerastes` (c7c4769bca).
- `box.sh lane 4a2a19c0` (done 01:58:28Z): ~/cerastes-s16/base, clean, pins f6ef17b29e, 6b540aa45e (silver f02e701), 3e4d20f.
- `box.sh build 4a2a19c0 m` (exit 0, 02:01:56Z): full bootstrap (a new lane has no build/env.sh), CERASTES_JOBS=48; binaries in
  build/s16/frozen/m, COMMIT 4a2a19c0; log build/s16/boot-m.log.
- Container s16-check: `--init` (Init true), --memory 170g. **Left running on purpose** (only `sleep infinity`) for the full check.
  At 02:09:50Z: zombies 0, 344G used (487G free), load 15.9: about 30 `drone-*` CI containers had started (others'), s16-check up.

**To start the full check:** `S2/tools/box.sh check <final commit>` (fetches the commit, `bootstrap.sh --build-only`,
`CERASTES_LONG=1 scripts/check.sh`, detached; jobs 48 between 21:00 and 05:00 UTC, else 24); then `box.sh poll`.
**Cleanup later:** `box.sh cleanup row` (container, lane, bundles, W's refs/tmp/s16-s2-box, which exists now).

## Deviation
TREE-FREE was written at 02:09:11Z, after the regeneration AND after rejections.py and rejtexts.py, not at the regeneration's end
(02:05Z): the two read tests/ too. git status at that moment (O/tree-status-at-tree-free.txt): only internal/ files (not mine).

## Processes
None of mine is running locally. At most 5 verifier runs at a time.
