# il-analyst-c report 1 (M4.7 s5): Part N1's open spike

**Outcome.** Two instances in one contract, over places or one place and one plain pointer, verify, but **only with
counted pair rows**. With today's strict pair row (`a != b`) every natural recursion is a false alarm (both lists
empty). The call through a function pointer inside the by-reference filter verifies and `*n` is kept. [R]
**Recommendation:** open two instances over places, with three row rules (below); it amends 0074 item 10's "a call and
a contract keep the strict row", so it is your and the advisor's call. byref.c itself needs one instance only, so
refusing loses nothing for the port.

## Method
- Base: cerastes's own emission (`build/cerastes` of this tree, copied to `il-analyst-c/cerastes`, `--keep-vpr`) of
  `src/base.c` (predicate, sequence getter, plain two-list recursion, two-atom callers) and `src/fp.c` (the filter with
  `int_predicate *p`). `il-analyst-c/gen.py` splices the by-reference forms into it; fixtures `il-analyst-c/fix/`,
  `pre/`, logs `il-analyst-c/logs/`.
- Hand-made: the instance rows over `n.v_ptr_struct_0_node`, separation rows, counted rows, leak snapshots, callers.
- Silicon as the driver runs it for a program with a predicate (`--exhaleMode=2`), `il-analyst-c/sil.sh`, through
  `memrun`, 2 at a time, 4 to 20 s each. (Without `--exhaleMode=2` the `append` positive fails falsely at the recursive
  call; with it, verified.) The lint was not run on the fixtures.

## The false alarm today, plain instances (real cerastes runs, not spliced) [R]
`src/two_body.c` (`requires`/`ensures` `nodes(a) && nodes(b)`, empty body):
`two_body.c:6: error: permission: promises `nodes(a)` and `nodes(b)` on return, but they may be for the same object`.
`src/base.c:12` (recursion `append2(next, b)`): `passes the same pointer for `nodes(next)` and `nodes(b)``. Both come
from two null lists (`P(null)` held twice is satisfiable; the strict row denies it).

## Runs [R] (verdict; the row that fails)
| Fixture | Result |
|---|---|
| `app` = `append(**a, **b)` + caller with both empty + caller `&s->x, &s->y` (one liveness cell) | **verified** |
| `push` = `push_all(**a, *m)` + caller with both empty | **verified** |
| `swap` (swaps, `ensures` says swapped) / `swap_false` (no swap) | verified / fails at the `ensures` length clause |
| `fp` = `nodes_filter` by reference, `p(node->value)` through the dispatcher, `assert *n == saved` after it | **verified** |
| `app_strict`, `push_strict` (today's `a != b`) | fail: recursive call, return, caller (3 and 2 errors) = false alarm |
| `app_shared` (two cells, one non-null list held once), `push_shared` | fail at the counted row |
| `app_one_unit` (both empty, one empty instance held) | fails at the counted held row |
| `app_extra_else`, `app_extra_then` (one extra `P(null)` folded) | fail at the counted leak bound |
| `app_same_cell` (`a == b`) | fails at cerastes's existing cell row `q != q`; nothing new |
| `app_cross` (cell `a` = `next` of the node `*b` holds) | fails at the cross separation row |
| `app_cross_nocross` (only item 16's same-instance row), `app_cross_nosep` | fail only at Viper's own precondition (`internal`) |
| `app_no_join` (else branch does not move the list) | fails at the length clause |
| `false_req`, `false_call`, `false_else` of app and push; `fp_false_ptr/keep/drop/null` | each fails at its `assert false` |
| every hand-written caller: `assert false` before its first row (`pre/c_*.vpr`); after the call (`app_call_empty_false`, `app_fields_false`, `push_call_false`) | fails: the states are feasible |

## (c) What needs nothing new, what needs a rule
Nothing new: distinct cells (`p_a != p_b`, existing); two cells in one block (existing lending rows, `amt + (same
lvloc ? amt' : none)`); held and liveness rows per instance (they take any term); `fold`/`unfold`; the recursion's
termination (`decreases(len(*a))` proved in `app`, `push`).

Needs a rule of its own, when a clause list has an instance over a place and a second instance:
1. **Counted pair at a call and at a return** (the loop's form, 0074 item 10): for two instances of one nullable
   predicate, the later's held row becomes `(a != b || a == null) && perm(P(b)) >= (a == b ? 2*write : write)` and the
   pair has no `!=` row. Only for pairs with a place, so no existing program's Viper changes (N7). The same false alarm
   for two plain instances stays (M8; a candidate owner question).
2. **Counted leak bound** at the function's end: `perm(P(ex_k)) <= (ex_0 == ex_1 ? 2*write : write)`.
3. **Separation, each place against each instance**, `v != null ==> lvloc(block_of(v)) != lvloc(block_of(place))`,
   not only against its own. So yes, `lvloc(block_of(a))` against `lvloc(block_of(*b))` is needed, **for the category,
   not for soundness**: Viper's own exhale fails without it (`internal`). The state in `app_cross` (cell held beside
   the folded instance that owns it) is one I see no C program reaching, since a predicate body owns whole blocks
   (`src/spare.c`: `owns(n->next)` in a body is refused). [I]
Not spiked: three instances; two different nullable predicates (the strict row also fails for two empties there,
though `P(null)` and `Q(null)` are distinct; `a == null || a != b` would be sound [I]); a function type that reads or
owns through a pointer, called with `&node->value` inside the filter; C++20; the real encoder and lint.

## Cost of opening, beyond N1 with one instance [I]
`lower.cpp` about 60 lines (counted branch in `instance_rows`, the bound in `predicate_leak_rows`, the cross loop);
`check.cpp` and the encoder none; `lint_viper.py` about 60 to 100 (its counted row is accepted only before a `while`
and at a body's end, and `PRED_PERM_COUNTED_ROW_RE` / `PRED_PERM_LE_ROW_RE` admit identifiers only) with its tests;
two self-test cases; six to eight test programs.

**If refused instead**, at the second instance of a clause list that has one over a place: "a second instance beside
`P(*n)` in one contract (record 0076 items 13 to 16: M8)"; about 15 lines in the encoder and `check.cpp`, two pins.
This covers `nodes(*n) && nodes(m)` too.
