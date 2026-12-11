# edg-fork report 9 (session 2, instance #4): the two 64-bit suites at the ghost series' tip

Written 2026-12-11 about 08:45 UTC. [R] = I ran or read it. Nothing pushed, committed, rebased or edited in the fork; no advisor call.

## 1. Outcome
At `cerastes-ghost` = `f6ef17b29e` the two 64-bit suites show **exactly the pin's own set: `edg_x86_64` 10 differences, `edg_x86_64_cp` 2; no GH-spec-only test among them** [R: `cmp_run.py tree 2026.12.11-09.25.26 <config> f6ef17b29e`, edgy exit 0].

## 2. Run
- Box clang4.cpp.al, lane `~/cerastes-edg-suites/`; `tree/` already held `f6ef17b29e` (HEAD was the merge `f60b5cabed`, which contains it): no bundle made.
- Command: `./run.sh suite9 f6ef17b29e 64 24 changes,regressions,imported,edg,cwg,stdlib` (clean build, `edg_x86_64,edg_x86_64_cp`, 24 jobs, through the lane's shim, `docker run --init`; container `cerastes-edg-suite9-*`).
- Start 2026-12-11 08:25:04 UTC (`date -u`); done before 08:41:47 UTC (run's `done` file seen then); results compared 08:42 UTC. `commit.txt` = `f6ef17b29ea82b6dc7efa747e4ade766bd0ada82`. Box-clock run timestamp 09.25.26 (box is UTC+1).

## 3. Differences against the expectation files of `f6ef17b29e` [R]
`edg_x86_64` (10): `changes` 93 non-PASS vs 85 expected, the eight NEW `PASS--OUTPUT MISMATCH`: `GH-postfunc-c`, `GH-postfunc-cls`, `GH-postfunc-inherit`, `GH-postfunc-inst`, `GH-postfunc`, `GH-reg`, `GH-result-name-unnamed`, `GH-result-name`; `cwg`: `cwg1835` NEW (`PASS--OUTPUT MISMATCH`) and `cwg2881` ABORT -> ABORT--OUTPUT MISMATCH. regressions 2/2, imported 9103/9103, edg 84/84, stdlib 3/3: no difference.
`edg_x86_64_cp` (2): `cwg1835` NEW and `cwg2881` ABORT -> ABORT--OUTPUT MISMATCH. changes 163/163, regressions 5/5, imported 9074/9074, edg 238/238, stdlib 3/3: no difference.
GH-spec-only: 0 non-PASS lines in `edg_x86_64`; in `edg_x86_64_cp` only the REQUIREMENTS NOT MET lines (block-ok, block-ok-c, file-ok, file-ok-c, inst-attr-ok, names-ok cases 1 to 4) that `tests/expectations/edg_x86_64_cp/changes.log` already lists (cmp shows no difference in `changes`). Identical to `suite7` at `0fa3058b43` (10 and 2) [R: report 7]. The extra differences `merge8` showed at the merge `f60b5cabed` (three coroutine tests, `gnats/21769`, `GH-postfunc-subst-error` cases 10, 11, 14) are absent at the series tip [R]; that they come from the merge's other content (the fork's `cerastes` side) is [I].

## 4. Hygiene
- Zombies on the box: 0 before; during the run a transient `[eccp.sh] <defunct>` (edgy's, gone at the end); 0 after.
- Containers: none of mine left (`docker ps -a`: only the box's `cerastes-vlibc-shim`, `-ref`, `fedora`, `vigilant_brahmagupta`); no `edgy` process; load back near idle.
- Deleted: `~/cerastes-edg-suites/runs/suite9`, `tree/tests/runs/2026.12.11-09.25.26`, `tree/.tmp/run-suite9`. No bundle made. `runs/` is empty. Not deleted (not mine): `tree/.tmp/run-*` of earlier instances (c1..c9, merge8, rec*, suite7, ...) and `tree/` itself, which stays on `f6ef17b29e` detached (the lane's shared checkout).
- Local: no process of mine; waiter shells stopped.
