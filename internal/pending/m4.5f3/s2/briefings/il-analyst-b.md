# il-analyst (a fresh instance), M4.5f3 session 2: Part B's lowering (record 0074 items 4, 8 to 11)

Read first: `build/m4.5f3/s2/briefings/common.md` (rules for every agent; **your share: 3 verifier runs**); your
session 1 predecessors' state `internal/pending/m4.5f3/s1/state/il-analyst-state.md` and reports
`internal/pending/m4.5f3/s1/reports/il-analyst-report-2.md` (A1: the VIR plumbing, the sites) and `-report-3.md` (A3:
the prelude, items 4 to 6 in the lowering, `pf_` and `hva_` with `Seq[Int]`, `check.cpp`'s rules), and the spike
reports `il-analyst-s60-report-1.md` and `-report-2.md` there (S60 (a) to (e): the target Viper);
**record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) all of it, items 4 and 8 to 11
closely, with the rules they amend: record 0069 items 8 to 10 (getters, the direct form, entry values) and record
0070 items 4 and 7 to 12 (two instances, a null instance, nested getters, loops, measures, predicate loops); the
plan's §1 and §4 (Part B); `internal/pending/m4.5f3/planning/backend.md` §2, §6 and §7 (the getter's lowering
`pure_function`, `wf_method`, `wf_application_facts`; `loop_unit_rows`, `instance_rows`, `fold_on_demand`, the loop
measure, the leak rows; the silent traps); `internal/pending/m4.5f3/planning/cold-read.md` B1 and B2 (why item 10 has
no inserted fold and counts the held row instead).

**Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the self-test cases
(`src/viper/selftest_cases*.inc`: a new `.inc` for Part B, additions only; a new `.inc` under `src/` keeps its `git
add -N`: tell the orchestrator its name). Role name `il-analyst`: reports `build/m4.5f3/s2/il-analyst-report-<k>.md`,
state `build/m4.5f3/s2/il-analyst-state.md` (new; start it now). **Format with `scripts/format.sh`** only over your
own files' changes (`scripts/format.sh --check` must pass at the end; the edg-backend formats its own files by hand).

**Do not edit `src/` or build until the orchestrator's message that the session's baseline is frozen**
(`build/m4.5f3/s2/frozen/base/`, outputs `build/m4.5f3/s2/base/`); read and plan meanwhile.

## First deliverable (report 1, before code): F3's file list, predicted

Item 10 changes the rows of a loop invariant that holds exactly **two instances of one nullable user predicate**:
the pair row becomes `a != b || a == null`, and the later instance's held row counts the earlier one when they are
equal (`perm(P(b)) >= ((a == b) ? 2 * write : write)` or the shape S60 (c) verified: `s60_c_*.vpr` under
`tests/viper-smoke/memory/`), at the loop's entry and back edge; **no fold is inserted**. Three or more instances of
one predicate, a call and a contract keep today's strict rows (M8). Predict, from the code and the test tree (grep
the tests whose loop invariant names two instances of one user predicate), **exactly which existing programs'
Viper changes**. The plan's list (F3): `tests/memory/negative/pred_loop_pair_two_nulls.c` (its pinned false alarm,
retired), `pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c`,
`pred_loop_back_edge_two_chunks_dropped.c` (Viper changes, outcomes kept). A file outside that list whose Viper
would change is a STOP: report it before coding. Also list the self-test cases whose output item 10 changes, if any.
State the emitted text of both rows and their map texts (category `permission`, a text for the counted row that
says what failed: "this loop's invariant needs `nodes(n)` and `nodes(m)`; when they are the same object it must be
held twice", or better).

## Then build, each step with self-test cases (positive and rejection)

1. **`pg_` functions of type `Seq[Int]`** (item 8): a sequence-valued getter's Viper function, the recursion over the
   nested instance as an integer getter's, `decreases` its instance, item 4's implied `ensures sq_in(result, lo, hi)`
   (proved from the predicate's cell facts by Silicon's own check of the function: S60 (a)); its `__wf` and its
   applications' rows as A3 built them for `pf_` (the application's `sq_in` row of a callee's sequence parameter does
   not apply: a getter's parameter is its instance).
2. **Entry values** (item 8): `cerastes_old_value(g(p))` of a sequence-valued getter application as an `hva_` ghost
   of type `Seq[Int]` in a `__wf` method (with fact (i) as `sq_in(<ghost>, lo, hi)`), as `old(...)` /
   `old[lh_k](...)` in a loop invariant and a function's `ensures` (S60 (e): `s60_e_*.vpr`), and as an operand of a
   sequence operation or an argument of an application.
3. **Measures** (item 9): `sq_len(pg_...(v))` as a loop's and a function's measure component, with the termination
   row as an integer getter's measure has it (S60 (a)'s `reverse.c` loop used it).
4. **Item 10's rows**, as above; the leak rows unchanged (a user predicate's null instance is held and leak-checked
   like any other: record 0070 item 7).
5. `check.cpp`: the element type at every sequence node of these forms; a getter's sequence result; `SeqLen` in a
   measure (`len_exact`); positive identification, anything else an internal error.

**Agree the VIR forms with the edg-backend** (the reader's side, beside you) through the orchestrator or report
files, never by editing its files. The test-mutator's Part B tests (`tests/memory/pred_seq_*.c`, the first three
being `stack_reverse`, `nodes_get_sum`, `stack_pop` whole) are the acceptance; their runs are the orchestrator's to
schedule on a frozen joint build. **The lint** (`scripts/lint_viper.py`) must refuse nothing the encoder writes: the
lint-owner checks the first emitted file of each new shape; tell the orchestrator when the first `pg_` of type
`Seq[Int]`, the first sequence measure and the first item 10 rows are emitted (the `.vpr` paths).

**Proof before Commit 2** (on a frozen joint build, when the orchestrator says): the VIR self-test against
`build/m4.5f3/s2/base/selftest` (old outputs identical but the cases you listed as F3's; the new cases listed);
`regen_vpr.py` + `vprdiff.py` against `build/m4.5f3/s2/base/vpr` (only F3's files differ); `scripts/format.sh --check`.
