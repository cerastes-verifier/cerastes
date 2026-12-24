# Side sessions that block nothing: the EDG box session, the vlibc shim, the claims audit

Moved verbatim from `internal/handoff.md` (`git show 2bd31a32:internal/handoff.md`) by the re-plan of 2026-12-04.
The bracketed origin of each note is kept. Read the block your session needs; nothing here is read at session start.

## From handoff §4, pending side sessions (old lines 1025–1054)

**Pending side sessions** (none blocks another session; `plan.md`, "The order of what is left"):
- **The lint session S9** (owner, 2026-12-01, questions 408 and 409; `plan.md`'s row; at any time after Part W of
  M4.5e1e2, since the re-plan of 2026-12-01: it needs Part W's tools, not the rest of M4.5e1e2): lint
  only, no `src/`. The three older weaknesses at guard and amount sites (audit L3 of the fourth session, finding 7),
  the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`, and the partner-sum amount of question 357
  admitted with refusing twins and an audit read (the two tests under `internal/pending/m4.5e1e2c/` restored). Its
  tools are the ones Part W promotes (`scripts/lint_mutate.py`, `scripts/lintcmp.py`). **Part W added** (the owner confirmed
  them on 2026-12-02, "Follow recommendation" for each of questions 438 to 442; §8): question 439 first (a structure global's group in
  `program_start` restated consistently lints clean, and `program_start`'s facts are assumed), then 438, 440, 441 and
  442; `plan.md`'s row lists them. With them the row has taken in more than ten forms, so it is planned again before
  it runs (`plan.md`, "Against depth", rule 2). Its admission tests are named `test_admission_*` in
  `scripts/test_lint_viper.py`, so a fix sees which test to turn into a refusal. **Not taken in Part W, because its
  code was frozen for the one full check before the last audit's verdict** (the advisor; audit round LW3, a
  should-fix that is text only): the docstring of `test_433_the_combine_clears_a_witnessed_group_by_the_run_of_its_entrys_type_only`
  says "ten fixtures" (nine yielded twins) and that no real text decides the pinned run (the real-text
  `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` does; record 0064
  item 17 has it right); LW3's optional additions: a twin of that partial restatement on fully emitted two-type text
  (the auditor's `restate-q` of `e1e2f_lw2_r3d_no_cross_c23`, built by `pinmut.py` in `internal/pending/m4.5e1e2f/audit-probes/LW3/`) and a
  `lint_mutate.py` class for it (no class generates it today).
- **The EDG box session** (§4.1, pending since M4.2c).
- **The vlibc `<stdlib.h>` shim session** (owner, 2026-11-09, question 170: "Follow recommendation using a vlibc
  session"). With clang 20 and 18, vlibc's `<stdlib.h>` shim meets glibc's declarations with an incompatible linkage
  through libc++'s `<coroutine>` (`reject_coroutine.cpp`'s `incompatible_linkage_specifier`; record 0053). A vlibc
  session finds the cause and fixes the shim; then the clang-20 profiles drop their exclusion
  (`scripts/ci_toolchains.toml`).
- **The claims audit is not done** (owner, 2026-11-04: "I can have the soundness auditor run in a different session"):
  a read-only soundness-auditor pass over `bb41d55..s6-tutorial`'s pages (`pages/tutorial/`, `pages/dev/`,
  `overview.adoc`), the policy-list diff and the website's paragraph, for statements that are false or overclaim about
  behaviour, trust or a result's meaning; its fixes are doc edits plus a rerun of the changed examples. [S6]


## From handoff §4.1 (old lines 1055–1072)

### 4.1 EDG box session (pending since M4.2c)

**EDG box session after M4.2c** (owner, 2026-10-22). The owner merged `0022` into the fork's `cerastes`
(`f0ed5525af`, which also brings upstream `main` `ec2f12cffa`, 11 commits after `21065e551e`) and M4.2c moved the pin
there (`check.sh` green, every `.vpr` byte-identical, the three #2656 tests added). Still to do on the box: (1) the full
suites at `f0ed5525af` in both 64-bit configurations (`changes,regressions,imported,edg,cwg,stdlib`; known `cwg1835`,
`cwg2881`), and whether `0022`'s `.rto` needs `edg_x86_32` overrides; (2) old §11 question 16: reproduce the C
enumerator-list typing on unmodified upstream and draft its bug file (no fork fix). Clean builds every run (memory:
stale binaries after a failed link). (3) **`#if`** (owner, 2026-10-23, M4.4b planning; old §11 question 32): EDG folds a
preprocessing expression with no diagnostic for an unsigned wrap (`#if 0u - 1 > 0`), and in C23 its signed overflow is
#61, a warning verify mode suppresses for bodies; nothing reaches the IL (`preproc.c:460-491`). A fork commit adds a
discretionary diagnostic, distinct from #61, for a preprocessing expression whose arithmetic wraps or overflows, with
`GH-*` tests and the full box suites before the pin moves; the cerastes driver then makes it an error in verify mode.
(4) **The upstream merge** (owner, 2026-10-29, M4.5b1c2 planning: deferred to this session rather than done at a
session start): the fork's `cerastes` is 29 commits behind upstream `main` (`a0325e00e6`, fetched 2026-10-30 at
M4.5b1c3's start); merge it
(never rebase), run the full suites on the box, then move the pin with `check.sh` green and the goldens' diffs reviewed.

**Done 2026-12-06 (a side session on the box: items 1, 2 and 4; item 3, the `#if` diagnostic, stays pending because it
also needs a driver change in `src/driver`).** Setup on clang4: `~/cerastes-edg-suites/` (tree from a git bundle of
the fork's `cerastes` and upstream `main`; the old runner `~/edg-cerastes-runs/run.sh` does not exist on clang4: it
belonged to the retired box), `run.sh` doing a clean build and then `edgy -j 48` in the day posture (`-T 0`), containers
named `cerastes-edg-<job>-<pid>` (a `docker` shim first on PATH; `edg-exec` already passes `--init --rm`). Results are
compared with the expectation files **of the run's own commit** (`git show <commit>:tests/expectations/...`, the `_cp`
overlay on `edg_x86_64`) by `cmp_run.py`; `edgy`'s own `+`/`-` lines agree with it. Scripts and per-run diff lines are in
`/home/mborland/.config/Claude/side-session-notes/local_281b9cf6-31b5-4360-ab8c-b1065caeecb2/edg-box-session-2026-12-06/`.

- **Item 1, the pin `f0ed5525af`** (`edg_x86_64` and `edg_x86_64_cp`, `changes,regressions,imported,edg,cwg,stdlib`,
  11 minutes, `edgy` exit 0). Test files run per configuration: changes 1484, regressions 25, imported 40203, edg 3002,
  cwg 737, stdlib 20. Against the expectations: `_cp` differs only in the two known ones (`cwg1835`
  PASS--OUTPUT MISMATCH, `cwg2881` ABORT → ABORT--OUTPUT MISMATCH); `edg_x86_64` has those two and **eight fork tests**
  `changes/GH-postfunc`, `-postfunc-c`, `-postfunc-cls`, `-postfunc-inherit`, `-postfunc-inst`, `GH-reg`,
  `GH-result-name`, `GH-result-name-unnamed` (PASS--OUTPUT MISMATCH, they are `REQUIREMENTS NOT MET` in `_cp`). Cause: their
  `.rto` files (nine, with `GH-result-name-member-il`) were recorded on 2026-10-14 with `**possible non-file-scope ptr**
  (0xXX)`, and upstream's `fbf74489c9` (GH #340, already in the pin) stopped printing the pointer, so on every platform
  the line has no suffix. Not a Linux/macOS difference and not 0022's. Fixed in the fork (third commit below).
  **0022's `.rto` needs no `edg_x86_32` override:** its test (at the pin `changes/GH-diag-suppress-note`, since the merge
  upstream's `changes/gh-405`) passes in `edg_x86_32` and `edg_x86_32_cp`. The wider 32-bit finding: the fork's `GH-*`
  tests have no `edg_x86_32`/`edg_x86_32_cp` expectations or overrides. `edgy changes/GH` in both 32-bit configurations
  at the pin gives 15 mismatches in `edg_x86_32` (the eight above, whose 32-bit output differs besides the `(0xXX)`
  suffix, and `GH-generic-lambda-substitution` 8, `GH-lambda-template-param` 1 and 2, `GH-lambda-template-param-limits`
  2 to 4, `GH-postfunc-subst-error` 20) and 71 in `_cp` (mostly missing `REQUIREMENTS NOT MET` lines). The same
  at the merge, plus the three of item 4. Whether the fork's gate includes the 32-bit configurations is the owner's
  call; making it so is a `-W` run of `edg_x86_32` on the box and the `edg_x86_32*.1.1.txt` overrides.
- **Item 2, the C enumerator-list typing: reproduced on unmodified upstream `7d987c9fcd`**, drafted as
  `internal/edg_bugs/0023-c-gnu-mode-enumerator-list-earlier-enumerator-typed-by-initializer.md` (not filed; no fork
  fix). `enum { U = 2u, V = U > -1 };` gives `V == 0` with `--c11` or `--c23` plus `--gcc`, `--clang` or
  `--gnu_version=…` (`decl_spec.c:5928`, `gcc_mode` gives the enumerators no type while the list is scanned); plain
  `--c11`/`--c23`, GCC 15.3.1 and clang 21.1.8 give 1; after the list the typing is right.
- **Item 4, the upstream merge** in the fork's local clone `~/Documents/compiler`, branch `cerastes`, **unpushed**
  (the owner pushes: `git -C ~/Documents/compiler push cerastes-verifier cerastes`; the clone's working tree stayed on
  branch `219`, the merge was made in a temporary worktree, removed):
  1. `6cd339c21f` **Merge upstream main (`7d987c9fcd`)**, 150 upstream commits (merge base `ec2f12cffa`). Five
     conflicts: `src/attribute.c` and `tests/tests/changes/GH-ns-exact.sft.cpp` (upstream merged the fork's bug 0001
     as GH #305: upstream's text), `src/error_msg.txt` (both sides appended: both kept), `src/interpret.c`
     `process_ctor_work` (upstream's `8433d662c4` moves the constructor checks after the argument evaluation; the
     fork's `RAF_NO_CONSTANT_EVALUATION` check moved with them, after the `is_constexpr` check),
     `tests/expectations/edg_x86_64_cp/changes.log` (both kept).
  2. `cb9505dd04` drops the fork's copy of 0022's test (`GH-diag-suppress-note`, its `.rto`) and pending-change note:
     upstream has the same fix, test and `Changes` entry as GH #405 (`src/error.c` is upstream's).
  3. `92cf5497f3` the nine `.rto` files lose the ` (0xXX)` suffix (GH #340).
  **Suites at `92cf5497f3`** (both 64-bit configurations, 11 minutes, `edgy` exit 0). Test files run per configuration:
  changes 1520, regressions 150, imported 40587, edg 3002, cwg 740, stdlib 20. `_cp`: six differences, `edg_x86_64`:
  nine. **Six are upstream `main`'s own on this box** (the same six, in both configurations, in a run of unmodified
  `7d987c9fcd`): `cwg1835` and `cwg2881` (the known two), `edg/gnats/21769` and three coroutine tests
  `imported/gnu/cpp/coroutines/pr106188`, `torture/pr115905`, `torture/lambda-04-templ-parm` (BADC → BADC--OUTPUT
  MISMATCH: only the numbers of the generated C's temporaries moved, `co_await__T9` → `co_await__T11`; upstream's
  expectations are older than its code; not investigated further). **Three are new and the merge's:**
  `changes/GH-postfunc-subst-error` cases 10, 11 and 14 in `edg_x86_64` (the test is `REQUIREMENTS NOT MET` in `_cp`):
  one error more than expected for a registered attribute whose argument cannot be substituted (case 10 repeats "bad
  attribute argument substitution", cases 11 and 14 add `identifier "r" is undefined` before it). Bisected over
  merge(`f0ed5525af`, X) for the upstream commits X: the first bad is `e88c89dc43` "Initial support for C++26
  enumerating expansion statements (IL CHANGE) [GH #216]" (47 source files, among them `scope_stk.c`, `statements.c`,
  `expr.c`, `symbol_tbl.c`, `templates.c`, `il_def.h`). The `match_regex` of the test still passes; accepted programs are
  unaffected, only the diagnostics of an ill-formed contract change. **Not fixed**: it needs a fork commit and the
  M5b decisions below. Nothing is pinned: cerastes's `third_party/edg` stays at `f0ed5525af`, and `check.sh` was not
  run against the merge.
- **To add to `plan.md` / `internal/handoff.md` / `internal/status.md`** (the session did not touch them): the box
  session's items 1, 2 and 4 are done, item 3 pending; the fork's `cerastes` has the unpushed merge `92cf5497f3`
  (push it, then M5b moves the pin); bug 0023 drafted for the owner to file; the three `GH-postfunc-subst-error`
  mismatches block the pin move (M5b's stop rule: a new box mismatch means no pin move); the 32-bit gap above is an
  open owner question.

## plan.md: the vlibc session

From `plan.md` as it stood before the re-plan of 2026-12-04 (`git show 2bd31a32:plan.md`), moved verbatim.

**A vlibc session** (owner, 2026-11-09, handoff question 170; any time, it blocks nothing): vlibc's `<stdlib.h>` shim
meets glibc's declarations with an incompatible linkage under libc++ 20 and 18 (record 0053). The session finds the
cause and fixes the shim; the clang-20 CI profiles then drop their exclusion.

## Added by the re-plan of 2026-12-04 (the re-plan of 2026-12-04; the consumer audit `internal/notes/consumer-audit-2026-12-04.md`)
- **vlibc's text about `realloc` is stale:** vlibc's `stdlib.h` (about lines 40-41 and 68-69) and its `CLAUDE.md` say
  `realloc` gets its contract in M4.5e2. Record 0065 items 23 and 24 moved to M8 by the consumer rule. The next vlibc
  session (or M4.6, which touches vlibc's headers) corrects the text in vlibc's own repository.

## Added by the planning of M4.6 (2026-12-15)
- **The vlibc `<string.h>` side session** (the owner, 2026-12-15; question 595): the vlibc repository's half of
  M4.6, `.claude/plans/m4-6-vlibc-string.md`: the six bodies, their run tests and the header with draft contracts,
  on the vlibc clone's branch `m4.6-string`; any time before M4.6's session 3, whose Part V takes the branch over.
  It is separate from the `<stdlib.h>` shim session above (question 170), and one owner at a time writes in the
  clone.
- **vlibc's CI builds no verifier** (question 590): vlibc's `CLAUDE.md` says its CI will verify the implementations
  "with the cerastes commit it names" once cerastes can; today it checks out only cerastes's `include/`. M4.6
  verifies vlibc's bodies in cerastes's own check at the pinned commit. Whether vlibc's CI ever builds cerastes (it
  would need the EDG fork there) is unscheduled: a question for the owner when it matters.
- **At M4.6's close (2026-12-20):** vlibc's CI still builds no verifier; vlibc's six `<string.h>` bodies are verified
  by cerastes's own check at the pinned vlibc commit (`tests/vlibc/string_src_*`, record 0075 item 15). The parallel
  lint (the owner's request of 2026-12-19) is a side session of its own (`internal/handoff.md` §3).

## The self-tests of `check.sh` in parallel (the owner, 2026-12-23: the first item of M4.7's session 6; belongs to the "parallel lint" of 2026-12-19: `git show 119d3d93:internal/handoff.md`, §3, last item)

- **Measured** in M4.7's full check on the box (`e29ce979`, one core each, one after the other): `test_run_tests.py` 1,475 tests, 1,206 s; `test_lint_viper.py` 2,849 tests, 1,733 s; `test_lint_mutate.py` more than 11 minutes; `test_viper_tokens.py` 121 tests, 91 s; `test_walker_oracle.py` 25 s. The stage takes more than an hour
  whatever `CERASTES_JOBS` is.
- **What works already:** `test_lint_viper.py` in 6 processes (`internal/pending/m4.7/s5/tools/shard.py`; M4.7's sessions 4 and 5 ran it so each time: about 290 s of wall time on the workstation).
- **Not tried:** the other suites in parts, and several suites at once (`test_run_tests.py` has tests of time limits and of job counts, which a loaded machine may disturb).
- **What a build must show:** the parts together run exactly the tests of the whole suite (counted, and the count checked at every run, so that no test drops out silently); a part that fails or dies makes the stage red.
- **Planned on 2026-12-24** as Part K of `.claude/plans/m4-7-sessions-6-to-8.md` (session 6), for every stage: the suites' runner, the lint's pool, the other loops that run on one core; the rule is record 0016 item 16.
- **A correction (question 812):** two harness suites pin `check.sh`'s command lines and their order (`scripts/test_check_parts.py`, `scripts/test_run_tests.py`), so they are rewritten with the change; an earlier line here said no test file needs an edit.
- **Left for a side session:** the stages side by side (question 808: the self-tests beside the tests stage, with a split job budget), the lint's grouping pass (answer 659), Audit QL2's D1, D2 and N1.
