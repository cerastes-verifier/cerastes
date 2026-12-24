# Part L (record 0076 item 22): the rows as emitted (il-analyst-b; final unless this file says otherwise)

`src/vir/lower.cpp` (`counted_rows`, `nullable_predicates_apart`, `instance_rows`, `place_separation_rows`, `predicate_leak_rows`).  `a`, `b` stand for the two instances' value terms
(a variable or formal `v_a__0` / `p_a__0`, the constant `null`, or a cell read `v_a__0.v_ptr_struct_0_node`; over a leak bound at a place, the snapshot `exm_P0__0`).  `P`, `Q` are the predicates'
Viper names (`P_nodes__0`).  Full examples with their map lines: `build/m4.7/s6/il-analyst-b/priv/st/pair22_*.vpr{,.map}`.

A clause list with EXACTLY TWO instances of ONE nullable user predicate, at a call and at a return (a landing of S12 included), and at a function's end.  Lists with one, or three or more,
instances, non-nullable predicates and node (list/tree) predicates are byte for byte as before.  A loop's rows are unchanged.

## 1. The counted row (replaces the later instance's held row `perm(P(b)) >= write`; the pair row `a != b` is gone)
    assert ((a != b) || (a == null)) && (perm(P_nodes__0(b)) >= ((a == b) ? (2 * write) : write))
Category `permission` (id `assert.failed`).  It stands where the later instance's held row stood (before its liveness row).  Messages:
- at a call:   calls `keep`, which needs `nodes(NULL)` and `nodes(NULL)`, held once each (twice when both are for the same empty object), which this function does not hold
- at a return: promises `nodes(a)` and `nodes(b)` on return, held once each (twice when both are for the same empty object), which this function does not hold
  (note: `this is the postcondition`, at the later instance's clause, as the held row had)
- at a loop (unchanged, record 0074 item 10): this loop's invariant needs `X` and `Y`, held once each (twice when both are for the same empty object), which the function does not hold when the loop begins|when an iteration ends
The quoted texts are the instances' own (`InstRow::quoted()`): for a place spelled by no argument, a phrase without backticks ("the instance of `nodes` over the pointer that the argument points to").

## 2. The weak pair row: two DIFFERENT nullable user predicates, the whole clause list of a call or a return (held rows unchanged)
    assert (a != b) || (a == null)
Category `permission`; the message is the strict pair row's, unchanged:
- passes the same pointer for `nodes(NULL)` and `marks(NULL)` to `keep`, which needs both, but they may be the same object
- promises `nodes(a)` and `marks(b)` on return, but they may be for the same object
(Lists' row of record 0073 item 6 keeps its other order, `(a == null) || (a != b)`; it is for two node predicates only.)

## 3. The separation rows over places: every place against every instance, in the order place (clause order), then instance (clause order)
    assert (v != null) ==> (lvloc(block_of(v)) != lvloc(block_of(n)))
`v` the instance's value, `n` the place's cell (`v_a__0`, `p_a__0`, `loc(member(...), 0)`).  Category `permission`.  With one instance the one row is as before.  Messages:
- own (instance = place):  calls `both`, which needs `nodes(*a)`, but `*a` may point to the object that holds it, or `nodes(*a)` is not held here            (unchanged text; return: `promises `nodes(*a)` on return, but ...`)
- cross:                   calls `both`, which needs `nodes(*b)`, but `*b` may point to the object that holds `*a`, or `nodes(*b)` is not held here
                           promises `nodes(*b)` on return, but `*b` may point to the object that holds `*a`, or `nodes(*b)` is not held here
                           (a plain instance against a place: `... but `m` may point to the object that holds `*a`, or `nodes(m)` is not held here`)
- cross, either side unspelled: ..., but that pointer may point to the object that holds another argument's pointer, or that instance is not held here
(note at a return: the postcondition clause of the instance the row is about)
Rows per two-place list: 4; per one place and one plain instance: 2.

## 4. The counted leak bound (function's end; `a`, `b` the two handed-back pointers: formals, `res`, or the snapshots `exm_P<i>__0`)
    assert perm(P_nodes__0(a)) <= ((a == b) ? (2 * write) : write)
    assert perm(P_nodes__0(b)) <= ((a == b) ? (2 * write) : write)
Category `leak`.  Message (both rows):
    `keep` may return while it still holds more `nodes` over the same pointer than its `ensures` hands back (twice when its two instances are for the same pointer; an instance of a null pointer too: unfold it)
The `forperm` exemption row after them is unchanged (`(x == a) || (x == b)`).

## Order at a call, two places (both of `nodes`), after the atoms' rows
4 separation rows, then per instance: held (the later one: the counted row), liveness.  No pair row.
