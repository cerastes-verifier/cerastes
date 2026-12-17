BLOCKING 3 (all in Part 1, the lint; each is a shape the ql2 lint admits with which Silicon verifies a wrong program; none is printed by the encoder today; items 1 and 3 are older than this diff, as QL's B4 was; Part 2, the harness: no blocking item, three should-fix, one of them a regression against HEAD)

# Soundness re-read QL2: the lint's fix round and the harness's process-group kill (ql1 45f7271d to ql2 be8d2dd5)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, A = `W/build/m4.6/s3/audit-q` (at `refs/tmp/m4.6-s3-ql2`,
be8d2dd5), Q2 = `W/build/m4.6/s3/auditor-ql2` (all my scratch). The lint under test is `A/scripts/lint_viper.py` (sha256
75bb025d..., the same as `W/scripts/lint_viper.py`); every lint run was the lint as a library, `CERASTES_JOBS=1`,
`PYTHONDONTWRITEBYTECODE=1`, one at a time, and one CLI run over the key probes (`Q2/cli/`, one JVM); Silicon one run at a time with the driver's arguments under `setsid timeout`
(`Q2/sil.sh`), 9 runs in all. Time used: 22:01 to 22:23 UTC. Marks: [R] read in code or output I produced, [I] inferred.

| question of the briefing | answer |
|---|---|
| B1 (the negated clause's guard is `(!L)`) | closed for the negated clause [R]; the same reading of the guard is open for every POSITIVE clause: blocking 1 |
| B2 and B4 (a top-level `?:` in a quantifier's body) | closed for the body of a user quantifier on every line kind [R]; B4's outcome (`assert false` verifies after a trusted call) is still reachable through the clause's guard: blocking 1 |
| B3 (the antecedent `D` pinned) | closed on `requires`, `ensures` and the negated clause [R]; what cannot be seen stays (the width of the range, the tie's constant: notes 8, 9) |
| S7 (the `__wf` framing row is required) | the row is required [R], but it is identified by containment, not by its shape: blocking 2 |
| a new check refuses the encoder's own output | no: 1504 files with a quantifier, 0 refused [R] |
| the probes below through the CLI as well (its token check runs there) | yes: `Q2/cli.log`, 12 files, the faithful three and `g11`, `k2` (requires), `k3` (ensures), `y1`, `z1`, `w02`, `i1`, `i2` clean; only `g14` (`<==>`) and the scratch directory's MANIFEST message reported [R] |
| limit left open (1): `D && path` of `assert` and `invariant` rows not pinned | yes, it is a shape that makes a wrong program verify: blocking 3 |
| limit left open (2): no `?` ban on the `__wf` ghost quantifiers | yes: blocking 2 |
| harness: output lost, exit status changed, a failing test passing | none found [R/I] |
| harness: a child left alive | yes, three ways: should-fix 4, 5, 6; and SIGKILL (note 10) |
| harness: the kill reaches a process the harness did not start | only through pid reuse and one session case (note 11) |

"Today, for the project's own tests": in the three corpora no line has the `?:` or guard shapes below (the counts are
with each item) [R]; the content forms (`|| true`, `&& false`) cannot be counted by shape, and nothing suggests the
encoder prints them [I]. So no test of today is known to be wrongly green by them. Each needs a lowering bug, exactly
as QL's B1 to B4 did; each is shown on a project file with the lint clean and Silicon's verdict changed.

## Blocking (Part 1)

1. **The guard of a positive user-quantifier clause is not identified: a top-level `?:` before the first `==>`
   regroups the whole line, on all four line kinds. It is B1's and B4's mechanism, fixed for the negated clause and
   for the quantifier's body only.** `A/scripts/lint_viper.py:13343` (`contract_line_verdict`: the guard goes to
   `_guard_problem` alone), `:13263-13272` (`_guard_problem`: not empty, no permission, quantifier or labelled `old`; an
   `assert`'s reads no heap), `:11198-11212` (`split_guard`: the guard is whatever stands before the first top-level
   `==>`). Older than this diff (the base lint reads the same way).
   - `Q2/v/g11_trusted_guard_ternary_false.vpr:127` (`scripts/testdata/part_q/trusted_forall.vpr`, the bodiless trusted
     `f_fill_nonneg__1`): `ensures true ? false : true ==> (forall q0: Int :: { loc(block_of(p_a__0), q0) } (D) ==> E)`.
     Lint: CLEAN (`Q2/gen_v.log`). Viper reads `true ? false : (true ==> (forall ...))`, which is `false`. Silicon, with
     QL's two lines after the call (`assert loc(...) != null`, `assert false`):
     `Q2/sil/u1_trusted_guard_ternary_assert_false.vpr` "Silicon finished verification successfully"; the same file with
     the guard `(true) ==>` (`u2_...`) "Assertion false might not hold" at 82.10 [R].
   - Also CLEAN [R]: `g13` (`p_n__1 == 0 ? false : true ==>`), `g17` (`(true) && false ==>`: an empty clause, harmless where it is assumed and an unchecked
     obligation on a proven line; the guard is simply not one parenthesis). The meaning of `g13` and `g17` is by
     reading [I]. `g14` (`(false) <==> (forall ...)`) is clean in the library and refused by the CLI's token check ("the
     symbol `<==>` is not in the allow-list of what the encoder writes"): closed there [R].
   - The other kinds, the guard `true ? true : (G) ==> (forall ...)` (the line becomes `true`), all CLEAN
     (`Q2/gen_g.log`) [R]: `requires` (`base/vpr/tests/memory/forall_guards.c.c++20.vpr:52, 115`), `ensures` of a bodied
     method (`base/vpr/tests/memory/forall_search.c.c++20.vpr:53`: the postcondition is then not proven), `assert`
     (`forall_guards:208, 226`; `q2/vpr/tests/memory/negative/forall_invariant_unframed_read.c.c23.vpr:41, 52`),
     `invariant` (the same file, `:45`). Not run under Silicon (the parse is the one `u1` shows) [I].
   - A positive `ensures` of a `pf_` function is refused today only through S7's guard match (`g01`, `g03`: "no framing
     row ... under the clause's guard"), not by its own guard rule [R].
   - What would close it without refusing the encoder's text [R, `Q2/guards.log`]: every guard of a positive
     user-quantifier line in `base/vpr`, `q2/vpr` and `q3/selftest` is ONE parenthesis that closes at the guard's end
     (assert 2122, invariant 1591, ensures 89, requires 16; no other guard shape, no atom). So: the guard one parenthesis
     closing at its last character, and what follows the `==>` either one parenthesis that is the quantifier or the bare
     `forall` (as `split_guard` reads it now).

2. **S7's rule finds "a row that contains the two framing texts", not the framing row: a row made vacuous still
   satisfies it, and the `__wf` rows have no body-shape rule (lint-owner-3's open limit 2).**
   `A/scripts/lint_viper.py:16013` (the two `in concl` tests), `:16011` (the prior only has to end with `&& GUARD)`),
   `:13041` (`quantifier_body_shape_problem` runs only when `ghosts is None`). This is the 597 lift's own ground: record
   0075 item 14 rests the negated clause on that row.
   - On the lift's must-fail test `tests/memory/negative/forall_not_converse_unframed.c` (`expect: error permission @
     L16`), Viper `q2/vpr/.../forall_not_converse_unframed.c.c23.vpr`, the two framing rows at lines 73 and 74:
     faithful (`Q2/sil/y0_...`) lint CLEAN, Silicon 1 error at the row; consequent `(framing || true)`
     (`y1_unframed_rows_cons_or_true.vpr`) lint CLEAN, **Silicon verifies**; consequent `true ? true : (framing)` at the top
     level of the ghost quantifier's body (`z1_wf_rows_cons_top_ternary.vpr`; Viper reads `(ante ==> true) ? true :
     framing`) lint CLEAN, **Silicon verifies** [R, `Q2/gen_w.log`, `gen_i.log`, `sil/*.sil.log`].
   - Lint only, on `neg_converse_only.vpr:73`, all CLEAN (`Q2/gen_v.log`) [R]: `w02` (`|| true`), `w03` (the row's
     antecedent `&& false`), `w05` (the consequent under a top-level `?:`), `w06` (`?:` inside the antecedent's
     parenthesis), `w07` (`assert true ? true : (PRIOR) ==> (forall ...)`), `w08` (`false ==> framing` inside a
     parenthesis). `w01` and `y3` (`D && path && true ? true : true ==> framing`) are CLEAN too but fail under Silicon
     (the else branch asks the framing outside `D`): fail closed by accident.
   - QL graded S7 should-fix when no wrong program had been shown; with `y1` and `z1` it meets the briefing's rule. A
     test of the project would catch THIS file (a must-fail test turning green fails the suite); the lint is what stands
     for the must-verify programs, where nothing else looks.
   - What the corpus allows [R, `Q2/guards.log`]: all 2745 `assert` rows whose conclusion is one `hvq_` quantifier have
     exactly one top-level `==>` in the body, the antecedent one parenthesis and no `?` outside a parenthesis, in the
     line or in the body: the body-shape rule and the `?` ban can cover `ghosts` rows unchanged. Not determined: whether
     the framing consequent can be pinned exactly (my one regex for `((block == block) && (lo <= off)) && (off < hi)`
     matched 203 of 517 `hvq_pf_..._pre` rows, `Q2/ante.log`; the rest are other rows or other spellings, not examined).

3. **Lint-owner-3's open limit 1 is such a shape: the antecedent of a guarded `assert` or `invariant` row is read by
   conjuncts but is not held to that grouping, and nothing ties it to the clause.** `A/scripts/lint_viper.py:13343`
   (`exact_d` only for `requires` and `ensures`), `:13195-13211` (`carries_type_range` flattens the antecedent by `&&`),
   `:13075` (the body-shape rule asks one parenthesis, not what is in it). Older than this diff.
   - On the must-fail test `tests/memory/negative/forall_invariant_unframed_read.c` (`expect: error permission @ L18`),
     rows 41 (framing `assert` at entry), 45 (obligation `invariant`) and 52 (back edge): faithful (`Q2/sil/i0_faithful`)
     lint CLEAN, Silicon 1 error; `(D && path ? false : false) ==> E` (`i2_rows_ante_inner_ternary.vpr`: the lint sees the
     conjuncts with the type range, Viper reads the whole content as the condition of the `?:`) lint CLEAN, **Silicon
     verifies**; `((D && path) && false) ==> E` (`i1_rows_ante_and_false.vpr`) lint CLEAN, **Silicon verifies** [R].
   - `i2` is the regrouping kind and is cheap: in the three corpora every guarded row (assert 2122, invariant 1591,
     `__wf` assert 2745, ensures 89, requires 16) has a one-parenthesis antecedent with no `?` at the top level of its
     content (`Q2/ante.log`) [R]; not determined for the unguarded rows (my script does not split them). `i1` is the
     limit proper: pinning `D` would not close it, `path` has to be tied to the clause (lint-owner-3's "peeling").
   - For an `invariant` that is the user's clause itself (`arrays_fill.c.c23.vpr:65`, `D` exact in the text) a wrong `D`
     errs to a weaker or a proven-stronger invariant: fail closed [I]. The harm is on the obligation rows, as shown.

## Should fix (Part 2, the harness)

4. **Regression against HEAD: `scripts/mutate.py`, `scripts/regen_vpr.py` and `scripts/rejections.py` now leave their
   tools running when they are stopped.** They call `rt.run_tool` from a thread pool (`mutate.py:1853, 1932`,
   `regen_vpr.py:100, 158`, `rejections.py:265, 393`) and their `__main__` installs no handler (`mutate.py:2131`,
   `regen_vpr.py:177`, `rejections.py:429`; `install_stop_handlers` is called only at `run_tests.py:3564` and
   `viper_mutate.py:876`). Since `start_tracked` (`run_tests.py:2575`) puts every tool in a session of its own, a signal
   to the script's group (GNU `timeout`, Ctrl-C, a hangup, `kill -- -PGID`) no longer reaches `cerastes verify`, whose own
   handler (`src/driver/verify_main.cpp:378-396`, `silicon_signal_cleanup` at `silicon.cpp:289`) used to kill Silicon's
   group. None of the three scripts handles a signal itself (grep: no `signal.`, `killpg` or `KeyboardInterrupt` in them) [R]. Shown with a stub of the
   same form (`Q2/h/libuser.py`, a thread pool over `rt.run_tool`, no handler) under `timeout -s TERM 3`
   (`Q2/h/libuser.log`): with HEAD's `run_tests.py` the tool is gone, with ql2's it is ALIVE [R]. `mutate.py` is the one
   that runs real Silicon with `-j`. Either install the handlers in those three `__main__` blocks (with the twin tests
   `NothingLeftBehindTests` has for the other two), or install them where the first tool is started.
5. **After a normal exit only the tool's group is killed, not its session, and the driver starts Silicon in a group of
   its own.** `run_tests.py:2630` (`kill_process_group(proc.pid)`), `viper_mutate.py:495`; `src/driver/silicon.cpp:173`
   (`posix_spawnattr_setpgroup(&attr, 0)`). A driver that dies while Silicon runs (a crash, the OOM killer) leaves java
   and z3: `Q2/h/exp.log` E1, a tool that starts a child with `process_group=0` and is killed: `run_in_group` returns
   -9 and the child is alive [R] (at a timeout it is killed, E1b). The docstring's "a Silicon that outlives the driver
   is killed before the output is read" (`run_tests.py:2615-2617`) does not hold, and no test has the case
   (`test_run_tests.py:397` is a child of another session, at a timeout). Everything the tool starts without `setsid`
   stays in its session, orphaned or not: killing by session id (the table's `sid == proc.pid`, repeated until none is
   left) closes this and item 6.
6. **The tree is read once and then killed: what a victim starts in between is missed** (`run_tests.py:2535-2558`). `stop_everything` and a timeout snapshot `ps`, then kill by pid and group; a
   driver that spawns Silicon, or a nested harness whose worker starts a tool, between the snapshot and its own death
   leaves that child (reparented, so the last sweep `kill_process_tree(os.getpid())` at `:2595` does not see it either).
   Measured with a tool that starts a child in its own group every 2 ms and is killed at `run_in_group`'s timeout
   (`Q2/h/race2.py`, `race2.log`): 4 or 5 children alive after each of 5 tree kills [R]; at one child every 20 ms, 0 in
   5 trials (`race.log`): a window of about 10 to 15 ms per kill. The driver starts Silicon once a run, so the chance is
   small per tool and adds up over the tools in flight at a stop [I]. The session sweep of item 5 closes it for
   everything but a child that calls `setsid` itself.

## Notes

7. Reproduced refusals (`Q2/rerun_ql.log`): every QL probe that was clean at ql1 is refused at ql2 (`n01` to `n07`,
   `n09` to `n12`, `n18`, `n30`, `n41`, `n42`, `p07`, `p09`, `p30`, `p41`, `t1`); `n08` (the range of `__int128`) stays
   clean, as QL said it must. My variants of B1 to B3 (`Q2/gen_v.log`): 16 guard forms (4 of them only through S7's
   guard match, note 9), 5 tail forms, 5 body forms and 8 antecedent forms refused; the faithful files clean.
8. Admitted and equal in meaning or fail closed [R]: `c01` (the index `+ 0`), `c07` (the bound `(-0)`), `c13` (a tie
   `+ 7`: the constant cannot be read, as the docstring says), `c02` (the range of `unsigned char` for a `size_t`
   variable: under `!` a narrower `D` is a stronger claim in a proven position).
9. `(!true)`, `(!(result ? false : true))`, `(!(result || true))`, `(!(result && false))` as the negated clause's guard
   (`a01`, `a03`, `a04`, `a13`) pass `negated_ensures_problem` and are refused only by S7's guard match against the
   `__wf` row: `L` is not knowable, as lint-owner-3 lists; a bug that printed the same wrong `L` in both places passes.
10. The harness killed with SIGKILL leaves every tool in flight (no handler can run); each then ends by itself (the
    driver's own Silicon timeout) [I]. Before the change a SIGKILL to the group took the drivers and left their
    Silicon, so neither is clean. If a kill of last resort must clean up, the session ids are the handle: write them
    to a file of the run for a cleanup script (`pkill -s`).
11. A kill that reaches a foreign process, all by reading [I]: (a) `kill_process_group(proc.pid)` runs after the leader
    is reaped (`run_tests.py:2625-2630`, `viper_mutate.py:482-495`): if the group is empty the pid is free, and a new
    process that became a group leader under that number in those microseconds would be killed (needs a pid wrap;
    `waitid(..., WNOWAIT)`, kill, then reap closes it); (b) the same for a pid of the `ps` snapshot that exited and
    was reused before the kill; (c) `stop_everything` kills every process whose session id is the harness's pid
    (`:2550`): only if the harness leads a session it did not create (a session-leading shell that `exec`s it). The
    harness's own group is never killed (`:2527`) [R, the helper's test].
12. Output and status [R, `Q2/h/exp.log`]: exit status 7 and 3 MB on each stream intact (E2b), a signalled tool is -11
    with its output (E2c), stdin is empty (E2d), a timeout still raises `TimeoutExpired` (`NothingLeftBehindTests`).
    Changed on purpose: what a straggler of the tool's group writes after the tool exits is no longer read (E2: `early`
    against `early`, `late` before); no tool of the project does that [I]. `run_silicon` and `run_frontend` now decode
    UTF-8 with replacement and without newline translation where `text=True` used the locale and universal newlines;
    `run_tool` decodes as before. The output goes to files under `TMPDIR` (`:2621`): where that is full or over quota
    the output is cut; `evaluate_verify` (`:1885-1960`) then fails closed on the exit status and the one `verified` line,
    except that an unexpected warning on a cut stderr would not be seen [I].
13. Small [R/I]: SIGHUP has a handler and no test (`test_run_tests.py:452`); `viper_mutate.py:479` does not pass
    `stdin=subprocess.DEVNULL` as `run_in_group` does; `stop_everything` catches `OSError` and `ValueError` around the
    flush (`:2599`), not the `RuntimeError` of a re-entrant flush of an interrupted write, after which it would not reach
    `os._exit` (the tools are already killed by then) [I]; a stopped run leaves its temporary directories (`os._exit`);
    `walker_oracle.py:1921` is still a plain `subprocess.run` (the mutator's own note); `check_doc_examples.py`, `lintcmp.py`
    and `lint_viper.py` import `run_tests` and call none of its `run_*` functions (grep) [R].

## Reproduced

- `test_lint_viper.py QuantifierReReadTests NegatedQuantifierTests` in A: 21 tests OK, 37 s (`Q2/lint-tests.log`).
- `test_run_tests.py NothingLeftBehindTests` in A: 19 tests OK, 27 s (`Q2/nlb-tests.log`); no `sleep 600` left after it.
- The corpus as a library (`Q2/corpus_ql2.py`, lint-owner-2's script pointed at A): `base/vpr`, `q2/vpr`, `q3/selftest`,
  "files with a quantifier: 1504, refused: 0" (`Q2/corpus_ql2.log`).
- QL's 31 probe files against ql2 (`Q2/rerun_ql.log`), as note 7.
- The driver starts Silicon with its own process group and cleans it up in its signal handler (read).

## Not reproduced

The whole `test_lint_viper.py` (2368), `test_lint_mutate.py`, `test_viper_tokens.py`; the CLI lint over the three
directories (the library run above covers the files with a quantifier, not the MANIFEST messages); lint-owner-3's 45
mutants and its four "equivalent mutant" arguments; the whole `test_run_tests.py` and `test_viper_mutate.py`; the
mutator's weakening by hand (the handlers removed); anything on macOS (`ps` without `sid`); a real `run_tests.py` or
`mutate.py` run stopped by a signal (the stub of item 4 stands for it).

## Disclosure

I wrote nothing in the repository or in A (every Python run with bytecode writing off; `A/scripts/__pycache__` is
older than my run; the blobs of A's `lint_viper.py`, `run_tests.py`, `viper_mutate.py`, `test_run_tests.py` and
`test_lint_viper.py` are those of `refs/tmp/m4.6-s3-ql2`, checked at the end). `W/scripts/__pycache__` appeared during my
run (22:05 to 22:09 UTC, `check_doc_examples`, `ci_profile`, `edg_tree`, ...): another session's, none of my commands
imports from `W/scripts`. All files of mine are under `Q2/`: `rerun_ql.py`, `gen_v.py`, `gen_w.py`, `gen_i.py`, `gen_g.py`,
`guards.py`, `ante.py`, `corpus_ql2.py`, `sil.sh`, their `.log` files, `cli/` and `cli.log`, `v/` (probe files), `sil/` (the Silicon files and
logs), `h/` (`exp.py`, `libuser.py`, `race.py`, `race2.py`, their logs, copies of HEAD's and ql2's `run_tests.py` under
`h/base`, `h/new`), `tmp/` (the
tests' `TMPDIR`). Processes: 9 Silicon runs, two test runs, the corpus run and the `sleep` children of the harness
experiments (`sleep 271` to `279`), all ended or killed by pid; `ps` shows none of mine.
