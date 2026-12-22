# S16 Three older holes: a leak not reported beside an `owning` parameter of a function without a body (727), a loop beside a structure pointer that may be null (763), the error category of a lend beside a held group (671) (one session, likely two): plan

Planned 2026-12-22 on `main` (`119d3d93`), approved by the owner the same day.

## Context

**Why.** Three sessions closed with questions about defects older than their rows, and the owner sent them to one
side session (his answers of 2026-12-22, in `main`'s handoff §8 and in the M4.7 worktree's):

| Lane | Question | Today | The owner |
|---|---|---|---|
| **A** | 727 (M4.7 session 2) | **Unsound:** a program that leaks is reported as verified | "Side session that can be combined with the side session that S11 asked for"; its form: answer 781 |
| **B** | 763 (S11) | Fail closed: a correct program gets `permission` | (a): "a short session of its own before M4.8 (the rule, its proofs, an audit)" |
| **C** | 671 (M4.6 session 9) | Fail closed: some wrong programs outside the suite end in the internal check (exit 3) instead of `permission` | (b), both halves (answer 780) |

Question 672 is not here: M4.6 session 10 built it (`0d353fb0`, branch `m4.6`); `main`'s §8 was session 9's copy.

**What the planning found** (read only on the tree at `119d3d93`; no spike, no build, no run; one cold read, whose
findings are in this text):
- **A.** `make` is only declared; `use` drops the block of `*p` and verifies:
  ```c
  int **make(CERASTES_OWNING int **p) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
                                      CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));
  void use(void) { int **q = NULL; int **p = make(q); }
  ```
  With `char **` for the parameter the leak is reported (the control). An `owning` parameter adds the implicit atom
  `p == NULL || owns(*p)` to `requires` and `ensures` (`src/backend/encode.cpp` 9013 to 9022). `closure_cover`
  (`src/vir/lower.cpp` 24323) finds that it could cover `owns(*r)` (`cov_of`, 12516: `p != null && p == r`, same
  pointee type), and the block clause of `*r` is dropped **on both sides**: the contract's conjunct is `true` (9517),
  the body's return rows stand under `false` (24385 to 24390), the site exempts nothing in the leak row (24002 to
  24007). Record 0055 item 3 calls that sound because the function "still holds that block at its return and is
  reported"; a function without a body (`Function::body == nullptr`) has no return. **And a body never proves the
  clause**, so keeping it for a declaration alone would let a second file free a block the defining file never
  proved (the cold read; answer 781). No test or doc example has the shape. M4.7 changed `may_cover` and `cov_of`
  (record 0076 item 8), not `closure_cover` or 9517: no textual conflict, one mechanism.
- **B.** A loop place's value guard says `pl.recv != o.recv` for every earlier value place of another root with the
  same field suffix (`add_place`, 26209; the heap place, 26559); for a member of a structure whose pointer is null
  nothing proves it (`x != loc(member(p, k), 0)`), and the place of `*x` is off. The liveness conjunct beside each
  site is null-tested already (26213, 26563). Every value guard starts as `root != null` and is only ever conjoined
  (the cold read). S11's hand edit verified (`internal/pending/s11/s1/il-analyst-b-report-1.md`, "Outside T-B"; no
  vacuity twin run); its count (`edg-backend-b-report-2.md`, step 4b, with the rule; the script was not kept): **122
  programs** change their Viper under a uniform test, 9 where an outcome could change.
- **C.** `own_param` (18995 to 19015) is the positive identification of question 668's own amount. The driver gives
  Silicon `--exhaleMode=2` exactly when the Viper has a line that starts with `predicate ` (`src/driver/silicon.cpp`
  56 and 88; decision 0071 item 13). Audit Q's S1 (`internal/pending/m4.6/s9/audits/auditor-report-q-1.md`, probes in
  `audits/q/q/`): in such a file the pre-668 text verified (`p1`, `p2`) and the keeping callee `p3` went from
  `permission` to exit 3; **`p4` goes the other way**; `w8k` (`if (p == q) keepr(p);`, `q` a literal's) went from
  `permission` to the internal check alone. Both texts are sound (record 0075 item 9), so lane C changes a
  verdict's category only. No static test is known for the alias half.
- **The lanes touch disjoint functions of `lower.cpp`** (C 18995 to 19015; A 9517 and 24323 to 24392; B 25947 to
  26770) and share the self-test's registration, `VIR_CASES_MIN`, the lint and two pages.

**Settled with the owner** (`internal/questions.md`, "The planning of S16", from 780: clear of M4.6's, M4.7's (to 732)
and S11's (to 772)): **780** question 671's answer is (b), both halves: the predicate half built, the provable-alias
half designed with the advisor and built only if a static test is found, else parked (it replaces (a) of
2026-12-21); 672 dropped as built. **781** lane A builds **both sides**: the clause kept for a function without a
body, and a function with a body proves it at each return where the result is not the covered object; if §4's rule
fails or an `expect:` line would change, the session stops and asks, with a refusal at the declaration as the
fallback.

**Settled by the planner, for the owner's review** (fail closed or without soundness content): **782** lane B's null
test is uniform at the receiver sites (the 122 programs of the question he answered), not narrowed to the 9; **783**
three lanes at once, each in its own worktree with its own il-analyst and test-mutator (the owner allowed more
agents of the existing definitions); lane A first; **784** the base is `main`; nothing waits for M4.6's or M4.7's
merge; **785** lane C's alias half has one candidate (T-C2); a mapped row at the return needs the owner.

§2 holds the rule texts: the orchestrator files them as amendments of records 0055, 0065 and 0075 before code
(invariant 6); from then on the records win over this plan.

## 0. Start

- **The owner's command:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16 && claude --agent
  orchestrator --model opus --effort xhigh`, first message `S16, session 1, from Step 0
  (.claude/plans/s16-leak-receiver-lend.md)`. Session 2, if there is one: the same worktree, `S16, session 2, lane C`.
- **Worktree** `.claude/worktrees/s16`, branch `s16`, made by the planning from its commit on `main`; no submodules
  and no build yet. Session directory `S = build/s16/s<n>`. **Lanes:** `S/lane-a`, `S/lane-b`, `S/lane-c`, worktrees
  on the branches `s16-a`, `s16-b`, `s16-c` made from Commit R, each with a build directory of its own (the recipe:
  `internal/pending/m4.6/s9/briefings/il-analyst-668b.md` 13 to 18 with
  `internal/pending/m4.6/s8/reports/edg-backend-base-report-1.md`). A lane's il-analyst and test-mutator write only
  in their lane's worktree. **One build at a time on the machine:** `flock <this worktree>/build/s16/build.lock cmake
  --build build/cmake -j 6`, whichever lane builds.
- **Other sessions may be live** (M4.6 session 11 in `.claude/worktrees/m4.6`; M4.7 in `.claude/worktrees/m4.7` with
  `m4.7-edg` and `m4.7-fork`). Nothing of theirs is touched: worktrees, branches, `build/`, processes, containers, box
  lanes (`~/cerastes-e1e2/base`, `~/cerastes-m4.7/base`), uncommitted files. **Never `cd` into another worktree** (it
  becomes the session's working directory): `git -C`, absolute paths, `git show m4.7:<path>`. **The session tools
  under `internal/pending/s11/s1/tools/` and `internal/pending/m4.6/s9/tools/` name other worktrees: never run them;
  edg-backend copies them to `S/tools/` with this worktree's paths.**
  - **The machine limit is the machine's** (12 verifier runs, 29 GB, 16 threads; handoff §4). While another
    orchestrator is live (a `claude … --agent orchestrator` process whose `/proc/<pid>/cwd` is not this worktree): at
    most **4** verifier runs of ours and never more than 12 minus `pgrep -c java`, each batch after `free -g` shows
    6 GB available; no local `check.sh`; no watchdog of ours while one runs. With none live: 12, and
    `internal/pending/m4.6/s3/watchdog.sh` started, stopped at the close. `regen_vpr.py -j 2`.
  - **Batches of more than 40 runs go to the box** (the Silicon sets, lane C's sweep, the mutation lanes, the full
    check): our own lane `~/cerastes-s16/base` (a clone from a bundle, `scripts/bootstrap.sh` in our container
    `s16-check`), always `docker run --init --memory <n>g`; `uptime` and `free -g` first; the recipe
    `internal/pending/m4.6/s6/briefings/full-check.md` and S11's `box.sh`, `box_remote.sh` (copied). **Nothing of
    ours starts there while another session's full check or an EDG suite runs; our full check waits for theirs.**
    If the box is taken, a batch runs here inside the shares (a deviation, logged).
- **Merge M** (a merge, never a rebase; a commit that holds nothing else): before the full check if `main` is no
  longer the base. Expected conflicts: documents (`internal/handoff.md`, `status.md`, `questions.md`, `plan.md`: both
  sides by date), `scripts/check.sh` (`VIR_CASES_MIN`), the self-test's registration. After it: the build, a
  regeneration that differs from the last only by what the merged session's handoff lists, each lane's tests.
- **Read at start (about 85 KB):** this plan; `internal/handoff.md` (§4 binds); record 0065 item 19 from "Amended by
  S11" to the end of "As built (S11…)" (`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md` 1035 to
  1170); record 0055 item 3, "Covered atoms" (`0055-owning-fields.md` 181 to 190); record 0075 item 9, "Amended in
  session 9" (`0075-chars-and-strings.md` 261 to 308); Audit Q's S1 (`auditor-report-q-1.md` 63 to 70). To the
  briefings only: `internal/pending/s16/planning/cold-read.md` (its site lists and what it confirmed);
  `internal/pending/m4.6/s9/designs/design-668.md` §2.2 and §2.3; S11's two reports above and
  `internal/pending/s11/s1/briefings/`; `internal/pending/m4.6/s9/briefings/edg-backend-base.md`.
- **Advisor checkpoints:** before Commit R (A's and B's texts with T-A's and T-B's tables); T-C2's design and Commit
  R2; before each of Commits 1 to 3; before the close.

## 1. Scope, with each form's consumer

**Built, each for the owner's answer to its lane's question** (the pages and `internal/encoding.md` for invariant 8):
- **A:** the block clause of a covered output atom under `!cov`: in the contract of a function whose body is not
  verified, and in the return rows of one whose body is (§2, A);
- **B:** the null test on the other root in the receiver disjointness of a loop's value places (§2, B: 19d); the
  Memory page without the limit;
- **C:** in a file that declares a predicate, the lend's text chosen per kind of callee site (§2, C1); a call whose
  alias the caller can prove: T-C2's static test, or the parked probe; the Memory page's limits as built.

**Not built (each with its home):**
- A body that returns a fresh block where the cover is false: still reported at its return (record 0055's false
  alarm, fail closed); the caller-side clause for a function **with** a body (the first build's cost): M8.
- A `static` local's cover seen from another file: question 726 (the page: M4.7 session 3; the fix: M6).
- The other false alarms of `internal/notes/m8.md`, "From S11"; a receiver disjointness no program shows: M8.
- A mapped row at the return for the aliased model, which would also close record 0075 item 9's keeping-callee
  limit (`w1`, `w6`): counted by a scan, a question at the close (785). Question 668's other listed limits: M8.

**Flips (pre-approved with this plan; any other `expect:` line or golden that would change is a stop).**
- **F1 (lane B):** `tests/memory/negative/heap_loop_null_root_receiver_false_alarm.c` becomes the positive
  `tests/memory/heap_loop_null_root_receiver.c` (`expect: verified`, `expect: native-ok`, its `twin:` line dropped;
  its "Pins:" text says the fixing session re-expects it), by `git mv` staged in Commit 2. It was the only negative
  twin of `heap_loop_null_root_receiver_nonnull.c`: that file gets a new one (`tests/README.md` 908 to 917).
- **V-A (lane A, Viper only):** (1) a program that declares a function without a body whose `ensures` has a covered
  block site: that method's postcondition, the block conjunct under `!cov ==>` (predicted: no program of the
  suite); (2) a program with a body that has such a site (the functions that hand out a `static` structure with an
  owning field, 0054 item 7's leaf cover): the site's return rows, now under `!cov` (the list is cut before code by
  the rule T-A gives). Every changed program keeps its `expect:` lines in both modes; **one that does not is a
  stop**.
- **V-B (lane B, Viper only):** new and base files have the same number of lines, and **each changed line is its base
  line with `(O != null) ==> ` set in front of one or more conjuncts `(X != Y)` of two receivers**, O the root of the
  other place; a conjunct null-tested in the base is unchanged. The list is cut by rule from the baseline before any
  code (about 122 programs and their self-test cases). A pinned false alarm among them, other than F1, that
  verifies: a stop (invariant 1); none is known.
- **V-C (lane C):** predicted empty (none of the 134 `heldgroup_*` files declares a predicate); a program of the
  suite that T-C2's test reaches keeps its `expect:` lines in both modes.
- **For each list:** a changed file outside it that meets its line rule is listed, not a stop. Every other program's
  Viper and map, the rejection corpus and every golden: byte-identical. A file in two lanes' lists is classified by
  both rules. An older self-test case's text pin changes only where the pinned line is exactly a V rule's change,
  each listed (S11 changed one in `selftest_cases47.inc`).

## 2. The rule texts (revised only by the tables below and the audits)

**A. Record 0055 item 3, "Covered atoms", amended by S16 (question 727; answer 781).** The closure of an output atom
that an implicit atom can cover is no longer dropped: it stands under the negation of the cover, `cov` being
`cov_of`'s condition for the output atom `closure_cover` matches (T-A: one atom, or the disjunction).
- *(i) A function whose body is not verified* (no body): the block conjunct of the covered site reads `!cov ==> <the
  clause>` in its contract, so a caller receives the block where the result is not the covered object, may free it,
  and is reported with `leak` if it drops it.
- *(ii) A function with a body:* its postcondition is unchanged (the conjunct stays `true`; the first build's cost,
  170 s for two calls in one caller, was the callers'), and **the site's return rows stand under `!cov`** where they
  stood under `false`: the rows that prove the function holds the block and that it is apart from every other
  `ensures` site. The leak row is unchanged (the site exempts nothing).
- *Sound.* In one unit (i) hands a caller only what the trusted contract states and (ii) adds proof rows. Across two
  units, for a cover the declaration can see (an `owning` parameter's): a verified body has at each return the cover
  or, by (ii), the clause's facts, and the declaring unit assumes exactly `!cov ==> <the clause>`. (A body that
  holds the block there is still reported by the leak row, so a verified body has the cover or a null pointer.) A
  `static` local's cover seen from another unit is question 726's. No `inhale`, no axiom.

**B. Record 0065 item 19, new sub-item 19d, amended by S16 (question 763): a null test on the other root in the
receiver disjointness.** Wherever the value guard of a loop's place says that its receiver is not the receiver of a
value place of **another** root O with the same field suffix (`add_place`'s conjunct, the heap place's, and the
sites T-B adds), it reads `O != null ==> recv != recv_O`, O being that place's root. Unchanged: O a global's own
address, an array or a local cell (never null); two places of one root; a conjunct that stands under the other
place's own guard. *Sound because* the conjunct says only "the other place is not on this cell": where `O == null`
every value place of O is off (its guard begins with `O != null`, a pointer local's with its null test: read site by
site, T-B), so no cell is held twice, and where `O != null` the conjunct is the old one; the place adds no
permission (its amounts are the entry's, and Silicon proves the invariant at the entry and at the back edge). *What
it gives back:* an access of a cell in a loop while a structure pointer that comes before it (a local declared
earlier, a parameter) is null at the loop's entry; 19b's sentence "What it does not" and its pin go.

**C. Record 0075 item 9, "Amended in S16" (question 671; answer 780); filed by Commit R2, after its tables.**
*C1.* In a unit whose Viper declares a predicate (the driver's own test, decision 0071 item 13) a lend that takes
the own amount elsewhere takes, **per kind of callee site**, the text T-C1 gives it: the pre-668 text where, with
it, the correct program verifies and its keeping-callee twin reports the user's error alone; the own amount
otherwise. Both texts are sound, so the choice changes a verdict's category, never whether a wrong program verifies.
*C2.* A call whose argument the caller can prove to be a held group's cell: T-C2's test and text if one is found;
otherwise the limit stays listed, with its parked probe.

**Step 0 tables** (an outcome outside a table is a stop).

**T-A (il-analyst-a; 60 minutes, read only but for probes on the frozen base, before lane A's code).** Every reader
of `closure_cover` and `cov_of` (9517, 24004, 24387; `cov_of`'s callers 13072, 13228, 15497, 15501, 23038, 24343):
what each emits today for a function with and without a body, what the caller receives, the Viper line each change
touches, V-A (2)'s list rule; which rows 24387's guard governs; every kind of function whose body is not verified.
**The "before" probes:** the planning's program; a body that returns, where the cover is false, a pointer whose
block it does not hold (expected to verify today: by reading, not run). Also, read only: record 0076 item 8 and
`may_cover`, `cov_of` of the branch `m4.7` by `git show` (the fix reads whatever `cov_of` returns).

| Outcome | What is built |
|---|---|
| 9517's conjunct for a contract without a verified body, 24387's guard for a verified one; `cov` as `cov_of` gives it | A as written; the sites and line kinds in the record |
| another reader drops a row or a fact by the same argument (the leaf cover at 15497, a `reads` closure) and the il-analyst finds, in 30 minutes, a wrong program that verifies for it | the same form there, in the record before code, with its pair of tests; Audit A reads it |
| such a reader, no wrong program found | unchanged; a line in `internal/notes/m8.md` |
| the wf method's pairwise assert of a contract without a body (36068 to 36101) is not under `!cov`: a contract with an owning field on both the parameter's and the result's structure fails its own check, before and after | unchanged, pinned by a test of that variant (fail closed); a line in `m8.md` |
| the "before" body does not verify today (the body's side is already proved by another row) | (ii) is not built; (i) alone, the record says why; the advisor reads it |
| `cov` cannot be stated at a site, a new kind of row is needed, or a body kind cannot be told | stop |

**T-B (il-analyst-b; 30 minutes, read only, before lane B's code).** Every receiver disjointness between two roots
that `loop_places` and the loop's lowering build (each `Ne` over two receivers of value places): the two roots,
whether the other can be null, the line that turns each value place of that root off for a null root, whether it is
null-tested today. Known: 26209, 26559 (row 1); 26750 (a local cell: row 2); 27365, 27374, 31570 (under the other
side's guard: row 2).

| Outcome | What is built |
|---|---|
| a value place against a value place of another root that is a parameter, a loaded or derived root, a pointer local | 19d's form |
| the other root is never null (a global's own address, an array, a local cell); or the conjunct stands under the other place's own guard | unchanged |
| another site of the family | 19d's form **only if** the il-analyst constructs, in 30 minutes, a correct program that fails for it; else unchanged, a line in `m8.md` |
| some value place of the other root is **not** off where that root is null | stop: 19d's premise fails there |

**T-C1 (il-analyst-c and test-mutator-c; 60 minutes, before lane C's code; no `src/` edit).** (1) How the lowering
can know, when `call_atoms` runs, that the emitted file will have a `predicate ` line (they come only from
`src/viper/emit.cpp` 504 and 509; `out_.predicates`, `lower.cpp` 10136; one declared on demand may come later): the
test must be exact against the emitted text, and a self-test case pins it. (2) For each row of `design-668.md`
§2.2's table that takes the own amount (`Owns`, `OwnsRange`, a `Reads` cell with a group of its field, a `Reads`
cell the caller owns, an unbounded `ReadsRange`) and each kind of group (a literal, a read-only global), in a unit
with a used predicate (models: Audit Q's `p1` to `p7`; **no loop in a probe**: the pre-668 binary also lacks S11's
lowering): the correct program and its keeping-callee twin on the frozen base (the own amount) and on the binary of
`3ed5d389^` (the pre-668 text), both modes.

| Outcome, per row | What is built |
|---|---|
| pre-668 text: the correct program verifies and the twin reports the user's error alone; own amount: the twin ends in exit 3 or reports more | the row keeps the pre-668 text in a predicate unit |
| no difference between the texts; or the pre-668 text is the worse (the correct program fails, the twin reports more: `p4`) | the row keeps the own amount (no change) |
| the outcome differs by kind of group or by mode | the row is split by it where that can be told at the call; else the own amount |
| the lowering's test cannot be made exact | built on a test that errs toward the own amount (today's text); if none does: stop and ask |
| a wrong program verifies with either text | stop: the owner at once (an unsound finding of its own) |

**T-C2 (il-analyst-c: a design, 45 minutes, read only; then the advisor).** Candidate: the call is dominated by a
branch or a `CERASTES_CHECK` whose condition equates the lent parameter with a pointer rooted in a held group (the
walker of `literal_rooted` and the string-root chain), neither assigned between the test and the call; such a call
keeps the pre-668 text.

| Outcome | What is built |
|---|---|
| a test decided from the VIR at the call, under which `w8k` reports `permission` alone, `w8b` verifies, and every correct probe the design lists (the equality under `\|\|`, negated, in a loop, after a join, through a second local) verifies as it does today | built: C2 in the record, a pair of tests, a self-test case |
| no such test in the time box, or the advisor or Audit C shows a correct program that the restored text sends back to the internal check | not built: `w8k` and `w8b` parked under `internal/pending/s16/s<n>/parked/` (the harness cannot expect exit 3: `tests/README.md`, the exit table), the limit kept in the record and on the page, a line in `m8.md`, the owner told at the close |
| the design prefers the mapped row at the return | not built (785): edg-backend counts by a scan the programs whose Viper it would change; a question at the close |

**T-L (lint-owner; on each lane's first regeneration).** The base lint (`CERASTES_JOBS=1`) over the lane's changed and
new files, then its battery (a copy of S11's `lint_battery.py`): B: the null test's antecedent dropped, the wrong
root or the place's own root tested; A: `!cov` dropped, `cov` in its place, another atom's cover; C: the two texts
swapped. Outcomes as S11's T-L: a new line the base lint refuses → that rule admits exactly the new form (positive
identification); a mutant that lints clean while no must-fail twin verifies with it → listed; one with which a
must-fail twin verifies → blocking: a rule, or a stop.

## 3. The session

Hours from the start: Step 0 by 1.5; the tables by 2.5; Commit R by 3; the snapshots of A and B by 5; their audits
back by 6.5 (B's with the lint's); Commit 1 by 7, Commit 2 by 7.5; the full check after the last commit (3.5 to 5
hours on the box), the close written while it runs. **Lane C's code starts only if T-C1 and T-C2 are settled by hour
4.5 and the orchestrator's context has not been compacted; then Commit R2 by 5, its snapshot by 6.5, Audit C back by
7.5, Commit 3 by 8.** Otherwise the tables' results are saved and lane C is session 2. Never start a lane's code
after a compaction. **Lane A has the first call on every shared resource** (it is the unsound one).

**Step 0.** edg-backend: the submodules with `--reference` (the main checkout's), `scripts/bootstrap.sh`; the tools'
copies; the frozen base binaries (`S/frozen/base/`) and the baseline into `S/base/` (the VIR self-test and its lint,
`regen_vpr.py`, the corpus lint, `rejections.py` with the raw outputs: the recipe of
`internal/pending/m4.6/s9/briefings/edg-backend-base.md` with this worktree's paths); a frozen binary of
`3ed5d389^` for T-C1 (a detached side worktree, removed after the build); V-B's list by step 4b's rule
(`S/tools/receiver_count.py`, written again), V-A (2)'s by T-A's. The il-analysts: T-A, T-B, T-C1 (1) and T-C2 from
the first minute; their probes wait for the frozen binaries. The test-mutators: each lane's tests pre-registered
(below), each run once on the frozen base for its "before" outcome. lint-owner: T-L's list (every lint rule and
test that reads a value place's guard, a contract's or a return's block rows, or a lend's amount).

**Commit R** (documents only; the advisor reads it first): A's and B's texts under records 0055 item 3 and 0065 item
19 (19d), with T-A's and T-B's sites and line kinds; the lane worktrees are made from it. **Commit R2** (the same
way): C's text under record 0075 item 9, with T-C1's rows and T-C2's outcome, before lane C's code.

**Each il-analyst owns, in its lane:** `src/vir/lower.cpp`, its new `.inc`, its two lines in `src/viper/selftest.cpp`
(the include and the `define_…_cases()` call), and an older case's text pin only as §1 allows. **Each lane's proofs
before its cut:** the regeneration against the base (its V set exactly, every line classified by its script);
`rejections.py --base` with `internal/pending/m4.5f5/s4/tools/rejtexts.py` (no difference); the self-test (0
problems; changed cases = its list and the new), the new and changed cases through Silicon; both lint commands with
this worktree's lint text, 0 refused; its changed programs through Silicon in both modes, §4's rule; the new tests
once; `run_tests.py --check-headers`; `scripts/format.sh --check` (after `git add -N` of the `.inc`); for B and C
`scripts/build_docs.sh` and `check_doc_examples.py`.

**Lane A (727; V-A; Commit 1).**
- **il-analyst-a** (`selftest_cases77.inc`): `closure_cover` returns the cover's condition; 9517 keeps the conjunct
  under its negation for a contract without a verified body; 24387's guard is `!cov` for a verified one; the leak
  row unchanged; about 8 self-test cases `s16a_*` with text checks (each side; the `char **` control and a function
  with no cover unchanged; two covered sites).
- **test-mutator-a** (about 12 files, `tests/memory/owning_param_nobody_*.c`, `owning_cover_body_*.c`, both modes):
  the planning's program (`expect: error leak`; `git show m4.7:internal/pending/m4.7/s2/probes/q727_p2.c`) and its
  control; the correct caller that frees `*p` (a false `permission` on the base: by reading); the result that may
  be the argument (pre-registered after T-A); two and three calls in one caller (§4); **the body's side:** T-A's
  "before" body (`expect: error permission` at its return), a body that returns its parameter (verified), one that
  returns a fresh block there (reported, as today), a function that hands out a `static` structure (unchanged);
  the wf variant's pin; twins: a double free of `*p`, a false check after the call.
- **edg-backend:** `S/tools/classify_va.py` from T-A's line kinds; "The cover" in `internal/encoding.md` (about 903).
- **Audit A** (75 minutes, fresh, on the snapshot's audit worktree): a function without a body with one, two and
  mixed `owning` parameters, the result covered, not covered, unknown, with a leak, a double free and a use after
  free around each; the block received twice (by the implicit atom's closure and by the kept clause); **pairs of
  files, each verified alone, whose whole is wrong** (a body and a declaration of one contract, for an `owning`
  parameter's cover; a `static` local's is 726's, noted only); return rows that pass while the clause is false;
  a wrong program through each reader T-A left unchanged; `classify_va.py` (a kind too wide); C++ mode; read
  only, the fix over M4.7's `may_cover` and `cov_of` (a note for its Merge M).

**Lane B (763; F1, V-B; Commit 2).**
- **il-analyst-b** (`selftest_cases78.inc`): a helper beside `apart_unless_null` for receivers; 19d at T-B's sites;
  about 6 self-test cases `s16b_*` (a local beside a null structure local; a parameter beside a null structure
  parameter; a loaded root; a global root unchanged; each with a vacuity twin).
- **edg-backend:** `S/tools/recvtest_pairs.py` (a copy of S11's `nulltest_pairs.py` for receiver conjuncts, with its
  test); 19d's clause in `internal/encoding.md`'s loop-place paragraph.
- **test-mutator-b** (about 13 files, `tests/memory/heap_loop_null_root_receiver*.c`, `loop_null_struct_param_*.c`):
  F1 and the new twin of `…_nonnull.c`; **a structure parameter under `o == NULL || cerastes_owns(*o)`** beside a
  cell written in the loop (S11's Audit A, N6; in a unit without a heap call too); a `char` member; two null roots;
  twins: a false check after the loop, the vacuity twin S11 did not run, `x` really the member's address with `p`
  not null (`permission` as before), a write through the null `p`. The tests `…_declared_after.c` stay.
- **The orchestrator:** `doc/modules/ROOT/pages/memory.adoc` loses the limit's sentence (about line 636).
- **Its Silicon set:** every pinned false alarm of the set first, its exact error list.
- **Audit B** (60 minutes, fresh): 19d's premise at every site T-B lists, for each kind of root (a parameter, a
  loaded root, a pointer local, its entry ghost, an owner's value); two places that are one cell with both roots
  non-null (reported as before); a root null at the entry and assigned in the loop; the other place's cell written
  in the loop and read after it; `recvtest_pairs.py` (a wrong O accepted); "text only" for the 113, by reading;
  C++ mode.

**Lane C (671; V-C; Commit 3), behind its gate.**
- **il-analyst-c** (`selftest_cases79.inc`): C1 inside `own_param` (18995 to 19015) and a predicate test it calls;
  `own_live_perm`, `own_cell_perm` and both `E m {…}` lines of step 4 (19045, 19114) are **read only** (M4.7 changed
  around them); C2 if T-C2 says so; about 6 self-test cases `s16c_*` (each built row with and without a predicate).
- **test-mutator-c** (about 12 files, `tests/memory/heldgroup_pred_*.c`): each built row's correct program and its
  keeping twin (`expect: error permission`), from Audit Q's `p1` to `p7`, `w8*`. **The predicate sweep** (a proof,
  no form): in a detached checkout that is never committed, a used predicate appended after the last line of each
  `heldgroup_*` file (`heldgroup_lend_strcpy_into_range_param_wrong.c` skipped: load-sensitive), run on the lane's
  binary and on the base. Triage: the same outcome on both is listed, no finding (the predicate puts the whole
  file in exhale mode 2); a difference that is a built row of T-C1 is expected; any other is a finding for the
  lane; a must-fail program that verifies is a stop.
- **edg-backend:** the lend's paragraph of `internal/encoding.md`. **The orchestrator:** the Memory page's listed
  limits of the lend (about line 1796), as built.
- **Audit C** (45 minutes, fresh): the lowering's predicate test against the driver's on the emitted text (a file
  where they disagree); each built row against T-C1's runs; C2's test (a correct program sent back to the internal
  check; a call it reaches where the alias is not provable); the sweep's triage; C++ mode.

**The lint.** One lint-owner, in this worktree, for the three lanes in the order their regenerations arrive (A
first). **Audit L** (30 minutes, fresh, the base lint as oracle) reads the lint's diff before the commit that carries
it (a lane's hunks cut with `cut2.sh`'s `path=file`); no lint change ends a session unread. A fix of any audit: a
re-read scoped to its diff, 30 minutes.

**Landing a lane** (A, then B, then C, or as they are ready with A first; the orchestrator edits no file of `src/`
or `scripts/`). In the lane's worktree: its il-analyst merges `s16` into the lane's branch and joins
`selftest.cpp`; edg-backend sets `VIR_CASES_MIN` (`scripts/check.sh` 164) and joins `internal/encoding.md`; the
orchestrator joins `memory.adoc`; **the assembled proof** there: the build, the self-test with 0 problems, a
regeneration in which every file outside the landed lists is the base's byte for byte and every file of this lane's
list is the lane's audited regeneration byte for byte unless an earlier lane's list holds it too, the rejections
identical, format, headers. Then the orchestrator cuts the commit onto `s16` (the copies of `cut2.sh`, `land.sh`).
Each commit is a split point; its mutation lane (`viper_mutate.py` on the new must-fail tests, its own `--vpr-dir`,
the box) follows, and twins it yields are Commit `<n>m`.

**The full check and the close.** Merge M if `main` moved; `CERASTES_LONG=1 scripts/check.sh` once, after the last
code change (the box; three long tests are in V-B); red: one targeted fix (a 30-minute re-read if it touches `src/`)
and one more run; red only on Silicon timeouts under the box's load: those files run alone here and the stages not
reached on their own, said plainly; still red: the owner at once. Then, by `.claude/agents/orchestrator.md`,
"Closing the session":
- "As built (S16)" under each amendment; `internal/notes/m8.md` (the first bullet of "From S11" and what the lanes
  closed go; what stays open is added) and `m4.8.md` alike;
- **for M4.7's Merge M** (the handoff's header and `internal/notes/m4.7.md`): the lists
  `internal/pending/s16/s<n>/va-list.txt`, `vb-list.txt`, `vc-list.txt` and their self-test lists; `may_cover`,
  `cov_of` (M4.7's) and `closure_cover` (lane A's) are one mechanism, lane A's tests the tripwire, with Audit A's
  note; record 0076 item 8 (B)'s reason ("the lowering drops the block of a covered output") is gone; lane A's form
  reaches `fnptr_ext_<k>`, a trusted method without a body; the self-test files 77 to 79 are taken;
- `internal/questions.md` ("S16 session <n>", from 786), `internal/status.md` (60 lines at most; sessions used
  against 1 (2); the start-up reading measured; every deviation; the cleanup per machine), `plan.md` (the row done,
  its scope row to `internal/notes/done.md`), `internal/handoff.md` rewritten within 250 lines with the owner's
  step `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only s16`, then push;
- the cleanup on every machine: the lane worktrees and branches, the audit worktrees, `refs/tmp/s16-*`, the box
  lane and container, the watchdog if ours; `S/`'s reports to `internal/pending/s16/s<n>/`.

## 4. The time rule (fixed before the numbers)

For each program whose Viper a lane changes: its Silicon time on the lane's binary and on the base, back to back on
one machine with the same jobs. **Accepted:** new ≤ 1.5 × base + 10 s for every program, and a long test under half
its `timeout:`. A program over the rule is run twice more on each side and the minima compared. Lane A's new
clause has no base: its two-call and three-call tests are accepted under 60 s a mode. Still over: stop and ask
(lane A's fallback is answer 781's refusal; lane B has none).

## 5. Ensemble

The orchestrator (Opus at `xhigh`: the records' texts, the pages, each briefing at spawn, every landing and commit,
Merge M, the state log `S/orchestrator-state.md`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
round: A, B, C, L and each re-read), and Sonnet agents from the existing definitions:
- **edg-backend** (one; a fresh instance from its state file at about 350k tokens, and for the box): the build, the
  baseline, the frozen binaries, the lane worktrees, `S/tools/`, the lists and classifying scripts, each lane's
  no-Silicon proofs and the assembled proof, `scripts/check.sh`'s floor, `internal/encoding.md`, the box and the
  full check. A change to `src/backend` or `src/driver` that seems needed is a stop.
- **il-analyst-a, -b, -c:** each the one holder of `lower.cpp` in its lane's worktree, with the files §3 gives it.
- **test-mutator-a, -b, -c:** each its lane's test files in its lane's worktree, its Silicon set, its mutation
  lane, and for C the sweep.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests,
  `scripts/testdata/`, the batteries.

Shares of the 4 runs while another session is live: lane A 1, lane B 1, lane C with the lint-owner 1, edg-backend 1;
an audit's probes take its lane's share for its time box. Of 12: lane A 3, lane B 3, lane C 2, edg-backend 2,
lint-owner 1, an auditor 1. Agents never call the advisor, hand back at most 40 lines with the path of the full
report (`S/<role>-report-<k>.md`), keep a state file, use absolute paths, and stop every process they start (a
stopped run's whole process group). Every reader and lint rule is briefed as positive identification.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline; the pre-668 binary's build | Step 0; after Merge M | recorded |
| the tables' probes on the frozen binaries; each lane's new tests on the base | at their table | A: the leak verifies, the control reports it; B: the pin fails; C: Audit Q's outcomes |
| each lane's build, self-test and regeneration (no Silicon), per sub-step | in its lane | only its V set changes |
| each lane's proofs and the assembled proof (§3); the Silicon sets (V-A (2); V-B, about 122 programs; the sweep, 133 files; both modes, both binaries) | before Commits 1 to 3; the box over 40 runs | as written; `expect:` lines kept; §4 |
| the lint's three test scripts and T-L's batteries | before a commit that changes the lint | pass; each mutant by T-L |
| the new and changed tests through `run_tests.py`, once each, timed (one runner at a time) | at their lane, on a build no queued fix replaces | as written |
| an auditor's probes, in its time box and share | each audit | reported |
| `viper_mutate.py` on the new must-fail tests | after each commit, in the background | each new row killed |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | before Commits 2 and 3 | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 7. Questions, stop rules, acceptance, verification

Settled before the session: 780 to 785 (Context). A question goes to the advisor first; one that blocks a commit or
a lane goes to the owner at once by the handoff's §4 (a push notification, the question in text, the 15-minute
timer; never the question dialog); a blocked lane does not hold the others. **Stop and ask:** an outcome outside a
table of §2; an `expect:` line outside F1, or a golden, that would change; a Viper or map change outside V-A, V-B
and V-C, or a line their scripts do not account for; a wrong program that verifies and has no fix inside its lane;
an `inhale`, an axiom, a domain or a trusted row; a need to edit `src/backend`, `src/driver`, the fork or vlibc;
two lanes that need one function of `lower.cpp`; anything of another session's; a program over §4's rule. A
finding that fails closed and is still open after three rounds is pinned with a home and committed.

**Acceptance.** Commit R. **Commit 1:** the planning's program reports `leak` in both modes, its control still
does, the correct caller verifies, T-A's "before" body is reported; V-A exact; Audit A passed. **Commit 2:** F1
verifies in both modes with its twins failing; the structure-parameter shape verifies or is pinned with its cause;
V-B exact; the Memory page without the limit; Audit B passed. **Commit 3** (this session or the next): Commit R2;
T-C1's rows as built, `p3`'s test reporting `permission` alone; C2 built or parked by its table; V-C exact; the
sweep's table; Audit C passed. Every program of a V set at its `expect:` line. The full check green; the close,
with M4.7's merge notes. A third session is a question to the owner the moment it is foreseen.

**Verification, end to end:** `build/cerastes verify` reports `leak` for `tests/memory/negative/
owning_param_nobody_leak.c` and verifies `tests/memory/heap_loop_null_root_receiver.c`, each in both modes;
`scripts/vprdiff.py` against the base shows V-A, V-B and V-C only, every line accounted for by the lanes' scripts;
`CERASTES_LONG=1 scripts/check.sh` ends "all green".

## 8. What the planning session left

One commit on `main` (documents only; nothing pushed), and the branch `s16` with the worktree
`.claude/worktrees/s16` made from it: this plan; `internal/pending/s16/planning/cold-read.md`; `internal/handoff.md`
rewritten for S16's orchestrator (M4.6 session 9's state, steps and answered questions went: they are in
`internal/status.md`, `internal/questions.md`, `git show 119d3d93:internal/handoff.md` and the handoffs of the
branches `m4.6` and `m4.7`); `plan.md` (the row S16); `internal/questions.md`, "The planning of S16" (780 to 785);
`internal/status.md`, the planning's entry. Nothing of `m4.6`, `m4.7` or their worktrees was touched.
