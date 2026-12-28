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

## The full check in parallel (the owner, 2026-12-19 and 2026-12-23): built in M4.7's session 6

Record 0016 item 16; the facts: `internal/pending/m4.7/s6/harness-owner-report-0.md`, `-1.md`, `lint-owner-report-1.md`. **Left for a side session:** the stages side by side (question 808: the self-tests beside the tests stage, with a split job budget); a mode of `check.sh` that goes on after a red stage (813);
the lint's grouping pass (answer 659); Audit QL2's D1, D2 and N1; the longest single self-tests (near 300 s each) cut smaller.

## An EDG fork session: the front end keeps what was written behind every constant (the owner, 2026-12-26, questions 1610 and 1616: the next session)

**Planned 2026-12-26: `.claude/plans/m5b-keep-written.md` (record 0084), which this section no longer binds.** It decides what was left open here: both a mark on the constant and the kept expression (the mark is the sign by which cerastes accepts, the expression keeps ordinary programs accepted); the list of written bounds on the scope (item 1, "What to keep") is not built; a query of the evaluation mode and a call in a bound stay refused until the model of `internal/notes/m6-m7.md` (the text gates stay, question 2002). The planning's evidence: `internal/pending/m5b-keep-written/planning/`.

The owner's words: **"a, but we should add a task somewhere to fix this bug, upstream it, and then allow this again"** (a: any query of the evaluation mode is refused in a verified file; record 0020, the amendment of 2026-12-26).

**Two halves.** The fork half (items 1, 2 and 4) edits only a worktree of the fork and may run beside any session; the cerastes half (item 3: the pin, the readers, the refusals taken back) changes `encode.cpp` where S15 and the pin move worked and starts from the `main` that the joint check of 2026-12-26/27 passed. **It is wider than bounds** (question 1614): every folded constant whose written expression goes (a `case` label, an initializer, an element) and, what cerastes cannot see at all today, one whose evaluation made no call (`internal/pending/m5b/p1/probes/c09.cpp`, `open-1616/`): it looks like a written literal in the IL. What to give the IL, for the planning to decide: the expression always, or a mark on the constant that says "written as a literal", which would let cerastes accept by a positive sign.

1. **Fix it in the fork** (`cerastes-verifier/edg-compiler`, branch `cerastes`). When the front end folds an array bound whose expression tree mixes nodes of file scope and of function scope (`+ (int)std::string_view("").find('a') * 0` is enough), it records no expression behind the constant (`interpret.c` 36849 to 36867 at `9a224d16f2`; edg-backend-J's reading, `internal/pending/m5b/p1/edg-backend-j-report-1.md`), so a consumer of the IL cannot see that the program wrote more than a number.
   **What to keep** (edg-backend-J): every bound *as written*, before it is interpreted, in a list on the function's scope as `vla_dimensions` keeps the run-time ones (expression and position; filled by the array declarator, copied whole into the function's region), whether or not the array type survives: a type template argument that repeats an instance and an untaken arm drop the type too. A mark at the drop site alone is not enough. Program: `internal/pending/m5b/p1/probes/x9_find.cpp` (cerastes at `5408be799f`: `verified`; g++ 16 returns 2, clang 21 returns 1).
2. **Prepare it for upstream:** reproduce on unmodified upstream `main`; `internal/edg_bugs/0035-*.md` in the README's format; the branch `0035` with the one commit and its test. **The owner files it.**
3. **Then allow it again in cerastes:** with every bound visible, what remains is to say which bounds are safe. A query of the mode (`std::is_constant_evaluated`, `if consteval`, `__builtin_constant_p`) outside a bound needs the model of `internal/notes/m6-m7.md` (the compiled result where the language demands a constant; both sides where a compiler may fall back). The closed list of record 0020 goes when the queries are read this way.
4. **A value that the language leaves open is folded as the compilers fold it** (question 1614): `__builtin_memcmp`, `__builtin_strcmp` and their kin give the bytes' difference in the front end and -1, 0 or 1 in gcc's and clang's folding, so `std::string_view("c").compare("a")` is 2 here and 1 there. Program: `internal/pending/m5b/p1/probes/z21.cpp`.
5. **In the same session, owed since the pin move** (`internal/notes/m8.md`, "From M5b's pin move"): a pragma operator's event gets the macros and the positions of its operand; the front-end crashes with `noreturn` in odd places.

## The C++ library that the build links (the owner, 2026-12-26, question 1615)

Planned on 2026-12-26: `.claude/plans/cxx-library.md` (four sessions, likely five; record 0083; questions 2100 to 2124).
What later sessions need: `internal/notes/cxx-library.md`. The planning's measurements and tools:
`internal/pending/cxx-library/planning/README.md`.

## macOS on GitHub, read on 2026-12-28 by the C++ library row's session 1 (nobody has these)

The nightly run 52121151387 (2026-12-27, `1d95a36f9e`, before S18, S15's session 3 and half B were in `main`); three of its jobs were cancelled, so the list may be longer:
- `tests/memory/negative/register_asm_label_macos.c` [c23]: "expected error cerastes-unsupported_declaration @ L13, got bad_reg_name @ L13: unknown register name "x19"", the same at L14. Two `expect:` lines; pre-registered (question 160), the owner's word.
- `tests/memory/negative/register_asm_label_unread_body.c` [c23]: the same at L10 with "ebx", an x86 name that no Apple silicon has.
- `tests/scalar/negative/pragma_gcc_target.c` [c23]: "unexpected warning: unrecognized_target_attribute @ L8: target attribute not recognized".
- `tests/viper-smoke/memory/s61_c_memcmp_vacuity_fail.vpr`: "Silicon timed out after 7200s".
- `test_check_parts.KeepGoingSandboxTests.test_a_report_lost_before_the_end_runs_nothing_alone`: the command `python3 scripts/run_tests.py -j 1 --vpr-dir build/check-alone/vpr` is not in the list that the test reads (also in the run of 2026-12-26, 51961067587).

The push of 2026-12-28 (run 52225027239, `5ce420dd50`): macOS does not build. `src/backend/encode.cpp:28464`, `std::to_string(t->variant.array.variant.number_of_elements)`: "call to 'to_string' is
ambiguous" (`a_targ_size_t` is no exact match of an overload of Apple's libc++; the other places cast to `unsigned long long`). From `c64f820526`; M5b's session b2 has the fix.
