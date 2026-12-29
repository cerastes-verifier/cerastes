# Carriers asked of the test-mutators (lint limits L1 to L5 of Part A1)

Each is a must-fail test (C and C++ as usual) that turns red if the lowering makes the fault named; the lint cannot see these faults. Common to all: `struct stack { int top; int items[4]; };`,
`CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }`, the clause `cerastes_forall(nonneg, s->items, s->top)`. The expect line and category are what the
verifier must report today (run and confirm).

- **L1** (`f__wf`: the argument's framing row dropped, so an unframed count passes): a function whose only clause about `top` is the quantifier's argument: `requires cerastes_reads(s->items) &&
  cerastes_forall(nonneg, s->items, s->top)` with NO `reads(*s)` or `reads(s->top)` (and nothing else naming `s->top`). Expect `permission` at the clause's line. (`x_noframe`'s program.)
- **L2** (`f__wf`: the argument's ghost is another read's or another state's): (a) two structures `s`, `t`, a contract that states `cerastes_forall(nonneg, s->items, s->top)` in `requires` and
  asks for `cerastes_forall(nonneg, s->items, t->top)` in `ensures` with no relation between `s->top` and `t->top` (the caller relies on the wrong one): expect `postcondition` (or `precondition` at a
  call); (b) `pop` that writes `s->top--` and states the `ensures` with `cerastes_old(s->top)` wrong (the `pre` value used as `post`): expect `postcondition`.
- **L3** (contract, call, return rows: the count in the other state): `push` that increments `top` and writes no element, with `requires cerastes_forall(nonneg, s->items, s->top) && s->top < 4` and
  `ensures cerastes_forall(nonneg, s->items, s->top)`: the new slot is unwritten: expect `postcondition` (the `e1_grow_nowrite` program).
- **L4** (the same wrong count, another structure's or a constant, in every place of one clause): two structures, `requires cerastes_forall(nonneg, s->items, s->top) && t->top == 4`, an `ensures`
  or `check` of `cerastes_forall(nonneg, s->items, t->top)`: false for `s` beyond `s->top`: expect `postcondition` / `check`.
- **L5** (a row's reach narrowed by a further conjunct): older (item 11); no new carrier asked.

Also worth a pin (lint-side behaviour, not a limit): a count through a loaded pointer (`*s->np`, `s->tp->top`) is refused by both gates (question 1987 (a)); the lint refuses its text too
(`QuantifierArgumentReadTests.test_a_count_through_a_loaded_pointer_is_refused`).
