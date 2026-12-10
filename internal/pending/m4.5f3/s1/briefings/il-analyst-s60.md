# The second il-analyst, M4.5f3 session 1: spikes S60 (Silicon, in emitted form)

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1 and §2 (all of record 0074's rule text, items 1 to 11 and 15
to 20 closely, and the S60 table); `internal/pending/m4.5f3/planning/spike-seq.md` (the planning's runs; its files are
in `internal/pending/m4.5f3/planning/spikes/seq/`: `prelude.vpr`, `prelude_w.vpr` the wrapper prelude,
`revw_ok.vpr`, `sumw.vpr`, `lemma_fn.vpr`, …) and `syntax.md` §4 (`wf_probe.c`, `wf_probe_old.c`). For the emitted
shapes: record 0062 items 6 to 9 (`internal/decisions/0062-pure-functions.md`: the `pf_` function, the rows at an
application, `f__wf` and its facts (i) and (ii), the definition check), record 0069 item 8 and record 0070 items 8 to
12 (getters, `cerastes_old_value`, instances in a loop invariant, the getter measure), and real emitted files: the
kept `.vpr` of `tests/memory/verifast/sum.c`, `stack.c`, `popn.c` (under `tests/` or
`scripts/testdata/predicates/pred_loop_popn.vpr`), or emit them yourself with `build/cerastes verify <file>
--keep-vpr` once the build exists.

**Your files:** nothing in `src/`, `tests/`, `scripts/` or `doc/`. Everything under `build/m4.5f3/s1/s60/`. Your
fixtures go to the test-mutator, who commits them as `tests/viper-smoke/memory/s60_*.vpr` with their twins: write
them there as finished `.vpr` files with a header comment each (what it shows, the expected outcome: verifies, or
the one error id and line), in the emitted style (the lint's style: one statement or clause per line, no `inhale` or
`assume` without `// cerastes:inhale-ok <reason>`, every function with a `decreases` line). **Machine share: 1
verifier run at a time** (one Silicon `java`). Role name for report and state files: `il-analyst-s60`.

**Silicon.** Until this worktree's bootstrap is done (`build/env.sh` appears; the edg-backend is building it), use
the main checkout's pinned tools read-only: `SILICON_JAR=/home/mborland/Documents/cerastes/cerastes/third_party/
silicon/target/scala-2.13/silicon.jar` (pin `6b540aa4`), `Z3_EXE=/home/mborland/Documents/cerastes/cerastes/build/
tools/z3-4.16.0-x64-glibc-2.39/bin/z3`, Java 17 `/usr/lib/jvm/java-17-openjdk-amd64/bin/java`; the command line
cerastes uses (`src/driver/silicon.cpp` lines 70 to 95: `--z3Exe`, `--numberOfParallelVerifiers 1`,
`--exhaleMode=2` when the file declares a predicate, …): copy it exactly and say what you ran. Time each run with
`date +%s%N`; say whether other heavy work (two EDG builds) was running at the time.

**The prelude** (record 0074 items 4, 5, 11): eight functions, each **total** with an empty `decreases` line:
`sq_empty(): Seq[Int]`, `sq_one(x: Int): Seq[Int]`, `sq_len(s: Seq[Int]): Int`, `sq_at(s: Seq[Int], i: Int): Int`
(0 out of range), `sq_cat(s, t)`, `sq_take(s, n)` and `sq_drop(s, n)` (clamping as Viper's slices do), `sq_in(s, lo,
hi): Bool` (every element in `[lo, hi]`). Write its text once, as the encoder will print it (always the same text,
printed once in a program that uses a sequence); the spikes use exactly that text. **It is the canonical prelude
text**: the il-analyst's emitter and the lint-owner's fixed-text gate will copy it from your report, so make it final
and put it in `build/m4.5f3/s1/s60/prelude.vpr` by itself.

## The spikes (the plan's S60 table; each outcome row says what is built)

- **(a)** The total prelude with `sq_in` as the implied `requires` of each sequence parameter and the implied
  `ensures` of each sequence result (item 4), in: the getter `node_values` (a `pg_` function over `nodes`), `seq_reverse`,
  `seq_sum` (`pf_` functions, measure `sq_len(s)`), a function from a range to a sequence (`pf_` over a pointer
  parameter and a length: the M4.6 consumer, e.g. `seq_of_range(a, n)`); `reverse.c`'s loop (two instances, the
  invariant `seq_reverse(old(values(p))) == seq_reverse(values(n)) ++ values(m)` or its wrapper form); and a `__wf`
  method of the emitted shape for the contracts `r == seq_sum(node_values(n))` and `stack_values(s) ==
  seq_reverse(<the entry value>)`, with the element range of each sequence-valued application assumed as fact (i)
  is assumed for an integer-valued one today. **Read `wf_application_facts` in `src/vir/lower.cpp` (about line
  33504) and the argument for fact (i) in record 0062 item 8**, and say in your report whether that argument holds
  word for word for a sequence-valued `pf_` and `pg_` application (the definition check proves the element range
  wherever the application is defined); Audit A will check your reading. Outcome rows: all verify, the loop within
  twice 4 s (8 s) → items 4, 5, 11 as written; slower or unproved → `sq_in` only on results and an element read gets
  a row instead of a fact (re-run so, report); still not, or fact (i)'s argument does not hold → STOP and report.
- **(b)** `sum_full.c` whole in emitted form (VeriFast's `tutorial_solutions/sum_full.c`; the port's shape is in
  `internal/pending/m4.5f3/planning/ports.md`): the length clause in the predicate (`cerastes_seq_len(g(p->m))` against an
  integer, item 3), `seq_sum` written **total** (its length guard inside its body, no `requires`), its `long long`
  bounds under item 6 (the length gets a `conversion` row "fits `size_t`" wherever it is not a comparison operand or
  a measure), `main` with its written steps. Outcome: verifies → the port so; a content clause of `stack_push`,
  `stack_pop` or `nodes_get_sum` that no form supports → STOP; any other clause → the port's "Left out" line.
- **(c)** Item 10 on `reverse.c`'s real shape: the user's `fold nodes(m)` with `m` null before the loop, the pair
  row `a != b || a == null` and the counted held row (`perm(P(b)) >= 2 * write` when `a == b`) at the entry and the
  back edge, no fold inserted, an `ensures` without `nodes`, the end leak rows. Twins: `assert false` after the
  entry rows (must fail: the rows are not vacuous), `a == b` not null (must fail at the pair row), one instance held
  where two are named (must fail at the held row). Outcome: R's shape verifies and each twin fails at its row →
  item 10; not → report (the port's loop is then rewritten to hold one instance and item 10 is not built).
- **(d)** Items 15 to 18: a recursive lemma over sequences (e.g. `seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)`,
  `decreases sq_len(a)`) and one over a predicate (`unfold`, a local, the recursive call, `fold`) as Viper methods
  with bodies; a lemma call in each iteration of a loop; a ghost local (`Seq[Int]`) assigned in a loop and named in
  its invariant; a lemma with `ensures false` that calls itself with no decrease. Outcome: the last fails
  termination, the rest verify → as written; the termination twin verifies → STOP.
- **(e)** An `hva_` ghost function and an `old(...)` at a loop label, both of type `Seq[Int]`, in a `__wf` method
  and in a loop invariant (the shapes `lower.cpp` writes for an integer today). Outcome: accepted → items 8 and 11;
  refused → STOP.

Report (`il-analyst-s60-report-1.md`): the prelude text; one table per spike (file, command, verdict, time, the error
id and `.vpr` line of each failure); your reading of fact (i) with file:line; the fixture list for the test-mutator.
Report (a) and (e) as soon as they are in (the record waits on them), then the rest.
