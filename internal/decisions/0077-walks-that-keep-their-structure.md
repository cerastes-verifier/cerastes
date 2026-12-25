# 0077 — Walks that keep their structure (S14)

- **Status:** **filed** (2026-12-25, S14 session 1, before code: invariant 6), written from the plan's §2 (`.claude/plans/s14-kept-walks.md`, approved by the owner on 2026-12-24; the sentences his approval did not see are question 1413's, from a cold read) and read by the advisor (Fable) before it was filed (`internal/pending/s14/s1/advisor-report-1.md` and `-2.md`): his read found one unsound place in the approved text, repaired here before any code (question 1416: the link row of item 5, the call and store clauses of item 1, item 14; run in Silicon both ways, `internal/pending/s14/s1/cut/`). To be revised only by the tables T-K, T-J, T-P and T-O below and by the
  audits (K, KL, C; F, FL, P). Revised before Commit 1 by Audits K and KL: items 2, 3, 6, 7 and 9 (the ghost `w_r`), 8 (limits as run), 13 (the leak rows are the last of their block). From its filing on, this record wins over the plan. Measured before it was written: `internal/pending/s14/planning/spikes.md` (13 programs verify, each of 30 must-fail variants fails at its own row); the rule differs from the spiked Viper in the ten points listed there, none of which was run before Part K, and in two more: the link row (run) and the test before K2's `else` package (item 5; run in session 2: four tests reach it). Revised in session 2, before Commit 3 (Part F), by table T-O, Audits F and FL, the re-read RF and counsel: items 3 (a ghost's own obligations), 7 (the text of the first condition's row), 9 (question 1423), 11 (what a clause may hold; question 1424), 12 and "Not built".
  The owner's decisions (`internal/questions.md`, "The planning of S14"): **1402** both halves, structures owned through `owning` members (**K1**) and a user's predicate (**K2**); **1403** the loop clause `CERASTES_KEEPS(when, then)` with `cerastes_whole(g(n))`; **1404** a dereference of the walking pointer in the condition of a kept walk; **1405** a kept walk inside another loop; **1406** a list that is walked and then dropped stays `leak` at the loop.
  Settled by the planner for his review: **1407** (fixed give-back places), **1408** (K2 only with the clause), **1409** (ghosts for the clause's parts that apply no getter), **1410** (a walk inside a walk of the same list), **1411** (no new category), **1413**.
- **Parts:** items 1 to 9, 12 to 14 for K1: Part K with N (Commit 1 `b608b658b5`). Item 10: Part C (Commit 2 `ed40c07466`). Item 11's reader: Commit 2b `7a1e99c092`; K2 in the lowering: Part F (Commit 3 `11ad2d1c84`, session 2). Beside it question 1421 (Commit E `0094e2f709`; record 0071 item 6). The record is **accepted** (2026-12-25): every item is built; its full check is the joint one with S15.
- **Amends** 0038 items 7a and 9a (a landing holds the step and the give-back); 0071 items 6 (the refusal of a dereference in a loop's condition or step), 10 and 12; 0073 item 12 and item 18's "Not built" (a chain in a loop's condition or step, for a kept walk's cursor); 0070 items 7 and 11 (the leak rows at a back edge and at a function's end); 0067 (item 13). No new category, no new tag, no `inhale`, no axiom, no change to the condition of a row that exists today.

## Context

A loop that walks a list or tree and leaves the nodes in place is `leak` at its back edge under records 0070, 0071 and 0073: the node the loop opened and moved past is covered by no instance of the invariant. This record lets such a loop keep the structure. At each iteration's end the node just passed is put, with the promise "give me the rest of the list and I give you the whole", into a Viper magic wand
`A --* B` (a resource that, given `A`, can be exchanged for `B`), written by an encoder rule: `package` makes a wand and Silicon proves it, `apply` uses it up. Right after the walk (at fixed places, item 7) the wand is applied and the function owns the whole structure again. For a structure owned through `owning` members the user writes nothing new; a walk over a predicate of his own says with one clause what the kept
part carries.

Words used below: the **cursor** is the walking pointer; a structure is **lent** between the end of its walk and its **give-back**; `P` is the walked predicate, `PL_<node>` for K1 and `P_<name>` for K2, and `pg_<g>` a getter's Viper function.

## Decision

**1. A kept walk** (`vir::kept_walk`, one definition, positive identification). A `while` or `for` loop whose invariants hold
exactly one instance `I(v)` over a pointer variable `v` (the **cursor**; unmarked, its address not taken), where
- **K1:** `I` is a node predicate (0071, 0073) whose structure lies on no cycle of the owning graph with another structure, and the loop has no `CERASTES_KEEPS`; or **K2:** `I` is a user's nullable
  predicate that nests itself over one link (0070) and the loop has the clause;
- every assignment to `v` in the loop (its `for` step included) is `v = v->m`, `m` a link whose pointee predicate is `I`'s, or
  `v = x`, `x` a local of the body whose only definition is its initializer `v->m`; there is at least one, none in
  the loop's condition and none in a loop inside it;
- the loop holds no call of `free`; no call whose contract holds an instance, a block site that covers a node, or a permission atom or
  range whose pointee is, or holds, a pointer to a node; no store of a value that is, or holds, a pointer to a node, through a member, an
  alias or a whole structure (K2: a node is `I`'s structure); no written `fold` or `unfold` (K2: but `CERASTES_UNFOLD` of `I` over the cursor or over a local of the
  body, and `CERASTES_FOLD(I(v))` over the cursor), no `goto` or label; a loop inside it is an ordinary loop or a kept walk;
  the function has no `goto`.
Any other loop is lowered as today, byte for byte. (Soundness does not rest on these refusals: items 5 and 14.) The clause on a loop that is no K2 walk: `unsupported_annotation` (M8).

**2. The wrapper and the wand.** Per walked predicate `P`: `predicate PW_<P>(x: Ref) { acc(P(x), write) && ((x != null) ==>
acc(lvloc(block_of(x)).lv, write)) }` (the unit; never a measure, never in a method's contract or a predicate's body; of functions, only in item 11's `pgw_`). The wand of loop `L`:
`W(a, b, g) = (acc(PW(a), write) [&& WHEN]) --* (acc(PW(b), write) [&& THEN])`. Ghost locals per loop, set to `null` or zero
at the function's start and at the top of the body of each loop that encloses `L`: `w_h` (the cursor when the loop began), `w_p` (at the top of the iteration), `w_c` (when the loop
was left), and `w_r`, a `Bool`, `false` at those places (whether `L` has begun since: question 1417); K2: `w_g<k>` and `w_n<k>` per ghost of item 11.

**3. Entry and invariant.** After today's entry rows: `w_h := v`, `w_r := true`, the ghosts, `package W(v, w_h, g)` (no script). The loop
gains, as its last invariants before the measure (a written measure's own obligations count to it), `invariant W(v, w_h, g)` and K2 `invariant w_g<k> == <expression k>`, behind the expression's own obligations (a divisor that is not zero, a range), each an invariant line with its own row as in an invariant the user writes. The
measure is unchanged.

**4. The body** begins with `w_p := v`. Item 10's `unfold`s stand after it, before the test.

**5. The step** stands at the back edge, after today's fold on demand over `v` and its rows and before the leak rows, and
before every jump that leaves the loop other than its own test (`break`, `return`; at a jump, K1's fold on demand over `v`
stands first, and `w_c := v` last). A `return` that also leaves a loop inside `L` has `L`'s fold on demand, step and
`w_c := v` in its landing (0038 item 7a), after the give-backs of the walks inside `L` and before `L`'s own (table T-J); so has a `return` directly in `L`
that stands between a walk inside `L` and that walk's place: the inner give-back comes first, so all of them stand in the landing.
- K1, before the step, under `v != w_p`; every row among them is reported as `leak` at the body's closing brace:
  1. the block's rows of a fold of `P(w_p)` (0073 item 8; today's text and ": the node this iteration passed cannot be closed: <the row's own text>");
  2. **the link row** `assert (w_p != null) && ((v == <w_p.m1>) || ...)` over the links `m` that the loop's assignments pass (the `m` of `v = v->m` and of the initializer of `x`; today's text and ": a
     kept walk passes one node an iteration, and that node must still point to the next"). It is what makes the wand sound (item 14);
  3. 0073 item 17's nested blocks over the links of `w_p` (a node below the passed one that the body opened is closed);
  4. the links', siblings' and payloads' rows of that fold (0073 item 8) and `(w_p != null) ==> (perm(<the liveness of w_p's block>) == write)`; item 8's fold of an
     empty instance does not stand here (the `unfold` that opened `w_p` left the empty instances of its links).
  So the script's `fold`s cannot fail on a wrong program, and a walk that passes two nodes, or whose passed node no longer points to the cursor, fails the link row
  (table T-P).
- K1: `if (v != w_p) { package W(v, w_h) { unfold acc(PW(v), write); fold acc(P(w_p), write); fold acc(PW(w_p), write); apply
  W(w_p, w_h) } }`.
- K2: `w_n := <expressions>`; the same `if` over `W(v, w_h, w_n)` with `apply W(w_p, w_h, w_g)`; `else { if (<some w_n<k> != w_g<k>>) { package W(v, w_h,
  w_n) { apply W(v, w_h, w_g) } } }` (where no ghost changed, the wand of the invariant is the one wanted; a clause without ghosts has no `else`; the spiked form had no such test); `w_g := w_n`. Before the `package` of the `if` stands the same link row, `assert (w_p != null) && ((perm(<w_p's link cell>) > none) ==> (v == <w_p's link>))`.
- The rows of a step or a give-back that stands at a jump (`break`, `return`, a landing's included) are reported at the jump, not at the
  loop's closing brace (0038 item 9a: the rows of a landing have one position in the source).
No `assert` stands in a script; its lines carry map rows by Silicon's own error (table below). After the loop: `w_c := v`.

**6. Leak rows** (default deny: every wand shape has its row at every function end and at the back edge of `L` and of every loop around it, whether or not
today's token row stands there).
- At `L`'s back edge: `assert forperm a: Ref, b: Ref[, e<k>: T] [W(a, b, e)] :: (a == v) && (b == w_h)[ && (e<k> == w_g<k>)]`.
- **K1's row**, before the ordinary rows of `P`: `assert ((w_h != null) && !(<the ordinary row's exemption, w_h for x>)) ==>
  (perm(P(w_h)) < write)`: `leak` at `L`'s closing brace ("`f` may return while it still owns the list `n` that this loop walks, which its `ensures` does not hand
  back"; inside a loop: "an iteration of the loop around this one may end while it still owns the list `n` that this loop walks, which that loop does not carry to the next iteration"; the noun as 0073 item 2 has it). It stands at
  the function's ends for a walk in no loop, and at the back edge of the innermost enclosing loop for one inside a loop
  (beyond that loop `w_h` is unknown, and the ordinary row reports).
- **K2's row**, after the ordinary rows of `P`, at every function end and enclosing back edge: `assert w_r ==> (perm(W(w_c, w_h,
  w_g)) == none)`: `leak` at `L`'s closing brace.
- **The backstops**, at every function end and at the back edge of every loop that encloses `L`: per wand shape `assert
  forperm ... [W(a, b, e)] :: false`, and per wrapper, at `L`'s own back edge too, `assert forperm x: Ref [PW(x)] :: false` (`leak`; never the only
  report). At the back edge of a loop that is itself a kept walk, the first bullet's row stands in place of `::
  false` for that loop's own shape.

**7. Giving the list back** (`G`), at fixed places, each a VIR statement that `vir::place_give_backs` inserts:
- **The place of `L`.** Let `B` be the body of the innermost loop that encloses `L`, else the function's body. Among the
  blocks from the one that holds `L` out to `B`, take the outermost that has, after the statement holding `L`, a statement
  that mentions the cursor (ghost statements and checks count); `G` stands right after the last such statement of that block.
  If there is none, right after `L`. The search stops before the first statement of a block (a `for` initialization
  too) that assigns the cursor without reading it: `G` stands before that statement, so `p = h;` may begin a second walk.
  Two give-backs at one place: the later walk's first.
- **Before a jump that passes the place:** between the value and the rows of every `return` that stands between
  where `L` begins and its place (it stands with the `return`'s rows: in its landing where the `return` stands in a loop); before a `break` or `continue` of an enclosing loop, `switch` or `do ... while (0)` that
  stands between `L` and its place and whose target construct holds that place (a jump that stays in front of the place passes nothing).
- **`G`:** `if (w_r && perm(W(w_c, w_h, w_g)) > none[ K2: && perm(P(w_c)) >= write]) { [K1: the fold on demand over w_c (0073 item 17)
  with its rows, then the held and liveness rows] [K2: the liveness row; assert WHEN over w_c and w_g] fold acc(PW(w_c),
  write); apply W(w_c, w_h, w_g); unfold acc(PW(w_h), write) }`.
- The rows of `G` are reported at the statement it stands right behind (a loop: its closing brace), at a jump at the jump.
- K1's rows read "cannot put the list back together after the loop at line N: <the row's own text>" (`permission`). K2's
  WHEN row: `fold`, "the list this loop keeps (line N) cannot be given back here: the first condition of its `CERASTES_KEEPS` may not hold", with a note at the clause. Where a K2 cursor's
  instance is not held at the place, nothing is given back: the hand-over that misses the list reports it (`permission` at a `return` whose `ensures` promises it), else item 6's row at the loop.

**8. After the give-back** the function holds `I(w_h)`, K2 with THEN's fact. Between `L` and its place the structure is lent:
handing it over, reading through its head, or copying a pointer to a passed node there is `permission` or `lifetime` (a listed
limit; the page says: use the walking pointer first). An ordinary form meets it: `if (p == NULL) insert(s, k);` after a search (the `if` mentions the
cursor, so the list is lent through its body: write `bool found = p != NULL;` first). `return h;` inside the walk is no such use: a loop that names a second pointer into the structure is refused at the loop
(0070 item 11, as today): leave by `break` and return after the loop. Both are pinned beside their mended forms. The cursor of a walk inside a loop is declared inside that loop, or that loop's
own invariant holds it (0070 item 11 refuses it at that loop otherwise); in the second form that loop's back edge asks for it. A second walk with the same cursor under an `if` starts while the list is lent (`p = h` there is
`lifetime`): give it a cursor of its own. A walk that writes the node it has just moved to (`p = p->next; if (p != NULL) { p->value = 1; }`) is
`termination`, 0071's older limit of a write into a node that is folded back in a loop: write the node before moving on. A function whose contract hands the head over by its block site (`h != NULL && cerastes_owns_block(h)`) gets the folded list back; the node is opened again before the rows of its `return` (record 0071 item 6, last bullet: question 1421, the owner's (b); until S14 session 2 it was `permission` there).

**9. Nested** (1405). A kept walk may stand wherever today's rules allow a loop that holds an instance inside the loops
around it; item 7 keeps `G` inside `B`; item 6's rows stand at each enclosing back edge. 1410's form is pinned: a walk inside a walk of the same structure is `termination` for K1, whose measure is the instance; for K2 it verifies where the inner clause carries the getter that the outer loop's measure uses. **Listed limit** (question 1423; fails closed; pinned; M8): two such K2 walks whose clauses have one shape are a false `leak` at the outer loop's back edge, since the inner walk's row there can meet the outer walk's own wand (one node left, equal ghosts). An inner walk that did not run on a path has `w_r == false`, so its give-back does nothing there: without that ghost it took
the outer walk's `W(null, null)` in an iteration with a null cursor, and a correct program ended in exit 3 (question 1417, Audit K). Where `w_r` is false the walk has made no wand since the last reset, so skipping its give-back loses
nothing; a wand held all the same meets item 6's rows.

**10. The cursor in a condition or a `for` step** (K1; lifts 0071 item 6's refusal for kept walks only). The inserted
`unfold`s of the condition (0071 item 6, 0073 item 18) stand at the top of each iteration, before the test, for the cursor and for a chain that starts at it (`n->next->value`); those of the step
before the step. Leaving by the test needs no step (`v == w_p`); the node may be open, and `G`'s fold on demand closes it. The refusal of every other loop keeps its text; a kept walk whose condition or step
also dereferences another node pointer is refused with that pointer's name. **Listed limit** (fails closed; pinned; M8): a step that reads the cursor after it moved it (`c = c->next, s = c != NULL ? c->value : 0`) is `permission`: the step's `unfold`s stand before the whole step.

**11. `CERASTES_KEEPS(when, then)`** (K2; `[[cerastes::keeps(...)]]`, a statement annotation like `invariant`, at most one a
loop; `()` is `(true, true)`). Both are conditions over applications `g(v)` of getters whose `requires` is exactly `I`, and
over getter-free expressions of integer, `bool` or sequence type that read no memory (a comparison of a pointer's or a callback's own value, `n != NULL`, is one of type `bool`); `then` may also apply
`cerastes_whole(g(v))`.
- **Ghosts:** each maximal getter-free subexpression that is no literal is lowered as an ordinary expression, with its own
  rows, where a wand is packaged, into `w_g<k>` (entry) or `w_n<k>` (step). A ghost stands outside the `&&`, `||` or `?:` around it, so `x != 0 && 100 / x > g(v)` is a false alarm (fails closed; a listed limit).
- **In the wand:** `g(v)` in `when` is `pgw_<g>(a)`; in `then` it is `old[lhs](pgw_<g>(a))` and `cerastes_whole(g(v))` is
  `pgw_<g>(b)`; `function pgw_<g>(x: Ref): T requires acc(PW(x), wildcard) decreases { unfolding acc(PW(x), wildcard) in pg_<g>(x) }`, `T` the type of `pg_<g>` (a `bool` or a callback, 0076 item 24, included).
  An arithmetic obligation of the clause that involves a getter's value is a conjunct of the side it stands on, under what stands left of it in `&&`, `||` and `?:` (table T-O); one that holds a permission term is an internal error (a condition is assumed inside a `package` and proved later, in another state).
- `then` must hold where the loop begins, when the whole is the part the loop holds.
- Refused at the clause (`unsupported_annotation`, M8): `cerastes_whole` in `when` or over anything but `g(v)`; a getter over anything but the cursor or with more arguments;
  `cerastes_old_value` (state such a fact in the invariant; `cerastes_old` has the tags it has in an invariant, `unsupported_expression` and `unsupported_type`); a part without a getter that is of pointer or callback type; a `/`, `%`, `<<`, `>>`, or an index into, a `take` or a `drop` of a sequence, between a getter's value and a part without a getter that is no constant (a constant is a literal, or conversions, unary `+` and `-`, `+`, `-`, `*` over constants whose value fits its type: it is folded before the ghosts are listed, so it is no ghost; `1 << 4` and `4 / 2` are none) (question 1424: its obligation, such as `m != 0`, would stand in the wand over a ghost alone, and Silicon takes a bound variable of item 6's `forperm` only as a whole argument); a constant zero divisor, a constant shift amount outside the type's width, a negative constant that is shifted left or used as an index; a side effect (tag `annotation_side_effect`); a memory read, an address-taken local's included; `cerastes_strlen` (0075 item 4 does not list this clause).

**12. Rows by Silicon's error** (no new category; a line of a step or give-back at a jump is reported at the jump, with the clause in the note):

| Line | Error | Category, place, text |
|---|---|---|
| entry `package` | `package.failed`, assertion | `invariant-entry` at the clause: "the fact of this loop's `CERASTES_KEEPS` may not hold when the loop begins" |
| step `package` | `package.failed`, assertion | `invariant-preserved` at the clause: "... may not hold when an iteration ends" |
| script `apply` | `apply.failed`, assertion | `invariant-preserved` at the clause: "the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back" |
| K2's script `fold acc(P(w_p))` | `fold.failed`, assertion | `fold` at the clause: "an iteration may leave a node behind for which `<value clause>` may not hold: the condition of `CERASTES_KEEPS` must imply it" |
| the same | `fold.failed`, permission | `leak` at the closing brace, today's text and ": the node this iteration passed cannot be closed" |
| K1's script `fold`, any other script line, `wand.not.found`, `G`'s `fold`, `apply`, `unfold` | | `internal` (a row stands before each: item 5's for K1's `fold`; K2's script `fold acc(PW(w_p))` has none, since the liveness cell of the passed node, which it takes beside `P(w_p)`, leaves the function only by a `free` or a call that takes the node, and item 1 refuses both in the loop: Audit F reached it with no program) |

**13. The lint** (record 0067; default deny). Tokens `package`, `apply`, `--*` and the label `lhs`; the bracket gate admits a
`forperm` over a wand in exactly item 6's rows; the `PW_` declaration and the `pgw_` functions by their exact bodies; each
of items 3 to 7 as a shape in its place, read from the loop's own unit and cursor; every `package`, `apply` and `--*` outside
those shapes is refused; item 6's rows are present at every back edge and end that item 6 names, and from a block's first leak row to its closing brace stand only leak rows (a give-back between or behind them would hide a list from
the row before it: Audit KL); the link row stands before every `package` whose script holds a `fold`; no `PW_` in a `decreases`, a
method's contract or a predicate's body, and of functions only in item 11's `pgw_`; every `acc` of a wand or a script is `write`; the landings of 0038 item 9a(4) admit the step and the give-back of the method's own walks; `KIND_IDS` for
the lines of item 12. Where a give-back stands is not derivable from the text: an admission in `internal/notes/s9.md`, with
the must-verify walk tests, item 6's rows and `viper_mutate.py`'s walk classes (a give-back dropped or moved, a step or the link row dropped) as its check.

**14. Why it is sound.** cerastes writes no `inhale`: a `package` is proved by Silicon from the state it takes away, an `apply`
exchanges, and the rows are assertions. **But an `apply` returns its right side whatever its left side held, and no leak row looks inside a wand,** so a wand must be proved *from* its left
side, or the cursor's list is dropped unseen at the give-back. The entry wand is (no script: its right side can come from nowhere else). A step's is: the link row makes the cursor a link of the passed node, so the script's `fold` of
`P(w_p)` consumes the cursor's unit; a non-null node's unit exists once, and it must be held outside the wand afterwards (at the back edge by the invariant, at a jump by the give-back, whose `fold` of `PW(w_c)`
needs it), so the unit the script consumed was the left side's; a null cursor's left side holds nothing. K2's `else` wand is for the same reason: its script's `apply` consumes `PW(v)`, which holds the cursor's
liveness. A `package` whose left side cannot hold where it stands consumes nothing; the old wand then keeps other arguments (another cursor, or a ghost that changed: the `else` stands only where one did) and item
6's row reports it. So two wands of one shape with equal arguments both hold nothing (each would hold the token of `b`'s block): an `apply` cannot take a wrong one, and the row of a walk's own shape at its back
edge hides none. (Without the row, a
walk that clears `n->next` through its address and goes on along a saved pointer verified where an instance of the empty list is held besides, and leaked every node but the first: `internal/pending/s14/s1/cut/`.) Soundness does not rest on item 1's
refusals. Every permission in a wand or a script is `write`: Silicon equates the snapshots of a resource that it takes from two heaps. The termination plugin adds its own `inhale` of a nested-instance fact at
every `unfold`, those of the scripts and of the give-back too, as under every instance measure today: Audit K is given it
by name (an outer loop that never advances around a walk must stay `termination`: run, `r1_spin.c`). A passed node cannot be read, written or freed while a wand holds it. Every wand
shape has a leak row at every end and back edge, so no allocation hides in a wand. The measure is the one the loop had. The
trusted base grows by Silicon's wands (`package`, `apply`, `old[lhs]`, wand chunks under `forperm` and `perm`) at the pin:
Audit K checks the pin against the wand fixes in Silver's release notes (Silicon 757, 836, 985).

| Table | Question | Expected; else |
|---|---|---|
| T-K (il-analyst-V, with `kept_walk`'s first version, before the lowering lands; 45 min) | which loops of the tests, examples, long tier and self-test cases `kept_walk` names, from the frozen base's VIR | K1: `own_list_loop_walk_keeps.c`, `own_list_loop_dispose_drop_node.c`, `pred_place_loop_owning_framed_leak.c` (under `tests/memory/negative/`) and loops that expect no `leak` because another error comes first (as measured: these three and the self-test cases `listpc_walk_keeps_the_list` and `listpc_walk_with_two_nodes_open`, each expecting one `leak`); K2: none; a positive among them, or a changed `expect:` multiset: stop |
| T-J (il-analyst-L, before Commit 1's code; 30 min) | where `break`, `continue`, `return` and S12's landings leave a loop in the lowering, and where a `return` from a loop inside `L` has `L`'s state again | `goto l_brk`, the back edge, `goto l_ret` with its landing; if no such place exists, item 1 excludes a walk whose inner loop holds a `return` (lowered as today, pinned); else counsel |
| T-P (il-analyst-L with the test-mutator, before Commit 1's audit; 45 min) | item 5's blocks and rows before the step: `a1_last`, `a3_tree`, a walk that reads `t->left->value` and goes right, two nodes in one iteration | the first three verify, the fourth is `leak` at the link row; else the blocks go, the second form is pinned (`leak`, M8) and counsel is told |
| T-O (il-analyst-L, before Commit 3's code; 30 min) | `stack_get_count` and `stack_push_all` with item 11's range conjuncts (spiked without them) | verify under 15 s; else counsel, with the measured form |

## Not built (each keeps today's outcome, pinned where no pin exists; home M8 unless said)

- a walk whose body calls `free`, hands over or relinks a node (a filter), assigns the cursor in another way (by a
  conditional expression, `t = c ? t->left : t->right`: write `if` and `else`; in its condition; in a loop inside it), keeps
  a second pointer into the structure in a variable of the function (`found = p; break;`, a trailing `prev`: today's
  refusal), holds a second instance in its invariant (a copy loop), passes two nodes in one iteration (`leak`), or walks
  nodes of a mutual cycle; a function with a `goto`;
- a length for a list owned through members (an unguarded `k++` in a walk is `overflow`: `if (k < INT_MAX) k++;`, or a
  predicate with its count); what the function knew of the nodes' values before a walk is not known after it;
- a walk through a pointer to the link (`pp = &(*pp)->next`);
- `do ... while`; the dereference in a condition or step of a loop that is no kept walk; for a K2 walk nothing is inserted there, so `while (n->next != NULL)` is `permission` (the node is folded where the test reads it), and a step `n = n->next` verifies where the body has unfolded the node;
- a `fold` of an inner walk's cursor, or an `unfold` over a pointer that is neither the outer cursor nor a local of the body, inside an outer K2 walk (refused at the outer clause);
- a walk inside a walk of the same structure for K1 (1410), and for K2 where both clauses have one shape (1423); a walk inside a loop that reads `s->head` itself (today's refusal);
- any use of the list between the walk and its give-back place (item 8); a second walk that starts from the first one's
  cursor through another variable;
- `CERASTES_KEEPS` on a K1 walk or on a loop that is no kept walk; a clause over anything but getters of the walked predicate;
  user predicates beyond record 0070's shape; the three termination limits of question 574.

## Consequences

- The trusted base grows by Silicon's magic wands at the pinned version (item 14).
- Record 0067's token list gains `package`, `apply`, `--*` and `lhs`.
- The pages that send a user to recursion for a walk that keeps its list are rewritten in the session that closes the row (Part D).

## As built (session 1: Parts K, N and C, and the clause's reader)

- **Status line.** Items 1 to 10, 12 to 14 are built for K1 as stated above; item 11 is read and checked behind a refusal ("not built yet", Part F). No wrong program that verifies is known after Audit K (Fable; about 80 programs of its own), KL, C and CB and the re-reads R1, R2 and R3 (Opus). Reports: `internal/pending/s14/s1/`.
- **Commits** (branch `s14`): R `a2c9915b5e`, 1 `b608b658b5` (Parts K and N), 2 `ed40c07466` (Part C), 2b `7a1e99c092` (the reader). Before them Q `a0e7180aa0` (0073 item 17).
- **What the readings changed before a commit.** The link row (item 5) and with it item 14's argument: the approved text had an unsound place (the advisor; question 1416). The ghost `w_r` (Audit K: a correct program ended in exit 3; question 1417). The lint's rule that only leak rows stand behind a block's first leak row (Audit KL: a displaced give-back hid a leak, run in Silicon). Three forms that the lint refused though the encoder writes them for correct programs (a `return` behind an inner walk, a loop's test over a temporary, `while (c->flag)`), and an older gap of the lint: a loop that had lost its test (record 0067 item 19).
- **Where it is.** `vir::kept_walk`, `kept_walks`, `place_give_backs` (`src/vir/vir.cpp`), `check_program`'s recompute (`check.cpp`), the `low::` kinds (`lowered.h`), the block "kept walks (record 0077)" of `lower.cpp`, `settle_kept_loops` (`src/backend/encode.cpp`); `internal/encoding.md`, "Walks that keep their structure".
- **Tables.** T-K: three tests and two self-test cases hold a K1 loop, all expect one `leak`, and all keep category and line; no K2 loop. T-J: a `return`'s landing outside the loops has the outer walk's state, so no walk is excluded for an inner `return`. T-P: as expected, the fourth program at the link row.
- **Proofs.** An inverse transform (`internal/pending/s14/s1/tools/unwand.py`) takes the inserted lines out of the changed files and gives the base's text back byte for byte, maps too, over 16,086 files; the 6,088 rejection outputs are identical; Commits 2 and 2b change no Viper that existed.
- **Rows and their tests.** Every row of items 5 to 7 that a C program can reach has a must-fail test. The rows that none reaches (the link row's soundness case, the wand and wrapper rows, the step's liveness row, the give-back's held and liveness rows) are pinned by hand-altered Viper (`tests/viper-smoke/memory/s14_*.vpr`). The nested-block row (item 5, 3) over a node's own two links is tested in the long tier only. The mutation lane: 441 mutants over 100 test runs, 324 killed, every survivor explained; no must-verify test survives a dropped give-back (61 of 61) or a dropped back-edge step (47 of 47), and each of the nine link-row tests needs its row. The block rows of the step's fold (item 5, 1) have no test: no walk program can free or move the passed node; and item 7's row that the node's block is not freed decides the message only (the next row fails with it, same category and line).
- **Time.** A list walk 4 to 9 s, a tree search 14 s, a walk that also reads one link further down a tree 50 to 200 s, its must-fail twins up to 560 s (question 1420).

## As built (session 2, Part F: a walk over a user's predicate)

- **Status line.** Items 1 to 9, 11 and 12 are built for K2 as stated above, and the refusal "not built yet" is gone. No wrong program that verifies is known after Audit F (Fable; 78 programs, 62 probes of the reader and 69 altered Viper files of its own), Audit FL (Opus, the lint) and the re-read RF (Opus, the fixes). Reports: `internal/pending/s14/s2/`.
- **Where it is.** `vir::is_walkable_user_predicate` (the one test of the predicate, for the reader and `kept_walk`), `keeps_clause` in `check.cpp` (item 11 once more, on the VIR), `keeps_side`, `keeps_step` and `keeps_give_back` in `lower.cpp`, `read_keeps`, `keeps_split` and `settle_keeps_loops` in `encode.cpp`; two marked map rows on the line of the script's `fold`, told apart by Silicon's reason (`fold.failed[assertion.false]`, `fold.failed[insufficient.permission]`), in the driver, the lint and `viper_mutate.py`.
- **A conjunct under a guard** has every ghost of the guard by itself (`g ==> ..` or `g || ..`), since Silicon takes a bound variable of a `forperm` over a wand only as a whole argument; an obligation without a variable that is true is left out; a term made of ghosts and literals that is not one ghost is an internal error before Silicon sees it (`buries_ghost`). Before this, correct clauses ended in exit 3 (Audit F, RF).
- **Table T-O:** `stack_get_count` 4.4 s, `stack_push_all` 5.8 s with the range conjuncts; each must-fail variant of the planning at its own row.
- **Proofs.** The Viper, maps, self-test files and refusal outputs of everything that existed are the base's byte for byte.
- **Rows and their tests.** The rows that no C program reaches with a K2 shape stand in `tests/viper-smoke/memory/s14f_*.vpr`.
