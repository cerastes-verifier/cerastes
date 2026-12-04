# FINAL TEXT of internal/encoding.md for M4.5e2 Part C (record 0065 items 7 to 10, AS BUILT at the JOINED TREE refs/tmp/e2-edg56, 7a9702eb: e2-il74's lowering and checker with the encoder's final form, `kPointerArithmeticAnnotations {true}`)

Where it goes (the orchestrator commits it at Part C's commit; the quoted lines are the emitted text, kept by the SIXTH end-to-end probe on the joined tree: `build/m4.5e2/edg/probe56k/<set>/<file>.<mode>.vpr` (the INDEX.md there lists each run; sets `memory`, `negative`, `doc`, `pins`), the C source of each file is under `build/m4.5e2/edg/probe56/<set>/`. Of the 154 kept runs the fifth probe (`probe55k/`) also kept, 146 are byte-identical to it; the other 8 are the four programs the test-mutator changed (`ptr_spec_apply_noread`, `ptr_spec_global_const_offset` and their `_wrong` twins), so every line below that quotes `probe55k` is still the joined tree's text. `<...>` stands for the elided premise (the contract's clauses before the row)):
- the sections "Item 7" to "Item 10" below are the lowering's rules and are written as §3 bullets, after the bullet "Pointer arithmetic, differences, ordering and updates (M4.5e2 Parts A and B ...)" (encoding.md L1293), under one bold lead "Pointer arithmetic in annotations (M4.5e2 Part C, record 0065 items 7 to 10; ...)".
- "The encoder (§8)" at the end is a paragraph for §8 after "Pointer arithmetic and updates in the encoder" (L1935); the two sentences of that paragraph that say "a rejection until Part C" and "(M4.5e2, Part C, decision 0065 item 7)" (L1940 and L1957) are replaced by what it says.
- VIR's bullet (L212, §2) says an annotation use is "refused by name (record 0065 item 7: Part C)": it is built now; the il-analyst's text, not this file's.
- the last section, "Developer guide", lists the sentences for `doc/modules/ROOT/pages/dev/architecture.adoc`.

## Item 7: values in an annotation (`p ± i`, `&p[e]`, an ordering, a difference)

### The null and bound rows of a value form are rows of the position

In a contract the obligations of `r == p + i` are two asserts of `f_<name>__wf`, each `<the clauses before it> ==> <obligation>`: first non-null (`p_p__0 != null`), then the bound row for one past the end allowed (`!(off < 0 || len < off)`, `<` not `<=`, as for a value in code). No liveness row (a contract has no heap). The ensures itself states the offset:

```
  assert <the clauses before it> ==> (p_p__0 != null)
  assert <the clauses before it> ==> (!(((offset_of(p_p__0) + p_i__2) < 0) || (len(block_of(p_p__0)) < (offset_of(p_p__0) + p_i__2))))
```
(from `ptr_spec_result_add.c f_at__0__wf, each line cut to its obligation (`<…>` marks the elided premise: the contract's clauses before it)`)

```
  ensures ((res == loc(block_of(p_p__0), offset_of(p_p__0) + p_i__2)) ? 1 : 0) != 0
```
(from `ptr_spec_result_add.c f_at__0`)

The same contract at a loop invariant: the obligation follows the conjuncts before it as an `invariant <prefix> ==> <obligation>` line (the loop `seek`, `q == p + i && p <= p + m`):

```
    invariant ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (v_p__0 != null)
    invariant ((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((offset_of(v_p__0) + v_i__4) < 0) || (len(block_of(v_p__0)) < (offset_of(v_p__0) + v_i__4))))
    invariant (((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__3 == loc(block_of(v_p__0), offset_of(v_p__0) + v_i__4)) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (v_p__0 != null)
    invariant (((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__3 == loc(block_of(v_p__0), offset_of(v_p__0) + v_i__4)) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((offset_of(v_p__0) + v_m__2) < 0) || (len(block_of(v_p__0)) < (offset_of(v_p__0) + v_m__2))))
    invariant (((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__3 == loc(block_of(v_p__0), offset_of(v_p__0) + v_i__4)) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_p__0 != null) && (loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2) != null)) && (block_of(v_p__0) == block_of(loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2)))) && (offset_of(v_p__0) <= offset_of(loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2)))) ? 1 : 0) != 0)) ? 1 : 0) != 0
    invariant ((((((((((((0 <= v_i__4) ? 1 : 0) != 0) && (((v_i__4 <= v_n__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) && (((v_q__3 == loc(block_of(v_p__0), offset_of(v_p__0) + v_i__4)) ? 1 : 0) != 0)) ? 1 : 0) != 0) && ((((((v_p__0 != null) && (loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2) != null)) && (block_of(v_p__0) == block_of(loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2)))) && (offset_of(v_p__0) <= offset_of(loc(block_of(v_p__0), offset_of(v_p__0) + v_m__2)))) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((v_n__1 - v_i__4) < (-2147483648)) || (2147483647 < (v_n__1 - v_i__4))))
```
(from `ptr_spec_invariant_walk.c f_seek__0, the invariant lines of the clause `0 <= i && i <= n && q == p + i && p <= p + m` and of the measure, verbatim and in order: the premise of each line is the conjuncts before it`)

In that order: (1) the null row of `p` for `p + i` (premise `0 <= i && i <= n`), (2) the bound row of `p + i` (one past the end allowed), (3) the null row of `p` for `p + m` (premise: the conjunct `q == p + i` is added), (4) the bound row of `p + m`, (5) the conjunct `p <= p + m` itself, a statement (one block, offsets ordered) with no row of its own (the line without `==>`), and (6) the `overflow` row of the measure `n - i`. The line ending of each is `==> <obligation>`.

A `check` draws check rows, asserts in the body (here `a + k >= a`: the bound row of `a + k`, then the statement of the ordering):

```
  assert !(((offset_of(v_a__0) + v_k__1) < 0) || (len(block_of(v_a__0)) < (offset_of(v_a__0) + v_k__1)))
  assert (((((loc(block_of(v_a__0), offset_of(v_a__0) + v_k__1) != null) && (loc(block_of(v_a__0), offset_of(v_a__0) + 0) != null)) && (block_of(loc(block_of(v_a__0), offset_of(v_a__0) + v_k__1)) == block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 0)))) && (offset_of(loc(block_of(v_a__0), offset_of(v_a__0) + v_k__1)) >= offset_of(loc(block_of(v_a__0), offset_of(v_a__0) + 0)))) ? 1 : 0) != 0
```
(from `ptr_spec_check_add.c f_use__0`)

## Item 7: an ordering is a statement

`p <= q` in a `requires` is emitted as the conjunction "both non-null, one block, offsets ordered" and draws no row; `!(q < p)` in a `check` is the negation of the same statement, so it does not give `p <= q` (the one-object conjunct is inside the negation). The two lines:

```
((((((p_p__0 != null) && (p_q__1 != null)) && (block_of(p_p__0) == block_of(p_q__1))) && (offset_of(p_p__0) <= offset_of(p_q__1))) ? 1 : 0) != 0)
```
(the tail of the `requires` line of `f_order_kept__0`, `ptr_spec_order_statement.c`)

```
  assert ((!((((((v_q__1 != null) && (v_p__0 != null)) && (block_of(v_q__1) == block_of(v_p__0))) && (offset_of(v_q__1) < offset_of(v_p__0))) ? 1 : 0) != 0)) ? 1 : 0) != 0
```
(from `ptr_spec_order_statement.c f_order_kept__0`)

Its well-formedness method has no row for it: `f_order_kept__0__wf` holds only `// the contract has nothing that can be undefined`.

## Item 7: a difference, and the `overflow` row (questions 522 and 528)

`q - p` is `offset_of(q) - offset_of(p)`. In a contract the one-object obligation is a row of `f__wf` (`pointer-comparison`: both non-null and one block); the premise is the clause prefix, here including the earlier `p <= q`:

```
  assert <the clauses before it> ==> (((p_q__1 != null) && (p_p__0 != null)) && (block_of(p_q__1) == block_of(p_p__0)))
```
(`ptr_spec_diff_compare.c f_relate__0__wf`, the premise elided)

**The `overflow` row is not written where the difference is the direct operand of a comparison with a signed operand of its type or wider.** The `requires` is the comparison on the exact difference and nothing else:

```
  requires …) && ((((offset_of(p_q__1) - offset_of(p_p__0)) == p_k__2) ? 1 : 0) != 0)
```
(the tail of the `requires` of `ptr_spec_diff_compare.c f_relate__0`; `relate_le` is the same with `<=`)

Everywhere else the `overflow` row stays as a user row. `(q - p) + 1 == 3` in a check, `f_use_sum`: the one-object row, the `overflow` row of the difference and the `overflow` row of the sum, then the comparison:

```
  assert ((v_q__2 != null) && (v_p__1 != null)) && (block_of(v_q__2) == block_of(v_p__1))
  assert !(((offset_of(v_q__2) - offset_of(v_p__1)) < (-9223372036854775808)) || (9223372036854775807 < (offset_of(v_q__2) - offset_of(v_p__1))))
  assert !((((offset_of(v_q__2) - offset_of(v_p__1)) + 1) < (-9223372036854775808)) || (9223372036854775807 < ((offset_of(v_q__2) - offset_of(v_p__1)) + 1)))
  assert ((((offset_of(v_q__2) - offset_of(v_p__1)) + 1) == 3) ? 1 : 0) != 0
```
(from `ptr_spec_diff_operations.c f_use_sum__0`)

A difference across qualifiers (`r - p == 0` over `int *` and `const int *`) is refused by the encoder, record 0040 item 2 extended (question 531); its text (rejection, not Viper):

```
error #cerastes-unsupported_expression: a contract comparing pointers whose pointees differ in qualifiers (it would let a const object be written through the other) is not supported by "cerastes verify" (decision 0012)
```
(`ptr_spec_reject_diff_qualifiers.c`, line 11)

## Item 7: the element read `*(p ± i)` in a contract

`*(p + 1)` and `p[1]` are one element read: `get1` states `r == p[1]` and its Viper is the guarded read of `loc(block_of(p), offset_of(p) + 1)` inside the atom's bounds (the guard is the atom's interval; outside it the value is 0, which the framing row cannot use):

```
  ensures res == ((((block_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)) == block_of(p_p__0)) && ((offset_of(p_p__0) + 1) <= offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)))) && (offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + 1)) < ((offset_of(p_p__0) + 1) + p_n__1))) ? loc(block_of(p_p__0), offset_of(p_p__0) + 1).v_int : 0)
```
(from `ptr_spec_range_offset_get_set.c f_get1__0 (the whole line)`)

## Item 8: a range atom at an offset

The base stays the bare parameter; the offset `k` is an operand of the atom beside the count. The shape line gains `0 <= k` (also for a literal `k`), the bounds are `offset_of(p) + k` and `(offset_of(p) + k) + n`, the trigger is unchanged. `owns_range(p + k, n)` with a symbolic `k` (`at_k`; `&p[k]` and `p + k` emit the same text):

```
  requires 0 <= p_k__1
  requires ((offset_of(p_p__0) + p_k__1) + p_n__2) <= len(block_of(p_p__0))
  requires forall k: Int :: { loc(block_of(p_p__0), k) } (((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> acc(loc(block_of(p_p__0), k).v_int)
  requires forall k: Int :: { loc(block_of(p_p__0), k) } (((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> acc(loc(block_of(p_p__0), k).d_int)
```
(from `ptr_spec_range_offset_var.c f_at_k__2 (the shape line `0 <= k`, the length bound, then the first two permission rows)`)

Partners: an `ensures` atom is matched with the `requires` atom of the parameter by count AND offset (an absent offset equals a constant 0). The same atom comes back with the same bounds:

```
  ensures forall k: Int :: { loc(block_of(p_p__0), k) } (((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> acc(loc(block_of(p_p__0), k).v_int)
  ensures forall k: Int :: { loc(block_of(p_p__0), k) } (((offset_of(p_p__0) + p_k__1) <= k) && (k < ((offset_of(p_p__0) + p_k__1) + p_n__2))) ==> acc(loc(block_of(p_p__0), k).d_int)
```
(from `ptr_spec_range_offset_var.c f_at_k__2`)

A pair with other offsets is refused, never matched (rejection texts, `ptr_spec_reject_partner_offsets.c`):

```
error #cerastes-unsupported_annotation: an `ensures` `owns_range(p + 1, n)` with another count or offset than the `requires` atom of that parameter (a range is returned with the count and the offset it was taken with; M8, decisions 0060 item 1 and 0065 item 8) is not supported by …
```

### Call rows: the offset is bound to a local

At `set1(q, 2, 7)` (callee atom at offset 1) the caller binds the argument (`t__0`), the count (`t__1`) and the offset (`t__2`) to locals, asserts the shape row with the offset (`0 <= t__2`) and the length bound `(offset_of(t__0) + t__2) + t__1`, takes half the liveness permission as the amount, and asserts the quantified permission rows over `[offset_of(t__0) + t__2, (offset_of(t__0) + t__2) + t__1)` before the call:

```
  t__0 := v_q__0
  t__1 := 2
  t__2 := 1
  assert ((((t__0 != null) && ((t__0 == null) || (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0) <= len(block_of(t__0)))))) && (0 <= t__2)) && (0 <= t__1)) && (((offset_of(t__0) + t__2) + t__1) <= len(block_of(t__0)))
  assert perm(lvloc(block_of(t__0)).lv) > none
  t__3 := perm(lvloc(block_of(t__0)).lv) / 2
  assert none < t__3
  assert t__3 < write
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> acc(loc(block_of(t__0), k).v_int)
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> acc(loc(block_of(t__0), k).d_int)
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> loc(block_of(t__0), k).d_int
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> (loc(block_of(t__0), k).d_int ==> (((-2147483648) <= loc(block_of(t__0), k).v_int) && (loc(block_of(t__0), k).v_int <= 2147483647)))
  assert perm(lvloc(block_of(t__0)).lv) >= t__3
  assert (v_q__0 != null) ==> (perm(lvloc(block_of(v_q__0)).lv) > none)
  assert ((1 <= 2) ? 1 : 0) != 0
  f_set1__1(t__0, t__1, 7, t__3)
```
(from `ptr_spec_range_offset_get_set.c f_caller, up to and including the call`)

A `reads_range` atom is called the same way, with the amount the callee's own atom needs (here `second`'s `reads_range(p + 1, n)` called as `second(q, 1)` from `use_reads`, whose own atom is `reads_range(q, m)` at offset 0): the offset is a local (`t__2 := 1`), the shape row and the length bound carry it, the first element's two permissions must be non-`none` when the count is positive, the amount is half of the least of the first element's two permissions and the liveness permission when the count is positive (half of the liveness permission otherwise), and the four quantified rows run over `[offset_of(t__0) + t__2, (offset_of(t__0) + t__2) + t__1)`:

```
  t__0 := v_q__0
  t__1 := 1
  t__2 := 1
  assert ((((t__0 != null) && ((t__0 == null) || (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0) <= len(block_of(t__0)))))) && (0 <= t__2)) && (0 <= t__1)) && (((offset_of(t__0) + t__2) + t__1) <= len(block_of(t__0)))
  assert !((t__1 > 0) && ((perm(loc(block_of(t__0), offset_of(t__0) + t__2).v_int) == none) || (perm(loc(block_of(t__0), offset_of(t__0) + t__2).d_int) == none)))
  assert perm(lvloc(block_of(t__0)).lv) > none
  t__3 := <the amount: one conditional on t__1 > 0, half of the least of perm(loc(block_of(t__0), offset_of(t__0) + t__2).v_int), its .d_int and perm(lvloc(block_of(t__0)).lv), else half of the last>
  assert none < t__3
  assert t__3 < write
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> acc(loc(block_of(t__0), k).v_int, t__3)
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> acc(loc(block_of(t__0), k).d_int, t__3)
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> loc(block_of(t__0), k).d_int
  assert forall k: Int :: { loc(block_of(t__0), k) } (((offset_of(t__0) + t__2) <= k) && (k < ((offset_of(t__0) + t__2) + t__1))) ==> (loc(block_of(t__0), k).d_int ==> (((-2147483648) <= loc(block_of(t__0), k).v_int) && (loc(block_of(t__0), k).v_int <= 2147483647)))
  assert perm(lvloc(block_of(t__0)).lv) >= t__3
  t__4 := f_second__4(t__0, t__1, t__3)
```
(from `ptr_spec_range_offset_var.c f_use_reads__5`, the lines of the call; the line of `t__3` is cut where marked, the others are verbatim)

## Item 9: an atom on one element

`owns(p[i])` is the range of one element at offset `i`: the same lines with the count the literal 1 (`0 <= 1`, `((offset_of(p) + i) + 1) <= len`, the quantified rows over `[offset_of(p) + i, (offset_of(p) + i) + 1)`), and the element read `p[i] == v` is the guarded read above:

```
  requires 0 <= p_i__1
  requires 0 <= 1
  requires ((offset_of(p_p__0) + p_i__1) + 1) <= len(block_of(p_p__0))
  requires forall k: Int :: { loc(block_of(p_p__0), k) } (((offset_of(p_p__0) + p_i__1) <= k) && (k < ((offset_of(p_p__0) + p_i__1) + 1))) ==> acc(loc(block_of(p_p__0), k).v_int)
```
(from `ptr_spec_elem_atom_get_set.c f_set_at__0`)

```
  ensures ((((block_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_i__1)) == block_of(p_p__0)) && ((offset_of(p_p__0) + p_i__1) <= offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_i__1)))) && (offset_of(loc(block_of(p_p__0), offset_of(p_p__0) + p_i__1)) < ((offset_of(p_p__0) + p_i__1) + 1))) ? loc(block_of(p_p__0), offset_of(p_p__0) + p_i__1).v_int : 0) == p_v__2
```
(from `ptr_spec_elem_atom_get_set.c f_set_at__0, the ensures `p[i] == v``)

`owns(p[0])` against `owns_range(p, 1)` (the same range spelled two ways) is refused with its own text (question 511):

```
error #cerastes-unsupported_annotation: an `ensures` `owns(p[0])` against a `requires` atom that names the same range of one element spelled differently (`owns(p[i])` and `owns_range(&p[i], 1)`: write the pair with one spelling; M8, decision 0065 items 1 and 9) is not supported by …
```

## Item 10: the pointer argument of a quantifier and of a `pure` application at an offset

The argument is `p + c`, `c + p` (accepted by the encoder; see the question in report 13: the record names `p + c` and the atom's `k + p` is refused, question 508), `&p[c]`, `a + c` or `&a[c]` with an integer constant `c >= 0`, over a pointer parameter (a contract) or a pointer variable that is not address-taken, or a named array (a `check`, a loop invariant). It is built at the argument's top node only: the argument is an `ElemAddr(root, c)` and its root is the base of the read class. A global or `static` array plus a constant is accepted in a `check` and in a loop invariant, in both spellings the front end gives it (`g + 1` folded to an address constant and `&g[1]`), with one verdict. What is refused, each at its C line, is in the last part.

### The quantifier: the offset joins the index

`cerastes_forall(nonneg, p + 1, n - 1)` (and `&p[1]`: the same emitted text) over `nonneg(i, a, n) = !(0 <= i && i < n) || a[i] >= 0` is a quantified fact over the ABSOLUTE slot `q0` of the root's block. The quantifier's own index is `(q0 - offset_of(p)) - 1`: the argument's offset `1` is subtracted from the element's position, the guard `0 <= i < n - 1` is on that index, and the read of the element is the guarded read of `loc(block_of(p), q0)` inside the interval of the atom of `p` (outside it the value is 0, which the framing row cannot use). The trigger is the term `loc(block_of(p), q0)`. The `requires` of `second` in `ptr_spec_forall_offset_args.c` (a line, verbatim):

```
  requires forall q0: Int :: { loc(block_of(p_p__0), q0) } (((-2147483648) <= ((q0 - offset_of(p_p__0)) - 1)) && (((q0 - offset_of(p_p__0)) - 1) <= 2147483647)) ==> ((((!((((((0 <= ((q0 - offset_of(p_p__0)) - 1)) ? 1 : 0) != 0) && (((((q0 - offset_of(p_p__0)) - 1) < (p_n__1 - 1)) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0) || (((((block_of(loc(block_of(p_p__0), q0)) == block_of(p_p__0)) && (offset_of(p_p__0) <= offset_of(loc(block_of(p_p__0), q0)))) && (offset_of(loc(block_of(p_p__0), q0)) < (offset_of(p_p__0) + p_n__1))) ? loc(block_of(p_p__0), q0).v_int : 0) >= 0))
```
(from `ptr_spec_forall_offset_args.c f_second__0`; `f_second_addr__1`'s is the same line)

Element 0 of the range is NOT in the quantified set (the index `-1` fails the guard), so a caller whose `p[0]` is negative still satisfies the precondition: the offset reaches the index, it is not dropped.

### Two arguments over one root: the tie between the two read classes

`cerastes_forall(nondec, p, p + 1, n - 1)` reads `a[i]` and `b[i]` of two arguments of ONE root, `p` at offset 0 and `p + 1` at offset 1. The quantifier has two bound slots, `q0` (class of `a`) and `q1` (class of `b`), and the tie that makes them one index is the first conjunct of the guard: `q1 == (offset_of(p) + (q0 - offset_of(p))) + 1`, that is, the second class's slot is the first class's slot plus the difference of the two offsets. Both are triggered together. The `requires` of `f01` (verbatim):

```
  requires forall q0: Int, q1: Int :: { loc(block_of(p_p__0), q0), loc(block_of(p_p__0), q1) } ((((-2147483648) <= (q0 - offset_of(p_p__0))) && ((q0 - offset_of(p_p__0)) <= 2147483647)) && (q1 == ((offset_of(p_p__0) + (q0 - offset_of(p_p__0))) + 1))) ==> ((((!((((((0 <= (q0 - offset_of(p_p__0))) ? 1 : 0) != 0) && ((((q0 - offset_of(p_p__0)) < (p_n__1 - 1)) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0) || (((((block_of(loc(block_of(p_p__0), q0)) == block_of(p_p__0)) && (offset_of(p_p__0) <= offset_of(loc(block_of(p_p__0), q0)))) && (offset_of(loc(block_of(p_p__0), q0)) < (offset_of(p_p__0) + p_n__1))) ? loc(block_of(p_p__0), q0).v_int : 0) <= ((((block_of(loc(block_of(p_p__0), q1)) == block_of(p_p__0)) && (offset_of(p_p__0) <= offset_of(loc(block_of(p_p__0), q1)))) && (offset_of(loc(block_of(p_p__0), q1)) < (offset_of(p_p__0) + p_n__1))) ? loc(block_of(p_p__0), q1).v_int : 0)))
```
(from `ptr_spec_forall_two_args_one_root.c f_f01__0`)

The caller `use_sorted` (`f12(a, 3)`) asserts the same quantifier over its own local array, the root bound to `t__3`, after the call's shape rows, the minimum-amount line and the four quantified permission rows of `reads_range(t__3, t__4)`:

```
  assert forall q0: Int, q1: Int :: { loc(block_of(t__3), q0), loc(block_of(t__3), q1) } ((((-2147483648) <= (q0 - offset_of(t__3))) && ((q0 - offset_of(t__3)) <= 2147483647)) && (q1 == ((offset_of(t__3) + (q0 - offset_of(t__3))) + 1))) ==> <the same body over t__3 and the count 3 - 1>
  t__6 := f_f12__1(t__3, t__4, t__5)
```
(from `ptr_spec_forall_two_args_one_root.c f_use_sorted__2`, the quantified row is one verbatim line cut where marked; the call follows it)

### The `pure` application: the argument is the element's address, and the callee's frame is the argument's range

`sum_to(a + 1, 1)` in a `check` passes the element address itself to the Viper function (`pf_sum_to__0`), `loc(block_of(a), offset_of(a) + 1)`, after the rows of its argument (the bound row of `a + 1` with one past the end allowed, the value-range line of the count, the well-formedness of the new pointer, `!= null`) and the callee's `reads_range(a_arg, n)` as rows over the CALLER's slots: the shape, the length bound `(offset_of(arg) + 1) <= len(block_of(arg))` and, for each field, a quantified row over the absolute slot `q0` whose index is the argument's index `(q0 - offset_of(a)) - 1` in `[0, 1)`. The reads are `wildcard` permissions because a Viper function only needs some permission. The lines (verbatim, in order; the two well-formedness lines of the new pointer, the `(x == null) || ...` conjunctions that follow the `!= null` line's neighbours, are cut from the block):

```
  assert !(((offset_of(v_a__0) + 1) < 0) || (len(block_of(v_a__0)) < (offset_of(v_a__0) + 1)))
  assert ((-2147483648) <= 1) && (1 <= 2147483647)
  assert loc(block_of(v_a__0), offset_of(v_a__0) + 1) != null
  assert 0 <= 1
  assert (offset_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1)) + 1) <= len(block_of(loc(block_of(v_a__0), offset_of(v_a__0) + 1)))
  assert forall q0: Int :: { loc(block_of(v_a__0), q0) } ((((-2147483648) <= ((q0 - offset_of(v_a__0)) - 1)) && (((q0 - offset_of(v_a__0)) - 1) <= 2147483647)) && ((0 <= ((q0 - offset_of(v_a__0)) - 1)) && (((q0 - offset_of(v_a__0)) - 1) < 1))) ==> acc(loc(block_of(v_a__0), q0).v_int, wildcard)
  assert forall q0: Int :: { loc(block_of(v_a__0), q0) } ((((-2147483648) <= ((q0 - offset_of(v_a__0)) - 1)) && (((q0 - offset_of(v_a__0)) - 1) <= 2147483647)) && ((0 <= ((q0 - offset_of(v_a__0)) - 1)) && (((q0 - offset_of(v_a__0)) - 1) < 1))) ==> acc(loc(block_of(v_a__0), q0).d_int, wildcard)
  assert 0 <= 1
  assert ((pf_sum_to__0(loc(block_of(v_a__0), offset_of(v_a__0) + 1), 1) == 1) ? 1 : 0) != 0
```
(from `ptr_spec_apply_offset_check_wrong.c f_use__1`; the file's first `check` is the wrong one: `sum_to(a + 1, 1) == 1` with `a = {1, 2, 3}` fails, `a[1] == 2`)

A `pure` application in a `requires` or an `ensures` is the same argument under the contract's rows: `tail_sum`'s `ensures` `r == sum_to(&a[1], n - 1)` states the argument `loc(block_of(p_a__0), offset_of(p_a__0) + 1)` and its callee's count `p_n__1 - 1` in the clause (`f_tail_sum__3`, the last `ensures`) and the same under the `__wf` method that checks the clause's rows. A callee that does NOT read through its pointer (`pick(p + 1, 0)`, `id(p + 1, n)`) passes the same argument and needs no read rows: it is the value form of item 7 (the null and bound rows, no liveness row in a contract).

## What is refused (item 10 and its neighbours), each at its C line, in source terms

The encoder (`forall_site`, the application's argument rules, `offset_argument_ok`, `forall_base_ok`) passes `p + c`, `c + p`, `&p[c]`, `a + c` and `&a[c]` with a constant `c >= 0` over a pointer parameter (contract) or an un-address-taken pointer variable or named array (code); everything else below is refused, with these texts. Each is marked by how it was seen: (run) in the sixth probe's output (`probe56-out/<set>/<file>.<mode>.txt`) of the named staged file; (source) read in `encode.cpp` or `check.cpp`, never seen emitted. (The fifth probe's one ad hoc entry, the variable offset, is now pinned by a staged file.)

- (run, `ptr_spec_reject_quantifier_bases.c` L29 and L79) `p - c`: "a pointer argument of a quantifier that is `p - c` (item 10 names `&a[c]`, `&p[c]`, `a + c` and `p + c`: M8, decision 0065 item 10)"; for an application: "a pointer argument of \"sum_to\" that is `p - c` (...)".
- (run, `ptr_spec_reject_negative_constants.c` L47 and L54) a negative constant: "an element's address as the pointer argument of a quantifier at a negative constant offset (`&q[-1]`, `p + -1`: an element below the pointer, M8, decision 0065 items 1 and 10, question 512)"; "of \"sum_to\"" for an application.
- (run, `ptr_spec_reject_argument_variable_offset.c` L18, L34, L44, L45, L46, both modes, `unsupported_expression`) an offset that is not a constant (a variable, or an operator the front end did not fold, `p + k`, `&p[k]`, `p + (1 - 1)`): the checker's: "a pointer argument of a quantifier at an offset that is not a constant (record 0065 item 10: `p + c` with a constant `c`; a variable offset is M8)", and "of a `pure` application" for an application (the checker refuses `p + (1 - 1)` with the same words, although its value is a constant: it reads the node, not the value).
- (run, `ptr_spec_reject_quantifier_bases.c` L66 and L95; `ptr_spec_reject_forall_addr_deref.cpp` L16) the address of a cell, `&x`: "a pointer argument of a quantifier that is the address of a cell, `&x` (a cell is no element: M8, decisions 0061 item 1 and 0065 item 10)"; "a pointer argument of \"sum_to\", which reads through it, that is the address of a cell (`&x`: a cell is no element, M8, decisions 0062 item 4 and 0065 item 10)". In C++ `&*(p + 1)` is `&*e`, refused with the first text; in C23 the front end folds it to `p + 1`, which is built (`ptr_spec_forall_addr_deref.c`, `ptr_spec_reject_forall_addr_deref.cpp`).
- (run, `ptr_spec_reject_quantifier_bases.c` L36, L110, L117, L130) below the argument's top node (`c ? p + 1 : p`, `*(p + 1)`): "pointer arithmetic, `p + i` in the pointer argument of a quantifier or of a `pure` function's application, below the argument's own top node (...: only `p + c` and `&p[c]` themselves are the argument: M8, decision 0065 item 10)".
- (run, `ptr_spec_reject_quantifier_bases.c` L43, L51, L87, L124; the contract variant of "an element of a pointer argument ..." is source only) a root that is not a pointer parameter in a contract (a global or `static` array, an array member, a row, the result, a loaded pointer): "pointer arithmetic, `p + i`, over something other than a pointer parameter in a contract (a global or `static` array, an array member, a row, the result, a loaded pointer: M8, decisions 0065 items 1 and 7)"; the element read under a quantifier: "an element of a pointer argument of a quantifier that is not a bare pointer parameter of the contract (a loaded pointer, the result, a global: M8, decisions 0061 item 1 and 0065 item 10; `&a[c]`, `p + c` over a parameter are accepted)"; in code: "... that is not a pointer variable (not address-taken) or a named local array (a loaded pointer: M8; a structure's member: M4.5e3, ...)".
- (run, `ptr_spec_reject_quantifier_bases.c` L102) a callee that reads through an argument that is none of the accepted forms (a conditional, a loaded pointer, the result): "a pointer argument of \"sum_to\", which reads through it, that is none of: a bare pointer parameter (a contract), a pointer variable that is not address-taken or a named array (code), or `p + c`, `&p[c]` over one of those (...: M8, decisions 0062 item 4 and 0065 item 10)".
- (source only, not seen emitted) an offset that reads memory or names `cerastes_old`: "an element's address as the pointer argument of a quantifier at an offset that reads memory or names `cerastes_old` (the offset `c` reads no memory: M8, decision 0065 item 10)".
- (run, `ptr_spec_reject_pure_forms.c`) a `pure` function's own `requires` or `ensures`, and its body (M4.5f1): "pointer arithmetic, `p + i` in a `pure` function's own `requires` or `ensures` (M4.5f1, decision 0065 item 1)", with the `&p[e]`, `reads(&p[k])`, `reads_range(p + k, ...)`, difference and ordering variants; "an element read through pointer arithmetic, `*(p + i)`, in a `pure` function's body or in the function of a quantifier (M4.5f1, decision 0065 item 1)".

## The atom's base and the offset's spellings (items 8 and 9, as the encoder builds it)

The offset of an atom's base is an operand of the range atom (the base stays the bare formal). A constant zero is absent, so `owns_range(p + 0, n)` and `owns_range(p, n)` are the same atom (bytes). A constant negative offset is refused when the front end folds its value (`-1`, `-(1)`, `+(-1)`, `(long)-1`, `(unsigned)-1`, an enumerator, a `const` object): "\"cerastes_owns_range\" at a negative constant offset (a range or an element below the pointer: M8, decision 0065 items 1 and 8, question 512; as `p - k` is refused)"; `p - k` is "over `p - k` (a range or an element below the pointer: M8, ...)". The partner of an `ensures` atom is the `requires` atom of the same parameter with the same count AND the same offset AND the same spelling kind (an element atom against a written range is not a partner whatever their counts: question 511).

**W1 (question 537) is closed at the checker.** An offset that is a constant by an operator the front end leaves unfolded in an attribute argument (`p + (0 - 1)`, `&p[0 - 1]`, `owns(p[0 - 1])`, `-(2 - 1)`) reaches the encoder as an operation over two constants, not as a value, and the encoder is not an evaluator; `check.cpp`'s range-atom offset block now evaluates the offset with VIR's own constant evaluator (`eval_const`) and refuses a negative value, whatever spelling produced it. It is a checker rejection, so its tag is `unsupported_expression` (the encoder's own refusal of a folded constant keeps `unsupported_annotation`), at the same C line:

```
error #cerastes-unsupported_expression: the offset of a range permission atom is a negative constant: a range based below its pointer is M8's (record 0065 items 1 and 8, question 512) is not supported by "cerastes verify" (decision 0012)
```
(`ptr_spec_reject_negative_constants_folded.c`, lines 11, 18 and 25, both modes, joined tree: the three spellings `p + (0 - 1)`, `&p[0 - 1]`, `owns(p[0 - 1])`; the file's registered rows say `unsupported_annotation`, which the sixth probe reports as a tag difference at the registered lines, not as a verified program.) Still accepted: a symbolic offset (`p + (k - 1)`: the shape row states `0 <= k - 1`, which each caller proves; the function itself is vacuous where its `requires` cannot hold) and an unsigned wrap (`0u - 1`: unknown to the evaluator; the arithmetic row reports the overflow).

### Block sites beside a range at an offset (audit round C-b, finding F1)

`owns_block(b)` beside `owns_range(p + 1, n)` or `owns(p[i])` on another parameter adds one row at each of three places, and the row never reads an offset: it compares the two BLOCKS' liveness cells, `lvloc(block_of(x))` (the block, not a slot). The lowering compared them for every atom of the contract; before the fix a range at an offset in the same contract stopped the lowering with an internal error (exit 3), and the tree before the join wrote the guards as `false`. The row, in `ptr_spec_range_offset_block.c`: at entry of `f_g__0` (`g(struct N *b, int *p, int n)` requires `owns_block(b) && owns_range(p + 1, n)`), the same row at its return, and at the call in `f_forward__1`, where it is a `permission` row ("passes ... may be the same object"):

```
  assert lvloc(block_of(p_b__0)) != lvloc(block_of(p_p__1))
```
(`f_g__0`, after the parameter copies, an `internal` row: provable from the `requires`)

```
  assert lvloc(block_of(p_b__0)) != lvloc(block_of(p_p__1))
  goto l_end
```
(`f_g__0`, at the return: a `permission` row; a callee that frees `b` and still promises it fails it)

```
  assert perm(lvloc(block_of(t__0)).lv) >= t__3
  assert lvloc(block_of(v_b__0)) != lvloc(block_of(v_p__1))
```
(`f_forward__1`, the call `g(b, p, 2)`: after the range's rows, before the call; a caller that holds only `owns_range(p, n)` and passes `p` as `b` fails it at the call line, `ptr_spec_range_offset_block_one_object_wrong.c`)

The result's block site (`ensures(r, owns_range(p + 1, n) && (r == NULL || owns_block(r)))`, and the merged form of `CERASTES_OWNING`) writes the row over the result, guarded by the `r == NULL` disjunct (`f_mk_owning__10`, `ptr_spec_range_offset_block.c`):

```
  assert (!(res == null)) ==> (lvloc(block_of(res)) != lvloc(block_of(p_p__0)))
```

### The second pointer, `q == p + k`, beside `reads_range(p + k, n)` (`ptr_spec_second_pointer_value.c`)

A callee that states `q == p + k` beside `reads_range(p + k, n)` (the atom's rows are those of item 8 at the variable offset `k`: `requires 0 <= p_k__3`, the bounds `offset_of(p_p__0) + p_k__3` ..., amount `amt_0`) and `forall(lt100, q, n)` over the second pointer is verified at its call from a caller's local array (`tail_same(a, a + k, 4, k)`). The positive and the wrong twin (`ptr_spec_second_pointer_value_wrong.c`, `precondition` at the call: the element `a[2]` is not below 100) both MATCH on the joined tree.


## The encoder (§8): Part C's final form (`src/backend/encode.cpp`)

**Pointer arithmetic in annotations (M4.5e2 Part C, decision 0065 items 7 to 10; read at the tree of `refs/tmp/e2-edg56`).**
- **The gate and the probe constant.** `kPointerArithmeticAnnotations` is `true` at the join (it was `false` in every closed snapshot before it; it stays a `static constexpr bool`, as `kPointerArithmetic` and `kPointerUpdates` stay `true` after their joins in session 1: the ternaries it selects keep the pre-Part-C refusal texts in their closed arms, unreachable now). `kOffsetAtomsLowered` and the refusal it guarded at the end of `finish_atoms` ("a range or an element atom at an offset has no lowering yet") are REMOVED: the lowering's consumers of a range atom read its offset (partner tests, call rows, return rows, framing, the loop's range place, the markers, `owning(n)`'s merge) and fail loudly where they do not, so nothing needs the encoder's last refusal.
- **What is built.** In a `requires`, an `ensures`, a loop invariant and a `check` (`annotation_position()`, a positive list; a measure, a function's `decreases` and a `pure` function's own contract are not): `p + i`, `i + p`, `p - i` and `&p[e]` as a VALUE over a pointer parameter (`contract_pointer_offset`, `contract_element_value`; question 491: a pointer parameter only, 492: the pointee is tested), the element read `*(p ± i)`, `p[±i]` (`contract_offset_element`), differences and orderings as item 7 says (an ordering is the statement "both non-null, one block, offsets ordered"), `owns_range(p + k, n)`, `reads_range(&p[k], n)` and `owns(p[i])` as atoms at an offset (`make_range_atom`, `offset_base_form`), and a quantifier's and an application's pointer argument at a constant offset (`argument_form_node`, `offset_argument_form`, `offset_argument_ok`, `forall_base_ok`, `argument_root`). A folded address constant (`g + 1` in C23) is read from its original expression, so the folded and the written spelling get one verdict (question 510).
- **Rejections the encoder makes, each with its text in the part above and at its C line:** every form of item 10 listed there; `p - k` and a negative constant in an atom's base; `live(p + i)`, `live(&p[i])`, `live(p[i])`; `(p + i)->x` in a contract (M8; write `p[i].x`); a root other than a pointer parameter; an offset that names memory, `old` or a call; an ordering or a difference in an atom's count, an atom's offset, an element's index or a quantifier's trailing argument ("a position that reads no memory takes parameters and constants": question 515); a difference across qualifiers (question 531); a folded integer constant over addresses (`&g[1] < &g[2]`: question 478, every position and mode).
- **The partner rule** (`finish_atoms`): an `ensures` atom takes the `requires` atom of its parameter only when the pure count, the offset (`vir::same_range_offset`: absent equals a constant zero) and the element-or-range spelling (`atom_element_`) agree; otherwise the existing "another count or offset" text, or, for the same range of one element spelled two ways, the text of question 511.
- **What the encoder does not check** (the lowering and the checker do): the null, bound and `overflow` rows of a value form (rows of the position, in `lower.cpp`), the shape line `0 <= k`, the partner sums, the call rows; the checker's refusals of a variable or unfolded offset at an argument.

## Developer guide (`doc/modules/ROOT/pages/dev/architecture.adoc`): the sentences

Not edited in the tree (the orchestrator commits documents at Part C's commit). Three insertions, each a paragraph or a sentence in the section "Viper text and the position map":

1. After the paragraph that begins "The permission atoms over a range of elements (`owns_range` and `reads_range`, decision 0060)" (it ends "... and no other `forall`."), append: "A range atom may be based at an offset (decision {gh}/internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md[0065] items 8 and 9: `owns_range(p + k, n)`, `owns_range(&p[k], n)`, and `owns(p[i])` as the range of one element): the base stays the bare pointer parameter and the offset `k` is an operand of the atom, so the shape line gains `0 <= k`, the bounds are `offset_of(p) + k` and `offset_of(p) + k + n`, and the trigger does not change. A call binds the argument, the count and the offset to locals before its rows, and a partner is matched by count and offset (an absent offset is a constant zero). The block-liveness row of an `owns_block` site compares two blocks and reads no offset. The lowering of every site that consumes an atom (call and return rows, loops, markers, framing) reads the offset; an offset that evaluates to a negative constant is refused by `check.cpp` with VIR's own evaluator, whatever its spelling."

2. After the paragraph that begins "A call to a function that takes a pointer to a structure ... " (the explicit `permission` row), add: "A value of pointer arithmetic in an annotation (`p + i`, `p - i`, `&p[e]`, a difference, an ordering; decision 0065 item 7) is built in a `requires`, an `ensures`, a loop invariant and a `check` only, over a pointer parameter in a contract. Its null and bound rows are rows of the position, not of the expression: asserts of `f__wf` in a contract, `invariant <prefix> ==> <row>` lines in a loop, `assert` lines in a `check`; an ordering is the statement "both non-null, one block, offsets ordered" and draws no row, and a difference draws the one-object `pointer-comparison` row (the `overflow` row is dropped only where the difference is the direct operand of a comparison with a signed operand of its type or wider). A form outside those positions or over another root is refused by `encode.cpp` with a text that names the form's home."

3. In the paragraph that begins "A user quantifier (`cerastes_forall(f, ...)`" replace the sentence "In a loop invariant and in a `check` the quantifier's pointer argument is a pointer variable or a named local array." by: "The quantifier's pointer argument is a bare pointer parameter in a contract and a pointer variable or a named local array in a loop invariant and in a `check`; at a constant offset `c >= 0` (`p + c`, `&p[c]`, `a + c`, `&a[c]`, decision 0065 item 10) the argument's offset is subtracted from the element's position in the quantifier's index and the read class is based at the root (two arguments of one root are tied by `q1 == q0 + (c1 - c0)`); the same forms are the pointer argument of a `pure` application, which then receives the element's address and a callee's `reads_range` rows are written over the caller's slots. A variable offset (`p + k`) is refused by `check.cpp` (M8)."
