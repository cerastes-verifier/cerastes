# edg-backend (a fresh instance), M4.5f3 session 2: the session's baseline, then Part B's reader side

Read first: `build/m4.5f3/s2/briefings/common.md` (rules for every agent; it wins over anything older);
`internal/pending/m4.5f3/s1/state/edg-backend-state.md` (your session 1 predecessor's state: its cautions hold, in
particular **never run `scripts/format.sh`** (it rewrites the il-analyst's files): format your own files with `.
build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`, and the frozen binaries read the LIVE `include/cerastes.h`);
`internal/pending/m4.5f3/s1/reports/edg-backend-report-1.md` (how session 1 took its baseline: repeat it).

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. **Machine share: 1 verifier run** (the baseline's regeneration uses no Silicon: `-j 8`
there is fine). Role name `edg-backend`: reports `build/m4.5f3/s2/edg-backend-report-<k>.md` (k = 1, 2, ...), state
file `build/m4.5f3/s2/edg-backend-state.md` (new; start it now).

## Task 1, now and first: the session's baseline (it blocks the other agents: be quick and exact)

The tree is `7deedf9e` (= `main`) and must stay unedited until the baseline is taken. Nobody else builds before you
report.
1. `flock build/m4.5f3/build.lock cmake --build build/cmake` (it should be a no-op or a relink: report which);
   `. build/env.sh`.
2. Freeze: copy `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and whatever session 1's
   `base/bin/` held (its `cerastes-fe.sh` wrapper included) into `build/m4.5f3/s2/frozen/base/`; record the sha256
   (first 12) of each.
3. Into `build/m4.5f3/s2/base/`, with the frozen binaries, exactly as session 1's report 1 did: `regen_vpr.py`
   (`vpr/`), the VIR self-test (`selftest/`), `rejections.py` (`rejections.txt`, `-j 8`), and
   `internal/pending/m4.5f5/s4/tools/rejtexts.py` (`rej-out/`). Expected: about 10,156 regenerated files (Commit 1's
   count), the self-test 4361 + 1075 or so with 0 problems, every rejection run exit 2.
4. Write `edg-backend-report-1.md` with the commands, counts, times and the four sha's, and hand back a short note
   saying the baseline is in. **Then stop and hand back**: the orchestrator resumes you for Task 2 (other agents
   start the moment the base is in).

## Task 2 (when the orchestrator says): Part B, the reader's side (record 0074 items 3, 8, 9, 10)

**Read:** record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) all of it, items 3, 4, 8 to 11
closely; the rules they amend, record 0069 items 8 to 11 (`internal/decisions/0069-*.md`: getters, the direct form,
entry values `cerastes_old_value`, the `typeof` copy rule) and record 0070 items 1, 4 and 7 to 12
(`internal/decisions/0070-*.md`: value clauses, two instances, a null instance, nested getters, loop invariants,
measures, predicate loops); the plan's §1 ("Form built" / "Not built") and §4 (Part B);
`internal/pending/m4.5f3/planning/backend.md` §2 and §6 (the getter path in `encode.cpp`: `read_pure`,
`getter_body`, `finish_getter_measure`; loops over a list, the measure); `internal/pending/m4.5f3/planning/cold-read.md`
B1, B2 and S2 (the ports' reader limits); `internal/pending/m4.5f3/planning/syntax.md` §4 and the probe files it names
under `planning/spikes/syntax/` (`rev_reader.c`: `stack_reverse` with integer getters, accepted today but for item
10's row; `cand_b.c`: the candidate C of both ports; `wf_probe.c`, `wf_probe_old.c`).

**Build, positive identification throughout, each refusal with its tag and a test the test-mutator writes (tell the
orchestrator the message and tag of every new refusal):**
1. **Item 8, getters with a sequence value:** a getter (`return cerastes_unfolding(P(p), E);`) whose result type is a
   `cerastes_seq(T)` and whose `E` is a sequence expression of item 3's forms (recursion over the predicate's nested
   instance as for integer getters, record 0070 item 8; the measure is its instance). A getter with a sequence
   PARAMETER stays refused (its parameter is its instance). The getter's implied `ensures` (item 4: its elements in
   `T`'s range, proved from the predicate's cell facts) is the lowering's; agree with the il-analyst what the VIR
   carries.
2. **Item 3, the value clause:** in a predicate's value clause only `cerastes_seq_len(g(p->m))` compared with an
   integer and `==`/`!=` of sequence expressions without `_at`, `_take`, `_drop`; any other sequence form in a clause
   is refused (`sequence`).
3. **Item 8, entry values:** `cerastes_old_value(g(p))` of a sequence-valued getter application wherever records 0069
   and 0070 let an integer one stand, and as an operand of a sequence operation or an argument of an application.
4. **Item 9, loops and measures:** sequence conjuncts in a loop invariant beside its instances;
   `cerastes_seq_len(g(v))`, `g` a sequence-valued getter over an instance of the invariant (a loop) or of the
   `requires` (a function), as a measure component where an integer getter application is one (the `SeqLen` node's
   `len_exact` set: a whole measure component is one of item 6's exact positions).
5. **Item 10, two instances of one user predicate in a loop invariant:** whatever the reader must mark so that the
   lowering can write item 10's rows for exactly two instances of one nullable user predicate in one loop invariant
   (the pair row `a != b || a == null`, the counted held row); three or more instances, a call and a contract keep
   today's strict rows (M8). Agree the VIR form with the il-analyst; the rows are its.
6. **Lift the three interim refusals last** (`encode.cpp` about 10991-10995 "a sequence-valued getter and
   `cerastes_old_value` of one are built with Part B", 24646 "a sequence in the value clause of a predicate (Part B
   ...)", 24651 "a sequence in a getter (Part B ...)"), after every rule above has its refusal and its test. No test
   pins those three messages today (checked by the orchestrator); if you find one that does, stop and report.
7. Anything a getter, clause, entry value or loop could hold that §1 of the plan does not list (an `_at`/`_take`/
   `_drop` in a clause; a sequence over a predicate cerastes writes, record 0073; a getter with a second pointer; two
   null instances at a call or in a contract) stays refused with its tag and a pin, home M8.

**The ports are the consumers:** the test-mutator writes `stack_reverse`, `nodes_get_sum` and `stack_pop` whole
first, before anything else (`tests/memory/pred_seq_*.c`); a refusal of a form they need is a finding for the same
day. **The il-analyst** (holder of `src/vir`, `src/viper`, one holder of `lower.cpp`) builds the lowering beside you:
agree `Builder` calls and VIR forms through the orchestrator or report files, never by editing its files. Build with
flock. Report each step with its commands and outputs; stop and report on any existing program's Viper, map or
outcome that changes outside F3 (`tests/memory/negative/pred_loop_pair_two_nulls.c` retired;
`pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c`,
`pred_loop_back_edge_two_chunks_dropped.c` change their Viper and keep their outcomes).

**The proof before Commit 2** (run when the orchestrator says, on a frozen joint build): `scripts/vprdiff.py`
against `build/m4.5f3/s2/base/vpr` (only F3's four files differ; the rest identical or new), `rejections.py --base
build/m4.5f3/s2/base/rejections.txt` (no base line removed or changed but F3's retired pin), `rejtexts.py` compared
with `base/rej-out`, the VIR self-test against `base/selftest` (old outputs identical but cases the il-analyst lists
as F3's), `run_tests.py --check-headers`, the format check of your files.
