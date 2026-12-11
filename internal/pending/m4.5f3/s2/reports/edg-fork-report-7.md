# edg-fork report 7 (session 2, instance #3): header sentence, recordings, the two 64-bit suites at the tip

Written 2026-12-11 about 05:20 UTC. [R] = I ran or read it. Nothing pushed, no rebase, no trailer, no merge, nothing under `third_party/`; the clone is on `219`, its `cerastes` still `53fc340af0`.

## 1. Outcome
**Tip: `cerastes-ghost` = `0fa3058b43`** (`m4.5f3-fork`, clean). The two 64-bit suites ran once at it on the box (24 jobs) and show **exactly the pin's own set: `edg_x86_64` 10 differences, `edg_x86_64_cp` 2** [R: `~/cerastes-edg-suites/runs/suite7`, `cmp_run.py` with the timestamp `2026.12.11-06.00.38` (box clock; about 05:00 to 05:17 UTC), `edgy` exit 0]. Both finished before 06:10 UTC.

## 2. Commits (over `c579a36ebc`)
- `c2dafa0fd4` the header sentence of `GH-spec-only-stmtexpr-ok` (case 2 aborts `cpfe-cp` outside faster mode; checking pragma and the IL write-read check; older than the series). Comment only.
- `0fa3058b43` the recordings: `edgy -W` on the box at `c2dafa0fd4` (label `rec7`, filter `changes/GH-spec-only`, 24 jobs, exit 0; the box's `GH-spec-only` results: 54 test files, none non-PASS in `edg_x86_64`; the 9 REQUIREMENTS NOT MET lines of `edg_x86_64_cp` are the ones already in `tests/expectations/edg_x86_64_cp/changes.log`, unchanged). 22 files: new `.GH-spec-only-operator.rto` (8 cases) and `.GH-spec-only-operator-ok.rto` (2); `.GH-spec-only-using.rto` cases 9 and 10 new, the eight `matches` files of cases 1 to 8 changed (the regular expression has the two new lines); `.GH-spec-only-implicit.rto` cases 1 to 4 changed (the new error at the declaration in cases 2 to 4; case 1's files rewritten, content only the regex and line numbers of the header move). No other recording changed. No expectations-file change was needed. (The `.rto` of the recording run is also on the box; nothing else of mine is left there but the run directories `runs/rec7`, `runs/suite7`, `inc-rec7.bundle`, `inc-suite7.bundle`.)

## 3. Suite results against the pin's own set [R]
`edg_x86_64` (10): `changes` the eight `GH-postfunc-c`, `-cls`, `-inherit`, `-inst`, `GH-postfunc`, `GH-reg`, `GH-result-name-unnamed`, `GH-result-name` (`PASS--OUTPUT MISMATCH`); `cwg1835` NEW and `cwg2881` ABORT -> ABORT--OUTPUT MISMATCH. `edg_x86_64_cp` (2): the two `cwg`. Everything else equals the expectations: changes 93 vs 85 non-PASS (the eight), regressions 2/2 (cp 5/5), imported 9103/9103 (cp 9074/9074), edg 84/84 (cp 238/238), cwg 158 vs 157 and 161 vs 160, stdlib 3/3. The reference run at `0d814cfd06` (`suite-final2`) gives the same 10 and 2. **No `GH-spec-only` test is among the differences in either configuration**, including the new tests and `-stmtexpr-ok` case 2 (PASS under faster mode).

## 4. Box hygiene
Zombies: 0 before (checked at the start of the recording run and of the suite run), 0 after. Containers: `edg-exec` containers of the runs are gone (`docker ps -a`: only the box's own `cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora`, and a 4-month-old exited one); no `edgy` process; box load back to idle. The earlier ssh read of `suite-final2` left no scratch. My local processes: none.

## 5. Notes
- `internal/upstream/attribute-registration.md` §5.15: rows S30, S31 added (uncommitted, main worktree).
- State: `build/m4.5f3/s2/edg-fork-state.md` (updated below). Not done, as told: the scoped re-read of the two fixes and the second merge into the fork's `cerastes`.
