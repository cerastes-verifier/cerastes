# Audit F4 (M4.5f3 session 2): the re-read of the n3 fix (`using` check before the operator check). Auditor report 8

Round: about 05:37 to 05:45 UTC, 2026-12-11, local only. Fork worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork` (read only; HEAD `f6ef17b29e`, clean). Binaries: parent `build/m4.5f3/s2/edg-fork/bins/c23/{cpfe,cpfe-cp}` (the source of `0fa3058b43`), tip `build/m4.5f3/s1/edg-fork/stock/bin/{cpfe,cpfe-cp}` (the source of `40a3fe7915`), the merge `build/m4.5f3/s2/edg-fork/merge8-build/bin` (`f60b5cabed`), the tip's cerastes front end `m4.5f3-edg/build/override/cerastes-fe`. My probes, runners and outputs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-f4/` (`n/` = 17 new probes, `run.py` = one probe on parent and tip in four modes each, `series.py` = the fork's 54 test files, `out/*.sum` and `out/*.out` = results, `cfe/` = through the cerastes front end). [R] = I ran or read it, [I] = inferred. Nothing built, committed, pushed or checked out; the advisor was not called; no process of mine is running; `audit-f4/tmp` is empty.

## Verdict: no blocking item, no should-fix; 3 notes

**The reorder changes only the message (and its number, 3633 to 3631) of a ghost `using` that names a defined operator function. Every shape either check refused before is still refused, with the same return code and the same number of errors, and nothing that used to run is skipped on any path.**

## The question

**(1) By reading: the two blocks commute.** [R: `src/decls.c:21340-21422` at the tip, the diff of `40a3fe7915`]
- The diff moves 8 lines and changes none: the text of the moved block is identical, no other file in `src/` is touched (`git diff --stat 0fa3058b43 HEAD`: `src/decls.c` 8 insertions, 8 deletions; the rest is the test and its recording).
- `attach_spec_only_attribute` has no `return`. The `using` check cannot leave early: like the operator check it is `if (ok && P) { one pos_sy_error; diagnosed = TRUE; ok = FALSE; }`.
- The `using` check reads `ok` and `dps->is_using_declaration`; the operator check reads `ok`, `entity_kind`, `entity`. Neither writes anything the other reads except `ok`, and both write the same pair (`ok = FALSE`, `diagnosed = TRUE`). So after the two blocks, in either order, `ok` and `diagnosed` have the same values in all four cases (neither, only the operator, only the `using`, both); only in the "both" case does the error code differ. Both errors use the same position and the same symbol.
- Everything after them (the position net, the class-type check, `attach_attributes`, the form error, `report_spec_only_name_in_code_scope`) reads only `ok`, `diagnosed`, `entity`, `entity_kind`. So no entity is marked at the tip that was not marked at the parent, and none the other way.
- The redeclaration check (`prev_type`) still stands before both, unmoved.
- What the moved check now "skips" when it fires is the operator check, in the one case where the operator check used to fire first and skip it. One error either way.

**(2) By running: parent against tip, same rc and same output everywhere except the message of a `using` of an operator.** [R: `out/{n,op,us,q1,ok}.sum`]
Each probe ran on the parent and on the tip, `cpfe` and `cpfe-cp`, front end alone and with code generation (8 runs), with `--no_wrap_diagnostics`.
- Audit F3's `op/` (31 probes), `q1/` (26), `ok/` (the six `z` probes and `k03.c`): output byte-identical between parent and tip in all four modes. 0 differences.
- Audit F3's `us/` (28): 26 byte-identical; `u01` and `u02` differ in one line each.
- My 17 new probes (`n/`): 8 byte-identical, 9 differ (`n01`, `n02`, `n03`, `n07`, `n08`, `n12`, `n15`, `n16`, `n17`).
- All 11 differing probes: rc 2 on both, the same number of lines and of errors, and every differing line is the parent's line with "is an operator function: spec-only code cannot declare one, …" replaced by "was declared before: spec-only code cannot declare it again or name it in a using-declaration", on the diagnostic of a `using` of an operator. Checked mechanically (`run.py`, tag MSG-ONLY; for the three macro forms `u02`, `n08`, `n16`, where the echoed line is the macro's use, by a line diff: 1 differing line of 5, the substitution).
- The four tip modes agree for every probe (no "TIP MODES DIFFER" in any summary).
- The fork's own 54 `GH-spec-only` test files, 312 cases, four modes, the harness's flags (`out/series.sum`, `out/series-diff.out`): parent and tip differ in exactly 4 of 1248 case-mode pairs, all `GH-spec-only-using` case 11 (rc 2 both; the message). This reproduces fork report 8's "only that case differs".
- The merge that will be pinned: `f60b5cabed:src/decls.c` has the checks in the fixed order (`:21517` redeclaration, `:21522` `using`, `:21531` operator, `:21541` net) [R]; `merge8-build/bin` against the tip on 102 probes (`n/`, `us/`, `op/`, `q1/`): byte-identical output in all four modes (`out/merge8-vs-tip.sum`) [R].
- Through the tip's cerastes front end with `cerastes::ghost` (14 probes, `out/cfe.sum`): all rc 2; the `using` of an operator gets the `using` message, the ghost operator definitions the operator message, the redeclarations "cannot redeclare" [R].

**(3) The shapes named in the brief, parent and tip.** [R]
| Shape | Probe | Parent | Tip |
|---|---|---|---|
| ghost operator definition | `n09` L2, `n12` (second), `op/` c05, c06, c19, c23, c25, `q1/` o01 to o04 | operator error | same, byte-identical |
| ghost literal operator | `n09` L3, `op/c07`, `q1/o06` | operator error | same |
| ghost `operator new`, `delete` | `n09` L4, L5, `op/c14` | operator error (4 forms) | same |
| redeclaration of a real operator | `n11`, `op/c18`, `c18b` | "cannot redeclare it" | same |
| `using` of a non-operator | `n10`, `us/` u04, u12, `q1/` p01 to p03 | `using` error | same, byte-identical |
| `using` of an operator (plain, literal, `<=>`, comma, unary, an overload set, `::operator new`/`delete`, in a comma list, with the real operator in the same macro expansion) | `u01`, `u02`, `n01`, `n02`, `n03`, `n07`, `n08`, `n15`, `n16`, `n17` | operator error, rc 2 | `using` error, rc 2 |
| `using` of an operator, then a ghost operator definition in the same namespace | `n12` | two operator errors | `using` error, then operator error (the flag does not leak) |
| `using` of an operator in a block | `n13` | "attribute does not apply here" | same |
- Severity: at the tip the `using` of an operator is error #3631, not discretionary; `--diag_suppress`, `--diag_remark`, `--diag_warning` of 3631 (and of 3633 with it) leave rc 2 and the error, in `cpfe` and `cpfe-cp` (`out/severity.out`, `n07` and `n16`) [R]. So the change of number opens no way to silence it.
- No cerastes file depends on either message or number (`grep` of the two texts over `src`, `scripts`, `tests`, `doc`, `include` of `m4.5f3` and `m4.5f3-edg`: no hit) [R].

**(4) The test and its recording.** [R]
- `GH-spec-only-using` case 11: fails on the parent in all four modes (regex: the parent prints the operator message), passes at the tip in all four. It needs the line-82 message and "^1 error detected"; `//cases:11` equals the 11 `TEST_NUMBER` branches. It cannot pass vacuously. Swapping the blocks back, or deleting the `using` check, makes it fail (the operator check then answers) [I: no mutant built; follows from the parent's result].
- The recording `f6ef17b29e` (`default.11.1.txt`, `default.11.matches.txt`) shows the same line and count that the tip prints here.
- Local series at the tip: 310 of 312 in the two `cpfe` modes, 306 of 312 in the two `cpfe-cp` modes. The rest is fork report 8's known residue, identical at the parent: `empty-decl-c` cases 1 and 3 (rc 0 against `type:fn`, the runner's reading of that file) and, in `cpfe-cp`, `block-ok`, `block-ok-c`, `file-ok`, `file-ok-c` at rc 4.

**(5) The tip binaries are the tip.** `stock/CMakeCache.txt` names the fork worktree as source; `src/decls.c` written 00:18:37.79 (local), `decls.c.o` 00:18:43.58, `cpfe` and `cpfe-cp` 00:18:44, `40a3fe7915` committed 00:19:09; no file under `src/` is newer than the binary; the worktree is clean at `f6ef17b29e`, whose `src/` equals `40a3fe7915`'s; sha256 differs from `c23` and `c22`; `c23` prints the operator message for `u01`, the tip the `using` message [R]. That the binary is exactly a build of the commit is [I] from these. `cerastes-fe` was rebuilt 00:19:08 and prints the `using` message [R].

## Notes

- n1. **The `using` message is not reached by every `using` of an operator.** A `using` of an operator that is declared but not defined (`n05`), of an operator template (`n04`), or one in the operator's own namespace (`n06`, after EDG's warning "using-declaration ignored") gets the form error "spec-only code must be a declaration of variables, an expression or a function definition": `ok` is already false before either check. Same at the parent, same for a non-operator (`n18`: `using M::h` with `h` declared only gets the form error, `using M::v` with `extern int v` the `using` error). Refused in every case; the commit's title holds for defined operator functions.
- n2. For an overload set the one error names one overload (`n02`: `using M::operator+` with two overloads prints "function "M::operator+(M::T, M::T)""). In a comma list one error is given, for the last name (`n15`). Both the same at the parent; rc 2.
- n3. Audit F3's n1 and n2 stand unchanged: the position net (`src/decls.c:21391-21407`) and B3's net for a new-expression's routine are still reached by no test. This fix neither adds nor removes a reaching test.

## Reproduced, and not

Reproduced: the reading of the diff and of the whole function; Audit F3's `op/`, `us/`, `q1/` and `ok/` probes and 17 new ones, parent against tip in four modes; the 54 test files, 312 cases, parent against tip in four modes; case 11 failing on the parent and passing at the tip; the recording's content against the tip's output; the severity overrides; 14 probes through the tip's cerastes front end; the merge's check order and the merge build against the tip on 102 probes; the timestamps and provenance of the binaries.
Not reproduced (not attempted): the `edgy -W` recording run and the suites at the merge on the box (fork report 8 §2, §4: the 9 and 6), `cfe_tests.py`'s 11 of 11 and 8 of 8 (I ran my own probes through the same binary), the pin guard's ancestry checks, a parent build of the cerastes front end (none exists; only the tip's ran).
Not determined: nothing in the brief's question.

Two slips of mine, corrected before use: my first classifier asked for "using" in the echoed source line and so tagged the three macro forms OTHER-DIFF (the echoed line is the macro's use; settled by the line diff above); the first series summary printed no file names (a slicing error), rerun with names and the same figures. `ok.sum` also lists `audit-f2/k/k01.c`, `k01.cpp`, `k02.c`: they are `cerastes::ghost` probes and give rc 4 on both stock binaries, so they say nothing here.
