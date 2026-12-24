# S14 Walks that keep their structure: a loop may walk a list or tree and keep it (two sessions, likely three): plan

Planned 2026-12-24 on `joined` (`main` + M4.7 session 7 + S13 + S17), approved by the owner the same day. The branch `s14`
holds `joined`'s close (`ddb338ea0a`; its joint full check is green at `8680fa92`); the spikes ran on the frozen build of
`2f6e4825`; `src/`, `scripts/` and `include/` are the same in the three.

## Context

**Why.** A loop that walks a list or tree and leaves the nodes in place (a count, a search, a walk to the last node) is
`leak` at its back edge today: the node the loop opened and moved past is covered by no instance. The pages send users to
recursion. The owner's direction (2026-12-08, question 571): Viper's magic wands, written by an encoder rule, not list
segments. `push_all.c`, the last owed VeriFast port, needs it over a user's predicate with its count carried.

**What a user gets.** For a list or tree owned through `owning` members, nothing new to write: `while (n != NULL) { ...; n =
n->next; }`, `for (p = h; p != NULL; p = p->next)`, `while (n->next != NULL) n = n->next;`, a search with `break` or `return`, a
write into each node, a write into the last node after the walk, a tree descent, and such a walk inside another loop all
verify, and the function owns the whole structure again afterwards. For a predicate of the user's own, one new loop clause,
`CERASTES_KEEPS(when, then)`, and `push_all.c` whole.

**The owner's answers at this planning (2026-12-24, the question dialog; logged from 1400):**
- **1400** Spikes during planning: yes, at most 3 Silicon runs at once here.
- **1401** Fable during execution: **twice a session at most**: the advisor's read of the record before it is filed, and one
  audit of the session's riskiest new semantics. Every other audit round, every re-read and every checkpoint is Opus. The
  Sonnet agents get an Opus advisor of their own and never reach Fable (§5).
- **1402** Scope: both halves of the row (members-owned structures, and a user's predicate with `push_all.c`).
- **1403** The annotation: a loop clause `CERASTES_KEEPS(when, then)` with `cerastes_whole(g(n))`; `CERASTES_KEEPS()` when
  nothing is carried.
- **1404** A node dereference in the condition of a kept walk: build it.
- **1405** A kept walk inside another loop: build it (against the recommendation).
- **1406** A walked list that the function then drops stays `leak` at the loop's closing brace: no existing `expect:` line changes.
- **1415** S13's open question 1208 (a record beside the list whose first node owns it): repair it in S14 (Commit Q, §1).

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **1407** The list is given back at **fixed places** (right after the loop, or after the last statement that still uses the
  walking pointer), not where it is next needed: the on-demand form was built first and gave a correct `stack_push_all` a
  false `permission` (`spikes.md`, "What changed the design").
- **1408** A walk over a user's predicate is a kept walk only with the clause. So no existing program over a user's predicate
  changes its Viper, and the forgotten-`free` tests over `nodes(n)` keep their one `leak`.
- **1409** Each part of the clause that applies no getter is evaluated into a ghost when a wand is made; the wand names only
  ghosts, getters and operators (Silicon refuses a leak row whose bound variable stands inside a larger term: measured).
- **1410** A walk inside a walk of the same list is `termination` at the outer loop (the size fact does not survive the inner
  give-back: the limit of question 574), pinned, M8. A walk inside a loop that holds the list and has an integer measure verifies.
- **1411** No new error category; the dereference is also accepted in the `for` step of a kept walk (the usual way to write one).
- **1412** The planning's commit is on `s14`, cut from `joined`, not on `main`: S14 needs S13's and session 7's code, and a
  commit on `main` now would turn the owner's fast-forward of `joined` into a merge.
- **1413** The cold read's corrections, after the approval (below): the sentences of §2 marked **(C)**.

**The cold read** (Opus, after the approval; `internal/pending/s14/planning/cold-read.md`) found no wrong program that the
rule lets verify; two places where the first text could not be built (the leak rows of a walk inside a walk; a `return` in
a loop inside a walk) and eleven smaller faults. Each is fixed in §2 or listed in §1; two of its four programs were run.

**What the spikes showed** (the frozen `joined` build's Viper, rewritten by `tools/kw.py` and `kw2.py` exactly as §2 says,
pinned Silicon, `--exhaleMode=2`; `internal/pending/s14/planning/spikes.md`):
- **13 programs verify** in 3 to 16 s: the pin's program with an `ensures`, a holder (`s->head`), a tree descent, searches
  with `break` and `return`, a write into each node and into the last one after the walk, a read of the head and a dispose
  after it, two walks in a row, a walk inside a loop that holds the list, and both loops of `push_all.c` over `nodes(n)`
  with the count on the wand (`stack_get_count` 3.6 s, `stack_push_all` 4.7 s).
- **Each of the 30 must-fail variants fails at its own row**: no step at the back edge or before a `return`, a script
  without its fold, no give-back, a condition too weak (the script's `apply`), a wrong fact (the `package`), no condition
  (the script's `fold`), a wrong postcondition, a `requires` without the bound (the give-back's condition row); `assert
  false` fails at the back edge and at the end of each.
- **A forgotten `free`** (the pin as it stands) gives exactly one error, at the row placed at the loop (item 6): Silicon
  assumes a failed assertion, so the ordinary row after it does not report twice.
- A text search found three existing loops of K1's shape, all expecting one `leak`, which they keep: the pin,
  `own_list_loop_dispose_drop_node.c` and `pred_place_loop_owning_framed_leak.c` (the cold read's own scan agrees); four
  more over a user's predicate are untouched by 1408. Table T-K makes it exact from the VIR.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S14, session 1, from Step 0 (.claude/plans/s14-kept-walks.md)`.
- **Worktree** `.claude/worktrees/s14`, branch `s14` = `joined` (`ddb338ea`) + the planning's commits; no submodules and no
  build yet: `git -C <worktree> submodule update --init --reference` against the main checkout's modules, then
  `scripts/bootstrap.sh --build-only`. Session directory `S = build/s14/s<k>`; builds under `flock build/s14/build.lock`; kept
  reports in `internal/pending/s14/s<k>/`. **Never `cd` into a worktree**: `git -C`, absolute paths.
- **`main`:** `s14` holds `joined`'s close (merged at the planning, question 1414). If `main` has moved past it when a
  session starts or closes, merge `main` (never a rebase). Three documents conflict then: `internal/handoff.md` (take `main`'s
  text, put back S14's passages: §8), `internal/status.md` (keep every entry) and `plan.md` (the table: each side's own row).
  Nothing of `m4.7`, `s13`, `s17`, `joined` or their lanes is touched.
- **Tools:** edg-backend copies what is used from `internal/pending/s13/s1/tools/` and `internal/pending/m4.7/s6/tools/`
  (`baseline.sh`, `sidecut.sh`, `land.sh`, `prove.sh`, `rejtexts.py`, `static-stages.sh`, `lintf.sh`, `memrun`, the watchdog) to
  `S/tools/` with this worktree's paths and the slice `cerastes-s14.slice`, before anything runs.
- **Machines** (the handoff's §4 binds). This workstation: at most 8 verifier runs for this session while others are live,
  never more than 20 minus `pgrep -c java`, each through `memrun`. The old computer (`mborland@192.168.1.167`, lane
  `~/cerastes-lanes/s14`): the targeted runs of development, 10 at most, its load read first. clang4: the full check only.
- **Read at start:** this plan; `internal/handoff.md` (§4 binds); record 0071 items 5, 6, 8, 10 to 12; 0073 items 8 to 10, 12,
  17, 18; 0070 items 6, 10, 11; 0074 items 8, 9, 15; 0067 items 1, 3, 17. To the briefings only:
  `internal/pending/s14/planning/` (`spikes.md`, `programs/`, `vpr/`, `tools/`), `internal/encoding.md` "Lists owned through
  fields", `tests/README.md`, `internal/pending/m4.5f3/planning/ports.md` §1.3 and `frontends.md` §5.

## 1. Scope, with each form's consumer

| Part | Form | Consumer |
|---|---|---|
| K | a kept walk over a list or tree owned through members (item 1, K1): the wand, the step, the give-back, the rows; `break`, `continue`, `return`; a write into the nodes; a write into the last node after the walk | the row; the pin's positive twin; the pages' sentences that send users to recursion |
| N | such a walk inside other loops | the owner, 1405 |
| C | a dereference of the cursor in the condition or the `for` step of a K1 walk | the owner, 1404; the tutorial's append |
| F | a kept walk over a user's predicate with `CERASTES_KEEPS(when, then)` and `cerastes_whole` (K2) | `push_all.c` |
| P | `tests/memory/verifast/push_all.c` with its twins, `internal/differential.md`'s row | M4's owed ports (`m4.8-triage.md`, A1) |
| D | the pages, a tutorial section on lists ("A loop that keeps its list") and a paragraph on trees, record 0077 "As built", the row's close | invariant 8; record 0049 item 4 |

**Flips: none but Commit Q's two** (below). Any other `expect:` line or golden that would change is a stop for the owner. The pin
`tests/memory/negative/own_list_loop_walk_keeps.c` keeps its line and gets a new `// Pins:` comment (a walk whose list nobody
takes); its positive twin is new. A new test's own `expect:` line may be corrected after its first run (question 160).

**Commit Q: question 1208** (S13's; the owner's yes of 2026-12-24, question 1415), alone at the head of session 1, before
its baseline (about two hours, beside Commit R's writing). *il-analyst-L:* record 0073 item 17's (C2, payloads) row also at
depth 1 (`lower.cpp`, `h.depth > 1`), the self-test case `s13f_root_payload_site_one_level_has_no_row` turned.
*test-mutator:* the pin `own_deep_limit_root_payload_site.c` from `lifetime` to `permission` (the yes is the word for these
two; any other changed `expect:` line is a stop), a new test of the `return` form. *lint-owner:* the row at depth 1. *The
orchestrator:* the record's sentence, `m8.md`. Proof: the regeneration changes the eight tests and four self-test cases
of `m8.md`'s entry only. One Opus audit (Q, 30 min).

**Existing programs whose Viper changes, by rule** (any other is a stop): exactly the programs with a K1 loop (table T-K), by
the lines §2 inserts; `S/tools/unwand.py` removes them and must give the base text byte for byte. No program over a user's
predicate changes. No refusal's text changes but the one item 10 lifts, and no existing test has a loop that it lifts.

**Not built** (each keeps today's outcome, pinned where no pin exists; home M8 unless said):
- a walk whose body calls `free`, hands over or relinks a node (a filter), assigns the cursor in another way (by a
  conditional expression, `t = c ? t->left : t->right`: write `if` and `else`; in its condition; in a loop inside it), keeps
  a second pointer into the structure in a variable of the function (`found = p; break;`, a trailing `prev`: today's
  refusal), holds a second instance in its invariant (a copy loop), passes two nodes in one iteration (`leak`), or walks
  nodes of a mutual cycle; a function with a `goto`;
- a length for a list owned through members (an unguarded `k++` in a walk is `overflow`: `if (k < INT_MAX) k++;`, or a
  predicate with its count); what the function knew of the nodes' values before a walk is not known after it;
- `do ... while`; the dereference in a condition or step of a loop that is no kept walk, or of a K2 walk;
- a walk inside a walk of the same structure (1410); a walk inside a loop that reads `s->head` itself (today's refusal);
- any use of the list between the walk and its give-back place (item 8); a second walk that starts from the first one's
  cursor through another variable;
- `CERASTES_KEEPS` on a K1 walk or on a loop that is no kept walk; a clause over anything but getters of the walked predicate;
  user predicates beyond record 0070's shape; the three termination limits of question 574.

## 2. Rule text: record 0077 "Walks that keep their structure" (filed as Commit R, before code)

**1. A kept walk** (`vir::kept_walk`, one definition, positive identification). A `while` or `for` loop whose invariants hold
exactly one instance `I(v)` over a pointer variable `v` (the **cursor**; unmarked, its address not taken), where
- **K1:** `I` is a node predicate (0071, 0073) and the loop has no `CERASTES_KEEPS`; or **K2:** `I` is a user's nullable
  predicate that nests itself over one link (0070) and the loop has the clause;
- every assignment to `v` in the loop (its `for` step included) is `v = v->m`, `m` a link whose pointee predicate is `I`'s, or
  `v = x`, `x` a local of the body whose only definition is its initializer `v->m`; there is at least one, **(C)** none in
  the loop's condition and none in a loop inside it;
- the loop holds no call of `free`, no call whose contract holds an instance or a block site that covers a node, no store
  into a link, no written `fold` or `unfold` (**(C)** K2: but `CERASTES_UNFOLD` of `I` over the cursor or over a local of the
  body, and `CERASTES_FOLD(I(v))` over the cursor), no `goto` or label; a loop inside it is an ordinary loop or a kept walk;
  the function has no `goto`.
Any other loop is lowered as today, byte for byte. The clause on a loop that is no K2 walk: `unsupported_annotation` (M8).

**2. The wrapper and the wand.** Per walked predicate `P`: `predicate PW_<P>(x: Ref) { acc(P(x), write) && ((x != null) ==>
acc(lvloc(block_of(x)).lv, write)) }` (the unit; never a measure, never in a contract). The wand of loop `L`:
`W(a, b, g) = (acc(PW(a), write) [&& WHEN]) --* (acc(PW(b), write) [&& THEN])`. Ghost locals per loop, set to `null` or zero
at the function's start and **(C)** at the top of the body of each loop that encloses `L`: `w_h` (the cursor when the loop began), `w_p` (at the top of the iteration), `w_c` (when the loop
was left); K2: `w_g<k>` and `w_n<k>` per ghost of item 11.

**3. Entry and invariant.** After today's entry rows: `w_h := v`, the ghosts, `package W(v, w_h, g)` (no script). The loop
gains, as its last invariants before the measure, `invariant W(v, w_h, g)` and K2 `invariant w_g<k> == <expression k>`. The
measure is unchanged.

**4. The body** begins with `w_p := v`. Item 10's `unfold`s stand after it, before the test.

**5. The step** stands at the back edge, after today's fold on demand over `v` and its rows and before the leak rows, and
before every jump that leaves the loop other than its own test (`break`, `return`; at a jump, K1's fold on demand over `v`
stands first, and `w_c := v` last). **(C)** A `return` that also leaves a loop inside `L` has `L`'s fold on demand, step and
`w_c := v` in its landing (0038 item 7a), after the give-backs of the walks inside `L` and before `L`'s own (table T-J).
- **(C)** K1, before the step, under `v != w_p`: 0073 item 17's nested blocks over the links of `w_p` (a node below the
  passed one that the body opened is closed); then the rows of a fold of `P(w_p)` (0073 item 8) as assertions, each `leak` at
  the body's closing brace (today's text and ": the node this iteration passed cannot be closed: <the row's own text>"). So
  the script's `fold` cannot fail on a wrong program, and a walk that passes two nodes fails the held row (table T-P).
- K1: `if (v != w_p) { package W(v, w_h) { unfold acc(PW(v), write); fold acc(P(w_p), write); fold acc(PW(w_p), write); apply
  W(w_p, w_h) } }`.
- K2: `w_n := <expressions>`; the same `if` over `W(v, w_h, w_n)` with `apply W(w_p, w_h, w_g)`; `else { package W(v, w_h,
  w_n) { apply W(v, w_h, w_g) } }`; `w_g := w_n`.
No `assert` stands in a script; its lines carry map rows by Silicon's own error (table below). After the loop: `w_c := v`.

**6. Leak rows** (default deny: every wand shape has its row wherever today's leak rows stand).
- At `L`'s back edge: `assert forperm a: Ref, b: Ref[, e<k>: T] [W(a, b, e)] :: (a == v) && (b == w_h)[ && (e<k> == w_g<k>)]`.
- **K1's row**, before the ordinary rows of `P`: `assert ((w_h != null) && !(<the ordinary row's exemption, w_h for x>)) ==>
  (perm(P(w_h)) < write)`: `leak` at `L`'s closing brace ("an iteration of this loop may end while it still owns an allocation
  that the loop does not carry to the next iteration, and `f` does not hand the list on afterwards"). **(C)** It stands at
  the function's ends for a walk in no loop, and at the back edge of the innermost enclosing loop for one inside a loop
  (beyond that loop `w_h` is unknown, and the ordinary row reports).
- **K2's row**, after the ordinary rows of `P`, at every function end and enclosing back edge: `assert perm(W(w_c, w_h,
  w_g)) == none`: `leak` at `L`'s closing brace.
- **The backstops**, at every function end and at the back edge of every loop that encloses `L`: per wand shape `assert
  forperm ... [W(a, b, e)] :: false` and per wrapper `assert forperm x: Ref [PW(x)] :: false` (`leak`; never the only
  report). **(C)** At the back edge of a loop that is itself a kept walk, the first bullet's row stands in place of `::
  false` for that loop's own shape.

**7. Giving the list back** (`G`), at fixed places, each a VIR statement that `vir::place_give_backs` inserts:
- **The place of `L`.** Let `B` be the body of the innermost loop that encloses `L`, else the function's body. Among the
  blocks from the one that holds `L` out to `B`, take the outermost that has, after the statement holding `L`, a statement
  that mentions the cursor (ghost statements and checks count); `G` stands right after the last such statement of that block.
  If there is none, right after `L`. **(C)** The search stops before the first statement of a block (a `for` initialization
  too) that assigns the cursor without reading it: `G` stands before that statement, so `p = h;` may begin a second walk.
  Two give-backs at one place: the later walk's first.
- **Before a jump that passes the place:** between the value and the rows of every `return` that stands **(C)** between
  where `L` begins and its place; before a `break` or `continue` of an enclosing loop, `switch` or `do ... while (0)` that
  stands between `L` and its place.
- **`G`:** `if (perm(W(w_c, w_h, w_g)) > none[ K2: && perm(P(w_c)) >= write]) { [K1: the fold on demand over w_c (0073 item 17)
  with its rows, then the held and liveness rows] [K2: the liveness row; assert WHEN over w_c and w_g] fold acc(PW(w_c),
  write); apply W(w_c, w_h, w_g); unfold acc(PW(w_h), write) }`.
- K1's rows read "cannot put the list back together after the loop at line N: <the row's own text>" (`permission`). K2's
  WHEN row: `fold`, "the list this loop keeps (line N) cannot be given back here: `<when>` may not hold". Where a K2 cursor's
  instance is not held at the place, nothing is given back and item 6's row reports it at the loop.

**8. After the give-back** the function holds `I(w_h)`, K2 with THEN's fact. Between `L` and its place the structure is lent:
handing it over, reading through its head, or copying a pointer to a passed node there is `permission` or `lifetime` (a listed
limit; the page says: use the walking pointer first). A later use of the cursor's node beyond `B` is `permission`.

**9. Nested** (1405). A kept walk may stand wherever today's rules allow a loop that holds an instance inside the loops
around it; item 7 keeps `G` inside `B`; item 6's rows stand at each enclosing back edge. 1410's form is pinned.

**10. The cursor in a condition or a `for` step** (K1; lifts 0071 item 6's refusal for kept walks only). The inserted
`unfold`s of the condition (0071 item 6, 0073 item 18) stand at the top of each iteration, before the test; those of the step
before the step. Leaving by the test needs no step (`v == w_p`); the node may be open, and `G`'s fold on demand closes it.

**11. `CERASTES_KEEPS(when, then)`** (K2; `[[cerastes::keeps(...)]]`, a statement annotation like `invariant`, at most one a
loop; `()` is `(true, true)`). Both are conditions over applications `g(v)` of getters whose `requires` is exactly `I`, and
over getter-free expressions of integer, `bool` or sequence type that read no memory; `then` may also apply
`cerastes_whole(g(v))`.
- **Ghosts:** each maximal getter-free subexpression that is no literal is lowered as an ordinary expression, with its own
  rows, where a wand is packaged, into `w_g<k>` (entry) or `w_n<k>` (step).
- **In the wand:** `g(v)` in `when` is `pgw_<g>(a)`; in `then` it is `old[lhs](pgw_<g>(a))` and `cerastes_whole(g(v))` is
  `pgw_<g>(b)`; `function pgw_<g>(x: Ref): T requires acc(PW(x), wildcard) { unfolding acc(PW(x), wildcard) in pg_<g>(x) }`.
  An arithmetic obligation of the clause that involves a getter's value is a conjunct of the side it stands on (table T-O).
- `then` must hold where the loop begins, when the whole is the part the loop holds.

**12. Rows by Silicon's error** (no new category):

| Line | Error | Category, place, text |
|---|---|---|
| entry `package` | `package.failed`, assertion | `invariant-entry` at the clause: "the fact of this loop's `CERASTES_KEEPS` may not hold when the loop begins" |
| step `package` | `package.failed`, assertion | `invariant-preserved` at the clause: "... may not hold when an iteration ends" |
| script `apply` | `apply.failed`, assertion | `invariant-preserved` at the clause: "the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back" |
| K2's script `fold acc(P(w_p))` | `fold.failed`, assertion | `fold` at the clause: "an iteration may leave a node behind for which `<value clause>` may not hold: the condition of `CERASTES_KEEPS` must imply it" |
| the same | `fold.failed`, permission | `leak` at the closing brace, today's text and "(a kept walk passes one node an iteration)" |
| K1's script `fold`, any other script line, `wand.not.found`, `G`'s `fold`, `apply`, `unfold` | | `internal` (a row stands before each: item 5's for K1's `fold`) |

**13. The lint** (record 0067; default deny). Tokens `package`, `apply`, `--*` and the label `lhs`; the bracket gate admits a
`forperm` over a wand in exactly item 6's rows; the `PW_` declaration and the `pgw_` functions by their exact bodies; each
of items 3 to 7 as a shape in its place, read from the loop's own unit and cursor; every `package`, `apply` and `--*` outside
those shapes is refused; item 6's rows are present at every back edge and end of a method that holds a wand; `KIND_IDS` for
the lines of item 12. Where a give-back stands is not derivable from the text: an admission in `internal/notes/s9.md`, with
`viper_mutate.py` on the twins as its check.

**14. Why it is sound.** cerastes writes no `inhale`: a `package` is proved by Silicon from the state it takes away, an `apply`
exchanges, and the rows are assertions. **(C)** The termination plugin adds its own `inhale` of a nested-instance fact at
every `unfold`, those of the scripts and of the give-back too, as under every instance measure today: Audit K is given it
by name (an outer loop that never advances around a walk must stay `termination`: run, `r1_spin.c`). A passed node cannot be read, written or freed while a wand holds it. Every wand
shape has a leak row at every end and back edge, so no allocation hides in a wand. The measure is the one the loop had. The
trusted base grows by Silicon's wands (`package`, `apply`, `old[lhs]`, wand chunks under `forperm` and `perm`) at the pin:
Audit K checks the pin against the wand fixes in Silver's release notes (Silicon 757, 836, 985).

| Table | Question | Expected; else |
|---|---|---|
| T-K (il-analyst-V, with `kept_walk`'s first version, before the lowering lands; 45 min) | which loops of the tests, examples, long tier and self-test cases `kept_walk` names, from the frozen base's VIR | K1: the three files of the Context and loops that expect no `leak` because another error comes first; K2: none; a positive among them, or a changed `expect:` multiset: stop |
| T-J (il-analyst-L, before Commit 1's code; 30 min) | where `break`, `continue`, `return` and S12's landings leave a loop in the lowering, and where a `return` from a loop inside `L` has `L`'s state again | `goto l_brk`, the back edge, `goto l_ret` with its landing; if no such place exists, item 1 excludes a walk whose inner loop holds a `return` (lowered as today, pinned); else counsel |
| T-P (il-analyst-L with the test-mutator, before Commit 1's audit; 45 min) | item 5's blocks and rows before the step: `a1_last`, `a3_tree`, a walk that reads `t->left->value` and goes right, two nodes in one iteration | the first three verify, the fourth is `leak` at the held row; else the blocks go, the second form is pinned (`leak`, M8) and counsel is told |
| T-O (il-analyst-L, before Commit 3's code; 30 min) | `stack_get_count` and `stack_push_all` with item 11's range conjuncts (spiked without them) | verify under 15 s; else counsel, with the measured form |

## 3. The sessions

The planning's `vpr/` holds the target Viper of 13 programs: the lowering is compared against it (`S/tools/cmpspike.py`:
names apart, and but for the differences that `spikes.md` lists) and the lint is developed against it from the first minute.

**Session 1: Commit Q, Commit R, Parts K, N and C, and the reader's half of F.**
- **Step 0** (edg-backend): build, `S/tools/`, a regeneration for Commit Q's proof, Commit Q (§1), then the frozen base (README last), the baseline (`regen_vpr.py`, the self-test's
  files, `rejections.py` with raw texts), the watchdog; then, within two hours, `S/tools/unwand.py` (after S13's `unnest.py`)
  and `cmpspike.py`. Meanwhile the orchestrator writes record 0077 from §2 and gets the
  **Fable advisor's read** of it (the one advisor call of the row; a change of rule text after it goes back once, as a message
  to the same instance); il-analyst-V writes `S/interface-notes.md` within 45 minutes (`vir::KeptWalk`, the VIR statements for
  the step and the give-back, the `low::` kinds for `package`, `apply`, the wand, its `forperm` and `perm`); the others start
  from the record's draft and the spikes.
- **Part K with N (Commit 1).**
  - *il-analyst-V:* `kept_walk`, `place_give_backs`, the loop's new data (`src/vir/vir.h`, `vir.cpp`); `check.cpp`'s rules
    (a step or give-back only where `kept_walk` holds; `predicate_loop_rules` beside them); `src/vir/lowered.h` and
    `src/viper/emit.cpp` (the new kinds; `emit.cpp` hard-codes `forperm x: Ref` today); T-K.
  - *il-analyst-L:* `src/vir/lower.cpp` only: `predicate_decl` (the wrapper), `loop()` (items 3 to 6; the back edge near
    `loop_unit_rows` and `predicate_leak_rows`), the jumps (T-J), `leak_row` and `predicate_leak_rows` (item 6), the give-back
    with `fold_node` and `instance_rows`; `src/viper/selftest_cases101.inc`; `check.sh`'s two case floors.
  - *edg-backend:* `src/driver/report.cpp` and `silicon_output.cpp` (item 12: the ids are known, the rows are not; the
    test-mutator keeps `scripts/run_tests.py`'s tables in step); `internal/encoding.md` with each commit, from the
    il-analysts' text; then Part C; then F's reader.
  - *lint-owner:* item 13 for K1; `scripts/viper_tokens/allowed.txt` with `token_check.py`; `lint_mutate.py` classes: the
    step's guard dropped, the script without its `fold` or `apply`, the sides swapped, a wand row dropped or weakened, a
    give-back without its fold on demand, a `package` outside a shape.
  - *test-mutator:* positives `own_walk_*` from the planning's `programs/` (last, count through a holder, tree search with
    `return`, `break`, `return`, write each, append with `for (;;)`, read the head after, dispose after, two walks, nested in
    a loop that holds the list) and, from the cold read, two walks with one cursor variable, a `return` in an ordinary loop
    inside a walk, a walk that reads `t->left->value` and goes right, a walk inside a walk over the other subtree; each in
    both modes; twins, one per row: the list dropped after the walk (the pin), the cursor's node freed before the give-back,
    the head read while lent (`lifetime`), the list handed over while lent, two nodes in one iteration, a walk that does not
    advance (`termination`), a wrong `ensures`, the tree's other subtree lost, an outer loop that never advances around a
    walk (`r1_spin.c`), the append that can lose its tail (`r4_append_early.c`), a nested walk without its `ensures` (one
    error), a nested walk whose list the enclosing loop does not carry (its back edge's rows), a block without a value
    stored into a passed node's payload;
    pins for each "Not built" form without one (run as soon as there is a build); the tree descent to `tests/long/` if over 120 s.
  - *Proofs:* `unwand.py` exact over the regeneration; the changed programs are T-K's; the rejection corpus identical in tag,
    line and text; each changed program and each new test at its `expect:` line in both modes; the lint over the final cut's
    regeneration, the self-test's files named one by one (`lintf.sh`).
  - **Audit K (Fable, `xhigh`, 120 min; the session's one Fable audit):** a wrong program that verifies through a wand (a node
    freed, written or handed over while lent; a wand applied twice or never; a step skipped on a path; the entry wand over a
    cursor that is not the head; aliases of the cursor; a `return` or `break` on a path the step misses; a nested walk whose
    list the outer loop loses); a leak that a wand hides at any end or back edge; the measure and the plugin's `inhale`
    (item 14); item 14's pin check; the K1 row at the loop against a list that is leaked by another path. **Audit KL (Opus, 45 min):** the lint admits nothing the
    encoder does not write.
- **Part C (Commit 2).** *edg-backend:* `loop_dereferences_list_node` and `list_derefs` admit the cursor in the condition and
  step of a loop that `kept_walk` names (`src/backend/encode.cpp`); the `unfold`s reach the VIR as the loop's own. *il-analyst-L:*
  their place (item 10). *lint-owner:* the `unfold` before a test. *test-mutator:* `while (n->next != NULL)`, `while (n != NULL
  && n->value != key)`, `for (p = h; p != NULL; p = p->next)`, the append; twins: the condition on a null cursor
  (`null-dereference`), the three reject pins unchanged. **Audit C (Opus, 45 min)** with N's placements.
- **F's reader (Commit 2b, behind a refusal that names Part F).** *edg-backend:* `register_attributes.cpp` (one row),
  `annotation_il.h`, `include/cerastes.h` and `include/cerastes_run.h` (`CERASTES_KEEPS`, `cerastes_whole`: in the second the
  clause expands to nothing and `cerastes_whole` stands as `cerastes_old_value` does; `scripts/test_run_contracts.py` fails
  when the two headers differ in a name), the reader of the clause with item 11's ghosts as VIR; *il-analyst-V:* its `check.cpp` backstops.

**Session 2: Parts F, P and D, the close.**
- **Part F (Commit 3).** *il-analyst-L:* K2 in items 3 to 7, the `pgw_` functions, T-O. *lint-owner:* K2's shapes, the wand
  with conjuncts, the rows with ghosts. *test-mutator:* positives `pred_walk_*` (count, sum over a sequence getter, a walk
  with `CERASTES_KEEPS()` over a predicate without a value clause, `break`); twins, one per row of item 12 and the give-back's
  condition row, the clause on a loop that is no kept walk, a fact that fails at entry, a condition that can never hold
  (`nodes_count(n) < 0`: not verified). *Pages (the orchestrator):*
  `annotations.adoc` (the clause), `error-messages.adoc`. **Audit F (Fable, `xhigh`, 90 min; session 2's one):** a fact proved
  from a state the wand does not hold; `old[lhs]` and the ghosts' values at the give-back; the clause's reader (what may
  stand in it); a condition that is never checked; session 1's fixes of Audit K's findings. **Audit FL (Opus, 45 min).**
- **Part P with D (Commit 4).** *test-mutator:* `tests/memory/verifast/push_all.c` from the two spiked functions and
  `verifast/stack.c`'s predicates, with header, adaptation list and line map as its siblings have; twins; VeriFast run on
  the original before its outcome is written. *The orchestrator:* `memory.adoc` (the limit's bullet becomes the feature, with
  item 8's limit), `tutorial/lists.adoc` and `trees.adoc`, `tutorial/sequences.adoc`'s last sentence, `internal/differential.md`,
  record 0077 "As built", `internal/notes/m8.md` (in: "Not built"; out: the lines this row lifts), the row's close.
  **Audit P (Opus, 30 min):** the port against the original.
- **The full check** once, after the last code change: by the owner's rule of 2026-12-24, propose one joint check with any
  session that ends the same day before starting an own run; else on clang4 (the handoff's §4 recipe, a lane of our own).

**Split points:** after each commit. If the 10-hour point or a compaction comes before Commit 2b, it moves to session 2; if
session 2 does not reach Commit 4, session 3 takes it. Sessions used against planned go into each status entry.

## 4. The time rule

A new test over 120 s alone is made smaller or goes to `tests/long/`. No existing positive's Viper changes (T-K: one that
would is a stop).

## 5. Ensemble (the owner, 1401: Fable twice a session at most)

- **The orchestrator** (Opus, `xhigh`): the record, the pages, every briefing at spawn, every commit, `S/orchestrator-state.md`.
- **`advisor`** (Fable): **one call in the row**, the read of record 0077 before Commit R (one follow-up message to the same
  instance, on a change of the rule text, is part of that call). Nothing else goes to it. **If Fable
  refuses a call for its limit** (it resets on 2026-12-28, 03:00 New York), Opus takes that call and the same read by Fable
  is owed: by this row's next session if there is one, else before M4.8 beside S13's; the handoff names it with its commits.
- **`counsel`** (Opus, `high`; new, §8): the orchestrator's checkpoints (before each commit, a split point, the close) and its
  batches of questions; and **the Sonnet agents' own advisor**, called by them directly, at most three calls an agent a part,
  each with a brief of paths. It advises on how to build what the record says. A change of rule text, of scope, of an
  `expect:` line, or anything whose first line reads "unsound" it sends to the orchestrator; an unsound question goes to the
  owner at once (the handoff's §4), never to a model's ruling.
- **`soundness-auditor`**, a fresh instance per round: **Fable** for Audit K and Audit F only (no `model` on the Agent call);
  `model: opus` on the call for Q, KL, C, FL, P and every re-read of a fix (30 min, scoped to the fix's diff). A fix of a finding
  that Audit K called unsound is also in Audit F's brief; one of Audit F's gets one scoped Fable re-read (30 min), session 2's second
  and last Fable call.
- **Sonnet agents, one owner per file:** edg-backend (build, tools, lanes, `src/backend`, `src/driver`, `include/cerastes.h`,
  `internal/encoding.md`, the full check); il-analyst-V (`src/vir/vir.*`, `check.cpp`, `lowered.h`, `src/viper/emit.cpp`);
  il-analyst-L (`src/vir/lower.cpp`, the new `.inc`, `check.sh`'s two case floors); test-mutator (`tests/`, doc examples, `scripts/run_tests.py` and its
  counts, `viper_mutate.py`, the mutation lane with its own `--vpr-dir`); lint-owner, a test-mutator instance
  (`scripts/lint_viper.py`, `lint_mutate.py`, `scripts/viper_tokens/`, their tests).
- Agents write each report to `S/<role>-report-<k>.md` too, hand back at most 40 lines, list their counsel calls, keep a
  state file, are replaced at about 350k tokens, stop every process they start, and name what a reader or a lint rule
  accepts (positive identification). Shares of the local runs: test-mutator 4, an auditor 1, the others 3 between them; of
  the old computer's 10: test-mutator 8, il-analyst-L 2. One `run_tests.py` runner per machine.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline | Step 0; after a merge of `main` | recorded |
| T-K, T-J, T-O | §2 | their tables |
| `cmpspike.py` against the planning's `vpr/` | while Parts K and F are written | equal, names and `spikes.md`'s listed differences apart |
| the proofs (`unwand.py`, rejection texts, self-test cases, the lint over the final cut) | before Commits 1, 2 and 3 | as written |
| new and changed tests through `run_tests.py`, once each, timed | with their part, on a build no queued fix replaces | as written |
| `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` through `run_selftests.py` | before Commits 1, 2 and 3 | pass |
| an auditor's probes | its time box and share | reported |
| `viper_mutate.py` on the new must-fail tests | after Commits 1 and 3, background lane | each row of items 5 to 7 killed by a named test, or listed with its reason |
| VeriFast on `push_all.c` | Part P | recorded in the port's header |
| `scripts/run_contracts.py` at levels 1 and 2 over the new verified programs that have a `main` (no Silicon) | Commits 1, 3 and 4 | none stops: one that does is a mistake of the header or a wrong verification, and a stop |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`; `static-stages.sh` | each commit with a page; before the box | clean |
| `CERASTES_LONG=1 scripts/check.sh` (§3) | once, after the last code change | green |

No other run. A test lost to the 300 s limit in the full check is run alone before anything is concluded.

## 7. Questions, stop rules, acceptance, verification

Question numbers 1416 to 1449. A question goes to counsel first; one that blocks a commit or a part goes to the owner at
once by the handoff's §4 (push, the question in text, the 15-minute timer; never the question dialog). **Stop and ask:** an
`expect:` line or a golden that would change; a change `unwand.py` does not prove; a wrong program that verifies and has no
fix inside its part; an existing program newly refused; an `inhale`, an axiom or a trusted row; a wand, `package` or `apply`
outside §2's shapes; an EDG change; a Silicon option; anything of another session's. A finding that fails closed and is
still open after three rounds is pinned with a home and committed. A form the work turns up that is not in §1 is pinned at
once (M8) and listed as a deviation.

**Acceptance.** Commit Q as §1 says, before the baseline. Commit R with the advisor's read before code. **Commit 1:** the planning's K and N programs verify in both
modes; every row of items 5 to 7 has a must-fail twin or a listed reason; `unwand.py` exact; no `expect:` line changed;
Audits K and KL passed. **Commit 2:** the same for item 10, Audit C passed. **Commit 3:** the same for item 11, Audits F and
FL passed. **Commit 4:** `push_all.c` whole, both modes, `native-ok`; the pages and the tutorial say what is built and what
item 8 limits. The full check green (or the joint one recorded as owed). The row closed in `plan.md` and
`internal/notes/done.md`; the Fable calls made, by name, in each status entry; the cleanup per machine.

**End to end:** `build/cerastes verify` says `verified` on `tests/memory/own_walk_last.c`, `own_walk_append.c` and
`tests/memory/verifast/push_all.c`; `--keep-vpr` shows the wand in the invariant and one give-back; the pin still reports
one `leak` at its line; `tests/memory/own_list_loop_dispose.c`'s Viper is the base's byte for byte; `python3
scripts/run_tests.py tests/memory` over `own_walk_*` and `pred_walk_*` passes.

## 8. What the planning session left (on `s14`, documents only; nothing pushed)

- This file; `internal/pending/s14/planning/` (`spikes.md`, `cold-read.md`, `programs/`, `base/`, `vpr/` with `results.txt`,
  `tools/` with `make.sh`, which rebuilds and runs every form); `internal/questions.md`, "The planning of S14".
- **The agents (1401):** new `.claude/agents/counsel.md`; `advisor.md`, `orchestrator.md`, `edg-backend.md`, `il-analyst.md`,
  `test-mutator.md` (its `tools:` gains `Agent`) and `soundness-auditor.md` follow §5; so do `plan.md`'s "Session protocol"
  and the handoff's §4.
- **S14's passages in `internal/handoff.md`** (to put back after a conflict with `main`): "Start S14" in §2 step 3; in §3
  "S14 Walks that keep their structure" and `counsel` in "Fable, from now on"; `counsel` in §4's two bullets.
- `internal/notes/s14.md` points here; `plan.md`'s row 7 says "planned"; the status entry names the start-up reading
  (about 110 KB).
