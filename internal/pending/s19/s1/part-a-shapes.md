# Part A: the new forms in the emitted Viper (il-analyst-C2; for lint-owner and edg-backend's `unname.py`)

Code: `src/vir/lower.cpp` (uncommitted, worktree s19). Every line below is from a real emission (`build/s19/s1/c2-vpr/*.vpr`).

## Names
- **Amounts:** `amt__<n>` (`Perm`), one counter per method from 1: the amount of a **cell site** that was inline until now. A range site and every site of a call with array parts keep
  their `t__<n>`, as today. No `t__<n>` is renumbered.
- **Steps:** `mn__<n>` (`Perm`), one counter per method from 1: every step of items 2, 3 and 4 (minima of a chain, the amount before a cap, each cap). The method's parameters `amt_<k>` (one
  underscore) are unchanged.
- Each is declared in the method's `var` block and assigned exactly once (a call written out, below, leaves no name and no declaration). The assignments stand among the call's rows, before the first row that reads the name; the call passes the name.

## Forms (one line each)
Item 1, one cell (text of the right side = the old inline text):

    amt__1 := perm(lvloc(block_of(v_k__4)).lv) / 5
    amt__1 := ((!(((1 == 0) ? 1 : 0) != 0)) ? mn__5 : write) / 2          # guarded site: `(g ? m : write) / k`

Item 2, two cells or more (today's chain, one step per `min`; `min(a, b)` prints `(a < b) ? a : b`):

    mn__1 := (perm(loc(member(v_p__0, 0), 0).v_int) < perm(loc(member(v_p__0, 0), 0).d_int)) ? perm(loc(member(v_p__0, 0), 0).v_int) : perm(loc(member(v_p__0, 0), 0).d_int)
    mn__2 := (mn__1 < perm(loc(member(v_p__0, 1), 0).v_int)) ? mn__1 : perm(loc(member(v_p__0, 1), 0).v_int)

  In a range site over several leaves the second step is `(mn__1 < perm(lvloc(..)).lv)) ? mn__1 : perm(lvloc(..).lv)`, later the caller's `amt_j`; the ternary over the count is inline unless capped:

    t__6 := ((t__5 > 0) ? mn__4 : perm(lvloc(block_of(t__4)).lv)) / 2      # uncapped range: the count's ternary stays in the amount

  A step of a **guarded** atom is the step under the guard (a loaded pointer may be framed only there):

    mn__3 := (!(loc(member(v_h__0, 0), 0).v_ptr_struct_0_S == null)) ? ((perm(..) < perm(..)) ? perm(..) : perm(..)) : write
    mn__4 := (!(..)) ? ((mn__3 < perm(..)) ? mn__3 : perm(..)) : write

Items 3 and 4, the cap: first the amount before the cap as a step (absent where the chain's last step is already an `mn__`, and absent where that amount is a liveness amount less shares, below), then one step per cap, then the division.

    mn__1 := perm(lvloc(block_of(t__0)).lv)                                # the uncapped amount, whatever its text (shares subtracted, a ternary over a count, a one-cell reads min)
    mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0                               # item 3
    mn__2 := (mn__1 < ((none < t__1) ? t__1 : write)) ? mn__1 : ((none < t__1) ? t__1 : write)    # item 4, one per output temporary, in the calls' order
    t__2 := mn__2 / 5          (a range)      amt__1 := mn__2 / 2          (a cell)
    mn__6 := (t__1 > 0) ? mn__5 : perm(lvloc(block_of(t__0)).lv)           # a range's amount before a cap
    mn__1 := ((perm(..) - ((lvloc(block_of(v_p__0)) == lvloc(GB_counter__n__0())) ? amt_1 : none)) < amt_0) ? (perm(..) - (..)) : amt_0   # less a share: see question 2230 below

  Guarded atom: `mn__k := g ? ((mn__j < cap) ? mn__j : cap) : write`, and the amount `(g ? mn__last : write) / n`.
  In a function that holds literals the literal cap keeps its own `t__<n>` binding (`t__0 := perm(..) - ..`) and comes before these caps.

Item 5: the liveness sum row has no term between two different global keys (nothing replaces it; a term between two sites of one global stays).

**Question 2230 (FINAL):** where the amount before the caps is a liveness amount LESS SHARES (the subtraction of `own_live_perm` or `less_kept_statics`; a `Sub` at the top), it gets no step: the first cap's step holds it
written out twice, and further caps name that step:

    mn__1 := ((perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(GB_K__0())) ? (write / 2) : none)) < amt_0) ? (perm(..) - (..)) : amt_0
    t__2 := mn__1 / 2
    mn__2 := (mn__1 < ((none < t__1) ? t__1 : write)) ? mn__1 : ((none < t__1) ? t__1 : write)      # a further cap

Under an atom's guard the step is `g ? (..) : write` as every step. Where that subtraction is not the whole amount (a `reads` minimum over it, a ternary over a count, a literal's cap) it keeps its own step or chain as
above. With no cap the text is as before 0086 (no name for the subtraction). For `unname.py`: the cap's operand `x` may be that subtraction instead of a name.

## Where the amounts stay written out (question 2231; il-analyst-C3)

A call keeps names only if, in the emitted text, nothing between an `amt__`/`mn__` assignment and the call changes a permission, a field or a variable the amount's text reads:
no method call, `exhale`, `inhale` (the least statement), `fold`/`unfold`/`package`/`apply`, field assignment (at any depth of an `if`), and no assignment of a local the amount reads. Rows, bindings,
case splits, `if`s with none of these and assignments of other locals may stand there. Otherwise **the whole call** takes the base's text: every `amt__` and `mn__` of the call is substituted back
(rows, `t__` bindings, call arguments, the statements after the call), without steps and without caps (items 2 to 4 too, range and array sites included: their `t__<n>` binding stays, with the base's right side),
and the names are not declared. `amt__<n>`/`mn__<n>` numbers can therefore have gaps in a method. Item 5 (no sum term between two globals) applies to every call.
Decided in `emit_full` (`unname_gapped_lends`), where the order is known, so it is per call, not per full expression: in `keep(p) == keep(p)` the first call emitted has names, the second is written out;
the same holds for calls C sequences (`&&`, a comma) whose rows stand before an earlier call, and for a call written first and emitted second.

    amt__1 := mn__2 / 2                       # first call: names
    ...rows of the second call, `perm(..)` written out...
    t__0 := f_keep__1(v_p__0, amt__1)
    t__1 := f_keep__1(v_p__0, ((((perm(v_p__0.v_int) < perm(v_p__0.d_int)) ? .. ) : perm(lvloc(block_of(v_p__0)).lv)) / 2)

Check: `python3 S/tools/between.py DIR...` (every `.vpr` under DIR). For the lint: an inline amount is the base's form; a method may mix both forms.

## For `unname.py` (giving the base's text back)
Order of undoing, per method: (1) inline every `mn__` into its use (substituting the right side, with parentheses as the printer needs); (2) for a cap step `(x < c) ? x : c` with `c` an `amt_<j>`
or `((none < t__m) ? t__m : write)` replace by `x`; (3) strip a step's guard `g ? s : write` to `s`; (4) inline every `amt__<n>` into its rows and the call and drop its assignment and `var`
line; (5) re-insert the dropped sum terms (item 5) or compare with them removed. A `min` written as a step is the base's same `min` inline. A `t__<n>` amount (a range) keeps its assignment.

## More forms
A `reads` cell site with array parts (amount stays `t__<n>`, the chain is `mn__`; the caller's `amt_j` is a step of the chain):

    mn__4 := (mn__3 < amt_0) ? mn__3 : amt_0
    mn__5 := (mn__4 < perm(lvloc(block_of(v_p__0)).lv)) ? mn__4 : perm(lvloc(block_of(v_p__0)).lv)
    mn__6 := (mn__5 < amt_0) ? mn__5 : amt_0                               # the parameter cap (here equal to the caller's own read amount)
    t__1 := mn__6 / 2

A function that holds literals, a parameter cap on top: `t__0 := <m>` (today's binding), `mn__1 := (t__0 < (write / 2)) ? t__0 : (write / 2)`, `mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0`, `amt__1 := mn__2 / 2`.
