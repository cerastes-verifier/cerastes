# 0081 — The least share over a range, and order D (M4.5e1f)

- **Status:** **filed** (2026-12-26, M4.5e1f session 1, before any code: invariant 6), written from §3 of the plan `.claude/plans/m4-5e1f-range-call-rows.md`, approved by the owner on 2026-12-26, and read by the advisor (Fable) before it was filed (its report: "file with these changes", all taken; no change of a rule's meaning: the grounds of item 1's proof, the printer's two refusals, the kept tests, the element atom's array leaf, which text prints under order D). From its filing on, this record wins over the plan. Item 6 is session 2's and is revised by that session's table T-P before its code.
  Measured before it was written: `internal/pending/m4.5e1f/planning/spikes.md`. The owner's decisions (`internal/questions.md`, "The planning of M4.5e1f"): **1900** the least share reaches calls, structure copies and loops; **1901** order D is built; **1902** question 394 is pinned, its fix is M8's; **1904** the `expect:` changes F1 to F7 and ten self-test flips. Amended with Commit 2: item 4 narrowed to structures, rows and matrices (question 1918); F7 does not flip. Amended with Commit 3: item 5's time rule (question 1919). Amended before session 2's code: item 6, revised by table T-P, with a time rule of its own (question 1923). Settled by the planner for his review: **1905** to **1915**.
- **Parts:** items 1 to 3 and 7 (1) to (3): Part A (Commit 1). Items 4 and 7 (4): Part D (Commit 2). Items 5 and 7 (5): Part C (Commit 3). Item 6: Part P (session 2, Commits 4 and 5); read-only blocks: Part Q, closed by its table T-Q, nothing built.
- **Amends** 0060 items 6 (the amount of a `reads_range` and its "Listed limit"), 8 (the order of an `owns_range`'s rows), 11 (loops, with item 6) and 16; 0061's rows on questions 238 and 242; 0063 items 8 and 13; 0064 item 7 "Amounts"; 0065 item 8; 0067 item 15's reading of invariant 4. No new category, no new message, no axiom, no predicate, no trusted row. **The encoder's first `inhale`** (invariant 4: tagged, and item 1's proof is its reason).

## Context

A read lend gives a callee a part of what the caller holds. The part is computed from a permission amount, and `perm` cannot stand under a quantifier in an `assert` or in an amount (Silicon; S24; in an `inhale` it can: 0061's row S45 (r), T-S), so for a range the amount was measured on the range's **first slot** (0060 item 6), and the marked rows then checked every slot at that amount. Where a callee had kept part of the share of **another** slot and given the liveness back (`requires reads(*x)`, `ensures live(x)`), a correct later use of the whole range was refused: question 238. The same stand-in is in the copy of a structure's array member (0063 item 13) and in a loop's read places (0060 item 11).

Question 242 is about order: a function that forwards more of an `owns_range` than it owns failed the shape row (the length of the block is unknown there) and then a marked row. Over scalars both carry one text and the driver prints one error; over structures and rows the texts differ, and one mistake was two `permission` errors.

Words used below: a **leaf** is one scalar path of a range's element type; a **marked row** is the per-leaf quantified `assert acc(…)` of a range over all its slots (0060 item 8); the **least** is the smallest permission a method holds over the slots of a range, for one leaf and one field.

## Decision

**1. The least statement.** For the slots `[lo, lo + C)` of a block term `B` (the base bound to a local, the count a local or a positive
literal, as 0060 item 8), one leaf receiver `R(k[, j[, l]])` of the element (the receiver of that leaf's marked row) and one
cell field `f`, the emitter writes, as **one statement of the lowered form** (`LStmt::Kind::Least`), these lines
together and nothing between them:

```
var lm__<n>: Perm
var lw__<n>: Int                     (one more `Int` per inner binder: lwj__<n>, lwl__<n>)
inhale (C > 0) ==> ((forall k: Int[, j: Int[, l: Int]] :: { T } RANGE ==> (lm__<n> <= perm(R(k, j, l).f))) && (RANGE[k := lw__<n>, …] && (lm__<n> == perm(R(lw__<n>, …).f)))) // cerastes:inhale-ok the least share over a range (record 0081 item 1)
```

`T` and `RANGE` are the trigger and the bounds of the leaf's marked row. `C` is a local or a literal. An inner binder
exists only for a leaf count of at least 1 (`RLeaf::count`, `count2`: 0 means no binder; an array's bound is at least
1, 0059 item 2, `check.cpp` 3286), and its bound is that literal. **The printer refuses to write (an internal error) a
statement whose locals are not `lm__<n>`, `lw__<n>`, `lwj__<n>`, `lwl__<n>` over one number, a number already written in
the method, a literal count or an inner bound below 1, a range whose count is not the guard's or whose lower bound is not
one term, an operand named as a binder or as a least local, or a receiver that is not a marked row's over the statement's
binders:** the lint runs in the check, not on a user's program, so the single writer alone holds these. `<n>`
counts the method's least statements; the names are in no other declaration. **`emit.cpp` composes bound and
witness from one set of parts** (names, `C`, binders, `T`, `RANGE`, `R`, `f`), kept in the statement's `expr` and
`args` so that `poison_in` (1063) and `lstmts_mention` (38956) read them; the lowering cannot write one without the
other, and no other statement kind prints `inhale` or `assume`.

*Sound because* it is an assign-such-that whose witness always exists. (a) For every state and every `C > 0` the
finite, non-empty set of permissions `perm(R(k, …).f)` over `RANGE` has a minimum, attained at some index (non-empty
because `C > 0` and every inner bound is at least 1), whatever
the base (null, an unknown block, an offset): values for `lm` and `lw` exist that make the formula true, so no
execution is excluded; for `C <= 0` the formula is true. (b) The locals are fresh at each meeting of the statement:
Silver moves a declaration to its enclosing braces (`parser/Translator.scala` 198 to 207; `CfgGenerator.scala` 201
to 207) and Silicon binds fresh values at each entry into them (`Executor.scala` 400 to 403); the only back edges
are `while` loops, whose bodies are braces; the encoder refuses backward jumps and jumps into a block
(`encode.cpp` 47006, 47011); Silicon runs a method body from Silver's graph (`MethodSupporter.scala` 59); a call's rows,
a copy's statements and a loop's entry rows are each lowered once (T-A section 8, for every statement of a body;
checked again for items 5 and 6 before their code). So a path meets each statement at most once per fresh
value, and nothing else assigns or names its locals. (c) The formula is pure and reads no heap value (only `perm`,
bound locals and literals): one state, no well-formedness failure. While it evaluates each `perm` term Silicon assumes
`perm(…) <= write` for it, under the quantifier too (`HeapSupporter.scala` 363 to 367). That is Viper's own state
invariant, which every `perm` row of today's text already brings for its cell; the statement brings it for every slot of
the range. It is the only fact the statement adds about the state. (d) `lm` stands in one binding only, the one
that follows (item 3); `none < amount`, `amount < write`, the marked rows and Silicon's own precondition still
check that amount, so a wrong `lm` could refuse a program and never accept one. *What would be unsound:* a formula
with no model in some state (a dropped guard, `<` for `<=`, two ranges or fields in one statement, a local
constrained twice, an inner bound below 1, a witness whose bounds or receiver differ from the bound's): it cuts the
path. Guarded on a user's program by the single writer and its refusals; in the check by item 7 and the kept tests
(below).

**Three nets, none a proof** ((a) to (d) are the proof). **The smoke probe** of a statement is `assert !(C > 0)`
directly after it (`assert !(g && C > 0)` for a guarded atom); it must be **reported**: `assert false` would be
reported through the path `C <= 0` even where the formula had no model. A guarded atom's statement stands outside the
atom's `if`, so the path where the guard is false meets it too: a second probe, `assert !(!g && C > 0)`, covers that
path (added with Commit 1, from its sweep). A probe that is not reported is examined: the count can be 0 at that call, an
earlier expected error can end the path, or the function's own contract can exclude it. **The witness check** of a shape (T-S): on
a program whose range has three elements, in place of the `inhale`, `lm` and `lw` are assigned the smallest of the
three written-out `perm` terms and its slot; then `assert RANGE[k := k0] ==> (lm <= perm(R(k0).f))` over a fresh
`k0`, and `assert RANGE[k := lw] && (lm == perm(R(lw).f))`: both must **verify** (the formula holds for a witness
in every state of every path; no `perm` under a quantifier). **Kept in the tests:** every built shape has a must-fail
twin whose only error is a false check after the lend, under a `requires` that makes the range non-empty, and a
self-test smoke twin; the smoke sweep runs before each cut that adds a shape. One positive and its twin stand in a
program that declares a predicate (Silicon then runs with `--exhaleMode=2`, `silicon.cpp` 88 to 91).

**2. Where it is written: a keeping call.** A contract **keeps a share** when a `requires` atom over cells
(`reads`, `reads_range`, a `reads` site's array part, or `owns`/`owns_range` given back only under a read atom) has
no unguarded partner of its own kind and place in the `ensures` (the partner relation of `gives_back_reads`,
15063 to 15089: `atom->amount == j`). A function **may hold a range unevenly** when its body holds a call, direct or
through a function pointer by its contract type, of a function whose contract keeps a share. **Only in such a
function** items 3, 5 and 6 apply; in every other function the text is today's. A dispatcher (`fnptr_call_<k>`) is
never such a function. *Fail closed both ways:* the statement where it is not needed is sound (item 1); the first
slot where the least was needed is today's false alarm. Nothing else may rest on the predicate. "Holds no keeping call"
is not the fact "holds every range evenly" (a folded read predicate, a callee that gives a share, a loop): no rule, lint
or tool may drop or weaken a check by it. T-K fixes the predicate; widening it is always allowed.

**3. Calls** (amends 0060 item 6, 0063 item 8, 0064 item 7 "Amounts", 0065 item 8). In such a function, for each
read lend whose `least` takes a first slot today (`reads_range` that is not lent from a literal; the array parts of
a `reads` site), per leaf path and per field `v_T`, `d_T`: the least statement stands directly before **the next
binding** (the amount's; in a function that holds a literal the dividend's, which `literal_lend_cap`, 14489, binds
first), and that binding takes `lm` wherever it took `perm(F.f)`. Nothing else changes: the first-slot rows, the
liveness term, the caller's own amounts, `less_kept_statics`, `literal_lend_cap`, the division, the marked rows and
their sum form. The first slot stays in a kept-walk step and for a base tied to a read-only block
(session 2). **It stays too, by the time rule, in a function whose `requires` holds of the lent range's fields two
or more read ranges** (`reads_range`, an element atom `reads(p[i])`, a string atom, a `reads` atom with an array part, counted once) **or two or more
`reads` atoms with a cell**, whatever range is lent (question 1917, from Audit A and its re-read, before Commit 1): they may be one block, and Silicon's merge of their
chunks then takes so long on a wrong program that its error comes late or not at all (table T-S, "Several read atoms").
Fail closed: today's false alarm, pinned. Per leaf of an element atom `reads(p[i])`: a leaf with no inner binder keeps `perm(F.f)` (one cell is its
own least); a leaf with `count` or `count2` (3478 to 3501) takes the statement, with the atom's count (T-S's row `element_array`).

**4. Order D** (amends 0060 item 8; question 242; narrowed by question 1918 before its code landed). For an `owns_range`
atom **whose element is a structure, a row or a matrix** and that has a shape row, the element atom `owns(p[i])` included
(a range of one slot; F6's first call), not a whole global array, not an array part: its marked rows, value then flag per
leaf, inside `if (g) { }` for a guarded atom, stand **first**; then the shape row and the liveness row; every later row as
today, the length facts of the element included. An owned range of cells (scalars, characters, pointers) keeps its order,
and so does `reads_range` (its marked rows need the amount). *Sound because* rows only move among assertions over one
state: no statement between them changes it, so every row holds in one order exactly when it holds in the other, and a
wrong call still has a failing row, at its line and `permission`. **What changes is how many errors a wrong program
prints, and which text:**
- one instead of two for a forwarder that passes too much of such a range (the leaf's text), and, in a function that holds
  another object or the pointer's liveness, for an argument it does not hold (a count above 0);
- the first leaf's text ("(the member `x` of every element)", "(every cell of every row)") in place of the plain one,
  where the shape row used to end the path alone and the count is above 0 (a null pointer, a range too long for a local
  array); with a count of 0 or a negative count the shape row still reports, with the plain text;
- **fewer later errors** (Audit D, S1): Silicon goes on after a failed shape row as if it held, and ends the path after a
  failed marked row. Where the shape row fails and its assumption makes the marked rows true (a symbolic count or offset
  over an array of known length), the old order went on and printed the later errors of that path (another wrong call; a
  row of the same call: separation, a cell's `uninitialized`, a `precondition`; a division by zero); with order D they
  come once this call is mended. Pinned: `range_struct_later_error_hidden.c`; over cells both errors stay,
  `range_later_error_cells.c`. For cells that cost would buy almost nothing, since both rows print one text there (the
  exception is a separation row: F7 of the plan keeps its two errors), so they keep their order.

**5. Copies** (amends 0063 item 13). In a function of item 2, `array_copy_stmt`'s `rd` takes the least over
`[0, N)` of the source member's block for `v_T` and `d_T` (the statement directly before `rd`'s binding) where it
takes slot 0's: the range `(0 <= k) && (k < N)` over the bound source slot, the statement's receiver `loc(block_of(st),
k)`. One copy form has a first-slot `rd` (T-C). The first slot stays in a kept-walk step, for a source that may be a
read-only block, and by a time rule of its own (question 1919, from Audit C): **where the function's `requires` holds two
or more atoms of the copied field**, read or owned, by cell or by array part, each counted once, the source's own
included. Not counted: an `owns_range`, and the atom of the copy's own destination where the lowering identifies source and
destination as two different objects (a place as written of a pointer parameter that the function never assigns, `*p`,
`p[0]`, `p->m`, or of a global; `copy_object`); whatever is not identified counts. Measured over the rule: `t = *s` beside `owns(*e)` (12 s against 36 s) or `reads(*x)` (6 s, none in 200 s);
`*d = *s` beside a third atom, `owns(*e)` (24 s against 117 s or none) or `reads(*x)` (19 s against 108 s). Inside it:
`*d = *s` with `reads(*s) && owns(*d)` alone (8.9 s and 8.9 s, 7.1 s and 7.4 s), a local or allocated source beside one
atom (46 s against 50 s), a copy into an element of an owned range of structures (10 s against 17 s) or beside one (14 s
against 22 s), a `const` array the function reads beside the source (11 s against 16 s). An element atom
`owns(p[i])`, an owned string and a global array's `owns(g)` count as atoms. Calls and copies share one builder in the lowering (`least_statement`). A copy's statements stand once on each path:
`array_copy_stmt` has one caller, and each statement is lowered once (T-A section 8).

**6. Loops (session 2, Part P; amends 0060 item 11 and the loop places of 0064 and 0065; revised by table T-P before its code).** In a
function of item 2, a **read** range place of a loop (a `requires` atom `reads_range` of a parameter the function never assigns: over scalars, per
leaf of structures, rows and matrices, at an offset, guarded, a string atom, an element atom; the array part of a `reads` structure; a
global array's `reads(g)`; `main`'s `argv`) that the time rule below admits is held at a snapshot of its own, bound before the loop's first entry row:

```
<the least statements of the place: its leaf's marked row, for v_T, then for d_T>
kr_<i>__<loop> := (g && n > 0 && least < amt_k) ? least : amt_k          (least: the smaller of the two locals)
if (g) { assert none < kr_<i>__<loop> }                                  (the entry rows' message and category)
```

The entry rows, the permission conjuncts and the back-edge rows take `kr_<i>__<loop>` where they took `amt_k`, in the sum form of the marked rows
the other place's `kr` too (0060 item 11: `kr_0 + (same block && ... ? kr_1 : none)`): the lowering rewrites the
place's amount in one spot, after every snapshot of the loop is bound and before its first entry row, so no row can be left behind. (The row `none < kr` is a guard
that no known C program reaches: every read lend takes half of the least, so a read slot never falls to `none`; Audit P, N1. It has no must-fail test.) A base,
count or offset that is no local and no literal (for the count: no positive literal) is bound to a local `kb__<n>` for the statement; the rows keep their terms.
*Sound because* the snapshot is an ordinary `Perm` local, assigned exactly once, before the `while`: the loop holds what its entry rows
assert, its back-edge rows assert it again, and Silicon checks both; a wrong `kr` can refuse a program and never accept one. A second
assignment, inside the body of the loop whose rows name it, would be unsound (that loop's head forgets what its body assigns): the lowering writes one, the
lint refuses two. (An inner loop's `kr` and `kb` stand in the outer body: they are bound again at each entry of the inner loop, and no outer row names them.) Values
are kept over the loop as today: a place held at `kr <= amt_k < write` never gives a store its full permission. Of the least statement: item 1,
whose (b) was asked again for loops (T-P): `loop()` is lowered once for each loop, its entry rows once, and an inner loop's
statement stands in the outer body's braces.
*The amounts refuse no program that verifies today* (in amount; the time is the rule below): where the function holds every slot at least at `amt_k`, `kr` is `amt_k`
and every row is today's; where a slot holds less, today's entry row, which demands at least `amt_k` at every slot, fails. For a heap array part that
verifies today, today's row already makes the least equal to the first slot's share.
**The time rule** (T-P; the calls' rule of item 3 is not enough for loops). A **chunk** of a cell field is one leaf of one `requires` atom that holds the
field, read or owned (a cell, a range's leaf, an array part, a string), or one heap array part of the field that the loop carries. A place, a range's or a
heap array part's, keeps today's text, no statement and no snapshot, where one of these holds of its field:
(a) the function holds a **read-only block** of it (a `const` object, a literal): the range may be that block, the least then counts the block's share, and the block's
own place in the loop fails (measured: an internal error on a correct program; table T-Q);
(b) the `requires` holds **two or more atoms** of it, read or owned (`reads`, `owns`, `reads_range`, `owns_range`, an element or a string atom), each atom counted once
(questions 1923 and 1924): beside one read cell rows, matrices, guarded ranges, offsets and strings are over the time rule, and in some programs plain scalars (93 to 105 s against 6 to 13 s, Audit P's
program); beside an owned range that the loop writes, 41 to 46 s against 14 to 16 s;
(c) a read range atom of it, a `reads` atom with an array part of it, or a heap array part of it that belongs to another block, stands beside a heap array part of it;
(d) there are **three or more chunks** of it (the array part of a structure reached through a load counts twice, as an atom's leaf and as a heap array part: fail closed);
(e) **keeping calls times loops times chunks is five or more**: the calls written in the function's body of functions whose contract keeps a share, the loops written in it (nested ones too, and a macro's `do { } while (0)`), and the chunks of the field (one range,
three keeping calls and three loops: a wrong program has no answer in 300 s, 4 s without the calls; each loop leaves one more chunk behind, and each later statement sums over them).
A wrong program of the shapes (b) to (e) is answered over the plan's time rule, late or never. A loop inside a kept walk's loop keeps today's text too (item 2).
So two read range places of one field that are both admitted are two array parts of one structure (one atom), which are never one block: no divisor is needed. (The `const`
array part of an `owns` atom, held at `write / 2`, can share a cell with a read range: record 0078 item 10. The rows leave it out as on the base; fail closed, since
`kr` never asks for more than `amt_k` did and Viper checks the sum in the invariant.)
A **heap array part** with a literal count takes `kv := (none < lm) ? lm : perm(first)` (and `kd`) where it took `perm` of its first slot, under the same time rule:
where a slot was given away whole it keeps today's amount, and so today's `permission` at the loop; it gets no new row. A whole-block part, whose count is `len(block_of(B))`, keeps the first slot (item 1's count is a local or a literal). Owned
places, also the `const` array member of an `owns` atom at its half, are unchanged. No local of a least statement stands in an invariant; an
invariant names only the snapshot. Read-only blocks (`const` arrays, literals) at calls, copies and loops: nothing is built (table T-Q).

**7. The lint (default deny; amends 0067 item 15's reading of invariant 4).** (1) `kw inhale` enters
`scripts/viper_tokens/allowed.txt` **in the commit that emits the first statement**, with (2); the older tag rule
stays, and `test_lint_viper.py` 216 to 220, which asserts that any tagged `inhale` passes, is rewritten. (2)
`lint_least`, run before the first view: every code line that holds `inhale` or `assume` is refused unless it is
the **last** line of a least statement; a least statement is exactly item 1's lines, contiguous, in the body of a
method of a C function (T-L fixes the name grammar: lemmas, C++ members), never in a `__wf`, trusted, prelude or
`fnptr_call_` method, a landing or a kept-walk step; its bound is the marked row of the same leaf and field that
follows in the same call (or copy, or loop entry), whatever that row's amount and whether or not it stands inside
`if (g) { }`, with `acc(R.f, A)` read as `(lm <= perm(R.f))`, its witness the same bounds and receiver over the
witness locals, its guard `(C > 0)` over that row's count, its reason the fixed text; each `lm__<n>`, `lw…__<n>`
stands in its `var` line and its `inhale` only, `lm__<n>` also in exactly one binding, the next one (a sibling
leaf's or field's statements between; the amount, or a literal holder's dividend that `_cap_local_ok` admits);
never in an invariant, a contract, a label's `old` or another method. The call that ends the reading takes the binding's amount as one whole argument (for a literal holder's dividend, the amount bound from it), and neither is assigned again before the call. (3) The amount grammar admits `lm__<n>` exactly where it requires the first slot's
`perm`, only for a base and field whose statement (2) accepted; the rule then hands the later rules a **view**
(the statement blanked, the first-slot text put back, as `lint_held_lends` does), so every other rule reads the
base text. (4) Order D: for a range at an offset in the callee's `requires`, `lint_offset_calls`
and `call_mutants` read an owned atom's group by its element: over structures, rows and matrices (leaves under
`member(..)` or with inner binders) from its first marked row, above the shape row, and a marked row behind the shape row
is refused; over cells as before, and a marked row before the shape row is refused. The order of a range at offset zero
is not read by the lint: the self-test's `orderd_*` cases and the tests of F4 and F5 pin it. (5) A copy's statements are read as one exact shape: two, value then flag, over
`[0, N)` of one bound source slot, bound as `(lm_v < lm_d) ? lm_v : lm_d`, before the trusted `copy_arr_<t>(D, B, N,
rd)`; `array_copy_call_problem` then reads the view. (5b) A loop's statements (item 6) are read as one exact shape: the place's two, value then flag, the one
binding of `kr_<i>__<loop>`, the row `none < kr`, before the loop's entry rows and tied to the entry rows, the conjuncts and the back-edge rows of the same leaf,
field and range at `kr`; the marked rows' sum form with the sibling place's `kr` as its addend; exactly one `:=` of each `kr` and `kb`, never in the body of the loop whose rows name it; for a heap array part the one binding of its amount. (6) Older text
admitted with Commit 1, because T-S's row `element_array` needs tests: a row with exactly two binders of an element atom
at an offset over a structure with an array member (`element_row_at_offset`), its count one slot; in a body, rule L1 ties
its offset to the `requires` atom's.

**8. Categories and messages:** none new; no text changed; item 4 says which text prints.

## Tables (Step 0 of session 1, 2026-12-26; the reports go to `internal/pending/m4.5e1f/s1/` at the close)

- **T-A: its first row.** `call_atoms` runs only from `call`; a statement and the binding after it are one obligation item, whose statements are copied whole, so nothing can come between them. The base of every range site is a temporary, the count a temporary or a positive literal, the offset a temporary or absent; every leaf receiver is `loc(block_of(B), k)` under `loc(member(R, m), 0|j|l)` steps. No lowering meets a call's rows twice (no replay, no copied landing, no re-lowering). `vir::calls_in_stmt`, the recursion check's walk, is the pass that item 2 needs. **Contexts that keep the first slot:** a kept-walk loop's body (the lowering has no flag for it: one is added), a dispatcher, a base tied to a read-only block.
  - *A base tied to a read-only block* (item 3), as the lowering decides it: the argument, behind its conversions and its element or member steps, is a `const` array of static storage or a string literal; or it is a pointer local (not a parameter) in a function that holds such a block. Wider than the tie itself, and fail closed (today's text). Nothing of the statement's soundness rests on it.
  - *Which row fails, where a slot of the range is held with nothing at all* (an element given away whole before the lend): the least is `none`, so the row `none < amount` fails before the marked row; same category and C line as the marked row today; the text is the atom's plain message, where a structure's or a row's marked row names the member.
  - *Self-test:* 34 cases call a keeping callee; four flip (the plan's §2), five more change their text only (question 1917 gave two back their old text). Order D as built (item 4) moves the rows of 167 cases (354 for every owned range, as surveyed); where an expected error stands among them only its index, the count of errors, the header's line or the reason changes, never the category or the C line (Part D's self-test run, and 176 changed and new cases through Silicon).
- **T-K.** A contract keeps a share when a `requires` atom of `reads` or `reads_range` has no partner among the `ensures` atoms with both unguarded, or a `requires` atom of `owns` or `owns_range` has none and some `ensures` read atom has no partner. A guarded pair counts as keeping (wider). Predicate instances do not count: a function that folds a read predicate itself keeps the first slot. **Count:** 233 contracts of the 17,226 emitted programs keep a share; 132 programs (69 tests) have a method that calls one, and 28 programs (16 tests) of these lend a range in such a method: the superset of what Part A may change. Guarded pairs add one test, `owns` given back as `reads` none. **For T-P:** `main_args_callee_consumes.c` (`main`'s argv range, a loop after a keeping call) verifies under item 6 (by reading; to be run at T-P) and was in no flip list: the owner approved its flip (question 1916, his (a)): with session 2's loops it moves to the verifying tests, with a new must-fail twin.
- **T-S: its first row, for all nine shapes of the plan and the three rows that the advisor's read asked for** (scalars, at an offset, a string buffer, structures per leaf, an array-member leaf, rows, matrices, the array parts of a `reads` structure, a guarded atom; an element atom `reads(p[i])` whose leaf is an array; a string atom, whose count is a local bound to the ghost length plus one; scalars in a program with a predicate, under the driver's `--exhaleMode=2`): the base reports `permission` at the call in both modes, the edited text verifies in both, every smoke probe is reported with no other error, the witness check verifies; every time is inside the plan's rule. Two control runs with a wrong witness fail at the bound's assert, so the check can fail. All are built.
  - One keeping call before one read lend does not fail even without the least (the slot keeps half, a callee with one read atom takes half of the first slot's share): the false alarm needs two keeps, or two read atoms. A copy and a loop fail after one.
  - **Several read atoms** (Audit A's S1; row 4 of the plan's table: the shape keeps the first slot). A wrong program that holds two read ranges of one field: `check` in 6 s on the base, no verdict in 180 s with the least (Silicon alone); another 30 s against 86 s. Correct ones verify inside the rule, also one that needs the least (12 s; on the base a false `permission` after 58 s). No other trigger of the bound removes it (the field access, none written, both); the time goes into Silicon's merge checks of quantified chunks that may be one block, not into the statement's quantifier. A read range beside two separate read cells: a wrong program 167 s on the base, no verdict in 300 s with the least; an owned range beside two: 83 s, none in 300 s. One read range beside one read cell (6.3 s against 8.7 s), beside one structure with two cells of the field (9 s against 10 s) or beside an owned range (6.9 s against 5.1 s) is not concerned and takes the least.
  - A keep through a function pointer takes the liveness share with the slot (0052 item 2a: a function type's `ensures` cannot give liveness back alone), so the least shows there only where the caller holds a second liveness share.
- **T-C: its first row, one form.** An array member whose elements are cells (`int`, `char`, `_Bool`, pointers), through a pointer, a nested structure's member and a global source: the base reports `permission` at the copy, the edited text verifies, every smoke probe is reported, the witness check verifies. Arrays of structures and matrix members are copied leaf by leaf and have no `rd`: nothing to build there.
- **T-U.** Two inverse tools, `unleast.py` (the least statement) and `unorderd.py` (order D), each of which refuses any text it does not account for. Tried before the lowering exists on statements and orders written by script into the frozen base's 17,226 emitted programs: 4,816 statements in 1,051 files and 1,525 atoms in 710 files, every file given back byte for byte, none refused; a damaged base file is reported. Their result on the lowering's own output is each commit's proof.
- **T-L.** One rule, `lint_least`, run before every other: it parses the `inhale` line, writes the canonical line again from the parsed parts and compares for equality; requires the binding on the line after the group (one or more statements on consecutive lines: the leaves and fields of one amount) and the marked row of the same leaf and field before the next call; refuses the names anywhere else in the file; and then hands every later rule the base text. No text that it accepts cuts a path. The default deny reads the file's raw text, and "another problem on the line" counts refusals only: a line that holds `inhale` or `assume` and is no accepted statement always has a refusal. No mutant of the battery is expected to survive (the locals' declarations moved to the top of the braces are the same program to Silicon and are refused too).

- **T-P (session 2, 2026-12-29; `internal/pending/m4.5e1f/s2/`: `t-p.md`, `t-p-lint.md`, `t-p-time.md`).** The times were measured with a prototype of the lowering (its divided form, `least / M`), not with text edited by hand; two array parts of one structure are measured again on the final binary.
  - *The formula.* The plan's `min(amt_k, least / M)` with a fixed `M` would refuse, by reading, programs that verify today (two read ranges, a `return` inside the loop that owes both back, a keeping call elsewhere). Item 6's form takes the least only where the function lacks its own amount; the time rule leaves no two places that may be one block, so `M` falls away.
  - *A written range atom in a loop invariant does not exist* (`reads_range(q, m)` there is refused, `check.cpp`; record 0065 item 14's text was its spike's expectation): nothing to place. `main_args_callee_consumes.c` verifies (3.6 s). `range_const_array_after_keep_pin.c` is a call, not a loop: table T-Q.
  - *Time, against the same program without the keeping call* (wrong programs with a hard false check in the body and behind the loop; rule: 1.5 times and 10 s). Inside: scalars, an offset, a string, two `int` leaves of a structure (3.9 s against 10 s), rows, matrices, one and two array parts, guarded atoms, a heap array part, `argv`, nested loops, a lend in the body, one read cell and one owned range in the first programs tried (6.1 s against 15.8 s, 4.7 s against 10.9 s; not in harder ones, below), one owned cell, two keeps; four shapes in C++. Over: two read ranges (none in 300 s against 7 s; one program that verifies today, 71 s, got no verdict), two read cells (none), **one range over a structure of three `int` members, alone** (152 s to none against 5 s), a structure of two beside a cell (74 to 236 s) or beside an owned range (50 s against 6 s), a range beside a read and an owned cell (none). Each of these has two read ranges or three chunks. The second table (`t-p-time2.md`) adds, over the rule: rows, matrices, a guarded range (57 s against 6 s, the slowest), a range at an offset and a string beside one read cell, and, in Audit P's program, scalars at offset zero too (105 s against 6 s): all answered rightly, hence (b), question 1923; a heap array part beside a read range (19.8 s, limit 18.7 s: (c)); two heap structures of one type in one loop (75 to 95 s against 9 to 19 s: (c)). Audit P's S1 and S3 (`internal/pending/m4.5e1f/s2/programs/`, `kl.txt`): a function with several keeping calls and loops, hence (e): over cells one call and four loops, two and two, four and one are inside, three and two (32 s, limit 22 s), five and one (43 s, limit 21 s) and three and three (none) over; over a structure of two, two calls and one loop are inside, one and three (65 s, limit 23 s), two and two (65 s, limit 21 s) over. Admitted though a little over it, a deviation: a structure of two with the range lent in the body (18.6 s, limit 16.4 s, by one of its three programs), or with one call and two loops (22 s, limit 21 s, one run). Inside: a local array that the loop writes, address-taken locals, a `malloc`ed `int`, a heap array part beside a cell, two of one structure, `struct { int a[3]; int n; }`, nested loops over a structure of two. A `const` table beside the range: an internal error on a correct program, fail closed: (a).
  - *No wrong program verified; 66 of 66 smoke probes were reported.* Eleven programs that verify today (a loop before the keeping call, `return` and `break` inside, two array members, nested, guarded) verify but for the two-range one above, which the time rule gives back.
  - *Calls have the three-leaf shape too* (item 3, built in session 1): a range over a structure of three `int` members, two keeps, a lend, a wrong check behind: 100 s against 7 s, reported all the same; over a structure of two beside a `reads(*x)`: 268 s and, in a second run, no verdict in 300 s against 11 s; the correct one verifies in 90 s against 5 s. Question 1922: calls stay as they are (a correct program that verifies today keeps verifying), the page says so, M4.8 looks at the time.

- **T-Q, Part Q's forms (session 2, 2026-12-29; `t-q.md`): nothing is built, by the plan's "flipped or pinned by T-P".** A function that names a `const` array holds it at a half in its `requires` and its `ensures`, and nothing gives a kept share back (a predicate over a `const` object is refused): **after a callee kept a share of the array the function cannot return**, and the tool says so at the `return` ("does not give back the share of the read-only array"). So such a program is correct only in `main`, or in a function that does not return.
  - *A call* that lends the array afterwards: a correct one fails today only in `main`, and only after two keeps; the approved flip of `range_const_array_after_keep_pin.c` (a function that returns) would not have verified: its error would have moved to the return. A prototype (ten lines) verifies the form in `main`.
  - *A loop* that touches memory, in any function that holds a read-only block of which a share was kept, over that block or not, ends in exit 3 ("cerastes bug", the group's own invariant at `write / 2`), older than the row; in a function that returns the program is wrong anyway. A prototype of 25 lines turns it into `permission` at the loop (`q-diag-prototype.diff`; the lint's rule RO3a would have to admit the new row's place): M4.8's.
  - *Copies and literal lends:* no program refused was found.

## Not built, with homes

- **Question 394** (after a callee kept the `owns` of one argument and returned an owned result, the caller cannot give back another `owns` that it never lent): pinned, `call_keeps_owned_result_pin.c`; `internal/notes/m8.md`. (Amended by 0086 item 3: mended in part; the pin is now the verifying test `call_keeps_owned_result_lent.c`, and what is left is pinned by `negative/call_keeps_owned_result_third.c`.)
- **A keeping call inside a loop body** (1911): the back edge cannot hold one share; pinned in session 2; `m8.md`.
- **Dispatchers and kept-walk steps** (1909): the first slot stays there, and the lint refuses the statement there; `m8.md`.
- **A function that holds several read atoms of one field, by item 3's rule** (1917): the first slot stays; pinned, `range_least_two_ranges_pin.c`; `m8.md`.
- **A structure copy in a function whose `requires` holds two atoms of the copied field beside the copy's own destination, the source's included** (1919): the first slot stays; pinned, `struct_array_copy_after_keep_pointer_pin.c`; `m8.md`.
- **Literal lends** (1914): unchanged (liveness only, `literal_lend_cap`).
- **A loop's read place in a function that item 6's time rule names** (two atoms of the field, a heap array part beside a read range or beside one of another block, three chunks, five or more of calls times loops times chunks): today's text; pinned; `m8.md`.
- **A loop over a whole heap block** (`malloc` of a count) after a callee kept a share of one element: today's text, a false `permission`; pinned; `m8.md`.
- **Read-only blocks** (`const` arrays, `const` objects, literals) after a callee kept a share of one (table T-Q; question 1925): the first slot stays at calls (pinned: `range_const_array_after_keep_pin.c`, a wrong program, and `range_const_array_main_two_keeps_pin.c`, a correct one), and a loop ends in an internal error; `m8.md`, `m4.8.md`.

## As built

**Session 1 (2026-12-26 and 27).** Commit 1 `625f0fa821` (items 1 to 3, 7 (1) to (3) and (6)), Commit 2 `4f3bfb20ac` (items 4, 7 (4)), Commit 3 `2c19cc452b` (items 5, 7 (5)), the merge of `main` `87a88f54dc`. Reports: `internal/pending/m4.5e1f/s1/`.
- **What moved in the record during the session, each fail closed:** item 1 the printer's further refusals (Audit A) and the second smoke probe (the sweep); item 3 the time rule of question 1917 (Audit A, its re-read); item 4 narrowed to structures, rows and matrices (question 1918, the owner's; Audit D); item 5 the copies' own time rule (question 1919; Audit C, counsel).
- **In the lowering** (`src/vir/lower.cpp`): `keeps_share`, `fn_keeps`, `Fn::uneven`, `Fn::in_walk`, `may_be_read_only`, `may_be_read_only_place`, `many_read_atoms`, `many_field_atoms`, `copy_object`, `least_statement`; `least_here`, `least_share` and `owned_first` in `call_atoms`; `array_copy_stmt`. **The one printer:** `least()` in `src/viper/emit.cpp`. **The lint:** `lint_least`, `least_default_deny`, `element_row_at_offset`, `lint_offset_calls`.
- **The kept walk:** no C program was found with a keeping call and a range lend or a copy inside a kept walk (the front end refuses the forms tried), so `Fn::in_walk` is covered by the self-test case `least_walk_first_slot` for calls and by reading for copies.
- **A `const` structure as a copy's source** (possible since the merge of `main`) is copied by its known values: no `copy_arr_<t>` call, so item 5 does not arise.
- **The smoke sweep** (every least statement of the new tests, the changed programs and the self-test's cases, one probe a run): 452 of 470 probes reported; the 18 others are explained, none by a statement: the count is 0 at the call (4, `atoms_empty_range.cpp`), an earlier expected error ends the path (6, the null-pointer tests of `tests/run_contracts`; 6, `struct_array_copy_after_keep_kinds_gone.c`), the function's own `requires` excludes the case (2, `pure_keep_fact_owns_alias.c`).
- **What Viper changed:** Commit 1: 20 older programs (V-A), each restored byte for byte by `unleast.py`; Commit 2: 174 (V-D), each by `unorderd.py`; Commit 3: none. The lists: `internal/pending/m4.5e1f/s1/v-a.txt`, `v-d.txt`.
- **For session 2** (`internal/notes/m4.5e1f.md`): item 6 as written is the calls' rule for a parameter's range; the time rules of 1917 and 1919 must be measured again for loops.

**Session 2 (2026-12-28 and 29): Part P, loops.** Commit R2 `0f18625216` (item 6 revised), Commit 4 (the tool), Commit 5 (the lint, item 7 (5b)). Reports: `internal/pending/m4.5e1f/s2/`.
- **In the lowering** (`src/vir/lower.cpp`): `loop_range_least`, `loop_bound`, `loop_harr_least`, `loop_keeps_first`, `atom_chunks`, `written_loops`, `keeping_calls` (item 2's `fn_keeps`, counting now), two calls in `loop()`; the builder is session 1's `least_statement`, the printer is unchanged. Self-test: `looplst_*` (`selftest_cases116.inc`).
- **What Viper changed:** four older tests in both modes (`heldgroup_loop_consume.c`, `main_args_callee_consumes.c`, `main_args_loop_literal_callee_consumes.c`, `range_loop_after_keep_pin.c`) with their maps, each given back byte for byte by an inverse tool (`tools/unkr.py`), and six older self-test cases (given back but for their comment lines); every other file and every refusal the same.
- **The smoke sweep:** 104 probes over the new positives and the changed older programs, all reported. No wrong program verified in table T-P's runs (about 100 programs), nor in Audit P's (101 runs).
- **The flips:** `range_loop_after_keep_pin.c` and `main_args_callee_consumes.c` verify; the self-test cases `e1e2f_mploop_keep_entry` and `e2c3b3_loop_keep_entry_fail` pass the loop and fail at the return. The four `two_reads` cases of the plan's list keep their text (the time rule).
- **Not covered by a test:** a loop that carries an element atom (`reads(p[k])`) over a structure with an array member (it verifies; the lint refuses its older conjuncts: `internal/notes/m4.8.md`).
