# edg-backend report 3 (S12 session 1): proofs of Commit 1, first half, 2026-12-23

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12/build/s12/s1`, W = the worktree. No stop. No Silicon run.

## 1. Self-test floor [R]
`scripts/check.sh` `VIR_CASES_MIN` 4890 -> 4928; shellcheck rc 0. Not committed.

## 2. Rejection proof [R]: no difference
- `rejections.py --base S/base/rejections.txt` with `frozen/new1`: 5063 runs, 7221 lines, "identical" (`S/edg-backend/rej/rejections.log`).
- `rejtexts.py` then `rejtextcmp.py`: 5063 new against 5063 base outputs, 0 differ (`S/edg-backend/rej-out`, `rej/rejtextcmp.log`).
- **Deviation:** both ran from `$W`, not from `base-wt`. `new1` has `$W/include` and `$W/tests/vlibc/negative` compiled in; from `base-wt`
  the 30 vlibc-fixture runs were refused, and with `base-wt/include` on the front end's command line 200 raw outputs differed
  ("CERASTES_H cannot be defined here"). `$W`'s rejection record equal to the base's also shows its rejection tests are the base's.
- The side `build/` is `S/edg-backend/new1-side/build` (links to `frozen/new1`, its own `env.sh` and front-end wrapper); `$W/build`'s binaries unused.

## 3. New and changed tests' Viper
- `regen_vpr.py` on the 45 files that are new, moved or modified (`S/edg-backend/changed-tests.txt`): 90 expected, 90 written, 0 missing, with
  maps, in `S/new-tests/vpr/` [R].
- By eye, c23 only, one method with landings each: block parameter, struct value, nested, `for`+`switch`, `void`, three returns, heap local, struct
  result, array of structures, owning local, `noreturn`, `reads` parameters, `do while`, literal, `const` array, `do { } while (0)`, list frame,
  list loop in an ordinary loop. Each is 7a's shape: value and `res` in place, `goto l_ret__k`; after the fall-through one `goto l_end`; labels in
  order, each landing ending in `goto l_end`; then `label l_end` and the leak rows. The array's exit rows are in the landing that leaves its scope
  only; the list's fold on demand is in the landing [R]. This is a reading, not the lint.

## 4. Docs [R]
`build_docs.sh` rc 0; `check_doc_examples.py`: 30 pages, 581 blocks, 527 examples, 0 problems; `--html build/doc`: 31 files, 581 blocks, 0 problems.

## 5. Full check: recipe written, nothing started
- `S/briefings/full-check.md`: `box.sh status`, `lane <commit>`, `check <commit> 64` (`s12-check`, `--init --memory 170g`), poll, fetch, `cleanup row`.
- Two defects in my Step 0 `S/tools/box_remote.sh`, fixed; shellcheck rc 0: the guard refused on any running `-check` container (an idle
  `m5b-check` would have blocked it for good); `check` ran `bootstrap.sh --build-only` on a new lane. The guard now lets another container pass
  only if its processes are `docker-init` and `sleep infinity` (stub-tried: idle passes; an exec, another main process, a failing `top` refuse).
  `lane` and `check` are **not run**.
- Box, read only, 17:46Z [R]: load 18.7 / 65.9 / 175.4; 236 GB available; 374 G free; 0 zombies; no `~/cerastes-s12`. `m5b-check` up 3 h, idle
  (init and sleep only); two `cir-*` containers of another project up. The image user's uid is 1009 = ours, so the lane is removable.
  The three submodule remotes answer anonymously from the box.
- **For the orchestrator:** `m5b-check`'s memory limit is 215 GB and ours 170 GB on a 251 GB machine. If M5b starts a run while ours works, they can
  exceed it. I would start when it is idle, as the plan's rule allows, and look again at each poll; tell M5b our start time if you can reach it.

## Left
The second half (both lint commands with Commit 1's lint, the assembled tree's checks, the bundle). No process of mine is running.
