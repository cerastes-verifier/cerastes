# lint-owner, phase 1: the lint's rules for Parts F1b and A2

Written before `S/BASE-READY`, on 4bec32d516's text, by reading and from probes (`S/lint-owner/probe/`: today's loops, `check`s and `old`, emitted with the `silicon_timeout` hook).
No prover run. "Changes Silicon" below is by reasoning; phase 2 checks it on T-S's fixtures.

## 0. What the lint does with such text today
- `_leaf_verdicts` refuses every leaf trigger term on an `invariant` line, and on an `assert` that is no call row and no restated `ensures`.
- `root_struct_type` types a root only from the head witness (formals) or a callee's (call actuals). Loop and `check` rows speak of `v_p__2`, `v_a__0`, `ga_gp__1`: the leaf-table rule would refuse all of them.
- A loop's framing `assert`, bound line, flag line and a `check`'s rows are judged only for their quantifier shape (`contract_line_verdict`). No consequent of a loop row is judged today, scalar rows included. Scalar rules stay as they are (no existing text changes its verdict).

## 1. Common to (a) to (d): the type of a root that is a body local (new, needed first)
Admitted, each by one positive line of the same method: `v_x__N` of a formal `p_x__N` with a witness entry and the line `v_x__N := p_x__N` (the formal's type); `v_a__N := alloc_arr_<T>(..)` (T);
`ga_g__M := loc(GB_g__K(), 0)` (`witness_global_types`). Any other root (a pointer local `q = p`, `a + 1`): no type, so a leaf read through it is refused. Item 1 names a parameter's range, a local array and a global array; if the tool accepts a pointer local and a test writes one, it is added by name then.
The leaf table rules (path listed, field = table's) apply to these roots unchanged.

## (a) a loop's rows over a leaf class
A loop row is a row of a `while` of the method: `invariant` lines of that loop, and the `assert`s of its entry run and of the run that ends its body (`loop_framing_runs`).
A **place** of a loop is one of its own `invariant` permission rows over a leaf: a quantified `[G ==>] forall k :: {R} LO <= k && k < HI ==> acc(R.v_T[, amt])` (`parse_leaf_row`), or one cell `[G ==>] acc(C.v_T[, amt])`, C a member chain over X or `loc(block_of(X), offset_of(X))`. A `wildcard` amount is no place until a fixture shows the lowering framing by one.
- **A1 framing row**: an `assert` with a leaf trigger whose consequent names the element slot `loc(block_of(X), q)`. It stands in an entry run or an end run. Its consequent is an `||` whose disjuncts are each exactly
  `((block_of(S) == block_of(B)) && (LO[k:=] <= offset_of(S))) && (offset_of(S) < HI)` for a quantified place (B, LO, HI **as that row writes them**), or the block-and-offset test for a cell place, under the place's guard G;
  the place holds the framed leaf at the table's field and its root has the read's structure type. The framed leaf is session 2's: the first set's; where exactly one trigger leaf is not read by the antecedent, that one.
  A conclusion that names no slot is `false` or a binder-free read's place tests (session 2's rule).
- **A2 bound line** (a root that is a named array): a consequent of a leaf line that names `len(block_of(` is exactly `!((q < 0) || (len(block_of(X)) <= q))`, X the root of the line's trigger term.
- **A3 flag line**: a consequent `R.d_T`, or `TEST ? R.d_T : false` (a pointer's range, a local array), TEST the line's own framing disjunction (A1's text) or bound test (A2's) as its antecedent holds it; or under `old`, (d). R a trigger term of the line, T the table's. Every conjunct of its antecedent that names `block_of(S)` is the disjunction of a framing row of R's leaf in this loop (the same text).
- **A4 the clause and the other lines**: as today (`contract_line_verdict`, loop prior), plus the table; and a binder-free leaf receiver (`p->m`, `p[r].m`) is admitted on an `invariant` line at a typed root (today `address_term_problem` admits it in `requires`/`ensures` only, and item 1 accepts it in a loop).
- **A5 presence** (new: the net asks that a row is there). For each term R whose **value** (`R.v_T`) an invariant line of the loop reads under a binder outside `old`: (i) the entry run and the end run each hold a framing row whose own leaf is R's (its first set is R) and whose disjuncts are places (or `false`); (ii) the loop holds a flag line `R.d_T`; (iii) for a named array, a bound line whose first set is R. Only for leaf terms: no scalar verdict moves. A dummied (unframed) read writes no `R.v_T`, so nothing is asked of it.

## (b) a `check`'s rows over a leaf class
Admitted: an `assert` with a leaf trigger that belongs to a **check group**: the contiguous run of `assert`s and `t := perm(lvloc(block_of(X)).lv)` lines that ends at a row whose map entry is `check` (passed in as `permission_lines` is).
No row of the group names `block_of(<slot>)` in its consequent. By shape, as probed: null `X != null`; liveness `t__N > none`; bound `!((q < 0) || (len(block_of(X)) <= q))`; `acc(R.v_T, wildcard)` and `acc(R.d_T, wildcard)` (`wildcard` in an `assert` alone); flag `R.d_T`; then obligations and the fact, pure.
- The antecedent of the null, liveness, bound, wildcard and flag rows reads no heap (the lowering drops heap-reading conjuncts from their reach: a guard does not narrow them, item 1).
- **B-presence**: for each term R whose value a row of the group reads under a binder, an earlier row of the group is the flag row `R.d_T`.
- A group over a formal root passes today as a "restated `ensures`" (`_leaf_row_is_call_or_return`): the group rules run first, on the `check` tag, so it gets no exemption.

## (c) the literal `false` of an unheld `bool` leaf (rule (5) stays as it is; one more way to be covered, leaf and framing text alone)
A **cover** is a framing row `[P ==>] forall .. D' ==> false` with the line's prior P, binders, the same trigger sets (compared as a set: leaf rows order them differently) and D' a subset of the line's conjuncts without the `false`.
(A failing `D' ==> false` covers every `D ==> C` with D ⊇ D'; the line says nothing only where the cover reports it.)
- an `invariant` line with `false` in its antecedent, as consequent, or as a `?:` condition (`p[k] ? x : y`, the F3 form): admitted when **both** runs hold a cover (entry: `direct`, as today);
- a framing `assert` of a loop with `false` in its antecedent (the second read of `p[i].used && p[i].v >= 0`): admitted when an **earlier row of the same run** is a cover.
Nowhere else: a `check` has no dummy; `requires`, `ensures` and `__wf` are unchanged.
This is also today's unframed `bool` element on a loop line: the consequent case already passes; the `?:` and antecedent cases are admitted by the cover, the same way. In a contract's `__wf` or clause it stays refused (F3 there is not this session's).

## (d) A2's `old(…)` of a leaf in a loop invariant
In a leaf quantifier on an `invariant` line or a loop's row, every `old(` is exactly `old(T ? R.v_T : 0|false|null)` or `old(T ? R.d_T : false)`: R a trigger term, T an `||` of the printed tests of the slot against **`requires`** sites of R's leaf and structure type (`method_leaf_sites`, `_site_frames` over the formal `p_x`), under the atom's guard. A `null` dummy (a pointer leaf) under `old` is refused.
- Its framing `assert` (both runs): all disjuncts such `requires` sites, admitted only in a loop whose invariant lines hold an `old` value read of that leaf and root. A row mixes no kinds.
- Presence: per `old` value term, the framing row in both runs and the flag line `old(T ? R.d_T : false)`; a current flag line does not serve an `old` read, nor the reverse.
- For a range over a parameter the current row and the entry row are the same text: one serves both, and dropping its duplicate changes nothing.

## (e) Mutants (battery and `fq-*` classes) and what would lint clean
Every rule is run over rows of **two leaves, in both set orders** (and two leaves of one Viper type, `x`/`y`, so a swap is not caught by the field alone).

| Mutant | Rule that refuses it | Changes what Silicon proves |
|---|---|---|
| a leaf, root, slot or field swapped in a read | address rule, leaf table, A5 | yes |
| a trigger term or set dropped, merged, crossed | product rule (exists) | no / yes (kept as is) |
| own leaf not first in a framing row | unread-leaf rule, A5 | no by itself; it hides a second fault |
| framing row against the sibling leaf's, another loop's or another type's place; an end of the interval or the offset changed | A1 | yes: the `permission` error is lost, the clause speaks of the dummy |
| framing row dropped at entry, or at the end alone | A5 (i) | yes (the end-row gap session 1 reported) |
| flag line or row dropped, or at the sibling leaf | A5 (ii), B-presence | yes: an uninitialized read passes where the fact holds for any value |
| flag line guarded by a narrower framing test | A3 | yes |
| bound line dropped or widened | A2, A5 (iii) | loop: yes (dummied read, no report); `check`: category only |
| `check`: wildcard row dropped or at the sibling | table only (field) | no: Silicon asks permission at the fact's own read; category only. Not required by presence |
| `old` flag or framing replaced by the current one | (d) presence | yes where the tests or flags differ |
| `false` dummy without its cover, cover with another D, prior or run | (c) | yes |
| sets dropped on a flag or framing `assert` only | product rule | no |

**Lints clean after these rules (item 11's list; each needs a carrier, test-mutator's):**
1. In a loop and a `check`, trigger and value read at the same wrong sibling leaf, flag and framing rows moved with it: the existing wording "the right leaf" extended to these lines. Carrier: a must-fail loop and `check` whose claim is true of `y` and false of `x`.
2. A further conjunct narrowing a flag, bound or framing row's antecedent (listed already, "no further conjunct narrows"). Changes Silicon. Carrier: a leaf twin per row kind, `uninitialized` at one element only.
3. A value read's `old(…)` dropped or added (listed already). Carrier for a leaf: a `forall_struct_old_loop_*` must-fail that verifies without the `old`.
4. A binder-free `p->m` framing row against the sibling leaf's cell place (place tests only, as `__wf`). Changes Silicon. Carrier: `p->y` held, `p->x` read in a loop invariant: `permission`.
5. A `check` group in another state than its site's, and a whole group dropped (listed: "a row that is there at all"; `assert-dropped` in `viper_mutate.py`).
6. A flag or framing row the clause does not need because the read is wrongly dummied (the membership test in the clause narrower than the row): listed, "a read stands behind its own membership".

## Open, decided in phase 2 on T-S's or il-analyst-L's text
The printed test of a local array place (`0 <= offset_of(S)` or `offset_of(v_a) + 0`), of a guarded place, of a guarded atom inside `old`; whether a heap-block or `wildcard` place frames; whether other older rules (`lint_witness_needs`, the `forall k` group rules) refuse a loop's leaf rows. A shape that differs from the above is added as printed, never by a looser match.

## Added at hand-back: what T-S's fixtures show (`S/mutator-ts/fx/`, run by mutator-ts, read by me)
- Verify, so changes Silicon: `c_flag_dropped`, `c_flag_sibling` (a `check`'s flag row dropped or at the sibling leaf: B-presence is needed), `c_guard_narrowed` (a row narrowed by a heap guard; its program also holds with the lowering's row: the heap-free antecedent rule of (b)).
- `c_past_nobound` still fails (category only), as (e) says.
- The printed local array place is `(0 <= k) && (k < 3)`, its framing test `((block_of(S) == block_of(v_v)) && (0 <= offset_of(S))) && (offset_of(S) < 3)`: A1's rule reads it. The entry chain is `old(T ? R.v_T : 0)` and `old(T ? R.d_T : false)`: (d)'s shape.
- Today's lint on `l_fill`, `c_local`, `gl_fill`, `r1_fill`, `o_keep`, `s_sorted`: beside the fixtures' own gaps (no map, no `program_start`, no witness on the head), only the three expected refusals (a `check`/framing `assert`, a loop's `invariant`, an untyped local root) and `wildcard` as their consequence. No older rule of another kind fired; the map-dependent ones did not run.

## As built (phase 2): where the text differs from the rules above
- A1 cell places: the test is `(block && offset) && (kv_.. > none)` where the loop holds the cell under an amount; the row's own guard is an exclusion that the test does not repeat (a guard in the test is admitted only if the row has every conjunct of it). Without an amount the row's guard stays in the test.
- A2 bound line: no refusal of a "wrong" bound row by itself (a clause names `len(block_of(..))` inside its value reads); the bound line is identified by its exact consequent and asked for by presence (named array: some bound line of the loop has the term among its sets).
- (b): a `check` group is known by the map's message `this `check` may not hold`, not the tag alone. No bound presence in a `check` (category only).
- (c): the cover is `[P ==>] forall .. D' ==> false`, same binders, D' within the line's conjuncts without `false`, P within the line's prior and the loop's `invariant` lines; trigger sets are not compared (a row has the sets of the leaves it reads). For a `?:` condition (the line's read is under the program's guards) D' holds the line's conjuncts and the path besides; a prior quantifier is judged alone.
- Rules read the row's own quantifier (the conclusion), never a prior's.
- Head words `v_q__3:<type>` for roots the lint cannot read, as written under ROOT TYPES; il-analyst-l prints them.
