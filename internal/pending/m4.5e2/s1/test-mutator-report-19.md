# test-mutator report 19 (Task 18 of the coordinator: release of finding 3's pins, B2's pairs, k01), 2026-12-02
Build: lane work, refs/tmp/e2-jb2 (400b509811), 32 jobs. 12 new files (6 positives in tests/memory/, 6 twins in tests/memory/negative/), every row registered in the headers before the run, from the auditors' sources (first comment line dropped, header added, both modes; the `int a[3] = {0, 0, 0};` of the B2 sources became `[[maybe_unused]] int a[3] = ...` on the same line, because the front end's warning #550-D (set but never used) is an unlisted warning and the harness requires the warning multiset to match; no line moved).
`--check-headers tests/memory`: 3433 of 3433 ok. Positives compile clean under clang -Wall -Wextra -Werror (Mac, -fsyntax-only) in both modes, and `native-ok` passed on the box for all six.
Harness note: a first run of a copy of the files in a scratch directory (build/e2-t19a) gave "bad header: dangling twin" for the four twins (their `twin:` path is the repo path, absent from the lane's tree: not a test result); I put the files at their real paths in the lane (untracked), ran there, and removed them; lane `git status --short` is empty again (0 lines).

| New file | Modes | Rows (registered) | Result |
|---|---|---|---|
| ptr_step_owner_alias.c | both | `verified`, `native-ok` (o_alias.c x2, x3, x4) | PASS 14.1 s |
| negative/ptr_step_owner_alias_wrong.c | both | `permission @ L23` (x5, the closing brace), `invalid-free @ L35` (x9, the `free(s.q)`), `leak @ L49` (x10, the return) | PASS 13.3 s |
| ptr_step_main_alias_loop.c (cm3_ok) | both | `verified`, `native-ok` | PASS 40.4 s |
| negative/ptr_step_main_alias_loop_wrong.c (cm3_wrong) | both | `leak @ L41` (main's closing brace) | PASS 44.4 s |
| ptr_step_main_null_loop.c (mn_null_ok) | both | `verified`, `native-ok` | PASS 34.6 s |
| negative/ptr_step_main_null_loop_wrong.c (mn_null_wrong) | both | `permission @ L30` (the loop's closing brace, "the loop needs owning global g to point to a block the function holds, or to be null") | PASS 25.8 s |
| ptr_arith_copy_cond.c (k01_cond) | both | `verified`, `native-ok` | PASS 55.5 s |
| negative/ptr_arith_copy_cond_wrong.c (k01b_cond_bad) | both | `postcondition @ L16` (the return) | PASS 56.5 s |
| ptr_step_global_alias_loop.c (cg3_ok) | both | `verified`, `native-ok` | PASS **79.4 s** (alone) |
| negative/ptr_step_global_alias_loop_wrong.c (cg3_wrong) | both | `permission @ L42` (the final `return 0;`) | PASS **82.0 s** (alone, rerun) |
| ptr_step_member_alias_loop.c (md_ok) | both | `verified`, `native-ok` | PASS 43.6 s (alone) |
| negative/ptr_step_member_alias_loop_wrong.c (md_wrong) | both | `permission @ L36` (the loop's closing brace) | PASS 42.6 s (alone) |

Times are one file's wall time (both modes, native-ok included) in its own `scripts/run_tests.py` invocation: the first eight files ran together in one invocation (so they shared the 32 jobs; the copy_cond pair's 55 and 56 s are that sharing, 24 s in B2's single runs), the cg3 pair and the md pair each ran ALONE in their own invocation. **Over 60 s: only cg3's pair (79.4 s and 82.0 s), both under 120 s, so both pairs are KEPT** (nothing listed out). None over 120 s. No exit 3.

## Question-160 correction (one, a new file; row only)
negative/ptr_step_global_alias_loop_wrong.c: registered `permission @ L43` (the closing brace), the run gave `permission @ L42` (the function's final `return 0;`; the auditor's L38 is that line in its numbering, I mapped it one line late). Row and the Pins' wording corrected, rerun once (alone): PASS 82.0 s. Nothing else needed a correction; no existing test touched.

## Kept Viper for the lint owner
build/vpr of the harness holds only the last run's files, so I regenerated every new file's `.vpr` and `.map` with `scripts/regen_vpr.py --only` on this build (it runs the same driver with --keep-vpr and no Silicon; the files are what `cerastes verify --keep-vpr` keeps): **24 files expected, 24 written, 0 missing**. Lane work: `~/cerastes-e1e2/work/build/e2-t19-vpr/` (50 files with MANIFEST and the lock), and a local copy in build/m4.5e2/t19-vpr/. Layout `tests/memory/{negative/,}<file>.<mode>.vpr` and `.vpr.map`. (The harness's own copies of the cg3_wrong rerun are in the lane's build/vpr.)

## Not included, as told
k02 (the comma source; its Viper is lint-refused: listed for S9). Nothing else held.
Outputs: build/m4.5e2/t19a/out.txt (the dangling-twin run), t19r/outa.txt, outb.txt (the first cg3 run), outb2.txt (rerun), outc.txt.
