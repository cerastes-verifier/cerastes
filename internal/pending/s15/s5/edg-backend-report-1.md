# edg-backend report 1 (S15 session 5, briefing 1: Step 0 and the proof of Part P's landing)
**Outcome: the baseline of 9a8af61c23 is complete, and Part P's proof on snapshot c7 (289cc3bbaa) stands as expected.** Nothing was changed outside $S. No decision needed.

## Step 0
- `$S/tools/` (README there) and `tools/READY` 16:24Z; `grep -rn 's15/s[34]\|s15-s[34]' $S/tools` empty [R]. Watchdog pid 787933 (setsid, 50400 s from 16:24Z): LEFT RUNNING for the session [R: tools/watchdog.log].
- `$S/BUILD-READY`: bootstrap.sh --build-only of base + Part P, exit 0, 16:24-16:28Z, sha256 there; `git submodule status`: three lines, each starting with a space [R].

## Baseline (frozen/base, checkout base-wt: keep both) [R: base/]
- Self-test `base/st`: 5,947 lowering, 1,906 rejection cases, 0 problems (the joined tree's counts).
- Regeneration `base/vpr`: 18,836 expected, 18,836 written, 0 missing.
- Refusals `base/rej-out` (7,110 runs, raw) and `base/rejections.txt` (10,326 lines, 0 mismatches with the headers).

## Proof of c7 ($S/C7-PROOF) [R]
- Viper: 37,672 base files compared, 0 differ, 0 missing; 210 files only in c7 (105 runs of new tests and doc examples).
- Self-test: 11,894 base files the same; 48 new (24 cases); 5,971 / 1,915, 0 problems.
- Refusals: tags and lines of 7,106 shared runs unchanged; only-base 4 = question 1540's two pins x 2 modes; only-c7 67 = new const_ptr_init_* tests; texts differ in 4 = const_array_reject_struct_member_init.c and const_stat_struct_reject_static_init.c x 2 modes.
- Not run: Silicon (no verdicts in this proof); walker goldens; lint.

## Deviations from the briefing
- The `rejections.py` step was stopped on purpose (base/steps.txt rc=143, base/NOTE): it makes the same runs as the raw capture. The record is derived from the raw outputs by `tools/rejrecord.py` with rejections.py's own evaluate()/render(). The capture reads in text mode, so a run it cannot parse (the lone-CR test) is run again with rejections.py's execute().
- c7's first regeneration (6 jobs) was slow under load; a second run over the end of the list (10 jobs) covered it (600 files written twice, all equal); the first was then stopped (c7/steps.txt has no `regen` line; c7-wt/c7-logs hold the logs).
- Refusal runs: 8 jobs each on your word; at load 155 c7's was stopped and resumed (load fell to 100-128 before it was resumed).
- `$S/audit-l2/regen` runs from c7-wt with frozen/c7: not mine, not touched.

## Counsel calls
None.

## For the next agent
`tools/proof.sh` takes regeneration jobs; its rejection runs take VJ (default 2). The faster path used here: `REJ=0 tools/proof.sh ...`, then `tools/rej8.sh <name> <jobs>` (needs $S/<name>-wt), then `tools/cmprefusals.py base <name>`; `tools/cmpreg.py base/vpr <name>/vpr` and `base/st <name>/st`.
