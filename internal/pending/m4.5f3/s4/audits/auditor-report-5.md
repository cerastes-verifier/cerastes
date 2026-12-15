# auditor report 5 (M4.5f3 session 4, Audit LL2): the re-read of the lint's fixes after Audit LL

**Verdict: the four fixes are right, but the lint is NOT CLEAN: 1 blocking, 2 should-fix, 4 notes.**
Each fix does what Audit LL asked, and none admits a shape the audited lint refused (239 probes, 0 flips from refused to admitted).
The blocking item is not caused by a fix. It is the same class as Audit LL's issue 1 and survives fix 1: a lemma call written
inside a `__wf` method is never read by G5, so a cell read in its argument is admitted without the two rows. Nothing is assumed by it.

Tags: [R] read in code or output I produced this session; [I] inferred. Times UTC, 17:53 to 18:08 on 2026-12-14.
Line numbers are those of `scripts/lint_viper.py` (= the frozen copy).

**Read:** `build/m4.5f3/s4/lint_viper.ll2.py`, sha256 `98e9cf1bd57ad92a...`, identical to the working tree's `scripts/lint_viper.py`
at the start and the end [R]. The audited lint, rebuilt as `git show 3e70c9cc:scripts/lint_viper.py` plus
`audit-ll/lint.diff`: sha256 `c45b56cfe055f301...`, Audit LL's [R]. Their diff is 102 lines, 5 hunks: the four fixes and the header
(`audit-ll2/ll2.diff`). Also both reports and the new tests' names (not their bodies).

**Method:** 81 mutated copies of two emitted files of `l2b-full2/vpr/tests` (`memory/lemma_arg_through_instance.c.c23.vpr`,
`annotations/lemma_sum_cat_call.c.c23.vpr`), maps re-keyed, in `audit-ll2/att` (generator `mk5.py`), run on the fixed lint and on
the audited one (`run-new.out`, `run-old.out`, summary `summ5.py`); 6 more in `att2`, `att3`; Audit LL's 158 probes rerun
(`ll2-run1..4.out`). Token check on, one JVM at a time, 12 lint invocations (the first two with the wrong root, discarded). Controls clean under both lints.

**The briefing's command does not run as written:** `python3 build/m4.5f3/s4/lint_viper.ll2.py <file>` ends in
`ModuleNotFoundError: No module named 'run_tests'` [R]; with `PYTHONPATH=scripts` every file is refused for
`needs internal/decisions/0061-*.md`, because `ROOT` is the script's grandparent (`:362`) [R]. I ran `scripts/lint_viper.py`
(same sha256), and the audited lint from `audit-ll2/oldroot/scripts/` with a link to `internal`.

## Issues

1. **BLOCKING (by Audit LL's criterion for its issue 1; older than the fixes). A lemma call in a `__wf` method is not G5's.**
   `scripts/lint_viper.py:17697`: `lint_ghost_locals` skips every method whose name ends `__wf`, and no other rule refuses a
   call statement in a `__wf` body. [R]
   - `att2/W03`: `  f_keep_values__2(p_n__0, sq_one(loc(block_of(p_n__0), offset_of(p_n__0) + 0).v_int))` in
     `f_use_values__3__wf`, no row above, one map entry (`call.precondition`, `internal`) for its line: **clean**.
     `att2/W04`, the same in the lemma's own `f_keep_values__2__wf`: clean. `att2/W05`, a plain-argument call: clean.
     Without the map entry the only problem is the missing entry (`att/W01`, `W02`).
   - The same call in an ordinary method is refused twice by G5, for the `perm` row and the `d_int` row (`att/K2`).
   - The header now says "every call statement of a lemma, however spelled, is G5's" (`:342`). This is a second way around it.
   - The admission is older than Part L: the base lint `3e70c9cc` admits an ordinary call `t__0 := f_add2__0(1, 2)` in
     `f_f__1__wf` of `annotations/pp_gnu_comma_paste.c.c23.vpr` with a map entry, as the fixed lint does (`att3/W11`). [R]
   - What it is not: nothing is assumed; Silicon checks the callee's `requires`. As in Audit LL, the `d_` row is the one check
     with nothing behind it, and that the encoder writes the row pair there is still [I].
   - The encoder writes no call in a `__wf` body: 0 call statements in the 29498 `__wf` methods of the 10527 files of
     `l2b-full2/vpr` [R, census]. So the fix "a `__wf` method's body holds no call statement" costs nothing on the corpus.

2. **SHOULD FIX. Fix 2 leaves the temporary arbitrary at the call when a forward `goto` jumps its assignment.**
   `scripts/lint_viper.py:17592-17610` (`lemma_temp_assigned_above`). [R]
   - `att/T02`: `goto l_skip`, `t__9 := v_n__0`, `label l_skip`, then the call with `t__9`: **clean**. `att/T02b`, the `goto`
     inside `if (v_n__0 == null) { ... }`: clean. One assignment, above the call, same block: all three conditions hold.
   - This is Audit LL's `D05s` (now refused) without braces. Same class as its should-fix 2: nothing assumed, the
     pointer-variable rule of item 16 (d) not identified.
   - Tightening: no `label` or `goto` line between the assignment and the call. Of the 148 emitted lemma calls 4 name a
     temporary, none with a `label` or `goto` between [R, census].

3. **SHOULD FIX. A lemma call with a target named like a local is not G5's.** `scripts/lint_viper.py:17753`: the dispatch
   keeps `am is None`, and `GHOST_ASSIGN_RE` (`:17147`) matches `  v_n__0 := f_keep_values__2(...)`. [R]
   - `att/S13b`: that line with the cell read and no rows: **clean** under both lints. `att/S13` (`t__8 := ...`) is refused
     by G5 now. The new test's "target" twins do not cover a `v_` target [I: the tests pass and this shape is admitted; I did not read them].
   - Should-fix, not blocking, because a lemma has no result: Silver's type checker refuses the call ("wrong number of
     targets"). That is [I]: I ran no Silicon. If Silicon accepted it, this would be blocking.
   - Fix: take `lcm` whatever `am` is (`CallStatement().match(code) if not is_assert`).

4. **Note. L3 and G5 do not read the body's opening line.** `:17105` and `:17741` start at `d.body_line + 1`.
   `{ exhale true` (`att/X11`) and `{ p_n__0 := null` (`att/Y02`) on a lemma's `{` line are refused by the token check alone
   ("a stmt that does not start its line"), by no lint rule. A call there also meets the older call rule (`att/S12`, `Y01`). [R]

5. **Note. A lemma call behind an `assert` on its line is refused by the token check alone.** `att/S08`
   (`  assert true f_keep_values__2(...)`) and `att/S09` (with `;`): G5 is not called (`is_assert`), the older call rule
   is not reached (`CHECK_LINE_RE`, `:18063`); the token check's "2 statements start on this line" refuses. The one other
   problem is a map entry of my own probe. [R for the output, I that a matching map leaves the token check alone]

6. **Note. The recorded mutation output contradicts the fix report; my rerun agrees with the report.**
   `lint-owner-2/mut5.out` (and its copy `build/m4.5f3/s4/mut5.out`) ends `('ll temp target regex loose', 'SURVIVED', 'OK')`; the report says
   all 16 KILLED. The file (17:32:44) is older than the last edit of the tests (17:32:52) and of the lint (17:36:36). [R]
   Rerun on the current files: control OK, 16 of 16 KILLED (`audit-ll2/mut-ll2.out`). [R]
   `ll dispatch old regex` dies of 78 errors (a crash on the group name), not of a twin's assertion.

7. **Note. `python3 scripts/lint_viper.py <directory>` adds one problem, "`.vpr` files but no MANIFEST", for a probe
   directory.** It still reads every file; pass the files to get "N files clean". [R]

## Does each fix do what Audit LL asked

- **Blocking 1 (column 0): yes.** `att/S01` and Audit LL's `G3`, `A20c`, `A22`, `D11u/v/x/y/z` are refused by G5 at the call's
  line. A trailing `;` (`S11`) and a `t__` target (`S13`) are G5's too. [R]
- **Should-fix 2 (the temporary): yes as worded, see issue 2.** Refused: a nested block above (`T01`), a second assignment
  (`T06`), the `else` branch (`T08`), none (`T09`), from a formal (`T10`), at column 0 (`T11`), a loop that reassigns
  (`T12`), the call nested deeper (`T07`), `D05r`, `D05s`. `T00` is the clean control. The new rule accepts a subset of the old. [I, from the code]
- **Should-fix 3 (`exhale`): yes.** Refused by L3: plain, at column 0, with a tab, `exhale(`, inside an `if` block, an `else`
  block and a one-line `if`, on the closing line, over two lines, after `assert true` (`X01`, `X03` to `X05b`, `X09`, `X10`,
  `X11b`, `X11c`; the body's opening line is issue 4). `0exhale` is refused by the digit-glued rule, not by L3 (`X06`). `Exhale` and `EXHALE` are parse errors (`X02`, `X02b`). `quasihavoc`, `quasihavocall`, `apply`, `package` are
  refused by the token allow-list (`X07` to `X08b`). An ordinary method's `exhale` stays clean (`X15`). [R]
- **Note 5 (the marker): yes.** Two spaces, a tab, a block comment before, a trailing space, a `\r`, `///`, a no-break space:
  all refused (`M01` to `M07`). [R]

## Does a fix admit what the old rules refused, or open a new way round

- **No flip from refused to admitted:** 0 of my 81 probes, 0 of Audit LL's 158. The 15 flips of the 158 are all ADMITTED to
  refused, the list the fix report gives. [R]
- **The one candidate regression is refused.** A continuation whose first line ends `)` (`att/S02`) matched the old
  `LEMMA_CALL_RE` and no longer reaches G5 (unbalanced for `CallStatement`). It is refused by the older call rule ("not alone on
  its line", no JVM) and twice by the token check. `S14` (two calls on a line) likewise. [R]
- **Other spellings, all refused:** arguments or the parenthesis on the next line (`S03`, `S04`), a brace glued before or
  after (`S05`, `S05b`, `S16`), after a label on its line (`S07`), after an assignment (`S10`, `S10b`), `\r`, form feed,
  no-break space, vertical tab (`S15` to `S15d`), a block comment before the parenthesis (`S17`), parenthesized (`S18`). A call
  in a nested block or after a label line is read by G5 (`S06`, `S07b`). [R]

## Reproduced, and not

Reproduced [R]: the hashes; the 15 flips; `test_lint_viper.py LemmaTests LemmaWideningTests`: 40 tests OK, 14.7 s (36 and
the 4 new); the 16 mutants; 124 files with a lemma and 148 lemma call statements in `l2b-full2/vpr`, 0 at column 0 (the fix
report says 138; I did not reconcile the counts).

Not reproduced (time box): the full runs over `l2b-full2/vpr` (10527) and `l2/selftest` (4435); `test_lint_viper.py` in full
(2253); `test_lint_mutate.py`; `test_viper_tokens.py`. I did not read the bodies of the 4 new tests.

Not determined:
- Silicon's answer to `att/S13b` (issue 3). One `silicon` run on that file settles it.
- Whether the encoder writes the row pair for a cell read in a lemma call's argument (Audit LL's open [I], unchanged).
- Whether other statements (an assignment, a `fold`) are admitted in a `__wf` body. I tested calls only.

Processes: none of mine is running (`ps` at the end). I wrote no state file: the briefing limits me to `audit-ll2/` and this report.

Paths (under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`):
- this report: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/auditor-report-5.md`
- probes, generators, outputs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/audit-ll2/`
  (`att`, `att2`, `att3`, `mk5.py`, `summ5.py`, `run-new.out`, `run-old.out`, `run-new2.out`, `ll2-run1..4.out`, `ll2.diff`,
  `mut_ll2.py`, `mut-ll2.out`, `old_lint.py`, `base_lint.py`)
- the lint read: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/lint_viper.ll2.py`
