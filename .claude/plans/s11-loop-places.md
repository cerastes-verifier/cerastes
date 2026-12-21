# S11 The loop place of a pointer into a heap structure's member, with the loop place's guard residuals (two sessions; one if Part A lands early): plan

Planned 2026-12-21, approved by the owner the same day.

## Context

**The row** (`plan.md`, "The order of what is left", row 4; the owner's answer to Q1 of M4.5e2 session 5: "Fix this
before M4.8"). In a unit that allocates arrays of a type T (`malloc(n * sizeof(int))`; since M4.6 also a character
buffer), a pointer local of type `T *` used by a loop gets one range place over its whole block, on only where the
function holds the block's token (record 0065 item 19), and **no place for the one cell it points to**. A pointer to
a cell the function holds without a token of its own (`int *r = &s->b`, `s` a structure on the heap that the loop
does not name) loses its object in the loop: `permission` on a correct program, although the same function verifies
in a unit without such an array. Fail closed. Pinned by
`tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c`; the Memory page states the limit.

**What the planning found** (the tree at `6e27aaf7`; four spikes run from the planning session with the owner's
word, question 750, on M4.6 session 10's frozen base binary and on emitted Viper edited by hand; one cold read of
this plan; everything in `internal/pending/s11/planning/`):
- **The class is wider than the pin** (spike 1; each verifies in a heap unit without the array and fails with it):
  a member of a heap structure held through a local (the pin), **a member of a parameter's block**
  (`tests/memory/heap_loop_member_param.c` plus an unrelated `int` array), a nested member, an element of an array
  member, **a `char` member** beside a character buffer, **a cell a callee handed back**
  (`ensures(r, cerastes_owns(*r))`). Covered by another place and unaffected: a copy of a parameter, a pointer read
  from a field or through `**pp` of a contract, a pointer to a global or into a local structure.
- **The design works in emitted form** (spike 2): the one-cell place of decision 0047 item 10 added under `B !=
  null && !tk_<tag>` makes seven shapes verify (among them an array and a member pointer in one loop, and a pointer
  that is one or the other at run time), and an `assert false` after each loop is reported. The hand edit added
  conjuncts 1 and 2 of §2 only: not conjuncts 3 and 4, the case splits or the read-chain arms.
- **No cost was seen** (spike 3, a loaded machine; one run a side): four small programs within noise, the merge
  sort 296 s base and 179 s edited (its time moves by itself). So the place goes to every such pointer (752); §5's
  rule decides on the real build.
- **Residuals 1 and 2 are real** (spike 4): three correct programs fail today with `permission` at a call in a loop
  that needs a block's token (a callee that takes and returns `cerastes_owns_block`) when another pointer root of
  the loop is null at its entry; with the root never null they verify; the null test of audit H1's issue 1 applied
  by hand fixes each, its vacuity twin still reported. **Residual 3 has no program**: eight shapes verify on the
  base.
- **The cold read** (Opus, on the tree) found no way for §2's text to verify a wrong program (the `tk_` ghosts are
  read in one permission state; a root's token-carrying places are off where it is null; the leak row reads the
  token invariant's guard); its other findings are in this text.
- **Blast radius** (the base regeneration, 12,696 files): Part A changes the Viper of the **38** programs with a
  whole-block place (a `tk_h` ghost: 31 tests, 4 long tests, 3 doc examples) and of 30 self-test cases; Part B of at
  most 134 programs. 1,951 programs are heap programs, 681 of them with a loop (Part U's set).

**Settled with the owner** (2026-12-21; `internal/questions.md`, numbered from 750 to stay clear of M4.6 session
10's and M4.7's): **750** the spikes ran at planning; **751** S11 **takes all three guard residuals** of
`internal/notes/m8.md` ("Added by M4.5e2 session 5": "Completeness residuals of the loop place's guards"), which
makes the row two sessions against its "1 (short)".

**Settled by the planner, for the owner's review** (each fail closed; logged the same place): **752** the cell place
for every pointer local of an array-allocated type (the narrowing is §5's fallback); **753** every array-allocated
element type, the character types included (tests pin `int` and `char`); **754** the cell place states its apart
conjunct against other roots' range places though the token ghost implies it; **755** Part U, a sweep that tests the
row's claim on the corpus; what it finds outside a loop's places is listed for M4.8, not fixed; **756** residual 3
is closed by an argument and tests if no program shows it (table T-C), and a fourth sibling the cold read found (a
cell place against an array part) is taken only if a program shows it (table T-B); **757** nothing of this planning
is on `main` (M4.6 session 10 is live there).

§2 is the rule text: the orchestrator files it as record 0065's amendment before code (invariant 6); from then on
the record wins over this plan.

## 0. Start

- **The owner's command:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11 && claude --agent
  orchestrator --model opus --effort xhigh`, first message `S11, session 1, from Step 0
  (.claude/plans/s11-loop-places.md)`. The worktree and its branch `s11` exist: the planning made them from `main`
  `6e27aaf7`, and its commit is the only one. Session 2: the same worktree, `S11, session 2, from Part B`.
- **Other sessions are live** (M4.6 session 10 in `.claude/worktrees/m4.6`; M4.7 in `.claude/worktrees/m4.7` with
  its fork worktrees). Nothing of theirs is touched: worktrees, branches, `build/`, processes, containers, box lanes
  (`~/cerastes-e1e2/base`, `~/cerastes-m4.7/base`); the main checkout's uncommitted `internal/handoff.md` is the
  owner's. **The session tools of `internal/pending/m4.6/s9/tools/` (`cut.sh`, `cut2.sh`, `land.sh`,
  `wrap_run_tests.py`, `wrap_selftest.py`) name M4.6's worktree: never run them; edg-backend makes copies under
  `S/tools/` with `W` set to this worktree.**
  - **The machine limit is the machine's** (12 verifier runs, 29 GB; handoff §4). While another orchestrator is live
    (a `claude … --agent orchestrator` process whose `/proc/<pid>/cwd` is not this worktree), this session's agents
    together use **at most 3** verifier runs here and never more than 12 minus what `pgrep -c java` shows, each
    batch after `free -g` shows 6 GB available; no local `check.sh`. With none live: 12. Builds `-j 6`;
    `regen_vpr.py -j 2`.
  - **No watchdog of ours while another runs** (`pgrep -f watchdog.sh`; one per machine); else start
    `internal/pending/m4.6/s3/watchdog.sh` (handoff §4) and stop it at the close.
  - **Batches of more than 40 runs go to the box** (Part B's set, Part U, the mutation lanes, the full check): a
    lane of our own, `~/cerastes-s11/base` (a `cp -a` of `~/cerastes-e1e2/base` only while `docker ps` shows no
    container on that lane; otherwise a clone from a bundle and `scripts/bootstrap.sh` in our container), container
    `s11-check` (`docker run --init`), else as `internal/pending/m4.6/s6/briefings/full-check.md`; `uptime` and
    `free -g` first. **Nothing of ours starts on the box while another session's full check runs there, and our
    full check waits for theirs.** If neither machine may run the full check, the close waits. The lane and the
    container are removed at the row's close.
- **Merge M** (a merge, never a rebase; a commit that holds nothing else): at a session's start if `main` is not
  the tip this branch last merged, and again before the full check if it moved. Conflicts are expected only in
  documents (`internal/handoff.md`: main's text, see "The close"; `internal/status.md`, `internal/questions.md`:
  both sides by date; `plan.md`: main's) and possible in `scripts/check.sh` (`VIR_CASES_MIN`),
  `scripts/test_run_tests.py` (the count pins), the self-test's registration lists, `scripts/lint_viper.py`,
  `src/vir/lower.cpp`: each file's owner resolves it, and the auditor reads a function body both sides changed.
  After a merge: the build, the baseline cut again, a regeneration that differs from the last only by what the
  merged session's handoff lists.
- **Worktree** `.claude/worktrees/s11`, branch `s11`; no submodules and no build yet (Step 0). Session directory
  `S = build/s11/s<n>`; builds under `flock build/s11/build.lock cmake --build build/cmake`.
- **Read at start (about 95 KB):** this plan; `internal/handoff.md` (in this worktree it is M4.6 session 9's: **§4
  binds**; its §1 to §3, §7 and §8 are other sessions'); record 0065 item 19 with the bullets "Array-allocated" and
  "Loops" and both "As built (session 5 …)" paragraphs (`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`
  lines 920 to 926 and 955 to 1031); record 0047 item 10; record 0060 item 11; record 0054 item 3;
  `internal/pending/s11/planning/spikes.md`. To the briefings: `internal/pending/m4.5e2/s5/auditor-report-H1.md`,
  `auditor-report-H1r.md`, `reports/il-analyst-report-8.md` (issue 1's argument, which Part B extends),
  `internal/pending/s11/planning/cold-read.md` (its site lists) and the spike files.
- **Advisor checkpoints:** before §2's text is filed (Commit R); before Commits 1 and 2; before each close.

## 1. Scope, with each form's consumer

**The consumers:** **(O1)** the owner's "Fix this before M4.8" (the row); **(O2)** answer 751; **(I8)** invariant 8.

| Form built | Consumer |
|---|---|
| The cell place of a pointer local of an array-allocated type, beside its range place (§2 item 19a): every shape of spike 1's class, `int` and `char` | O1 |
| The null test on the other root in every token-place disjointness (19b: residuals 1 and 2) | O2 |
| Residual 3: its program and fix, or its argument and tests (19c) | O2 |
| The Memory page without the limit; `internal/encoding.md`'s loop-place paragraph | I8 |
| Part U: the unit-switch sweep (a proof, no form) | O1's claim |

**Not built (fail closed, each with its home):**
- A cell a callee handed back, in a unit with no heap call at all (spike 1 met it): record 0064 item 15's listed
  false alarm; its pin `tests/memory/negative/struct_array_loop_partnerless_false_alarm.c` is kept.
- What Part U finds outside a loop's places and clauses (the per-type `free` rows and the `len == 1` user rows of
  record 0065 item 17 are by design): a line in `internal/notes/m4.8.md`, the owner told at the close.
- Owners of arrays, `realloc`, `cerastes_owns_block(p, n)`: M8. The other bullets of `m8.md`'s block "Added by
  M4.5e2 session 5" (T1/T2 rows, the entry rows' line, quantified facts, the lint's dispatch gap).
- A static narrowing of where the cell place is emitted: only as §5's fallback.

**Flips (pre-approved with this plan; any other `expect:` line or golden that would change is a stop).**
- **F1 (Part A):** `tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c` becomes the positive
  `tests/memory/heap_array_loop_struct_member_ptr_unit.c` (`expect: verified`, `expect: native-ok`; its own "Pins:"
  text says the fixing session re-expects it), by `git mv` staged in Commit 1, with new twins. (`vprdiff` shows it
  as one base-only and one new-only entry: expected.)
- **V-A (Part A, Viper only):** exactly the programs whose base Viper assigns a `tk_h<k>` ghost change (38
  programs, 30 self-test cases; the list is cut by rule from the baseline before any code). **Each changed or added
  line is of a kind table T-A lists**, expected: (1) lines that name the cell place's own ghosts (`kv_`, `kd_`,
  `vs_`, `ds_` of a tag that has a `tk_`): declarations, snapshots, invariants, back-edge rows; (2) another place's
  guard that gains an apart conjunct naming the cell place's receiver; (3) added empty case splits `if (X == Y) { }`
  with that receiver as an operand; (4) a user invariant's read chain, its `uninitialized` clause or its framing
  assert, a written site's row included, that gains one arm or conjunct for the place. **No line of the base is
  removed or moved.** A classifying script accepts exactly T-A's kinds. No `expect:` line changes.
- **V-B (Part B, Viper only; its base is Commit 1's regeneration):** new and base files have the same number of
  lines, and **each changed line is its base line with `(O != null) ==> ` set in front of one or more conjuncts
  `(block_of(X) != block_of(Y))`**, O being the other root of that conjunct (not the place's own root), or the
  root that the other side's bound is assigned from; nothing else differs, and a conjunct null-tested in the base
  is unchanged. Step 0 predicts the list (at most 134 programs); a changed file outside it that meets the rule is
  listed, not a stop. If a pinned false alarm among them now verifies: a stop and a question (invariant 1); none
  is known.
- Every other program's Viper and map, the rejection corpus and every golden: byte-identical.

## 2. Record 0065 item 19, amended by S11: rule text (revised only by the tables below and the audits)

**19a. The cell place (Part A).** A pointer local that item 19 gives a range place (not owning, its address not
taken, used by the loop, no holder, its pointee type T array-allocated in the unit) **also takes the cell place that
decision 0047 item 10 gives a pointer local where T is not array-allocated**: the one cell `*B` (`B` the variable,
or its entry ghost `hb_` when the loop assigns it), at the amounts held at the entry (`kv_<tag> := perm(B.v_T)`,
`kd_<tag> := perm(B.d_T)`), with that place's value and flag snapshots, its four invariant conjunct kinds and its
back-edge rows, unchanged in form. Its guard is the conjunction of:
1. `B != null`;
2. **`!tk_<tag>`**: the function does not hold the token of B's block at the loop's entry (item 19's ghost);
3. every conjunct the cell place has in a unit where T is not array-allocated: apart by receiver from every other
   value place of the field and from every cell; outside every range place of the field (record 0060 item 11);
   the owners' entry terms (records 0052 item 3 and 0054 item 3); apart by block from each array part of another
   structure (record 0064 item 15);
4. for each range place H of item 19 that belongs to **another** root and the same field: `G_H ==> block_of(B) !=
   block_of(B_H)`.

Every reader of a value place treats it as it does in a unit without the array (the holders' case splits, a user
invariant's read chain and `uninitialized` clause, the written sites' rows, the owners' flag clause): table T-A.
The variable's token and liveness place is unchanged (it carries `kt` and `kl` whichever place is on); so are
holders, owners, the range place and every unit in which T is not array-allocated.

*No slot is held twice.* Against its own range place: conjunct 2 is the negation of that place's `tk`. Against
another root's: conjunct 4, which conjunct 2 also implies (a slot of H's block has that block's token, held where H
is on; every `tk_` ghost is read in one permission state), stated on its own so that a reader of the Viper sees
it. Against every other place: conjunct 3, the argument of a unit without the array. A cell place that is on where
the function holds nothing has the amounts `none`. The place adds no permission: each amount is what the function
holds at the entry, the guards read entry ghosts only, and Silicon proves the invariant at the entry and at the
back edge, so two places on one slot fail the entry check.

*What Part U tests:* giving a heap unit an unrelated counted allocation changes no outcome of a function with a
loop, except through item 17's rows outside the loop's places and clauses (the per-type `free` rows, the `len ==
1` user rows).

**19b. A null test on the other root (Part B; residuals 1 and 2).** Wherever the guard of a token place, or the
pairwise guard of two heap array places, says that this root's block is not the block of another root O, it reads
`O != null ==> block_of(A) != block_of(O)`: the form audit H1's issue 1 gave places over an array-allocated block,
now at every such site (`add_token`'s conjunct; the heap place's `gt`; the pairwise guard of two heap array places;
a site table T-B adds). *Sound because* the conjunct says only "the other place is not on this block": where `O ==
null` every place of O is off (each of its guards begins with `O != null`: a parameter's or a loaded root's value,
liveness and token guards, a pointer local's, an array part's), so no token and no cell is held twice, and where
`O != null` the conjunct is the old one. The token term of the back-edge leak row (`loop_token_exemption`) reads
the same guard as the token invariant and its back-edge row: it widens by exactly the states in which the place is
on and holds the token. *What it gives back:* a call in a loop that needs a block's token while another pointer
root of the loop is null at its entry.

**19c. Residual 3 (Part C)**: "a range parameter whose base may be null leaves the range test of a whole-block
place undecided": its fix, or the argument why no program reaches it with the shapes tried (table T-C).

**Step 0 tables** (an outcome outside a table is a stop).

**T-A (il-analyst; 75 minutes, read-only; before Part A's code): every site that knows "a pointer local of an
array-allocated type has no cell place", and every reader of a heap value place.** For each: what it does for a
cell place in a unit without the array, what it does today in a unit with it, what it must do, and **the kind of
Viper line it adds or changes** (V-A's kinds). Known at `6e27aaf7` (`src/vir/lower.cpp`): `array_allocated` 2904
to 2918, 5532, 9473, 9557, 20222, 33644; the place itself 26503 to 26632 (`whole_place`, `cell_less`, `pl.value`,
the `tk_` ghost: **only its name is needed before the guards; its declaration and assignment stay where they
are**); guards 26527 to 26544, 26720 to 26740, 28219, 28258, 28265 to 28269 (the skip `pl.heap && pl.ptee ==
h.ptee` hides another root's range place from the cell place: conjunct 4 goes here); case splits 27407, 28575,
28768 to 28838, 29556, 31972; a user invariant's reads 7007, 7068 to 7096, 7171 to 7247; written sites 27347,
27520, 31389, 31531; **`flag_follows` 32366 to 32375** (trap T7's early return for an array-allocated pointee:
before S11 such a place had no value, so the return changed nothing) and 32488; `check.cpp` if it reads any.

| Outcome | What is built |
|---|---|
| a site needs no change, or follows the cell place exactly as in a unit without the array (T7's early return goes only if the il-analyst shows the clause is the one a unit without the array has, for a block of one slot) | 19a as written; the site and its line kind in the record |
| a site where both places would claim one read or one row | conjunct 2 is added there; listed in the record |
| a site would need a row, ghost or invariant kind 0047 item 10 does not have, a line of the base removed or moved, or a change in a unit without the array | stop |

**T-B (il-analyst; 30 minutes; before Part B's code): every block disjointness between two roots** that
`loop_places` and the loop's lowering build (each `Ne` over two `block_of`): the two roots, whether the other can
be null, the line where each place of that root is turned off for a null root, whether it is null-tested today.
Known: 26222 (`add_token`), 26590 to 26593 (the `whole_place ?` choice), 28254 to 28260 (the `h.whole ||
harrs[hj].whole` choice); 28240 (an array's block); 28268 to 28269 (a cell place against a part); the written
sites' rows 27250, 27264, 31389, 31421, 31549, 31704, 31895.

| Outcome | What is built |
|---|---|
| token place against token place, part against part; the other root a parameter, a loaded root or a pointer local | 19b's form |
| the other root is an array or a global's own address; or the conjunct stands under the other place's own guard (the written sites' rows) | unchanged |
| a cell place against an array part whose root can be null (28268), or another site of the family not named in `m8.md` | 19b's form with that root **only if** the il-analyst constructs, in 30 minutes, a correct program that fails for it (then answer 751's family; its premise is Audit B's); else unchanged, a line in `m8.md` |
| some place of the other root is **not** off where that root is null | stop: 19b's premise fails |

**T-C (il-analyst; 45 minutes, during Part A, before its sub-step 4; Audit A attacks).** Why spike 4's eight
programs verify (expected: the liveness cells of the range's block and of the fresh block cannot be one, their
amounts would pass `write`; or the place's guard holds the null test), then the shapes that reason does not
cover: a range with no liveness line, a read range at a fraction, a range over a global or `static` array, a
loaded base, a `cerastes_string` range, a range only in the loop's invariant.

| Outcome | What is built |
|---|---|
| no correct program fails | 19c records the argument and the shapes; two of the programs become a pair of tests; `m8.md`'s entry is closed as unreachable, with the reason |
| a correct program fails because the base may be null | the whole-block case of `heap_arr_range_hit` gains the null test on the range's base **only if** the il-analyst shows and Audit A agrees that a range place whose base is null holds no slot of a held block; in Commit 1, with a pair of tests |
| a correct program fails for another reason | pinned as a false alarm with its home (`m8.md`); the owner told at the close |

**T-L (lint-owner; on each part's first regeneration): the base lint over the new text** (`CERASTES_JOBS=1`; the
changed programs and self-test cases), then a battery, `S/tools/lint_battery.py` (the lint-owner's;
`scripts/lint_mutate.py` has no class for these and changes only if a rule needs one): `!tk` dropped from one
conjunct of a cell place; `!tk` turned into `tk`; the `tk_` of another variable; a cell-place row outside its
guard; the null test's antecedent dropped; the wrong root tested; the place's own root tested.

| Outcome | What is built |
|---|---|
| the base lint refuses a new line | the rule that refused admits exactly the new form, as positive identification: `!tk_<tag>` only as the token ghost of the place's own variable; the null-tested disjointness at token-place guards, in the leak row's alias guards (`lint_viper.py` about 5415) and in the pairwise guards, the tested name the other root |
| a mutant lints clean, and no must-fail twin verifies with it (it is the base's own sound text, it changes nothing where no token is held, or Silicon refuses it at the entry) | no rule; listed with what was run |
| a mutant lints clean and a must-fail twin verifies with it | blocking: a rule, or a stop if none can be written in the part |

## 3. Session 1: Step 0, Commit R, Part A (with C), Part U, the full check

Hours from the start: Step 0 by 2; Commit R by 2.5; Part A's snapshot by 5; Audits A and LA back by 7; Commit 1 by
7.5; the full check after it (about 3 hours on the box), the close written while it runs. **Part B runs in session
1 only if Commit 1 has landed by hour 5.5**; otherwise it is session 2. Never start a part after a compaction.

**Step 0.** edg-backend: the submodules with `--reference` (the main checkout's), `scripts/bootstrap.sh`; the
tools' copies; a side worktree `S/base-wt` of the tip with the frozen base binaries (`S/frozen/base/`) and the
baseline into `S/base/` (the VIR self-test and its lint, `scripts/regen_vpr.py`, the corpus lint,
`scripts/rejections.py` with the raw outputs: the recipe of `internal/pending/m4.6/s9/briefings/edg-backend-base.md`
with this worktree's paths); from it V-A's list and V-B's prediction by rule, and V-A's base times (§5).
il-analyst: T-A. test-mutator: Part A's tests pre-registered (below), each run once on the frozen base for its
"before" outcome; Part U's tool. lint-owner: every lint rule and lint test that reads a loop place's guard, a cell
place's conjunct or a token-place disjointness (`lint_viper.py` about 5415, 13218 to 13290, 15050 to 15360, 15677
to 15870; `scripts/test_lint_viper.py`, `scripts/testdata/`), as T-L's list.

**Commit R.** The orchestrator files §2 as "Amended by S11" under record 0065 item 19 (T-A's sites and line kinds
named), with a pointer line in record 0047 item 10; the advisor reads it first. Documents only.

**Part A (items 19a and 19c; F1, V-A; Commit 1).**
- **il-analyst** (`src/vir/lower.cpp`, `src/viper/selftest_cases*.inc`; the one holder of `lower.cpp`), in proved
  sub-steps (each: the build with `-Werror`, `scripts/format.sh --check`, the self-test with 0 problems, the
  regeneration against the base with only V-A's files changed): (1) the place a value place again with conjuncts
  1 to 3; (2) conjunct 4 at the pairwise pass; (3) T-A's other sites; T-C; (4) T-C's fix if its table says so;
  (5) about 16 self-test cases `s11a_*` with text checks on the guard: the cell place on (no token) and off (token
  held), both in one loop, either at run time, beside a range parameter, beside a structure's array part, the
  alias of a cell parameter, a stepped pointer (`hb_`), an owner of the type beside it, each with its vacuity
  twin. The floors (`VIR_CASES_MIN`, the pins of `scripts/test_run_tests.py`) rise with them.
- **test-mutator** (about 26 files, `tests/memory/heap_array_loop_cell_*.c`, `heap_char_loop_cell_*.c`, both
  modes, each positive with `native-ok`): F1; the positives of spike 1's class (a member of a parameter's block, a
  nested member, an element of an array member, a callee's cell, a `char` member), the array and the member pointer
  in one loop, the pointer that is either at run time, a user invariant that reads `*r`, a cell the loop does not
  write whose value is checked after it, an interior pointer of a held array (`r = &p[1]`: the range place carries
  it). Twins, each failing at its own row: a false check after the loop of each shape; a check of the old value
  after a loop that wrote the cell; the structure freed before the loop; the structure never freed (`leak`); the
  array's store one past its end; the callee's cell given back twice. Each new `expect:` line is a prediction,
  corrected after its first run only as question 160 allows, and listed.
- **lint-owner:** T-L on the first regeneration; its rules, tests and fixtures.
- **The orchestrator:** the Memory page loses the paragraph "One limit is known: …" (`doc/modules/ROOT/pages/
  memory.adoc`, about line 2148). edg-backend: the loop-place paragraph of `internal/encoding.md` (about line
  673), and `S/tools/classify_va.py` from T-A's line kinds.
- **Proofs before the cut:** `vprdiff` against the base (V-A's files exactly, every line classified, none removed
  or moved); `rejections.py --base` with `internal/pending/m4.5f5/s4/tools/rejtexts.py` (no difference); the
  self-test (0 problems; changed cases = the 30 and the new); both lint commands 0 refused; V-A's programs and the
  changed self-test cases through Silicon with §5's rule; the new tests once; `run_tests.py --check-headers`;
  `scripts/format.sh --check`; `scripts/build_docs.sh` and `check_doc_examples.py`.
- **Audit A** (90 minutes, fresh, on the snapshot's audit worktree; with spike 2's files, the H1 reports, the cold
  read): a slot held by the cell place and a place of each other kind (its own range place, another root's, a
  range parameter, a local array, a part, an owner, a parameter's cell, a holder, a written site), each attacked
  with a program and a false check; a pointer the loop steps; a token gained or given away inside the loop; an
  invariant read or `cerastes_old` framed by a place that is off; values or flags kept across a write that
  reaches the cell; T-A's table against the tree (a reader it missed), T7's return if it went; T-C's argument or
  fix; `classify_va.py` (a kind too wide); C++ mode. Then **Audit LA** (30 minutes: the lint's diff, the base
  lint as oracle; no lint change ends a session unread). A fix: a re-read scoped to its diff, 30 minutes.
- **Commit 1. Split point.** Its mutation lane (`viper_mutate.py` on the new must-fail tests, its own
  `--vpr-dir`) follows; twins it yields are Commit 1m.

**Part U (the sweep; from Commit 1's frozen binary, in the background; on the box when it may run there).**
test-mutator: in a detached checkout of Commit 1 that is never committed (`S/unit-switch-wt`, the audit-worktree
recipe of handoff §4 with `build/env.sh` on Commit 1's frozen binaries; on the box, a second checkout beside the
lane), `S/tools/unit_switch.py` appends, in place, to every program whose base Viper declares `field tok` and has
a `while` (681 programs: only the array switch flips, never the heap switch) `#include <stddef.h>`, `#include
<stdlib.h>` and one function that allocates and frees an array of each of the eight integer types and a buffer
of each character type (a name no test uses; after the last line, so no `expect:` line moves; the copy's
`native-ok` line removed), then runs that checkout's `run_tests.py` over the changed files. A program whose
language, headers or options refuse the appended lines (an error or a rejection located in them) is listed and
skipped. **Expected: every program keeps its `expect:` lines.** The triage of each difference:
- a must-fail program that verifies: **stop** (a wrong program verified), unless its "Pins:" text says it is a
  false alarm on a correct program: then listed;
- a positive that fails, or an error that moves: reduced by the test-mutator; in a loop's places or clauses (the
  owners' included) → a finding for Part A, fixed through T-A's table if it is one of its sites, with Audit A's
  re-read; through item 17's rows outside a loop → §1's "Not built".
The table goes to `internal/pending/s11/unit-switch.md`.

**The full check and the close** (each session): Merge M if `main` moved; `CERASTES_LONG=1 scripts/check.sh` once,
after the last code change (the merge sort's Viper changes: the long tier runs); red: one targeted fix (a
30-minute re-read if it touches `src/`) and one more run; still red: the owner at once. Then, by
`.claude/agents/orchestrator.md`, "Closing the session":
- record 0065's "As built (S11)"; `internal/notes/m8.md`: the bullets of "Added by M4.5e2 session 5" that the
  session closed are removed, what stays open is added; `internal/notes/m4.8.md`: Part U's findings;
- at the row's close the planning's texts (`internal/pending/s11/planning/status-entry.md`, `questions.md`,
  `plan-md-rows.md`) are folded into `internal/status.md`, `internal/questions.md` and `plan.md` (row 4 done, its
  scope row to `internal/notes/done.md`, a Done row); session 1 alone folds the first two;
- **`internal/handoff.md` is main's text as merged, not rewritten:** S11 adds its result (five lines in the
  header block and §1, **naming `internal/pending/s11/s<n>/va-list.txt` and `vb-list.txt`**, the regeneration
  differences another session's merge must expect), its owner steps to §2, its open questions to §8, and removes
  nothing of another session's; if that passes 250 lines, S11's lines shrink to the header block and a pointer to
  its status entry. The owner's step: `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only s11`,
  then push, **before another session's close is merged; if it refuses, S11's next step is Merge M, the part's
  proofs on the merged tree and one more full check**;
- the status entry (60 lines at most; sessions used against 2; the start-up reading measured; every deviation;
  the cleanup per machine); the cleanup on every machine (the worktrees under `S/`, `refs/tmp/s11-*`, the box
  lane and container at the row's close, the watchdog if ours); `S/`'s reports to `internal/pending/s11/s<n>/`.

## 4. Session 2: Part B, the full check, the close

From Merge M and a baseline at the merged tip (Commit 1's regeneration is V-B's base). Hours: T-B by 1; the
snapshot by 2.5; Audits B and LB back by 4.5; Commit 2 by 5; the full check; the row's close. Open fixes of Part
A's come first.

**Part B (item 19b; V-B; Commit 2).** In session 1's fast path it is built by the same il-analyst after Part A's
snapshot (never two holders of `lower.cpp`: a fix of Audit A's comes first and is cut apart from Part B's lines
with the copy of `cut2.sh`'s `path=file`).
- **il-analyst:** T-B, then 19b at its sites (the `whole_place ?` and `h.whole || …` choices go; `add_token`
  gains the form), about 6 self-test cases `s11b_*` (a parameter beside a parameter that may be null; a local
  beside a null local; a part beside a null root; each with a vacuity twin and a leak twin).
- **edg-backend:** `S/tools/nulltest_pairs.py`, V-B's rule by line pairs; proof: every changed file meets it.
- **test-mutator** (about 12 files, `tests/memory/heap_loop_null_root_*.c`): spike 4's three programs and a
  `char` or array variant; twins: a false check after the loop; the borrowed block never freed (`leak`); a callee
  that keeps the block inside the loop (the back edge reports); two roots that are one block and both non-null
  (as before 19b).
- **lint-owner:** T-L on Part B's regeneration.
- **Proofs:** as Part A's with V-B: every changed program through Silicon in both modes (on the box), each
  outcome its `expect:` line, §5's rule.
- **Audit B** (60 minutes, fresh): 19b's premise at every site T-B lists, for each kind of root (a parameter, a
  root through a load, a pointer local, its entry ghost, an owner's value); the leak row: a program that drops,
  double-frees or hands on a block in an iteration beside a null root must still be reported; a root that is null
  at the entry and assigned in the loop; two null roots; `nulltest_pairs.py` (a wrong O accepted); C++ mode.
  **Audit LB** (30 minutes). **Commit 2. Split point.** Its mutation lane follows.

## 5. The time rule (fixed before the numbers)

For each program whose Viper a part changes: its Silicon time on the new binary and on the base, back to back on
one machine with the same jobs. **Accepted:** new ≤ 1.5 × base + 10 s for every program, and a long test under half
its `timeout:`. A program over the rule is run twice more on each side and the minima compared. Still over, in
Part A: **the narrowing** (pre-approved): the cell place is emitted only for a pointer local that has, anywhere in
the function, an assignment or initializer that is not a call of an allocation view, a null constant, or a copy or
an offset of a local that qualifies; the others keep their base text (failing closed: a place fewer); built by the
il-analyst, read by Audit A's re-read, stated in the record. Still over after the narrowing, or over in Part B:
stop and ask.

## 6. Ensemble

The orchestrator (Opus at `xhigh`: the record's text, the page, every commit, each briefing at spawn, Merge M, the
state log), the soundness-auditor (Fable at `xhigh`, a fresh instance per round: A, LA, B, LB and each re-read),
and Sonnet agents with the files the handoff's §4 gives each:
- **edg-backend:** the build, the baseline, the frozen binaries per proof, `S/tools/` (the tools' copies,
  `classify_va.py`, `nulltest_pairs.py`), the regeneration and rejection proofs, `internal/encoding.md`, the box
  lane and the full check. No change to `src/backend` or `src/driver` is expected: one that seems needed is a
  stop.
- **il-analyst:** `src/vir/lower.cpp`, `check.cpp`, the self-test cases and floors; one instance at a time,
  replaced from its state file at about 350k tokens.
- **test-mutator:** `tests/`, the flip, Part U, the `viper_mutate.py` lanes.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests,
  `scripts/testdata/`, `S/tools/lint_battery.py`.

Shares of the 3 runs while another session is live: test-mutator 1, edg-backend 1; the il-analyst, the lint-owner
and the auditor share 1 (the auditor's probes first). Of 12: test-mutator 5, edg-backend 3, il-analyst 2,
lint-owner 1, the auditor 4 only while no `run_tests.py` or `viper_mutate.py` run is active. Agents never call the
advisor, write each report to `S/<role>-report-<k>.md` too, keep a state file, and stop every process they start
(a stopped run's whole process group: handoff §4). Every reader and lint rule is briefed as positive
identification.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (self-test and its lint, `regen_vpr.py`, the corpus lint, `rejections.py`); the part's base times | Step 0; after each Merge M | recorded |
| T-A's, T-B's and T-C's probes on a frozen binary; the new tests on the base | at their table | the class fails, the rest as written |
| each sub-step's build, self-test and regeneration (no Silicon) | Parts A and B | only the part's V set changes |
| the part's proofs (§3, §4) | before Commits 1 and 2 | as written there |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`) and T-L's battery | before a commit that changes the lint | pass; each mutant by T-L's table |
| the new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| Part U | after Commit 1, in the background | every `expect:` line kept, by its triage |
| `viper_mutate.py` on the new must-fail tests | after Commits 1 and 2, a background lane | each new row killed |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | before Commit 1 | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 8. Questions, stop rules, acceptance

Settled before the session: 750 to 757 (Context). A question goes to the advisor first; one that blocks a commit
or a part goes to the owner at once by the handoff's §4 (a push notification, the question in text, the
15-minute timer; never the question dialog). **Stop and ask:** an outcome outside a table of §2; an `expect:` line
outside F1, or a golden, that would change; a Viper or map change outside V-A and V-B, or a line their scripts do
not account for; a wrong program that verifies and has no fix inside the item; an `inhale`, an axiom, a domain or
a trusted row; a change in a unit without an array beyond 19b; a need to edit `src/backend`, the fork or vlibc;
anything that would touch another session's worktree, branch, processes or lanes; a program over §5's rule after
its fallback. A finding that fails closed and is still open after three rounds is pinned with a home and committed
(decision 4 of the re-plan of 2026-12-04).

**Acceptance.** Session 1: Commit R; Commit 1 (F1 verifies in both modes; every shape of spike 1's class has a
positive and a twin; V-A exact; the Memory page without the limit); Part U run, its table written, no must-fail
program verifying outside its triage; the full check green; the close. Session 2: Commit 2 (spike 4's three
programs verify, their twins fail; V-B exact); the full check green; the row's close: record 0065's amendment
says "As built", `m8.md`'s bullets are gone, `plan.md`'s row 4 is closed, the owner has the fast-forward command.
A third session is a question to the owner the moment it is foreseen.

**Verification, end to end:** `build/cerastes verify tests/memory/heap_array_loop_struct_member_ptr_unit.c`
verifies in both modes and its false-check twin reports `check`; `python3 scripts/run_tests.py` over the new
tests and their `negative/` twins passes; `scripts/vprdiff.py` against the base shows V-A and V-B only, every
line accounted for by the two scripts; Part U's table; `CERASTES_LONG=1 scripts/check.sh` ends "all green".

## 9. What the planning session left

One commit on the branch `s11` (made from `main` `6e27aaf7`; nothing on `main`, no file of `src/`, `tests/` or
`scripts/`): this plan and `internal/pending/s11/planning/`: `spikes.md` (the four spikes' results, with each
file's name), the spike programs, the hand-edit script, the emitted and edited Viper and Silicon's outputs,
`cold-read.md` (the reviewer's report), and the three texts for the close (`status-entry.md`, `questions.md`
with 750 to 757, `plan-md-rows.md`). `internal/handoff.md` and `plan.md` are untouched: on `main` they belong to
the live sessions until they close (757); `plan.md`'s S11 rows are shortened by `plan-md-rows.md` at this row's
close.
