# edg-backend-A, part 2: the fork's commits (starts only when record 0084 is filed: Commit R)

Read first: `S/briefings/common.md` (if you are a fresh agent), your state file and report 1; **record `W/internal/decisions/0084-what-the-front-end-vouches-for.md`, all of it: from its filing on it wins over the plan**; the plan §0 "The fork", §3 "Fork commits" and "Suites";
`P/survey-fork-memcmp-pragma-crashes.md` Parts 1 to 4, `P/survey-fork-dropped-expressions.md` sections 2 and 4, `P/proto-mixed.diff` (evidence, not the commit); `S/tables/tc.md`, `to.md`, `tu.md`, `td.md`; `W/internal/edg_bugs/README.md`.

You hold F and the bug worktrees. EDG's own style (look at the neighbours: comments, `/* if */` tails, two-space indentation, 79 columns), upstreamable: a commit message as the fork's series has them, subject ending `[GH #?]`, **no trailer**, a `src/pending_changes/<name>.txt` entry each, the test
under `tests/tests/changes/GH-*.sft.{c,cpp}` with its recordings written by the harness (`edgy -W`) and read line by line, `tests/expectations/edg_x86_64_cp/changes.log` where the C++-generating configuration does not run a case.

**Order, one hand-over a commit** (I read each diff and have it audited before the next step that depends on it; go on with the next item while an audit runs, and say in your state file what is uncommitted):
1. **0035** (worktree F-0035 from `6c9d69db9f`, branch `0035`): rule K. The condition is K's, not the prototype's: the walk stops only below an `enk_constant` whose constant lies in file scope **and whose own expression is absent or lies in file scope too**; the drop of `20f4cc541d` stays for trees mixed otherwise. Read it against all five callers of the mixed test
   (`interpret.c` 36857; `il.c` 5687; `exprutil.c` 10182; `expr.c` 54758 and 54768, which only the C++-generating build compiles) and against `do_fs_constant_fixup`'s assertion, and write for each in your report why the changed answer is right there. The test's recorded output shows the expression (T-U's observable), in the four probes' forms and the enumerator form, reduced to programs without library headers.
2. **The field** (on F, series): M1 to M9 with Tables O and C of the record as the closed lists: every line of Table C part 1 and part 2 is an edit or a stated reason why none is needed. Names (the field, its enumerators, the feature macro) are yours with one counsel call; the macro stands beside the series' others. `ext_intf.rst` states M1 to M9 in the front end's own terms (no cerastes words).
   test-mutator-A writes this commit's tests from the tables; you run and record them. Build both the stock tools and `cerastes-fe` against F, and hand il-analyst the binary (`S/tools/BUILDS.md`): T-I and T-V's second pass run on it.
3. **0036** (from upstream): V, `interpret.c` 13024, the `void*` path of `memcmp` alone; the recordings of `constexpr-string.sft.cpp`.
4. **The event** (on F, series): E. The three operand positions and the macros that the operand's tokens came through are in the event; `--list_preprocessing_events` prints them; every changed recording is reviewed line by line and listed in your report with its reason.
5. **0037, 0038, 0039** (each from upstream): as the plan's §3 item 5 says; 0038 under ASan or valgrind first, to see what is read.

Each bug branch: one commit with its test on `6c9d69db9f`, its own test and the suite that holds its recordings run there against the same suite on `6c9d69db9f`; then `git -C F merge --no-ff 00NN` (message as the series' earlier merges), its worktree removed, the branch kept.

**Suites** (all six, two configurations, against the base): after commit 2 (with 0035 merged), and at the final tip. A difference beyond the recordings that the plan names is a stop: report it at once.
Reports `S/edg-backend-A-report-2.md` and on, one a commit: the diff's path (`git -C F show <hash>`), the hash, what was run with its result, what you decided, what an auditor should try first.

## For commit 2 (the field): what was found after this briefing was first written
Read `S/counsel-report-2.md` whole before the first edit: it says, with the lines, what each edit of Table C needs. The wrong directions (a mark where none belongs is a wrong verification later):
1. **E3 without its condition.** The carry in `cast_operand_full` holds only for an integer or character literal, to an integer type (no enumeration, no pointer), the value equal before and after; `tables/tc.md` writes it without the condition: `300` to `unsigned char` would be a marked 44.
2. **The field on `const_for_curr_token`** or on its copy in a token cache: `__func__` reuses it (`expr.c` 43005). It goes on the operand's constant alone.
3. **The enumerator loop** reuses one `constant`: without the clear at `decl_spec.c` 6037, `B` in `{ A = 1, B }` is incremented in place and keeps A's mark.
4. **M6 for every kind,** before the `switch` in `compare_constants`, under `strictly_identical`.
5. **M9 clears on the copy,** never through the symbol's constant (an enumerator's operand resolves to its definition); a remembered range that is null (its `seq` is 0) never equals; the member of `an_operand` stands before `variant` (`copy_from` copies what precedes it), `clear_operand` nulls it, `restore_operand_details*` does not get it; for value 3 it is set at the end of `scan_identifier`.
6. **Never clear an arm's or a variable's own constant in place** (E11, E12): copy first, and only where a copy is made today (`copy_for_reuse`), or the IL gains orphans.
T-V's second pass will look for `int x = 5;`, `enum E y = E::A;`, `"a" "b"`, `static int q = (int){20};` (expected: refused, a compound literal of static storage) and for a constant of the IL that holds an expression and a value of the field together (none: M4).
