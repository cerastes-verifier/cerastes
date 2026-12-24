# M4.7 Function pointers, sessions 6 to 8 (three sessions; a fourth if Part B's audits run over): plan

Saved in the repository as `.claude/plans/m4-7-sessions-6-to-8.md` (§9). W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`.

## Context

M4.7's planned parts are built (five sessions, record 0076 accepted). On 2026-12-23 the owner answered the row's open
questions with "fix all of these as another session of M4.7 or two before we move onto 4.8", and asked for the
self-tests of `check.sh` in parallel as the first item. At this planning he widened both: **every step of the full
check should run in parallel** (the check takes about four hours on the box and grows), and question 803 takes both
of its neighbours (answer 806), which makes three sessions. What the sessions give:

- **The full check, every stage parallel** (Part K): today 68 minutes of self-tests (measured), about 30 of corpus
  lint and an estimated 10 of self-test lint run on one core each, whatever `CERASTES_JOBS` is.
- **Question 738, the one unsound item** (Part S): a function of another file can return a handed-out `static` local
  as a pointer to any other type through a `void *`; cerastes takes the two for two objects and verifies a false
  `check` (`internal/pending/m4.7/s3/probes/q738_this.c`, `q738_other.c`).
- **Five fail-closed limits a user meets with lists by reference and callbacks:** arguments beside a list (803), two
  lists in one contract (801), a list built in a loop (803), a table as a callback type's parameter (800), what a
  predicate says about a callback (740).

**The owner's answers at this planning (2026-12-24, the question dialog; logged as 804 to 807):**
- **804** The 24 `expect:` changes of 738's fix are approved (Flips, §1).
- **805** 801: both pinned false alarms become `verified`; pairs of two *different* nullable predicates are opened
  too if spike S64 passes, else pinned for M8 and the owner is told.
- **806** 803 is built with both neighbours: a pointer read as an argument (`nodes_dispose(n->next)`), and a loop in a
  function that holds the list through its parameter (`for (...) push(n, i);` beside `nodes(*n)`), after a spike; if
  that spike fails it is pinned for M8 and the owner is told. Three sessions.
- **807** Auditors: Fable at `xhigh` for every round on new verifier semantics (S, A, L, B1, B2, Q); Opus at `xhigh`
  (`model: opus` on the Agent call) for Audit K, Audit T, Audit D and every re-read scoped to a fix.

**Settled by the planner, for the owner's review** (each fail closed or without soundness content):
- **808** Stages keep their order and the check still stops at the first red stage; each stage is made parallel
  inside. Stages are not run side by side: the tests stage owns the job budget, the later stages read its output, and
  the harness's own tests pin the order. Running the self-tests beside the tests stage is noted for a side session.
- **809** 738 is closed by the refusal, not by "the cover takes every pointer output": for an output of another type
  the cover could only withhold the permission where the result is the local, and no contract can say that it is
  not, so every use of such a result would be a `permission` error at the use instead of one message at the
  declaration.
- **810** Part A's argument is a pure read only: a call, an assignment, `++`/`--`, a comma and a read through an
  `owning` link beyond record 0073 item 11 stay refused (M8).
- **811** Only record 0076 item 17's local and the place `*n` are opened beside a predicate loop; every other cell
  (record 0070 item 11's `pred_loop_reject_cell_*` pins) stays refused.
- **812** `internal/notes/m4.7.md` said the parallel self-tests need no edit of a test file. They do:
  `scripts/test_check_parts.py` and `scripts/test_run_tests.py` pin `check.sh`'s command lines and their order. Those
  pins are rewritten to pin the same properties (Part K), read by Audit K.
- **813** Not built: a keep-going mode of `check.sh` for a time limit under load (`internal/notes/m4.8.md`).

**Estimate:** three sessions against the "1 (2)" of `plan.md`'s row before answers 805 and 806. Each status entry
reports sessions used against three; a fourth is told to the owner the moment it is foreseen, a fifth is a question.

## 0. Start (each session)

- **Worktree** W, branch `m4.7`. Scratch `build/m4.7/s<n>/` (reports, state log, frozen binaries); kept reports go to
  `internal/pending/m4.7/s<n>/`. Tools: `internal/pending/m4.7/s5/tools/` (`memrun`, `snap.sh`, `cutw.sh`,
  `land.sh`, `proof.sh`, `baseline.sh`, `rejtexts.py`, `mkwt.sh`); copy what is used to `s<n>/tools/`. Never `cd`
  into another worktree (`git -C`, absolute paths).
- **Session 6's base is the joined tree** (S12 + M5b's fixes of 1020 and 1021 + this row; `s12` at `2107d8544d` or
  later). First: `git -C /home/matt/Documents/cerastes/cerastes merge-base --is-ancestor 2107d8544d main`.
  - If `main` holds it: `git -C W merge main`. Conflicts are documents only: take `main`'s `internal/handoff.md`
    whole (the newer state) and, where it still names this planning as a next step, correct those lines from this
    branch's handoff (the planning is done: this plan); keep both sides' lines in `plan.md`, `internal/notes/*.md`, `internal/questions.md`
    and `internal/status.md`; this plan file is ours alone. Any conflict in `src/`, `tests/` or `scripts/` is a stop.
  - If it does not: tell the owner at once (push, text, 15 minutes). The default after the timer: merge `s12`'s tip
    into `m4.7` and go on; nothing of `main` is touched, and a later fix on `s12` is merged again before the proofs.
- Then: `git -C W submodule update --init` (the EDG pin moved to `c8a18a5c47`), `scripts/bootstrap.sh --build-only`
  under `flock build/m4.7/build.lock`; the frozen base in `build/m4.7/s<n>/frozen/base/` (README written last); the
  baseline (`regen_vpr.py --out`, the VIR self-test's files, `rejections.py`) for every differential; the watchdog
  (`internal/pending/m4.6/s3/watchdog.sh`); a `memrun` slice of the session's own name.
- **Read before acting:** this plan; `internal/handoff.md`; record 0076 items 8, 13 to 17 and "Not built"; record
  0069 item 4; 0070 item 11; 0074 item 10; 0016 items 8, 14, 15 (Part K); in session 7 also 0038 "Amended by S12",
  7a. Reports are read only where a part cites them.
- **Record text before code** (invariant 6): the orchestrator files §2's items as "Amended by sessions 6 to 8" in
  record 0076, with pointers in 0069, 0070 and 0074, and item 16 in record 0016; a session files the items of its
  own parts. **Advisor checkpoints:** each record item before its code; a spike outcome outside its table; each
  session's close.
- **Sessions 7 and 8** merge `main` again if it moved (documents; the same rule), and start from the handoff.
- **Line numbers in this plan** are of `m4.7` at `225bb99e`; after the merge find each place by its sentence or its
  function's name.
- **Question numbers:** sessions use 820 to 899 (M5b has 1000 to 1049, S12 1100 to 1149).

## 1. Scope, with each form's consumer

| Part | Form | Consumer |
|---|---|---|
| K | every stage of `check.sh` runs its work in parallel | the owner, 2026-12-23 and this planning |
| S | a handed-out `static` local is refused beside any output of another type | 738: "Fix it now" |
| A | an argument beside an instance that is a pure read: `-1`, `i - 1`, `p->v`, `a[i]`, `n->next` | 803 (b); 806 (1) |
| T | a function type's parameter `K **` or `K *const *` | 800 (b) |
| L | two instances in one clause list, over plain parameters and over places; two different nullable predicates | 801; 805 |
| B1 | a predicate loop over item 17's local: `push(&head, i)` in a loop; a getter over the local in the invariant and in a `check` | 803 (b); the tutorial |
| B2 | a predicate loop in a function that holds `owns(*n) && nodes(*n)` | 806 (2) |
| Q | a predicate's clause `p->cb == NULL`; `p->cb == f`, `!= f`; a getter that returns or compares the callback | 740 (c) |
| D | the pages, the tutorial's example of a list built in a loop, record 0076 "As built", the row's close | invariant 8; record 0049 item 4 |

**Flips** (pre-approved by listing; the owner's word where an accepted program changes its outcome). `M` =
`tests/memory`, `N` = `tests/memory/negative`.
- **S (answer 804):** `verified` becomes `rejected cerastes-unsupported_declaration` at the local's declaration in
  `M/static_local_ext_{enum_other_width, hidden_block_other_type, hidden_block_struct_output, loaded_other_type,
  loaded_other_type_handed_out, sign_other_width, tagless_one_tag, tagless_other_count, tagless_other_name,
  tagless_other_width, tagless_two_tags}.c`, `M/fnptr_cell_static_other_type.c` and `M/fnptr_cell_static_other_type_cpp.cpp`
  (13; their `native-ok` line goes with it). Deleted: the eleven twins `N/static_local_ext_<the same names>_{checked,leak}.c`.
  Not in the list and expected unchanged: `static_local_ext_sign_char_signed.c` and its twin (one type in VIR),
  `N/fnptr_cell_static_other_type_wrong.c`, `N/fnptr_cell_static_other_type_unknown_cpp.cpp`, the 59 neighbours of
  the survey. **A file outside the list that changes is a stop for the owner** (invariant 1); so is a listed file
  that does not change.
- **A:** `N/pred_reject_call_stand_alone_forms.c`, its line L73 (`cell_set(c, v + 1)`); by table A0 also its L81
  (a global read) and `N/pred_reject_call_address_taken_argument.c` L51. Their forms move to positive tests; the
  later `@ L<n>` of the file follow the deleted lines. L87 (a nested call) and the eight stand-alone pins stay. The
  `own_tree_reject_callarg_*`, `own_tree_reject_*_macro` and `own_tree_reject_holder_deep` pins stay (0073 item 11).
- **T:** `N/fnptr_tab_reject_grant_type.c`, `N/fnptr_kconst_reject_fn_type_param.c`. The higher-order pins stay.
- **L (answer 805):** `N/pred_rec_pair_two_nulls.c` and `N/pred_seq_pair_call_two_nulls.c` (`error permission @ L66`)
  move to `M/` as `verified`; `N/pred_place_reject_second_instance.c` (three lines) and the self-test case
  `pl_rej("second_instance")` are retired, their forms become tests. The same-object errors stay
  (`pred_rec_pair_same_pointer`, `pred_rec_pair_companion_alias`, `pred_rec_swap_same_pointer`,
  `pred_swap_alias_call`, `pred_return_aliased_results`, `own_nodes_pair_same_folder`, `own_tree_pair_same_tree`).
- **B1:** `N/pred_addr_reject_loop.c`, `N/pred_addr_reject_loop_beside.c`; the self-test cases
  `pl_inst_arg_address_taken` and `pl_carrier_address_taken_local` as far as they are item 17's local.
  **B2:** `N/pred_place_reject_predicate_loop.c`. The `pred_loop_reject_cell_*` pins stay (811).
- **Q:** `N/fnptr_pred_reject_clause_equal_null.c`, `..._clause_equal_designator.c`, `..._clause_designator.c`,
  `N/fnptr_pred_reject_getter_reads_callback.c`, the self-test case `fnptr_pred_rej_getter_reads_the_callback`.
  `_clause_not`, `_bare`, `_star`, `_two_members`, `_twice` stay.
- A flipped pin's new `expect:` line is what its program does (question 160: corrected after its first run, listed
  in the status entry). No golden file changes.

**Existing programs whose Viper changes, by rule** (anything else is a stop): Part L only: the programs whose
contract or call holds exactly two instances of one nullable predicate, or two instances of two predicates, in one
clause list (thirteen tests of one predicate found by the planning's text scan, `M/pred_{get_framing_other_instance,
get_swap, leak_exemption, loop_pair, rec_get_stack_pair, rec_pair, rec_stack, return_two_results, swap_two_instances,
two_chunks_alias, two_chunks_disjunct, two_chunks_unfold}.c` and `M/verifast/cell.c`, with their twins; the
differential gives the exact list, and a script shows that each diff is the row replacement of §2 item 22 and
nothing else). Parts S, A, T, B1, B2 and Q change no existing program's Viper.

**Not built** (pinned at once, home M8 unless said): a call or an effect in an argument beside an instance; three
or more instances in one clause list (strict rows stay); two different predicates in a loop invariant; a predicate
loop beside any other cell or atom; an instance over another loaded place (`nodes(s->head)`, `n[0]`, `**pp`); a
function type whose parameter or result is itself a function pointer; a member with two value clauses, `||` between
them; a getter with a callback result that code calls through; a call through the value a getter returns;
`check.sh`'s stages side by side and its keep-going mode; the corpus lint's grouping pass (answer 659) and Audit
QL2's D1, D2, N1 (the lint side session keeps them).

## 2. Rule text (revised only by the tables below and the audits)

**Record 0016, item 16: every stage of the check is parallel.**
- `step` lines, their order, the `runs` conditions and "stop at the first red stage" are unchanged. A stage may run
  its commands or its units at once; its output is printed per unit, in a fixed order, after the unit ends.
- **The self-tests:** `scripts/run_selftests.py` holds the table of suites (today's twelve, in today's order, and its
  own test file). It fails when the table is not exactly the `scripts/test_*.py` files on disk. It lists every test
  id of every suite (one listing process per suite), cuts them into units (a `TestCase` class; a class in the
  runner's split table is cut by test index and pays its `setUpClass` in each part), runs the units in a pool of
  `--jobs`, else `CERASTES_JOBS`, else `run_tests.py`'s `default_jobs()`, each unit in its own process with the
  caller's environment (`CERASTES_REQUIRE_E2E` included). **Classes that measure time run alone after the pool is
  empty** (a named list; a name that matches no class fails the run): `NothingLeftBehindTests`, `VprLockTests` and
  the 10-second waits of `test_run_tests.py`, `ProgressTests` and the tool-failure timeout of `test_mutate.py`,
  `FormTests.test_a_timeout_is_refused` of `test_viper_tokens.py`; Step K0 completes the list.
- **No test is lost:** for each suite, the ids run are exactly the ids listed, each once (compared as sets and by
  count); a unit that exits non-zero, dies by a signal, prints no tally or reports another set of ids makes the
  stage red and is named. The last lines are one per suite, in table order: tests run, failures, errors, skips,
  expected failures, units, seconds. `--serial` runs the suites as before (one process each, in order).
- **The lint:** `lint_viper.py` runs its per-file rules in a pool of processes (`--jobs`, else `CERASTES_JOBS`, else
  `default_jobs()`); problems are printed in input order, byte for byte as the serial run; the directory-wide
  checks (the manifest, stale files, the empty set, the run id) and the token batch stay in the parent, once. A
  file whose result does not arrive is an error (exit 2), never "clean"; the clean line counts results received.
- **The other loops** that Step K0 times at 60 s or more on one core get the same treatment (candidates:
  `check_edg_options.sh`'s 386 front-end runs, `mutate.py --validate`, `run_tests.py --check-headers`,
  `format.sh --check`); `walker_oracle.py` reads `CERASTES_JOBS` (its 8 stays the default when unset).
- Sessions' own lints stay at `CERASTES_JOBS=1` unless the orchestrator gives a share (the handoff's §4).

**Record 0076, "Amended by sessions 6 to 8".**

19. **(C) goes by every type** (738; amends item 8). A handed-out `static` local is refused at its declaration where
    a function without a body, a dispatcher or a `fnptr_ext_<k>` that carries its atom has an output atom the cover
    does not list exactly: the atom is reached through no load, is no range atom, and its pointee type is exactly
    the local's type (the whole object) or exactly the type of scalar leaves that the cover lists, with no array
    element and no inexact twin of that type. **An output of any other type refuses the local**: through a `void *`
    a function of another file returns the local's address as a pointer to any type with no diagnostic, and the
    typed model takes the two for two objects. In code: `static_unclear_output` (`src/vir/vir.cpp`) loses its
    `has_sub_object` filter; `same_for_output` then only chooses the message. `check.cpp` recomputes it through the
    same helper. The message names the other function, its output and the way out (a file-scope variable).
    *Table S0* (edg-backend, before code): for each kind of output site of a function without a body (result,
    formal without a `requires` atom, through a load, a range, a string atom, `live`), of a dispatcher and of
    `fnptr_ext_<k>`: is it in `output_sites`, and what does the new test answer. An output that the table shows
    escaping the test is a stop.
20. **An argument beside an instance** (803; amends 0069 item 4's last sentence). An argument that is not a constant
    or an unmarked variable whose address is not taken is read into a local the reader makes, declared before the
    statement in argument order (`pending_decls`, `arg_subst`: record 0073 item 11's mechanism, generalized from
    `link_argument_local`), when it is a **pure read** of integer, `bool`, enumeration, character or pointer type:
    constants under operators, arithmetic, comparison, logical and conditional operators, integer casts, reads of
    variables (a global or a local in memory included), `p->m`, `s.m`, `a[i]`, `*p`. Every rule of such a
    declaration applies and its errors are reported at the argument. The call's rows then see a constant or a plain
    local, so **`check.cpp`'s rule and the lowering are unchanged**. Refused as before: a call, an assignment,
    `++`/`--`, a comma, an address other than items 15 and 17's, a read through an `owning` link beyond 0073 item
    11, an `owning` or marked variable. The argument of a place parameter (items 15, 17) is unchanged.
    *Table A0:* each form's IL node in C23 and C++20 (`-1` is an operation in C), and for each Flips line of A
    whether the program written with the local is accepted today.
21. **A table as a function type's parameter** (800). `fn_routine_signature` accepts a parameter `K2 **` and
    `K2 *const *` as item 10 has them for a function (answer 749), K2 another function type; the type's contract may
    hold a range atom and a quantifier over it. Item 8's walks follow K2 through the table: a caller through K1
    gets the marked edges to K2's implementers, and `fnptr_ext_<k1>` carries what a call through K2 carries.
22. **Two instances in one clause list** (801; amends 0069 item 4, 0074 item 10 and item 13's "one instance").
    For exactly two instances `P(a)`, `P(b)` of one nullable user predicate in a `requires` or an `ensures`, at a
    call and at a return: the pair's `!=` row and the later instance's held row become the one row
    `(a != b || a == null) && perm(P(b)) >= (a == b ? 2 * write : write)`, and the function's leak bound becomes
    `perm(P(x)) <= (a == b ? 2 * write : write)`. For two instances of two different predicates the pair row
    becomes `a != b || a == null` and nothing is counted (S64). Over places (`nodes(*a) && nodes(*b)`,
    `nodes(*n) && nodes(m)`): each instance has its `owns` atom before it, and **the separation row stands for each
    place against each instance** (`v != null ==> lvloc(block_of(v)) != lvloc(block_of(place))`). Three or more
    instances keep the strict rows. The spike's runs: `internal/pending/m4.7/s5/il-analyst-c-report-1.md`.
23. **A predicate loop over a list held by reference** (803; amends 0070 item 11 and item 17's refusal).
    (B1) In a function with item 17's local `x`, a loop's invariant may hold `P(x)`: the instance of the value the
    cell holds at the loop's head and at its back edge, the cell's permission stated before it; the body may call
    with `&x`; a getter over `x` may stand in that invariant and in a `check` (read as the cell's value there). A
    predicate loop that does not name `x` leaves the cell and its instance in the frame.
    (B2) In a function whose `requires` holds `owns(*n)` and an instance over `*n`, a loop's invariant may hold
    `cerastes_owns(*n) && P(*n)` in that order; the loop carries the cell as a parameter atom's place and the
    instance as item 16's unit, with item 16's separation row at the entry and the back edge. In both, the back
    edge's leak row is 0070 item 11's with the cell's value as the instance's argument, and a `return` inside the
    loop lands by record 0038 item 7a.
24. **What a predicate says about a callback** (740; amends item 9). A member clause may be `p->cb == NULL` (the
    fold row and the conjunct with `== 0`); `p->cb == f` and `p->cb != f`, `f` a function: the clause is a
    conversion site of item 4 (its refusals apply, `f` is an implementer and escaped, the type's proof is reported
    at the clause). A getter may return the member (`K *` result, `cerastes_unfolding(P(p), p->cb)`) or compare it
    with `NULL` or a function; its value is used in contracts only. One clause per member stays.

**The spikes** (il-analyst-2, hand-made Viper on the emitted text of the nearest accepted program, as
`il-analyst-c-report-1.md` did; two Silicon runs at a time through `memrun`; each wrong twin fails at the row named,
each right one verifies, `assert false` at each body's start and end fails):
- **S64** (session 6, before Part L's code): two different nullable predicates, both null; one null; equal and not
  null (fails at the pair row); a caller that holds one instance only.
- **S63** (session 6, in the background; its outcome opens session 7): (a) B1: `build(k)` with `push(&head, i)` and
  a count; twins: the invariant without the instance, a node leaked in the body, a wrong count, `head = NULL` in the
  body with the list dropped, a `return` inside the loop that hands the list back and one that leaks it; (b) B2:
  `fill(n, k)`; twins: the cell is a node of the list it holds (the separation row), the list freed and `*n` left
  dangling, `n` assigned in the loop; (c) a loop over another list beside the local.
- An outcome outside these lines goes to the advisor; B2 or S64 failing is the pin of answers 805 and 806.

## 3. Session 6: Parts K, S, A, T, L

Lanes run at once; `encode.cpp` belongs to the edg-backend, `lower.cpp`, `vir.cpp` and `check.cpp` to the il-analyst.

**Part K (Commits K1 to K3; no file of `src/`).**
- *Step K0* (harness-owner, 30 minutes): time each command of the stages lint, edg configuration, walker oracle and
  docs and the VIR self-test's generation on the frozen base; list the classes of `scripts/test_*.py` that assert
  on time. Known already: `test_run_tests.py` 1,206 s, `test_lint_viper.py` 1,733 s, `test_lint_mutate.py` 821 s,
  `test_viper_tokens.py` 91 s, the other eight 207 s together (`test_check_parts.py` 118 s of them); the corpus lint
  about 30 minutes (`internal/notes/side-sessions.md`, last section).
- *K1* (harness-owner): `scripts/run_selftests.py` and `scripts/test_run_selftests.py` (fake suites: a dropped id, a
  duplicate, a worker killed, a failing test, a suite file not in the table, a listed timing class that does not
  exist: each red). `check.sh`: the twelve `python3 scripts/test_*.py` lines become one; the `export` stays where it
  is. `scripts/test_check_parts.py` (`DEFAULT_COMMANDS`, the test that the twelve are contiguous) and
  `scripts/test_run_tests.py` (`check_sh_problems` and its mutation fixtures) are rewritten to pin: the one line, its
  place between the export and the tests stage, and that the runner's table holds every suite. `tests/README.md` and
  `CLAUDE.md`'s command list name the runner; the session's box scripts are written against the new `check.sh`
  (session 5's `box-rest.sh` patches the twelve lines by their text and no longer applies). *Proof:* per suite, the parallel run's counts, skips and expected
  failures equal the serial run's of the same tree (read from the joint check's log if it is of the base tree, else
  one `--serial` run in the background); three parallel runs at 16 jobs, all green.
- *K2* (lint-owner): the pool in `lint_viper.py`, its tests in `test_lint_viper.py`. *Proof:* serial and 8-worker
  output byte-identical over the regenerated corpus, `build/vir-selftest`, `scripts/testdata` and a corpus of
  refusing files (`lint_mutate.py`'s mutants, at least 200); the per-file results of a serial run in reversed file
  order equal the forward run's (no state between files).
- *K3* (harness-owner): the loops of K0's list; `walker_oracle.py`'s job count.
- **Audit K** (Opus, 60 minutes, on the snapshot of K1 and K2): can a test not run and the stage be green (an import
  error in a worker, `load_tests`, generated classes, `subTest`, a unit that is killed)? Can a file not be linted and
  count as clean? Do the rewritten pins of the two harness suites still fail on each mutation their old forms
  caught? Is any per-process state of the lint order-dependent?
- *Target:* on the box at 24 jobs every stage but `tests` and the VIR cases' Silicon run ends in 20 minutes together
  (from about 110).

**Part S (Commit 11; 738).** il-analyst: item 19 in `vir.cpp` (first, 30 minutes), `check.cpp`'s message.
edg-backend: Table S0, the refusal's text in `refuse_handed_out_static`. test-mutator: the Flips of S; the probe
pair as `N/static_local_ext_other_type_void.c`; positives that still verify: an exact-type output, a function
without a body with no output, a local nobody hands out beside an output of another type; a dispatcher's and a
`fnptr_ext`'s output of another type (rejected). *Proof:* the rejection differential shows exactly the 24 files;
every other program's Viper byte-identical. Pages: `memory.adoc` 1773 to 1781, `verifying.adoc` 1672 to 1675 (what
is still trusted: a function without a body meets its contract). **Audit S** (Fable, 60 minutes): every way an
address of the local reaches an output of a function without a body, against Table S0; the handed-out test itself
unchanged; no accepted program outside the list changed its outcome.

**Part A (Commit 12; 803 arguments).** edg-backend: Table A0; `instance_call_stands_alone`,
`instance_call_argument_ok`, the generalized `link_argument_local`. il-analyst: nothing unless a self-test case
shows `check.cpp` seeing a new shape (then a stop: item 20 says it does not). test-mutator: about 20 files
(`M/pred_arg_*.c`): each form of item 20 with a `push(&head, E)` and a plain `f(a, E)`; twins: the read is an error
itself (`p->v` without permission, `a[i]` out of range, overflow in `i - 1`), reported at the argument; the value
used is the one before the call; the pins of the refused forms. *Proof:* byte-identical regeneration; each new
positive's Viper equals the Viper of the same program written with the local (a script renames the local). **Audit
A** (Fable, 45 minutes): no effect is moved ahead of the call; positions; `owning` links.

**Part T (Commit 13; 800).** edg-backend: `fn_routine_signature`, the walk of item 8 through `K2 **`. il-analyst:
`check.cpp` ("signature mentions a pointer to a function"), a self-test case. test-mutator: 6 files: a contract type
that takes a `const` table and calls `t[i](x)`; twins: an index out of range, an implementer that recurses through
the table (refused, item 7), a `static` local reached through the table. **Audit T** (Opus, 30 minutes): the marked
edges and the atoms through the table.

**Part L (Commit 14; 801).** S64 first. il-analyst: `instance_rows`, `predicate_leak_rows`, the cross loop (about
60 lines), the three `internal_error` guards of the place form; the encoder's refusal at `encode.cpp` 10741 goes
(edg-backend). lint-owner (after K2): the counted row at a call and a return, the weak pair row, the cross rows (60
to 100 lines), with `lint_mutate.py` classes. test-mutator: about 16 files (`append` over places and over plain
parameters with both empty, `push_all`, `swap`, a list and a tree; the spike's wrong twins as tests), the Flips of
L, two self-test cases. *Proof:* the differential's list of changed programs is the rule's (§1), each diff the row
replacement; `rejtexts.py` over the rejection runs. **Audit L** (Fable, 90 minutes): the counted row cannot be met
with one instance held twice; the leak bound; a place against the other instance; three instances untouched.
**L is the part that moves to session 7 if the 10-hour point comes first.**

## 4. Session 7: Parts B1 and B2. Session 8: Part Q, Part D, the close

**Part B1 (Commit 15).** From S63 (a) and (c). edg-backend: `predicate_loop_ok`, `settle_predicate_loops`, the
instance and getter readers over item 17's local in an invariant and a `check` (`address_local_copy`,
`CellTempScope`). il-analyst: the loop's rows over the cell's value, the back edge's leak row, `check.cpp`'s
`predicate_loop_rules`. lint-owner: the invariant's shapes. test-mutator: about 25 files (`M/pred_addr_loop_*.c`):
build, build and count, filter in a loop, two loops, a loop beside the local; S63's twins; a `return` in the loop;
the Flips of B1. **Audit B1** (Fable, 90 minutes): the value read at the head and the back edge, never a stale one;
the cell's liveness counted once; the leak row; a second `&x` use slipping in.

**Part B2 (Commit 16).** From S63 (b); if it failed, the pin and the owner's line instead. Same owners; the loop
carries a parameter atom's place inside a predicate loop, which 0070 item 11 forbade: Audit B2 (Fable, 120
minutes) attacks exactly that reason (the cell's block against the instance's blocks; the amounts lent for the
liveness cell; the function's end; S12's landings). About 20 files (`M/pred_place_loop_*.c`). **A wrong program
that verifies and has no fix inside the part: B2 is pinned, M8, and committed as a refusal** (answer 806).

**Part S2 (added on 2026-12-24 by the owner's answer 824 (a); session 7, first, a commit of its own).** A handed-out `static` local is refused beside a method without a body (a dispatcher, a `fnptr_ext_<k>`) whose `ensures` holds a block site that its `requires` does not hold: `owns_block(r)`, an `owning` result, a new
block behind an out-parameter, an `owning` member of a partnered object. First: a table of block sites (as Table S0) and a survey of the tests, the doc examples **and the VIR self-test's cases** that change, put to the owner before any code (invariant 1); then the record's rule (0076 item 19), the code in `vir.cpp`'s refusal, a Fable
audit round (60 minutes), the pages (the known gap goes). Facts: `internal/pending/m4.7/s6/advisor-report-2.md`, Q2; `auditor-report-1.md`, B2; the probe `audit-s/b1`; the code `output_sites`, `output_listed`, `static_unclear_output` in `src/vir/vir.cpp`; vlibc's allocators carry no atom and stay accepted.
Tests: rejected: `b1`, an `owning` result, an out-parameter's new block; still verified: a block that the `requires` holds too, a local that nobody hands out. If the owner answers question 828 with (a), its flips join the survey. While he reads the list, item 23 is filed and B1 goes on. **If the 10-hour point comes first, B2 moves to a session of its own, never S2;** a fourth session is likelier than the estimate above says.

**Part Q (Commits 17 to 19, one per form; 740).** From `internal/pending/m4.7/s4/il-analyst-b-report-1.md`, "740,
the three forms" (what each part needs, what each audit looks at). (i) `== NULL`: il-analyst (`MemberClause::op`,
the conjunct, the fold row), edg-backend (the reader), lint-owner, 6 files. (ii) `== f`, `!= f`: edg-backend (the
clause as a conversion site), il-analyst (`check.cpp` opens a K value there), 8 files. (iii) the getter:
il-analyst (a `pure` function with a K result, its `__wf`), lint-owner (`pg_` rules over `fn_` cells), edg-backend,
10 files. **Audit Q** (Fable; 30, 60 and 60 minutes): the row owed per clause; item 4's refusals and item 8's sets
at a clause; value identity across calls and definedness under the guard.

**The slow programs** (il-analyst-2, 90 minutes, session 8; no fix): why `main` with ten by-reference calls does
not end in 290 s (`internal/pending/m4.7/s5/slow/`): the row counts and Silicon's time per call, to
`internal/notes/m4.8.md`.

**Part D (Commit 20).** The orchestrator: every sentence the planning's survey listed (`annotations.adoc` 999 to
1001, 1119 to 1121, 1136, 1222 to 1230; `memory.adoc` 1915, 1935, 3374 to 3383, 3422 to 3436;
`tutorial/sequences.adoc` 96), a section of the tutorial chapter "Function pointers" on a list built in a loop;
record 0076 "As built"; the notes (`m8.md`, `m4.8.md`, `process.md`; "For sessions 6 and 7" leaves `m4.7.md`).
test-mutator: `doc/modules/ROOT/examples/tutorial/fnptr_build_loop.c` and its `_error` twin. Each earlier part
lands its own sentences with its commit (invariant 8); D is the read of the whole. **Audit D** (Opus, 45 minutes).

## 5. Ensemble

The orchestrator (Opus at `xhigh`: the record items, the pages, every commit, each briefing at spawn, the merge of
`main`); the soundness-auditor (a fresh instance per round, models by answer 807; it cannot write: it hands back a
scratch path, the verdict and the blocking list); Sonnet agents with the files the handoff's §4 gives each:
- **edg-backend** (`src/backend`, `src/driver`, `internal/encoding.md`, the baselines, `rejections.py`);
- **il-analyst** (`src/vir`, `src/viper`; the one holder of `lower.cpp`);
- **il-analyst-2**, no file of `src/`: S63, S64, the slow programs, under `build/`; its fixtures go to the test-mutator;
- **test-mutator** (`tests/`, the doc examples, `viper_mutate.py` runs in a lane with its own `--vpr-dir`);
- **harness-owner**, a test-mutator instance (Part K: `scripts/check.sh`, `run_selftests.py`, the other scripts of
  K3, `test_check_parts.py`, `test_run_tests.py`, `tests/README.md`); gone after Commit K3;
- **lint-owner**, a test-mutator instance (`scripts/lint_viper.py`, `test_lint_viper.py`, `lint_mutate.py`).
Agents never call the advisor, write each report to `build/m4.7/s<n>/<role>-report-<k>.md` too, keep to their share
of the verifier runs (20 on this workstation over all sessions, 10 heavy; every prover through `memrun`), are
briefed fresh per part from their state file and replaced at about 350k tokens, and stop every process they start.
Every reader and lint rule is briefed as positive identification. Each pin set goes to one agent.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, the VIR self-test's files, `rejections.py`) | each session's start, after the merge | recorded |
| K0's timings; `run_selftests.py --serial` once (or the joint check's log) and three parallel runs; the lint's serial, pooled and reversed runs over the four corpora | Part K | counts equal; byte-identical |
| `test_run_tests.py`, `test_check_parts.py`, `test_run_selftests.py`, `test_lint_viper.py` (through the runner once K1 lands) | before K1, K2, K3 | pass |
| S63, S64 fixtures | §2 | §2's lines |
| the proofs of §3 and §4 (differential, rejection texts, the as-if comparison of Part A) | before each commit | as written |
| the lint's suites with the token corpus | before Commits 14 to 19 | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | each part's end, background lane | each new check row killed |
| an auditor's probes on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | each commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` on the box (the handoff's §4 recipe; 24 jobs, more only on the owner's word for that run) | once per session, after its last code change | green; session 6's is timed per stage against the old check |

No other run. A test that meets the 300 s limit in the full check is run alone before anything else is concluded.

## 7. Questions and stop rules

A question goes to the advisor first; one that blocks a commit or a part goes to the owner at once by the handoff's
§4 (push, the question in text, the 15-minute timer; never the question dialog). **Stop and ask:** an `expect:`
line outside the Flips, or a golden file, that would change; S's list differing from the 24; an existing program's
Viper or map changing outside §1's rule; a wrong program that verifies and has no fix inside its part (B2 and S64
have their pin); a spike outcome outside §2's lines after the advisor; a suite's count in the parallel run that
differs from the serial run's; a self-test that fails only in the pool and is not a timing class; a conflict of the
start's merge outside documents; an `inhale`, an axiom, a trusted method; an EDG change; a fixture or test over 120
s that no narrowing brings down; a narrowing of answers 738, 740, 800, 801, 803 or 804 to 807, which is the owner's
again; anything that would touch another live session's worktree, branch, lane or container. A form the work turns up that is not in §1 is pinned at once with M8 as its home and listed as a deviation.

## 8. Acceptance and verification

- **Session 6:** record 0016 item 16 and record 0076 items 19 to 22 filed; Commits K1 to K3, 11, 12, 13 (14 if it
  fits); S63's report; the full check green with every stage's wall time in the status entry beside the old
  check's, and each suite's test count equal to the serial run's.
- **Session 7:** item 23 filed; Commit 14 if owed, 15, 16 (or B2's pin). **Session 8:** item 24; Commits 17 to 20;
  record 0076 "As built"; the row closed in `plan.md` and `internal/notes/done.md`; the box lane
  `~/cerastes-m4.7/base` removed.
- **Every session:** `scripts/check.sh` green once after the last code change; the cleanup reported per machine; the
  status entry (60 lines at most; sessions used against three; every flip made, every expectation corrected) and
  the handoff (250 lines at most).
- **How the result is checked end to end:** `python3 scripts/run_selftests.py` and `--serial` give the same counts;
  `python3 scripts/run_tests.py tests/memory/negative/static_local_ext_other_type_void.c` is `rejected`; the probe
  pair of 738 no longer verifies; `push(&head, -1)`, `append` with two empty lists, a list built by `push(&head, i)`
  in a loop and `fill(n, k)` verify, each with a failing twin; the tutorial example builds in `scripts/build_docs.sh`.

## 9. What the planning session left (one commit on `m4.7`, documents only)

This file as `.claude/plans/m4-7-sessions-6-to-8.md`; questions 804 to 813 in `internal/questions.md`; in
`internal/notes/m4.7.md` the section "For sessions 6 and 7" cut to what this plan does not hold (S12's line there is
left for the merge); `plan.md`'s row 2 (three sessions, this plan); `internal/handoff.md`'s header, §2 step 3, §3
and §8 (the planning is done; nothing is open); a status entry with the start-up reading. The surveys behind the
Flips are in this plan's §1; nothing else of the planning is kept.
