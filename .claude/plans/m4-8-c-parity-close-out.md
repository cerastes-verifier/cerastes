# M4.8 C parity close-out, planned again as four flat rows that run beside each other (S19 Repairs at calls, S20 Loop values, S21 Loop owners, M4.8 Close-out): plan

Planned 2026-12-29 on `m4.8` = `s15` = `6a648313a2` (S15's session 6; its full check is owed), beside S15's session 7
(Part W) and the C++ library row's session 3; approved by the owner the same day. Documents only; nothing was built or run (plan mode).
**Each orchestrator reads the Context, §1, §2, its own row's section, §7 and §8** (25 to 30 KB of this file's 53; it
is one file so that every row has the others' columns of §2's table); the other rows' sections only where that table
sends it.

## Context

**Why.** `plan.md` gives M4.8 one session (two likely). Its backlog (`internal/notes/m4.8.md`) was sorted on 2026-12-24
(`internal/notes/m4.8-triage.md`; section 11 corrects it), the owner answered its five open groups on 2026-12-27, and
twelve sessions have added 190 lines since. Sorted again it is ten sessions (fourteen likely), not one. **A user
gets:** no crash and no "cerastes bug" on the ordinary programs of §3 to §5; loops that keep the values and the owners
they do not touch; calls that lend a whole structure, or many times over one list, in seconds; `check(&s.x < &s.y)` as
C has it; status 1 with a note where an internal check fails only beside the user's own error;
`internal/differential.md`; and M4's acceptance checked, so that S10 evaluates a finished tree.

**The owner's answers** (`internal/questions.md`, "S18 session 2"): 1706 **(d)** all four loop repairs (F1, F3, F4,
F5); 1707 (a) aliased parameters: a measurement, a fix only if a flag is enough; 1708 (a) R3, R4, R5 to M8; 1709 (a)
one driver rule for an internal error beside the right error, if its record holds; 1710 (a) C's reading of an ordering
between members; 1528 (a) the lend of a whole structure is repaired here. **At this planning (the question dialog):**
- **2200** Quantifier positions: group (i) only (under `||` and in a `?:` arm of an invariant or a `check`, left of
  `||`, a `do … while (0)` invariant); negation, `exists` and the nested forms go to M8.
- **2201** Question 529: C's order where it is checked (code, a `check`, under a negation); a positive ordering in a
  contract or an invariant keeps saying "both in one array"; deeper layouts undecided. Two expectations may change, if
  the build gives exactly this in both modes: `ptr_spec_order_members_wrong.c` becomes a verified test with a new wrong
  twin; `ptr_arith_order_two_objects.c` loses its line for L28.
- **2202** F1's index rule: arrays of structures only. **2203** Four sessions at once.

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **2204** The cut is by the functions edited, not by theme: the loop internal errors go to the loop rows, the driver
  rule and 529 to the close-out's first session (§2's table).
- **2205** E9 (a `must_init` filler that times out) is outside 1709's rule: S21 builds its ending row only if its table
  shows the wrong program reported in time and the prefix-only twin still verifying; else M8.
- **2206** E5 (a loop-stepped pointer passed or returned): the exit 3 goes, the false `lifetime` stays with its way out
  on the page (`q == a + i`); the automatic fact is M8, as record 0065 item 13 chose.
- **2207** E21 (a loop after a callee kept a share of a `const` array or a literal): `permission` in the place of
  exit 3; right programs in `main` stay refused (1925 (a) stands).
- **2208** E22 and E7 (ii) are one defect and get a refusal at the `check`. E2's limit is set by table T-0 (the largest
  of 256, 512, 1,024 cells whose pair ends within 60 s).
- **2209** F14 is built only if E3's repair serves it unchanged. Pinned for M8 by M4.8's lane A: F18's four shapes
  where S20's rules do not cure them; F21 (a false `division-by-zero`, `internal/pending/m4.5e3/s4/probes/a17f.c`); F22
  (the initial zeros of a global array of structures in `main`, `internal/pending/s18/s2/probes/auditor-j2/probes/gl1.c`); the
  C-only initializer `S.g[1][1]`.
- **2210** Costs without a known small repair are measured once, after S19's Part A (§3, Part D); a repair is built
  only where it names or binds the same value; the rest goes on the page and to M8. To M8 unmeasured: C5 by value
  (47 s at ten calls) and S14's seven long walk tests (1524).
- **2211** The exit row over every cell of a one-dimensional `const` array (S15 session 3; the owner's, default "add")
  is not built here: no acceptance item needs it; it is an input for S10.
- **2212** The mutation run is the whole corpus over the expected rows (about 147,000 mutants by scaling: two to three
  uncapped windows on clang4). A survivor is explained by a kill elsewhere in the corpus, by a twin, or by a reason of a
  named class shown once by hand (a shadowed pair, a row redundant with a named row, a backstop behind a named row, a row
  that C cannot reach); anything else is unexplained and blocks the close. **Amended 2026-12-30 (2348, the owner): it
  blocks the close of the row S22, beside M5, not M4's** (`internal/notes/s22.md`).
- **2213** Records: 0085 S20, 0086 S19, 0087 S21, 0088 M4.8 (each names the older items it amends; if a branch has taken
  a number by Step 0, the next free one). Questions: this planning 2200 to 2219; S19 2220 to 2259; S20 2260 to 2299;
  S21 2300 to 2339; M4.8 2340 to 2399. Self-test files `selftest_cases119`, `120` S19; `121`, `122` S20; `123`,
  `124` S21; `125`, `126` M4.8. MA A1 still starts at M4.8's close (1805), now the close of the last row.

**What the planning read.** Eight read-only surveys of the code at `6a648313a2` (Opus), kept unedited in
`internal/pending/m4.8/planning/` (`survey-live.md`, `-f1.md`, `-owners.md`, `-loop-errors.md`, `-calls.md`,
`-driver.md`, `-order-forall.md`, `-closeout.md`): a part's briefing cites its survey for functions and lines. No
reproducer was run: each row's Step 0 runs its own. **A cold read** (`counsel`, Opus; `cold-read.md` there) found no
rule text that lets a wrong program verify, and five blocking faults, all repaired here: S20's rules A and C, and its
rule B, spared places that a pointer can reach (exit 3 on right programs); S20's proof named one of two changed
shapes; Part P left positions undefined and had no way to know them; the machine shares did not fit one 12 GB run.
Its nine smaller findings are entered too (E12's owner, the six pins by name, the join's proof for a file that
several rows change, rule D's index, F3's type test, the `rank` function without an axiom).

## 1. The rows

| Row | Scope | Branch, worktree | Estimate (likely) | Record |
|---|---|---|---|---|
| **S19 Repairs at calls** | the amounts a call lends (named, bound, capped); quantifier calls and 2200's positions; diagnostics; the cost table | `s19`, `.claude/worktrees/s19` | 3 (4) | 0086 |
| **S20 Loop values** | F1 (rules A to D) and the crash E1/E18 | `s20`, `.claude/worktrees/s20` | 2 (3) | 0085 |
| **S21 Loop owners** | F3, F4, F5 and three internal errors of loops (E4, E21, E9) | `s21`, `.claude/worktrees/s21` | 2 (3) | 0087 |
| **M4.8 Close-out** | session 1: pointer ordering (529), the driver's note (1709), the VeriFast differential, the flags' measurement, the mutation run; the last session: the join, texts, pages, lists, the one full check, M4's acceptance | `m4.8`, `.claude/worktrees/m4.8` | 3 (4) | 0088 |

**All four start now, from the same commit** (the planning's commit on `m4.8`, named in the handoff's §1; code
`6a648313a2`). **No row merges another row, `s15`, `cxx-library` or `main` before the join:** the common base is what
lets the join be proved file by file, and no part needs another row's commit. M4.8's last session is opened when S19,
S20 and S21 are closed. A row's later session is "session 2 of the same plan", from its first uncommitted part.

**Start** (the owner): `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/<row> && claude --agent orchestrator
--model opus --effort xhigh`, first message `S19 session 1 (.claude/plans/m4-8-c-parity-close-out.md, §3)`, `S20
session 1 (…, §4)`, `S21 session 1 (…, §5)`, `M4.8 session 1 (…, §6)`.

## 2. Rules for all four rows (beside the handoff's §4 and `.claude/agents/orchestrator.md`, which bind)

- **Base check:** `git merge-base --is-ancestor 6a648313a2 HEAD` and this file is in the tree; else say so and end.
  Then `scripts/bootstrap.sh --build-only`.
- **Session directory** `S = build/<row>/s<n>`; builds under `flock build/<row>/build.lock`; kept reports and tools
  `internal/pending/<row>/`. Never `cd`; nothing large under `/tmp`. edg-backend copies
  `internal/pending/s15/s6/tools/` to `S/tools/` and re-points them (its README); `stopours.sh` with `OURS` set to the
  row's worktree is the only way to stop a process; the slice is `cerastes-<row>.slice`.
- **Machines** (five or six sessions are live). This workstation: **2 verifier runs a row inside a 12 GB slice, small
  programs only**, and never more than 20 minus `pgrep -c java`; regeneration and refusal runs (no Silicon) at 8 jobs.
  clang4: a lane of the row's own (`~/cerastes-lanes/<row>`, a container with `--init --memory 40g`), **4 jobs by
  day** (the day rule is 24 for all of us), more from 21:00 to 05:00 UTC by its load. Every table of more than 20
  runs, every suite, mutation lane and auditor's batch goes to the lane; a program known to be large (the cost
  entries, many `static` locals, structures of eight members) runs there one at a time. **A run that the memory limit
  or a time limit of the harness kills is "not measured", never an outcome.**
- **Step 0 of every row:** the build; the frozen base (its README last); the baseline (regeneration with maps, the
  self-test's files, every refusal with its raw text); the watchdog; **table T-0:** each entry of the row's scope run
  once on the base in C23 and C++20, limit 300 s, with outcome and time. An entry that no longer fails is closed with
  its evidence and still gets its test pair. A reproducer that the notes give only as text is written first (`S/t0/`).
- **Who edits what** (lines of `6a648313a2`; an edit outside a row's column is a stop, settled by a message to that
  row's session; `survey-live.md` has `loop()`'s outline):

| File | S19 | S20 | S21 | M4.8 | Live: S15 s7, the C++ library row |
|---|---|---|---|---|---|
| `lower.cpp` | `min_perm` 408; `split_invariant` 17774, `fq_base_formals` 17795, `fq_loop_read` 19092, `fq_check_rows` 19290; `binary`'s `\|\|` 22431, 22505; `call_atoms` 22803 to 24573, `struct_pointer_rows` 24583, the call 24765 to 25055; the return's use 26897; `annotation()` 28147 to 28170; `given_result_splits` 28998; one row of `atom_returns` near 29709; `do_once` 39929 | `LoopWrites` 32072 (a new set; the old ones keep their content), `writes_in_expr`, `writes_in`, `elem_array_var`, `note_global_member_write`; `range_places` 32089; `loop_places` 32908; in `loop()` the array places 34968 to 35293 and the kept-value rows 36041 to 36320, 37016; `ArrayPlace`, `RangePlace` | `loop_*_owners`, `flags_kept_*`, `framed_owner_ghosts` 5325 to 5870; `place_beside_groups` 16991; in `loop()` 34759 to 34762, 35980, 36415, 36466 to 36472, 36789, 37139; `stores_type` 37746, `owner_loop_sites` 37807, `resolve_blocks` to `wblock_splits` 38443 to 39262; `apply_inv` 42436 to 42577 | `ptr_order`, `ptr_order_statement`, `one_object` 8792 to 8844, their dispatch 22388 to 22397, and one pre-pass of its own (§6) | S15: the written-atom helpers 33801 to 34685, `WAtom`, `WArr` 3157 to 3212, `const_leaf_words` 1046, 18142 to 18437, one line in `function`, `pure_function`, `wf_method` |
| `encode.cpp` | `signature_vtype` 784, `reject_array_value` 45295; `quantified_parameter_bare_and_indexed` 20601, its use near 21590; `mark_forall_positions` 37932, `forall_site_read` 39038 to 39310 | none | none | at the join only (§6, texts) | the library row: 23563 to 23629, 29425 to 29514, 31242, 31599 to 31674, after 63595, 66202, 66986 to 67168 |
| `check.cpp` | 8622 to 8680, `forall_node` 9505 to 9532, the mirror of E22's refusal | none | 11624 to 11639 | none | none |
| `src/viper/prelude.cpp`, `src/driver/`, `run_tests.py` | `src/viper/selftest.cpp`'s argument check | none | none | `prelude.cpp`; `report.cpp`, `report.h`, `pipeline.cpp` 74 to 93, the driver's self-test; `run_tests.py` and its test | the library row: `verify_main.cpp`, `two_readings.cpp`, `pipeline.cpp` near 28 |
| `lint_viper.py` | 3389 to 3608, `lint_perm_locals` 3960, `_row_before` 10433; 19093 | `index_row_problem` 14606, `_loop_conjunct` 17398, 21229 to 21753, 22990, 23566 | 3796 to 5772, 8088 to 8248, `wea_snapshots` 22498, `lint_literals` 28906, `ro_body` 32251 | the closed list of domain functions 32623, 32785 to 32822 | S15: 12455 to 12546, new code after 12786 |
| `viper_mutate.py`, `mutate.py` | none | none | none | all | none |
| pages | `memory.adoc` 315, 1446, the whole-structure lend; `annotations.adoc` 1671 | `memory.adoc` 770, 1223 | `memory.adoc` 2853, 3741 | `annotations.adoc` 945; `memory.adoc` 1708, 1811; `verifying.adoc` 498; `error-messages.adoc` 14; `tests/README.md` | S15: `memory.adoc` 2393; the library row: `verifying.adoc`, `annotations.adoc` 280 |

- **Where all add** (both sides' lines stay at the join): the include list of `src/viper/selftest.cpp`; the dispatch
  `_lint_vpr_once` of `lint_viper.py`; the ends of `test_lint_viper.py` and `test_lint_mutate.py`;
  `internal/questions.md`, `internal/notes/m8.md`, `internal/encoding.md` (a section of the row's own at the end).
  `scripts/check.sh`'s two floors are left alone: the join sets the sums.
- **Documents on four branches.** A row's session does not rewrite `internal/handoff.md`: it replaces only the passage
  under its own name in §1 and §3 and adds its open questions to §8; `internal/status.md` gets its entry on top;
  `plan.md` only its own row. The join puts them together.
- **The proof of a tool commit** (at most twice): the regeneration is the base's byte for byte outside the programs
  that the part's rule names, and each of those is given back to the base's text by the row's **inverse tool** (with a
  test of its own; after `internal/pending/s15/s6/tools/unowned.py`; kept in `internal/pending/<row>/tools/`). It
  refuses every shape it does not know, and it must work on a file that another row's rule changed too: the join
  applies the rows' inverse tools one after the other. The refusals are the base's in tag and line but for the part's
  flips, in text only where the part says so.
- **Stops, beside the handoff's:** an `expect:` line or a golden outside the row's flips; a regeneration difference
  outside the part's rule; a program that verified and is now refused or has another verdict; an `inhale`, an axiom, a
  trusted row or a method without a body; a Silicon option; an edit outside the row's column. A form the work turns up
  that is not in the row's scope is refused and pinned at once (M8), and listed.
- **The close of a session:** targeted tests, the proof and the lint's suites green on the last code commit; the full
  check recorded as owed in the row's handoff passage (branch, last code commit), never run by the row; the status
  entry with sessions used against planned and the Fable calls by name.
- **Ensemble of every row** (1401: Fable twice, both named in the row's section). The orchestrator (Opus, `xhigh`: the
  record, the pages, every briefing at spawn, every commit, `S/orchestrator-state.md`); `advisor` (Fable) once, for
  the row's record before it is filed (refused for the limit: Opus reads it and the read is owed, named in the
  handoff); `counsel` (Opus) before each commit and the close, and the Sonnet agents' own, three calls an agent a
  part; `soundness-auditor`, a fresh instance each round, Fable for the one audit the section names, `model: opus`
  for every other round and re-read; Sonnet agents with disjoint files: edg-backend (`src/backend`, `src/driver`,
  build, tools, lanes, proofs, `internal/encoding.md`), the il-analysts the section names (one holder of `lower.cpp`
  in the main worktree; a second one writes in a worktree of its own and hands a patch), test-mutator (`tests/`, doc
  examples, the mutation lane), lint-owner, a test-mutator instance (`lint_viper.py`, `lint_mutate.py`, their tests).

## 3. S19 Repairs at calls (record 0086)

**Read at start:** records 0061 item 1, 0038 item 9, 0076 item 16; `survey-calls.md`, `survey-order-forall.md`
section 2. **Consumers:** M4's acceptance (no internal error on a program that looks right: the triage's rule); the
owner's 1528 and 2200.

| Part | Entry | What is built |
|---|---|---|
| A | **C5** ten calls by reference over one list do not end (`internal/pending/m4.7/s8/il-analyst-2-report-1.md`) | the lent liveness amount of every cell site is bound to a `Perm` local (one line of `call_atoms`, near 24227); the rows and the call print the name |
| A | **C10** (1528) a structure lent whole is exponential in its members | each minimum of the chain (24106, 24180 to 24220) is bound to a local where a site has two leaves or more; a lend of one cell keeps its text |
| A | **E19** exit 3: a call with a range and the address of a local (`internal/pending/ma/a2/planning/spikes/models/m4e.c`, `m4f.c`, `m9.c`) | the amount lent is capped by the caller's own share (`amt_j`, found by `formal_param_of_place`) |
| A | **E20, E3**, F14 by 2209: exit 3 with two results of a declared-only function (`internal/pending/m4.7/s8/audit-b/p/ie11_two_gets_no_static.c`; `m4.7/s2/probes/two_made_two_destroyed_exit3.c`, `consumed_beside_global.c`) | the amount lent of a given result is capped by what its call returned (a map from the pointer local to the output temporary of 25052); a reassigned pointer gets the case split of step 3c |
| A | **C3** memory by the number of `static` locals | the sum terms between two different globals (24516 to 24528) are dropped: block functions are `unique`, so each is `none` |
| B | **E7 (i)** exit 3 at `g(a, 3)` when the callee's `requires` applies a `pure` function with a quantified clause | `fq_base_formals` also collects the parameters that such a clause names; the call binds them |
| B | **E22 = E7 (ii)** exit 3 on a correct `check` (`internal/pending/m4.5e3/s4/probes/chk0.cpp`, `chkd.cpp`; `s5/probes/m_r11b.c`, `h_first_ptr.c`, `n_first_global.c`) | the refusal of the member-array case is widened in its unindexed-read test alone, to a local array, a pointer parameter and a global array; its mirror in the checker; `memory.adoc` 1446 corrected |
| B | **2200 (i)** `cerastes_forall` under `\|\|` and in a `?:` arm of a loop invariant or a `check`, on the left of `\|\|`, in a `do … while (0)` invariant | lowered as a contract clause is (record 0061 item 1 amended); on the left of `\|\|` the right side no longer stands under the quantifier's guard. No edit inside `loop()`: `split_invariant` leaves a `\|\|` whole |
| C | **E2** SIGSEGV on a by-value structure of about 4,095 cells | a diagnostic at its C line above 2208's number |
| C | **E6** exit 3 at `gw(&v[c ? 1 : 0])` over a matrix member | the call passes the row's bound local where the value holds a conditional, with a lint rule for the binding; if Audit C refuses the binding, a refusal by name ("write a local first") |
| C | **E5** by 2206 (`internal/pending/m4.5e2/s2/audit-X/p/x24_int_loop_assigned.c`, `x25_int_loop_assigned_ret.c`) | the use of a pointer local assigned in a loop takes `with_wf`, so only the `lifetime` row is left |
| C | **E12** exit 3 for a pass-through of `owns(*pp) && owns(**pp)` without its tie (`m4.8.md` l. 123) | by T-0: if a user error is printed first in the same function, it is M4.8's note (a line to that session); if not, the internal row of `atom_returns` near 29709 becomes a `permission` row for a loaded place, as 29711 to 29715 does for the block row |
| C | `cerastes-vir-selftest` takes any word as its output directory | a word that starts with `-` is refused |
| D | costs: **C4** (`internal/pending/m4.7/s2/probes/i01_owning_both_correct.c`, `four_outputs_no_verdict.c`), **C11** (1982: `m4.5e3/s3/slow-members/`), **C12** (1922: `m4.5e1f/s2/programs/call_struct3_keep_*`, `call_struct2_cell_*`), **C13** (`s15/s3/programs/l1.c`, `s15/s3/audit-j/s1h.c`, `s15/s6/audits/z01_two_members.c`), **C14** (`m4.5e3/s4/probes/pf5.c`, `c12t.c`, `d6s.c`, `j06t.c`) | table T-C on Part A's build, on the lane; C11 gets a diagnosis of 90 minutes (il-analyst-C); by 2210 |

**Flips** (pre-approved by this plan; `tests/memory/negative/`): `forall_reject_or_right_check.c`,
`forall_reject_or_right_invariant.c`, `forall_reject_arm_check.c`, `forall_reject_arm_invariant.c`,
`forall_reject_left_of_or.c`, `forall_reject_do_while_invariant.c`. Each moves to `tests/memory/` with a must-fail
twin if its program verifies in every mode it lists; otherwise it is deleted and Part B's tests hold the form.

**Existing Viper that changes, by rule.** A: programs with a lending call that has a cell site (the name: about 2,600);
a site of two leaves or more under `reads` (the bound minima); a range lent together with a local's address; two given
results; two global atoms at one call. C: units without a heap call that pass or return a pointer local assigned in a
loop; E12's map row. B: none. `scripts/testdata` and `tests/viper-smoke` keep the old texts, so the lint takes both
forms of an amount.

**Rule text for record 0086** (the orchestrator writes it from this and the tables; it amends records 0038 item 9,
0076 item 16 and 0061 item 1). *Named amounts:* a name for the same value, assigned once, directly before its call;
nothing proved changes. *Capped amounts:* a call lends of an object's liveness `min(perm(..), the caller's own share
of that object)`, where today it lends `perm(..)`; `perm` of a liveness cell sums every chunk that may alias, so
today's amount can pass the one chunk that Silicon draws from (E19, E20). Lending less fails closed, and Silicon still
checks the callee's precondition. *Quantifier positions:* a quantifier under `||` or in a `?:` arm is a clause under
that guard, framed and triggered as in a contract; no negation is admitted.

**Step 0** (beside §2's). *il-analyst-C:* **table T-A** by hand-edited Viper of the base's output (45 minutes, on the
lane): the named amount on the three ten-call programs; the bound minima at 4, 6 and 8 members; the two caps on
`m4e.c`, `m9.c`, `ie11_…` and E3's program, each with a wrong twin that must still fail (a callee that keeps more than
it was lent; one result freed twice); `tests/memory/result_live_given_same.c`, `m4g.c` and `m4d.c` still verify.
*The orchestrator:* record 0086; **the advisor's read (Fable call 1)**; Commit R.

**Part A (Commits 1, 1L).** il-analyst-C: the five items in the main worktree, `selftest_cases119.inc`. lint-owner:
`perm_value_ok`, `_min_leaves`, `_site_amount_inner`, `_struct_range_minimum_ok`, `_range_amount_inner`, `_row_before`
(a once-assigned amount or minimum local between a row and its call), with mutant classes. test-mutator: a pair for
each item; ten calls over one list (its limit from its measured time); a structure of eight members lent whole.
edg-backend: the inverse tool `unname.py`, the proofs. **Audit A (Fable, `xhigh`, 120 minutes; Fable call 2):** a call
that lends more than the caller holds; a name read after a statement that changes the amount; a cap that makes a right
program fail (the proof counts them over the corpus); two results that alias; a call inside a loop, and two calls in
one expression. **Audit AL (Opus, 45).**

**Part B (Commits 2, 2L).** il-analyst-Q and edg-backend write from Step 0 on in a worktree of their own (`S/q-wt`),
as one patch: `fq_base_formals`, the call's binding, `split_invariant`, `fq_check_rows`, `annotation()`, `binary`'s two
places, `do_once`, `check.cpp`, the encoder's places; `selftest_cases120.inc`. Applied after Commit 1. test-mutator:
E7's pair; E22's refusal for each of the three kinds of array, each way out verifying; for each position of 2200 (i)
a positive (the search loop `found || cerastes_forall(…)` among them) and twins (a false clause under the guard, a
guard that does not hold, a quantifier that reads outside its range). **Audit Q (Opus, 60):** reads not framed under
the guard; triggers; the stricter row left of `||`; a negation that slips through a `?:`. **Audit QL (Opus, 30).**
`annotations.adoc` 1671 to 1679.

**Part C (Commit 3; 3L if the binding's lint rule is built).** edg-backend: E2, the self-test's argument.
il-analyst-C: E6, E5, E12. **Audit C (Opus, 45).** **Part D** (pages and pins only): T-C, the diagnosis, the page's
numbers; then the row's close: record 0086 "As built", `plan.md`, `internal/notes/m8.md` "From S19".

## 4. S20 Loop values (record 0085)

**Read at start:** records 0043 item 11, 0063 item 10, 0064 item 10; `survey-f1.md`, `survey-loop-errors.md` (E1, N1).
**Consumer:** the owner's 1706 (d) and 2202. No encoder or checker change is expected: one is a stop.

| Part | Entry | What is built |
|---|---|---|
| 1 | **E1** SIGSEGV for `requires cerastes_owns(gs.a)` with a loop (`internal/pending/s11/s1/base-defects/c16_global_part_scalar_ptr.c`) and **E18** "internal error in the front end" for a `static` structure with an array member read in a loop (`internal/pending/s15/s3/programs/box_out.c`): one cause | `loop_places` near 33138 gives no value cell of a structure's type to a function that holds only array parts of it; the place falls to the liveness-only branch |
| 2 | **Rule A**, named objects: `s.n = ..` loses `s.a[2]`; `t.a[2] = ..` loses `s.a[2]` (`struct_array_loop_cell_store_false_alarm.c`, `struct_array_loop_store_false_alarm.c`) | below |
| 2 | **Rule B**, member steps: `p[i].x = ..` loses `p[k].y` (`range_struct_loop_keep_false_alarm.c`) | below |
| 2 | **Rule C**, a call: `wmat2(c[i])` loses `d[1][1][2]` (`matrix_depth3_loop_reach_false_alarm.c`) | below |
| 3 | **Rule D**, the index (2202): `v[i].x = ..` from `i = 1` loses `v[0].x` (`array_struct_loop_keep_false_alarm.c`) | below |

**Flips.** Commit 2: the four pins of rules A to C, and the self-test cases `e1e2b_loop_param_place_same_field_fail`
(`selftest_cases35.inc` 938) and `e1e2c1_loop_values_lost_same_field_fail` (`36` 1259). Commit 3: the pin of rule D and
`e1e2b_loop_keep_false_alarm` (`35` 753). A pin whose program verifies in every mode it lists moves to `tests/memory/`
with a must-fail twin, and a self-test case gets its new outcome. **A pin that does not verify stays as it is, and
its rule is a stop** (a question with the measured outcome). F18's four shapes (2209): T-0 runs them; none is built.

**Rule text for record 0085** (it amends records 0043 item 11, 0063 item 10, 0064 items 10 and 13).
- *The record of a store.* Beside today's sets, which keep their content (the written atoms, the block sites and
  S21's tests read them), the loop records each store's target: its root and its member path. A root is **named** if
  it is an automatic local, or a global or `static` that the function holds by name (`holds_global_leaf`); every other
  root is **a pointer value**. Structure copies, `ArrayZero`, `ArrayCopy` and `StoreE` record every leaf path.
- *Today* a store of a field reaches every place of that field. *From now on a place is spared, and keeps its value,
  only in these cases:* **A.** the place belongs to a named object, and the store's root is another named object, or
  the same one at a member path that is neither a prefix nor an extension of the place's. **B.** the place and the
  store both end in a member step of one structure type, and the steps differ (compared from the innermost step).
  **C.** a call's argument that is an address inside a named automatic local counts as a store with that root; atoms
  through a load, block sites and pointer-variable arguments stay by field.
- *What is never spared:* a place whose receiver is a bare pointer value with no member step (`*q`, a range over a
  scalar type) is reached by every store of its field, because the pointer may hold the stored cell (`owns(*q)` with
  `q == &gs.x` or `q == &p->x`); a store `*q = ..` reaches every place of its type; heap places stay as they are.
- *D.* Only for a store `v[i].m = ..` to a named array of structures, where `i` is a signed integer local declared
  outside the loop, not address-taken, whose every assignment in the loop (body, step, nested loops; a declaration
  counts) adds a positive constant, and where no other store and no call of the loop reaches that leaf: two automatic
  conjuncts, `i0 <= i` and "every element below `i0` has the leaf's value at the loop's entry", `i0` a ghost of `i`
  at the entry. Plain arrays and ranges keep today's rule.
- *Why it is sound.* Every kept value is a conjunct of the loop's automatic invariant (`auto_invariant`), which Silicon
  proves at the entry and at every back edge; nothing is assumed. A reach that is too small therefore fails as an
  internal error on that program and never gives a wrong `verified`. The audit's job is the other side: no right
  program may end in exit 3.

**Existing Viper that changes, by rule** (at most 520 test files by text): loops that store to a member of a named
structure or array of structures while another place of that field is held; loops that store `p->x` or `p[i].x` while
another member of that type is held; loops that pass `&x`, `v` or `v[i]` to a callee that owns it; for D, loops that
store `v[i].m` by name. **Two shapes and nothing else:** an added conjunct `… == old[lh_k](…)` on an array or range
place, and a wider guard on a scalar place's kept-value conjunct (`none < kv && kv < write` becomes `kv > none`, near
36078); rule D adds its two conjuncts. The inverse tool `unkeep.py` undoes exactly these. No verdict changes but the flips.

**Step 0.** *il-analyst-L:* **table T-R** by a prototype frozen as a binary (60 minutes): for A, B and C the pin
verifies; the same loop with the spared place really written (through an alias, through a pointer into the same array,
by a callee, after a `break`, in a nested loop, by a structure copy) is reported as today and never as exit 3; **the
two programs of the cold read verify as before** (`owns(*q)` with `q == &gs.x` and a loop that stores `gs.x`; with `q
== &p->x` and a loop that stores `p->x`); the times of `fqm_loop_write_sibling` and ten loop tests before and after.
*il-analyst-D:* **table T-D** by hand texts: the two conjuncts on the pin; an index that is unsigned, address-taken,
assigned twice, decreasing, or declared in the loop: no conjunct; the time of five array loops.
*The orchestrator:* record 0085; **the advisor's read (Fable call 1)**; Commit R.

**Part 1 (Commit 1).** il-analyst-L: the condition. test-mutator: the two programs as tests, `struct { int n; int
a[4]; }` with only `owns(gs.a)`, S11's shape (a range over the array part beside a `malloc`ed array in one loop),
twins. An Opus read of the diff (20 minutes). No lint row is expected; if the proof shows one, 1L.
**Part 2 (Commits 2, 2L).** il-analyst-L: the target record, the recorder in `writes_in_expr` and `writes_in`, one
test at the reach sites of `range_places` (32138 to 32254), `loop_places` (33751) and the array places (35007 to
35214), the full member path on `ArrayPlace` and `RangePlace`; `selftest_cases121.inc`. test-mutator: for each rule the
pin's positive and the twins of T-R's wrong column; a global array `g[i].x`. lint-owner: only if the proof shows a row
the lint refuses. **Audit V (Fable, `xhigh`, 120 minutes; Fable call 2):** exit 3 on a right program (an alias, an
address-taken object, a global held through a pointer, a pointer into the same array, a callee with a pointer, `goto`
and `return` in the loop, nested loops, a structure copy, heap places); a conjunct that some edge does not check;
S21's inputs unchanged (`fields`, `cells`, `globals`, `gleaves` the same in a dump of ten programs); time.
**Part 3 (Commits 3, 3L).** il-analyst-D writes rule D from Step 0 on in `S/d-wt` as a patch, `selftest_cases122.inc`;
applied after Commit 2. lint-owner: the two row forms and their mutant classes. **Audit D (Opus, 60):** an index that
wraps or changes unseen; a second writer of the leaf; the conjunct on a plain array (must not appear). **Audit DL
(Opus, 30).** Then the close: record 0085 "As built"; `memory.adoc` 770 and 1223 (what a loop keeps, its examples as
tests; plain arrays write their invariant); `m8.md` "From S20".

## 5. S21 Loop owners (record 0087)

**Read at start:** records 0056 item 6, 0054 items 3 and 6; `survey-owners.md`, `survey-loop-errors.md` (E4, N4, E9).
**Consumer:** the owner's 1706 (d); the triage's rule for E4 and E21. No line of `encode.cpp` is edited.

| Part | Entry | What is built |
|---|---|---|
| 1 | **E4** exit 3: a pointer local into a string literal in a loop of a program with a heap call (`internal/pending/s11/s1/base-defects/lit_heap.c`) | `place_beside_groups` (16991) admits heap places, so the literal's share is not asked twice |
| 1 | **E21** by 2207 (`internal/pending/m4.5e1f/s2/programs/q/`) | `internal/pending/m4.5e1f/s2/q-diag-prototype.diff` finished: the group's rows asserted at the loop first, as `permission`; the liveness row of a `const` block (after `held_group_call_rows`); for a literal the three rows of `literal_returns` only |
| 1 | **E9** by 2205 (written from `m4.8.md` l. 88) | the flag row of `apply_inv` as an ending assert at the entry and the back edge, for marked ranges only |
| 2 | **F3** (`owning_field_loop_chain_null_owner_false_alarm.c`; `tests/long/memory/negative/owning_field_loop_chain_cell_write_false_alarm.c`) | (A) a write by name counts in `site_pointer_written` only if that variable's type, or a leaf or element type of it, is the type of a pointer loaded on the site's path (every pointer of the path); (B) where the pointer may be written, the site's cells are places under the live guard, without entry ghosts and without a value clause |
| 2 | **F4** (`owning_field_loop_struct_copy_int_false_alarm.c`) | `stores_type` counts a store only if its address goes through a pointer value, and a new route "a callee gives a plain block of this type" keeps `s = make();` |
| 3 | **F5** (`owning_field_loop_owner_replaced_alias_false_alarm.c`) | a written `owns_block(v->data)` in the invariant of a loop whose `owning` local `v` has its address taken: the checker admits that root with a load; `v`'s own site resolves before the user's; F3 (B) gives `v`'s cells live places; no fill flag on `v`'s site when a user's site is written through it |

**Flips.** Commit 2: the three pins of F3 and F4, by S20's rule for a pin (the long one stays in `tests/long/` if its
time asks). Commit 3: none: F5's pin has no invariant and stays reported; the form gets a new verifying test with the
invariant and twins.

**Existing Viper that changes, by rule.** Part 1: loops that carry a held group and have a heap place (about eight
tests); functions with a keeping call, a held group and a carrying loop; `must_init` loops with an application in the
invariant. Part 2: by reading only the three pins. **Must not differ** (a proof list of 108): the six
`owning_global_*_replace_*` pins, the 18 programs with `eob_` ghosts, the three `struct_array_loop_owner_global_reassign*`
(`apg_moves` keeps the old test), the 81 other programs with `wef := true`. Part 3: none. The inverse tool `unlive.py`
covers Parts 1 and 2.

**Rule text for record 0087** (it amends records 0056 item 6, 0054 items 3 and 6).
- *F3.* A site's cells are places with entry ghosts where the loop cannot write a pointer of the site's path (A's
  narrower test); where it can, they are places under the site's live guard alone: permission and liveness, no value.
  A read of such a cell in an invariant or a later site waits for that site's rows (`wblock_dependent`).
- *F4.* A site's fill flag is true by default only if the loop may store a value of the pointee type through a
  pointer, or calls a function that gives a block of that type; a store by name into a named object is never the
  site's heap block. The flag guards a checked invariant: a wrong default loses a proof and cannot make one.
- *F5.* For an address-taken `owning` local the loop has the synthetic site of record 0054 item 6; a user's written
  site on a field of its pointee is admitted beside it, with the pair rows that keep one block from being owned twice
  and the `forperm` row that reports a block dropped through `*pv = ..`. Only `v->data`; a local that is not `owning`
  stays refused.
- *Why it is sound.* Every new place is an invariant that Silicon proves at the entry and the back edge; no row of a
  `free`, of the leak check or of a pair is removed or weakened; the wrong twins keep failing at their rows.

**Step 0.** *il-analyst-G:* **table T-G** by hand texts and the prototype: E4's program verifies and its twin (a write
through the literal's pointer) fails; E21's programs give `permission` and nothing internal; E9 by 2205.
*il-analyst-O:* **table T-O** by hand texts (60 minutes): F3 (A) on the long pin, (B) on the other; twins: a block
freed twice, freed and read, leaked across the back edge, a stale value read through a live place; chain3's time
(nested live guards once made the Viper 2.5 times larger); F4's pin and `s = make();`; F5's four parts on the new
positive. *il-analyst-V:* `S/interface-notes.md` in 20 minutes (the checker's rule for an invariant's root).
*The orchestrator:* record 0087; **the advisor's read (Fable call 1)**; Commit R.

**Part 1 (Commits 1, 1L).** il-analyst-G in `S/g-wt` as a patch, `selftest_cases124.inc`; lint-owner: `ro_body` (the
group's run before a `while` and at the end of its body), `lint_literals`, the ending-assert form at its new places.
**Audit I (Opus, 45).** **Part 2 (Commits 2, 2L).** il-analyst-O in the main worktree, `selftest_cases123.inc`;
test-mutator: positives from the pins, T-O's twins. **Audit O (Fable, `xhigh`, 120 minutes; Fable call 2):** a leak, a
double free, a use after free or a stale value that verifies through a live place; a read before the earlier site's
rows (exit 3); a closure across a replacement that is not null; `wea_ := false` unseen by `wea_snapshots`. **Audit OL
(Opus, 45).** **Part 3 (Commits 3, 3L).** il-analyst-O and il-analyst-V (`check.cpp`). **Audit P (Opus, 60):** one
block owned by the user's site and a closure; an address-taken local that is not `owning` admitted. Then the close:
record 0087 "As built", `memory.adoc` 2853 and 3741, `m8.md` "From S21" (F2 and F6 to F12 keep their pins).

## 6. M4.8 Close-out (record 0088)

**Read at start:** records 0028 item 16, 0065 item 7, 0011 items 8, 9 and 11, 0067 items 9, 10 and 16;
`survey-order-forall.md` section 1, `survey-driver.md`, `survey-closeout.md`.

### Session 1: two rules and three lanes (needs no other row)

**Part P: pointer ordering (2201; record 0088 item 1; it amends records 0028 items 3 and 16, 0065 items 5 and 7).**
- *C's order.* Two pointers into one block: by offset, as today. Into two blocks that are members of one structure
  object (one complete object, equal parent): by member index, except where the lower one stands at its block's end
  and the other at offset 0 (one past the end may equal the next member: undecided). Into one complete object
  otherwise (a nested structure, elements of an array of structures, rows): undecided, neither true nor false. Into
  two complete objects: as today (reported in code; false as a statement, so its negation holds).
- *Which meaning where.* **Today's meaning, "one block and ordered":** an ordering in a contract clause or a loop
  invariant when every step above it is `&&`, `||`, the consequent of an implication or a `?:` arm. So `p <= q && q - p
  == k` and a string result's `s <= r && r <= s + cerastes_strlen(s)` keep what they say, and the checker's trust in
  them (`check.cpp` 14349 to 14422) is untouched. **C's order:** in code (its obligation becomes "one complete
  object"); in a `check`, a ghost statement, a lemma and a `pure` function's body; and in a contract or invariant
  under a negation, in a condition, or as an operand of `==` or `!=`. The strong meaning implies the weak one, and a
  clause has one meaning for caller and callee, so no two assumed facts can contradict.
- *How.* One pre-pass over a function's clauses fills a set of the orderings that keep today's meaning;
  `ptr_order_statement` reads it. No other function is edited. C's order uses `lvloc` of the two blocks, `parent_of`
  and `index_of`, never `parent_of` without the `lvloc` test; the undecided case is an uninterpreted function `rank`,
  **no axiom**, emitted only where an ordering needs it.
- *Flips:* 2201's two, by its condition. *Tests:* members in code, in a `check`, negated, at one past the end, nested
  (neither `check` verifies), under `||` and in a `?:` condition; a caller that passes two members to `requires(p <=
  q)` (reported); `check(!(p < q))` over two unrelated objects (verifies, as today, and the page says so); the fifteen
  programs of CH2O's chapter 2 and section 6.3 (`internal/notes/references.md` line 130) where cerastes decides.
- *Who:* il-analyst-P (`lower.cpp`, `prelude.cpp`, `selftest_cases125.inc`); lint-owner (the closed list of domain
  functions); test-mutator-H. **The advisor's read of record 0088 (Fable call 1). Audit P (Fable, `xhigh`, 120
  minutes; Fable call 2):** an ordering fact between two complete objects; one past the end; a contract's positive
  conjunct proved from the wider order; a position the pre-pass files wrongly (`!!`, a negation under `||`, a `pure`
  body applied in a contract); the strings' trust. Commits 1, 1L. Pages: `annotations.adoc` 945, `memory.adoc` 1708, 1811.

**Part N: the driver's note (1709 (a); record 0088 item 2; it amends record 0011 items 8, 9 and 11).**
- *The rule.* A failed row of category `internal` in a C function in which the run reports at least one user error
  (the function is the nearest `method` head of the `.vpr`, with `__wf` stripped) is printed after the errors as a
  note, on standard output, and the run ends with status 1. Everything else stays status 3: an internal failure in a
  function without a user error, a time-out, an unmapped line, a user row that fails for another reason, unclean
  output. The rule is off under a self-test hook, and it never reaches status 0.
- *The harness, in the same commit:* a test that prints the note fails unless its header lists it, and a listed note
  that is not printed fails too (a new header line; `tests/README.md` gets its grammar). Without this, about 6,300
  must-fail tests would stop seeing an encoder defect that shows only as an internal row.
- *What it covers,* by T-0: E10 (`m4.8.md` l. 120), E11 (l. 205), E13 (l. 270: `return &p[3].x;` and its two kin), E23
  (`internal/pending/m4.5e3/s4/probes/formal_no_atom.c`, `g2.c`), E24 (`s5/probes/unframed_plain.c`) are expected to;
  E8 (l. 144) and E14 (`internal/pending/m4.7/s4/audits/audit-c.tar.gz`, `g11b`, `g11c`) are run once: one that shows
  no user error in the same function keeps status 3 and goes to `m8.md` with its program.
- *If the advisor's read finds that the record does not hold* (a case where the note hides a defect that no listed
  test sees): the rule is not built, its entries go to M8, and the owner is told at once (1709's condition).
- *Who:* edg-backend (`report.cpp`, `report.h`, `pipeline.cpp`, the driver's self-test); test-mutator-H
  (`run_tests.py`, `test_run_tests.py`, a C test for each covered entry). **Audit N (Opus, 60):** a status 0 or 1 with
  an internal failure alone in a function; an unlisted note accepted; the wrong stream; every other script that reads
  the driver's status (`rejections.py`, `viper_mutate.py`, `mutate.py`, `run_contracts.py`, `check.sh`). Commit 2.
  Pages: `verifying.adoc` 498 to 508, `error-messages.adoc` 14 to 20.

**Lane V: the VeriFast differential** (test-mutator-V; tests and documents only). `/home/matt/Documents/verifast`
(`0fb63506`, `bin/verifast` of 2026-10-07) on the 23 originals of the 26 ports, each with its line of `testsuite.mysh`
(19 have one; for `functions.c`, `cell.c`, `issue310.c`, `malloc_block.c`: `-c`, and with `-disable_overflow_check`
where that alone differs, both recorded); cerastes on the ports and their twins; every line map checked against its
original by script (`carrays.c` and `malloc_block.c` are wrong today). The orchestrator writes
`internal/differential.md`: an agreement table (the same verdict; where a twin's edit lies on a mapped line, VeriFast
on the edited original and the same failing line), each disagreement in a named class (the overflow check,
`functions.c`'s duplicate name), and CH2O's table. The runner stays in `internal/pending/m4.8/tools/`.

**Lane F: the flags (1707 (a)).** *Closed 2026-12-30: both options dropped (2349, the owner); stage 2 not run to its end.* edg-backend freezes a measuring binary that takes Silicon options from the
environment (never committed). Stage 1, minutes: C1's six `reads` parameters, C2's two written sites, F6's pin, the 42
`*_false_alarm*` tests and S19's cost programs under `--exhaleMode=2` for every unit and under `--moreJoins=2`. Stage 2
only if stage 1 removes a failure or a time-out: the tests stage of the whole suite under that flag on the lane, every
outcome compared. A flag is adopted only on the owner's word, asked at once with both tables; otherwise C1, C2 and F6
go to M8 with the page's limit as it is.

**Lane M: the mutation run (2212)** (test-mutator-M). First the tool (`viper_mutate.py`, Commit 3): `bound-widened`
named for what it does where the `<` stands in the guard of a `==>`; `--owed` counts a group as covered only by a kill
of a dropped or weakened row. Then `--count-only` over the corpus; the run over the base's regeneration on the lane by
`mutation_box_run.sh`, resumable, in the uncapped windows; `mutation_survivors.py`; the reading by 2212's classes into
`internal/pending/m4.8/mutation/survivors.md`; new twins (tests only). **Read with the run** (triage, section 7 and
T5; a survivor brings the entry back to M4.8): the scope exit of a plain local at a `return` (1116) and of an array of
structures at a `break`, the null tests of an assumed clause, a lost read chain, the unbound `offset_of == 0` terms,
the four lines of record 0038 in a loop that carries a cell, the fifteen programs whose errors depend on an unrelated
allocation. `mutate.py` over the verified doc examples and the mask positives, with the markers' two mutants
(questions 10, 49); its count over `tests/memory` by `--list` is reported, and it runs there only if that fits two windows.

**Lane A: pairs** (test-mutator-V, after lane V). The 86 `twin-exempt` files read again; a pair for each gap the notes
name (`m4.8.md` l. 9 and l. 26; the probe sets of M4.7's Audit J; a dispatcher with a heap block in its result; the
two failure paths of question 1020's comparison); the pins of 2209.

**Agents:** edg-backend; il-analyst-P; test-mutator-H; test-mutator-V; test-mutator-M; lint-owner (Part P only).
**Split points:** after Commits 1L, 2 and 3. A lane's state is its files, so a session 2 of the same plan takes the
lanes' reading where session 1 stopped.

### The last session: the join and the close (opened when S19, S20 and S21 are closed)

1. **The join** (edg-backend). `main`, `s15` and `cxx-library` as far as they are not in `main`, then `s19`, `s20`,
   `s21` are merged into `m4.8` (never rebased; conflicts by §2: both sides' lines stay). The proof by ownership
   (`internal/pending/s18/s2/tools/cmpjoin.py`): a regenerated file or a refusal that one row changed is that row's
   file; one that several rows changed must come back to the base's text under their inverse tools applied in turn;
   any other file is listed and run through Silicon before the check. **Audit J (Opus, 90):** a named amount in a
   loop of S20's and S21's; a kept value on a cell that S21 made a live place; an ordering beside a string result;
   the listed files.
2. **Texts** (edg-backend; Commit T). The 35 printed messages that name M4.8 (`survey-closeout.md`, A9) name their
   true home: M8 for 2200's groups (ii) and (iii), R3 to R7 and the counted allocations; the one that names M4.5e4;
   the texts not in source terms (A7: `(<pointer>)->k`, `(&gt.v[0])[1].x`, `&p->a`, "may have ended" at a write
   through a `reads` place, a call named for a write, M4.7's four, `const_mem_count_bodyless`'s advice). Proof: the
   refusals in tag and line as before, the raw texts differing in those messages alone.
3. **Pages** (the orchestrator; Audit D, Opus, 45). The Memory page against the final triage: every "not yet" names
   what is true; the false alarms and costs that stay, each with its way out. The 23 categories against their sections.
4. **The mutation's rest** (test-mutator-M): the owed groups of the rows' new tests (record 0067 items 10 and 16). *The
   corpus's final table is S22's (2348, 2026-12-30);* here only its state is published, as open. And once, on the joined
   tree: `mutate.py` over the verified doc examples and the mask positives (questions 10, 49; moved here by 2349).
5. **Lists** (the orchestrator): `m8.md`, "The deferred list at M4's close" (every M8 row of the triage with its pin
   or program); `s10.md` (2211, the triage's T4, what no audit reached); `m4.8.md` becomes a pointer.
6. **The one full check** of the joined tree with the long tier, in parts over clang4 and this workstation (the
   scripts of `internal/pending/m4.5e1f/s2/check/`, re-pointed); `scripts/run_contracts.py --sweep` at levels 1 and 2.
   Green: the owner fast-forwards `main`; the status entry holds M4's acceptance item by item and names the commit
   that S10 evaluates.

## 7. Test budget (each row; no other run, and no `scripts/check.sh` before the join)

| Run | When | Expected |
|---|---|---|
| the baseline; T-0 and the row's other tables | Step 0 | recorded; a wrong twin that verifies stops its part |
| the whole-tree proof (regeneration, refusals with raw texts, self-test files) | twice for each tool commit | as §2 and the part's rule say |
| new and changed tests through `run_tests.py`, once each, timed, both modes, on a build that no queued fix replaces | with their part | as written; over 120 s alone: smaller, or `tests/long/` |
| the lint's two suites through `run_selftests.py`; the lint over the part's Viper, `CERASTES_JOBS=1` | before each lint commit | pass |
| an auditor's probes | its time box, on the lane | reported |
| `viper_mutate.py` over the part's new must-fail tests (a private `--vpr-dir`) | after the part's audits, in the background | every new row killed by a named test, or listed with its reason |
| `run_contracts.py` at levels 1 and 2 over the new verified programs with a `main`; `build_docs.sh` and `check_doc_examples.py --html build/doc` with a page; `format.sh --check`, `run_tests.py --check-headers` on the cut tree | each commit | clean |
| M4.8 only: lanes V, F and M; the join's proof; the one full check | as §6 says | as §6 says |

## 8. Acceptance and verification

**Each row:** its record filed with the advisor's read before code; every entry of its table fixed, refused with a
diagnostic at its C line, or closed by T-0 with evidence; a must-verify and a must-fail test for each rule; its flips
by its rule and no other expectation changed; the proofs; its audits passed; the lint's commit behind each tool commit;
its page passages; the full check recorded as owed, never as passed.
**M4 (the last session's status entry, item by item):** a pass/fail pair for every construct (lane A); the ports'
outcomes in `internal/differential.md`; the mutation run's results and its list of open checks published, their tests
handed to S22 (2348; before: "without an unexplained survivor"); lint clean (record 0067's
gate, in the full check); 23 of 23 categories documented with a must-fail example; diagnostics in source terms (the
texts of the last session's step 2); the full check green on the joined tree. The security evaluation is S10, after it.

**End to end.** S19: `build/cerastes verify` on ten `push(&head, i)` in `main` and on `m4e.c` says `verified`; a
structure of eight `int` members lent by `cerastes_reads(*p)` verifies in seconds with a Viper file under 100 KB.
S20: the program of `struct_array_loop_cell_store_false_alarm.c` verifies, the same loop with `s.a[2] = 1` in its body
is reported at the `check`, `box_out.c` verifies. S21: the program of `owning_field_loop_chain_null_owner_false_alarm.c`
verifies, and with `free(a.b)` doubled it reports `invalid-free`; `lit_heap.c` verifies. M4.8: the program of
`ptr_spec_order_members_wrong.c` verifies and its negation is `error check`; E10's program ends with status 1, its
`permission` and one note; a must-fail test with an unlisted note fails in `run_tests.py`; `internal/differential.md`
has 26 rows; `python3 scripts/run_tests.py tests/memory` passes on the joined tree before the full check starts.

## 9. What the planning session left (on `m4.8`, documents only; nothing pushed)

- This file; the eight surveys and the cold read, unedited, in `internal/pending/m4.8/planning/` (`cold-read.md` ends with what
  the plan did with each finding; no second cold read was made after the repairs).
- `internal/notes/m4.8-triage.md`, section 12: every entry's home (E18 to E24, C10 to C15, F21, F22, R10, texts, tools; what
  goes to S9, S10, M8, `standing.md` and `side-sessions.md`). **`internal/notes/m4.8.md` is unchanged but for a pointer at its
  end** (this plan cites it by line); the lint's entries are copied word for word to `s9.md`'s last section, five tool notes to
  `standing.md`, CI's list to `side-sessions.md`, the exit row of 2211 to `s10.md`.
- `plan.md`: rows 9 and 14 to 16 and their four scope sentences (seven done rows moved word for word to
  `internal/notes/done.md`). `internal/handoff.md` within its budget: the four start commands (§2 step 6), a passage for each
  row (§3), the shares, the numbers. `internal/questions.md`, "The planning of M4.8": 2200 to 2203 in full, 2204 to 2213 for
  review, with their lines in `internal/notes/owner-review.md`. The status entry, with each row's start-up reading (90 to 107 KB).
- The branches `s19`, `s20`, `s21` and their worktrees, cut from the planning's last commit (submodules by `--reference`; no
  build). Nothing in `src/`, `tests/` or `scripts/` changed.
