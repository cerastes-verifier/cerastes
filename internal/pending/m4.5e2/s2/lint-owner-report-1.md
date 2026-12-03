# lint-owner report 1 (M4.5e2 session 2, Step 0 / Task 1), 2026-12-03 15:00 UTC

No file of mine is changed. `scripts/lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 (ran `md5sum` in the worktree and in lane
lint): Part W's lint, byte for byte. Lane lint (`~/cerastes-e1e2/lint`) is at ac8e9027, `git status --short` empty at the start;
the only things I added there are untracked files under `build/`.

## The reference (ran, lane lint, 6 jobs, load 21 to 47 on the box)
- Baseline: "BASELINE READY" and "LANE lint READY" were both in `build/m4.5e2/edg-backend-state.md` before I ran anything.
  I copied the base lane's `build/e2s2-base` inside the box (`cp -a`) to the lane's `build/e2s2-lintref/base/`:
  regen 7,808 `.vpr` (+ `.map`, MANIFEST), run 20261203T144943Z-495c38d7; vir 3,725 `.vpr`.
- `python3 scripts/lintcmp.py --base . --jobs 6 --out build/e2s2-lintref/ref build/e2s2-lintref/base/regen build/e2s2-lintref/base/vir`
  (74 s): regen 7,808 files, 0 problem lines; vir 3,725 files, 0 problem lines; **TOTAL 11,533 files, 0 problem lines, 0 files newly
  refused, 0 gone.** Reference files: lane `build/e2s2-lintref/ref.{0,1}.{base,new,NEW,GONE}` (all empty; corpus 0 = regen, 1 = vir).
- `python3 scripts/lint_viper.py build/e2s2-lintref/base/regen` (plain lint, MANIFEST read; 318 s): "7808 files clean (run
  20261203T144943Z-495c38d7)". Output in lane `build/e2s2-lintref/plain-regen.txt`. The plain lint over the vir directory was not run
  (a directory with no MANIFEST is refused by design; lintcmp judges the same 3,725 files file by file, 0 lines).
- Frozen base lint for later `lintcmp --base`: lane `build/lint-base-ac8e9027/{scripts,internal/decisions}` (`git archive` of
  ac8e9027; md5 of lint_viper.py as above).
- The lint's own self-tests were not run (nothing changed; not in this task's budget). Session 1's counts at the same lint:
  test_lint_viper 1,490 OK, test_lint_mutate 33, test_lintcmp 12.

## Reading
The reference is therefore **0 problem lines over 11,533 files at ac8e9027**. A later lint (or the same lint over a later
regeneration) that prints any line over these two corpora's successors refuses a file this lint accepts; for Part X the new
`permission` row is a new line in the regeneration of every program that passes or returns a structure pointer.

## State
Task 2 (Part X) waits: `build/m4.5e2/il-analyst-state.md` (14:55) says X1 is "written, compiled, NOT yet proved"; no e2x_* output
path is named yet. Lint-owner state: `build/m4.5e2/lint-owner-state.md`. No shell or waiter of mine is left running.
Tokens used so far: about 60,000 (estimate).
