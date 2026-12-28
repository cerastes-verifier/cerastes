# edg-backend-A, part 1 (A0): the fork's worktree, the lane, the builds, the base suites, the compiler's list

Read first: `S/briefings/common.md`; the plan §0 ("The fork", "Machines"), §1 D1 to D4, §2 F, §3 A0 (table T-C) and "Suites"; `P/survey-fork-literal-mark.md`; `P/tools/README`, `build.sh`;
`W/internal/pending/m5b/s3/tools/` (`run.sh`, `edgbuild.sh`, `cmp_run.py`, `sft2.py`); `W/internal/notes/side-sessions.md` lines 59 to 90 (the suites). You own F, the bug worktrees later, the lane, and every build and suite run.

**Order (tell nobody to wait: hand each piece over by a line in `S/edg-backend-A-state.md` and an announced file):**
1. `git -C C worktree add -b cerastes-keep-written F 9a224d16f2` (F absolute, as in common.md). Nothing else in C.
2. The lane on the old computer (`~/cerastes-lanes/keep-written`). Exports of upstream `6c9d69db9f` and of `9a224d16f2` (git archive or a bundle, over ssh; never a push), and of W's
   `CMakeLists.txt cmake src include scripts` at `bb6ded467d`. Builds (clang 21, no ASan, `linux-clang-debug`; copy and re-point the planning's build.sh into `S/tools/`): **stock `cpfe` of upstream**, stock `cpfe` of the pin
   (with the variants whose back end prints C++, if the preset gives them: T-U needs a tool that shows a dropped expression on unmodified upstream, `cpfe-cp` or the like; say which binaries exist), `cerastes-fe` against the pin.
   A script `S/tools/rfe.sh <build label> <mode> <file> [options]` that runs one local file through a build there (IL display to stdout) and `S/tools/rcpfe.sh` the same for a stock binary. il-analyst and later parts use both.
   When they work, write `S/tools/BUILDS.md` (label, commit, binaries, how to call): il-analyst starts T-U from it.
3. **The base suites**: M5b's six suites (`changes,regressions,imported,edg,cwg,stdlib`) in its two 64-bit configurations on `9a224d16f2`, on the old computer, in EDG's own image (as M5b's session 3 did; the runs' recipe is in the tools above;
   if the image must be pulled, pull it), as many jobs as that machine takes with a memory limit; compare with the expectations of the commit itself by `cmp_run.py`; keep the raw results as the base (`S/suites/base/` holds the difference lists and the summary; the raw output stays in the lane). Report the time a run took. This may run while you do step 4.
4. **T-C, the compiler's own list.** A throwaway tree in the lane (never F): `a_constant` with its copy construction and copy assignment deleted (and the operand type that holds one, so that raw copies of operands are named too), built with
   `-ferror-limit=0` and keep-going for `cerastes-fe`'s configuration and for the stock one, so that the compiler names every raw copy of a constant or an operand in `src/`: file, line, function, the statement. Where a deleted member cannot be
   used (a union member, a C-style file, `memcpy`), find another way that is still the compiler's (a deprecated attribute on the copy members and `-Wdeprecated-declarations`; `-Wclass-memaccess`-like warnings; a search of the AST with clang-query) and say what the method cannot see (`memcpy`, `*dst = *src` through a macro ...).
   Write `S/tables/tc-compiler-list.md`: one line per site, deduplicated, sorted by file, with the enclosing function and the statement's text, the method, and its blind spots. No classification: il-analyst does that.
   Also list, by the same means or by search, every write to `a_constant`'s expression field and to its scope-reference flag (`expr`, `local_expr_ref`): site, function, what is assigned: `S/tables/tc-expr-writes.md`.
5. **T-D's facts:** which recordings of the six suites show an `il_display` of a constant (they would change if `il_display` printed one more line for a constant whose field is not 0, that is for literals): a list and the count per suite, by grep over the expectation files for the constant's fields. `S/tables/td.md`.

No commit in F in this part. Report `S/edg-backend-A-report-1.md` when 1 to 5 are done (the base suites included).
