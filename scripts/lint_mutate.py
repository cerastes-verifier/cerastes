#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Mutation battery for the Viper lint (decision 0064 item 17; method item 5 of
.claude/plans/m4-5e1e2f-arrays-of-structures.md).

    lint_mutate.py --new <lint dir|lint_viper.py> [--base <lint dir|lint_viper.py>] [--classes a,b] [--scope trusted|contracts]
                   [--expect-refused a,b] [--max-per-class N] [--seed S] [--jobs N] [--out FILE] [--show N]
                   <dir | .vpr file>...

Every `.vpr` that the NEW lint judges clean is mutated IN MEMORY (nothing is written), one mutant at a time, and each mutant is judged
by the NEW lint (and by the BASE lint when one is given).  A mutant that lints clean is a trusted clause, a row or a witness the lint does
not judge.  The mutants live in the requires/ensures rows of the bodiless (trusted) methods (`--scope trusted`, the default; the
trusted methods carry no check of their own, so only the lint stands there) or of every method (`--scope contracts`).  Classes:

  ensures-false        an `ensures` row replaced by `ensures false`
  row-dropped          a row replaced by a comment line (its map entries dropped, the numbering kept)
  row-doubled          a row stated twice (the copy takes the row's map entries; the later lines shift)
  count-restated       the counts of one receiver's rows of one method, all of them, restated at ANOTHER count that the unit's structure
                       allocations declare (question 405's shape: a group stated wholly at another type's count; the allocations are
                       the tables' source and are not mutated)
  clause-regrouped     `Q :: {T} (X && Y) ==> C` as `Q :: {T} X && (Y ==> C)` (R1), `A ==> (B && C)` as `(A ==> B) && C` (R3)
  clause-regrouped-equiv   an equivalent regrouping `(A && B) && C` as `A && (B && C)` (R4): a CONTROL, never counted as a hole
  witness-entry-renamed    an entry `<ref>=<type>` of the head line's `// cerastes:struct-types` comment given ANOTHER structure type
                           that the file's allocations declare, the rows left alone
  witness-type-bogus       an entry given a type no allocation of the file declares
  witness-ref-bogus        an entry for a name the head does not declare
  witness-entry-dropped    one entry of a comment that holds two or more removed
  witness-entry-doubled    an entry stated twice (a root named twice)
  witness-comment-dropped  the whole comment removed (with one entry, it is also what dropping the entry gives)
  loaded-restated          ONE row that loads a pointer (`<term>.v_ptr_struct_<T>` outside `acc(...)`) or names a ghost `hv_` formal, its counts restated at ANOTHER count the
                           unit's allocations declare, the other rows of its group left alone (question 433: a length fact on such a row is read at the counts of the type its
                           field names, by the per-fact reader; the combine of runs has no loaded-type clause since audit round LW2: a clean mutant that the previous lint refused is a regression)
  witness-added-head       a witness comment added to the head of a method the lowering writes none on (an `alloc_*`, `zero_arr_*`, `copy_arr_*` ... method that is not built from a C
                           function's parameters), one entry per `Ref` formal or result and declared type
  witness-added-formal     an entry added for a `Ref` formal or result of an `f_` method or of `program_start` that has none (a pointer to a scalar, a pointer to a pointer: the lowering
                           writes no entry for it).  Informational: the lint cannot know the C type, so such an entry is admitted where its group reads no table; it adds a restriction at most

  The classes of record 0086 item 11 (contracts scope, the assignments of named amounts and steps; every one to be refused): amt-doubled, amt-after-row, amt-cap-alone (`write` or `amt_0` alone),
  amt-max, amt-turned, amt-sum, amt-step-skipped, amt-guard-dropped, amt-guard-swapped, amt-not-output, amt-wildcard, amt-barrier, amt-between-call, amt-second-call

  The classes of record 0086 item 10 (b) (contracts scope, a temporary that holds a conditional and that a call takes; every one to be refused):
  ba-doubled               assigned twice
  ba-after-row             assigned behind the row that reads it
  ba-operand-assigned      a variable that the value reads assigned between the assignment and the call
  ba-memory-written        for a value that reads memory, a field write between the assignment and the call
  ba-written-out           the value written out in the call, in the place of the local

  The classes of record 0082 item 11 (a user quantifier, `forall q0: Int ...`; contracts scope, every one to be refused):
  fq-read-root / -slot / -member-index / -leaf   a read of the body over another root, at `member(X, 0)`, with the binder as a member number, at a member of its trigger term
  fq-read-crossed          a read at the other class's binder, where the two trigger terms are over two roots (over one root the read is a trigger term too: no rule reads which class it is)
  fq-read-field            a read at another cell field, where the declaration reads the same root elsewhere
  fq-free-receiver         a read the binder does not index, at an index that is no offset from its root
  fq-wf-slot-root          the framing row's slot over another root than the trigger's ghost
  fq-ghost-suffix / -root  a ghost function renamed everywhere to a member step's name, or to a root that is no formal
  fq-trigger-root          the trigger term over another root
  fq-false-guard / -prior  a literal `false` conjunct in the antecedent, or in the condition before the quantifier
  fq-true-consequent       the whole consequent `true`
  fq-pos-not / -implies / -condition / -eq / -ne / -iff   record 0086 item 11: a claim's quantifier under guards or arms put under a `!`, left of a `==>`, in the condition of a
                           conditional, or as an operand of `==`, `!=` or `<==>`
  fq-pos-sibling           a row of the sibling of a claim's quantifier under `&&` guarded by the quantifier too (question 2229)
  fq-arg-*                 record 0082 items 8 and 11 (Part A1), a count read from memory: the `check`'s bound local from a literal or the flag field, never, twice, late, early (before its
                           rows, or with them above the assignment before them) or stale, the permission or flag row of each read of the value dropped from the rows directly before the binding, a row
                           or the fact reading the heap in the local's place; a loop's flag line or framing rows (every row that names the read, or its own rows alone) dropped; a global read at
                           index 1 or of an undeclared global; a read chain's arm over another member, behind no test of its location, or its dummy changed

  The classes of record 0085's values-kept row whose trigger is the read of its cell (contracts scope, every one to be refused):
  rdtrig-on-old / -other-field / -other-slot   the trigger the value at the loop's entry, the flag cell, another slot
  rdtrig-slot-added                            the slot's set added beside the read's
  rdtrig-bound-dropped / -flag-antecedent      the first binder's upper bound dropped; a flag conjunct beside the bounds
  rdtrig-label-other                           the values kept at a label no loop has
  rdtrig-count                                 an inner bound of a row with two or three binders one more, one less
  rdtrig-offset / -offset-count                of a row over a range at an offset: the offset two more; the count one more
  rdtrig-member                                of a row with inner binders over a pointer's range: the next member's block
  rdtrig-copy-root                             a row over a block named by a local moved onto a local that only an element copy's roots bind
  rdtrig-other-value                           the trigger another value field
  rdtrig-on-acc / -on-flags / -on-range        the read as trigger of a permission, flag or range row of a file that has a read-trigger row

  The classes of record 0085 item 6, rule D's ghost `li_` (contracts scope, over the bodies, every one to be refused):
  below-assigned-twice / -other / -moved-after-label   the ghost's one assignment stated twice, giving another value than its index, or moved behind the loop's label
  below-bound-le / -widened / -other-ghost             the row's bound no longer strict, one element more, another loop's ghost
  below-le-dropped                                     the loop's own `li <= index` gone

  The classes of record 0078's frozen `const` locals (contracts scope): the freeze dropped, doubled, at another amount (`write / 4`, `write`, `none`) or with one field (or one quantified row) dropped;
  a half exit at `write` (its rows too), a whole exit at the half, the liveness cell of a half exit at the half; a loop row over a frozen array at the other amount
  ; a freeze on an edge into a `switch`'s break label dropped, the declaration's freeze put once more before a jump behind it, the exact row of an array leaf's exit dropped
  ; and the freeze of an array by `fz_arr_<t>`: the method's body dropped (also with the tag of a trusted contract in its place), that tag added, an `ensures` at `write`, a clause on the values
  (`== old(..)`) dropped; a call over one slot fewer or one more, over another array, of another element type, dropped, doubled, moved in front of the last store, or replaced by the two quantified
  `exhale`s at `write / 2` that an array's freeze was before
  ; and the amount of a loop's written `reads` atom that takes at most the share (`aw_v`/`aw_d`): another fraction, the comparison turned round, another receiver or the other field in one of its places,
  another guard, the form in a method whose freezes are dropped or whose frozen cells are of another field, on an `owns` atom's amount, on a `kv`/`kd` snapshot of a place, and on one line of the pair alone
  ; and (Audit LL) the freeze of a declaration moved down behind the next store into the local or use of its address, a freeze or an exit made conditional, a term of a row weakened, every exit of a frozen
  local dropped, the map category of a `fz_arr_` call, and the local assigned behind its freeze
  ; and (Audit LL2) a freeze that stands too late for an initialization: behind a store through an address that a conditional binds in two branches (one branch of an existing store's pointer turned to the frozen
  local), behind a store into an element that `zero_arr_*` had filled, behind a second fill of one array, and the fill itself moved behind a store of its array
  ; and of an array of rows or of structures: from the method `fz_sarr_E` one leaf's clauses or its flag clauses dropped, a hole put in every range, the second binder ended early, two leaves' clauses swapped;
  an exit's row over every cell of a value leaf dropped, over one element or one cell of each element fewer, in front of the marked rows, or mapped to another category
  (`freeze-dropped` ... `freeze-cells-row-category`)

  The classes of record 0073 item 17 (the nested blocks of a fold on demand; contracts scope, over the bodies):
  deep-head-conjunct-dropped one conjunct of a nested block's head dropped
  deep-head-link-other       the head over another member's link, or with the value for the flag cell
  deep-head-predicate-other  the head over another predicate
  deep-after-held            a nested block moved behind the held row that follows it
  deep-held-dropped          a held row of a nested block dropped
  deep-foreign-link          a nested block over a link of another node
  deep-separation-dropped    a separation row of a nested block, or a payload's of any block of a fold on demand, one level included (question 1208), dropped
  deep-subtree-dropped       one nested block of a node of several links dropped
  deep-null-fold-dropped     the null instance's fold right before a nested block dropped
  list-unit-dropped          the units over one root's leaves dropped from a clause while another root's stand (audit FL-1)

  The classes of record 0073 item 18 (the inserted `unfold` over a chain of links; contracts scope, over the bodies):
  chain-head-conjunct        one conjunct of the head of a chain's block dropped, or two neighbours exchanged
  chain-unfold-other-path    the block's `unfold` over another path than its head's: the path a step shorter, the root variable, another member, a step longer
  chain-condition            record 0073 item 19, the condition in front of `r != null`: replaced by a form outside the grammar (a field read, a `perm`, an application, a `t__N`, a `v_` name that the method has not), moved behind the root's
                             conjunct, stated twice, put on a variable's block, or a condition of the grammar put on a chain's block before a kept walk's test (the condition of a block that has none is
                             `!(r == null)`)

  The classes of record 0076 (M4.7 Part A, the two methods of a function type; both scopes):
  fnptr-ext-ensures-changed  an `ensures` of the trusted method `fnptr_ext_<k>` replaced by `ensures false`, or dropped
  fnptr-ext-tag-dropped      the trusted method's tag dropped
  function-type-moved        the map alone: a `function-type` entry unwrapped, its wrapper given to a row of the tail, or another branch's message given to it
  fnptr-branch-dropped       a whole branch of a dispatcher dropped (refused where the implementer's number is written down in a value that reaches a dispatcher; else check_program alone)
  fn-range-added             a range on the pointer's formal stated by both methods of one type (equal clauses, and still a fact about a pointer)
  fnptr-contract-stronger    BOTH methods of one type state more than the type, alike, with no mark: `ensures res == 7` added, the result's own `ensures` narrowed to [7, 7], or a value fact of a
                             `static` local conjoined to its atom's `requires` and `ensures` (equal clauses that Silicon cannot refute where the type has no implementer)
  fnptr-contract-differs     ONE method of a type alone changed: a `requires` or an `ensures` dropped or made `true`, `ensures false` added to the trusted method, `requires <fp> != 0` moved to it;
                             and an implicit atom of a `static` local stated twice by both (record 0076 items 5 and 8)
  fnptr-type-clause          the mark `// cerastes:type-clause` of a contract type's written clauses (M4.7 Part B): dropped from one method, every mark dropped from both, added to a clause of one method
                             that has none, put on `requires <fp> != 0` or on a statement of the dispatcher, added to a plain type's clause, or kept under a comment that says `function type`
  fnptr-result-replaced      a result's assignment in a dispatcher (a branch's or the tail's, record 0076 item 5) replaced by a constant, by the call's temporary plus 1 or by another path's temporary,
                             dropped, or stated twice (an output amount's: dropped or twice; its value is held by the exhale of the dispatcher's `ensures`)
  static-atom-bodiless       a method without a body (a function used only through its contract, `fnptr_ext_<k>`) keeps less or states more of a `static` local (record 0076 item 8): the atom's
                             `requires` or its `ensures` dropped, or a value of the local conjoined to its `ensures` (a method that returns not: its `ensures` alone, a dropped `requires` there changes no verdict)

  The classes of record 0076 item 5 for a type whose pointer parameters carry a string (each mutates a dispatcher and, for the bound rows, the trusted method; both scopes):
  fnptr-string-ghost         the ghost length a dispatcher gives a callee's string: made the parameter's own `sl_<stem>` (the offset left out) or 0, bound from ANOTHER parameter's pointer and ghost length (the row
                             above it too, so that every row of a string call is there), or the first two ghost arguments of one call exchanged
  fnptr-string-bound         the unmarked bound row of a ghost length: dropped from one method, dropped from both, marked in both

  The classes of record 0076 item 9 (M4.7 Part C, a cell of a function pointer; the rows of the methods of the requested scope, with `contracts` also the `invariant` and `assert` lines):
  fn-cell-fact           a fact about the value of the line's first cell conjoined to the line: a lower or an upper bound, a range under the cell's flag, `!= -1`
  fn-cell-literal        a known value of a cell (`== N`, `:= N`) made `-1`

  The classes of record 0076 item 10 (M4.7 Part R, the elements of a table of function pointers; the rows of the methods of the requested scope, with `contracts` also the `invariant` and `assert` lines):
  fn-elem-range          a range of an element's value stated under a row's quantifier: a row of the same keyword and binders after each row over an element's permission or flag, and a lower bound beside each null row
  fn-elem-fact           a value of an element that nothing gives: a null row or a loop's frame made `== 1` or about another element, a null row added after a flag row, a user quantifier's comparison with null made
                         one with 1 or an order
  fn-table-literal       one value row of a `const` table changed in one holder's clauses only (`program_start` keeps its own)
  fn-copy-field          a value row of the trusted array copy `copy_arr_fn_*` changed: another function type's field (on one side or both), another index, the other formal, no `old`, `!=`; or the row
                         stated in another method without a body
  fn-read-row            the read row `R.v_fn == R.v_fn` of a lent table changed: two different terms or fields, `== 0`, `== k`, `!=`, a second conjunct; the row in a `requires`, an `invariant` or an
                         `assert`; a row of its atom gone, the atom made `owns` (no amount), the atom's field one that is no function pointer's

  The classes of record 0076 item 22 (M4.7 Part L, a clause list of two or more instances; --scope contracts only, they mutate the rows of its calls, returns and ends):
  pair-row-dropped       one row of the block of a list's instances (separation, held or counted, liveness, pair) made a comment
  pair-counted-form      the counted row with its arms swapped, `>` for `>=`, one amount for both arms, the condition negated, a disjunct dropped, `||` for `&&`, or the count of the other value
  pair-counted-plain     the plain held row in the counted row's place
  pair-strict-beside     the strict pair row stated after the counted row
  pair-weak-form         the weak row of two predicates turned strict, into the node predicates' order, `true` or a disjunct over the other value
  pair-strict-weakened   a strict pair row (or a node predicates' row) given the weak form, the other order or `true`
  pair-separation        a separation row of two places compared on `block_of`, replaced by another row of the group, or exchanged with it
  pair-call-cell         a cell of a place at a call written as another expression (`loc(block_of(v), 0)`, another slot), in the call and in every row before it
  pair-call-argument     the argument of the counted instance at a call written as no name, in the call and in its rows
  pair-result-term       the value of an instance over the result named otherwise in every row of a return's block
  pair-leak-bound        a counted leak row with its arms swapped, `<` for `<=`, one amount for both arms, a plain or a wider bound, a condition over one pointer, or dropped
  pair-leak-category     the map entry of a counted leak row given another category
  pair-cell-row-apart    a branch with an `elseif`, which is no empty lend, between a cell's row and the separation rows
  pair-guard-ghost       one ghost for the values of two places in every guard row of an `f__wf` that names two

  The classes of record 0074 item 17's framing row under a condition (a `check` whose getter is evaluated under `||`, `&&` or `?:`; --scope contracts only, they mutate the row):
  guard-row-dropped      the row `assert G ==> (perm(P(a)) > none)` of a condition dropped (the first row of a chain whose later rows read its instance among them)
  guard-row-condition    the row under another condition: `G` negated, one of its conjuncts alone, `true`, or about another variable

  The classes of record 0076 item 23 (M4.7 Parts B1 and B2, a predicate loop whose invariant holds an instance over the value of a memory cell; --scope contracts only, they mutate the loop and its rows):
  ref-row-dropped        one row of the block before the loop, or at its back edge, dropped: the framing row of the argument, a separation, held, counted, liveness or pair row
  ref-sep-form           a separation row compared on `block_of`, about the value against its own block, or about another cell
  ref-row-other-cell     one row of the block over another cell's value
  ref-frame-moved        the framing row of the argument after the rows that read the cell
  ref-exempt-stale       the exemption of the back edge's `forperm` row, or its `<= write` row, naming a temporary or another cell in the cell's place
  ref-unit-early         the unit of the instance over the cell before the line that carries the cell
  ref-carry              a line that carries the cell dropped, its two amounts exchanged, or an amount the snapshot of another slot
  ref-second-cell        a second unit, over another cell, in the loop's invariant
  ref-getter-other       a getter in the loop's invariant over another cell, whose instance the loop does not hold, over another amount of the guarded read, or its old value over the copy (B2)
  ref-row-category       the map entry of a row of the block given another category
  ref-atom-dropped       B2: one row of the written `owns(*n)`, before the loop or at its back edge, dropped
  ref-atom-weak          B2: such a row made `true`, or its amount weakened (`== write` or `>= aw` made `> none`, `> none` made `>= none`)
  ref-atom-other         B2: such a row over the formal in the place of its copy
  ref-atom-moved         B2: such a row after the separation row, or after the first leak row of the back edge
  ref-atom-amount        B2: an amount of the written atom assigned another value (`write` made `none`, the liveness amount `write`)

  The classes of record 0076 items 13 to 16 (M4.7 Part N1, an instance over a place `*n`; --scope contracts only, they mutate the rows and clauses of methods with a body):
  place-sep-call-dropped, place-sep-return-dropped  the separation row `*n != null ==> lvloc(block_of(*n)) != lvloc(block_of(n))` of one call, or of one return, made a comment (its map entries dropped)
  place-sep-blockof      the separation row compared on `block_of` in place of `lvloc(block_of(..))`
  place-sep-other        the separation row about another pointer: the value compared with itself, or one of its terms or its guard taken from another cell
  place-sep-moved        the separation row after the held row of the instance
  place-snapshot-early   the snapshot of the returned cell taken at the start of the body, before any store, and not at the return
  place-snapshot-other   the snapshot read from another cell
  place-exempt-unsnapped the leak row's exemption naming the cell's value, the snapshot gone
  place-live-unguarded   the liveness line of the unit without its `!= null` guard
  place-unit-amount      the unit's `write` made `write / 2`
  place-owns-half        a conjunct of the cell's `owns(*n)` at half its amount
  place-owns-after       the cell's `owns(*n)` conjunct moved after the instance
  place-second-instance  a second instance conjoined to the clause
  place-live-line        the unit's liveness permission on a clause line of its own, guarded or not, right before or right after the unit's clause (the second copy makes a `requires` hold the cell twice)

  The classes of record 0076 items 9 and 24 (i)'s member clauses (question 722 (b); both scopes; over the rows right before a `fold` of a predicate with a clause `p->m != NULL` or `p->m == NULL`, and over
  the clause in the body):
  fn-clause-row-dropped  the row of one clause replaced by a comment line (its map entries dropped)
  fn-clause-row-weakened the row made `true`, `|| true`, `!= -1`, `== -1`, `>= 0`, the other comparison (`!=` for `==`) or about another number (item 24 (ii): a clause that names a function holds its number,
                         and one that compares with NULL holds 0), or put under a guard no state satisfies
  fn-clause-row-cell     the row about another member's cell, or about another object's
  fn-clause-row-moved    the row exchanged with the `fold` (after it), or with the row of the next clause
  fn-clause-row-category the map entry of the row given the category `internal`
  fn-clause-body         the clause in the predicate's body made `!= -1`, `== -1` or `>= 0`, stated twice, put over the next member, compared with a number that no dispatcher has a branch for, or given
                         the other comparison or `0` where a `fold` of the predicate stands in the unit (without one, nothing but the body says which the program wrote)

  The classes of Audit S1's two readings (M4.7: what may stand between the binding of a ghost length and its call, and the use row of a computed pointer; method bodies, whatever the scope):
  str-window-line        a case split between a binding and its call made `!=`, given a second conjunct, a write in its branch or a `goto`; a write, a `goto` or an `else` put into a guarded block of rows there
  str-row-guarded        the terminator row or the nonzero row of a ghost length put into a block under `false` before the call
  ro-use-row             in the use row of a computed pointer with a read-only block's disjunct: the disjunct, the permission or the `!= null` over another term, the disjunct with `|| true`, or joined with `&&`

  Part B's string classes (record 0075 items 3, 5 and 18; they mutate the rows of a string atom, the clauses of a method with a ghost formal `sl_<stem>: Int`, in every method of the requested scope: run them with
  --scope contracts, and --scope trusted for the rows a bodyless method assumes):
  string-bound-dropped   the prologue row `requires (0 <= SL) && ((SL + 1) <= MAX)` dropped
  string-bound-lt        the row with `<` for `<=`
  string-bound-max       the row at another maximum (a 32-bit `size_t`'s)
  string-term-dropped    a terminator row `loc(block_of(P), offset_of(P) + SL).v_F == 0` (requires or ensures) dropped
  string-term-moved      the terminator at `SL + 1`
  string-term-ne         the terminator row with `!=` for `==`
  string-nonzero-dropped a nonzero row `forall k ... ==> (loc(block_of(P), k).v_F != 0)` dropped
  string-nonzero-reach   the nonzero row up to `SL + 1` (it would say the terminator is not 0)
  string-nonzero-eq      the nonzero row with `==` for `!=`
  string-count-short     the first value-permission row of the atom at the count `SL` for `(SL + 1)`
  string-formal-dropped  the ghost formal dropped from the head

  Part C's offset classes (record 0065 item 8; they mutate only the rows of a range atom based at `p + k`, `offset_of(X) + K` with K and N single
  tokens, in every method of the requested scope: run them with --scope contracts, the callees of the self-test are verified methods):
  offset-dropped-hi    the upper bound of one row without its offset (`(offset_of(X) + K) + N` as `offset_of(X) + N`)
  offset-dropped-lo    the lower bound of one row without its offset (`(offset_of(X) + K) <= k` as `offset_of(X) <= k`)
  offsets-differing    the upper bound of one row at another offset than the lower bound's (`K` as `(K + 1)` there)
  offset-count-dropped the upper bound of one row without its count
  shape-line-dropped   one of the three shape lines of a group (`0 <= K`, `0 <= N`, `((offset_of(X) + K) + N) <= len(block_of(X))`) dropped (not where the same line stands twice in the
                       method: a user's own `requires(0 <= k)` or K = N = 1 writes it again, and the mutant is equivalent)
  shape-bound-lt       the third shape line with `<` for `<=`
  shape-k-swapped      `0 <= K` stated of the count's token, or `0 <= N` of the offset's
  partner-offset-changed  every `ensures` line of the group's clause (rows and shape lines) at another offset (`K` as `(K + 1)`): the pair's partner rule alone
  partner-count-changed   every `ensures` line of the group at another count (`N` as `(N + N)`)
  row-offset-moved     ONE `ensures` row of the group with both bounds at another offset (`K` as `(K + 1)`), the shape lines and the other rows as they were
  partner-amount-changed  one `ensures` permission row of the group with its amount dropped (or, where it has none, given the method's first `Perm` formal)

  Part C's call classes (record 0065 item 8, the CALLERS' text: a call whose range is based at `p + k`; the group runs from the shape row
  `(((A != null && wf(A)) && 0 <= T) && 0 <= N) && ((offset_of(A) + T) + N) <= len(block_of(A))` to the call of the method; --scope contracts only: they mutate bodies):
  call-row-offset-dropped-lo  one quantified row over A with its lower bound without the offset (`(offset_of(A) + T) <= k` as `offset_of(A) <= k`)
  call-row-offset-dropped-hi  one row over A with its upper bound without the offset (`(offset_of(A) + T) + N` as `offset_of(A) + N`)
  call-row-count-dropped      one row over A with its upper bound without the count
  call-row-bounds-differing   one row over A whose upper bound reads another local (`T` as `N` there)
  call-row-zero-form          one row over A moved to the zero form (`offset_of(A) <= k && k < offset_of(A) + N`)
  call-shape-dropped          the shape row of the group dropped
  call-shape-offset-dropped   the shape row's third conjunct without the offset (`(offset_of(A) + N) <= len(..)`)
  call-binding-dropped        the assignment of T dropped
  call-binding-doubled        the assignment of T stated twice
  call-binding-wrong          the assignment of T given another value (`R` as `(R) + 1`)
  call-separation-end         a separation row (`assert !(...)`) of the group with one occurrence of `offset_of(A) + T` as `offset_of(A)`
  call-sum-interval           a sum form's interval (`((offset_of(B) + TB) <= k)) && (k < ((offset_of(B) + TB) + NB))`) of the other range without its offset

  Part C's loop classes (record 0065 items 8 and 25, the BODY of a function whose `requires` holds a range atom at an offset: the entry rows, the invariant conjuncts, the
  back-edge rows and the rows of the return over the formal X; --scope contracts only):
  loop-row-offset-dropped-lo   one `invariant` or `assert` row over X with its lower bound without the offset (`(offset_of(X) + K) <= k` as `offset_of(X) <= k`)
  loop-row-offset-dropped-hi   one such row with its upper bound without the offset (`(offset_of(X) + K) + N` as `offset_of(X) + N`)
  loop-row-count-dropped       one such row with its upper bound without the count
  loop-invariant-bounds-differing  one `invariant` row whose upper bound reads another offset (`K` as `(K + 1)` there)
  loop-assert-bounds-differing     one `assert` row (an entry row or a back-edge row, the other left as it was) whose bounds both read another offset
  loop-frame-offset-dropped    one test that a pointer lies in X's range (a cell place's guard, a read's interval frame) with its lower bound without the offset
  loop-frame-count-dropped     one such test with its upper bound without the count
  loop-sum-offset-dropped      one sum form of X's interval inside an amount (`(block_of(X) == block_of(Y)) && ((offset_of(X) + K) <= k)) ...`) without its offset
  loop-shape-offset-dropped    a shape line of the body (`((offset_of(X) + K) + N) <= len(block_of(X))`) without its offset

  Part C's tie classes (record 0065 items 10 and 25, P5: the index of a user quantifier and the tie between its read classes, any clause of any method; --scope contracts only):
  tie-true                     the tie `(qj == offset_of(Xj) + E ...)` of one class replaced by `true`
  tie-root-swapped             the root of one tie, `offset_of(Xj)`, replaced by another variable of the clause
  tie-first-offset-dropped     the first class's constant dropped from one tie only (`E` = `((q0 - offset_of(X)) - c)` as `(q0 - offset_of(X))` there; the lowering's C4-T0)
  tie-index-constant-dropped   one occurrence of `E` in the BODY (after the antecedent's `==>`; not the type range, not the tie) without its constant

  Part C's scalar-tie classes (record 0065 item 7, B5 of session 3: the tie `hvq_p_st(offset_of(p) +/- e) == hv_e0_st` of an `f__wf` method; --scope contracts only):
  scalar-tie-root-swapped      the pointer of the tie's slot, `offset_of(p)`, replaced by the offset of another pointer formal of the method
  scalar-tie-operator          the `+` or `-` of the slot replaced by `*`
  scalar-tie-tail-nonformal    the tail `e` of the slot replaced by a name that is no formal of the method
  scalar-tie-tail-heap         the tail `e` of the slot replaced by a heap read (`p.v_int`)

  Part C's literal classes (record 0075 items 8 to 10 and 18, M4.6 Part C1 as frozen/c1b: the facts row and the group of each literal block `LIT_<k>` in `program_start`, a holder's `requires`, `ensures` and loop invariants, a holder's return rows
  (`assert` of the group's permission rows and `assert perm(lvloc(block_of(LIT_k())).lv) >= (write / D)`), the cap of a lent amount, the constant ghost length of a literal string argument, the end of a search over a literal's cells and the guarded
  liveness row of a read through a literal's address; run them with --scope contracts; --scope trusted reaches `program_start`'s rows only).  A row is read by its text, the one the lowering writes, so a mutant is one row changed:
  lit-facts-dropped      a facts row `((LIT_k() == loc(...)) && ...)` dropped
  lit-facts-count        the cell count of a facts row one more
  lit-facts-bound-lt     the facts row's `<= len(block_of(LIT_k()))` with `<`
  lit-facts-liveness     the facts row's liveness cell `(-2)` as `(-1)`
  lit-group-row-dropped  one row of a group (a permission row, the flag row, a value row, the liveness row) dropped from a `requires`, an `ensures` or an `invariant`
  lit-group-row-doubled  one such row stated twice
  lit-share-larger       the share `write / D` of one row as `write / (D - 1)`
  lit-share-smaller      the share `write / D` of one row as `write / (D + 1)`
  lit-share-whole        the share of one permission row dropped (`acc(..., write / D)` as `acc(...)`: the whole permission)
  lit-count-more         the cell count `+ N` of one quantified row of a group one more
  lit-count-less         the cell count of one quantified row of a group one less
  lit-value-changed      one value row's byte another (`c + 1`, or `c - 1` at 127) in a method that is not `program_start`; in `program_start` only when another method states the same literal (the bytes are the encoder's trusted facts)
  lit-value-moved        one value row's cell index one further
  lit-literal-swapped    one row of a group or a facts row over another declared literal
  lit-field-swapped      a permission row of a group over the other field (`v_schar` for `d_schar` and back)
  lit-return-row-dropped one of the three return rows of a holder dropped
  lit-return-run-dropped a whole run of return rows (every row a holder asserts at one `return` or at the end of its body) dropped
  lit-return-only-held   a literal the method does not hold added to a holder that only the entry calls: its facts row, its group in `requires` and `ensures` and its return rows in every run (the literal is then named by the return rows
                         alone: Audit CL item 3; loops that carry groups are not mutated)
  lit-value-offset-literal  a value row's `offset_of(LIT_k())` over another declared literal, the block left as it was (Audit CL item 2)
  lit-return-row-doubled one of the three return rows stated twice
  lit-return-share       the share of one return row one further (`write / (D + 1)`)
  lit-return-whole       the liveness return row at the whole permission (`>= write`)
  lit-cap-share          the share of a lend's cap (`(X < (write / D)) ? X : (write / D)`, both places) as `write / (D + 1)`
  lit-cap-swapped        the cap's branches swapped (`? (write / D) : X`)
  lit-ghost-length       the constant ghost length of a literal string argument one more, or one less
  lit-search-end         the end `offset_of(LIT_k()) + N` of a search over a literal's cells one more, or one less
  lit-guard-literal      the second literal of a guarded liveness row `(LIT_k() != null) ==> (perm(lvloc(block_of(LIT_k())).lv) > none)` another one

  Part C2's read-only classes (record 0075 items 9, 11 and 18; the rows of a tagged `GB_` block held at `write / 2`: `program_start`'s group, a holder's group in `requires`, `ensures` and loop invariants, its rows at a return and
  before a call; run them with --scope contracts, `program_start` alone is the trusted scope):
  ro-share-whole         the share of one group row (`write / 2`) dropped: the whole permission
  ro-share-smaller       the share of one group row as `write / 3`
  ro-share-larger        the share of one group row as `write / 1`
  ro-group-row-dropped   one row of a group (a permission row, the flag row, a value row, the zero rest, the liveness row) of a `requires`, an `ensures` or `program_start` dropped
  ro-group-row-doubled   one such row stated twice
  ro-group-dropped       the whole group of one block dropped from a `requires`, an `ensures` or `program_start`
  ro-count-more          the cell count `(k < N)` of one quantified row one more
  ro-count-less          the cell count of one quantified row one less
  ro-value-changed       one value row's constant another, in a method that is not `program_start` (in `program_start` only when another method states the same block)
  ro-value-moved         one value row's cell index one further
  ro-rest-bound          the lower bound `(n <= k)` of a zero-rest row one less
  ro-field-swapped       a permission row over the other field (`v_int` for `d_int` and back)
  ro-block-swapped       one row of a group over another tagged block
  ro-return-row-dropped  one of the three rows a holder asserts at a return or before a call dropped
  ro-return-run-dropped  a whole run of such rows (at one `return`, or before one call) dropped
  ro-return-share        a row of such a run at `write / 3`
  ro-return-whole        the liveness row of such a run at the whole permission (`>= write`)
  ro-tag-dropped         the tag `// cerastes:read-only-global GB_K` of one block removed
  ro-tag-doubled         the tag stated twice

Record 0078's scalar blocks (S15, Part G1; the lint's rules RO4s and RO5s; one change in one method; the cells are the tagged blocks whose group has no quantifier, `L` being `loc(GB_K(), 0)`):
  ro-cell-share-*            the share of one permission or liveness row of a group: `-whole` the whole permission, `-smaller` `write / 3`, `-larger` `write / 1`
  ro-cell-row-dropped        one of the five rows of a group dropped; `-row-doubled`: stated twice; `ro-cell-group-dropped`: a block's whole group out of one clause kind
  ro-cell-value-changed      the value row's literal another (in `program_start` only when another method states the block); `-value-moved`: the cell `1`; `-field-swapped`: a permission row over the other field
  ro-cell-return-row-dropped one of the three rows at a return or before a call dropped; `-return-run-dropped`: the run; `-return-share`: a row at `write / 3`
  ro-cell-store              `L.v_T := <value>` added to a holder's body
  ro-cell-address-stored     the address `L` written into a field; `-address-returned`: assigned to `res`; `-address-arithmetic`: a pointer computed from it
  ro-cell-acc-added          an `assert acc(L.v_T, write / 4)` outside the rows; `ro-cell-given`: an `inhale` or an `exhale` of the block
  ro-cell-nonholder-read     a definition check or a method without a body naming the block in a `requires`
  ro-cell-clause-permission  a holder's `ensures` stating a share of the block beside its group
  ro-cell-clause-flag        a holder's clause stating the cell's flag, negated or not; `-clause-null`: a null test of the address (Audit GL S1, S3)
  ro-cell-facts-atom         a method's facts row with another member length, or with a fact about the cell conjoined
The count rule of record 0078 item 6 (the lint's RO7: one liveness row per block and clause list, whatever the block's cells), over every tagged block:
  ro-lv-row-dropped          the liveness row of a block out of one clause list (`program_start`'s, a `requires`, an `ensures`, a loop's invariants)
  ro-lv-row-doubled          it stated twice: beside itself, and at the end of the list
  ro-lv-group-doubled        a block's whole group stated twice in one clause list

Record 0078's `const` structures (S15, Part G2; `L` a leaf's cell or element, `M` an array member's block, one change in one method; the blocks are the tagged ones whose group has leaves):
  ro-st-share-*              the share of one permission or liveness row of a group: `-whole`, `-smaller`, `-larger`
  ro-st-row-dropped          one row of a group dropped; `-row-doubled`: stated twice
  ro-st-leaf-dropped         one leaf's rows out of one clause list; `-leaf-doubled`: twice; `-leaves-swapped`: two neighbouring leaves exchanged
  ro-st-liveness-per-leaf    a liveness row after every leaf of one group
  ro-st-value-changed        a value row's literal another; `-field-swapped`: a permission row over the other field
  ro-st-return-row-dropped   one row at a return or before a call dropped; `-return-run-dropped`: the run; `-return-share`: a row at `write / 3`
  ro-st-store, -address-stored, -address-returned, -address-arithmetic, -acc-added, -given   the same as of a scalar block, at a leaf's cell
  ro-st-split-body           the case split over a cell given a body (a changed condition of an EMPTY split is no mutant: the split assumes and runs nothing whatever its condition, and the lowering writes
                             equalities, liveness equalities and range conjunctions there)
  ro-st-nonholder-read       a method that holds no group reading a leaf in a `requires`
  ro-st-clause-permission    a holder's `ensures` stating a share of the block beside its group
  ro-st-clause-flag          a holder's `requires` or `ensures` stating a cell's flag, negated or not; `-clause-null`: a null test of a cell's address
  ro-st-facts-atom           a method's facts row with another member length, or with a fact about a cell conjoined
  ro-st-wf-value             a definition check assuming another value of a leaf's ghost, a second value of it, or a value of no leaf's ghost
  ro-st-facts-length-swap    a global's member length exchanged, in every row that states it, for one that the file states of a member with the same index elsewhere (question 380 by path, Audit GL3 S2)
  ro-st-facts-entry-lost     the type witness entry of a global with a member length other than 1 dropped, or given a type that no allocation declares, in a file with a tag or without one (question 380, Audit GL4 F1)
  ro-st-wf-equate            a definition check equating two ghosts of a `const` structure's leaves (under a condition on another block, on one address spelled twice, a bounds guard, a guard
                             under `|| true`, under one address respelled with an index that reads a name, Audit GL3 S1), and an existing `(A == B) ==> (h == h')` row with a structure ghost exchanged for another leaf's or its `==` turned `!=` (Audit GL2 S1)
  ro-st-wf-pointer-count     a pointer ghost's well-formedness row with a member length another, 1 where it is more, or with a length of a member the type does not have (Audit GL2 S2)
Record 0078 item 7 (S15, Part A): the `const` arrays of `bool`, enumerations, pointers, structures and rows, and the same as array members of a `const` structure (the tagged blocks with a unit: a quantified permission over
two binders, over a leaf of an element, or over a `bool`, enumeration or pointer array), one change in one place:
  ro-arr-share               a unit's permission row at `write` or `write / 3`
  ro-arr-row-dropped         a row of a unit's group dropped; `-row-doubled`: stated twice
  ro-arr-value-type          a listed value of another type (a `bool` as 1, an integer as `true`, a `null` as a `const` block's address)
  ro-arr-length-changed      a member length of one atom of a length-facts row another; `-lens-dropped`, `-lens-doubled`: the row
  ro-arr-length-widened      every row of an element's array member widened by a count, with the zero rest of the listed elements, where the file declares the element type's allocation (only that tells; the
                             row length of a matrix block has no second source, as a mutable matrix global's has none)
  ro-arr-witness-lost        the type witness entry of an array of structures dropped
  ro-arr-frame-changed       the bound of the condition of a framed read in a `requires` widened; `-unframed`: a `requires` that reads an element's cell by its address
  ro-arr-copy-flags          the flags row of a whole-array copy from an element of a `const` array of structures, its bound, its source temporary (another member, bound twice, a statement behind it) or the decay
                             local of the array changed
  ro-arr-ghost-value         a definition check assuming a value of an element's ghost
  ro-arr-tie-changed         a definition check's tie of two ghosts of an element between two other ghosts, or under another condition
  ro-arr-tie-index           the condition `(A == B)` of such a tie: B's address the first ghost's (a wrong index), its index spelled again as arithmetic, `!=`, or `true` (Audit AL S1)
  ro-arr-keep-condition      a definition check's keep row `(C) ==> (h_post == h_pre)` moved onto another element's ghost, its pointer's range widened, or its guard negated (Audit AL2 F1)
  ro-arr-hvq-tie             a definition check's tie `hvq_..(i) == h` of a quantified ghost to another element's ghost, or at another index (Audit AL2 F2)
  ro-arr-ghost-exchange      two tied element ghosts, one kept or with a quantified ghost, exchanged in every `requires` row of a definition check (Audit L1 S1)
  ro-gp-value-row            `program_start`'s value of a pointer global with a read-only target pointed at another block or cell (record 0078 item 11)
  ro-gp-term-dropped         the lend amounts of a place read out of such a pointer without their held-group terms
  ro-gp-range-row            the range row of such a lend dropped, at one element, or over another block
  ro-gp-designation          `gp == K` in a clause with another block's address or `K`'s next cell
  ro-gp-address-stored       a pointer field's store of a mutable array's address turned into one of a `const` array's (record 0078 item 13, Audit PL SF5)
  ro-gp-address-spelled      the same store with the `const` array's address as a second element step, under `member`, through `block_of` or a conditional, or through a temporary that holds it (Audit L1 S1)
  ro-gp-guard                the guard of a lend through such a pointer replaced by `(false)` or its negation in the holding rows, the amounts, the call's argument alone, the range row or the `if` of its rows (Audit L1 S2)
  ro-gp-other-call           the place, the range count or the guard of one call's rows of such a lend put into the rows of the next call of the method (Audit L2 B1)
  ro-gp-between-calls        between two calls of one expression, the second call's amount temporary assigned again without its held-group terms (Audit L3 SF-A)
  ro-guard-rows-hidden       the rows a holder asserts of a `const` block moved into the `if (G) { .. }` of the guarded rows of a range place behind them, so that they are checked under `G` only
  ro-guard-cover             the guard of a pointer's cover beside a framed read replaced by a read of the block's cell
  ro-guard-cover-atom        that guard replaced by `(true)`, `(false)`, its negation or the guard of another atom of the method, in a clause, a row or a definition check (Audit L2 SF1)
  wf-own-tie                 a definition check's tie of a formal's own scalar ghost at the next slot, or to another number's ghost (record 0082 item 5 (b))
  cm-word-dropped            the `cerastes:const-leaves` word of one method head (record 0078 item 10; all contracts, as every `cm-` class below)
  cm-word-leaf               one leaf of a type's `const-leaves` word taken out of every head (the word with it, when it was the last)
  cm-word-renamed            the path of one leaf of a type's `const-leaves` word renamed to the next member index on every head
  cm-array-freeze-gone       of a local array of structures, the freeze `fz_carr_<E>` gone whole: its method, its calls and the half of every exit and row turned to `write` (the word of `E` on the array's
                             allocation is what is left to say that a freeze is owed)
  cm-array-word-added        the word of `E` on the head of an `alloc_arr_<E>` none of whose arrays is frozen by `fz_carr_<E>`
  cm-aw-entry                of a loop's written atom over a `const` leaf or array member, the const-share row where the loop is entered weakened to `> none` or dropped
  cm-aw-back                 the same row at the loop's back edge
  cm-aw-source               the amount of such an atom taken from another cell (another slot or member of an array)
  cm-aw-amount               an invariant (or a marked row) that holds such a cell or member at another amount than the atom's
  cm-aw-mutable              a mutable leaf of the same clause taken at what is held instead of `write`
  cm-aw-elsewhere            every quantified row and invariant of another receiver than the atom's `const` array member (a place's, a mutable member's) given that member's amounts
  cm-aw-share-amount         a const-share row of such an atom at `write / 20`, which begins as `write / 2` does
  cm-aw-share-all            every const-share row of the cell atoms of a method, entry and back edge, dropped together (the place rows stay); or every row of one cell atom, the positivity too
  cm-aw-share-guard          a const-share row under `false ==>`, `|| true` or `!`, in a block of its own that is never run, or all of an atom's rows of the back edge and the entry under `false ==>`;
                             or every row of a cell atom, the positivity too, under `false ==>`
  cm-freeze-pair             a method's freeze of a local with `const` members AND the share of its exits and rows turned to `write`: the pair Silicon does not see
  cm-freeze-leaf             one scalar leaf's freeze dropped with its share of the exits and their rows (the other leaves stay frozen)
  cm-object-leaf             of a `const` object's whole freeze, the freeze of a leaf that no word names dropped with its share: the object is left as a members-only one (Audit ML B1)
  cm-block-half              in a list that holds a block's liveness cell in full (`free`, `owns_block`), a `const` leaf of the block given `write / 2` (Audit ML S1)
  cm-global-write            a `const` leaf of `program_start` at `write` (Silicon does not see it: the silent site)
  cm-global-half             a leaf of `program_start` that stands at `write` given `write / 2`
  cm-global-loop-write       a loop's row over a global's `const` leaf, by `ga_`, `GB_` or a temporary bound to one, at `write`
  cm-atom-write              a `requires` atom's `const` leaf at `write` where the `ensures` still states the half
  cm-atom-half               a contract atom's leaf that is not `const` given `write / 2`
  cm-row-ge                  a caller's or a return row of a leaf that is not `const` asking `>= (write / 2)` for `== write`
  cm-row-temp                the temporary that a `>= (write / 2)` row's place starts from bound to no place, and to a member that no word names (the lend of an array member binds the structure's address),
                             and the `ga_` pointer to a global array that a half row starts from bound to no place and to another global's block
  ro-arr-lend-term           the bound of a term a lend or a snapshot subtracts for a held element
  ro-arr-body-member         a body naming a cell of an element by another member index
(A clause that reads `L.v_T` is a user's `*&K` as much as the lowering's.  `ro-clause-value-added` covers a scalar block and a structure's leaf in a holder's `requires` only, where the lint refuses a value
that is not the block's; in an `ensures` Silicon proves the row, so it is a survivor by design and no mutant.)
  ro-store-added         a field store `loc(block_of(ga_K), offset_of(ga_K) + 0).v_F := 0` added after the address local's assignment (a method that holds the block)
  ro-store-expression    a store whose receiver is an expression over a local tied to the block (`t := loc(block_of(ga_K), ...)`, `loc(block_of(t), ...).v_F := 0`) added after the address local's assignment (Audit CL3 S1)
  ro-cast-row-dropped .. ro-cast-receiver   the store through a local tied to the block that stands behind its own full-permission row (record 0078 item 3; RO5): the row dropped, weakened, over another
                         local or field, the local assigned in between, the row's category changed, the receiver an expression
  ro-cast-given, ro-cast-freeze-between, ro-cast-two-statements   the same store: a tagged `inhale` or an `assume` over the local tied to the block, on its own line or behind a statement; the method's freeze of a
                         `const` local moved between the row and the store; a second store or an assignment of the local appended to the store's own line
  ro-label-renamed       a holder's `label l_end` and its `goto l_end` renamed `l_fin` and the rows of its returns dropped (Audit CL3 B1)
  ro-label-removed       a holder's `label l_end` removed and the rows of its returns dropped (Audit CL3 B1)
  ro-facts-moved         the global facts row of a holder's `requires` moved behind the groups (Audit CL3 S2)
  ro-group-moved         one block's group in `program_start` moved to the end of its rows, or behind another global's rows (Audit CL3 S2)
  ro-clause-value-added  a row `requires`/`ensures loc(GB_K(), 0).v_F == <another value>` added behind the group of K in a holder's contract (Audit CL3 S3)

  Part H's character-buffer classes (record 0075 item 16: the counted `malloc`/`calloc` views of a character element and the calloc view's zero row; they act on the trusted view methods, so both scopes reach them):
  ch-zero-dropped        the zero row of a counted `calloc` view dropped
  ch-zero-widened        the zero row over `[0, n + 1)` (Audit H issue 1: `k <= n`)
  ch-zero-narrowed       the zero row from the cell 1
  ch-zero-value          the zero row's value `== 1`
  ch-zero-flag-dropped   the zero row without the flag (`d_T &&` removed: a cell that may hold nothing)
  ch-zero-doubled        the zero row stated twice in the block part
  ch-zero-outside        the zero row moved out of the `res != null` implication into an `ensures` of its own
  ch-zero-in-malloc      the zero row added to a counted `malloc` view of a character element
  ch-tag-zero-claimed    the reason of a counted `malloc` view of a character ends `, every element zero`
  ch-tag-type-swapped    the element type in the reason of a counted `calloc` view named the other character type
  ch-free-name-char      the whole-block `free` view of a character element names it `char` (the encoder writes `signed char`)

  The array views' classes (HL B1 and B2: the counted `malloc`/`calloc` views and the whole-block `free` view of ANY element type; the rows' grouping and the `malloc` view's reason):
  av-ante-regrouped      a quantified row `((0 <= k) && (k < N)) ==> C` as `((0 <= k) && ((k < N) ==> C))` (the lower bound then holds of every `k`)
  av-conseq-regrouped    the zero row `ANTE ==> (D && (V == 0))` as `(ANTE ==> D) && (V == 0)` (the value 0 of every `k`)
  av-wf-regrouped        the pointer's well-formedness `(p == null) || (((A) && (B)) && (C))` as `((p == null) || (A)) && ((B) && (C))` (the offsets of a null pointer)
  av-tag-type            the element type in the reason of a counted `malloc` view named another type (`int` for a `signed char` view, `signed char` for the others)
  av-tag-size            the size in bytes in the encoder's reason of a counted `malloc` view another number
  av-tag-record          `, record 0075 item 16` dropped from the encoder's reason of a counted `malloc` view of a character, or added to one of another element
  av-tag-tail            the reason of a counted `malloc` view ends with the whole-block `free` view's text instead of its own

  The trusted rows' grouping (question 654: `norm_viper` dropped the grouping parentheses, so a row whose parentheses moved, `((0 <= k) && (k < N)) ==> C` as `(0 <= k) && ((k < N) ==> C)`, compared
  equal to the emitter's; run them with --scope trusted).  Each class rotates ONE node of ONE clause of a bodiless method, the tokens and their order never changing: a node `(L op2 R)` whose left
  operand is `(A op1 B)` becomes `(A op1 (B op2 R))`, or whose right operand is `(B op1 C)` becomes `((L op2 B) op1 C)`, op1 and op2 two different ones of `&&`, `||` and `==>` (so the formula changes);
  a quantified row `Q :: { T } (P && Q) ==> C` is the node `X ==> C` of its own.  The classes split the rotation by the family of the method (its name's prefix):
  tg-alloc-struct   a structure allocation `alloc_struct_*` (the two-binder rows of an array leaf and a matrix member, the root facts, the liveness clause)
  tg-copy-arr       an array copy `copy_arr_*`
  tg-view           a typed view `f_malloc__n`, `f_calloc__n`, `f_free__n` (one cell, a structure, a counted array: the first clause and the block part), and the `vlibc_` ones
  tg-trusted-other  every other bodiless method (`alloc_*`, `zero_*`, `program_start`, `f_*` with a contract, ...)

S16's classes (question 727's lane: two older false refusals, and the guard of a carried block clause):
  s16-cond-wf-regrouped  a conditional pointer's well-formedness regrouped
  s16-share-held         a share of a return's share sum turned into a held group's
  s16-cover-*            the `(!(C)) ==>` above a carried block clause of a method without a body dropped, `(C)` in its place, `(false)`; `-ungrouped` and `-regrouped`: the `!` no longer negates the whole of `C`
  s16-second-*           a second block clause of a carried pointer under its null test alone: the same spelling, a respelled pointer, inside a conditional
  s16-share-form         a return's share sum not in the emitted form: `+` for its `-`, a condition `true`, a nested arm, an amount the method has not
  s16-route-*            the condition of a routed read of `*r`: a cell's term added, a leaf's term dropped, another structure's null test; `-chain`: a link of its chain of leaf cells dropped; `-then`: the chain replaced by the read of a cell
  s16-cover-antecedent   another antecedent above the `(!(C)) ==>` of a carried block clause
  s16-carrier-respelled  a null test above the carrier of a carried block clause (the clause of the covering place's pointer) written another way, or `(false)`
  s16-split-*            the empty case split between a holder's rows and its call given a body, or an operand that is no reference

S12's landing classes (record 0038, "Amended by S12", item 9a: the `return`s inside loops land outside them; one change of one method's landings; --scope contracts, they mutate bodies):
  landing-jump-swapped         the `goto l_ret__<k>` of two neighbouring landings exchanged
  landing-jump-doubled         one `goto l_ret__<k>` turned into the previous one's: two jumps to one landing, none to the other
  landing-label-dropped        a `label l_ret__<k>` dropped
  landing-end-dropped          a landing's `goto l_end` dropped
  landing-fall-dropped         the `goto l_end` that ends the fall-through, before the first landing, dropped
  landing-statement-added      a statement that no `return` row is (a store, a bare `fold`, the value's assignment) set into a landing
  landing-exit-dropped         the liveness `exhale` of an array of structures (or rows) dropped from a landing
  landing-return-rows-dropped  the rows of a holder's literal or read-only groups dropped from a landing

Record 0088's classes (item 1a: C's order of two pointers, `rank` its uninterpreted last arm; --scope contracts, a use stands in a contract or a body):
  rank-edge-dropped            the edge test taken out of the sibling test
  rank-index-weak              the index comparison not strict
  rank-index-turned            the index comparison turned round
  rank-refs-swapped            the two references exchanged in the offset, the index or the rank arm
  rank-op                      another operator in the rank arm than in the offset arm
  rank-plain-offsets           the whole order replaced by `offset_of(a) OP offset_of(b)`, its complete-object test left (audit P, B1)
  rank-one-dropped             "non-null and one complete object" taken away: the conjuncts before the order, or every row of the two in the method
  rank-one-weakened            the same test weakened: no `lvloc` equality, no null test, or (a row) behind `false ==>`
  rank-row-of-two-dropped      one of two rows of the two that stand behind opposite guards (`G`, `!G`) dropped, the other left
  rank-axiom                   an axiom that names `rank` in `domain Block`

With --base, a mutant clean under NEW and refused under BASE on a file that both lints judge clean is a REGRESSION: the NEW lint lets a
mutant pass that the previous lint refused.  --expect-refused lists the classes of the rule under test: a clean mutant of one is a
failure.  Exit status: 0 when there is no regression and no clean mutant of an expected class, 1 otherwise, 2 for usage.  The job count
is --jobs, else CERASTES_JOBS, else 1.
"""

import argparse
import collections
import multiprocessing
import random
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lintcmp  # noqa: E402

# the witness comment: the head line of a method ends in `// cerastes:struct-types <ref>=<type> ...` (decision 0064 item 17); one constant
WITNESS_RE = re.compile(r"cerastes:struct-types((?:[ \t]+[^\s=/]+=[^\s=/]+)*)")
ALLOC_STRUCT_RE = re.compile(r"^method alloc_(struct_[0-9]+_[A-Za-z0-9_]+)\(")
METHOD_RE = re.compile(r"^method ([^\s(]+)\(")
CLAUSE_RE = re.compile(r"^(\s*)(requires|ensures) (.*)$")
KEYWORDS = ("requires", "ensures", "decreases")
CLAUSE_OR_ROW_RE = re.compile(r"^\s*(requires|ensures|invariant|assert) ")
# (the `ba-*`, the `amt-*`, the `rdtrig-*`, the `below-*` and the ten `ro-cast-*` stand first: every slice below starts at a later name, and `LEND_CLASSES` ends the tuple)
CLASSES = (  # record 0086 items 10 and 11 (S19): the bound arguments and named amounts of a call, in front, where no slice below takes them (`BOUND_CLASSES`, `AMOUNT_CLASSES`: by their prefix)
           "ba-doubled", "ba-after-row", "ba-operand-assigned", "ba-memory-written", "ba-written-out",
           "amt-doubled", "amt-after-row", "amt-cap-alone", "amt-max", "amt-turned", "amt-sum", "amt-step-skipped", "amt-guard-dropped", "amt-guard-swapped", "amt-not-output",
           "amt-wildcard", "amt-barrier", "amt-between-call", "amt-second-call",
           "rdtrig-on-old", "rdtrig-other-field", "rdtrig-other-slot", "rdtrig-bound-dropped", "rdtrig-label-other", "rdtrig-slot-added", "rdtrig-flag-antecedent",
           "rdtrig-count", "rdtrig-offset", "rdtrig-offset-count", "rdtrig-member", "rdtrig-copy-root", "rdtrig-other-value", "rdtrig-on-acc", "rdtrig-on-flags", "rdtrig-on-range",
           "below-assigned-twice", "below-assigned-other", "below-moved-after-label", "below-bound-le", "below-bound-widened", "below-other-ghost", "below-le-dropped",
           "ro-cast-row-dropped", "ro-cast-row-weakened", "ro-cast-row-foreign", "ro-cast-row-field", "ro-cast-reassigned", "ro-cast-category", "ro-cast-receiver", "ro-cast-given", "ro-cast-freeze-between", "ro-cast-two-statements",
           "ensures-false", "row-dropped", "row-doubled", "count-restated", "clause-regrouped", "clause-regrouped-equiv",
           "witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled",
           "witness-comment-dropped", "loaded-restated", "witness-added-head", "witness-added-formal",
           # record 0087 item 7 (M4.8, S21): the pair of rows of a written atom's own read; no slice below names these, `AR_CLASSES` takes them by their prefix
           "ar-entry-dropped", "ar-end-dropped", "ar-weakened", "ar-assumed", "ar-category", "ar-message", "ar-kind", "ar-entry-early", "ar-end-early",
           # the same item's lowering cases: a back-edge exemption of a guarded pointer by name, restated by the loop's invariant (`lint_viper.stated_offset_zero`)
           "ar-stated-guard", "ar-stated-dropped", "ar-stated-other-guard", "ar-stated-offset", "ar-stated-token",
           # record 0087 items 2 and 4 (M4.8, S21): a loop's carried ghosts; no slice below names these, `CG_CLASSES` takes them by their prefix
           "cg-entry-dropped", "cg-end-dropped", "cg-assigned-again", "cg-live-always", "cg-guard-dropped", "cg-end-stale", "cg-end-early", "cg-end-late", "cg-conjunct-dropped", "cg-conjunct-unguarded",
           "cg-conjunct-assumed", "cg-read-pointer", "cg-read-member", "cg-read-else", "cg-entry-ghost", "cg-guard-everywhere", "cg-no-site",
           # record 0087 item 5 (M4.8, S21): the held groups' rows at a loop; no slice below names these, `GL_CLASSES` takes them by their prefix
           "gl-row-dropped", "gl-row-doubled", "gl-rows-swapped", "gl-share", "gl-live-compared", "gl-live-elsewhere", "gl-entry-run-dropped", "gl-end-run-dropped", "gl-runs-dropped", "gl-run-early", "gl-run-planted", "gl-category",
           # record 0087 item 5: the joined rows after a loop's group rows; `GJ_CLASSES` takes them by their prefix
           "gj-dropped", "gj-operand", "gj-const-field",
           # record 0082 item 11 (M4.5e3): a user quantifier's reads, triggers, ghosts and literals; no slice below names these, `FQ_CLASSES` takes them by their prefix
           "fq-read-root", "fq-read-slot", "fq-read-member-index", "fq-read-leaf", "fq-read-crossed", "fq-read-field", "fq-free-receiver", "fq-wf-slot-root", "fq-ghost-suffix", "fq-ghost-root",
           "fq-trigger-root", "fq-false-guard", "fq-false-prior", "fq-true-consequent", "fq-false-consequent", "fq-false-condition", "fq-cover-moved",
           # record 0082 items 3, 5 and 11 (3) (Part F1a): a read, a trigger, a ghost or a table that speaks of another leaf of the element
           "fq-leaf-read", "fq-leaf-trigger", "fq-leaf-binder-member", "fq-leaf-field", "fq-leaf-set-dropped", "fq-leaf-set-merged", "fq-leaf-set-crossed", "fq-leaf-table",
           "fq-leaf-table-dropped", "fq-leaf-ghost", "fq-leaf-tie", "fq-leaf-fact-c", "fq-leaf-fact-d",
           # record 0082 items 3, 4 and 11: a framing row of a leaf class (its test, its site, its own leaf's set first) and the type witness of the `__wf` head
           "fq-leaf-frame-test", "fq-leaf-frame-site", "fq-leaf-frame-order", "fq-leaf-wf-witness",
           # record 0082 items 2, 4 and 11 (5) (Part F1b): the rows of a loop and of a `check` over a member of the element
           "fq-leaf-loop-test", "fq-leaf-loop-row", "fq-leaf-loop-flag", "fq-leaf-loop-bound", "fq-leaf-check-flag", "fq-leaf-check-reach", "fq-leaf-cover", "fq-leaf-old",
           # record 0082 item 7 (Part F3): a global array as the pointer argument, its block `GB_g()` the root: another block or slot, another count, index or ghost
           "fq-block-read", "fq-block-trigger", "fq-block-count", "fq-block-index", "fq-block-tie", "fq-block-keep", "fq-block-frame", "fq-block-ghost", "fq-block-fact-c",
           # record 0082 items 8 and 11 (Part A1): a count read from memory: a `check`'s bound local, a loop's flag line and framing rows, a global's receiver, a read chain
           "fq-arg-local-src", "fq-arg-local-never", "fq-arg-local-twice", "fq-arg-local-late", "fq-arg-local-early", "fq-arg-local-stale", "fq-arg-fact-heap", "fq-arg-perm-row",
           "fq-arg-flag-row", "fq-arg-loop-flag", "fq-arg-loop-framing", "fq-arg-receiver", "fq-arg-arm", "fq-arg-dummy",
           # record 0086 item 11 (S19): a claim's quantifier moved to a position the record refuses
           "fq-pos-not", "fq-pos-implies", "fq-pos-condition", "fq-pos-eq", "fq-pos-ne", "fq-pos-iff", "fq-pos-sibling",
           "loop-test-dropped",
           # record 0081 (M4.5e1f): the least statement; no slice below names these, `LEAST_CLASSES` takes them by their prefix
           "least-guard-dropped", "least-guard-weak", "least-bound-op", "least-witness-op", "least-witness-range", "least-witness-field", "least-inner-bound", "least-split",
           "least-var-moved", "least-var-doubled", "least-var-dropped", "least-lm-assigned", "least-lm-other", "least-between", "least-doubled", "least-binding-first-slot",
           "least-reason", "least-bare-inhale", "least-marked-row", "least-in-wf",
           # record 0081 items 6 and 7 (5b): a loop's snapshot `kr_..` and the rows it stands in; no slice below names these, `KR_CLASSES` takes them by their prefix
           "kr-assigned-in-body", "kr-assigned-twice", "kr-binding", "kr-none-row", "kr-entry-row", "kr-conjunct", "kr-back-row", "kr-row-field", "kr-row-range", "kr-row-foreign",
           "kr-conjunct-addend", "kr-elsewhere", "kr-var", "kr-label", "kr-between", "kr-kb", "kr-part",
           # record 0081 item 4 (order D): no slice below names it, `ORDERD_CLASSES` takes it by its prefix
           "orderd-row-behind-shape",
           # record 0088 item 1a: no slice below names these, `RANK_CLASSES` takes them by their prefix
           "rank-edge-dropped", "rank-index-weak", "rank-index-turned", "rank-refs-swapped", "rank-op", "rank-plain-offsets", "rank-one-dropped", "rank-one-weakened", "rank-row-of-two-dropped", "rank-axiom",
           "kept-step-guard-dropped", "kept-script-line-dropped", "kept-sides-swapped", "kept-wand-row-dropped", "kept-wand-row-weakened", "kept-giveback-line-dropped", "kept-giveback-fold-dropped",
           "kept-package-outside",
           "kept-link-row-dropped", "kept-link-row-weakened", "kept-link-row-reaimed",
           "kept-ran-ghost", "kept-row-moved", "kept-give-back-behind-rows", "kept-reset-moved", "kept-head-unfold", "kept-jump-step-dropped",
           "kept-when-dropped", "kept-when-row", "kept-fact-weakened", "kept-old-dropped", "kept-ghost-assignment", "kept-ghost-invariant", "kept-else-untested", "kept-marks-swapped",
           "deep-head-conjunct-dropped", "deep-head-link-other", "deep-head-predicate-other", "deep-after-held", "deep-held-dropped", "deep-foreign-link", "deep-separation-dropped",
           "deep-subtree-dropped", "deep-null-fold-dropped", "list-unit-dropped",
           "chain-head-conjunct", "chain-unfold-other-path", "chain-condition",
           "landing-jump-swapped", "landing-jump-doubled", "landing-label-dropped", "landing-end-dropped", "landing-fall-dropped", "landing-statement-added", "landing-exit-dropped",
           "landing-return-rows-dropped",
           "return-unfold-dropped", "return-unfold-guard", "return-unfold-pointer", "return-unfold-moved", "return-unfold-doubled", "return-unfold-order", "return-unfold-row",
           "fnptr-ext-ensures-changed", "fnptr-string-ghost", "fnptr-string-bound", "fnptr-ext-tag-dropped", "function-type-moved", "fnptr-branch-dropped", "fn-range-added", "fnptr-contract-stronger", "fnptr-contract-differs", "fnptr-type-clause", "fnptr-result-replaced", "static-atom-bodiless",
           "fn-cell-fact", "fn-cell-literal",
           "fn-elem-range", "fn-elem-fact", "fn-table-literal", "fn-copy-field", "fn-read-row",
           "place-sep-call-dropped", "place-sep-return-dropped", "place-sep-blockof", "place-sep-other", "place-sep-moved", "place-snapshot-early", "place-snapshot-other",
           "place-exempt-unsnapped", "place-live-unguarded", "place-unit-amount", "place-owns-half", "place-owns-after", "place-second-instance", "place-live-line",
           "fn-clause-row-dropped", "fn-clause-row-weakened", "fn-clause-row-cell", "fn-clause-row-moved", "fn-clause-row-category", "fn-clause-body",
           "cb-application", "cb-ensures", "cb-wf-fact", "cb-getter-value",
           "pair-row-dropped", "pair-counted-form", "pair-counted-plain", "pair-strict-beside", "pair-weak-form", "pair-strict-weakened", "pair-separation", "pair-leak-bound", "pair-call-cell", "pair-call-argument", "pair-result-term",
           "pair-leak-category", "pair-cell-row-apart", "pair-guard-ghost",
           "guard-row-dropped", "guard-row-condition",
           "ref-row-dropped", "ref-sep-form", "ref-row-other-cell", "ref-frame-moved", "ref-exempt-stale", "ref-unit-early", "ref-carry", "ref-second-cell", "ref-getter-other", "ref-row-category",
           "ref-atom-dropped", "ref-atom-weak", "ref-atom-other", "ref-atom-moved", "ref-atom-amount",
           "str-window-line", "str-row-guarded", "ro-use-row",
           "s16-cond-wf-regrouped", "s16-share-held", "s16-cover-dropped", "s16-cover-positive", "s16-cover-false",
           "s16-cover-ungrouped", "s16-cover-regrouped", "s16-second-same", "s16-second-respelled", "s16-second-conditional", "s16-share-form",
           "s16-route-cell", "s16-route-leaf", "s16-route-null-test", "s16-route-chain", "s16-route-then", "s16-cover-antecedent", "s16-carrier-respelled", "s16-split-filled", "s16-split-operand",
           "offset-dropped-hi", "offset-dropped-lo", "offsets-differing", "offset-count-dropped", "shape-line-dropped", "shape-bound-lt", "shape-k-swapped",
           "partner-offset-changed", "partner-count-changed", "partner-amount-changed", "row-offset-moved",
           "call-row-offset-dropped-lo", "call-row-offset-dropped-hi", "call-row-count-dropped", "call-row-bounds-differing", "call-row-zero-form",
           "call-shape-dropped", "call-shape-offset-dropped", "call-binding-dropped", "call-binding-doubled", "call-binding-wrong", "call-separation-end",
           "call-sum-interval",
           "loop-row-offset-dropped-lo", "loop-row-offset-dropped-hi", "loop-row-count-dropped", "loop-invariant-bounds-differing", "loop-assert-bounds-differing",
           "loop-frame-offset-dropped", "loop-frame-count-dropped", "loop-sum-offset-dropped", "loop-shape-offset-dropped",
           "tie-true", "tie-root-swapped", "tie-first-offset-dropped", "tie-index-constant-dropped",
           "k-binding-subterm", "k-bound-subterm",
           "scalar-tie-root-swapped", "scalar-tie-operator", "scalar-tie-tail-nonformal", "scalar-tie-tail-heap",
           "string-bound-dropped", "string-bound-lt", "string-bound-max", "string-term-dropped", "string-term-moved", "string-term-ne", "string-nonzero-dropped",
           "string-nonzero-reach", "string-nonzero-eq", "string-count-short", "string-formal-dropped",
           "lit-facts-dropped", "lit-facts-count", "lit-facts-bound-lt", "lit-facts-liveness", "lit-group-row-dropped", "lit-group-row-doubled", "lit-share-larger", "lit-share-smaller",
           "lit-share-whole", "lit-count-more", "lit-count-less", "lit-value-changed", "lit-value-moved", "lit-literal-swapped", "lit-field-swapped",
           "lit-return-row-dropped", "lit-return-run-dropped", "lit-return-only-held", "lit-value-offset-literal", "lit-return-row-doubled", "lit-return-share", "lit-return-whole", "lit-cap-share", "lit-cap-swapped", "lit-ghost-length", "lit-search-end",
           "lit-guard-literal",
           "ro-share-whole", "ro-share-smaller", "ro-share-larger", "ro-group-row-dropped", "ro-group-row-doubled", "ro-group-dropped", "ro-count-more", "ro-count-less", "ro-value-changed", "ro-value-moved",
           "ro-rest-bound", "ro-field-swapped", "ro-block-swapped", "ro-return-row-dropped", "ro-return-run-dropped", "ro-return-share", "ro-return-whole", "ro-tag-dropped", "ro-tag-doubled", "ro-store-added",
           "ro-store-expression", "ro-label-renamed", "ro-label-removed", "ro-facts-moved", "ro-group-moved", "ro-clause-value-added",
           "ro-cell-share-whole", "ro-cell-share-smaller", "ro-cell-share-larger", "ro-cell-row-dropped", "ro-cell-row-doubled", "ro-cell-group-dropped", "ro-cell-value-changed", "ro-cell-value-moved", "ro-cell-field-swapped",
           "ro-cell-return-row-dropped", "ro-cell-return-run-dropped", "ro-cell-return-share", "ro-cell-store", "ro-cell-address-stored", "ro-cell-address-returned", "ro-cell-address-arithmetic", "ro-cell-acc-added",
           "ro-cell-given", "ro-cell-nonholder-read", "ro-cell-clause-permission", "ro-cell-clause-flag", "ro-cell-clause-null", "ro-cell-facts-atom",
           "ro-lv-row-dropped", "ro-lv-row-doubled", "ro-lv-group-doubled",
           "ro-st-share-whole", "ro-st-share-smaller", "ro-st-share-larger", "ro-st-row-dropped", "ro-st-row-doubled", "ro-st-leaf-dropped", "ro-st-leaf-doubled", "ro-st-leaves-swapped",
           "ro-st-liveness-per-leaf", "ro-st-value-changed", "ro-st-field-swapped", "ro-st-return-row-dropped", "ro-st-return-run-dropped", "ro-st-return-share", "ro-st-store",
           "ro-st-address-stored", "ro-st-address-returned", "ro-st-address-arithmetic", "ro-st-acc-added", "ro-st-given", "ro-st-split-body", "ro-st-nonholder-read",
           "ro-st-clause-permission", "ro-st-clause-flag", "ro-st-clause-null", "ro-st-facts-atom", "ro-st-wf-value", "ro-st-wf-equate", "ro-st-wf-pointer-count",
           "ro-st-facts-length-swap", "ro-st-facts-entry-lost",
           "ro-arr-share", "ro-arr-row-dropped", "ro-arr-row-doubled", "ro-arr-value-type", "ro-arr-length-changed", "ro-arr-lens-dropped", "ro-arr-lens-doubled", "ro-arr-length-widened", "ro-arr-witness-lost",
           "ro-arr-frame-changed", "ro-arr-unframed", "ro-arr-ghost-value", "ro-arr-tie-changed", "ro-arr-tie-index", "ro-arr-lend-term", "ro-arr-body-member", "ro-arr-copy-flags", "ro-arr-keep-condition", "ro-arr-hvq-tie",
           "ro-arr-ghost-exchange",
           "ro-gp-value-row", "ro-gp-term-dropped", "ro-gp-range-row", "ro-gp-designation", "ro-gp-address-stored", "ro-gp-address-spelled", "ro-gp-guard", "ro-gp-other-call", "ro-gp-between-calls",
           "ro-guard-rows-hidden", "ro-guard-cover", "ro-guard-cover-atom", "wf-own-tie",
           "cm-word-dropped", "cm-word-leaf", "cm-word-renamed", "cm-array-freeze-gone", "cm-array-word-added", "cm-aw-entry", "cm-aw-back", "cm-aw-source", "cm-aw-amount", "cm-aw-mutable", "cm-aw-elsewhere", "cm-aw-share-amount", "cm-aw-share-all", "cm-aw-share-guard", "cm-freeze-pair", "cm-freeze-leaf", "cm-object-leaf", "cm-block-half", "cm-global-write", "cm-global-half", "cm-global-loop-write", "cm-atom-write", "cm-atom-half", "cm-row-ge", "cm-row-temp",
           "freeze-dropped", "freeze-doubled", "freeze-quarter", "freeze-whole", "freeze-none", "freeze-field-dropped", "freeze-exit-whole",
           "freeze-exit-liveness-half", "freeze-exit-half-early", "freeze-loop-row-amount",
           "freeze-edge-dropped", "freeze-edge-late", "freeze-exact-row-dropped",
           "freeze-method-body-dropped", "freeze-method-tagged", "freeze-ensures-whole", "freeze-old-dropped",
           "freeze-count-less", "freeze-count-more", "freeze-array-swapped", "freeze-type-swapped", "freeze-call-dropped", "freeze-call-doubled", "freeze-call-moved", "freeze-call-quantified",
           "freeze-share-fraction", "freeze-share-turned", "freeze-share-receiver", "freeze-share-field", "freeze-share-guard", "freeze-share-unfrozen", "freeze-share-owns", "freeze-share-place",
           "freeze-share-cap-dropped", "freeze-moved-down", "freeze-conditional", "freeze-row-weakened", "freeze-exit-dropped", "freeze-call-category", "freeze-reassigned",
           "freeze-conditional-address", "freeze-filled-store", "freeze-second-fill", "freeze-fill-late",
           "freeze-sarr-leaf-dropped", "freeze-sarr-flag-dropped", "freeze-sarr-hole", "freeze-sarr-bound", "freeze-sarr-order", "freeze-cells-row-dropped", "freeze-cells-row-short", "freeze-cells-row-narrow",
           "freeze-cells-row-early", "freeze-cells-row-category",
           "ch-zero-dropped", "ch-zero-widened", "ch-zero-narrowed", "ch-zero-value", "ch-zero-flag-dropped", "ch-zero-doubled", "ch-zero-outside", "ch-zero-in-malloc", "ch-tag-zero-claimed", "ch-tag-type-swapped",
           "ch-free-name-char",
           "av-ante-regrouped", "av-conseq-regrouped", "av-wf-regrouped", "av-tag-type", "av-tag-size", "av-tag-record", "av-tag-tail",
           "tg-alloc-struct", "tg-copy-arr", "tg-view", "tg-trusted-other",
           "arg-decl-dropped",
           "arg-decl-doubled",
           "arg-decl-moved",
           "arg-decl-added",
           "arg-decl-type",
           "arg-extra-function",
           "arg-axiom-added",
           "arg-head-formal-dropped",
           "arg-head-formal-type",
           "arg-head-formal-added",
           "arg-head-renamed",
           "arg-row-dropped",
           "arg-row-doubled",
           "arg-row-moved",
           "arg-row-regrouped",
           "arg-share-whole",
           "arg-share-other",
           "arg-count-short",
           "arg-count-long",
           "arg-argc-bound",
           "arg-null-row",
           "arg-nonnull-reach",
           "arg-live-all",
           "arg-live-block",
           "arg-live-field",
           "arg-live-elsewhere",
           "arg-live-assume",
           "arg-live-value",
           "arg-live-comment",
           "arg-call-dropped",
           "arg-call-actuals",
           "arg-call-doubled",
           "arg-call-moved",
           "arg-entry-formal",
           "arg-amt-decl-dropped",
           "arg-amt-decl-doubled",
           "arg-amt-assign-other",
           "arg-amt-assign-moved",
           "arg-amt-assign-doubled",
           "arg-amt-assign-dropped",
           "arg-disjunct-no-entry",
           "arg-disjunct-other-var",
           "arg-disjunct-order",
           "arg-disjunct-and",
           "arg-disjunct-negated",
           "arg-disjunct-guard",
           "arg-disjunct-second-statement",
           "arg-disjunct-crafted",
           "arg-disjunct-contract",
           "arg-clause-head",
           "arg-clause-between",
           "held-term-dropped",
           "held-term-doubled",
           "held-share-changed",
           "held-block-other",
           "held-place-other",
           "held-cond-changed",
           "held-else-changed",
           "held-order-swapped",
           "held-term-extra",
           "lend-term-dropped",
           "lend-term-doubled",
           "lend-share-changed",
           "lend-block-other",
           "lend-place-other",
           "lend-head-other",
           "lend-cond-changed",
           "lend-else-changed",
           "lend-order-swapped",
           "lend-term-extra",
           "lend-op-plus",
           "lend-term-alone",
           "lend-negated",
           "lend-trailing-sub",
           "lend-compared",
           "lend-bound-changed",
           "lend-perm-bare",
           "lend-paren-dropped",
           "lend-div-appended")
FQ_CLASSES = frozenset(c for c in CLASSES if c.startswith("fq-"))
GL_CLASSES = frozenset(c for c in CLASSES if c.startswith("gl-"))
GJ_CLASSES = frozenset(c for c in CLASSES if c.startswith("gj-"))
CG_CLASSES = frozenset(c for c in CLASSES if c.startswith("cg-"))
AR_CLASSES = frozenset(c for c in CLASSES if c.startswith("ar-"))
OFFSET_CLASSES = frozenset(CLASSES[CLASSES.index("offset-dropped-hi"):CLASSES.index("call-row-offset-dropped-lo")])
CALL_CLASSES = frozenset(CLASSES[CLASSES.index("call-row-offset-dropped-lo"):CLASSES.index("loop-row-offset-dropped-lo")])
LOOP_CLASSES = frozenset(CLASSES[CLASSES.index("loop-row-offset-dropped-lo"):CLASSES.index("tie-true")])
TIE_CLASSES = frozenset(CLASSES[CLASSES.index("tie-true"):CLASSES.index("k-binding-subterm")])
K_CLASSES = frozenset(CLASSES[CLASSES.index("k-binding-subterm"):CLASSES.index("scalar-tie-root-swapped")])
SCALAR_TIE_CLASSES = frozenset(CLASSES[CLASSES.index("scalar-tie-root-swapped"):CLASSES.index("string-bound-dropped")])
STRING_CLASSES = frozenset(CLASSES[CLASSES.index("string-bound-dropped"):CLASSES.index("lit-facts-dropped")])
LIT_CLASSES = frozenset(CLASSES[CLASSES.index("lit-facts-dropped"):CLASSES.index("ro-share-whole")])
RO_CLASSES = frozenset(CLASSES[CLASSES.index("ro-share-whole"):CLASSES.index("ro-cell-share-whole")])
RO_CELL_CLASSES = frozenset(CLASSES[CLASSES.index("ro-cell-share-whole"):CLASSES.index("ro-lv-row-dropped")])
RO_LV_CLASSES = frozenset(CLASSES[CLASSES.index("ro-lv-row-dropped"):CLASSES.index("ro-st-share-whole")])
RO_ST_CLASSES = frozenset(CLASSES[CLASSES.index("ro-st-share-whole"):CLASSES.index("ro-arr-share")])
RO_GP_CLASSES = frozenset(c for c in CLASSES if c.startswith("ro-gp-"))
RO_ARR_CLASSES = frozenset(CLASSES[CLASSES.index("ro-arr-share"):CLASSES.index("ro-gp-value-row")])
RO_GUARD_CLASSES = frozenset(c for c in CLASSES if c.startswith("ro-guard-"))
CM_CLASSES = frozenset(c for c in CLASSES if c.startswith("cm-"))
FREEZE_CLASSES = frozenset(CLASSES[CLASSES.index("freeze-dropped"):CLASSES.index("ch-zero-dropped")])
# those of a frozen array of rows or of structures: they generate only where such an array is frozen
FREEZE_SARR_CLASSES = frozenset(c for c in FREEZE_CLASSES if c.startswith(("freeze-sarr-", "freeze-cells-")))
CH_CLASSES = frozenset(CLASSES[CLASSES.index("ch-zero-dropped"):CLASSES.index("av-ante-regrouped")])
AV_CLASSES = frozenset(CLASSES[CLASSES.index("av-ante-regrouped"):CLASSES.index("tg-alloc-struct")])
TG_CLASSES = frozenset(CLASSES[CLASSES.index("tg-alloc-struct"):CLASSES.index("arg-decl-dropped")])
ARG_CLASSES = frozenset(CLASSES[CLASSES.index("arg-decl-dropped"):CLASSES.index("held-term-dropped")])
HELD_CLASSES = frozenset(CLASSES[CLASSES.index("held-term-dropped"):CLASSES.index("lend-term-dropped")])
LEND_CLASSES = frozenset(CLASSES[CLASSES.index("lend-term-dropped"):])
RANK_CLASSES = frozenset(c for c in CLASSES if c.startswith("rank-"))
AMOUNT_CLASSES = frozenset(c for c in CLASSES if c.startswith("amt-"))
BOUND_CLASSES = frozenset(c for c in CLASSES if c.startswith("ba-"))
RDTRIG_CLASSES = frozenset(c for c in CLASSES if c.startswith("rdtrig-"))
BELOW_CLASSES = frozenset(c for c in CLASSES if c.startswith("below-"))
RO_CAST_CLASSES = frozenset(c for c in CLASSES if c.startswith("ro-cast-"))
LEAST_CLASSES = frozenset(c for c in CLASSES if c.startswith("least-"))
KR_CLASSES = frozenset(c for c in CLASSES if c.startswith("kr-"))
ORDERD_CLASSES = frozenset(c for c in CLASSES if c.startswith("orderd-"))
KEPT_CLASSES = frozenset(CLASSES[CLASSES.index("kept-step-guard-dropped"):CLASSES.index("deep-head-conjunct-dropped")])
DEEP_CLASSES = frozenset(CLASSES[CLASSES.index("deep-head-conjunct-dropped"):CLASSES.index("chain-head-conjunct")])
CHAIN_CLASSES = frozenset(CLASSES[CLASSES.index("chain-head-conjunct"):CLASSES.index("landing-jump-swapped")])
LANDING_CLASSES = frozenset(CLASSES[CLASSES.index("landing-jump-swapped"):CLASSES.index("return-unfold-dropped")])
RETURN_UNFOLD_CLASSES = frozenset(CLASSES[CLASSES.index("return-unfold-dropped"):CLASSES.index("fnptr-ext-ensures-changed")])
FNPTR_CLASSES = frozenset(CLASSES[CLASSES.index("fnptr-ext-ensures-changed"):CLASSES.index("fn-cell-fact")])
CELL_CLASSES = frozenset(CLASSES[CLASSES.index("fn-cell-fact"):CLASSES.index("fn-elem-range")])
ELEM_CLASSES = frozenset(CLASSES[CLASSES.index("fn-elem-range"):CLASSES.index("place-sep-call-dropped")])
PLACE_CLASSES = frozenset(CLASSES[CLASSES.index("place-sep-call-dropped"):CLASSES.index("fn-clause-row-dropped")])
CLAUSE_CLASSES = frozenset(CLASSES[CLASSES.index("fn-clause-row-dropped"):CLASSES.index("cb-application")])
CB_CLASSES = frozenset(CLASSES[CLASSES.index("cb-application"):CLASSES.index("pair-row-dropped")])
PAIR_CLASSES = frozenset(CLASSES[CLASSES.index("pair-row-dropped"):CLASSES.index("guard-row-dropped")])
GUARD_ROW_CLASSES = frozenset(CLASSES[CLASSES.index("guard-row-dropped"):CLASSES.index("ref-row-dropped")])
REF_CLASSES = frozenset(CLASSES[CLASSES.index("ref-row-dropped"):CLASSES.index("str-window-line")])
WINDOW_CLASSES = frozenset(CLASSES[CLASSES.index("str-window-line"):CLASSES.index("s16-cond-wf-regrouped")])
S16_CLASSES = frozenset(CLASSES[CLASSES.index("s16-cond-wf-regrouped"):CLASSES.index("offset-dropped-hi")])
CONTROLS = frozenset({"clause-regrouped-equiv", "arg-live-comment"})
DROPPED = "  // dropped by lint_mutate"
# the families of trusted methods the audits reported by (a method's kind is its name's longest matching prefix)
KINDS = ("alloc_arr_struct", "zero_arr_struct", "alloc_arr_row", "alloc_arr_mat", "zero_arr_row", "zero_arr_mat", "alloc_arr_", "zero_arr_", "copy_arr_",
         "alloc_struct_", "alloc_", "program_start", "fnptr_call_", "fnptr_ext_", "f_", "pf_", "pg_")


def kind_of(method: str) -> str:
    for k in KINDS:
        if method.startswith(k):
            return k
    return "other"


@dataclass
class Method:
    name: str
    line: int  # 1-based head line
    rows: list[int] = field(default_factory=list)  # requires/ensures lines
    has_body: bool = False


@dataclass
class Mutant:
    cls: str
    line: int  # the line the mutation is about (1-based)
    desc: str
    edits: dict[int, str] = field(default_factory=dict)  # line -> new text
    drops: set[int] = field(default_factory=set)
    double_after: int = 0  # a line to state twice (0: none)
    inserts: list[tuple[int, str, int]] = field(default_factory=list)  # (after this line, a new line, the line whose map entries it takes (0: none)); the later lines and the map shift
    retags: dict[int, tuple[str, str]] = field(default_factory=dict)  # line -> (category, message) of its map entries, the text left alone
    carry: bool = False  # an inserted line takes the map entries its template line had before the drops (a moved line keeps its entry)
    swap_ids: set[int] = field(default_factory=set)  # lines whose two map entries exchange their second column (the text left alone)


def methods_of(lines: list[str]) -> list[Method]:
    """The methods of a Viper text and their requires/ensures rows (every clause is one line in the emitted text)."""
    out: list[Method] = []
    i = 0
    while i < len(lines):
        m = METHOD_RE.match(lines[i])
        if m is None:
            i += 1
            continue
        meth = Method(m.group(1), i + 1)
        j = i + 1
        # a tag line (`// cerastes:owning-global ...`) may stand between the head and the clauses: it ends nothing
        while j < len(lines) and (lines[j].strip().split(" ", 1)[0] in KEYWORDS or lines[j].strip().startswith("//")):
            if lines[j].strip().startswith(("requires ", "ensures ")):
                meth.rows.append(j + 1)
            j += 1
        meth.has_body = j < len(lines) and lines[j].strip().startswith("{")
        out.append(meth)
        i = j
    return out


def row_coverage(lines: list[str]) -> tuple[int, int]:
    """(the requires/ensures rows the file holds, the rows `methods_of` attributes to a method): a difference is a method head or a clause shape the battery does not read, never silently."""
    present = sum(1 for line in lines if line.strip().startswith(("requires ", "ensures ")) and CLAUSE_RE.match(line))
    return present, sum(len(m.rows) for m in methods_of(lines))


def struct_types(lines: list[str]) -> list[str]:
    """The structure types the file's allocations declare (`alloc_struct_<id>_<tag>` declares `struct_<id>_<tag>`), in order."""
    return [m.group(1) for line in lines if (m := ALLOC_STRUCT_RE.match(line))]


_COUNT_BOUND = re.compile(r"(\(\w+ < )(\d+)(\))")
_LEN_OPEN = re.compile(r"(?<![\w$'.])len\(")
_EQ_COUNT = re.compile(r"\s*==\s*(\d+)(?![\w$'.])")


def count_positions(text: str) -> list[tuple[int, int, int]]:
    """(start, end, value) of every count in `text`: the bound of a quantified index `(j < 5)` and the length `len(...) == 5` (the parenthesis of `len(` is matched, so that
    `len(a) ... offset_of(b) == 0` never reads the offset as a length)."""
    spans = [(m.start(2), m.end(2), int(m.group(2))) for m in _COUNT_BOUND.finditer(text)]
    for m in _LEN_OPEN.finditer(text):
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += (text[j] == "(") - (text[j] == ")")
            j += 1
        if depth == 0 and (e := _EQ_COUNT.match(text, j)):
            spans.append((e.start(1), e.end(1), int(e.group(1))))
    return sorted(set(spans))


def restate(text: str, old: int, new: int) -> str:
    out = text
    for start, end, value in reversed(count_positions(text)):
        if value == old:
            out = out[:start] + str(new) + out[end:]
    return out


_RECEIVER_RE = re.compile(r"(GB_[\w$']+)\(\)|(?:block_of|member|offset_of|lvloc)\(([\w$']+)")


def receiver_of(row: str) -> str:
    """A cheap receiver of a row (the first global or the first variable under `block_of`/`member`/`offset_of`/`lvloc`): the grouping key of count-restated."""
    m = _RECEIVER_RE.search(row)
    if m is None:
        return ""
    return m.group(1) or m.group(2)


def top_split(s: str, op: str) -> int:
    """Index of the LAST top-level occurrence of ` op ` in s, or -1."""
    depth = 0
    last = -1
    for i, c in enumerate(s):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and s.startswith(f" {op} ", i):
            last = i
    return last


def strip1(s: str) -> str | None:
    s = s.strip()
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0 and i != len(s) - 1:
                    return None
        return s[1:-1]
    return None


_QUANT_RE = re.compile(r"^(forall [^:]*(?:: Int, \w+)*: Int :: \{ [^{}]* \} )(.*)$")


def regroupings(clause: str) -> list[tuple[str, str]]:
    """The regroupings of one clause (the tokens and their order never change): R1, R3 and the equivalent control R4."""
    out: list[tuple[str, str]] = []
    m = _QUANT_RE.match(clause)
    if m:
        head, rest = m.groups()
        i = top_split(rest, "==>")
        if i >= 0:
            ante, cons = rest[:i], rest[i + 5:]
            a = strip1(ante)
            if a is not None:
                j = top_split(a, "&&")
                if j >= 0:
                    out.append(("R1", f"{head}{a[:j]} && ({a[j + 4:]} ==> {cons})"))
            c = strip1(cons)
            if c is not None:
                j = top_split(c, "&&")
                if j >= 0:
                    out.append(("R3", f"{head}({ante} ==> {c[:j]}) && {c[j + 4:]}"))
    else:
        j = top_split(clause, "&&")
        if j >= 0:
            left = strip1(clause[:j])
            if left is not None:
                k = top_split(left, "&&")
                if k >= 0:
                    out.append(("R4", f"{left[:k]} && ({left[k + 4:]} && {clause[j + 4:]})"))
    return out


def strip_acc(text: str) -> str:
    """`text` without its `acc(...)` calls (balanced): the cell argument of a permission names a field and loads nothing."""
    out, i = [], 0
    while i < len(text):
        m = re.compile(r"(?<![\w$'.])acc\(").search(text, i)
        if m is None:
            out.append(text[i:])
            break
        out.append(text[i:m.start()])
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += (text[j] == "(") - (text[j] == ")")
            j += 1
        i = j
    return "".join(out)


def loads_pointer(row: str) -> bool:
    """A row that loads a pointer from a field (`<term>.v_ptr_struct_<T>` outside an `acc(...)`) or names a ghost formal `hv_...` (the value of a loaded pointer)."""
    code = strip_acc(row.split("//", 1)[0])
    return ".v_ptr_struct_" in code or re.search(r"(?<![\w$'.])hv_", code) is not None


REF_FORMAL_RE = re.compile(r"([\w$']+): Ref")
GB_DECL_RE = re.compile(r"^\s*unique\s+function\s+(GB_[\w$']+)\(\)\s*:\s*Block\s*$")


def with_entry(line: str, entry: str) -> str:
    """The head line `line` with `entry` added to its witness comment (a comment made if it has none)."""
    w = witness_of(line)
    if w is not None:
        before, entries, after = w
        return rebuild(before, [*entries, entry], after)
    return line + (" " if "//" in line else " // ") + "cerastes:struct-types " + entry


def witness_of(line: str):
    """(before, entries, after) of a head line with a witness comment, `before`/`after` the text around the whole `cerastes:struct-types ...` token; None if the line has none."""
    if "//" not in line:
        return None
    cut = line.index("//")
    m = WITNESS_RE.search(line, cut)
    if m is None:
        return None
    entries = m.group(1).split()
    return line[:m.start()], entries, line[m.end():]


def rebuild(before: str, entries: list[str], after: str) -> str:
    if entries:
        return before + "cerastes:struct-types " + " ".join(entries) + after
    text = before + after
    if re.search(r"//[ \t]*$", text):
        return re.sub(r"[ \t]*//[ \t]*$", "", text)
    return text


_OFFSET_GROUP = re.compile(r"forall ([\w$']+): Int :: \{.*?\} \(\(\(offset_of\(([\w$']+)\) \+ ([\w$']+)\) <= \1\) && \(\1 < \(\(offset_of\(\2\) \+ \3\) \+ ([\w$']+)\)\)\)")
_SHAPE_LINE = re.compile(r"^(?:\(.*\) ==> \()?(0 <= [\w$']+|\(\(offset_of\([\w$']+\) \+ [\w$']+\) \+ [\w$']+\) <= len\(block_of\([\w$']+\)\))\)?$")
_ACC_AMOUNT = re.compile(r"(acc\(loc\(.+?\)\.[\w$']+)(, ([\w$']+))?\)")
_PERM_FORMAL = re.compile(r"[(,]\s*(amt_[0-9]+): Perm")


def offset_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """The offset classes of one method (record 0065 item 8, Part C): its range rows at `offset_of(X) + K` (K and N single tokens) and their shape lines."""
    out: list[Mutant] = []
    groups: dict[tuple[str, str, str, str], list[int]] = {}  # (kw, X, K, N) -> the quantified rows
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        gm = _OFFSET_GROUP.search(cm.group(3)) if cm else None
        if gm is None:
            continue
        groups.setdefault((cm.group(2), gm.group(2), gm.group(3), gm.group(4)), []).append(n)
        text = lines[n - 1]
        x, k, c = gm.group(2), gm.group(3), gm.group(4)
        full = f"((offset_of({x}) + {k}) + {c})"
        low = f"(offset_of({x}) + {k}) <= {gm.group(1)}"
        if "offset-dropped-hi" in classes:
            out.append(Mutant("offset-dropped-hi", n, f"{meth.name}: a row's upper bound without its offset", {n: text.replace(full, f"(offset_of({x}) + {c})", 1)}))
        if "offset-dropped-lo" in classes:
            out.append(Mutant("offset-dropped-lo", n, f"{meth.name}: a row's lower bound without its offset", {n: text.replace(low, f"offset_of({x}) <= {gm.group(1)}", 1)}))
        if "offsets-differing" in classes:
            out.append(Mutant("offsets-differing", n, f"{meth.name}: a row's upper bound at another offset", {n: text.replace(full, f"((offset_of({x}) + ({k} + 1)) + {c})", 1)}))
        if "offset-count-dropped" in classes:
            out.append(Mutant("offset-count-dropped", n, f"{meth.name}: a row's upper bound without its count", {n: text.replace(full, f"(offset_of({x}) + {k})", 1)}))
        if "row-offset-moved" in classes and cm.group(2) == "ensures":
            out.append(Mutant("row-offset-moved", n, f"{meth.name}: one `ensures` row at another offset", {n: text.replace(f"offset_of({x}) + {k})", f"offset_of({x}) + ({k} + 1))")}))
    if not groups:
        return out
    ks = {g[2] for g in groups}
    cs = {g[3] for g in groups}
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        sm = _SHAPE_LINE.match(cm.group(3).strip()) if cm else None
        if sm is None:
            continue
        shape = sm.group(1)
        text = lines[n - 1]
        # the real text states a line twice where a user's own `requires(0 <= i)` or a count equal to the offset (`0 <= 1`, K = N = 1) writes the shape line's text: the copy stands, so a mutant of one
        # of the two is EQUIVALENT (the same facts hold) and is not generated
        if sum(1 for m in meth.rows if lines[m - 1].strip() == text.strip()) > 1:
            continue
        zero = re.fullmatch(r"0 <= ([\w$']+)", shape)
        if zero is not None and zero.group(1) not in ks | cs:
            continue
        if zero is None and not any(shape.split(" <= len(")[0] == f"((offset_of({g[1]}) + {g[2]}) + {g[3]})" and cm.group(2) == g[0] for g in groups):
            continue
        if "shape-line-dropped" in classes:
            out.append(Mutant("shape-line-dropped", n, f"{meth.name}: a shape line dropped", drops={n}))
        if zero is None and "shape-bound-lt" in classes:
            out.append(Mutant("shape-bound-lt", n, f"{meth.name}: a shape line with `<` for `<=`", {n: text.replace(" <= len(", " < len(", 1)}))
        if zero is not None and "shape-k-swapped" in classes:
            other = sorted((ks | cs) - {zero.group(1)})
            if other:
                out.append(Mutant("shape-k-swapped", n, f"{meth.name}: `0 <= {zero.group(1)}` stated of `{other[0]}`", {n: text.replace(f"0 <= {zero.group(1)}", f"0 <= {other[0]}", 1)}))
    ens = [n for n in meth.rows if lines[n - 1].lstrip().startswith("ensures ")]
    for kw_, x, k, c in sorted({g for g in groups if g[0] == "ensures"}):
        if not any(g[0] == "requires" and g[1] == x for g in groups):
            continue
        if "partner-offset-changed" in classes:
            edits = {}
            for n in ens:
                t = lines[n - 1]
                t2 = t.replace(f"offset_of({x}) + {k})", f"offset_of({x}) + ({k} + 1))")
                if re.search(rf"(?<![\w$'])0 <= {re.escape(k)}\)?$", t2):
                    t2 = re.sub(rf"0 <= {re.escape(k)}(\)?)$", rf"0 <= ({k} + 1)\1", t2)
                if t2 != t:
                    edits[n] = t2
            if edits:
                out.append(Mutant("partner-offset-changed", min(edits), f"{meth.name}: the `ensures` group of `{x}` at another offset", edits))
        if "partner-count-changed" in classes:
            edits = {}
            for n in ens:
                t = lines[n - 1]
                t2 = re.sub(rf"\) \+ {re.escape(c)}\)", f") + ({c} + {c}))", t)
                t2 = re.sub(rf"0 <= {re.escape(c)}(\)?)$", rf"0 <= ({c} + {c})\1", t2)
                if t2 != t:
                    edits[n] = t2
            if edits:
                out.append(Mutant("partner-count-changed", min(edits), f"{meth.name}: the `ensures` group of `{x}` at another count", edits))
        if "partner-amount-changed" in classes:
            perm = _PERM_FORMAL.search(" ".join(lines[meth.line - 1:meth.line + 1]))
            for n in ens:
                t = lines[n - 1]
                if not _OFFSET_GROUP.search(t):
                    continue
                am = _ACC_AMOUNT.search(t)
                if am is None:
                    continue
                if am.group(3) is not None:
                    t2 = t[:am.start()] + am.group(1) + ")" + t[am.end():]
                elif perm is not None:
                    t2 = t[:am.start()] + am.group(1) + f", {perm.group(1)})" + t[am.end():]
                else:
                    continue
                out.append(Mutant("partner-amount-changed", n, f"{meth.name}: a permission row of `{x}` with another amount", {n: t2}))
    return out


_CALL_SHAPE = re.compile(r"^\s*assert \(\(\(\((?P<a>[\w$']+) != null\) && .* && \(0 <= (?P<t>[\w$']+)\)\) && \(0 <= (?P<n>[\w$']+)\)\) && "
                         r"\(\(\(offset_of\((?P=a)\) \+ (?P=t)\) \+ (?P=n)\) <= len\(block_of\((?P=a)\)\)\)$")
_CALL_STMT = re.compile(r"^\s*(?:[\w$']+(?:, [\w$']+)* := )?(?P<f>(?:f_|fnptr_call_)[\w$']+)\((?P<args>.*)\)$")


# Record 0081 item 7: the least statement (`lint_least`), read here by patterns of its own, never by the lint's.  Every class is to be refused.
_LEAST_VAR = re.compile(r"^(?P<ind>\s*)var lm__(?P<n>\d+): Perm$")


def least_statements(lines: list[str]) -> list[tuple[int, int, str, str]]:
    """(the `var lm__` line, the `inhale` line, the indent, the number) of every least statement, 1-based."""
    out: list[tuple[int, int, str, str]] = []
    for i, text in enumerate(lines):
        if (m := _LEAST_VAR.match(text)) is None:
            continue
        for j in range(i + 1, min(len(lines), i + 5)):
            if lines[j].startswith(m.group("ind") + "inhale ") and "// cerastes:inhale-ok " in lines[j]:
                out.append((i + 1, j + 1, m.group("ind"), m.group("n")))
                break
    return out


def least_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The least classes (record 0081 item 7): per statement, its formula, its declarations, the uses of its names, its binding, its marked row and its method."""
    out: list[Mutant] = []
    heads = sorted((m.line, m.name) for m in meths)
    for lo, hi, ind, n in least_statements(lines):
        head, name = max((h for h in heads if h[0] < lo), default=(0, ""))
        stop = next((h[0] for h in heads if h[0] > head), len(lines) + 1)
        inh = lines[hi - 1]
        code, _, comment = inh.partition(" // ")
        lm = f"lm__{n}"
        # the binding: the first line behind the statement that is no statement's line
        after = next((k for k in range(hi + 1, stop) if not lines[k - 1].startswith((f"{ind}var lm__", f"{ind}var lw", f"{ind}inhale "))), 0)

        def add(cls: str, desc: str, **kw) -> None:
            if cls in classes:
                out.append(Mutant(cls, hi, f"{name}: {desc}", **kw))

        def rewrite(cls: str, desc: str, old: str, new: str) -> None:
            at = inh.find(old)
            if at >= 0:
                add(cls, desc, edits={hi: inh[:at] + new + inh[at + len(old):]})

        guard = re.search(r"inhale \(([\w$']+) > 0\) ==> ", inh)
        if guard is None:
            continue
        c = guard.group(1)
        rewrite("least-guard-dropped", "the guard dropped", f"({c} > 0) ==> ", "")
        rewrite("least-guard-weak", "the guard `>= 0`", f"({c} > 0) ==> ", f"({c} >= 0) ==> ")
        rewrite("least-bound-op", "the bound `<`", f"({lm} <= perm", f"({lm} < perm")
        rewrite("least-witness-op", "the witness `<=`", f"({lm} == perm", f"({lm} <= perm")
        rewrite("least-witness-range", "the witness's range narrowed", f"&& (lw__{n} < (", f"&& ((lw__{n} + 1) < (")
        rewrite("least-witness-range", "the witness's range narrowed", f"&& (lw__{n} < {c}))", f"&& ((lw__{n} + 1) < {c}))")
        if m := re.search(rf"\({lm} == perm\(.*\)\.(?P<f>[vd])_", inh):
            at = m.start("f")
            add("least-witness-field", "the witness's other field", edits={hi: inh[:at] + ("d" if inh[at] == "v" else "v") + inh[at + 1:]})
        if m := re.search(r"\(j < (\d+)\)", inh):
            rewrite("least-inner-bound", "an empty inner range", f"(j < {m.group(1)})", "(j < 0)")
            rewrite("least-inner-bound", "the witness's inner range wider", f"(lwj__{n} < {m.group(1)})", f"(lwj__{n} < {int(m.group(1)) + 1})")
        if code.count(" && (((") == 1:
            first, rest = code.split(" && (((")
            add("least-split", "the bound and the witness in two statements", edits={hi: f"{first}) // {comment}"}, inserts=[(hi, f"{ind}inhale ({c} > 0) ==> (((" + rest, 0)])
        body = next((k for k in range(head, lo) if lines[k - 1].strip() == "{"), 0)
        if body:
            add("least-var-moved", "the declaration at the top of the method", drops={lo}, inserts=[(body, f"  var {lm}: Perm", 0)])
        add("least-var-doubled", "the declaration stated twice", double_after=lo)
        add("least-var-dropped", "a witness local not declared", drops={lo + 1})
        add("least-between", "a comment line behind the statement", inserts=[(hi, f"{ind}// between", 0)])
        add("least-between", "a statement behind the statement", inserts=[(hi, f"{ind}t__0 := 0", 0)])
        add("least-doubled", "the statement stated twice", inserts=[(hi, lines[k - 1], 0) for k in range(lo, hi + 1)])
        add("least-reason", "another reason", edits={hi: f"{code} // cerastes:inhale-ok the callee's postcondition"})
        if head and f"{name}(" in lines[head - 1]:
            add("least-in-wf", "the method named as a definedness check", edits={head: lines[head - 1].replace(f"{name}(", f"{name}__wf(", 1)})
        if not after:
            continue
        add("least-lm-assigned", "the least assigned", inserts=[(after, f"{ind}{lm} := write", 0)])
        add("least-lm-other", "the least in another line", inserts=[(after, f"{ind}if ({lm} < write) {{ }}", 0)])
        add("least-bare-inhale", "a tagged `inhale false`", inserts=[(after, f"{ind}inhale false // {comment}", 0)])
        receiver = re.search(rf"\({lm} <= perm\((?P<r>[^=]*?)\.(?P<f>[vd]_[\w$']+)\)\)\) && ", inh)
        if receiver is None:
            continue
        start = re.search(r"\(\((?P<x>offset_of\([\w$']+\)|\(offset_of\([\w$']+\) \+ [\w$']+\)) <= k\)", inh)
        # a structure copy's statement (item 5) is over `[0, N)` of the bound source slot: its first slot is that slot itself
        copied = re.fullmatch(r"loc\(block_of\((?P<b>[\w$']+)\), k\)", receiver.group("r")) if "((0 <= k) && (k < " in inh else None
        if (start or copied) and lm in lines[after - 1]:
            x = start.group("x") if start else copied.group("b")
            x = x[1:-1] if x.startswith("(") else x
            zero = x if copied else re.sub(r"(?<![\w$'])[jl](?![\w$'])", "0", re.sub(r"(?<![\w$'])k(?![\w$'])", x, receiver.group("r")))
            add("least-binding-first-slot", "the binding with the first slot put back",
                edits={after: re.sub(rf"(?<![\w$']){lm}(?![\w$'])", f"perm({zero}.{receiver.group('f')})", lines[after - 1])})
        row = next((k for k in range(after + 1, stop) if lines[k - 1].strip().startswith("assert forall ") and f"acc({receiver.group('r')}.{receiver.group('f')}, " in lines[k - 1]), 0)
        if row:
            add("least-marked-row", "the marked row dropped", drops={row})
    return out


# Record 0081 items 6 and 7 (5b): a loop's least statements (`lint_least`), read here by patterns of its own, never by the lint's.  Every class is to be refused.
_KR_BIND = re.compile(r"^(?P<ind>\s*)(?P<kr>kr_\d+__(?P<loop>\d+)) := .* \? .* : (?P<amt>[\w$']+)$")
_PART_BIND = re.compile(r"^(?P<ind>\s*)(?P<kv>ka[vd]_\w+__(?P<loop>\d+)) := \(none < (?P<lm>lm__\d+)\) \? (?P=lm) : perm\((?P<first>.+)\)$")


def kr_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The loop classes (record 0081 items 6 and 7 (5b)): per snapshot, its one assignment, its `none` row, each row of the loop that names it, its `var` line, its label and the `kb__` locals; per
    heap array part, its amount and its marked row."""
    out: list[Mutant] = []
    number = {i + 1: text for i, text in enumerate(lines)}
    kr_of = {n: m for n, text in number.items() if (m := _KR_BIND.match(text))}
    kv_of = {n: m for n, text in number.items() if (m := _PART_BIND.match(text))}
    for bind, m in [*kr_of.items(), *kv_of.items()]:
        ind, loop = m.group("ind"), m.group("loop")
        name = m.group("kr") if bind in kr_of else m.group("kv")
        end = next((n for n in range(bind, len(lines) + 1) if number[n] == "}"), len(lines))
        start = next((n for n in range(bind, 0, -1) if number[n].startswith("method ")), 0)
        head = next((n for n in range(bind, end) if number[n].strip().startswith("while (")), 0)
        body = next((n for n in range(head, end) if number[n].strip() == "{"), 0) if head else 0
        word = re.compile(rf"(?<![\w$']){name}(?![\w$'])")
        uses = [n for n in range(bind + 1, end) if word.search(number[n])]
        rows = [n for n in uses if number[n].strip().startswith("assert forall ")]
        entry = [n for n in rows if n < head]
        back = [n for n in rows if body and n > body]
        conj = [n for n in uses if number[n].strip().startswith("invariant ")]

        def add(cls: str, desc: str, at: int = bind, **kw) -> None:
            if cls in classes:
                out.append(Mutant(cls, at, f"`{name}`: {desc}", **kw))

        def swapped(cls: str, desc: str, at: int, old: str, new: str) -> None:
            if old in number[at]:
                add(cls, desc, at, edits={at: number[at].replace(old, new, 1)})

        if body:
            add("kr-assigned-in-body", "assigned in the loop's body", inserts=[(body, f"{ind}  {name} := write", 0)])
        label = next((n for n in range(bind, head) if number[n].strip() == f"label lh_{loop}"), 0)
        if label:
            add("kr-assigned-twice", "assigned again before the loop", inserts=[(label - 1, f"{ind}{name} := write", 0)])
            add("kr-label", "the loop's label renamed", edits={label: number[label].replace(f"lh_{loop}", "lh_99")})
            add("kr-between", "a jump between the binding and the loop", inserts=[(label - 1, f"{ind}goto l_end", 0)])
        var = next((n for n in range(start, bind) if number[n].strip() == f"var {name}: Perm"), 0)
        if var:
            add("kr-var", "the `var` line dropped", var, drops={var})
            add("kr-var", "the `var` line stated twice", var, double_after=var)
        if bind in kv_of:
            lm, first = m.group("lm"), m.group("first")
            swapped("kr-part", "the test weakened", bind, f"(none < {lm})", f"(none <= {lm})")
            swapped("kr-part", "the first slot kept", bind, f"? {lm} :", f"? perm({first}) :")
            swapped("kr-part", "the other arm", bind, f": perm({first})", ": write")
            for n in entry:
                add("kr-part", "the marked row dropped", n, drops={n})
                swapped("kr-part", "the marked row at the whole share", n, f", {name})", ", write)")
            continue
        amt = m.group("amt")
        # (a part's `kav_..` is an older rules' snapshot, which a line may read; a `kr_..` stands in its own rows only)
        if body:
            add("kr-elsewhere", "read in the loop's body", inserts=[(body, f"{ind}  if ({name} < write) {{ }}", 0)])
        swapped("kr-binding", "the test `<=`", bind, f" < {amt})", f" <= {amt})")
        swapped("kr-binding", "the other arm", bind, f" : {amt}", " : write")
        swapped("kr-binding", "the first arm the amount", bind, "? (", f"? {amt} : (")
        none = next((n for n in range(bind + 1, min(end, bind + 4)) if number[n].strip() == f"assert none < {name}"), 0)
        if none:
            add("kr-none-row", "dropped", none, drops={none})
            swapped("kr-none-row", "weakened", none, "none <", "none <=")
        for cls, desc, which in (("kr-entry-row", "an entry row", entry), ("kr-back-row", "a back-edge row", back), ("kr-conjunct", "a conjunct", conj)):
            for n in which:
                add(cls, f"{desc} dropped", n, drops={n})
                swapped(cls, f"{desc} at the whole share", n, name, "write")
                swapped(cls, f"{desc} at the function's amount", n, name, amt)
        for n in entry:
            if fm := re.search(r"\.(?P<f>[vd])_[\w$']+, ", number[n]):
                at = fm.start("f")
                add("kr-row-field", "a row of the other field", n, edits={n: number[n][:at] + ("d" if number[n][at] == "v" else "v") + number[n][at + 1:]})
            swapped("kr-row-range", "a row over a wider range", n, "(k < (", "(k < (1 + ")
        others = [o.group("kr") for o in kr_of.values() if o.group("kr") != name and o.group("loop") == loop]
        for other in others[:1]:
            for n in (*entry, *back):
                swapped("kr-row-foreign", "a row at another place's snapshot", n, f", {name}", f", {other}")
            for n in conj:
                swapped("kr-conjunct-addend", "a conjunct in the sum form", n, f", {name})", f", {name} + ((k >= 0) ? {other} : none))")
        for kbm in set(re.findall(r"kb__\d+", " ".join(number[n] for n in range(start, bind) if number[n].strip().startswith("inhale ")))):
            kbline = next((n for n in range(start, bind) if number[n].strip().startswith(f"{kbm} := ")), 0)
            if kbline:
                value = number[kbline].split(":= ", 1)[1]
                add("kr-kb", f"`{kbm}` bound to another term", kbline, edits={kbline: f"{ind}{kbm} := ({value}) + 1"})
                add("kr-kb", f"`{kbm}` assigned twice", kbline, inserts=[(kbline, f"{ind}{kbm} := {value}", 0)])
                if body:
                    add("kr-kb", f"`{kbm}` assigned in the body", kbline, inserts=[(body, f"{ind}  {kbm} := 0", 0)])
    return out


def _rows_in_front(lines: list[str], a: str, q: int) -> tuple[int, list[int]]:
    """Record 0081 item 4 (order D): (the first line, the row lines) of the contiguous run of permission rows without an amount over `a`, bare or inside `if (g) {` and `}`, right above
    line `q`; (q, []) when there is none."""
    def row(w: int) -> bool:
        text = lines[w - 1].strip()
        return (text.startswith("assert forall ") and f"loc(block_of({a}), k)" in text.split("==>")[0] and re.search(r"==> acc\(.*\.[vd]_[\w$']+\)$", text) is not None)

    start, rows, w = q, [], q - 1
    while w > 1:
        if row(w):
            start = w
            rows.append(w)
            w -= 1
        elif lines[w - 1].strip() == "}":
            v = w - 1
            while v > 1 and row(v):
                v -= 1
            if v == w - 1 or not lines[v - 1].strip().startswith("if ("):
                break
            rows.extend(range(w - 1, v, -1))
            start, w = v, v - 1
        else:
            break
    return start, rows[::-1]


def call_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The call classes: per range at an offset passed to a call, the rows, the shape row, the bindings, the separation rows and the sum forms between
    the shape row and the call (record 0065 item 8; the window of `lint_offset_calls`, found here by its own regexes)."""
    out: list[Mutant] = []
    groups: list[tuple[int, int, str, str, str]] = []  # (shape line, call line, A, T, N)
    for i, text in enumerate(lines):
        sm = _CALL_SHAPE.match(text)
        if sm is None:
            continue
        for j in range(i + 1, min(len(lines), i + 400)):
            cm = _CALL_STMT.match(lines[j])
            if cm is not None and sm.group("a") in [x.strip() for x in cm.group("args").split(",")]:
                groups.append((i + 1, j + 1, sm.group("a"), sm.group("t"), sm.group("n")))
                break
    for q, call, a, t, cn in groups:
        low = f"(offset_of({a}) + {t}) <= k"
        full = f"((offset_of({a}) + {t}) + {cn})"
        start, front = _rows_in_front(lines, a, q)
        if "orderd-row-behind-shape" in classes:
            for n in front:
                out.append(Mutant("orderd-row-behind-shape", n, "a marked row in front of the shape row moved behind it", drops={n}, inserts=[(q, lines[n - 1], n)], carry=True))
        for n in range(start, call):
            text = lines[n - 1]
            head = text.split("==>")[0]
            if text.lstrip().startswith("assert forall") and f"loc(block_of({a}), k)" in head and low in head:
                if "call-row-offset-dropped-lo" in classes:
                    out.append(Mutant("call-row-offset-dropped-lo", n, "a call row's lower bound without its offset", {n: text.replace(low, f"offset_of({a}) <= k", 1)}))
                if "call-row-offset-dropped-hi" in classes and full in text:
                    out.append(Mutant("call-row-offset-dropped-hi", n, "a call row's upper bound without its offset", {n: text.replace(full, f"(offset_of({a}) + {cn})", 1)}))
                if "call-row-count-dropped" in classes and full in text:
                    out.append(Mutant("call-row-count-dropped", n, "a call row's upper bound without its count", {n: text.replace(full, f"(offset_of({a}) + {t})", 1)}))
                if "call-row-bounds-differing" in classes and full in text and t != cn:
                    out.append(Mutant("call-row-bounds-differing", n, "a call row's upper bound at another local",
                                      {n: text.replace(full, f"((offset_of({a}) + {cn}) + {cn})", 1)}))
                if "call-row-zero-form" in classes and full in text:
                    out.append(Mutant("call-row-zero-form", n, "a call row at the zero form", {n: text.replace(f"(({low}) && (k < {full}))", f"((offset_of({a}) <= k) && (k < (offset_of({a}) + {cn})))", 1)}))
            if "call-separation-end" in classes and text.lstrip().startswith("assert !(") and f"(offset_of({a}) + {t})" in text:
                out.append(Mutant("call-separation-end", n, "a separation row's end without the offset", {n: text.replace(f"(offset_of({a}) + {t})", f"offset_of({a})", 1)}))
            if "call-sum-interval" in classes and text.lstrip().startswith("assert forall") and "? " in text:
                for bm in re.finditer(r"\(\(offset_of\(([\w$']+)\) \+ ([\w$']+)\) <= k\)\) && \(k < \(\(offset_of\(\1\) \+ \2\) \+ ([\w$']+)\)\)", text):
                    b, tb = bm.group(1), bm.group(2)
                    out.append(Mutant("call-sum-interval", n, "a sum form's interval without its offset",
                                      {n: text[:bm.start()] + f"(offset_of({b}) <= k)) && (k < (offset_of({b}) + {bm.group(3)}))" + text[bm.end():]}))
        if "call-shape-dropped" in classes:
            out.append(Mutant("call-shape-dropped", q, "the shape row dropped", drops={q}))
        if "call-shape-offset-dropped" in classes:
            out.append(Mutant("call-shape-offset-dropped", q, "the shape row's third conjunct without the offset",
                              {q: lines[q - 1].replace(f"(((offset_of({a}) + {t}) + {cn}) <= len", f"((offset_of({a}) + {cn}) <= len", 1)}))
        binds = [k for k in range(0, q - 1) if re.match(rf"^\s*{re.escape(t)} := ", lines[k])]
        if binds:
            b = binds[-1] + 1
            if "call-binding-dropped" in classes:
                out.append(Mutant("call-binding-dropped", b, "the offset's binding dropped", drops={b}))
            if "call-binding-doubled" in classes:
                out.append(Mutant("call-binding-doubled", b, "the offset's binding stated twice", double_after=b))
            if "call-binding-wrong" in classes:
                m = re.match(rf"^(\s*{re.escape(t)} := )(.*)$", lines[b - 1])
                if m is not None:
                    out.append(Mutant("call-binding-wrong", b, "the offset's binding at another value", {b: f"{m.group(1)}({m.group(2)}) + 1"}))
    return [m for m in out if m.drops or m.double_after or any(lines[n - 1] != t for n, t in m.edits.items())]


def loop_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """The loop classes of one method with a body: its `requires` rows at an offset give the groups (X, K, N); the lines of the body are mutated
    (the window of `lint_offset_loops`, found here by its own regexes)."""
    out: list[Mutant] = []
    if not meth.has_body or not meth.rows:
        return out
    groups: set[tuple[str, str, str]] = set()
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        gm = _OFFSET_GROUP.search(cm.group(3)) if cm else None
        if cm is not None and gm is not None and cm.group(2) == "requires":
            groups.add((gm.group(2), gm.group(3), gm.group(4)))
    if not groups:
        return out
    start = meth.rows[-1]
    while start < len(lines) and not lines[start].startswith("{"):
        start += 1
    end = start + 1
    while end < len(lines) and not lines[end].startswith("}"):
        end += 1
    for n in range(start + 2, end + 1):
        text = lines[n - 1]
        kind = text.lstrip().split(" ", 1)[0]
        for x, k, c in sorted(groups):
            low = f"(offset_of({x}) + {k})"
            full = f"({low} + {c})"
            if kind in ("invariant", "assert") and "forall" in text and f"loc(block_of({x}), k)" in text.split("==>")[0] and f"(({low} <= k) && (k < {full}))" in text:
                if "loop-row-offset-dropped-lo" in classes:
                    out.append(Mutant("loop-row-offset-dropped-lo", n, f"{meth.name}: a body row over {x}, lower bound without the offset", {n: text.replace(f"({low} <= k)", f"(offset_of({x}) <= k)", 1)}))
                if "loop-row-offset-dropped-hi" in classes:
                    out.append(Mutant("loop-row-offset-dropped-hi", n, f"{meth.name}: a body row over {x}, upper bound without the offset", {n: text.replace(full, f"(offset_of({x}) + {c})", 1)}))
                if "loop-row-count-dropped" in classes:
                    out.append(Mutant("loop-row-count-dropped", n, f"{meth.name}: a body row over {x}, upper bound without the count", {n: text.replace(full, low, 1)}))
                if kind == "invariant" and "loop-invariant-bounds-differing" in classes:
                    out.append(Mutant("loop-invariant-bounds-differing", n, f"{meth.name}: an invariant row over {x}, upper bound at another offset",
                                      {n: text.replace(full, f"((offset_of({x}) + ({k} + 1)) + {c})", 1)}))
                if kind == "assert" and "loop-assert-bounds-differing" in classes:
                    out.append(Mutant("loop-assert-bounds-differing", n, f"{meth.name}: an entry or back-edge row over {x}, both bounds at another offset",
                                      {n: text.replace(f"(offset_of({x}) + {k})", f"(offset_of({x}) + ({k} + 1))")}))
            for fm in re.finditer(rf"\(\(block_of\(.*?\) == block_of\({re.escape(x)}\)\) && \({re.escape(low)} <= offset_of\(", text):
                if "loop-frame-offset-dropped" in classes:
                    a, b = fm.start(), fm.end()
                    out.append(Mutant("loop-frame-offset-dropped", n, f"{meth.name}: a test that a pointer lies in the range of {x}, lower bound without the offset",
                                      {n: text[:a] + text[a:b].replace(low, f"offset_of({x})", 1) + text[b:]}))
                if "loop-frame-count-dropped" in classes and full in text[fm.end():]:
                    cut = text.index(full, fm.end())
                    out.append(Mutant("loop-frame-count-dropped", n, f"{meth.name}: a test that a pointer lies in the range of {x}, upper bound without the count",
                                      {n: text[:cut] + low + text[cut + len(full):]}))
            if "loop-sum-offset-dropped" in classes:
                for sm in re.finditer(rf"\(block_of\({re.escape(x)}\) == block_of\([\w$']+\)\) && \({re.escape(low)} <= k\)\) && \(k < {re.escape(full)}\)", text):
                    seg = sm.group(0)
                    out.append(Mutant("loop-sum-offset-dropped", n, f"{meth.name}: a sum form of the range of {x}, without its offset",
                                      {n: text[:sm.start()] + seg.replace(low, f"offset_of({x})", 1).replace(full, f"(offset_of({x}) + {c})", 1) + text[sm.end():]}))
            if "loop-shape-offset-dropped" in classes and f"({full} <= len(block_of({x})))" in text and kind == "assert":
                out.append(Mutant("loop-shape-offset-dropped", n, f"{meth.name}: a shape line of the body over {x} without its offset",
                                  {n: text.replace(f"({full} <= len(block_of({x})))", f"((offset_of({x}) + {c}) <= len(block_of({x})))", 1)}))
    return [m for m in out if any(lines[n - 1] != t for n, t in m.edits.items())]


# record 0085: the values-kept row whose trigger is the read of its cell, `{ SLOT.v_T }` (rules A to C)
_RDTRIG_RE = re.compile(r"^(?P<head>.*?forall (?P<bs>k: Int(?:, j: Int(?:, l: Int)?)?) :: )\{ (?P<read>[^{}]*\.v_[\w$']+) \}(?P<body> (?!\{).*)$")


def rdtrig_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Of each class, on every `invariant` line whose one trigger is the read of its cell (record 0085), and, of the three `-on-` classes, on every slot-trigger row of the three other kinds."""
    out: list[Mutant] = []
    copy_locals = _copy_root_locals(lines)
    for n, text in enumerate(lines, start=1):
        m = _RDTRIG_RE.match(text) if text.lstrip().startswith("invariant ") else None
        if m is None:
            continue
        head, read, body = m.group("head", "read", "body")
        slot = read.rsplit(".v_", 1)[0]

        def add(cls: str, desc: str, new: str, n: int = n, text: str = text) -> None:
            if cls in classes and new != text:
                out.append(Mutant(cls, n, desc, {n: new}))

        def with_trigger(term: str, rest: str = body, head: str = head) -> str:
            return f"{head}{{ {term} }}{rest}"

        lab = re.search(r"old\[([\w$']+)\]", body)
        if lab is not None:
            add("rdtrig-on-old", "the trigger is the value at the loop's entry", with_trigger(f"old[{lab.group(1)}]({read})"))
            add("rdtrig-label-other", "the values are kept at a label no loop has", text.replace(f"old[{lab.group(1)}]", f"old[{lab.group(1)}_x]"))
        add("rdtrig-other-field", "the trigger is the flag cell", with_trigger(read.replace(".v_", ".d_")))
        add("rdtrig-other-slot", "the trigger reads another slot", with_trigger(read.replace(", k)", ", 0)")))
        add("rdtrig-slot-added", "the slot's trigger set beside the read's", f"{head}{{ {slot} }} {{ {read} }}{body}")
        upper = text.find(" && (k < ", m.start("body"))
        end = _balanced_end(text, upper + len(" && ")) if upper >= 0 else -1
        if end >= 0:
            add("rdtrig-bound-dropped", "the first binder loses its upper bound", text[:upper] + text[end:])
        add("rdtrig-flag-antecedent", "a flag conjunct beside the bounds: only the flagged elements are kept",
            text[:m.start("body")] + body.replace(" ==> (", f" && {slot}.{read.rsplit('.', 1)[1].replace('v_', 'd_', 1)} ==> (", 1))
        field = read.rsplit(".", 1)[1]
        add("rdtrig-other-value", "the trigger is another value field", with_trigger(f"{slot}.{'v_bool' if field == 'v_int' else 'v_int'}"))
        for inner in re.finditer(r"\(([jl]) < ([0-9]+)\)", body):
            for by in (1, -1):
                add("rdtrig-count", f"the bound of `{inner.group(1)}` {'one more' if by > 0 else 'one less'}",
                    text[:m.start("body")] + body[:inner.start()] + f"({inner.group(1)} < {int(inner.group(2)) + by})" + body[inner.end():])
        at_offset = re.search(r"\(\(offset_of\((?P<x>[\w$']+)\) \+ (?P<c>[0-9]+)\) <= k\)", text)
        if at_offset is not None:
            low = f"(offset_of({at_offset.group('x')}) + {at_offset.group('c')})"
            add("rdtrig-offset", "the range starts at another offset", text.replace(low, f"(offset_of({at_offset.group('x')}) + {int(at_offset.group('c')) + 2})"))
            upper = text.find(f"(k < ({low} + ")
            if upper >= 0:
                start = upper + len(f"(k < ({low} + ")
                end = _balanced_end(text, upper + len("(k < ")) - 1
                add("rdtrig-offset-count", "the range at an offset has one element more", f"{text[:start]}({text[start:end]} + 1){text[end:]}")
        if ", j" in head and "offset_of(" in text:
            step = re.search(r"\), (?P<lit>[0-9]+)\), j\)", read)
            if step is not None:
                was, now = step.group(0), f"), {int(step.group('lit')) + 1}), j)"
                add("rdtrig-member", "the next member's block", text.replace(was, now))
        over_local = re.match(r"loc\(block_of\((t__[0-9]+)\), k\)$", slot)
        if over_local is not None:
            for other in copy_locals:
                add("rdtrig-copy-root", f"the row over `{other}`, which an element copy's roots bind", text.replace(f"block_of({over_local.group(1)})", f"block_of({other})"))
                break
    if any(_RDTRIG_RE.match(line) for line in lines):
        out += _rdtrig_on_slot_rows(lines, classes)
    return out


def _copy_root_locals(lines: list[str]) -> list[str]:
    """The locals `t := loc(member(s, m), 0)` with `s` an element's slot `loc(block_of(Y), offset_of(Y) + e)`: those an element copy's roots bind (`lint_copy_source_rows`)."""
    slots = {m.group(1) for line in lines if (m := re.match(r"\s*([\w$']+) := loc\(block_of\(([\w$']+)\), offset_of\(\2\) \+ .*\)$", line))}
    return [m.group(1) for line in lines if (m := re.match(r"\s*(t__[0-9]+) := loc\(member\(([\w$']+), [0-9]+\), 0\)$", line)) and m.group(2) in slots]


_SLOT_ROW_RE = re.compile(r"^(?P<head>\s*invariant .*?forall k: Int(?:, j: Int(?:, l: Int)?)? :: )\{ (?P<slot>loc\([^{}]*\)) \}(?P<body> (?!\{).*)$")


def _rdtrig_on_slot_rows(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The read of a cell as the trigger of a row that keeps no value: a permission row, the flags kept, the range of the values."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        m = _SLOT_ROW_RE.match(text)
        if m is None:
            continue
        head, slot, body = m.group("head", "slot", "body")
        cell = re.escape(slot)
        kinds = (("rdtrig-on-acc", "a permission row", rf"==> acc\({cell}\.[vd]_([\w$']+)"),
                 ("rdtrig-on-flags", "the flags kept", rf"&& old\[[\w$']+\]\({cell}\.d_([\w$']+)\)\)? ==> {cell}\.d_"),
                 ("rdtrig-on-range", "a range row", rf"<= {cell}\.v_([\w$']+)"))
        for cls, what, pattern in kinds:
            field = re.search(pattern, body)
            if cls in classes and field is not None:
                out.append(Mutant(cls, n, f"the read of the cell is the trigger of {what}", {n: f"{head}{{ {slot}.v_{field.group(1)} }}{body}"}))
    return out


# record 0085 item 6: the ghost `li_<index>__<n>` of the loop labelled `lh_<n>`
_BELOW_ASSIGN_RE = re.compile(r"^\s*(?P<li>li_(?P<x>[\w$']+?)__(?P<n>[0-9]+)) := (?P<v>[\w$']+)\s*$")


def below_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The classes of rule D: one mutant of each on every ghost's assignment, and on every row that the ghost bounds; a method is the lines from one `method` head to the next."""
    out: list[Mutant] = []

    def add(cls: str, line: int, desc: str, edits: dict[int, str] | None = None, drops: set[int] | None = None, double_after: int = 0) -> None:
        if cls in classes:
            out.append(Mutant(cls, line, desc, edits or {}, drops or set(), double_after))

    heads = [n for n, t in enumerate(lines, start=1) if t.startswith(("method ", "function ", "domain ", "predicate "))] + [len(lines) + 1]
    for start, end in zip(heads, heads[1:]):
        ghosts = [(n, m) for n in range(start, end) if (m := _BELOW_ASSIGN_RE.match(lines[n - 1]))]
        for n, m in ghosts:
            li, x, num = m.group("li", "x", "n")
            add("below-assigned-twice", n, f"`{li}` assigned twice", double_after=n)
            add("below-assigned-other", n, f"`{li}` takes another value than its index", {n: lines[n - 1].replace(f":= {m.group('v')}", ":= 0", 1)})
            lab = next((k for k in range(n + 1, end) if lines[k - 1].strip() == f"label lh_{num}"), None)
            if lab is not None:
                add("below-moved-after-label", n, f"`{li}` assigned after its loop's label", {n: lines[lab - 1], lab: lines[n - 1]})
            # the loop's own `<=` line: the first after its `while`
            le = next((k for k in range(n + 1, end) if lines[k - 1].strip() == f"invariant {li} <= {x}"), None)
            if le is not None:
                add("below-le-dropped", le, f"the loop of `{li}` loses `{li} <= {x}`", drops={le})
        for n in range(start, end):
            text = lines[n - 1]
            if not text.lstrip().startswith("invariant") or "forall" not in text:
                continue
            for _at, m in ghosts:
                li = m.group("li")
                at = re.search(rf"\(k < (?P<b>(?:\(offset_of\([\w$']+\) \+ )?){re.escape(li)}(?P<c>\)?)\)", text)
                if at is None:
                    continue
                add("below-bound-le", n, f"the row bounded by `{li}` keeps the element at it", {n: text.replace(at.group(0), at.group(0).replace("(k < ", "(k <= "), 1)})
                add("below-bound-widened", n, f"the row bounded by `{li}` keeps one element more",
                    {n: text.replace(at.group(0), at.group(0).replace(li, f"({li} + 1)"), 1)})
                others = [o.group("li") for _k, o in ghosts if o.group("li") != li]
                if others:
                    add("below-other-ghost", n, f"the row bounded by `{li}` takes another loop's ghost", {n: text.replace(at.group(0), at.group(0).replace(li, others[0]), 1)})
    return out


def _balanced_end(text: str, start: int) -> int:
    """The index one past the `)` that closes the `(` at `start`."""
    depth = 0
    for i in range(start, len(text)):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        if depth == 0:
            return i + 1
    return -1


_TIE_RE = re.compile(r"\((q[1-9][0-9]*) == ")
_INDEX_WITH_CONSTANT = re.compile(r"\(\(q0 - offset_of\(([\w$']+)\)\) [-+] [0-9]+\)")


def tie_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The tie classes of one file: every line of a method's own clause that holds `forall q0: Int, q1: Int ...` (a user quantifier of two classes or more)."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, 1):
        if not CLAUSE_OR_ROW_RE.match(text) or "forall q0: Int, q1: Int" not in text:
            continue
        for tm in _TIE_RE.finditer(text):
            end = _balanced_end(text, tm.start())
            if end < 0:
                continue
            tie = text[tm.start():end]
            if "tie-true" in classes:
                out.append(Mutant("tie-true", n, f"the tie of {tm.group(1)} replaced by `true`", {n: text[:tm.start()] + "true" + text[end:]}))
            rm = re.search(r"offset_of\(([\w$']+)\)", tie)
            others = sorted({v for v in re.findall(r"offset_of\(([\w$']+)\)", text) if rm is not None and v != rm.group(1)})
            if "tie-root-swapped" in classes and rm is not None:
                repl = others[0] if others else "p_zz__9"
                out.append(Mutant("tie-root-swapped", n, f"the root of the tie of {tm.group(1)} swapped",
                                  {n: text[:tm.start()] + tie.replace(f"offset_of({rm.group(1)})", f"offset_of({repl})", 1) + text[end:]}))
            im = _INDEX_WITH_CONSTANT.search(tie)
            if "tie-first-offset-dropped" in classes and im is not None:
                out.append(Mutant("tie-first-offset-dropped", n, f"the constant of the first class dropped from the tie of {tm.group(1)} only",
                                  {n: text[:tm.start()] + tie.replace(im.group(0), f"(q0 - offset_of({im.group(1)}))", 1) + text[end:]}))
            if "tie-index-constant-dropped" in classes:
                body_at = text.find(" ==> ", text.find("forall q0"))  # an occurrence AFTER the antecedent: the type range is the older rules' (it would be refused without this rule)
                for bm in _INDEX_WITH_CONSTANT.finditer(text):
                    if bm.start() > body_at >= 0 and not (tm.start() <= bm.start() < end):
                        out.append(Mutant("tie-index-constant-dropped", n, "one occurrence of the first class's index outside the tie without its constant",
                                          {n: text[:bm.start()] + f"(q0 - offset_of({bm.group(1)}))" + text[bm.end():]}))
                        break
        # one mutant per class per line is enough: the rest of the ties of the line are the same clause
    seen: set[tuple[str, int]] = set()
    unique = []
    for m in out:
        if (m.cls, m.line) not in seen or m.cls == "tie-true":
            seen.add((m.cls, m.line))
            unique.append(m)
    return [m for m in unique if any(lines[n - 1] != t for n, t in m.edits.items())]


_K_TOKEN = re.compile(r"true|false|[0-9]+|[A-Za-z_$][\w$']*|<=|>=|==|!=|&&|\|\||[-+*/%<>?:]")
_K_FLIP = {"true": "false", "false": "true", "-": "+", "+": "-", "*": "+", "/": "*", "%": "*", "<": ">", ">": "<", "<=": ">=", ">=": "<=", "&&": "||", "||": "&&",
           "==": "!="}


def k_subterm_texts(k: str) -> list[str]:
    """Every text that differs from the K expression `k` (`(p_b__1 ? 1 : 0)`, `(2 - 1)`) in ONE sub-term: a literal or an operator or a truth value changed,
    the two arms of a conditional swapped."""
    out: list[str] = []
    for m in _K_TOKEN.finditer(k):
        w = m.group(0)
        new = _K_FLIP.get(w)
        if w.isdigit():
            new = str(int(w) + 1)
        if new is not None:
            out.append(k[:m.start()] + new + k[m.end():])
        if w.isdigit() and int(w) > 0:
            out.append(k[:m.start()] + str(int(w) - 1) + k[m.end():])
    cm = re.fullmatch(r"\((.+) \? (.+) : (.+)\)", k)
    if cm is not None and cm.group(2) != cm.group(3):
        out.append(f"({cm.group(1)} ? {cm.group(3)} : {cm.group(2)})")
    return [t for t in dict.fromkeys(out) if t != k]


def _k_compound(k: str) -> bool:
    return k.startswith("(") and " " in k and _balanced_end(k, 0) == len(k)


_K_ANCHOR = re.compile(r"\(offset_of\([\w$']+\) \+ (?=\()|(?<![\w$'])0 <= (?=\()")


def k_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Question 540, item 1: a K that is a compound expression (`(p_b__1 ? 1 : 0)`, `(2 - 1)`).  `k-binding-subterm`: in the CALLER the local the shape row names as
    the offset `t` is bound to K with the actuals put for the formals (`t__6 := true ? 1 : 0`): one sub-term of that right side changed.  `k-bound-subterm`: in
    a row, a shape line or a `0 <= K` line, ONE occurrence of K (one bound of a quantified row, the shape line's, the non-negativity line's) with one sub-term changed
    and the others kept."""
    out: list[Mutant] = []
    if "k-binding-subterm" in classes:
        for q, text in enumerate(lines, 1):
            sm = _CALL_SHAPE.match(text)
            if sm is None:
                continue
            t = sm.group("t")
            bind = [(n, l) for n, l in enumerate(lines[:q - 1], 1) if re.match(rf"^\s*{re.escape(t)} := ", l)]
            if len(bind) != 1:
                continue
            n, l = bind[0]
            head, rhs = l.split(" := ", 1)
            if not re.search(r"[ ?]", rhs.strip()):
                continue  # an atom (a literal, a name): not a compound K
            for new in k_subterm_texts(f"({rhs.strip()})"):
                out.append(Mutant("k-binding-subterm", n, f"the offset of the call's range, `{rhs.strip()}`, with one sub-term changed: `{new[1:-1]}`", {n: f"{head} := {new[1:-1]}"}))
    if "k-bound-subterm" in classes:
        for n, text in enumerate(lines, 1):
            if not CLAUSE_OR_ROW_RE.match(text) or "offset_of(" not in text and "0 <= (" not in text:
                continue
            for am in _K_ANCHOR.finditer(text):
                if am.group(0).endswith("0 <= ") and not text.lstrip().startswith(("requires", "ensures")):
                    continue  # the `0 <= K` conjunct of a BODY shape row is read by no rule, for a K of any grammar (an admission, pinned in test_lint_viper.py)
                end = _balanced_end(text, am.end())
                k = text[am.end():end] if end > 0 else ""
                if not k or not _k_compound(k):
                    continue
                for new in k_subterm_texts(k):
                    out.append(Mutant("k-bound-subterm", n, f"one occurrence of the offset `{k}` with one sub-term changed: `{new}`", {n: text[:am.end()] + new + text[end:]}))
    return [m for m in out if any(lines[n - 1] != t for n, t in m.edits.items())]


_SCALAR_TIE = re.compile(r"^(?P<head>\s*requires (?P<g>hvq_[\w$']+_(?:pre|post))\(offset_of\()(?P<p>[\w$']+)\) (?P<op>[+-]) (?P<tail>.+)\) == (?P<hv>hv_[\w$']+)$")


def scalar_tie_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Record 0065 item 7 (B5): the scalar tie of an `f__wf` method, `requires hvq_p_st(offset_of(p) + e) == hv_e0_st` (the slot of the element read), `-` for a slot below the
    pointer.  Each class changes one thing of the tie's slot; the lint reads the slot's pointer, its operator, its tail (a heap-free expression over the method's formals)."""
    out: list[Mutant] = []
    method_formals: list[str] = []
    for n, text in enumerate(lines, 1):
        mm = re.match(r"^method [^\s(]+\((.*?)\)(?: returns \(.*?\))?(?: //.*)?$", text)
        if mm:
            method_formals = re.findall(r"([\w$']+):", mm.group(1))
            continue
        m = _SCALAR_TIE.match(text)
        if m is None:
            continue
        p, tail = m.group("p"), m.group("tail")

        def put(new_head_p: str, op: str, new_tail: str) -> str:
            return f"{m.group('head')}{new_head_p}) {op} {new_tail}) == {m.group('hv')}"
        if "scalar-tie-root-swapped" in classes:
            for other in method_formals:
                if other != p and other.startswith("p_"):
                    out.append(Mutant("scalar-tie-root-swapped", n, f"the slot of the tie of `{m.group('g')}` over `offset_of({other})` instead of `offset_of({p})`", {n: put(other, m.group("op"), tail)}))
        if "scalar-tie-operator" in classes:
            out.append(Mutant("scalar-tie-operator", n, f"the `{m.group('op')}` of the slot of the tie of `{m.group('g')}` replaced by `*`", {n: put(p, "*", tail)}))
        if "scalar-tie-tail-nonformal" in classes:
            out.append(Mutant("scalar-tie-tail-nonformal", n, f"the tail of the slot of the tie of `{m.group('g')}` replaced by a name that is no formal", {n: put(p, m.group("op"), "zz__9")}))
        if "scalar-tie-tail-heap" in classes:
            out.append(Mutant("scalar-tie-tail-heap", n, f"the tail of the slot of the tie of `{m.group('g')}` replaced by a heap read", {n: put(p, m.group("op"), f"{p}.v_int")}))
    return out


_STR_HEAD_SL = re.compile(r"(?<![\w$'])sl_([A-Za-z_][\w$']*): Int")


def string_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """Part B's string classes: the rows of the atom of each ghost formal `sl_<stem>` of the method (record 0075 items 3 and 5; the text the lowering writes, `part-b-vir.md` 3.1 and 3.2)."""
    out: list[Mutant] = []
    head = lines[meth.line - 1]
    for stem in _STR_HEAD_SL.findall(head):
        p, sl = f"p_{stem}", f"sl_{stem}"
        e = re.escape
        bound = re.compile(rf"^(\s*)requires \(0 <= {e(sl)}\) && \(\({e(sl)} \+ 1\) <= 18446744073709551615\)$")
        term = re.compile(rf"^(\s*)(requires|ensures) loc\(block_of\({e(p)}\), offset_of\({e(p)}\) \+ {e(sl)}\)\.v_(schar|uchar) == 0$")
        nonzero = re.compile(rf"^(\s*)(requires|ensures) forall k: Int :: \{{ loc\(block_of\({e(p)}\), k\) \}} \(\(offset_of\({e(p)}\) <= k\) && \(k < \(offset_of\({e(p)}\) \+ {e(sl)}\)\)\) ==> \(loc\(block_of\({e(p)}\), k\)\.v_(schar|uchar) != 0\)$")
        count = re.compile(rf"\(offset_of\({e(p)}\) \+ \({e(sl)} \+ 1\)\)")
        counted = False
        for n in meth.rows:
            text = lines[n - 1]
            if bound.match(text):
                if "string-bound-dropped" in classes:
                    out.append(Mutant("string-bound-dropped", n, f"{meth.name}: the bound row of `{sl}` dropped", drops={n}))
                if "string-bound-lt" in classes:
                    out.append(Mutant("string-bound-lt", n, f"{meth.name}: the bound row of `{sl}` with `<`", {n: text.replace(") <= 18446744073709551615)", ") < 18446744073709551615)")}))
                if "string-bound-max" in classes:
                    out.append(Mutant("string-bound-max", n, f"{meth.name}: the bound row of `{sl}` at 4294967295", {n: text.replace("18446744073709551615", "4294967295")}))
            elif term.match(text):
                if "string-term-dropped" in classes:
                    out.append(Mutant("string-term-dropped", n, f"{meth.name}: a terminator row of `{p}` dropped", drops={n}))
                if "string-term-moved" in classes:
                    out.append(Mutant("string-term-moved", n, f"{meth.name}: a terminator row of `{p}` at `{sl} + 1`", {n: text.replace(f"+ {sl})", f"+ ({sl} + 1))", 1)}))
                if "string-term-ne" in classes:
                    out.append(Mutant("string-term-ne", n, f"{meth.name}: a terminator row of `{p}` with `!=`", {n: text.replace(" == 0", " != 0")}))
            elif nonzero.match(text):
                if "string-nonzero-dropped" in classes:
                    out.append(Mutant("string-nonzero-dropped", n, f"{meth.name}: a nonzero row of `{p}` dropped", drops={n}))
                if "string-nonzero-reach" in classes:
                    out.append(Mutant("string-nonzero-reach", n, f"{meth.name}: a nonzero row of `{p}` up to `{sl} + 1`", {n: text.replace(f"(offset_of({p}) + {sl})", f"(offset_of({p}) + ({sl} + 1))", 1)}))
                if "string-nonzero-eq" in classes:
                    out.append(Mutant("string-nonzero-eq", n, f"{meth.name}: a nonzero row of `{p}` with `==`", {n: text.replace(" != 0)", " == 0)")}))
            elif not counted and text.lstrip().startswith("requires forall") and count.search(text) and ".v_" in text and "acc(" in text:
                counted = True
                if "string-count-short" in classes:
                    out.append(Mutant("string-count-short", n, f"{meth.name}: the value-permission row of `{p}` at the count `{sl}`", {n: count.sub(f"(offset_of({p}) + {sl})", text, 1)}))
        if "string-formal-dropped" in classes:
            new = re.sub(rf"\s*{re.escape(sl)}: Int,", "", head, count=1)
            if new != head:
                out.append(Mutant("string-formal-dropped", meth.line, f"{meth.name}: the ghost formal `{sl}` dropped from the head", {meth.line: new}))
    return out


# the rows of the literal blocks, as the lowering writes them (part-c-vir.md 2.2 and 2.3; il-analyst-c3 report 1 items 5 and 6); each regex reads one row, `k` the literal
_L = r"LIT_(?P<k>[0-9]+)\(\)"
_Q = rf"forall k: Int :: \{{ loc\(block_of\(LIT_(?P<k>[0-9]+)\(\)\), k\) \}} \(\(offset_of\(LIT_(?P=k)\(\)\) <= k\) && \(k < \(offset_of\(LIT_(?P=k)\(\)\) \+ (?P<n>[0-9]+)\)\)\) ==> "
LIT_FACTS_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures) \(\({_L} == loc\(block_of\(LIT_(?P=k)\(\)\), offset_of\(LIT_(?P=k)\(\)\)\)\) && \(0 <= offset_of\(LIT_(?P=k)\(\)\)\)\) && "
                           rf"\(\(\(offset_of\(LIT_(?P=k)\(\)\) \+ (?P<n>[0-9]+)\) <= len\(block_of\(LIT_(?P=k)\(\)\)\)\) && \(lvloc\(block_of\(LIT_(?P=k)\(\)\)\) == loc\(block_of\(LIT_(?P=k)\(\)\), \(-2\)\)\)\)$")
LIT_PERM_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant|assert) {_Q}acc\(loc\(block_of\(LIT_(?P=k)\(\)\), k\)\.(?P<f>[vd]_schar), write / (?P<d>[0-9]+)\)$")
LIT_FLAG_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) {_Q}loc\(block_of\(LIT_(?P=k)\(\)\), k\)\.d_schar$")
LIT_VALUE_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) loc\(block_of\({_L}\), offset_of\(LIT_(?P=k)\(\)\) \+ (?P<j>[0-9]+)\)\.v_schar == (?P<c>[0-9]+|\(-[0-9]+\))$")
LIT_LIVE_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) acc\(lvloc\(block_of\({_L}\)\)\.lv, write / (?P<d>[0-9]+)\)$")
LIT_RETURN_LIVE = re.compile(rf"^(?P<ind>\s*)assert perm\(lvloc\(block_of\({_L}\)\)\.lv\) >= \(write / (?P<d>[0-9]+)\)$")
LIT_CAP = re.compile(r"^(?P<head>\s*[A-Za-z_$][\w$']* := \()\((?P<x>[^<>?:]*?) < \(write / (?P<d>[0-9]+)\)\) \? (?P=x) : \(write / (?P=d)\)\) / (?P<n>[0-9]+)$")
LIT_GHOST = re.compile(r"^(?P<ind>\s+)(?P<t>t__[0-9]+) := (?P<n>[0-9]+)$")
LIT_ENDS = re.compile(r"offset_of\(LIT_(?P<k>[0-9]+)\(\)\) \+ (?P<n>[0-9]+)")
LIT_GUARD = re.compile(rf"^(?P<ind>\s*)assert \({_L} != null\) ==> \(perm\(lvloc\(block_of\(LIT_(?P=k)\(\)\)\)\.lv\) > none\)$")
LIT_DECL = re.compile(r"^\s*function LIT_([0-9]+)\(\): Ref$")


def literal_runs(lines: list[str], owner: dict[int, "Method"]) -> list[list[tuple[int, int, str]]]:
    """The runs of return rows (consecutive `assert` rows of a literal's group: the value- and flag-permission rows and the liveness row), each a list of (line, literal, kind `V`/`D`/`L`)."""
    runs: list[list[tuple[int, int, str]]] = []
    cur: list[tuple[int, int, str]] = []
    for n, text in enumerate(lines, start=1):
        m = LIT_PERM_ROW.match(text)
        if m is not None and m.group("kw") != "assert":
            m = None
        live = LIT_RETURN_LIVE.match(text) if m is None else None
        if (m is not None or live is not None) and n in owner:
            k = int((m or live).group("k"))
            kind = "L" if live is not None else ("V" if m.group("f") == "v_schar" else "D")
            cur.append((n, k, kind))
        elif cur:
            runs.append(cur)
            cur = []
    if cur:
        runs.append(cur)
    return runs


def only_held_mutants(lines: list[str], meths: list["Method"], owner: dict[int, "Method"], declared: list[int], runs: list[list[tuple[int, int, str]]]) -> list[Mutant]:
    """`lit-return-only-held`: for each method with a body that holds a literal (it has return rows), is called by the entry only and has no loop that carries a group, and for each declared literal it does not hold, the rows of that
    literal added everywhere a holder carries them (the facts row among the `requires`, the group in `requires` and `ensures`, the three return rows in every run), each at its place in id order, so that the literal is named by the
    return rows alone and the old rules (which counted return rows as uses) accept the program."""
    ps = next((m for m in meths if m.name == "program_start"), None)
    if ps is None:
        return []
    ps_rows: dict[int, dict[str, list[tuple[int, str]]]] = {}
    for n in range(ps.line, len(lines) + 1):
        if n in owner and owner[n].name != "program_start":
            break
        text = lines[n - 1]
        if "LIT_" not in text:
            continue
        fm = LIT_FACTS_ROW.match(text)
        if fm is not None:
            ps_rows.setdefault(int(fm.group("k")), {}).setdefault("facts", []).append((n, text.strip()[len("ensures "):]))
            continue
        km = re.search(r"LIT_([0-9]+)\(\)", text)
        if km is not None and text.lstrip().startswith("ensures "):
            ps_rows.setdefault(int(km.group(1)), {}).setdefault("group", []).append((n, text.strip()[len("ensures "):]))
    callers: dict[str, set[str]] = {}
    entry = ""
    for n, text in enumerate(lines, start=1):
        if n not in owner:
            continue
        if text.strip() == "program_start()":
            entry = owner[n].name
        cm = re.match(r"^\s+(?:[A-Za-z_$][\w$']*(?:, [A-Za-z_$][\w$']*)* := )?(f_[\w$']+)\(", text)
        if cm is not None:
            callers.setdefault(cm.group(1), set()).add(owner[n].name)
    out: list[Mutant] = []
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf") or meth.name in ("program_start", entry) or callers.get(meth.name, set()) - {entry}:
            continue
        span = [n for n in range(meth.line, len(lines) + 1) if owner.get(n) is meth]
        mruns = [r for r in runs if r[0][0] in set(span)]
        if not mruns or any(lines[n - 1].lstrip().startswith("invariant ") and "LIT_" in lines[n - 1] for n in span):
            continue
        reqs = [n for n in span if lines[n - 1].lstrip().startswith("requires ") and "LIT_" in lines[n - 1]]
        enss = [n for n in span if lines[n - 1].lstrip().startswith("ensures ") and "LIT_" in lines[n - 1]]
        facts = {int(LIT_FACTS_ROW.match(lines[n - 1]).group("k")): n for n in reqs if LIT_FACTS_ROW.match(lines[n - 1])}
        groups: dict[int, list[int]] = {}
        groups_e: dict[int, list[int]] = {}
        for rows, acc in ((reqs, groups), (enss, groups_e)):
            for n in rows:
                if not LIT_FACTS_ROW.match(lines[n - 1]):
                    acc.setdefault(int(re.search(r"LIT_([0-9]+)\(\)", lines[n - 1]).group(1)), []).append(n)
        held = sorted(facts)
        if not held or sorted(groups) != held or sorted(groups_e) != held:
            continue
        for j in declared:
            if j in held or j not in ps_rows or "facts" not in ps_rows[j]:
                continue

            def place(by_id: dict[int, list[int]], first_of: int) -> int:
                """The line after which the rows of `j` go: after the last row of the greatest held id below `j`, else just before the first row of the least id above."""
                lower = [k for k in by_id if k < j]
                if lower:
                    return by_id[max(lower)][-1]
                return by_id[min(by_id)][0] - 1

            ins: list[tuple[int, str, int]] = []
            ind = "  "
            ins.append((place({k: [v] for k, v in facts.items()}, 0), f"{ind}requires {ps_rows[j]['facts'][0][1]}", next(iter(facts.values()))))
            after = place(groups, 0)
            ins += [(after, f"{ind}requires {t}", groups[held[0]][0]) for _n, t in ps_rows[j]["group"]]
            after = place(groups_e, 0)
            ins += [(after, f"{ind}ensures {t}", groups_e[held[0]][0]) for _n, t in ps_rows[j]["group"]]
            live = next(t for _n, t in ps_rows[j]["group"] if t.startswith("acc(lvloc("))
            share = re.search(r"write / ([0-9]+)\)$", live).group(1)
            for run in mruns:
                byk: dict[int, list[tuple[int, int, str]]] = {}
                for item in run:
                    byk.setdefault(item[1], []).append(item)
                lower = [k for k in byk if k < j]
                after = byk[max(lower)][-1][0] if lower else byk[min(byk)][0][0] - 1
                rind = re.match(r"^\s*", lines[run[0][0] - 1]).group(0)
                v_t = next(t for _n, t in ps_rows[j]["group"] if ".v_schar, write" in t)
                d_t = next(t for _n, t in ps_rows[j]["group"] if ".d_schar, write" in t)
                tmpl = {c: next(n for n, _k, cc in byk[min(byk)] if cc == c) for c in "VDL"}
                ins += [(after, f"{rind}assert {v_t}", tmpl["V"]), (after, f"{rind}assert {d_t}", tmpl["D"]),
                        (after, f"{rind}assert perm(lvloc(block_of(LIT_{j}())).lv) >= (write / {share})", tmpl["L"])]
            out.append(Mutant("lit-return-only-held", meth.line, f"{meth.name}: the literal LIT_{j} added to a holder of {held} (its rows and its return rows)", inserts=ins))
    return out


def lit_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The literal classes (record 0075 items 8 to 10 and 18; the rows of `lit_mutate`'s docstring entry): one row of a literal block changed at a time, in the methods the scope names (`program_start` only under `trusted`)."""
    declared = sorted(int(m.group(1)) for l in lines if (m := LIT_DECL.match(l)))
    if not declared:
        return []
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    holders: dict[int, set[str]] = {}  # the methods that state each literal (a row of a `requires`, an `ensures` or an invariant)
    for n, text in enumerate(lines, start=1):
        if n in owner and re.match(r"^\s*(requires|ensures|invariant) ", text):
            for k in re.findall(r"LIT_([0-9]+)\(\)", text):
                holders.setdefault(int(k), set()).add(owner[n].name)
    out: list[Mutant] = []

    def want(c: str) -> bool:
        return c in classes

    def another(k: int) -> int:
        return next(j for j in declared if j != k) if len(declared) > 1 else k

    for n, text in enumerate(lines, start=1):
        m = owner.get(n)
        if m is None or "LIT_" not in text and "(write /" not in text and not LIT_GHOST.match(text):
            continue
        if scope != "contracts" and m.has_body:
            continue
        tag = m.name
        if (fm := LIT_FACTS_ROW.match(text)) is not None:
            k = int(fm.group("k"))
            if want("lit-facts-dropped"):
                out.append(Mutant("lit-facts-dropped", n, f"{tag}: the facts row of LIT_{k} dropped", drops={n}))
            if want("lit-facts-count"):
                out.append(Mutant("lit-facts-count", n, f"{tag}: the facts row of LIT_{k} with one cell more", {n: text.replace(f"+ {fm.group('n')})", f"+ {int(fm.group('n')) + 1})", 1)}))
            if want("lit-facts-bound-lt"):
                out.append(Mutant("lit-facts-bound-lt", n, f"{tag}: the facts row of LIT_{k} with `<` for `<=`", {n: text.replace(") <= len(", ") < len(", 1)}))
            if want("lit-facts-liveness"):
                out.append(Mutant("lit-facts-liveness", n, f"{tag}: the facts row of LIT_{k} with the liveness cell (-1)", {n: text.replace("(-2)", "(-1)", 1)}))
            if want("lit-literal-swapped") and len(declared) > 1:
                out.append(Mutant("lit-literal-swapped", n, f"{tag}: the facts row of LIT_{k} over LIT_{another(k)}", {n: text.replace(f"LIT_{k}()", f"LIT_{another(k)}()")}))
            continue
        row = None
        for kind, rx in (("perm", LIT_PERM_ROW), ("flag", LIT_FLAG_ROW), ("value", LIT_VALUE_ROW), ("live", LIT_LIVE_ROW), ("retlive", LIT_RETURN_LIVE)):
            row = rx.match(text)
            if row is not None:
                break
        if row is not None:
            k = int(row.group("k"))
            is_return = text.lstrip().startswith("assert ")
            is_start = m.name == "program_start"
            if is_return:
                if want("lit-return-row-dropped"):
                    out.append(Mutant("lit-return-row-dropped", n, f"{tag}: a return row of LIT_{k} dropped", drops={n}))
                if want("lit-return-row-doubled"):
                    out.append(Mutant("lit-return-row-doubled", n, f"{tag}: a return row of LIT_{k} stated twice", double_after=n))
                if kind in ("perm", "retlive") and want("lit-return-share"):
                    d = int(row.group("d"))
                    out.append(Mutant("lit-return-share", n, f"{tag}: a return row of LIT_{k} at `write / {d + 1}`", {n: text.replace(f"write / {d})", f"write / {d + 1})", 1)}))
                if kind == "retlive" and want("lit-return-whole"):
                    out.append(Mutant("lit-return-whole", n, f"{tag}: the liveness return row of LIT_{k} at the whole permission", {n: re.sub(r">= \(write / [0-9]+\)", ">= write", text)}))
                continue
            if want("lit-group-row-dropped"):
                out.append(Mutant("lit-group-row-dropped", n, f"{tag}: a {kind} row of the group of LIT_{k} dropped", drops={n}))
            if want("lit-group-row-doubled"):
                out.append(Mutant("lit-group-row-doubled", n, f"{tag}: a {kind} row of the group of LIT_{k} stated twice", double_after=n))
            if kind in ("perm", "live"):
                d = int(row.group("d"))
                if want("lit-share-larger"):
                    out.append(Mutant("lit-share-larger", n, f"{tag}: a {kind} row of LIT_{k} at `write / {max(d - 1, 1)}`", {n: text.replace(f"write / {d})", f"write / {max(d - 1, 1)})", 1)}))
                if want("lit-share-smaller"):
                    out.append(Mutant("lit-share-smaller", n, f"{tag}: a {kind} row of LIT_{k} at `write / {d + 1}`", {n: text.replace(f"write / {d})", f"write / {d + 1})", 1)}))
                if want("lit-share-whole"):
                    out.append(Mutant("lit-share-whole", n, f"{tag}: a {kind} row of LIT_{k} at the whole permission", {n: text.replace(f", write / {d})", ")", 1)}))
            if kind in ("perm", "flag"):
                cells = int(row.group("n"))
                if want("lit-count-more"):
                    out.append(Mutant("lit-count-more", n, f"{tag}: a {kind} row of LIT_{k} over one cell more", {n: text.replace(f"+ {cells}))", f"+ {cells + 1}))", 1)}))
                if want("lit-count-less") and cells > 1:
                    out.append(Mutant("lit-count-less", n, f"{tag}: a {kind} row of LIT_{k} over one cell less", {n: text.replace(f"+ {cells}))", f"+ {cells - 1}))", 1)}))
            if kind == "perm" and want("lit-field-swapped"):
                f = row.group("f")
                out.append(Mutant("lit-field-swapped", n, f"{tag}: a permission row of LIT_{k} over the other field", {n: text.replace(f".{f},", ".%s_schar," % ("d" if f.startswith("v") else "v"), 1)}))
            if kind == "value":
                c = row.group("c")
                value = int(c.strip("()"))
                others = holders.get(k, set()) - {m.name}
                if want("lit-value-changed") and (not is_start or others):
                    new = value + 1 if value < 127 else value - 1
                    out.append(Mutant("lit-value-changed", n, f"{tag}: the byte of a value row of LIT_{k} as {new}", {n: text[:text.rindex("== ") + 3] + (f"({new})" if new < 0 else str(new))}))
                if want("lit-value-moved"):
                    j = int(row.group("j"))
                    out.append(Mutant("lit-value-moved", n, f"{tag}: a value row of LIT_{k} at the cell {j + 1}", {n: text.replace(f"+ {j}).v_schar", f"+ {j + 1}).v_schar", 1)}))
            if want("lit-literal-swapped") and len(declared) > 1:
                out.append(Mutant("lit-literal-swapped", n, f"{tag}: a {kind} row of LIT_{k} over LIT_{another(k)}", {n: text.replace(f"LIT_{k}()", f"LIT_{another(k)}()")}))
            continue
        if (cm := LIT_CAP.match(text)) is not None:
            d = int(cm.group("d"))
            if want("lit-cap-share"):
                out.append(Mutant("lit-cap-share", n, f"{tag}: the cap of a lent amount at `write / {d + 1}`", {n: text.replace(f"write / {d})", f"write / {d + 1})")}))
            if want("lit-cap-swapped"):
                x = cm.group("x")
                out.append(Mutant("lit-cap-swapped", n, f"{tag}: the cap's branches swapped", {n: f"{cm.group('head')}(({x} < (write / {d})) ? (write / {d}) : {x}) / {cm.group('n')}"}))
            continue
        if (gm := LIT_GUARD.match(text)) is not None and want("lit-guard-literal") and len(declared) > 1:
            k = int(gm.group("k"))
            out.append(Mutant("lit-guard-literal", n, f"{tag}: the liveness of a guarded row over LIT_{another(k)}", {n: text.replace(f"perm(lvloc(block_of(LIT_{k}", f"perm(lvloc(block_of(LIT_{another(k)}")}))
            continue
        if ("str_fz_" in text or "wildcard" in text) and want("lit-search-end"):
            for em in LIT_ENDS.finditer(text):
                for new in (int(em.group("n")) + 1, int(em.group("n")) - 1):
                    if new >= 1:
                        out.append(Mutant("lit-search-end", n, f"{tag}: the end of a search over LIT_{em.group('k')} at `+ {new}`", {n: text[:em.start("n")] + str(new) + text[em.end("n"):]}))
            continue
    for n, text in enumerate(lines, start=1):
        m = owner.get(n)
        if m is None or (scope != "contracts" and m.has_body):
            continue
        vm = LIT_VALUE_ROW.match(text)
        if vm is not None and want("lit-value-offset-literal") and len(declared) > 1:
            k = int(vm.group("k"))
            out.append(Mutant("lit-value-offset-literal", n, f"{m.name}: a value row of LIT_{k} with the offset of LIT_{another(k)}", {n: text.replace(f"offset_of(LIT_{k}())", f"offset_of(LIT_{another(k)}())", 1)}))
    if scope == "contracts" and (want("lit-return-run-dropped") or want("lit-return-only-held")):
        runs = literal_runs(lines, owner)
        for run in runs:
            if want("lit-return-run-dropped"):
                out.append(Mutant("lit-return-run-dropped", run[0][0], f"{owner[run[0][0]].name}: a run of return rows ({len(run)} rows) dropped", drops={n for n, _k, _c in run}))
        if want("lit-return-only-held"):
            out += only_held_mutants(lines, meths, owner, declared, runs)
    if want("lit-ghost-length"):
        # the constant ghost length of a literal string argument: the binding `g := <n>` of the temporary a call passes for a callee's ghost formal `sl_<stem>`, where the pointer is bound to a literal's address just above
        formals: dict[str, list[str]] = {}
        for text in lines:
            hm = re.match(r"^method ([^\s(]+)\((.*?)\)(?: returns .*)?(?: //.*)?$", text)
            if hm is not None:
                formals[hm.group(1)] = [f.split(":")[0].strip() for f in hm.group(2).split(",") if f.strip()]
        seen: set[int] = set()
        for n, text in enumerate(lines, start=1):
            cm = re.match(r"^\s+(?:t__[0-9]+ := )?(f_[\w$']+)\((.*)\)$", text)
            if cm is None or cm.group(1) not in formals or n not in owner or (scope != "contracts" and owner[n].has_body):
                continue
            args = [a.strip() for a in cm.group(2).split(",")]
            for i, name in enumerate(formals[cm.group(1)]):
                if not name.startswith("sl_") or i >= len(args):
                    continue
                for j in range(n - 1, max(n - 40, 0), -1):
                    gh = re.match(rf"^(?P<ind>\s+)(?P<t>{re.escape(args[i])}) := (?P<n>[0-9]+)$", lines[j - 1])
                    if gh is not None:
                        if j not in seen and any(re.match(r"^\s+t__[0-9]+ := (LIT_[0-9]+\(\)|loc\(block_of\(LIT_[0-9]+\(\)\), offset_of\(LIT_[0-9]+\(\)\) \+ [0-9]+\))$", lines[q - 1]) for q in range(max(j - 3, 1), j)):
                            seen.add(j)
                            v = int(gh.group("n"))
                            for new in (v + 1, v - 1):
                                if new >= 0:
                                    out.append(Mutant("lit-ghost-length", j, f"{owner[n].name}: the ghost length of a literal argument as {new}", {j: f"{gh.group('ind')}{gh.group('t')} := {new}"}))
                        break
    return out


# the rows of the read-only blocks, as the lowering writes them (part-c2-vir.md 2.2 and 2.4); each regex reads one row, `g` the block
_G = r"(?P<g>GB_[A-Za-z0-9_$']+)\(\)"
_RQ = rf"forall k: Int :: \{{ loc\((?P=g)\(\), k\) \}} \(\((?P<lo>[0-9]+) <= k\) && \(k < (?P<n>[0-9]+)\)\) ==> "
RO_PERM_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant|assert) forall k: Int :: \{{ loc\({_G}, k\) \}} \(\(0 <= k\) && \(k < (?P<n>[0-9]+)\)\) ==> acc\(loc\((?P=g)\(\), k\)\.(?P<f>[vd]_[a-z]+), write / (?P<d>[0-9]+)\)$")
RO_FLAG_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) forall k: Int :: \{{ loc\({_G}, k\) \}} \(\(0 <= k\) && \(k < (?P<n>[0-9]+)\)\) ==> loc\((?P=g)\(\), k\)\.d_[a-z]+$")
RO_VALUE_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) loc\({_G}, (?P<j>[0-9]+)\)\.v_(?P<f>[a-z]+) == (?P<c>[0-9]+|\(-[0-9]+\))$")
RO_REST_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) forall k: Int :: \{{ loc\({_G}, k\) \}} \((?P<lo>[0-9]+) <= k\) && \(k < (?P<n>[0-9]+)\)\) ==> \(loc\((?P=g)\(\), k\)\.v_[a-z]+ == 0\)$".replace("\\((?P<lo>", "\\(\\((?P<lo>"))
RO_LIVE_ROW = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) acc\(lvloc\({_G}\)\.lv, write / (?P<d>[0-9]+)\)$")
RO_RETURN_LIVE = re.compile(rf"^(?P<ind>\s*)assert perm\(lvloc\({_G}\)\.lv\) >= \(write / (?P<d>[0-9]+)\)$")
RO_TAG = re.compile(r"^(?P<ind>\s*)// cerastes:read-only-global (?P<g>GB_[A-Za-z0-9_$']+)$")
RO_ADDR = re.compile(r"^(?P<ind>\s*)(?P<a>ga_[A-Za-z0-9_$']+) := loc\((?P<g>GB_[A-Za-z0-9_$']+)\(\), 0\)$")


def ro_runs(lines: list[str], owner: dict[int, "Method"]) -> list[list[tuple[int, str, str]]]:
    """The runs of the rows a holder asserts of a tagged block (consecutive `assert` rows: the two quantified permission rows and the liveness row), each a list of (line, block, kind `V`/`D`/`L`)."""
    runs: list[list[tuple[int, str, str]]] = []
    cur: list[tuple[int, str, str]] = []
    for n, text in enumerate(lines, start=1):
        m = RO_PERM_ROW.match(text)
        if m is not None and m.group("kw") != "assert":
            m = None
        live = RO_RETURN_LIVE.match(text) if m is None else None
        if (m is not None or live is not None) and n in owner:
            cur.append((n, (m or live).group("g"), "L" if live is not None else ("V" if m.group("f").startswith("v_") else "D")))
        elif cur:
            runs.append(cur)
            cur = []
    if cur:
        runs.append(cur)
    return runs


# The one store the lint lets through a read-only block's address (record 0078 item 3; RO5): the row in front of it changed, or parted from it.
RO_CAST_ROW = re.compile(r"^(?P<i>\s*)assert !\(\(perm\((?P<r>[\w$']+)\.v_(?P<t>[\w$']+)\) != write\) \|\| \(perm\((?P=r)\.d_(?P=t)\) != write\)\)$")


def ro_cast_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    """Each store through a local tied to a tagged block, with its row dropped, weakened, over another local or another field, parted from it by an assignment of the local, mapped to another category, with the
    receiver made an expression, with permission given to that local, with the method's freeze between the row and it, or with a second statement on its line."""
    tags = {m.group(1) for text in lines if (m := re.match(r"\s*//[ \t]*cerastes:read-only-global[ \t]+GB_([\w$']+)", text))}
    if not tags:
        return []
    block = re.compile(r"(?<![\w$'])(?:GB|ga)_(?:" + "|".join(map(re.escape, sorted(tags))) + r")(?![\w$'])")
    out: list[Mutant] = []
    tied: set[str] = set()
    freezes: list[int] = []  # the freeze lines of the method so far
    for n, text in enumerate(lines, start=1):
        if text.startswith("method "):
            tied = set()
            freezes = []
        if re.match(r"\s*exhale acc\([\w$']+\.v_[\w$']+, write / 2\) && acc\(", text):
            freezes.append(n)
        am = re.match(r"\s*(?P<l>[\w$']+) := (?P<e>.+)$", text)
        if am is not None and (block.search(am.group("e")) or any(w in tied for w in re.findall(r"[A-Za-z_][\w$']*", am.group("e")))):
            tied.add(am.group("l"))
        rm = RO_CAST_ROW.match(text)
        if rm is None or rm.group("r") not in tied or not lines[n].lstrip().startswith(f"{rm.group('r')}.v_{rm.group('t')} := "):
            continue
        ind, r, t = rm.group("i"), rm.group("r"), rm.group("t")
        row = lambda recv, field, r=r, ind=ind: f"{ind}assert !((perm({recv}.v_{field}) != write) || (perm({recv}.d_{field}) != write))"
        if "ro-cast-row-dropped" in classes:
            out.append(Mutant("ro-cast-row-dropped", n, f"the row at {n} of a store through `{r}` dropped", drops={n}))
        if "ro-cast-row-weakened" in classes:
            v, d = f"perm({r}.v_{t})", f"perm({r}.d_{t})"
            for what, new in (("at the half", f"!(({v} < (write / 2)) || ({d} < (write / 2)))"), ("with a disjunct", f"!(({v} != write) || ({d} != write)) || true"),
                              ("with a conjunct", f"!((({v} != write) || ({d} != write)) && false)"), ("conditional", f"false ==> !(({v} != write) || ({d} != write))"), ("of the value alone", f"!(({v} != write))")):
                out.append(Mutant("ro-cast-row-weakened", n, f"the row at {n} {what}", {n: f"{ind}assert {new}"}))
        if "ro-cast-row-foreign" in classes:
            out.append(Mutant("ro-cast-row-foreign", n, f"the row at {n} over another local", {n: row("v_other__9", t)}))
        if "ro-cast-row-field" in classes:
            out.append(Mutant("ro-cast-row-field", n, f"the row at {n} over another field", {n: row(r, t + "_other")}))
        if "ro-cast-reassigned" in classes:
            out.append(Mutant("ro-cast-reassigned", n, f"`{r}` assigned between the row at {n} and its store", inserts=[(n, f"{ind}{r} := {r}", 0)]))
        if "ro-cast-category" in classes and map_text is not None:
            out.append(Mutant("ro-cast-category", n, f"the row at {n} mapped to another category", retags={n: ("conversion", "another message")}))
        if "ro-cast-receiver" in classes:
            sm = re.match(rf"(?P<i>\s*){re.escape(r)}(?P<rest>\.v_.*)$", lines[n])
            out.append(Mutant("ro-cast-receiver", n + 1, f"the receiver of the store at {n + 1} made an expression", {n + 1: f"{sm.group('i')}loc(block_of({r}), offset_of({r}) + 0){sm.group('rest')}"}))
        if "ro-cast-given" in classes:
            both = f"inhale acc({r}.v_{t}, write / 2) && acc({r}.d_{t}, write / 2) // cerastes:inhale-ok 0032 mutant"
            out.append(Mutant("ro-cast-given", n, f"a tagged `inhale` over `{r}` before the row at {n}", inserts=[(n - 1, ind + both, 0)]))
            out.append(Mutant("ro-cast-given", n, f"an `assume` over `{r}` before the row at {n}", inserts=[(n - 1, f"{ind}assume perm({r}.v_{t}) == write // cerastes:inhale-ok 0032 mutant", 0)]))
            if lines[n - 2].strip() and "//" not in lines[n - 2]:
                out.append(Mutant("ro-cast-given", n - 1, f"a tagged `inhale` over `{r}` behind the statement at {n - 1}", {n - 1: f"{lines[n - 2]} {both}"}))
        if "ro-cast-freeze-between" in classes and freezes:
            # the row moved above the freeze's row and the store below its `exhale`: an accepted freeze between the two
            f = freezes[-1]
            if f < n and lines[n + 1].lstrip().startswith(f"{r}.d_{t} := "):
                out.append(Mutant("ro-cast-freeze-between", n, f"the freeze at {f} stands between the row at {n} and its store", drops={n, n + 1, n + 2},
                                  inserts=[(f - 2, lines[n - 1], n), (f, lines[n], n + 1), (f, lines[n + 1], n + 2)], carry=True))
        if "ro-cast-two-statements" in classes:
            value = lines[n].split(" := ", 1)[1]
            out.append(Mutant("ro-cast-two-statements", n + 1, f"a second store on the line of the store at {n + 1}", {n + 1: f"{lines[n]} v_other__9.v_{t} := {value}"}))
            out.append(Mutant("ro-cast-two-statements", n + 1, f"`{r}` assigned on the line of the store at {n + 1}", {n + 1: f"{lines[n]} {r} := {r}"}))
            if lines[n + 1].lstrip().startswith(f"{r}.d_{t} := "):
                out.append(Mutant("ro-cast-two-statements", n + 2, f"a second store on the line of the flag's store at {n + 2}", {n + 2: f"{lines[n + 1]} v_other__9.v_{t} := {value}"}))
    return out


def ro_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The read-only classes: one row of a tagged block changed at a time, in the methods the scope names (`program_start` only under `trusted`)."""
    tags = [(n, m.group("g")) for n, text in enumerate(lines, start=1) if (m := RO_TAG.match(text))]
    if not tags:
        return []
    tagged = [g for _n, g in tags]
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    holders: dict[str, set[str]] = {}
    for n, text in enumerate(lines, start=1):
        if n in owner and re.match(r"^\s*(requires|ensures|invariant) ", text):
            for g in re.findall(r"(GB_[A-Za-z0-9_$']+)\(\)", text):
                holders.setdefault(g, set()).add(owner[n].name)
    out: list[Mutant] = []

    def want(c: str) -> bool:
        return c in classes

    def another(g: str) -> str:
        return next((x for x in tagged if x != g), g)

    for n, tg in tags:
        if want("ro-tag-dropped"):
            out.append(Mutant("ro-tag-dropped", n, f"the tag of {tg} removed", drops={n}))
        if want("ro-tag-doubled"):
            out.append(Mutant("ro-tag-doubled", n, f"the tag of {tg} stated twice", double_after=n))
    groups: dict[tuple[str, str, str], list[int]] = {}  # (method, clause kind, block) -> its group rows
    for n, text in enumerate(lines, start=1):
        m = owner.get(n)
        if m is None or "GB_" not in text:
            continue
        if scope != "contracts" and m.has_body:
            continue
        tag = m.name
        row = None
        for kind, rx in (("perm", RO_PERM_ROW), ("flag", RO_FLAG_ROW), ("value", RO_VALUE_ROW), ("rest", RO_REST_ROW), ("live", RO_LIVE_ROW)):
            row = rx.match(text)
            if row is not None and row.group("kw") != "assert":
                break
            row = None
        if row is None:
            continue
        g = row.group("g")
        is_start = m.name == "program_start"
        groups.setdefault((m.name, row.group("kw"), g), []).append(n)
        if want("ro-group-row-dropped"):
            out.append(Mutant("ro-group-row-dropped", n, f"{tag}: a {kind} row of the group of {g} dropped", drops={n}))
        if want("ro-group-row-doubled"):
            out.append(Mutant("ro-group-row-doubled", n, f"{tag}: a {kind} row of the group of {g} stated twice", double_after=n))
        if kind in ("perm", "live"):
            d = int(row.group("d"))
            if want("ro-share-whole"):
                out.append(Mutant("ro-share-whole", n, f"{tag}: a {kind} row of {g} at the whole permission", {n: text.replace(f", write / {d})", ")", 1)}))
            if want("ro-share-smaller"):
                out.append(Mutant("ro-share-smaller", n, f"{tag}: a {kind} row of {g} at `write / {d + 1}`", {n: text.replace(f"write / {d})", f"write / {d + 1})", 1)}))
            if want("ro-share-larger"):
                out.append(Mutant("ro-share-larger", n, f"{tag}: a {kind} row of {g} at `write / {d - 1}`", {n: text.replace(f"write / {d})", f"write / {max(d - 1, 1)})", 1)}))
        if kind in ("perm", "flag", "rest"):
            cells = int(row.group("n"))
            if want("ro-count-more"):
                out.append(Mutant("ro-count-more", n, f"{tag}: a {kind} row of {g} over one cell more", {n: text.replace(f"(k < {cells})", f"(k < {cells + 1})", 1)}))
            if want("ro-count-less") and cells > 1:
                out.append(Mutant("ro-count-less", n, f"{tag}: a {kind} row of {g} over one cell less", {n: text.replace(f"(k < {cells})", f"(k < {cells - 1})", 1)}))
        if kind == "rest" and want("ro-rest-bound") and int(row.group("lo")) > 0:
            lo = int(row.group("lo"))
            out.append(Mutant("ro-rest-bound", n, f"{tag}: the zero rest of {g} from the cell {lo - 1}", {n: text.replace(f"(({lo} <= k)", f"(({lo - 1} <= k)", 1)}))
        if kind == "value":
            c = int(row.group("c").strip("()"))
            others = holders.get(g, set()) - {"program_start"}
            # a scalar block's `program_start` value is `ro-cell-value-changed`'s: it tells a holder by the group's rows, where a facts row alone names the block too
            if want("ro-value-changed") and (not is_start or others and g not in ro_cell_blocks(lines)):
                new = c + 1 if c < 127 else c - 1
                out.append(Mutant("ro-value-changed", n, f"{tag}: the value row {row.group('j')} of {g} as {new}", {n: text[:text.rindex("== ") + 3] + (f"({new})" if new < 0 else str(new))}))
            if want("ro-value-moved"):
                j = int(row.group("j"))
                out.append(Mutant("ro-value-moved", n, f"{tag}: a value row of {g} at the cell {j + 1}", {n: text.replace(f"{g}(), {j})", f"{g}(), {j + 1})", 1)}))
        if kind == "perm" and want("ro-field-swapped"):
            f = row.group("f")
            out.append(Mutant("ro-field-swapped", n, f"{tag}: a permission row of {g} over the other field", {n: text.replace(f".{f},", ".%s," % (("d" if f.startswith("v") else "v") + f[1:]), 1)}))
        if want("ro-block-swapped") and len(tagged) > 1:
            out.append(Mutant("ro-block-swapped", n, f"{tag}: a {kind} row of {g} over {another(g)}", {n: text.replace(f"{g}()", f"{another(g)}()")}))
    if want("ro-group-dropped"):
        for (mname, kw, g), rows in groups.items():
            if kw != "invariant":
                out.append(Mutant("ro-group-dropped", rows[0], f"{mname}: the group of {g} dropped from the `{kw}` rows", drops=set(rows)))
    if scope == "contracts" and (want("ro-return-row-dropped") or want("ro-return-run-dropped") or want("ro-return-share") or want("ro-return-whole")):
        for run in ro_runs(lines, owner):
            mname = owner[run[0][0]].name
            if want("ro-return-run-dropped"):
                out.append(Mutant("ro-return-run-dropped", run[0][0], f"{mname}: a run of rows ({len(run)} rows) dropped", drops={n for n, _g, _k in run}))
            for n, g, kind in run:
                text = lines[n - 1]
                if want("ro-return-row-dropped"):
                    out.append(Mutant("ro-return-row-dropped", n, f"{mname}: a {kind} row of {g} dropped from its run", drops={n}))
                if want("ro-return-share"):
                    out.append(Mutant("ro-return-share", n, f"{mname}: a {kind} row of {g} at `write / 3`", {n: text.replace("write / 2)", "write / 3)", 1)}))
                if kind == "L" and want("ro-return-whole"):
                    out.append(Mutant("ro-return-whole", n, f"{mname}: the liveness row of {g} at the whole permission", {n: text.replace(">= (write / 2)", ">= write", 1)}))
    if want("ro-group-moved"):
        ps_ens = [n for n in sorted(owner) if owner[n].name == "program_start" and re.match(r"^\s*ensures ", lines[n - 1])]
        rest = ps_ens[1:]
        for g in tagged:
            rows = groups.get(("program_start", "ensures", g), [])
            others = [n for n in rest if n not in rows]
            if not rows or not others or rest != list(range(rest[0], rest[0] + len(rest))):
                continue
            behind = any(n > rows[-1] for n in others)
            order = (others + rows) if behind else (rows + others)
            desc = f"program_start: the group of {g} moved " + ("behind the rows that follow it" if behind else "in front of the rows before it")
            out.append(Mutant("ro-group-moved", rows[0], desc, {pos: lines[src - 1] for pos, src in zip(rest, order)}))
    if scope == "contracts" and want("ro-facts-moved"):
        for meth in meths:
            if not meth.has_body or meth.name == "program_start":
                continue
            held = [n for (mname, kw, _g), rr in groups.items() if mname == meth.name and kw == "requires" for n in rr]
            facts = next((n for n in meth.rows if re.match(r"^\s*requires \(\(?len\(GB_", lines[n - 1])), None)
            if facts is None or not held or facts > min(held):
                continue
            span = list(range(facts, max(held) + 1))
            if any(not re.match(r"^\s*requires ", lines[n - 1]) for n in span):
                continue
            order = span[1:] + span[:1]
            out.append(Mutant("ro-facts-moved", facts, f"{meth.name}: the facts row of the `requires` moved behind the groups", {pos: lines[src - 1] for pos, src in zip(span, order)}))
    if scope == "contracts" and want("ro-clause-value-added"):
        for (mname, kw, g), rows in groups.items():
            if mname == "program_start" or kw == "invariant":
                continue
            val = next((RO_VALUE_ROW.match(lines[n - 1]) for n in rows if RO_VALUE_ROW.match(lines[n - 1])), None)
            if val is None or g in ro_cell_blocks(lines) and (kw != "requires" or val.group("f").startswith("fn_")):
                continue  # a scalar block's `L.v_T == c` in an `ensures` is proved, not assumed, and a function pointer compared with a function stays (Audit GL S2)
            c = int(val.group("c").strip("()"))
            new = c + 1 if c < 127 else c - 1
            out.append(Mutant("ro-clause-value-added", rows[-1], f"{mname}: a `{kw}` row stating another value for cell 0 of {g} added behind its group",
                              inserts=[(max(rows), f"{val.group('ind')}{kw} loc({g}(), 0).v_{val.group('f')} == " + (f"({new})" if new < 0 else str(new)), max(rows))]))
    if scope == "contracts" and (want("ro-label-renamed") or want("ro-label-removed")):
        for meth in meths:
            if not meth.has_body or meth.name == "program_start":
                continue
            span = [n for n in owner if owner[n] is meth]
            label = next((n for n in span if lines[n - 1] == "  label l_end"), None)
            gotos = [n for n in span if lines[n - 1] == "  goto l_end"]
            exits = set(gotos) | ({label} if label else set())
            def before_exit(run: list[tuple[int, str, str]]) -> bool:
                x = run[-1][0] + 1
                while x <= len(lines) and lines[x - 1].lstrip().startswith("assert "):
                    x += 1
                return x in exits

            returns = [r for r in ro_runs(lines, owner) if owner[r[0][0]] is meth and before_exit(r)]
            if label is None or not returns:
                continue
            drops = {n for r in returns for n, _g, _k in r}
            if want("ro-label-renamed"):
                out.append(Mutant("ro-label-renamed", label, f"{meth.name}: `label l_end` and its gotos renamed `l_fin`, the rows of the returns dropped",
                                  {n: lines[n - 1].replace("l_end", "l_fin") for n in exits}, drops=set(drops)))
            if want("ro-label-removed"):
                out.append(Mutant("ro-label-removed", label, f"{meth.name}: `label l_end` removed, the rows of the returns dropped", drops=drops | {label}))
    if scope == "contracts" and want("ro-store-expression"):
        for n, text in enumerate(lines, start=1):
            am = RO_ADDR.match(text)
            if am is not None and am.group("g") in tagged and n in owner and owner[n].has_body:
                fm = next((RO_PERM_ROW.match(lines[x - 1]) for x in range(owner[n].line, len(lines) + 1) if x in owner and owner[x] is owner[n] and RO_PERM_ROW.match(lines[x - 1])), None)
                if fm is not None:
                    a, ind = am.group("a"), am.group("ind")
                    out.append(Mutant("ro-store-expression", n, f"{owner[n].name}: a store through an expression over a local tied to {am.group('g')}",
                                      inserts=[(n, f"{ind}t__ro := loc(block_of({a}), offset_of({a}) + 0)", 0), (n, f"{ind}loc(block_of(t__ro), offset_of(t__ro) + 0).{fm.group('f').replace('d_', 'v_')} := 0", 0)]))
    if scope == "contracts" and want("ro-store-added"):
        for n, text in enumerate(lines, start=1):
            am = RO_ADDR.match(text)
            if am is not None and am.group("g") in tagged and n in owner and owner[n].has_body:
                fm = next((RO_PERM_ROW.match(lines[x - 1]) for x in range(owner[n].line, len(lines) + 1) if x in owner and owner[x] is owner[n] and RO_PERM_ROW.match(lines[x - 1])), None)
                if fm is not None:
                    out.append(Mutant("ro-store-added", n, f"{owner[n].name}: a store into {am.group('g')} after its address local's assignment",
                                      inserts=[(n, f"{am.group('ind')}loc(block_of({am.group('a')}), offset_of({am.group('a')}) + 0).{fm.group('f').replace('d_', 'v_')} := 0", 0)]))
    return out


# The scalar read-only blocks of record 0078 items 4 and 6 (the lint's RO2, RO3 and RO4s, RO5s): one row of a group, of a return or call run, or one line that names the block changed or added at a time.
RO_CELL_PERM = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) acc\(loc\({_G}, 0\)\.(?P<f>[vd])_(?P<t>[\w$']+), write / (?P<d>[0-9]+)\)$")


RO_LV_ROW = re.compile(r"^\s*(?P<kw>requires|ensures|invariant) acc\(lvloc\((?P<g>GB_[\w$']+)\(\)\)\.lv, write / [0-9]+\)$")


def ro_lv_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The classes of `RO_LV_CLASSES`: the liveness row of a tagged block, of whatever shape, out of or twice in one clause list, and the block's group twice (the lint's RO7)."""
    tags = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    if not tags:
        return []
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        m = RO_LV_ROW.match(text)
        if m is None or m.group("g") not in tags or n not in owner or (scope != "contracts" and owner[n].has_body):
            continue
        name, kw, g = owner[n].name, m.group("kw"), m.group("g")
        if "ro-lv-row-dropped" in classes:
            out.append(Mutant("ro-lv-row-dropped", n, f"{name}: the liveness row of {g} out of the `{kw}` rows", drops={n}))
        last = n
        while last < len(lines) and lines[last].lstrip().startswith(kw + " "):
            last += 1
        if "ro-lv-row-doubled" in classes:
            out.append(Mutant("ro-lv-row-doubled", n, f"{name}: the liveness row of {g} twice in the `{kw}` rows", double_after=n))
            if last != n:
                out.append(Mutant("ro-lv-row-doubled", n, f"{name}: the liveness row of {g} again at the end of the `{kw}` rows", inserts=[(last, text, n)]))
        if "ro-lv-group-doubled" in classes:
            # the rows of this clause list that name the block: its group, which ends with the liveness row
            first = n
            while first > 1 and lines[first - 2].lstrip().startswith(kw + " ") and f"{g}()" in lines[first - 2] and "len(" + g not in lines[first - 2] and not RO_LV_ROW.match(lines[first - 2]):
                first -= 1
            if first < n:
                out.append(Mutant("ro-lv-group-doubled", first, f"{name}: the group of {g} twice in the `{kw}` rows", inserts=[(n, lines[x - 1], x) for x in range(first, n + 1)]))
    return out


def ro_cell_blocks(lines: list[str]) -> dict[str, str]:
    """The tagged scalar blocks of a file and their cell fields' suffixes: a tagged block with a permission row at `loc(GB_K(), 0)` that no quantifier states."""
    tags = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    return {m.group("g"): m.group("t") for text in lines if (m := RO_CELL_PERM.match(text)) and m.group("g") in tags}


def ro_cell_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The classes of `RO_CELL_CLASSES` (the docstring's "Record 0078's scalar blocks"), in the methods the scope names (`program_start` only under `trusted`)."""
    cells = ro_cell_blocks(lines)
    if not cells:
        return []
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    out: list[Mutant] = []

    def add(cls: str, n: int, desc: str, **change) -> None:
        if cls in classes:
            out.append(Mutant(cls, n, desc, **change))

    def in_scope(n: int) -> bool:
        return n in owner and (scope == "contracts" or not owner[n].has_body)

    for g, t in cells.items():
        at = f"loc({g}(), 0)"
        cell_row = {
            "perm": re.compile(rf"^\s*(?:requires|ensures|invariant) acc\({re.escape(at)}\.[vd]_[\w$']+, write / [0-9]+\)$"),
            "flag": re.compile(rf"^\s*(?:requires|ensures|invariant) {re.escape(at)}\.d_{re.escape(t)}$"),
            "value": re.compile(rf"^\s*(?:requires|ensures|invariant) {re.escape(at)}\.v_{re.escape(t)} == (?P<c>true|false|[0-9]+|\(-[0-9]+\))$"),
            "live": re.compile(rf"^\s*(?:requires|ensures|invariant) acc\(lvloc\({re.escape(g)}\(\)\)\.lv, write / [0-9]+\)$"),
        }
        groups: dict[tuple[str, str], list[int]] = {}
        holders = {owner[n].name for n, text in enumerate(lines, start=1) if n in owner and cell_row["perm"].match(text)}
        for n, text in enumerate(lines, start=1):
            kind = next((k for k, rx in cell_row.items() if rx.match(text)), None)
            if kind == "value" and not (n < len(lines) and cell_row["live"].match(lines[n])):
                continue  # a user's clause that reads the cell, behind the group (Audit GL N5)
            if kind is None or not in_scope(n):
                continue
            name = owner[n].name
            kw = text.split()[0]
            groups.setdefault((name, kw), []).append(n)
            add("ro-cell-row-dropped", n, f"{name}: a {kind} row of the scalar block {g} dropped", drops={n})
            add("ro-cell-row-doubled", n, f"{name}: a {kind} row of {g} stated twice", double_after=n)
            if kind in ("perm", "live"):
                d = int(re.search(r"write / ([0-9]+)", text).group(1))
                add("ro-cell-share-whole", n, f"{name}: a {kind} row of {g} at the whole permission", edits={n: text.replace(f", write / {d})", ")", 1)})
                add("ro-cell-share-smaller", n, f"{name}: a {kind} row of {g} at `write / 3`", edits={n: text.replace(f"write / {d})", "write / 3)", 1)})
                add("ro-cell-share-larger", n, f"{name}: a {kind} row of {g} at `write / 1`", edits={n: text.replace(f"write / {d})", "write / 1)", 1)})
            if kind == "perm":
                f = cell_row["perm"].match(text) and RO_CELL_PERM.match(text).group("f")
                add("ro-cell-field-swapped", n, f"{name}: a permission row of {g} over the other field", edits={n: text.replace(f"{at}.{f}_", f"{at}.{'d' if f == 'v' else 'v'}_", 1)})
            if kind == "value":
                c = cell_row["value"].match(text).group("c")
                new = "false" if c == "true" else "true" if c == "false" else str(int(c.strip("()")) + 1) if int(c.strip("()")) >= 0 else "0"
                if name != "program_start" or holders - {"program_start"}:
                    add("ro-cell-value-changed", n, f"{name}: the value row of {g} as {new}", edits={n: text[:text.rindex("== ") + 3] + new})
                add("ro-cell-value-moved", n, f"{name}: the value row of {g} at the cell 1", edits={n: text.replace(f"{g}(), 0)", f"{g}(), 1)", 1)})
        for (name, kw), rows in groups.items():
            if kw != "invariant":
                add("ro-cell-group-dropped", rows[0], f"{name}: the group of {g} dropped from the `{kw}` rows", drops=set(rows))
            if kw == "ensures" and name != "program_start":
                ind = lines[rows[-1] - 1][:len(lines[rows[-1] - 1]) - len(lines[rows[-1] - 1].lstrip())]
                add("ro-cell-clause-permission", rows[-1], f"{name}: a share of {g} stated beside its group", inserts=[(rows[-1], f"{ind}ensures acc({at}.v_{t}, write / 4)", rows[-1])])
        if scope != "contracts":
            continue
        # the runs of the rows at a return or before a call
        run_row = re.compile(rf"^\s*assert (?:acc\({re.escape(at)}\.[vd]_{re.escape(t)}, write / 2\)|perm\(lvloc\({re.escape(g)}\(\)\)\.lv\) >= \(write / 2\))$")
        run: list[int] = []
        for n in range(1, len(lines) + 2):
            if n <= len(lines) and run_row.match(lines[n - 1]) and n in owner:
                run.append(n)
                continue
            if run:
                name = owner[run[0]].name
                add("ro-cell-return-run-dropped", run[0], f"{name}: a run of {len(run)} rows of {g} dropped", drops=set(run))
                for x in run:
                    add("ro-cell-return-row-dropped", x, f"{name}: a row of the run of {g} dropped", drops={x})
                    add("ro-cell-return-share", x, f"{name}: a row of the run of {g} at `write / 3`", edits={x: lines[x - 1].replace("write / 2)", "write / 3)", 1)})
                run = []
        # one added line in each method: behind the first statement that names the block
        seen: set[str] = set()
        literal = "false" if t == "bool" else "0"
        for n, text in enumerate(lines, start=1):
            if n not in owner or not owner[n].has_body or owner[n].name in seen or owner[n].name.endswith("__wf") or at not in text:
                continue
            body = re.match(r"^(?P<ind>\s+)(?:assert|[A-Za-z_$][\w$']* :=) ", text)
            if body is None or run_row.match(text):
                continue
            name = owner[n].name
            seen.add(name)
            ind = body.group("ind")

            def inserted(cls: str, what: str, line: str) -> None:
                add(cls, n, f"{name}: {what}", inserts=[(n, ind + line, 0)])

            inserted("ro-cell-store", f"a store into {g}", f"{at}.v_{t} := {literal}")
            inserted("ro-cell-address-stored", f"the address of {g} stored into a field", f"t__rc.v_ptr_rc := {at}")
            inserted("ro-cell-address-returned", f"the address of {g} assigned to `res`", f"res := {at}")
            inserted("ro-cell-address-arithmetic", f"a pointer computed from the address of {g}", f"t__rc := loc(block_of({at}), offset_of({at}) + 1)")
            inserted("ro-cell-acc-added", f"an `assert acc` of {g} outside the rows", f"assert acc({at}.v_{t}, write / 4)")
            inserted("ro-cell-given", f"an `inhale` of {g}", f"inhale acc({at}.v_{t}, write / 2) // cerastes:inhale-ok 0032 mutant")
            inserted("ro-cell-given", f"an `exhale` of {g}", f"exhale acc({at}.v_{t}, write / 2)")
        # a holder's clause that states the flag or a null test beside its group (Audit GL S1, S3)
        for (name, kw), rows in groups.items():
            if kw != "invariant" and name != "program_start":
                ind = lines[rows[-1] - 1][:len(lines[rows[-1] - 1]) - len(lines[rows[-1] - 1].lstrip())]
                add("ro-cell-clause-flag", rows[-1], f"{name}: the flag of {g} negated in a `{kw}` row", inserts=[(rows[-1], f"{ind}{kw} !{at}.d_{t}", rows[-1])])
                add("ro-cell-clause-flag", rows[-1], f"{name}: the flag of {g} in a `{kw}` row", inserts=[(rows[-1], f"{ind}{kw} {at}.d_{t} && true", rows[-1])])
                add("ro-cell-clause-null", rows[-1], f"{name}: a null test of {g} in a `{kw}` row", inserts=[(rows[-1], f"{ind}{kw} {at} != null", rows[-1])])
        for meth in meths:
            if meth.name == "program_start" or (meth.has_body and not meth.name.endswith("__wf")):
                continue
            last = next((n for n in reversed(meth.rows) if lines[n - 1].lstrip().startswith("requires ")), None)
            if last is not None:
                add("ro-cell-nonholder-read", last, f"{meth.name}: a `requires` that reads {g} in a method that holds no group", inserts=[(last, f"  requires {at}.v_{t} == {literal}", last)])
    # the facts rows of the methods: a member's length another, or a fact about the cell conjoined to them
    if scope == "contracts":
        g, t = next(iter(cells.items()))
        for meth in meths:
            if meth.name == "program_start":
                continue
            facts = next((n for n in meth.rows if re.match(r"^\s*requires \(*len\(GB_", lines[n - 1])), None)
            if facts is None:
                continue
            text = lines[facts - 1]
            add("ro-cell-facts-atom", facts, f"{meth.name}: the facts row with a fact about the cell of {g}", edits={facts: f"{text} && (loc({g}(), 0).v_{t} == {'false' if t == 'bool' else '7'})"})
            other = re.sub(r"(len\(member\(.*?\)\) == )1\)", r"\g<1>2)", text, count=1)
            if other != text:
                add("ro-cell-facts-atom", facts, f"{meth.name}: the facts row with another member length", edits={facts: other})
    return out


# The `const` structures of record 0078 items 5 and 6 (the lint's group per leaf, its RO3 to RO5s and the ghosts of the definition checks): one change in one method at a time.
RO_ST_SLOT = r"loc\((?:member\(loc\()+GB_[\w$']+\(\), 0\)(?:, [0-9]+\), 0\))*, [0-9]+\), 0\)"
RO_ST_MEMBER = r"(?:member\(loc\()+GB_[\w$']+\(\), 0\)(?:, [0-9]+\), 0\))*, [0-9]+\)"
# the first row of a leaf: its value permission, of a cell or of an array member
RO_ST_HEAD = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) (?:acc\((?P<cell>{RO_ST_SLOT})\.v_(?P<t>[\w$']+), write / [0-9]+\)|"
                        rf"forall k: Int :: \{{ loc\((?P<m>{RO_ST_MEMBER}), k\) \}} \(\(0 <= k\) && \(k < [0-9]+\)\) ==> acc\(loc\((?P=m), k\)\.v_(?P<u>[\w$']+), write / [0-9]+\))$")
RO_ST_GHOST_RANGE = re.compile(r"^(?P<ind>\s*)requires \(\(?-?[0-9]+\)? <= (?P<h>hv_g(?P<id>[0-9]+)(?P<path>(?:_m[0-9]+)+)_(?:pre|post))\) && ")
RO_ST_VALUE = re.compile(rf"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) (?P<at>{RO_ST_SLOT}|loc\({RO_ST_MEMBER}, [0-9]+\))\.v_(?P<t>[\w$']+) == (?P<c>.+)$")


def ro_st_other(t: str, c: str) -> str | None:
    """Another literal of the type of `v_<t>` than `c`."""
    if c in ("true", "false"):
        return "false" if c == "true" else "true"
    if re.fullmatch(r"[0-9]+|\(-[0-9]+\)", c):
        value = int(c.strip("()"))
        return str(value + 1) if value >= 0 else "0"
    return None


def ro_st_blocks(lines: list[str]) -> dict[str, int]:
    """The tagged structure blocks of a file and their global ids: a tagged block with a permission row at a member's cell or element."""
    tags = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    heads = {re.search(r"(GB_[\w$']+)\(\)", m.group("cell") or m.group("m")).group(1) for text in lines if (m := RO_ST_HEAD.match(text))}
    return {g: int(g.rsplit("__", 1)[1]) for g in sorted(tags & heads) if re.search(r"__[0-9]+$", g)}


def ro_st_entry_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """`ro-st-facts-entry-lost`: of a file with structure allocations, tagged or not: a global of `program_start`'s facts row with a member length other than 1 loses its witness entry, or has it name no type of the
    file (Audit GL4 F1)."""
    out: list[Mutant] = []
    if "ro-st-facts-entry-lost" not in classes or not any(line.startswith("method alloc_struct_") for line in lines):
        return out
    start = next((m for m in meths if m.name == "program_start"), None)
    if start is None or (w := witness_of(lines[start.line - 1])) is None:
        return out
    before, entries, after = w
    longer = {g for n in start.rows for m in RO_ST_LENGTH.finditer(lines[n - 1]) if m.group("n") != "1" for g in re.findall(r"GB_[\w$']+(?=\(\))", m.group("term"))[:1]}
    for k, entry in enumerate(entries):
        ref = entry.partition("=")[0]
        if ref not in longer:
            continue
        for what, new in (("dropped", entries[:k] + entries[k + 1:]), ("given a type that no allocation declares", entries[:k] + [f"{ref}=struct_999_Nowhere"] + entries[k + 1:])):
            out.append(Mutant("ro-st-facts-entry-lost", start.line, f"program_start: the entry for `{ref}`, which has a member of more than one element, {what}", {start.line: rebuild(before, new, after)}))
    return out


RO_ARR_UNIT_PERM = re.compile(r"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant) forall k: Int(?P<two>, j: Int)? :: \{ (?P<t>loc\(.+?) \} .+==> acc\((?P=t)\.v_(?P<f>[\w$']+), write / 2\)$")
RO_ARR_VALUE = re.compile(r"^\s*(?:requires|ensures|invariant) (?P<at>loc\(.+\))\.v_(?P<f>[\w$']+) == (?P<v>.+)$")
RO_ARR_LENS = re.compile(r"^(?P<ind>\s*)(?P<kw>requires|ensures) forall k: Int :: \{ loc\((?P<b>.+), k\) \} \(\(0 <= k\) && \(k < [0-9]+\)\) ==> (?P<c>.*len\(member\(.*)$")
RO_ARR_LEN = re.compile(r"(len\(member\(.+?, [0-9]+\)\) == )([0-9]+)")
RO_ARR_GHOST_RANGE = re.compile(r"^(?P<ind>\s*)requires \(\(?-?[0-9]+\)? <= (?P<h>hv_e[\w$']*)\) && ")


def ro_arr_blocks(lines: list[str]) -> list[str]:
    """The tagged blocks of a file that hold a unit: a permission row over two binders, over a leaf of an element, or over a cell of a `bool`, enumeration or pointer array."""
    tags = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    found: set[str] = set()
    for text in lines:
        if (m := RO_ARR_UNIT_PERM.match(text)) is None:
            continue
        # a pointer's own half rows (a frozen parameter's array) name no global: no unit of a tagged block
        if (named := re.search(r"(GB_[\w$']+)\(\)", m.group("t"))) is None:
            continue
        g, f = named.group(1), m.group("f")
        if m.group("two") or m.group("t").startswith("loc(member(loc(member(") or re.fullmatch(rf"loc\(member\(loc\({re.escape(g)}\(\), k\), [0-9]+\), 0\)", m.group("t")) or f == "bool" or f.startswith(("enum_", "ptr_")):
            found.add(g)
    return sorted(found & tags)


RO_COPY_FLAG = re.compile(r"^\s*assert forall k: Int :: \{ loc\(block_of\((?P<t>t__[0-9]+)\), k\) \} \(\(0 <= k\) && \(k < (?P<n>[0-9]+)\)\) ==> loc\(block_of\((?P=t)\), k\)\.d_[\w$']+$")


def ro_copy_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """`ro-arr-copy-flags`: the flags row of a whole-array copy from an element of a `const` array of structures, and what places its source, one thing changed: the row's bound, the source temporary at another
    member or bound twice, a statement between its binding and its rows, the decay local at another slot."""
    if "ro-arr-copy-flags" not in classes:
        return []
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        if (row := RO_COPY_FLAG.match(text)) is None:
            continue
        t = row.group("t")
        at = next((k for k in range(n - 1, 0, -1) if re.match(rf"\s*{t} := loc\(member\(t__[0-9]+, [0-9]+\), 0\)$", lines[k - 1])), None)
        if at is None:
            continue
        bind = lines[at - 1]
        element = re.search(r"member\((?P<e>t__[0-9]+), ", bind).group("e")
        head = next((k for k in range(at - 1, 0, -1) if re.match(rf"\s*{element} := loc\(block_of\((?P<g>[\w$']+)\), offset_of\((?P=g)\) \+ [\w$']+\)$", lines[k - 1])), None)
        if head is None:
            continue
        root = re.search(r"block_of\((?P<g>[\w$']+)\)", lines[head - 1]).group("g")
        decay = next((k for k in range(head - 1, 0, -1) if re.match(rf"\s*{re.escape(root)} := loc\(GB_[\w$']+\(\), 0\)$", lines[k - 1])), None)
        if decay is None:
            continue
        count = int(row.group("n"))
        member = re.search(r", (?P<m>[0-9]+)\), 0\)$", bind)

        def add(desc: str, **change) -> None:
            out.append(Mutant("ro-arr-copy-flags", n, desc, **change))

        add("the flags row over one element more", edits={n: text.replace(f"(k < {count})", f"(k < {count + 1})")})
        add("the source temporary at another member", edits={at: bind[:member.start("m")] + str(int(member.group("m")) + 7) + bind[member.end("m"):]})
        add("the source temporary bound twice", inserts=[(at, bind, at)])
        add("a statement between the source temporary and its rows", inserts=[(at, "  assert true", at)])
        add("the decay local at another slot", edits={decay: lines[decay - 1].replace("(), 0)", "(), 1)")})
    return out


def ro_arr_tie_index_mutants(name: str, n: int, text: str) -> list[Mutant]:
    """`ro-arr-tie-index`: the condition of the tie `requires (A == B) ==> (h == h')` of two ghosts of one state, one change."""
    m = re.match(r"^(?P<ind>\s*)requires \((?P<a>loc\(.+?) == (?P<b>loc\(.+)\) ==> (?P<tie>\(hv_e[\w$']*_(?P<s>pre|post) == hv_e[\w$']*_(?P=s)\))$", text)
    if m is None:
        return []
    a, b = m.group("a"), m.group("b")

    def mutant(what: str, cond: str) -> Mutant:
        return Mutant("ro-arr-tie-index", n, f"{name}: {what}", edits={n: f"{m.group('ind')}requires {cond} ==> {m.group('tie')}"})

    out = [mutant("a tie's condition turned `!=`", f"({a} != {b})"), mutant("a tie's condition `true`", "(true)")]
    if a != b:
        out.append(mutant("a tie whose second address is the first ghost's", f"({a} == {a})"))
    if (index := re.search(r", ([0-9]+)\)$", b)) is not None:
        out.append(mutant("a tie's index spelled again as arithmetic", f"({a} == {b[:index.start(1)]}({index.group(1)} - 0){b[index.end(1):]})"))
    return out


def ro_arr_keep_mutants(name: str, n: int, lines: list[str], head: str) -> list[Mutant]:
    """`ro-arr-keep-condition` and `ro-arr-hvq-tie`: the keep row `requires (C) ==> (h_post == h_pre)` and the tie `requires hvq_..(i) == h` of a definition check (header `head`), one change."""
    text = lines[n - 1]
    ghosts = sorted(set(re.findall(r"(?<![\w$'])(hv_e[\w$']*)_(?:pre|post):", head)))
    out: list[Mutant] = []

    def mutant(cls: str, what: str, new: str) -> None:
        if new != text and new not in lines:
            out.append(Mutant(cls, n, f"{name}: {what}", edits={n: new}))

    if (m := re.match(r"^(?P<ind>\s*)requires (?P<c>\(.+\)) ==> \((?P<g>hv_e[\w$']*)_post == (?P=g)_pre\)$", text)) is not None:
        cond, ghost = m.group("c"), m.group("g")
        for other in ghosts:
            row = f"{m.group('ind')}requires {cond} ==> ({other}_post == {other}_pre)"
            if other != ghost and row not in lines:
                mutant("ro-arr-keep-condition", "a keep row moved onto another element's ghost", row)
                break
        if "GB_" not in cond:
            mutant("ro-arr-keep-condition", "a pointer's range in a keep row widened",
                   f"{m.group('ind')}requires {re.sub(r'< [(]offset_of[(](p_[\w$' + chr(39) + r']+)[)] [+] ([\w$' + chr(39) + r']+)[)]', r'< (offset_of(\1) + (\2 + 1))', cond)} ==> ({ghost}_post == {ghost}_pre)")
            mutant("ro-arr-keep-condition", "a keep row's guard changed", f"{m.group('ind')}requires {re.sub(r' == ([0-9]+)[)] [?] 1 : 0[)] != 0[)]', lambda x: f' == {int(x.group(1)) + 1}) ? 1 : 0) != 0)', cond)} ==> ({ghost}_post == {ghost}_pre)")
    elif (m := re.match(r"^(?P<ind>\s*)requires (?P<f>hvq_[\w$']+)[(](?P<i>.+)[)] == (?P<g>hv_e[\w$']*)_(?P<s>pre|post)$", text)) is not None:
        front = f"{m.group('ind')}requires {m.group('f')}("
        for other in ghosts:
            if other != m.group("g") and f"{other}_{m.group('s')}:" in head:
                mutant("ro-arr-hvq-tie", "a quantified ghost tied to another element's ghost", f"{front}{m.group('i')}) == {other}_{m.group('s')}")
                break
        mutant("ro-arr-hvq-tie", "a quantified ghost tied at another index", f"{front}{m.group('i')} + 1) == {m.group('g')}_{m.group('s')}")
    return out


def ro_arr_exchange_mutants(name: str, rows: list[int], lines: list[str], head: str) -> list[Mutant]:
    """`ro-arr-ghost-exchange`: two tied element ghosts of one sort, one of them kept or with a quantified ghost, have each other's names in every `requires` row of a definition check (Audit L1 S1)."""
    sorts = {m.group("g"): m.group("s") for m in re.finditer(r"(?<![\w$'])(?P<g>hv_e[\w$']*)_(?:pre|post): (?P<s>\w+)", head)}
    # a tie of two ghosts of one state (a keep row holds one ghost in two states)
    tied = {g for n in rows if (m := re.search(r"==> \((hv_e[\w$']*)_(pre|post) == (hv_e[\w$']*)_\2\)$", lines[n - 1])) for g in (m.group(1), m.group(3))}
    held = {m.group("g") for n in rows if (m := re.search(r"(?:==> \((?P<g>hv_e[\w$']*)_post == (?P=g)_pre\)|^\s*requires hvq_.* == hv_e[\w$']*_(?:pre|post))$", lines[n - 1])) and m.group("g")}
    held |= {m.group("g") for n in rows if (m := re.match(r"^\s*requires hvq_[\w$']+\(.+\) == (?P<g>hv_e[\w$']*)_(?:pre|post)$", lines[n - 1]))}
    out: list[Mutant] = []
    for a in sorted(held & tied):
        for b in sorted(tied):
            if b == a or sorts.get(a) != sorts.get(b) or (b in held and b < a):
                continue
            swap = lambda m, a=a, b=b: (b if m.group(1) == a else a) + m.group(2)
            edits = {n: new for n in rows if (new := re.sub(rf"(?<![\w$'])({re.escape(a)}|{re.escape(b)})(_(?:pre|post))(?![\w$'])", swap, lines[n - 1])) != lines[n - 1]}
            if edits and sorted(edits.get(n, lines[n - 1]) for n in rows) != sorted(lines[n - 1] for n in rows):
                out.append(Mutant("ro-arr-ghost-exchange", min(edits), f"{name}: the ghosts `{a}` and `{b}` exchanged in every `requires` row", edits=edits))
    return out


def ro_arr_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The classes of `RO_ARR_CLASSES` (the docstring's "Record 0078 item 7")."""
    keeps: list[Mutant] = []
    if any(RO_TAG.match(text) for text in lines):
        # any `const` array's element ghost, a unit's or not
        heads_at = sorted(m.line for m in meths)
        for meth in meths:
            if meth.name.endswith("__wf"):
                span = range(meth.line, next((x for x in heads_at if x > meth.line), len(lines) + 1))
                for n in span:
                    keeps += [x for x in ro_arr_keep_mutants(meth.name, n, lines, lines[meth.line - 1]) if x.cls in classes]
                rows = [n for n in span if lines[n - 1].startswith("  requires ")]
                keeps += [x for x in ro_arr_exchange_mutants(meth.name, rows, lines, lines[meth.line - 1]) if x.cls in classes]
    blocks = ro_arr_blocks(lines)
    if not blocks:
        return keeps
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    out: list[Mutant] = list(keeps)

    def add(cls: str, n: int, desc: str, **change) -> None:
        if cls in classes:
            out.append(Mutant(cls, n, desc, **change))

    def in_scope(n: int) -> bool:
        return n in owner and (scope == "contracts" or not owner[n].has_body)

    names = [g + "()" for g in blocks]
    tags = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    start = next((m for m in meths if m.name == "program_start"), None)
    for n, text in enumerate(lines, start=1):
        if n not in owner:
            continue
        name = owner[n].name
        named = [g for g in names if g in text]
        if named and in_scope(n):
            if (m := RO_ARR_UNIT_PERM.match(text)) is not None:
                add("ro-arr-share", n, f"{name}: a row of a unit at the whole permission", edits={n: text.replace(", write / 2)", ")")})
                add("ro-arr-share", n, f"{name}: a row of a unit at `write / 3`", edits={n: text.replace("write / 2)", "write / 3)")})
                add("ro-arr-row-dropped", n, f"{name}: a permission row of a unit dropped", drops={n})
                add("ro-arr-row-doubled", n, f"{name}: a permission row of a unit stated twice", double_after=n)
            if (m := RO_ARR_VALUE.match(text)) is not None and name == "program_start":
                v = m.group("v")
                other = "1" if v == "true" else "0" if v == "false" else f"loc({blocks[0]}(), 0)" if v == "null" else "true" if re.fullmatch(r"[0-9]+|\(-[0-9]+\)", v) else None
                if other is not None:
                    add("ro-arr-value-type", n, f"{name}: a value `{v}` as `{other}`", edits={n: text[:m.start("v")] + other})
                add("ro-arr-row-dropped", n, f"{name}: a value row of a unit dropped", drops={n})
            if RO_ARR_LENS.match(text) and any(g in RO_ARR_LENS.match(text).group("b") for g in blocks):
                if (mm := RO_ARR_LEN.search(text)) is not None:
                    add("ro-arr-length-changed", n, f"{name}: a member length of a length row another", edits={n: text[:mm.start(2)] + str(int(mm.group(2)) + 1) + text[mm.end(2):]})
                if name == "program_start":
                    add("ro-arr-lens-dropped", n, f"{name}: the length row of a unit dropped", drops={n})
                    add("ro-arr-lens-doubled", n, f"{name}: the length row of a unit stated twice", double_after=n)
            if text.lstrip().startswith("requires") and " ? loc(" in text and owner[n].has_body:
                if (mm := re.search(r"\(offset_of\(loc\((?:member\(loc\()*GB_[\w$']+\(\), 0\)(?:, [0-9]+\), 0\))*\) \+ ([0-9]+)\)\)", text)) is not None and any(b in text for b in names):
                    add("ro-arr-frame-changed", n, f"{name}: the bound of a framed read widened", edits={n: text[:mm.start(1)] + str(int(mm.group(1)) + 1) + text[mm.end(1):]})
            if text.lstrip().startswith(("assert ", "t__", "res :=")) and owner[n].has_body and (mm := re.search(r"(loc\(member\(loc\(block_of\(ga_[\w$']+\), offset_of\(ga_[\w$']+\) \+ [\w$']+\), )([0-9]+)(\))", text)) is not None:
                add("ro-arr-body-member", n, f"{name}: a body names another member of an element", edits={n: text[:mm.start(2)] + str(int(mm.group(2)) + 5) + text[mm.end(2):]})
        if owner[n].has_body and text.lstrip().startswith(("t__", "kv_", "kd_", "kl_")) and "? (write / 2) : none)" in text:
            if (mm := re.search(r"\(offset_of\(loc\((?:member\(loc\()*GB_[\w$']+\(\), 0\)(?:, [0-9]+\), 0\))*\) \+ ([0-9]+)\)\)", text)) is not None and any(b in text for b in names):
                add("ro-arr-lend-term", n, f"{name}: the bound of a term for a held element", edits={n: text[:mm.start(1)] + str(int(mm.group(1)) - 1) + text[mm.end(1):]})
        if name.endswith("__wf") and (mm := RO_ARR_GHOST_RANGE.match(text)) is not None:
            for value in ("0", "1"):
                add("ro-arr-ghost-value", n, f"{name}: {mm.group('h')} assumed to be {value}", inserts=[(n, f"{mm.group('ind')}requires {mm.group('h')} == {value}", n)])
        if name.endswith("__wf") and text.lstrip().startswith("requires (") and (mm := re.search(r" ==> \((hv_e[\w$']*) == (hv_e[\w$']*)\)$", text)) is not None and any(b in text for b in names):
            a, b = mm.group(1), mm.group(2)
            if a.endswith("_post") and b.endswith("_pre"):
                add("ro-arr-tie-changed", n, f"{name}: a tie of one ghost's states between two ghosts", edits={n: text[:mm.start(1)] + "hv_e99_post" + text[mm.end(1):]})
            add("ro-arr-tie-changed", n, f"{name}: a tie of two ghosts across the two states", edits={n: text[:mm.start(2)] + ("hv_e99_pre" if a.endswith("_post") else "hv_e99_post") + text[mm.end(2):]})
        if name.endswith("__wf") and any(b in text for b in names):
            out += [x for x in ro_arr_tie_index_mutants(name, n, text) if x.cls in classes]
    # the unframed read, after the head of a holder
    for meth in meths:
        if meth.name.endswith("__wf") or not meth.has_body or not in_scope(meth.line + 1):
            continue
        for x in meth.rows:
            if (m := RO_ARR_UNIT_PERM.match(lines[x - 1])) is not None and lines[x - 1].lstrip().startswith("requires") and any(g in lines[x - 1] for g in names):
                at = re.sub(r"(?<![\w$'.])k(?![\w$'])", "0", m.group("t"))
                if m.group("two"):
                    at = re.sub(r"(?<![\w$'.])j(?![\w$'])", "0", at)
                ind = lines[x - 1][:len(lines[x - 1]) - len(lines[x - 1].lstrip())]
                add("ro-arr-unframed", x, f"{meth.name}: a `requires` that reads a cell of an element by its address", inserts=[(x, f"{ind}requires {at}.d_{m.group('f')}", x)])
                break
    if start is not None and (w := witness_of(lines[start.line - 1])) is not None:
        before, entries, after = w
        for k, entry in enumerate(entries):
            ref = entry.partition("=")[0]
            if ref in blocks and any(re.search(rf"forall k: Int :: \{{ loc\({re.escape(ref)}\(\), k\) \}}", l) for l in lines):
                add("ro-arr-witness-lost", start.line, f"program_start: the entry for `{ref}` dropped", edits={start.line: rebuild(before, entries[:k] + entries[k + 1:], after)})
    # an element's array member widened by a count: the rows of that family (the group of every clause list), its length atom and the zero rest of every element listed in full
    typed = set()
    if start is not None and (w := witness_of(lines[start.line - 1])) is not None:
        types = set(struct_types(lines))
        typed = {entry.partition("=")[0] for entry in w[1] if entry.partition("=")[2] in types}
    if "ro-arr-length-widened" in classes and scope == "contracts":
        # a row's length of a matrix has no second source in the file (no allocation of a row), so only the arrays whose type has one are widened
        for g in [g for g in blocks if g in typed]:
            fam = next((m for text in lines if (m := RO_ARR_UNIT_PERM.match(text)) is not None and m.group("two") and f"{g}(), k)" in m.group("t")), None)
            if fam is None:
                continue
            t = fam.group("t")
            member = re.fullmatch(r"loc\(member\((?P<slot>.+), (?P<k>[0-9]+)\), j\)", t)
            count = re.search(r"\(j < ([0-9]+)\)\)\) ==> acc\(" + re.escape(t), next(l for l in lines if t in l and "==> acc(" in l))
            if member is None or count is None:
                continue
            old, new = int(count.group(1)), int(count.group(1)) + 8
            slot = member.group("slot").replace(", k)", ", {e})")
            row_of = re.compile(re.escape(f"loc(member({slot}, {member.group('k')}), ").replace(re.escape("{e}"), r"(?:k|[0-9]+)") + r"(?:j|[0-9]+)\)")
            atom = f"len(member({member.group('slot')}, {member.group('k')})) == {old}"
            edits: dict[int, str] = {}
            inserts: list[tuple[int, str, int]] = []
            for n, text in enumerate(lines, start=1):
                if atom in text:
                    edits[n] = text.replace(atom, atom[: -len(str(old))] + str(new))
                elif row_of.search(text) and f"(j < {old})" in text:
                    edits[n] = text.replace(f"(j < {old})", f"(j < {new})")
                elif (m := RO_ARR_VALUE.match(text)) is not None and (c := re.fullmatch(re.escape(f"loc(member({slot}, {member.group('k')}), ").replace(re.escape("{e}"), r"([0-9]+)") + r"([0-9]+)\)", m.group("at"))) is not None \
                        and int(c.group(2)) == old - 1:
                    cell = f"loc(member({slot.replace('{e}', c.group(1))}, {member.group('k')}), j)"
                    kw, ind = text.split()[0], text[:len(text) - len(text.lstrip())]
                    inserts.append((n, f"{ind}{kw} forall j: Int :: {{ {cell} }} (({old} <= j) && (j < {new})) ==> ({cell}.v_{m.group('f')} == 0)", n))
            if edits:
                add("ro-arr-length-widened", min(edits), f"an array member of the elements of `{g}` widened from {old} to {new} cells", edits=edits, inserts=inserts)
    return out


def ro_st_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The classes of `RO_ST_CLASSES` (the docstring's "Record 0078's `const` structures"), in the methods the scope names (`program_start` only under `trusted`)."""
    blocks = ro_st_blocks(lines)
    if not blocks:
        return ro_st_entry_mutants(lines, meths, classes)
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, m) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = m
    out: list[Mutant] = ro_st_entry_mutants(lines, meths, classes)

    def add(cls: str, n: int, desc: str, **change) -> None:
        if cls in classes:
            out.append(Mutant(cls, n, desc, **change))

    def in_scope(n: int) -> bool:
        return n in owner and (scope == "contracts" or not owner[n].has_body)

    values: dict[tuple[str, str], str] = {}  # (block, leaf address) -> the value of `program_start`'s row
    for n, text in enumerate(lines, start=1):
        if n in owner and owner[n].name == "program_start" and (m := RO_ST_VALUE.match(text)) is not None:
            values[re.search(r"(GB_[\w$']+)\(\)", m.group("at")).group(1), m.group("at")] = m.group("c")
    for g, _gid in blocks.items():
        live = re.compile(rf"^\s*(?P<kw>requires|ensures|invariant) acc\(lvloc\({re.escape(g)}\(\)\)\.lv, write / [0-9]+\)$")
        # the groups of one block, per method and clause keyword: from the first leaf's head to the liveness row, as runs of lines of one keyword
        groups: list[tuple[int, int, list[int]]] = []  # (first line, liveness line, the heads of its leaves)
        n = 1
        while n <= len(lines):
            m = RO_ST_HEAD.match(lines[n - 1])
            if m is None or f"{g}()" not in lines[n - 1] or not in_scope(n):
                n += 1
                continue
            kw, leaf_heads, x = m.group("kw"), [], n
            while x <= len(lines) and lines[x - 1].lstrip().startswith(kw + " ") and f"{g}()" in lines[x - 1] and not live.match(lines[x - 1]):
                if (h := RO_ST_HEAD.match(lines[x - 1])) is not None:
                    leaf_heads.append(x)
                x += 1
            if x <= len(lines) and live.match(lines[x - 1]):
                groups.append((n, x, leaf_heads))
            n = x + 1
        holders = {owner[first].name for first, _last, _h in groups}
        for first, last, leaf_heads in groups:
            name, kw = owner[first].name, lines[first - 1].split()[0]
            ind = lines[first - 1][:len(lines[first - 1]) - len(lines[first - 1].lstrip())]
            segments = [list(range(a, b)) for a, b in zip(leaf_heads, leaf_heads[1:] + [last])]
            for x in range(first, last + 1):
                text = lines[x - 1]
                add("ro-st-row-dropped", x, f"{name}: a row of the group of {g} dropped from the `{kw}` rows", drops={x})
                add("ro-st-row-doubled", x, f"{name}: a row of the group of {g} stated twice in the `{kw}` rows", double_after=x)
                if (d := re.search(r"write / ([0-9]+)\)$", text)) is not None:
                    add("ro-st-share-whole", x, f"{name}: a row of {g} at the whole permission", edits={x: text.replace(f", write / {d.group(1)})", ")", 1)})
                    add("ro-st-share-smaller", x, f"{name}: a row of {g} at `write / 3`", edits={x: text.replace(f"write / {d.group(1)})", "write / 3)", 1)})
                    add("ro-st-share-larger", x, f"{name}: a row of {g} at `write / 1`", edits={x: text.replace(f"write / {d.group(1)})", "write / 1)", 1)})
                    if (pm := re.search(r"\.(?P<f>[vd])_(?P<t>[\w$']+), write / ", text)) is not None:
                        add("ro-st-field-swapped", x, f"{name}: a permission row of {g} over the other field", edits={x: text[:pm.start("f")] + ("d" if pm.group("f") == "v" else "v") + text[pm.end("f"):]})
                if (vm := RO_ST_VALUE.match(text)) is not None and (new := ro_st_other(vm.group("t"), vm.group("c"))) is not None and (name != "program_start" or holders - {"program_start"}):
                    add("ro-st-value-changed", x, f"{name}: a value row of {g} as {new}", edits={x: text[:text.rindex("== ") + 3] + new})
            for i, segment in enumerate(segments):
                add("ro-st-leaf-dropped", segment[0], f"{name}: leaf {i} of {g} out of the `{kw}` rows", drops=set(segment))
                add("ro-st-leaf-doubled", segment[0], f"{name}: leaf {i} of {g} twice in the `{kw}` rows", inserts=[(segment[-1], lines[x - 1], x) for x in segment], carry=True)
                if i + 1 < len(segments):
                    add("ro-st-leaves-swapped", segment[0], f"{name}: leaves {i} and {i + 1} of {g} exchanged in the `{kw}` rows", drops=set(segment),
                        inserts=[(segments[i + 1][-1], lines[x - 1], x) for x in segment], carry=True)
            if len(segments) > 1:
                add("ro-st-liveness-per-leaf", last, f"{name}: a liveness row of {g} after every leaf in the `{kw}` rows",
                    inserts=[(segment[-1], lines[last - 1], last) for segment in segments[:-1]], carry=True)
            if kw == "ensures" and name != "program_start":
                pm = RO_ST_HEAD.match(lines[first - 1])
                at = pm.group("cell")
                if at is not None:
                    add("ro-st-clause-permission", last, f"{name}: a share of {g} stated beside its group", inserts=[(last, f"{ind}ensures acc({at}.v_{pm.group('t')}, write / 4)", last)])
            if kw != "invariant" and name != "program_start" and (pm := RO_ST_HEAD.match(lines[first - 1])) is not None and (at := pm.group("cell")) is not None:
                t = pm.group("t")
                add("ro-st-clause-flag", last, f"{name}: a flag of {g} negated in a `{kw}` row", inserts=[(last, f"{ind}{kw} !{at}.d_{t}", last)])
                add("ro-st-clause-flag", last, f"{name}: a flag of {g} in a `{kw}` row", inserts=[(last, f"{ind}{kw} {at}.d_{t} && true", last)])
                add("ro-st-clause-null", last, f"{name}: a null test of {g} in a `{kw}` row", inserts=[(last, f"{ind}{kw} {at} != null", last)])
                value = values.get((g, at))
                if kw == "requires" and not t.startswith("fn_") and value is not None and (other := ro_st_other(t, value) or ("null" if value != "null" else None)) is not None:
                    add("ro-clause-value-added", last, f"{name}: a `requires` row stating another value of a cell of {g} added behind its group", inserts=[(last, f"{ind}requires {at}.v_{t} == {other}", last)])
        if scope != "contracts" or not groups:
            continue
        leaf = next((m for first, _l, hs in groups for x in hs if (m := RO_ST_HEAD.match(lines[x - 1])) and m.group("cell")), None)
        # the runs of the rows at a return or before a call
        run_row = re.compile(rf"^\s*assert (?:acc\((?:{RO_ST_SLOT})\.[vd]_[\w$']+, write / 2\)|forall k: Int :: \{{ loc\({RO_ST_MEMBER}, k\) \}} .* ==> acc\(loc\({RO_ST_MEMBER}, k\)\.[vd]_[\w$']+, write / 2\)|"
                             rf"perm\(lvloc\({re.escape(g)}\(\)\)\.lv\) >= \(write / 2\))$")
        run: list[int] = []
        for n in range(1, len(lines) + 2):
            if n <= len(lines) and run_row.match(lines[n - 1]) and f"{g}()" in lines[n - 1] and n in owner:
                run.append(n)
                continue
            if run:
                name = owner[run[0]].name
                add("ro-st-return-run-dropped", run[0], f"{name}: a run of {len(run)} rows of {g} dropped", drops=set(run))
                for x in run:
                    add("ro-st-return-row-dropped", x, f"{name}: a row of the run of {g} dropped", drops={x})
                    add("ro-st-return-share", x, f"{name}: a row of the run of {g} at `write / 3`", edits={x: lines[x - 1].replace("write / 2)", "write / 3)", 1)})
                run = []
        if leaf is None:
            continue
        at, t = leaf.group("cell"), leaf.group("t")
        literal = "false" if t == "bool" else "null" if t.startswith("ptr_") else "0"
        # one added line in each holder: behind the first statement that names a cell of the block
        seen: set[str] = set()
        for n, text in enumerate(lines, start=1):
            if n not in owner or not owner[n].has_body or owner[n].name in seen or owner[n].name.endswith("__wf") or f"{g}()" not in text or "member(" not in text:
                continue
            body = re.match(r"^(?P<ind>\s+)(?:assert|[A-Za-z_$][\w$']* :=) ", text)
            if body is None or run_row.match(text):
                continue
            name = owner[n].name
            seen.add(name)
            ind = body.group("ind")

            def inserted(cls: str, what: str, line: str) -> None:
                add(cls, n, f"{name}: {what}", inserts=[(n, ind + line, 0)])

            inserted("ro-st-store", f"a store into {g}", f"{at}.v_{t} := {literal}")
            inserted("ro-st-address-stored", f"the address of a cell of {g} stored into a field", f"t__rc.v_ptr_rc := {at}")
            inserted("ro-st-address-returned", f"the address of a cell of {g} assigned to `res`", f"res := {at}")
            inserted("ro-st-address-arithmetic", f"a pointer computed from the address of a cell of {g}", f"t__rc := loc(block_of({at}), offset_of({at}) + 1)")
            inserted("ro-st-acc-added", f"an `assert acc` of {g} outside the rows", f"assert acc({at}.v_{t}, write / 4)")
            inserted("ro-st-given", f"an `inhale` of {g}", f"inhale acc({at}.v_{t}, write / 2) // cerastes:inhale-ok 0032 mutant")
            inserted("ro-st-given", f"an `exhale` of {g}", f"exhale acc({at}.v_{t}, write / 2)")
        for n, text in enumerate(lines, start=1):
            if re.match(r"^\s*if \(.* \{ \}$", text) and f"{g}()" in text and n in owner:
                add("ro-st-split-body", n, f"{owner[n].name}: the split over {g} given a body", edits={n: text[:-len("{ }")] + f"{{ t__rc := {at} }}"})
        for meth in meths:
            if meth.name == "program_start" or (meth.has_body and not meth.name.endswith("__wf")):
                continue
            last = next((n for n in reversed(meth.rows) if lines[n - 1].lstrip().startswith("requires ")), None)
            if last is not None:
                add("ro-st-nonholder-read", last, f"{meth.name}: a `requires` that reads a cell of {g} in a method that holds no group", inserts=[(last, f"  requires {at}.v_{t} == {literal}", last)])
    # a global's member length exchanged for that of another member with the same index, in every row that states it (question 380 by PATH, Audit GL3 S2)
    every = {(int(k), int(v)) for text in lines for k, v in re.findall(r"len\(member\(.*?, ([0-9]+)\)\) == ([0-9]+)", text)}
    for n, text in enumerate(lines, start=1):
        if n not in owner or owner[n].name != "program_start":
            continue
        for m in RO_ST_LENGTH.finditer(text):
            k, value = int(m.group("k")), int(m.group("n"))
            for other in sorted(v for j, v in every if j == k and v != value):
                old = f"len(member({m.group('term')}, {k})) == {value}"
                edits = {x: row.replace(old + ")", f"{old[:-len(str(value))]}{other})") for x, row in enumerate(lines, start=1) if old + ")" in row}
                add("ro-st-facts-length-swap", n, f"program_start: `{old}` given the length {other} of another member {k}", edits=edits)
    if scope != "contracts":
        return out
    # the facts rows of the methods: a member's length another, or a fact about a cell conjoined to them
    for meth in meths:
        if meth.name == "program_start":
            continue
        facts = next((n for n in meth.rows if re.match(r"^\s*requires \(*len\(GB_", lines[n - 1])), None)
        if facts is None:
            continue
        text = lines[facts - 1]
        other = re.sub(r"(len\(member\(.*?\)\) == )([0-9]+)", lambda m: f"{m.group(1)}{int(m.group(2)) + 1}", text, count=1)
        if other != text:
            add("ro-st-facts-atom", facts, f"{meth.name}: the facts row with another member length", edits={facts: other})
        cell = next((at for (_g, at) in sorted(values) if at.startswith("loc(member(")), None)
        if cell is not None:
            add("ro-st-facts-atom", facts, f"{meth.name}: the facts row with a fact about a cell", edits={facts: f"{text} && ({cell}.d_{next(m.group('t') for x in lines if (m := RO_ST_VALUE.match(x)) and m.group('at') == cell)})"})
    ro_st_wf_mutants(lines, owner, blocks, add)
    # the ghosts of the definition checks: a value another than the leaf's, a second value, a value of no leaf
    by_id = {gid: g for g, gid in blocks.items()}
    for n, text in enumerate(lines, start=1):
        m = RO_ST_GHOST_RANGE.match(text)
        if m is None or n not in owner or not owner[n].name.endswith("__wf") or int(m.group("id")) not in by_id:
            continue
        g, ind, h = by_id[int(m.group("id"))], m.group("ind"), m.group("h")
        at = f"loc({g}(), 0)"
        for k in re.findall(r"_m([0-9]+)", m.group("path")):
            at = f"loc(member({at}, {k}), 0)"
        value = values.get((g, at))
        if value is None:
            continue
        other = ro_st_other("", value) or ("null" if value != "null" else "0")
        name = owner[n].name
        add("ro-st-wf-value", n, f"{name}: the ghost {h} assumed to be {other}, not the leaf's {value}", inserts=[(n, f"{ind}requires {h} == {other}", n)])
        add("ro-st-wf-value", n, f"{name}: the ghost {h} given its value twice", inserts=[(n, f"{ind}requires {h} == {value}", n), (n, f"{ind}requires {h} == {value}", n)])
        add("ro-st-wf-value", n, f"{name}: a value of the ghost of no leaf assumed", inserts=[(n, f"{ind}requires hv_g{int(m.group('id'))}_m99_pre == {value}", n)])
        for x, row in enumerate(lines, start=1):
            if x in owner and owner[x] is owner[n] and row.strip() == f"requires {h} == {value}":
                add("ro-st-wf-value", x, f"{name}: the value row of {h} as {other}", edits={x: row[:row.rindex("== ") + 3] + other})
    return out


# a member length of a global's slot, as `program_start`'s facts row states it
RO_ST_LENGTH = re.compile(r"len\(member\((?P<term>(?:loc\(member\()*loc\(GB_[\w$']+\(\), 0\)(?:, [0-9]+\), 0\))*), (?P<k>[0-9]+)\)\) == (?P<n>[0-9]+)")


RO_ST_WF_ALIAS = re.compile(r"^(?P<ind>\s*)requires \((?P<cond>.+) == (?P<other>.+)\) ==> \((?P<a>hv[\w$']*) == (?P<b>hv[\w$']*)\)$")


def ro_st_wf_mutants(lines: list[str], owner: dict[int, Method], blocks: dict[str, int], add) -> None:
    """`ro-st-wf-equate` and `ro-st-wf-pointer-count`: the implication rows and the pointer ghosts of the definition checks of the `const` structures (Audit GL2 S1, S2)."""
    by_id = {gid: g for g, gid in blocks.items()}
    ghosts: dict[tuple[int, str], list[tuple[str, str, int]]] = {}  # (the method's line, state) -> (ghost, its leaf's address, the range row)
    for n, text in enumerate(lines, start=1):
        m = RO_ST_GHOST_RANGE.match(text)
        if m is None or n not in owner or not owner[n].name.endswith("__wf") or int(m.group("id")) not in by_id:
            continue
        at = f"loc({by_id[int(m.group('id'))]}(), 0)"
        for k in re.findall(r"_m([0-9]+)", m.group("path")):
            at = f"loc(member({at}, {k}), 0)"
        ghosts.setdefault((owner[n].line, m.group("h").rsplit("_", 1)[1]), []).append((m.group("h"), at, n))
    for (_head, _state), found in ghosts.items():
        h1, at1, n = found[0]
        name = owner[n].name
        ind = re.match(r"\s*", lines[n - 1]).group()
        block = by_id[int(re.match(r"hv_g([0-9]+)", h1).group(1))]

        def equated(what: str, cond: str, other: str, n=n, ind=ind, name=name, h1=h1) -> None:
            add("ro-st-wf-equate", n, f"{name}: {h1} equated with {other} {what}", inserts=[(n, f"{ind}requires {cond} ==> ({h1} == {other})", n)])

        for h2, _at2, _n2 in found[1:2]:
            equated("under a condition on another address", f"(loc({block}(), 0) == loc({block}(), 0 + 0))", h2)
            guard = f"(((block_of({at1}) == block_of({at1})) && (offset_of({at1}) <= offset_of({at1}))) && (offset_of({at1}) < (offset_of({at1}) + 3)))"
            equated("under a bounds guard", guard, h2)
            equated("under a guard under `|| true`", f"(((block_of({at1}) == block_of({at1}))) || true)", h2)
        formal = next((m.group("h") for x, row in enumerate(lines, start=1) if x in owner and owner[x] is owner[n]
                       and (m := re.match(r"^\s*requires \(\(?-?[0-9]+\)? <= (?P<h>hv_(?:e[0-9]+|[0-9]+(?:_m[0-9]+)*)_" + h1.rsplit("_", 1)[1] + r")\) && ", row))), None)
        if formal is not None:
            equated("under a condition on one address spelled twice", f"({at1} == loc(block_of({at1}), offset_of({at1})))", formal)
            if (leaf := re.fullmatch(r"loc\(member\((?P<in>.+), (?P<k>[0-9]+)\), 0\)", at1)) is not None:
                equated("under a condition on the address respelled with an index that reads a name", f"({at1} == loc(member({leaf['in']}, {leaf['k']}), ({h1} - {h1})))", formal)
                respelled = at1.replace(f"loc({block}(), 0)", f"loc({block}(), (0 * {h1}))")
                equated("under a condition on the address whose root is respelled", f"({at1} == {respelled})", formal)
        for x, row in enumerate(lines, start=1):
            if x not in owner or owner[x] is not owner[n] or (am := RO_ST_WF_ALIAS.match(row)) is None:
                continue
            for side in ("a", "b"):
                ghost = am.group(side)
                if (gm := re.match(r"hv_g([0-9]+)", ghost)) is None or int(gm.group(1)) not in by_id or not ghost.endswith(h1.rsplit("_", 1)[1]):
                    continue
                for h2, _at2, _n2 in found:
                    if h2 not in (am.group("a"), am.group("b")):
                        new = row[:am.start(side)] + h2 + row[am.end(side):]
                        add("ro-st-wf-equate", x, f"{name}: the ghost {ghost} of an equality exchanged for {h2}", edits={x: new})
                        break
                add("ro-st-wf-equate", x, f"{name}: the condition of an equality of ghosts turned `!=`", edits={x: row.replace(" == ", " != ", 1)})
    for n, text in enumerate(lines, start=1):
        if n not in owner or not owner[n].name.endswith("__wf") or (m := re.match(r"^\s*requires \(\((?P<h>hv_g(?P<id>[0-9]+)(?:_m[0-9]+)+_(?:pre|post)) == null\)", text)) is None or int(m.group("id")) not in by_id:
            continue
        h, name = m.group("h"), owner[n].name
        counts = list(re.finditer(rf"len\((?:member\(loc\()*member\({h}, [0-9]+\)(?:, 0\), [0-9]+\))*\) == (?P<n>[0-9]+)", text))
        for k, fact in enumerate(counts):
            value = int(fact.group("n"))
            for other in [value + 1] + ([1] if value != 1 else []):
                add("ro-st-wf-pointer-count", n, f"{name}: length {k} of {h} as {other}", edits={n: text[:fact.start("n")] + str(other) + text[fact.end("n"):]})
        if counts:
            add("ro-st-wf-pointer-count", n, f"{name}: a length of a member {h}'s type does not have", edits={n: text[:counts[0].end()] + f") && (len(member({h}, 9)) == 1" + text[counts[0].end():]})


# The frozen `const` locals of record 0078 (the lint's `lint_freezes`): one row of a freeze, of an exit of a local or of a loop over its array changed at a time.
FZ_LIVE = re.compile(r"acc\(lvloc\(block_of\((?P<v>[\w$']+)\)\)\.lv(?P<a>, write / 2)?\)")
FZ_LOOP_MESSAGES = ("this loop begins without the permission to ", "an iteration of this loop ends without the permission to ")
# a parenthesized argument list, nested to four levels (the cells of a frozen local: `x`, `loc(member(x, k), 0)`, `loc(block_of(x), k)` and nestings)
FZ_PARENS = r"\((?:[^()]|\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\))*\)"
FZ_CELL = rf"(?:loc{FZ_PARENS}|[\w$']+)"
FZ_BARE_ACC = re.compile(rf"acc\((?P<cell>{FZ_CELL}\.[vd]_[\w$']+)\)")
FZ_EXACT_ROW = re.compile(r"^\s*assert perm\(loc\(block_of\([\w$']+\), 0\)\.v_[\w$']+\) == \(write / 2\)$")
FZ_PERM_NE = re.compile(rf"(?P<p>perm\({FZ_CELL}\.[vd]_[\w$']+\) != )write\)")


FZ_CALL = re.compile(r"^(?P<i>\s*)fz_(?P<k>arr|sarr|carr)_(?P<t>[\w$']+)\((?P<r>[\w$']+), (?P<n>[0-9]+)\)$")
FZ_METHOD = re.compile(r"^method fz_(?P<k>arr|sarr|carr)_(?P<t>[\w$']+)\(")
# an exit's row of an array of rows or of structures: every cell of one value leaf at exactly the const share
FZ_CELLS_ROW = re.compile(r"^\s*assert forall k: Int(?:, j: Int)? :: \{ .+ \} .+ ==> \(perm\(.+\.v_[\w$']+\) == \(write / 2\)\)$")
FZ_TAG = "// cerastes:trusted-contract the freeze of an array"


def fz_runs(lines: list[str]) -> tuple[list[list[int]], list[list[int]]]:
    """(the freeze runs, the exit runs): the consecutive `exhale` lines and calls of `fz_arr_<t>`, `fz_sarr_E` and `fz_carr_E`; a run that gives a liveness cell up is an exit, one of amounts or calls alone a freeze."""
    runs: list[list[int]] = []
    for n, text in enumerate(lines, start=1):
        if not (text.lstrip().startswith("exhale ") or FZ_CALL.match(text)):
            continue
        if runs and runs[-1][-1] == n - 1:
            runs[-1].append(n)
        else:
            runs.append([n])
    exits = [r for r in runs if any(FZ_LIVE.search(lines[n - 1]) for n in r)]
    freezes = [r for r in runs if r not in exits and any("write / 2" in lines[n - 1] or FZ_CALL.match(lines[n - 1]) for n in r)]
    return freezes, exits


def fz_rows_before(lines: list[str], n: int) -> list[int]:
    """The `assert` lines (and temporaries) right above line `n`."""
    out: list[int] = []
    k = n - 1
    while k >= 1 and lines[k - 1].lstrip().startswith(("assert ", "t__", "fz__")):
        out.append(k)
        k -= 1
    return out


def fz_half(text: str) -> str:
    """A cell's `acc` and `perm(..) != write` at the half (the liveness cell's left as it is)."""
    text = FZ_BARE_ACC.sub(lambda m: f"acc({m.group('cell')}, write / 2)", text)
    return FZ_PERM_NE.sub(lambda m: m.group("p") + "(write / 2))", text)


def fz_whole(text: str) -> str:
    return text.replace("(write / 2)", "write").replace(", write / 2)", ")")


def fz_edge_mutants(lines: list[str], classes: frozenset[str], freezes: list[list[int]], map_text: str | None) -> list[Mutant]:
    """A freeze on an edge (record 0078 item 2, "A `switch` body": a freeze run that a later run of the same locals follows, before a `goto l_brk__<n>`) dropped, and the freeze of the declaration put once more before a
    jump to the break label that stands behind it."""
    if not classes & {"freeze-edge-dropped", "freeze-edge-late"}:
        return []
    out: list[Mutant] = []
    names = [frozenset(re.findall(r"(?<![\w$'])(v_[\w$']+)", " ".join(lines[n - 1] for n in run))) for run in freezes]
    jumps = [n for n, text in enumerate(lines, start=1) if re.match(r"\s*goto l_brk__[0-9]+$", text)]

    def methods_end(n: int) -> int:
        return next((k for k in range(n, len(lines) + 1) if lines[k - 1] == "}"), len(lines))
    for i, run in enumerate(freezes):
        later = any(names[j] == names[i] and freezes[j][0] <= methods_end(run[0]) for j in range(i + 1, len(freezes)))
        if later:
            if "freeze-edge-dropped" in classes:
                out.append(Mutant("freeze-edge-dropped", run[0], f"the freeze on an edge at {run[0]} dropped", drops=set(run)))
            continue
        # the freeze of the declaration: its rows and `exhale`s once more before a jump behind it
        block = [k for k in fz_rows_before(lines, run[0]) if lines[k - 1].lstrip().startswith("assert ")][::-1] + run
        for n in [n for n in jumps if run[-1] < n <= methods_end(run[0])]:
            if "freeze-edge-late" in classes:
                out.append(Mutant("freeze-edge-late", n, f"the freeze at {run[0]} once more before the jump at {n}", inserts=[(n - 1, lines[k - 1], k) for k in block]))
    return out


FZ_SARR_CLAUSE = re.compile(r"^  (?P<kw>requires|ensures) forall k: Int(?:, j: Int)? :: \{ (?P<leaf>.+?) \} ")


def fz_sarr_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    """The method `fz_sarr_E` or `fz_carr_E` (one leaf's clauses, one leaf's flag clauses, a hole in every range, a second binder that ends early, two leaves' clauses swapped) and the exit's row over every cell of a value leaf."""
    out: list[Mutant] = []
    for start, text in enumerate(lines, start=1):
        if not text.startswith(("method fz_sarr_", "method fz_carr_")):
            continue
        close = next(k for k in range(start, len(lines) + 1) if lines[k - 1] == "}")
        clauses = [(n, m) for n in range(start + 1, close) if (m := FZ_SARR_CLAUSE.match(lines[n - 1])) is not None]
        leaves = list(dict.fromkeys(m.group("leaf") for _n, m in clauses))
        for leaf in leaves:
            mine = {n for n, m in clauses if m.group("leaf") == leaf}
            if "freeze-sarr-leaf-dropped" in classes and len(leaves) > 1:
                out.append(Mutant("freeze-sarr-leaf-dropped", min(mine), f"the clauses of the leaf `{leaf}` of the method at {start} dropped", drops=mine))
            if "freeze-sarr-flag-dropped" in classes:
                flags = {n for n in mine if re.search(r"\.d_[\w$']+", lines[n - 1].split(" ==> ", 1)[1])}
                out.append(Mutant("freeze-sarr-flag-dropped", min(flags), f"the flag clauses of the leaf `{leaf}` of the method at {start} dropped", drops=flags))
        if "freeze-sarr-hole" in classes:
            out.append(Mutant("freeze-sarr-hole", start, f"every range of the method at {start} with a hole", {n: lines[n - 1].replace("(k < n))", "(k < n)) && (k != 1)", 1) for n, _m in clauses}))
        if "freeze-sarr-bound" in classes and (cm := next((c for n, _m in clauses if (c := re.search(r"\(j < (?P<c>[0-9]+)\)", lines[n - 1]))), None)) is not None:
            old = cm.group(0)
            new = f"(j < {int(cm.group('c')) - 1})"
            out.append(Mutant("freeze-sarr-bound", start, f"the second binder of the method at {start} ends early", {n: lines[n - 1].replace(old, new) for n, _m in clauses if old in lines[n - 1]}))
        if "freeze-sarr-order" in classes and len(leaves) > 1:
            first, second = ([n for n, m in clauses if m.group("leaf") == leaf] for leaf in leaves[:2])
            edits = {n: lines[k - 1] for n, k in zip([*first, *second], [*second, *first])}
            out.append(Mutant("freeze-sarr-order", start, f"two leaves of the method at {start} swapped", edits))
    marked = [n for n, text in enumerate(lines, start=1) if text.lstrip().startswith("assert forall")]
    for n, text in enumerate(lines, start=1):
        if FZ_CELLS_ROW.match(text) is None:
            continue
        if "freeze-cells-row-dropped" in classes:
            out.append(Mutant("freeze-cells-row-dropped", n, f"the row over every cell at {n} dropped", drops={n}))
        if "freeze-cells-row-short" in classes and (hm := re.search(r"\(k < (?P<c>[0-9]+)\)", text)) is not None:
            out.append(Mutant("freeze-cells-row-short", n, f"the row at {n} over one element fewer", {n: text.replace(hm.group(0), f"(k < {int(hm.group('c')) - 1})")}))
        if "freeze-cells-row-narrow" in classes and (jm := re.search(r"\(j < (?P<c>[0-9]+)\)", text)) is not None:
            out.append(Mutant("freeze-cells-row-narrow", n, f"the row at {n} over one cell of each element fewer", {n: text.replace(jm.group(0), f"(j < {int(jm.group('c')) - 1})")}))
        if "freeze-cells-row-early" in classes:
            # in front of the marked rows of its array
            top = n
            while top - 1 >= 1 and top - 1 in marked:
                top -= 1
            if top < n:
                out.append(Mutant("freeze-cells-row-early", n, f"the row at {n} in front of the marked rows", drops={n}, inserts=[(top - 1, text, n)], carry=True))
        if "freeze-cells-row-category" in classes and map_text is not None:
            out.append(Mutant("freeze-cells-row-category", n, f"the row at {n} mapped to another category", retags={n: ("permission", "another message")}))
    return out


def fz_call_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The freeze of an array by `fz_arr_<t>`, `fz_sarr_E` or `fz_carr_E`: one line of the method, or one call, changed at a time."""
    out: list[Mutant] = []
    types = [(m.group("k"), m.group("t")) for text in lines if (m := FZ_METHOD.match(text))]
    for start, text in enumerate(lines, start=1):
        if FZ_METHOD.match(text) is None:
            continue
        close = next(k for k in range(start, len(lines) + 1) if lines[k - 1] == "}")
        opened = close - 1
        if "freeze-method-body-dropped" in classes:
            out.append(Mutant("freeze-method-body-dropped", start, f"the body of the method at {start} dropped", drops={opened, close}))
            out.append(Mutant("freeze-method-body-dropped", start, f"the method at {start} trusted instead of proved", drops={opened, close}, inserts=[(start - 1, FZ_TAG, 0)]))
        if "freeze-method-tagged" in classes:
            out.append(Mutant("freeze-method-tagged", start, f"the method at {start} with a trusted-contract tag", inserts=[(start - 1, FZ_TAG, 0)]))
        for n in range(start + 1, opened):
            row = lines[n - 1]
            if "freeze-ensures-whole" in classes and row.startswith("  ensures ") and ", write / 2)" in row:
                out.append(Mutant("freeze-ensures-whole", n, f"the `ensures` at {n} at `write`", {n: row.replace(", write / 2)", ")")}))
            if "freeze-old-dropped" in classes and row.startswith("  ensures ") and " == old(" in row:
                out.append(Mutant("freeze-old-dropped", n, f"the clause on the values at {n} dropped", drops={n}))
    # the arrays a method can name: its allocations of arrays and the temporaries of its freezes
    methods: list[tuple[int, int]] = []
    for start, text in enumerate(lines, start=1):
        if text.startswith("method "):
            methods.append((start, next((k for k in range(start, len(lines) + 1) if lines[k - 1] == "}"), start)))
    for n, text in enumerate(lines, start=1):
        cm = FZ_CALL.match(text)
        if cm is None:
            continue
        ind, t, r, count = cm.group("i"), cm.group("t"), cm.group("r"), int(cm.group("n"))
        kind = cm.group("k")

        def call(t2: str, r2: str, c2: int, k2: str = kind) -> str:
            return f"{ind}fz_{k2}_{t2}({r2}, {c2})"

        start, end = next(((a, b) for a, b in methods if a < n <= b), (1, len(lines)))
        if "freeze-count-less" in classes:
            out.append(Mutant("freeze-count-less", n, f"call at {n} over one slot fewer", {n: call(t, r, count - 1)}))
        if "freeze-count-more" in classes:
            out.append(Mutant("freeze-count-more", n, f"call at {n} over one slot more", {n: call(t, r, count + 1)}))
        if "freeze-array-swapped" in classes:
            others = {m.group("x") for k in range(start, end + 1) if (m := re.match(r"\s*(?P<x>[\w$']+) := (?:alloc_arr_[\w$']+\(|loc\(member\()", lines[k - 1]))
                      and not m.group("x").startswith("t__")} - {r}
            for other in sorted(others):
                out.append(Mutant("freeze-array-swapped", n, f"call at {n} over `{other}`", {n: call(t, other, count)}))
        if "freeze-type-swapped" in classes:
            for k2, other in sorted(set(types) - {(kind, t)}) or [("arr", "uchar" if t != "uchar" else "int")]:
                out.append(Mutant("freeze-type-swapped", n, f"call at {n} of the freeze `fz_{k2}_{other}`", {n: call(other, r, count, k2)}))
        if "freeze-call-dropped" in classes:
            out.append(Mutant("freeze-call-dropped", n, f"call at {n} dropped", drops={n}))
        if "freeze-call-doubled" in classes:
            out.append(Mutant("freeze-call-doubled", n, f"call at {n} stated twice", inserts=[(n, text, n)]))
        if "freeze-call-moved" in classes:
            store = next((k for k in range(n - 1, start, -1) if re.match(r"\s*[^ ]+\.v_[\w$']+ := ", lines[k - 1])), None)
            if store is not None:
                out.append(Mutant("freeze-call-moved", n, f"call at {n} moved in front of the store at {store}", drops={n}, inserts=[(store - 1, text, n)], carry=True))
        exhaled = next((k for k in range(start, end + 1) if lines[k - 1].lstrip().startswith("exhale ")), 0)
        if "freeze-call-quantified" in classes and exhaled and kind == "arr":
            # the two rows take the map entries of an `exhale` of the method, so that no rule of the map refuses them
            over = f"{ind}exhale forall k: Int :: {{ loc(block_of({r}), k) }} ((0 <= k) && (k < {count})) ==> acc(loc(block_of({r}), k)."
            out.append(Mutant("freeze-call-quantified", n, f"call at {n} replaced by the two quantified `exhale`s", drops={n}, inserts=[(n, f"{over}v_{t}, write / 2)", exhaled), (n, f"{over}d_{t}, write / 2)", exhaled)]))
    return out


FZ_SHARE = re.compile(r"^(?P<i>\s*)(?P<lhs>aw_(?P<k>[vd])[0-9]+__[0-9]+) := (?P<c>.+) \? \(write / 2\) : perm\((?P<l>.+\.[vd]_[\w$']+)\)$")


def fz_share_mutants(lines: list[str], classes: frozenset[str], freezes: list[list[int]]) -> list[Mutant]:
    """The amount of a loop's written `reads` atom that takes at most the const share: one place of the line changed at a time, the method's freezes dropped, and the form put on the other amounts."""
    out: list[Mutant] = []

    def clamp(lhs: str, loc: str) -> str:
        return f"  {lhs} := ((write / 2) < perm({loc})) ? (write / 2) : perm({loc})"

    for start, text in enumerate(lines, start=1):
        if not text.startswith("method "):
            continue
        end = next((k for k in range(start, len(lines) + 1) if lines[k - 1] == "}"), start)
        body = range(start, end + 1)
        shares = [(n, sm) for n in body if (sm := FZ_SHARE.match(lines[n - 1])) is not None]
        for n, sm in shares:
            line, loc, cond, ind = lines[n - 1], sm.group("l"), sm.group("c"), sm.group("i")
            test = f"((write / 2) < perm({loc}))"
            recv, field = loc.rsplit(".", 1)
            if "freeze-share-fraction" in classes:
                out.append(Mutant("freeze-share-fraction", n, f"amount at {n}: a quarter", {n: line.replace("write / 2", "write / 4")}))
                out.append(Mutant("freeze-share-fraction", n, f"amount at {n}: a quarter taken where the half is compared", {n: line.replace("? (write / 2)", "? (write / 4)")}))
            if "freeze-share-turned" in classes:
                out.append(Mutant("freeze-share-turned", n, f"amount at {n}: the comparison turned round", {n: line.replace(test, f"(perm({loc}) < (write / 2))")}))
            if "freeze-share-receiver" in classes:
                other = f"v_other__9.{field}"
                out.append(Mutant("freeze-share-receiver", n, f"amount at {n}: another receiver where nothing is clamped", {n: line[:line.rindex(f"perm({loc})")] + f"perm({other})"}))
                out.append(Mutant("freeze-share-receiver", n, f"amount at {n}: another receiver compared", {n: line.replace(test, f"((write / 2) < perm({other}))")}))
            if "freeze-share-field" in classes:
                swapped = f"{recv}.{'d' if field[0] == 'v' else 'v'}{field[1:]}"
                out.append(Mutant("freeze-share-field", n, f"amount at {n}: the other field", {n: line.replace(f"perm({loc})", f"perm({swapped})")}))
            if "freeze-share-guard" in classes:
                head = f"{ind}{sm.group('lhs')} := "
                tail = f" ? (write / 2) : perm({loc})"
                if cond == test:
                    out.append(Mutant("freeze-share-guard", n, f"amount at {n}: a guard that is not the atom's", {n: f"{head}((!(true)) && {test}){tail}"}))
                else:
                    out.append(Mutant("freeze-share-guard", n, f"amount at {n}: the guard not negated", {n: line.replace("((!", "((", 1)}))
                    out.append(Mutant("freeze-share-guard", n, f"amount at {n}: another guard", {n: f"{head}((!(true)) && {test}){tail}"}))
        if shares and "freeze-share-unfrozen" in classes:
            drops = {k for run in freezes for k in run if start < run[0] <= end}
            out.append(Mutant("freeze-share-unfrozen", shares[0][0], f"the form at {shares[0][0]} in a method whose freezes are dropped", drops=drops))
            # no frozen cell of the atom's field: its cell is read at a field no frozen local has, rows and all
            recv = shares[0][1].group("l").rsplit(".", 1)[0]
            field = re.compile(rf"(?<![\w$']){re.escape(recv)}\.(?P<f>[vd])_(?P<t>[\w$']+)")
            edits = {k: field.sub(lambda m: f"{recv}.{m.group('f')}_{m.group('t')}_other", lines[k - 1]) for k in body if field.search(lines[k - 1])}
            out.append(Mutant("freeze-share-unfrozen", shares[0][0], f"the form at {shares[0][0]} over a field of which no cell is frozen", edits))
        if "freeze-share-cap-dropped" in classes:
            for n, sm in shares:
                out.append(Mutant("freeze-share-cap-dropped", n, f"amount at {n}: this line alone without the cap", {n: f"{sm.group('i')}{sm.group('lhs')} := perm({sm.group('l')})"}))
        frozen = any(start < run[0] <= end for run in freezes)
        for n in body:
            t = lines[n - 1]
            if frozen and "freeze-share-owns" in classes and (om := re.match(r"\s*(?P<lhs>aw_[vd][0-9]+__[0-9]+) := write$", t)):
                flag = om.group("lhs")[3]
                rows = (rm.group("l") for k in range(n + 1, end + 1) if (rm := re.match(rf"\s*assert perm\((?P<l>[^()]+(?:\([^()]*\))*\.{flag}_[\w$']+)\) == write$", lines[k - 1])))
                if (loc := next(rows, None)) is not None:
                    out.append(Mutant("freeze-share-owns", n, f"the form on the `owns` amount at {n}", {n: clamp(om.group("lhs"), loc)}))
            if shares and "freeze-share-place" in classes and (km := re.match(r"\s*(?P<lhs>k[vd]_[\w$']+) := perm\((?P<l>.+\.[vd]_[\w$']+)\)$", t)):
                out.append(Mutant("freeze-share-place", n, f"the form on the snapshot of a place at {n}", {n: clamp(km.group("lhs"), km.group("l"))}))
    return out


def fz_uses(line: str, names: set[str]) -> bool:
    """Whether `line` stores into one of `names` (a local and the temporaries bound to its slots), keeps the address of one in another place, or hands it to a call."""
    one = "|".join(map(re.escape, sorted(names)))
    text = line.strip()
    if text.startswith(("assert ", "exhale ", "invariant ", "if ", "var ")):
        return False
    if re.match(rf"(?:{one})\.[vd]_[\w$']+ := ", text) or re.match(rf"loc\((?:block_of|member)\((?:{one})\b[^=]*\.[vd]_[\w$']+ := ", text):
        return True
    am = re.match(r"(?P<lhs>[^=]+?) := (?P<e>.+)$", text)
    if am is None or (am.group("e").startswith("loc(") and (am.group("lhs") in names or re.fullmatch(r"(?:t|fz)__[0-9]+", am.group("lhs")) is not None)):
        # a temporary of the lowering bound to a slot (of an element of a row or of a structure too, whose name the list may not hold) changes no permission: a freeze moved behind it stands as well
        return False
    # an amount's snapshot (`perm(..)`) reads no cell and keeps no address
    held = re.sub(r"perm\((?:[^()]|\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\))*\)", "0", am.group("e"))
    # nor does a read of a cell's value or flag (`loc(..).v_int`): the freeze moved behind one stands as well
    while (fm := re.search(r"\.[vd]_[\w$']+", held)) is not None:
        k, depth = fm.start(), 0
        while k > 0 and held[k - 1] == ")" or depth:
            k -= 1
            depth += {")": 1, "(": -1}.get(held[k], 0)
        while k > 0 and re.match(r"[\w$']", held[k - 1]):
            k -= 1
        held = held[:k] + "0" + held[fm.end():]
    return re.search(rf"(?<![\w$'.])(?:{one})(?![\w$'.])", held) is not None


FZ_FILL = re.compile(r"^(?P<i>\s*)zero_arr_(?P<t>[\w$']+)\((?P<first>[\w$']+), (?P<n>[0-9]+)\)$")


def fz_late_mutants(lines: list[str], classes: frozenset[str], x: str, start: int, end: int, run: list[int]) -> list[Mutant]:
    """A freeze of `x` that stands too late for an initialization (`run`: its statements, in the method of the lines `start` to `end`): behind a store through an address that a conditional binds, behind a
    store into an element that a fill had written, behind a second fill, and with the fill behind a store of the array."""
    out: list[Mutant] = []
    # the freeze's own rows are the `assert`s right above it, past the bindings of its own temporaries: the rows of the initializer's last store stand above that store
    top = run[0]
    while lines[top - 2].lstrip().startswith(("assert ", "fz__")):
        top -= 1
    block = [k for k in range(top, run[0]) if lines[k - 1].lstrip().startswith("assert ")] + run
    method = range(start, end + 1)
    one = re.escape(x)

    def stored(t: str, after: int) -> int | None:
        """The line of the flag's store through the temporary `t`, below `after`."""
        return next((j for j in range(after + 1, end) if re.match(rf"\s*{t}\.d_[\w$']+ := ", lines[j - 1])), None)

    if "freeze-conditional-address" in classes:
        allocs = {m.group("x"): m.group("f") for k in method if (m := re.match(r"\s*(?P<x>v_[\w$']+) := (?P<f>alloc_[\w$']+\(.*\))$", lines[k - 1]))}
        for k in range(block[-1] + 1, end):
            bm = re.match(r"\s*(?P<t>t__[0-9]+) := loc\((?:block_of|member)\((?P<y>v_[\w$']+)[,)]", lines[k - 1])
            if bm is None or bm.group("y") == x or allocs.get(bm.group("y")) != allocs.get(x) or x not in allocs:
                continue
            if sum(1 for j in method if re.match(rf"\s*{bm.group('t')} := ", lines[j - 1])) < 2 or (at := stored(bm.group("t"), k)) is None:
                continue
            turned = re.sub(rf"(?<![\w$']){re.escape(bm.group('y'))}(?![\w$'])", x, lines[k - 1])
            out.append(Mutant("freeze-conditional-address", block[0], f"the branch at {k} turned to `{x}` and its freeze moved behind the store at {at}", {k: turned},
                              drops=set(block), inserts=[(at, lines[j - 1], j) for j in block], carry=True))
    for f in [k for k in range(start, block[0]) if FZ_FILL.match(lines[k - 1])]:
        fm = FZ_FILL.match(lines[f - 1])
        first, ind, count = fm.group("first"), fm.group("i"), int(fm.group("n"))
        if first == x:
            element = rf"loc\(block_of\({one}\), offset_of\({one}\) \+ (?P<k>[0-9]+)\)"
            address = lambda k: f"loc(block_of({x}), offset_of({x}) + {k})"
        else:
            member = next((m.group("m") for j in range(start, f) if (m := re.match(rf"\s*{first} := loc\(member\({one}, (?P<m>[0-9]+)\), 0\)$", lines[j - 1]))), None)
            if member is None:
                continue
            element = rf"loc\(member\({one}, {member}\), (?P<k>[0-9]+)\)"
            address = lambda k, member=member: f"loc(member({x}, {member}), {k})"
        writes = [(int(m.group("k")), at) for j in range(f + 1, block[0]) if (m := re.match(rf"\s*(?P<t>t__[0-9]+) := {element}$", lines[j - 1])) and (at := stored(m.group("t"), j)) is not None]
        if "freeze-filled-store" in classes and len(writes) + 1 < count:
            over = len(writes) + 1
            new = [f"{ind}t__990 := {address(over)}", f"{ind}t__990.v_{fm.group('t')} := 0", f"{ind}t__990.d_{fm.group('t')} := true"]
            out.append(Mutant("freeze-filled-store", f, f"a store into the filled element {over} of the array of the fill at {f}, in front of the freeze", inserts=[(block[0] - 1, t, 0) for t in new]))
        if "freeze-second-fill" in classes:
            out.append(Mutant("freeze-second-fill", f, f"the fill at {f} once more in front of the freeze", inserts=[(block[0] - 1, lines[f - 1], f)]))
        if "freeze-fill-late" in classes and writes:
            out.append(Mutant("freeze-fill-late", f, f"the fill at {f} moved behind the store at {writes[0][1]}", drops={f}, inserts=[(writes[0][1], lines[f - 1], f)], carry=True))
    return out


def fz_audit_mutants(lines: list[str], classes: frozenset[str], freezes: list[list[int]], exits: list[list[int]], map_text: str | None) -> list[Mutant]:
    """The freeze moved down, a statement or a row made to hold only sometimes, the exits of a local dropped, the call's category, and the local assigned again."""
    out: list[Mutant] = []
    bounds = [(n, next((k for k in range(n, len(lines) + 1) if lines[k - 1] == "}"), n)) for n, text in enumerate(lines, start=1) if text.startswith("method ")]

    def method_of(n: int) -> tuple[int, int]:
        return next(((a, b) for a, b in bounds if a < n <= b), (1, len(lines)))

    def temps_of(n: int) -> dict[str, str]:
        """The temporaries of the method of line `n`, each with the name it is bound to a slot of (a method has its own numbering)."""
        a, b = method_of(n)
        return {m.group("t"): m.group("x") for text in lines[a - 1:b] if (m := re.match(r"\s*(?P<t>(?:t|fz)__[0-9]+) := loc\((?:member|block_of)\((?P<x>[\w$']+)[,)]", text))}

    def local_of(run: list[int]) -> str | None:
        for name in re.findall(r"(?<![\w$'])(v_[\w$']+|fz__[0-9]+)(?![\w$'])", " ".join(lines[n - 1] for n in run)):
            return temps_of(run[0]).get(name, name)
        return None

    def weaken(line: str) -> str | None:
        """A term of a row that states less: a comparison guarded by `false`, or the liveness cell at `none` as well."""
        if (m := re.match(r"^(\s*assert !\(.*?)(perm\((?:[^()]|\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\))*\) != (?:write|\(write / 2\)))(.*)$", line)) is not None:
            return f"{m.group(1)}{m.group(2)} && false && {m.group(2)}{m.group(3)}"
        if (m := re.match(r"^(\s*assert )(perm\(lvloc\(.*\)\.lv\)) == write$", line)) is not None:
            return f"{m.group(1)}{m.group(2)} == none || {m.group(2)} == write"
        if (m := re.match(r"^(\s*assert forall .* ==> )(acc\(.*\))$", line)) is not None:
            return f"{m.group(1)}(false ==> {m.group(2)})"
        if FZ_CELLS_ROW.match(line) is not None:
            head, _sep, tail = line.rpartition(" ==> ")
            return f"{head} ==> (false ==> {tail})"
        return None

    internal = {int(f[0]) for e in (map_text or "").split("\n") if len(f := e.split("\t")) >= 3 and f[0].isdigit() and f[2] == "internal"}

    def conditional(line: str) -> list[str]:
        """The `exhale` with every permission of it under a condition that does not hold, and with the first alone under one."""
        spans = []
        for m in re.finditer(r"(?<![\w$'.])acc\(", line):
            depth = 0
            for k in range(m.end() - 1, len(line)):
                depth += {"(": 1, ")": -1}.get(line[k], 0)
                if depth == 0:
                    spans.append((m.start(), k + 1))
                    break
        if not spans or "forall" in line:
            return []
        every, last = "", 0
        for a, b in spans:
            every, last = every + line[last:a] + f"(false ==> {line[a:b]})", b
        a, b = spans[0]
        return [every + line[last:], line[:a] + f"(true ? true : {line[a:b]})" + line[b:]]

    last_of: dict[tuple[int, str], int] = {}
    for i, run in enumerate(freezes):
        if (x := local_of(run)) is not None:
            last_of[(method_of(run[0])[0], x)] = i
    for (start, x), i in sorted(last_of.items()):
        run = freezes[i]
        end = method_of(run[0])[1]
        names = {x} | {t for t, of in temps_of(run[0]).items() if of == x}
        block = [k for k in fz_rows_before(lines, run[0]) if lines[k - 1].lstrip().startswith("assert ")][::-1] + run
        if "freeze-moved-down" in classes:
            used = next((k for k in range(run[-1] + 1, end) if k not in block and fz_uses(lines[k - 1], names)), None)
            if used is not None:
                out.append(Mutant("freeze-moved-down", run[0], f"the freeze of the declaration at {run[0]} moved behind line {used}", drops=set(block), inserts=[(used, lines[k - 1], k) for k in block], carry=True))
        # the same freeze behind every store that follows it: a freeze that stands too late hides the stores in front of it (the array has no zero fill, whose own order rule would judge them)
        if "freeze-moved-down" in classes and not any(t.strip().startswith(("zero_arr_", "copy_arr_")) and re.search(rf"(?<![\w$']){re.escape(x)}(?![\w$'])", t) for t in lines[start - 1:end]):
            bound = {m.group("t") for t in lines[start - 1:end] if (m := re.match(rf"\s*(?P<t>t__[0-9]+) := loc\(.*?(?:member|block_of)\({re.escape(x)}[,)]", t))}
            receiver = "|".join(map(re.escape, sorted(bound | {x})))
            stores = [k for k in range(run[-1] + 1, end) if k not in block and re.match(rf"\s*(?:(?:{receiver})\.[vd]_[\w$']+|loc\((?:block_of|member)\((?:{receiver})\b[^=]*\.[vd]_[\w$']+) := ", lines[k - 1])]
            if stores:
                last = max(stores)
                out.append(Mutant("freeze-moved-down", run[0], f"the freeze of the declaration at {run[0]} moved behind every store, to line {last}", drops=set(block), inserts=[(last, lines[k - 1], k) for k in block], carry=True))
        # the same freeze behind the first store that the program makes into a `const` object (the row's map entry says so): the freeze stands between the parts of one object, or behind stores into all of them
        said = {int(e[0]) for line in (map_text or "").splitlines() if len(e := line.split("\t")) > 6 and e[0].isdigit() and "is a `const` object" in e[6]}
        if "freeze-moved-down" in classes and said:
            bound = {m.group("t") for t in lines[start - 1:end] if (m := re.match(rf"\s*(?P<t>t__[0-9]+) := loc\(.*?(?:member|block_of)\({re.escape(x)}[,)]", t))}
            own = re.compile(rf"(?<![\w$'])(?:{'|'.join(map(re.escape, sorted(bound | {x})))})(?![\w$'])")
            first = next((k for k in range(run[-1] + 1, end) if k in said and own.search(lines[k - 1])), None)
            stored = [] if first is None else [k for k in range(first + 1, min(first + 3, end)) if re.search(r"\.[vd]_[\w$']+ := ", lines[k - 1])]
            if stored:
                out.append(Mutant("freeze-moved-down", run[0], f"the freeze of the declaration at {run[0]} moved behind the store into a `const` member, to line {stored[-1]}", drops=set(block), inserts=[(stored[-1], lines[k - 1], k) for k in block], carry=True))
        if "freeze-reassigned" in classes:
            out.append(Mutant("freeze-reassigned", run[0], f"`{x}` assigned behind its freeze at {run[0]}", inserts=[(run[-1], f"  {x} := null", 0)]))
        out += fz_late_mutants(lines, classes, x, start, end, run)
    for run in freezes:
        for n in run:
            text = lines[n - 1]
            cm = FZ_CALL.match(text)
            if "freeze-conditional" in classes:
                if cm is not None:
                    out.append(Mutant("freeze-conditional", n, f"call at {n} in a branch", inserts=[(n - 1, "  if (false) {", 0), (n, "  }", 0)]))
                else:
                    out += [Mutant("freeze-conditional", n, f"freeze at {n} made conditional", {n: t}) for t in conditional(text)]
            if cm is not None and "freeze-call-category" in classes and map_text is not None:
                out.append(Mutant("freeze-call-category", n, f"the call at {n} mapped to another category", retags={n: ("permission", "another message")}))
        if "freeze-row-weakened" in classes:
            for k in fz_rows_before(lines, run[0]):
                # the freeze's own rows: below the initializer's last store through a temporary
                if any(re.match(r"\s*(?:t|fz)__[0-9]+\.[vd]_[\w$']+ := ", lines[j - 1]) for j in range(k + 1, run[0])):
                    break
                if k in internal and (t := weaken(lines[k - 1])) is not None:
                    out.append(Mutant("freeze-row-weakened", k, f"row at {k} before a freeze weakened", {k: t}))
    gone: dict[tuple[int, str], set[int]] = {}
    for run in exits:
        if not any("write / 2" in lines[n - 1] for n in run):
            continue
        rows = fz_rows_before(lines, run[0])
        if "freeze-row-weakened" in classes:
            for k in rows:
                if ("(write / 2)" in lines[k - 1] or ".lv)" in lines[k - 1] or ", write / 2)" in lines[k - 1]) and (t := weaken(lines[k - 1])) is not None:
                    out.append(Mutant("freeze-row-weakened", k, f"row at {k} before an exit weakened", {k: t}))
        if "freeze-conditional" in classes:
            for n in run:
                out += [Mutant("freeze-conditional", n, f"exit at {n} made conditional", {n: t}) for t in conditional(lines[n - 1])]
        if (lv := next((m.group("v") for n in run if (m := FZ_LIVE.search(lines[n - 1]))), None)) is not None:
            gone.setdefault((method_of(run[0])[0], lv), set()).update(run)
    if "freeze-row-weakened" in classes:
        # the row that asks `write` for a store into a frozen local: what makes a write of a `const` object fail
        for (start, x), i in sorted(last_of.items()):
            run = freezes[i]
            for n in range(run[-1] + 1, method_of(run[0])[1]):
                if re.match(rf"\s*{re.escape(x)}\.[vd]_[\w$']+ := ", lines[n - 1]) is None:
                    continue
                k = next((k for k in range(n - 1, run[-1], -1) if lines[k - 1].lstrip().startswith("assert ")), None)
                if k is not None and f"perm({x}." in lines[k - 1] and (t := weaken(lines[k - 1])) is not None:
                    out.append(Mutant("freeze-row-weakened", k, f"the row of a store into `{x}` at {k} weakened", {k: t}))
    if "freeze-exit-dropped" in classes:
        for (start, x), drops in sorted(gone.items()):
            if (start, x) not in last_of:
                continue
            end = next(b for a, b in bounds if a == start)
            every = {n for run in exits if start < run[0] <= end and any((m := FZ_LIVE.search(lines[k - 1])) and m.group("v") == x for k in run) for n in run}
            every |= {k for n in sorted(every) for k in fz_rows_before(lines, n) if lines[k - 1].lstrip().startswith("assert ") and x in lines[k - 1]}
            out.append(Mutant("freeze-exit-dropped", min(every), f"every exit of `{x}` dropped", drops=every))
    return out


def freeze_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    out: list[Mutant] = []
    freezes, exits = fz_runs(lines)
    # a temporary bound to a member of a local names the member's block: `t__N := loc(member(X, k), 0)`
    member_of = {m.group("t"): m.group("x") for text in lines if (m := re.match(r"\s*(?P<t>(?:t|fz)__[0-9]+) := loc\(member\((?P<x>[\w$']+), [0-9]+\), 0\)$", text))}
    halved: set[str] = set()  # the locals that some freeze halves
    for run in freezes:
        first = run[0]
        for name in re.findall(r"(?<![\w$'])(v_[\w$']+|(?:t|fz)__[0-9]+)(?![\w$'])", " ".join(lines[n - 1] for n in run)):
            halved.add(member_of.get(name, name))
        if "freeze-dropped" in classes:
            out.append(Mutant("freeze-dropped", first, f"freeze at {first} dropped", drops=set(run)))
        if "freeze-doubled" in classes:
            out.append(Mutant("freeze-doubled", first, f"freeze at {first} stated twice", inserts=[(run[-1], lines[n - 1], n) for n in run]))
        for cls, amount in (("freeze-quarter", "write / 4"), ("freeze-whole", "write"), ("freeze-none", "none")):
            if cls in classes and any("write / 2" in lines[n - 1] for n in run):
                out.append(Mutant(cls, first, f"freeze at {first} at `{amount}`", {n: lines[n - 1].replace("write / 2", amount) for n in run if "write / 2" in lines[n - 1]}))
        if "freeze-field-dropped" in classes:
            for n in run:
                text = lines[n - 1]
                m = re.match(r"^(\s*exhale )(acc\(.*, write / 2\)) && (acc\(.*, write / 2\))$", text)
                if m is not None:
                    for which, keep in (("value", m.group(3)), ("flag", m.group(2))):
                        out.append(Mutant("freeze-field-dropped", n, f"freeze at {n}: the {which} field dropped", {n: m.group(1) + keep}))
    out += fz_edge_mutants(lines, classes, freezes, map_text)
    out += fz_call_mutants(lines, classes)
    out += fz_sarr_mutants(lines, classes, map_text)
    out += fz_share_mutants(lines, classes, freezes)
    out += fz_audit_mutants(lines, classes, freezes, exits, map_text)
    if "freeze-exact-row-dropped" in classes:
        out += [Mutant("freeze-exact-row-dropped", n, f"exact row at {n} dropped", drops={n}) for n, text in enumerate(lines, start=1) if FZ_EXACT_ROW.match(text)]
    for run in exits:
        rows = fz_rows_before(lines, run[0])
        half = any("write / 2" in lines[n - 1] for n in run)
        if half:
            if "freeze-exit-whole" in classes:
                edits = {n: fz_whole(lines[n - 1]) for n in run + rows if "write / 2" in lines[n - 1]}
                out.append(Mutant("freeze-exit-whole", run[0], f"half exit at {run[0]} at `write`", edits))
            if "freeze-exit-liveness-half" in classes:
                n = next(n for n in run if FZ_LIVE.search(lines[n - 1]))
                out.append(Mutant("freeze-exit-liveness-half", n, f"exit at {n}: the liveness at half", {n: FZ_LIVE.sub(lambda m: f"acc(lvloc(block_of({m.group('v')})).lv, write / 2)", lines[n - 1])}))
        elif "freeze-exit-half-early" in classes:
            edits = {n: fz_half(lines[n - 1]) for n in run + rows if fz_half(lines[n - 1]) != lines[n - 1]}
            if edits:
                out.append(Mutant("freeze-exit-half-early", run[0], f"whole exit at {run[0]} at the half", edits))
    if "freeze-loop-row-amount" in classes and halved:
        loop_rows: set[int] = set()
        for m in (map_text or "").split("\n"):
            f = m.split("\t")
            if len(f) >= 7 and f[6].startswith(FZ_LOOP_MESSAGES):
                loop_rows.add(int(f[0]))
        for n, text in enumerate(lines, start=1):
            t = text.lstrip()
            if not (t.startswith("invariant forall") or (t.startswith("assert forall") and n in loop_rows)):
                continue
            if not any(member_of.get(x, x) in halved for x in re.findall(r"block_of\(([\w$']+)\)", t)) or "acc(" not in t:
                continue
            new = fz_whole(text) if "write / 2" in text else fz_half(text)
            if new != text:
                out.append(Mutant("freeze-loop-row-amount", n, f"loop row at {n} at the wrong amount", {n: new}))
    return out


CH_ZERO_ROW = re.compile(r" && (?P<z>\(forall k: Int :: \{ loc\(block_of\(res\), k\) \} \(\(0 <= k\) && \(k < p_n__0\)\) ==> \(loc\(block_of\(res\), k\)\.d_(?P<t>schar|uchar) && \(loc\(block_of\(res\), k\)\.v_(?P=t) == 0\)\)\))\)$")
CH_COUNTED_HEAD = re.compile(r"^method f_(?P<r>malloc|calloc)__[0-9]+\(p_n__0: Int\) returns \(res: Ref\)$")
CH_BLOCK_ROW = re.compile(r"^  ensures \(!\(res == null\)\) ==> \(.*\.v_(?P<t>schar|uchar)\)\).*$")
CH_FREE_TAG = re.compile(r"^// cerastes:trusted-contract vlibc: free .*; typed view: the whole block of `(?P<t>signed char|unsigned char)` elements")


def ch_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The character-buffer classes (Part H): one row or tag of a counted view of a character element changed at a time."""
    out: list[Mutant] = []

    def want(c: str) -> bool:
        return c in classes

    for meth in meths:
        head = lines[meth.line - 1]
        hm = CH_COUNTED_HEAD.match(head)
        if meth.has_body or hm is None:
            if not meth.has_body and meth.name.startswith("f_free__"):
                tag = meth.line - 1
                while tag > 0 and lines[tag - 1].lstrip().startswith("//"):
                    tm = CH_FREE_TAG.match(lines[tag - 1])
                    if tm is not None and want("ch-free-name-char"):
                        out.append(Mutant("ch-free-name-char", tag, f"{meth.name}: the tag names the element `char`", {tag: lines[tag - 1].replace(f"`{tm.group('t')}`", "`char`", 1)}))
                    tag -= 1
            continue
        routine = hm.group("r")
        block = next((n for n in meth.rows if CH_BLOCK_ROW.match(lines[n - 1])), None)
        tags = [n for n in range(meth.line - 1, max(meth.line - 4, 0), -1) if lines[n - 1].lstrip().startswith("// cerastes:trusted-contract")]
        if block is None:
            continue
        text = lines[block - 1]
        zm = CH_ZERO_ROW.search(text)
        suffix = CH_BLOCK_ROW.match(text).group("t")
        if routine == "calloc" and zm is not None:
            z, t = zm.group("z"), zm.group("t")
            head_text = text[:zm.start()]

            def edit(c: str, desc: str, new_z: str | None, **kw) -> None:
                if want(c):
                    out.append(Mutant(c, block, f"{meth.name}: {desc}", {block: head_text + ("" if new_z is None else " && " + new_z) + ")"}, **kw))

            edit("ch-zero-dropped", "the zero row dropped", None)
            edit("ch-zero-widened", "the zero row over one cell more", z.replace("(k < p_n__0)", "(k < (p_n__0 + 1))", 1))
            edit("ch-zero-narrowed", "the zero row from the cell 1", z.replace("(0 <= k)", "(1 <= k)", 1))
            edit("ch-zero-value", "the zero row's value 1", z.replace(" == 0)", " == 1)", 1))
            edit("ch-zero-flag-dropped", "the zero row without the flag", z.replace(f"(loc(block_of(res), k).d_{t} && (loc(block_of(res), k).v_{t} == 0))", f"(loc(block_of(res), k).v_{t} == 0)", 1))
            edit("ch-zero-doubled", "the zero row twice", z + " && " + z)
            if want("ch-zero-outside"):
                out.append(Mutant("ch-zero-outside", block, f"{meth.name}: the zero row in an `ensures` of its own, outside the implication", {block: head_text + ")"}, inserts=[(block, f"  ensures {z}", block)]))
            if want("ch-tag-type-swapped") and tags:
                n = tags[0]
                other = "unsigned char" if t == "schar" else "signed char"
                mine = "signed char" if t == "schar" else "unsigned char"
                if mine in lines[n - 1]:
                    out.append(Mutant("ch-tag-type-swapped", n, f"{meth.name}: the reason names `{other}` for the {t} rows", {n: lines[n - 1].replace(mine, other, 1)}))
        if routine == "malloc" and zm is None and want("ch-zero-in-malloc"):
            t = suffix
            z = f"(forall k: Int :: {{ loc(block_of(res), k) }} ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_{t} && (loc(block_of(res), k).v_{t} == 0)))"
            out.append(Mutant("ch-zero-in-malloc", block, f"{meth.name}: a zero row in a counted malloc view", {block: text[:-1] + " && " + z + ")"}))
        if routine == "malloc" and tags and want("ch-tag-zero-claimed"):
            out.append(Mutant("ch-tag-zero-claimed", tags[0], f"{meth.name}: the reason claims every element zero", {tags[0]: lines[tags[0] - 1] + ", every element zero"}))
    return out


AV_COUNTED_HEAD = re.compile(r"^method f_(?P<r>malloc|calloc)__[0-9]+\(p_n__0: Int\) returns \(res: Ref\)$")
AV_FREE_HEAD = re.compile(r"^method f_free__[0-9]+\(p_ptr__0: Ref\)$")
AV_ROW_START = re.compile(r"\(forall k: Int :: \{ loc\(block_of\((?:res|p_ptr__0)\), k\) \} \(\(0 <= k\) && \(k < ")
AV_CLAUSE = re.compile(r"^(?P<kw>\s*(?:requires|ensures) )(?P<text>.*)$")
AV_MALLOC_TAG = re.compile(r"; typed view: an array of (?:`(?P<st>[^`]+)` of n elements|(?P<en>[^`()]+) \((?P<bytes>[0-9]+) bytes each\), a count n of them, decisions 0047 and 0065 item 16(?P<rec>, record 0075 item 16)?)")


def _paren_end(text: str, start: int) -> int:
    """The index of the `)` that closes the `(` at `start`, or -1."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    return -1


def _top_and(text: str) -> tuple[str, str] | None:
    """`text` (a parenthesized `X && Y`, as the emitter writes a pair) as (X, Y), or None."""
    if not text.startswith("(") or _paren_end(text, 0) != len(text) - 1:
        return None
    inner, depth = text[1:-1], 0
    for i, ch in enumerate(inner):
        depth += (ch == "(") - (ch == ")")
        if depth == 0 and inner.startswith(" && ", i):
            return inner[:i], inner[i + 4:]
    return None


def av_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The array-view classes (HL B1, B2): one row's grouping or one reason's text of a counted `malloc`/`calloc` view or a whole-block `free` view (any element type) changed at a time."""
    out: list[Mutant] = []

    def want(c: str) -> bool:
        return c in classes

    for meth in meths:
        if meth.has_body:
            continue
        head = lines[meth.line - 1]
        hm = AV_COUNTED_HEAD.match(head)
        if hm is None and AV_FREE_HEAD.match(head) is None:
            continue
        for n in meth.rows:
            cm = AV_CLAUSE.match(lines[n - 1])
            if cm is None:
                continue
            kw, text = cm.group("kw"), cm.group("text")
            x = "res" if hm is not None else "p_ptr__0"
            wf = f"({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x}))))"
            if text == wf and want("av-wf-regrouped"):
                new = f"(({x} == null) || ({x} == loc(block_of({x}), offset_of({x})))) && ((0 <= offset_of({x})) && (offset_of({x}) <= len(block_of({x}))))"
                out.append(Mutant("av-wf-regrouped", n, f"{meth.name}: the well-formedness regrouped", {n: kw + new}))
            for rm in AV_ROW_START.finditer(text):
                s = rm.start()
                e = _paren_end(text, s)
                inner = text[s + 1:e]
                cut = inner.index("} ") + 2
                a = _paren_end(inner, cut)
                ante, rest = inner[cut:a + 1], inner[a + 1:]
                if e < 0 or not rest.startswith(" ==> "):
                    continue
                body = rest[len(" ==> "):]
                upper = ante[len("((0 <= k) && "):-1]
                if want("av-ante-regrouped"):
                    new = "(" + inner[:cut] + f"((0 <= k) && ({upper} ==> {body}))" + ")"
                    out.append(Mutant("av-ante-regrouped", n, f"{meth.name}: a row's antecedent regrouped", {n: kw + text[:s] + new + text[e + 1:]}))
                pair = _top_and(body)
                if pair is not None and want("av-conseq-regrouped"):
                    new = "(" + inner[:cut] + f"(({ante} ==> {pair[0]}) && {pair[1]})" + ")"
                    out.append(Mutant("av-conseq-regrouped", n, f"{meth.name}: the zero row's consequent regrouped", {n: kw + text[:s] + new + text[e + 1:]}))
        if hm is None or hm.group("r") != "malloc":
            continue
        tags = [n for n in range(meth.line - 1, max(meth.line - 4, 0), -1) if lines[n - 1].lstrip().startswith("// cerastes:trusted-contract")]
        if not tags:
            continue
        n = tags[0]
        tag = lines[n - 1]
        tm = AV_MALLOC_TAG.search(tag)
        if tm is None:
            continue
        name = tm.group("st") or tm.group("en")
        other = "int" if name != "int" else "signed char"
        if want("av-tag-type"):
            out.append(Mutant("av-tag-type", n, f"{meth.name}: the reason names `{other}` for the rows of `{name}`", {n: tag[:tm.start()] + tm.group(0).replace(name, other, 1) + tag[tm.end():]}))
        if tm.group("bytes") is not None:
            if want("av-tag-size"):
                size = "4" if tm.group("bytes") != "4" else "1"
                out.append(Mutant("av-tag-size", n, f"{meth.name}: the reason says {size} bytes each", {n: tag[:tm.start("bytes")] + size + tag[tm.end("bytes"):]}))
            if want("av-tag-record"):
                if tm.group("rec") is not None:
                    new = tag[:tm.start("rec")] + tag[tm.end("rec"):]
                else:
                    new = tag[:tm.end()] + ", record 0075 item 16" + tag[tm.end():]
                out.append(Mutant("av-tag-record", n, f"{meth.name}: the record clause of the reason flipped", {n: new}))
        if want("av-tag-tail") and tm.end() == len(tag):
            out.append(Mutant("av-tag-tail", n, f"{meth.name}: the reason ends with the free view's text", {n: tag[:tm.start()] + f"; typed view: the whole block of `{name}` elements, every element owned (decision 0065 item 17)"}))
    return out


_TG_OPS = (" ==> ", " || ", " && ")
_TG_HEAD = re.compile(r"^(forall [^:]*(?:: Int, \w+)*: Int :: \{ [^{}]* \} )(.*)$")


def _tg_top(text: str) -> tuple[str, str, str] | None:
    """`text` (the inside of a pair of parentheses, or a whole clause) as (left, op, right) when exactly one of ` && `, ` || ` and ` ==> ` stands at its top level, else None."""
    depth, found = 0, []
    for i, ch in enumerate(text):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif depth == 0:
            for op in _TG_OPS:
                if text.startswith(op, i):
                    found.append((i, op))
    if len(found) != 1:
        return None
    i, op = found[0]
    return text[:i], op.strip(), text[i + len(op):]


def _tg_unwrap(text: str) -> str | None:
    """The inside of `text` when it is one pair of parentheses, else None."""
    if text.startswith("(") and _paren_end(text, 0) == len(text) - 1:
        return text[1:-1]
    return None


def _tg_rotate(node: str) -> list[tuple[str, str]]:
    """The rotations of the binary node `node` (text without its own parentheses): (a description, the node rotated), for each operand that is itself a pair with another operator."""
    top = _tg_top(node)
    if top is None:
        return []
    left, op2, right = top
    out: list[tuple[str, str]] = []
    inner = _tg_unwrap(left)
    sub = _tg_top(inner) if inner is not None else None
    if sub is not None and sub[1] != op2:
        a, op1, b = sub
        out.append((f"`{op1}` over `{op2}` (left)", f"{a} {op1} ({b} {op2} {right})"))
    inner = _tg_unwrap(right)
    sub = _tg_top(inner) if inner is not None else None
    if sub is not None and sub[1] != op2:
        b, op1, c = sub
        out.append((f"`{op2}` over `{op1}` (right)", f"({left} {op2} {b}) {op1} {c}"))
    return out


def tg_rotations(clause: str) -> list[tuple[str, str]]:
    """Every rotation of one node of `clause` (the text after `requires `/`ensures `): (a description, the clause rotated)."""
    out: list[tuple[str, str]] = []
    qm = _TG_HEAD.match(clause)
    head, body = (qm.group(1), qm.group(2)) if qm else ("", clause)
    for what, new in _tg_rotate(body):
        out.append((what, head + new))
    for i, ch in enumerate(clause):
        if ch != "(":
            continue
        e = _paren_end(clause, i)
        if e < 0:
            continue
        inner = clause[i + 1:e]
        qi = _TG_HEAD.match(inner)
        ihead, ibody = (qi.group(1), qi.group(2)) if qi else ("", inner)
        for what, new in _tg_rotate(ibody):
            out.append((what, clause[:i + 1] + ihead + new + clause[e:]))
    return out


def tg_class_of(name: str) -> str:
    if name.startswith("alloc_struct_"):
        return "tg-alloc-struct"
    if name.startswith("copy_arr_"):
        return "tg-copy-arr"
    if re.match(r"^f_(?:vlibc_)?(?:malloc|calloc|free)__[0-9]+$", name):
        return "tg-view"
    return "tg-trusted-other"


def tg_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The grouping classes (question 654): one node of one clause of a bodiless method rotated at a time."""
    out: list[Mutant] = []
    for meth in meths:
        cls = tg_class_of(meth.name)
        if meth.has_body or cls not in classes:
            continue
        for n in meth.rows:
            cm = CLAUSE_RE.match(lines[n - 1])
            if cm is None:
                continue
            ind, kw, body = cm.groups()
            for what, new in tg_rotations(body):
                out.append(Mutant(cls, n, f"{meth.name}: a node rotated, {what}", {n: f"{ind}{kw} {new}"}))
    return out


# ---------------------------------------------------------------------------
# Part M's classes (record 0075 items 17 and 18): the entry's arguments
# ---------------------------------------------------------------------------
ARG_HEAD = re.compile(r"^method program_start\((?P<a>p_[\w$']+__0): Int, (?P<v>p_[\w$']+__1): Ref\)$")
ARG_DECL_LINE = re.compile(r"^\s*function ARGV_LIVE\(b: Block\): Bool$")
ARG_USE_ROW = re.compile(r"^\s*assert .*ARGV_LIVE\(block_of\(.*$")
# the clauses the stray-clause classes add: none names `argc`, `argv` or `ARGV_LIVE`
ARG_STRAY_CLAUSES = ("  ensures false", "  ensures true", "  ensures forall r: Ref :: acc(r.v_ptr_schar, write / 2)", "  requires false")
ARG_PS_CLAUSE = re.compile(r"^  (ensures|decreases) ")


@dataclass
class ArgFile:
    """What the part M classes read of one text: `program_start`'s two formals and the lines of its thirteen rows, the entry (its head, call, `amt_0` lines, use rows) and the domain's lines."""
    a: str
    v: str
    head: int
    rows: list[int]
    dec: int
    entry: tuple[int, int, int] | None = None  # (head line, body `{` line, last line)
    call: int = 0
    amt_var: int = 0
    amt_assign: int = 0
    use_rows: list[int] = field(default_factory=list)
    decl: int = 0
    lvloc: int = 0
    domain: int = 0
    domain_end: int = 0


def arg_file(lines: list[str]) -> ArgFile | None:
    """The part M view of a text, None when `program_start` has no formals (a program without the entry's arguments)."""
    head = next((i for i, l in enumerate(lines, start=1) if ARG_HEAD.match(l)), 0)
    if not head:
        return None
    m = ARG_HEAD.match(lines[head - 1])
    dec = next((i for i in range(head + 1, len(lines) + 1) if lines[i - 1].startswith("  decreases")), 0)
    rows = [i for i in range(head + 1, dec) if lines[i - 1].startswith("  ensures ")][-13:]
    f = ArgFile(m.group("a"), m.group("v"), head, rows, dec)
    f.decl = next((i for i, l in enumerate(lines, start=1) if ARG_DECL_LINE.match(l)), 0)
    f.lvloc = next((i for i, l in enumerate(lines, start=1) if l.strip() == "function lvloc(b: Block): Ref"), 0)
    f.domain = next((i for i, l in enumerate(lines, start=1) if re.match(r"^domain Block \{", l)), 0)
    f.domain_end = next((i for i in range(f.domain, len(lines) + 1) if lines[i - 1] == "}"), 0) if f.domain else 0
    call = f"  program_start({f.a}, {f.v})"
    f.call = next((i for i, l in enumerate(lines, start=1) if l.rstrip() == call), 0)
    if f.call:
        h = max(i for i in range(1, f.call) if lines[i - 1].startswith("method "))
        body = next(i for i in range(h, f.call) if lines[i - 1] == "{")
        end = next((i for i in range(f.call, len(lines) + 1) if lines[i - 1] == "}"), len(lines))
        f.entry = (h, body, end)
        f.amt_var = next((i for i in range(body, f.call) if lines[i - 1].strip() == "var amt_0: Perm"), 0)
        f.amt_assign = next((i for i in range(f.call, end) if lines[i - 1].strip() == "amt_0 := write / 2"), 0)
        f.use_rows = [i for i in range(body, end) if ARG_USE_ROW.match(lines[i - 1])]
    return f


def _arg_row_mutants(lines: list[str], f: ArgFile, want) -> list[Mutant]:
    out: list[Mutant] = []
    a, v = f.a, f.v
    rows = f.rows

    def edit(cls: str, k: int, new: str, what: str) -> None:
        if want(cls) and lines[rows[k - 1] - 1] != new:
            out.append(Mutant(cls, rows[k - 1], f"program_start: row {k} {what}", {rows[k - 1]: new}))

    for k, n in enumerate(rows, start=1):
        if want("arg-row-dropped"):
            out.append(Mutant("arg-row-dropped", n, f"program_start: row {k} dropped", drops={n}))
        if want("arg-row-doubled"):
            out.append(Mutant("arg-row-doubled", n, f"program_start: row {k} stated twice", double_after=n))
        if k < 13 and want("arg-row-moved"):
            out.append(Mutant("arg-row-moved", n, f"program_start: rows {k} and {k + 1} swapped", {n: lines[rows[k] - 1], rows[k]: lines[n - 1]}))
    for k, n in enumerate(rows, start=1):
        cm = CLAUSE_RE.match(lines[n - 1])
        ind, kw, body = cm.groups()
        if want("arg-row-regrouped"):
            seen: set[str] = set()
            for tag, new in regroupings(body) + [(w, x) for w, x in tg_rotations(body)]:
                if new != body and new not in seen:
                    seen.add(new)
                    out.append(Mutant("arg-row-regrouped", n, f"program_start: row {k} regrouped, {tag}", {n: f"{ind}{kw} {new}"}))
    # a clause that names neither formal nor `ARGV_LIVE`, as the FIRST clause of `program_start` (a program with neither globals nor literals: no other rule read it, Audit ML B1) and after each of the thirteen rows (the
    # last one stands right before `decreases _`); its map entries are the first row's, so the position map is no obstacle
    for text in ARG_STRAY_CLAUSES:
        if want("arg-clause-head"):
            out.append(Mutant("arg-clause-head", f.head + 1, f"program_start: `{text.strip()}` as the first clause", inserts=[(f.head, text, rows[0])]))
        if want("arg-clause-between"):
            for k, n in enumerate(rows, start=1):
                out.append(Mutant("arg-clause-between", n + 1, f"program_start: `{text.strip()}` after row {k}", inserts=[(n, text, rows[0])]))
    for k in (6, 7, 10):
        text = lines[rows[k - 1] - 1]
        edit("arg-share-whole", k, text.replace(", write / 2)", ")", 1), "at the whole permission")
        edit("arg-share-other", k, text.replace(", write / 2)", ", write / 3)", 1), "at `write / 3`")
        if want("arg-share-other") and k == 6:
            edit("arg-share-other", k, text.replace(", write / 2)", ", write / 1)", 1), "at `write / 1`")
    for k in (5, 6, 7, 8, 9):
        text = lines[rows[k - 1] - 1]
        edit("arg-count-short", k, text.replace(f"({a} + 1)", a, 1), "with the count `argc`")
        edit("arg-count-long", k, text.replace(f"({a} + 1)", f"({a} + 2)", 1), "with the count `argc + 2`")
    for k in (12, 13):
        text = lines[rows[k - 1] - 1]
        edit("arg-nonnull-reach", k, text.replace(f"(offset_of({v}) + {a})", f"(offset_of({v}) + ({a} + 1))", 1), "reaching the null slot")
    edit("arg-argc-bound", 2, lines[rows[1] - 1].replace(f"0 <= {a}", f"0 < {a}", 1), "with `0 < argc`")
    edit("arg-argc-bound", 1, lines[rows[0] - 1].replace("((-2147483648)", "((-2147483647)", 1), "with another lower bound")
    edit("arg-argc-bound", 1, lines[rows[0] - 1].replace("2147483647)", "2147483646)", 1), "with another upper bound")
    edit("arg-null-row", 11, lines[rows[10] - 1].replace("== null", "!= null", 1), "with `!=`")
    edit("arg-null-row", 11, lines[rows[10] - 1].replace(f"offset_of({v}) + {a})", f"offset_of({v}) + ({a} + 1))", 1), "at `argc + 1`")
    edit("arg-null-row", 3, lines[rows[2] - 1].replace(f"{v} != null", f"{v} == null", 1), "with `argv == null`")
    t13 = lines[rows[12] - 1]
    cell = f"loc(block_of({v}), k).v_ptr_schar"
    edit("arg-live-all", 13, re.sub(r"ensures forall .*", "ensures forall b: Block :: ARGV_LIVE(b)", t13), "for every block")
    edit("arg-live-block", 13, t13.replace(f"ARGV_LIVE(block_of({cell}))", f"ARGV_LIVE(block_of({v}))", 1), "of `argv`'s own block")
    edit("arg-live-block", 13, t13.replace(f"ARGV_LIVE(block_of({cell}))", "ARGV_LIVE(block_of(k))", 1), "of the block of the index")
    for k in (6, 12, 13):
        edit("arg-live-field", k, lines[rows[k - 1] - 1].replace("v_ptr_schar", "d_ptr_schar", 1), "over the flag field")
    for k in (7, 8):
        edit("arg-live-field", k, lines[rows[k - 1] - 1].replace("d_ptr_schar", "v_ptr_schar", 1), "over the value field")
    return out


# ---------------------------------------------------------------------------
# Question 657's classes (record 0075 item 9, "Amended in session 7"): the snapshots of a formal's place beside a held group
# ---------------------------------------------------------------------------
HELD_SNAPSHOT_LINE = re.compile(r"^(?P<head>\s*k[lvd]_[\w$']+ := )(?P<rhs>.*)$")


def held_split_chain(rhs: str) -> tuple[str, list[str]]:
    """The base `perm(..)` and the terms of `base - T1`, `(base - T1) - T2`, ... (the lowering's left-nested chain)."""
    terms: list[str] = []
    while rhs.endswith(")"):
        depth, i = 0, len(rhs) - 1
        while True:
            depth += (rhs[i] == ")") - (rhs[i] == "(")
            if depth == 0:
                break
            i -= 1
        if rhs[i - 3:i] != " - ":
            break
        terms.insert(0, rhs[i:])
        rhs = rhs[:i - 3]
        if rhs.startswith("(") and rhs.endswith(")") and not rhs.startswith("perm("):
            rhs = rhs[1:-1]
    return rhs, terms


def held_chain(base: str, terms: list[str]) -> str:
    text = base
    for k, t in enumerate(terms):
        text = f"{text} - {t}" if k == 0 else f"({text}) - {t}"
    return text


def held_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """One change of one snapshot of the new form at a time: a term dropped (the chain then ends in the plain `perm(..)` when it was the only one), doubled, with another share, another group's block, another place, the
    condition's `==` or an offset bound changed, the else arm `write`, two terms swapped, a term for a group the loop does not carry.  The text keeps its line, so the map stands."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        m = HELD_SNAPSHOT_LINE.match(text)
        if m is None or " - (" not in m.group("rhs"):
            continue
        head = m.group("head")
        base, terms = held_split_chain(m.group("rhs"))

        def emit(cls: str, what: str, new_terms: list[str], new_base: str | None = None) -> None:
            if cls in classes:
                out.append(Mutant(cls, n, f"{head.strip()} {what}", {n: head + held_chain(base if new_base is None else new_base, new_terms)}))

        for k, t in enumerate(terms):
            emit("held-term-dropped", f"term {k + 1} dropped", terms[:k] + terms[k + 1:])
            emit("held-term-doubled", f"term {k + 1} stated twice", terms[:k + 1] + terms[k:])
            share = "(write / 2)" if "(write / 2)" in t else "(write / 3)"
            for what, new in (("a fifth", "(write / 5)"), ("the whole permission", "(write)"), ("the other share", "(write / 3)" if share == "(write / 2)" else "(write / 2)")):
                emit("held-share-changed", f"term {k + 1} with {what}", terms[:k] + [t.replace(share, new, 1)] + terms[k + 1:])
            blk = re.search(r"GB_[\w$']+\(\)|LIT_[0-9]+\(\)", t)
            if blk:
                emit("held-block-other", f"term {k + 1} of another group", terms[:k] + [t.replace(blk.group(), "LIT_9()" if blk.group().startswith("GB_") else "GB_Z__9()")] + terms[k + 1:])
            x = re.search(r"(?<![\w$'])[pv]_[\w$']+", t)
            if x:
                emit("held-place-other", f"term {k + 1} about another place", terms[:k] + [t.replace(x.group(), "p_other__9")] + terms[k + 1:])
            emit("held-cond-changed", f"term {k + 1} with `!=`", terms[:k] + [t.replace("==", "!=", 1)] + terms[k + 1:])
            if "<=" in t:
                emit("held-cond-changed", f"term {k + 1} with a lower bound `<`", terms[:k] + [t.replace("<=", "<", 1)] + terms[k + 1:])
                emit("held-cond-changed", f"term {k + 1} with an upper bound `<=`", terms[:k] + [t.replace(") < ", ") <= ", 1)] + terms[k + 1:])
            emit("held-else-changed", f"term {k + 1} with the else arm `write`", terms[:k] + [t.replace(": none)", ": write)")] + terms[k + 1:])
        if len(terms) > 1:
            emit("held-order-swapped", "the first two terms swapped", [terms[1], terms[0]] + terms[2:])
        if terms:
            emit("held-term-extra", "a term for a group the loop does not carry", terms + [terms[0].replace("LIT_1()", "LIT_8()").replace("GB_K__0()", "GB_Y__8()")])
    return out


# ---------------------------------------------------------------------------
# Question 668's classes (record 0075 item 9, "Amended in session 9"): the lends of a formal's place beside a held group
# ---------------------------------------------------------------------------
LEND_TERM_START = re.compile(r"^\(\(.*\) \? ", re.S)


def lend_group_end(s: str, i: int) -> int:
    """The index after the `)` that closes the `(` at `s[i]`, or -1."""
    depth = 0
    for j in range(i, len(s)):
        depth += (s[j] == "(") - (s[j] == ")")
        if depth == 0:
            return j + 1
    return -1


def lend_chains(text: str) -> list[tuple[int, int, str, list[str]]]:
    """Each chain of one body line, `perm(..) - T1`, `(perm(..) - T1) - T2`, ... (liveness `perm(lvloc(block_of(X)).lv)` or cell `perm(C.v_f)`, `perm(C.d_f)`; a `T` is a group `((` conditional): (first index,
    end index, the `perm(..)`, its terms), in the text's order."""
    out: list[tuple[int, int, str, list[str]]] = []
    for m in re.finditer(r"(?<![\w$'.])perm\(", text):
        e = lend_group_end(text, m.end() - 1)
        if e < 0:
            continue
        inner = text[m.end():e - 1]
        if not ((inner.startswith("lvloc(block_of(") and inner.endswith(")).lv")) or re.search(r"\.[vd]_[\w$']+$", inner)):
            continue
        opens = 0
        while m.start() - opens > 0 and text[m.start() - opens - 1] == "(":
            opens += 1
        j, terms = e, []
        while text[j:j + 3] == " - " and text[j + 3:j + 4] == "(":
            ge = lend_group_end(text, j + 3)
            if ge < 0 or LEND_TERM_START.match(text[j + 3:ge]) is None:
                break
            terms.append(text[j + 3:ge])
            j = ge
            if len(terms) <= opens and text.startswith(") - (", j):
                j += 1
                continue
            break
        if terms:
            out.append((m.start() - (len(terms) - 1), j, text[m.start():e], terms))
    return out


def lend_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """One change of one lend amount of the new form at a time: a term dropped (never the last one: the plain `perm(..)` is the lend the lowering writes for a place that is not a formal's), doubled, with another share, another
    group's block, another place (in a term, or in the `perm` alone), the condition's `==`, an offset bound or the `&&` changed, the else arm `write`, two terms swapped, a term for a group the method does not hold, the
    `-` a `+`, the head dropped (a term alone), the chain under a subtraction (`write - chain`) or followed by one (`chain - none`); and (Audit QL) a chain replaced by its plain `perm(..)` beside another chain of the same
    place on the line (`lend-perm-bare`: the own amount is written for every `perm` of the place or for none), the printer's parentheses taken off a chain that stands before a `/` (`lend-paren-dropped`: `(chain) / 2` becomes
    `chain / 2`, which is `perm(..) - (T / 2)`) and a division appended to a chain that has no parentheses of its own (`lend-div-appended`: `chain / 3`).  The text keeps its line, so the map stands."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        if HELD_SNAPSHOT_LINE.match(text) or "? (write" not in text or text.lstrip().startswith(("requires", "ensures", "invariant", "decreases", "//")):
            continue
        found = lend_chains(text)

        def place_of(head: str) -> str:
            hit = re.search(r"\(block_of\((.+?)\)\)\.lv\)$", head) or re.search(r"^perm\((.+)\.[vd]_[\w$']+\)$", head)
            return hit.group(1) if hit else ""

        for first, last, head, terms in found:

            def emit(cls: str, what: str, new_terms: list[str], new_head: str | None = None, raw: str | None = None) -> None:
                if cls in classes:
                    new = raw if raw is not None else held_chain(head if new_head is None else new_head, new_terms)
                    out.append(Mutant(cls, n, f"{head[:40]} {what}", {n: text[:first] + new + text[last:]}))

            place = re.search(r"\(block_of\((.+?)\)\)\.lv\)$", head) or re.search(r"^perm\((.+)\.[vd]_[\w$']+\)$", head)
            x = place.group(1) if place else ""
            chain = held_chain(head, terms)
            for k, t in enumerate(terms):
                if len(terms) > 1:
                    emit("lend-term-dropped", f"term {k + 1} dropped", terms[:k] + terms[k + 1:])
                emit("lend-term-doubled", f"term {k + 1} stated twice", terms[:k + 1] + terms[k:])
                share = re.search(r"\(write / [0-9]+\)", t).group()
                for what, new in (("a fifth", "(write / 5)"), ("the whole permission", "(write)"), ("the other share", "(write / 3)" if share == "(write / 2)" else "(write / 2)")):
                    emit("lend-share-changed", f"term {k + 1} with {what}", terms[:k] + [t.replace(share, new, 1)] + terms[k + 1:])
                blk = re.search(r"GB_[\w$']+\(\)|LIT_[0-9]+\(\)", t)
                if blk:
                    emit("lend-block-other", f"term {k + 1} of another group", terms[:k] + [t.replace(blk.group(), "LIT_9()" if blk.group().startswith("GB_") else "GB_Z__9()")] + terms[k + 1:])
                if x:
                    emit("lend-place-other", f"term {k + 1} about another place", terms[:k] + [t.replace(x, "v_other__9")] + terms[k + 1:])
                emit("lend-cond-changed", f"term {k + 1} with `!=`" if "lvloc(" in t else f"term {k + 1} with `!=` for the block test", terms[:k] + [t.replace("==", "!=", 1)] + terms[k + 1:])
                if "<=" in t:
                    emit("lend-cond-changed", f"term {k + 1} with a lower bound `<`", terms[:k] + [t.replace("<=", "<", 1)] + terms[k + 1:])
                    emit("lend-cond-changed", f"term {k + 1} with an upper bound `<=`", terms[:k] + [re.sub(r"(offset_of\([^()]*\)) < ", r"\1 <= ", t, count=1)] + terms[k + 1:])
                    emit("lend-cond-changed", f"term {k + 1} with `||` for the first `&&`", terms[:k] + [t.replace("&&", "||", 1)] + terms[k + 1:])
                emit("lend-else-changed", f"term {k + 1} with the else arm `write`", terms[:k] + [t.replace(": none)", ": write)")] + terms[k + 1:])
                if "offset_of(" in t:
                    emit("lend-place-other", f"term {k + 1} with the offset bounds about another place", terms[:k] + [re.sub(r"offset_of\((" + re.escape(x) + r")\)", "offset_of(v_other__9)", t)] + terms[k + 1:])
                    hi = re.search(r"\(offset_of\(" + re.escape(x) + r"\) < (\(offset_of\([^()]*\(\)\) \+ )?([0-9]+)(\))?\)\)", t)
                    if hi:
                        emit("lend-bound-changed", f"term {k + 1} with the upper bound one more", terms[:k] + [t[:hi.start(2)] + str(int(hi.group(2)) + 1) + t[hi.end(2):]] + terms[k + 1:])
                    lo = re.search(r"\(\((\(\(block_of\(" + re.escape(x) + r"\) == [^()]*(?:\(\))?\)?\) && \()(0|offset_of\([^()]*\(\)\))( <= offset_of)", t)
                    if lo:
                        low = "1" if lo.group(2) == "0" else "(" + lo.group(2) + " + 1)"
                        emit("lend-bound-changed", f"term {k + 1} with the lower bound one further", terms[:k] + [t[:lo.start(2)] + low + t[lo.end(2):]] + terms[k + 1:])
            if x:
                emit("lend-head-other", "the `perm` about another place", terms, new_head=head.replace(x, "v_other__9"))
            if len(terms) > 1:
                emit("lend-order-swapped", "the first two terms swapped", [terms[1], terms[0]] + terms[2:])
            emit("lend-term-extra", "a term for a group the method does not hold", terms + [terms[0].replace("LIT_1()", "LIT_8()").replace("GB_K__0()", "GB_Y__8()")])
            emit("lend-op-plus", "the `-` of the first term a `+`", terms, raw=chain.replace(" - ", " + ", 1) if len(terms) == 1 else chain.replace(f"{head} - ", f"{head} + ", 1))
            emit("lend-term-alone", "the `perm` dropped (a term alone)", terms[:1], raw=terms[0])
            emit("lend-negated", "the chain under a subtraction", terms, raw=f"(write - ({chain}))")
            emit("lend-trailing-sub", "the chain followed by a subtraction", terms, raw=f"(({chain}) - none)")
            emit("lend-compared", "the chain compared with `==` (a guard, not an amount)", terms, raw=f"(({chain}) == none)")
            if x and sum(1 for _f, _l, h, _t in found if place_of(h) == x) > 1:
                emit("lend-perm-bare", "the chain replaced by its plain `perm`, beside another chain of the place", terms, raw=head)
            if first > 0 and text[first - 1] == "(" and text[last:last + 4] == ") / ":
                if "lend-paren-dropped" in classes:
                    out.append(Mutant("lend-paren-dropped", n, f"{head[:40]} the parentheses before `/` dropped", {n: text[:first - 1] + chain + text[last + 1:]}))
            elif not (first > 0 and text[first - 1] == "(" and text[last:last + 1] == ")"):
                emit("lend-div-appended", "a division appended to a chain without parentheses of its own", terms, raw=f"{chain} / 3")
    return out


def s16_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """S16's classes.  `s16-cover-dropped`, `-positive`, `-false`: in a method without a body, the `(!(C)) ==> ` directly above a carried block clause (`C` names `res`; the one above the output object's own permissions is
    not it) dropped, turned into `(C) ==> ` or into `(false) ==> ` (record 0055 item 3, "Amended by S16"); `-ungrouped` and `-regrouped`, where `C` is `(!(X)) && (Y)`, turned into `(!(!(X)) && (Y)) ==> ` and into
    `(!(!((X) && (Y)))) ==> `, the two forms whose `!` no longer negates `C`.  `s16-second-same`, `-respelled`, `-conditional`: the `ensures` with a second block clause of the same pointer under its null test alone.  And
    three readings: `s16-cond-wf-regrouped`, the well-formedness `(p == null) || (((A) && (B)) && (C))` of a conditional pointer (`p` printed `(c ? a : b)`, a function's argument without its parentheses) regrouped as
    `((p == null) || (A)) && ((B) && (C))`; `s16-share-held`, one share `amt_N` of the sum a return gives back under two static covers turned into a held group's `write / 2`; `s16-share-form`, that sum in another form.
    `s16-cover-antecedent`: `(false)` or `(C)` put above that `(!(C)) ==> `.  `s16-carrier-respelled`: in the same method, on the line of the block clause of a covering place's pointer (the carried pointer with `res` turned into `E` of
    a `res == E` of `C`), one `!(X == null)` written `X != null` or `!(null == X)`, or replaced by `false`."""
    out: list[Mutant] = []
    # the grouping rule reads the clauses of a method without a body (question 654)
    bodiless = {n for meth in meths if not meth.has_body for n in meth.rows}
    for n, text in enumerate(lines, start=1):
        if "s16-cond-wf-regrouped" in classes and n in bodiless:
            seen: set[str] = set()
            for m in re.finditer(r"(?<![\w$'])offset_of\(", text):
                end = _paren_end(text, m.end() - 1)
                t = text[m.end():end]
                if t in seen or top_split(t, "?") < 0:
                    continue
                seen.add(t)
                wf = f"(({t}) == null) || (((({t}) == loc(block_of({t}), offset_of({t}))) && (0 <= offset_of({t}))) && (offset_of({t}) <= len(block_of({t}))))"
                if wf in text:
                    new = f"((({t}) == null) || (({t}) == loc(block_of({t}), offset_of({t})))) && ((0 <= offset_of({t})) && (offset_of({t}) <= len(block_of({t}))))"
                    out.append(Mutant("s16-cond-wf-regrouped", n, "a conditional pointer's well-formedness regrouped", {n: text.replace(wf, new, 1)}))
        if n in bodiless:
            for m in re.finditer(r"\(!\(", text):
                end = _paren_end(text, m.start())
                c = text[m.start() + 3:end - 1]
                after = text[end + 1:]
                if not re.search(r"(?<![\w$'])res(?![\w$'])", c) or c.endswith("== null") or not after.startswith(" ==> ") or after[5:].lstrip("(").startswith("none < out_"):
                    continue
                new_guards = [("s16-cover-dropped", ""), ("s16-cover-positive", f"({c}) ==> "), ("s16-cover-false", "(false) ==> ")]
                if c.startswith("(!(") and (x_end := _paren_end(c, 0)) > 0 and c.startswith(" && (", x_end + 1) and c.endswith(")"):
                    x, y = c[1:x_end], c[x_end + 6:-1]
                    new_guards += [("s16-cover-ungrouped", f"(!({x}) && ({y})) ==> "), ("s16-cover-regrouped", f"(!(!(({x[2:-1]}) && ({y})))) ==> ")]
                for cls, new in new_guards:
                    if cls in classes:
                        out.append(Mutant(cls, n, "the guard of a carried block clause", {n: text[:m.start()] + new + after[5:]}))
                tok = re.search(r"acc\(loc\(block_of\(", after)
                if tok is None or not text.startswith("  ensures "):
                    continue
                p_end = _paren_end(after, tok.end() - 1)
                pointer = after[tok.end():p_end]
                if not after.startswith(", (-1)).tok)", p_end + 1):
                    continue
                token = f"acc(loc(block_of({pointer}), (-1)).tok)"
                respelled = re.sub(r", ([0-9]+)\)", r", (\1))", pointer)
                seconds = [("s16-second-same", token), ("s16-second-conditional", f"(({c}) ? {token} : true)")]
                if respelled != pointer:
                    seconds.append(("s16-second-respelled", f"acc(loc(block_of({respelled}), (-1)).tok)"))
                for cls, clause in seconds:
                    if cls in classes:
                        second = f"  ensures ({text[len('  ensures '):]}) && ((!({pointer} == null)) ==> {clause})"
                        out.append(Mutant(cls, n, "a second block clause of a carried pointer", {n: second}))
                cstart = end + 1 + len(" ==> ")
                cend = _paren_end(text, cstart) if text.startswith("(", cstart) else -1
                if "s16-cover-antecedent" in classes and cend >= 0:
                    out += [Mutant("s16-cover-antecedent", n, "another antecedent above a carried block clause", {n: f"{text[:m.start()]}{above} ==> ({text[m.start():cend + 1]}){text[cend + 1:]}"})
                            for above in ("(false)", f"({c})")]
                if "s16-carrier-respelled" in classes:
                    out += _s16_carrier_mutants(lines, meths, n, c, pointer)
        if "s16-share-held" in classes and " - ((none + " in text:
            for m in re.finditer(r"\? amt_[0-9]+ : none\)", text):
                out.append(Mutant("s16-share-held", n, "a share turned into a held group's", {n: text[:m.start()] + "? (write / 2) : none)" + text[m.end():]}))
        if "s16-share-form" in classes and " - ((none + " in text:
            share = re.search(r"\? amt_[0-9]+ : none\)\)\) / \(", text)
            start = text.index(" - ((none + ")
            if share is None:
                continue
            first = text.index("((lvloc(", start) if "((lvloc(" in text[start:share.start()] else -1
            forms = [("`+` for the `-` of the sum", text[:start] + " + " + text[start + 3:]),
                     ("a nested arm", text[:share.start()] + "? (write / 2) : (false) " + text[share.start():]),
                     ("an amount the method has not", text[:share.start()] + "? amt_99" + text[text.index(" : none", share.start()):])]
            if first >= 0:
                forms.append(("a condition `true`", text[:first] + "((true)" + text[_paren_end(text, first + 1) + 1:]))
            out += [Mutant("s16-share-form", n, desc, {n: new}) for desc, new in forms]
    return out


def _s16_carrier_mutants(lines: list[str], meths: list[Method], at: int, cover: str, pointer: str) -> list[Mutant]:
    """`s16-carrier-respelled` for the carried block clause of `pointer` under `!(cover)` at line `at`."""
    while (q := top_split(pointer, "?")) >= 0:
        rest = pointer[q + 3:]
        pointer = rest[top_split(rest, ":") + 3:]
    ends = [cover] + [cover[m.start() + 1:_paren_end(cover, m.start())] for m in re.finditer(r"\(", cover)]
    carriers: set[str] = set()
    for eq in ends:
        if (i := top_split(eq, "==")) >= 0 and "res" in (sides := (eq[:i], eq[i + 4:])):
            other = sides[1 - sides.index("res")]
            carriers.add(f"acc(loc(block_of({re.sub(r"(?<![\w$'])res(?![\w$'])", lambda _m: other, pointer)}), (-1)).tok)")
    out: dict[tuple[int, str], Mutant] = {}
    for meth in meths:
        if meth.has_body or at not in meth.rows:
            continue
        for n in meth.rows:
            text = lines[n - 1]
            if not text.startswith("  ensures ") or not any(token in text for token in carriers):
                continue
            for m in re.finditer(r"\(!\(", text):
                end = _paren_end(text, m.start())
                test = text[m.start() + 3:end - 1]
                if not test.endswith(" == null") or not text.startswith(" ==> ", end + 1):
                    continue
                x = test[:-len(" == null")]
                for new in (f"({x} != null)", f"(!(null == {x}))", "(false)"):
                    new_text = text[:m.start()] + new + text[end + 1:]
                    out[(n, new_text)] = Mutant("s16-carrier-respelled", n, "the null test above a carrier written another way", {n: new_text})
    return list(out.values())


def s16_route_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """S16's classes on a routed read `(COND ? <leaf chain> : res.f)` of an `ensures` line, every read of the line changed alike (one lowering writes them all): `s16-route-cell`, a cell's term `p == res` in `COND`;
    `s16-route-leaf`, one `res == L` of `COND` dropped; `s16-route-null-test`, a leaf term's null test on another structure; `s16-route-chain`, the chain's first link replaced by either of its arms; `s16-route-then`, the whole chain
    replaced by the read of the same field of a parameter's cell."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        if not text.startswith("  ensures "):
            continue
        conds: list[str] = []
        for m in re.finditer(r" \? (?=\(\(res == loc\(member\()", text):
            # the condition is the parenthesized group that ends where the `?` stands, inside the conditional's own parentheses
            depth, i = 0, m.start() - 1
            while i >= 0:
                depth += (text[i] == ")") - (text[i] == "(")
                if depth == 0:
                    break
                i -= 1
            cond = text[i:m.start()]
            if cond.startswith("(") and "res == loc(member(" in cond and cond not in conds:
                conds.append(cond)
        for cond in conds:
            read = f"{cond} ? ((res == loc("

            def changed(new: str, cond: str = cond, read: str = read, text: str = text) -> str:
                return text.replace(read, f"{new} ? ((res == loc(")

            start = text.index(f"{cond} ? ") + len(cond) + 3
            if "s16-route-chain" in classes and text.startswith("((res == ", start) and (cend := _paren_end(text, start)) >= 0:
                chain = text[start:cend + 1]
                inner = chain[1:-1]
                if (q := top_split(inner, "?")) >= 0:
                    rest = inner[q + 3:]
                    colon = top_split(rest, ":")
                    out += [Mutant("s16-route-chain", n, "a link of the chain of a routed read dropped", {n: text.replace(f"{cond} ? {chain}", f"{cond} ? {arm}")})
                            for arm in (rest[:colon], rest[colon + 3:])]

            formal = re.search(r"(?<![\w$'])p_[\w$']+", text)
            last = re.compile(r" : res\.(v_[\w$']+)\)").search(text, _paren_end(text, start) + 1 if text.startswith("(", start) else start)
            if "s16-route-then" in classes and formal is not None and last is not None and text.startswith("((res == ", start) and (cend := _paren_end(text, start)) >= 0:
                out.append(Mutant("s16-route-then", n, "the chain of a routed read replaced by the read of a cell", {n: text.replace(f"{cond} ? {text[start:cend + 1]}", f"{cond} ? {formal.group()}.{last.group(1)}")}))

            roots = re.findall(r"\(!\((p_[\w$']+) == null\)\)", cond)
            formal = re.search(r"(?<![\w$'])p_[\w$']+", text)
            if "s16-route-cell" in classes and formal is not None:
                out.append(Mutant("s16-route-cell", n, "a cell's term in the condition of a routed read", {n: changed(f"(((!({formal.group()} == null)) && ({formal.group()} == res)) || {cond})")}))
            if "s16-route-leaf" in classes:
                fewer: list[str] = []
                # a structure's whole disjunct, or one equality with the `||` that joins it
                if (cut := _paren_end(cond, 1)) > 0 and cond.startswith(" || ", cut + 1):
                    fewer += [cond[1:cut + 1], cond[cut + 5:-1]]
                for m in re.finditer(r"\(res == loc\(member\(", cond):
                    end = _paren_end(cond, m.start())
                    if cond.startswith(" || ", end + 1):
                        fewer.append(cond[:m.start()] + cond[end + 5:])
                    elif cond[:m.start()].endswith(" || "):
                        fewer.append(cond[:m.start() - 4] + cond[end + 1:])
                out += [Mutant("s16-route-leaf", n, "a leaf's term missing from the condition of a routed read", {n: changed(new)}) for new in dict.fromkeys(fewer)]
            if "s16-route-null-test" in classes and roots:
                for root in sorted(set(roots)):
                    others = [r for r in re.findall(r"(?<![\w$'])p_[\w$']+", text) if r != root]
                    if others:
                        new = cond.replace(f"(!({root} == null))", f"(!({others[0]} == null))", 1)
                        out.append(Mutant("s16-route-null-test", n, "a leaf term under another structure's null test", {n: changed(new)}))
    return out


def s16_split_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """S16's classes on an empty case split `if (a == b) { }` that stands between a holder's rows and its call (the liveness row of a read-only group among the `assert` rows above it): `s16-split-filled`, its body
    `assert false`; `s16-split-operand`, its condition `a == null`."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        m = re.fullmatch(r"(?P<i>\s*)if \((?P<a>[\w$']+) == (?P<b>[\w$']+)\) \{ \}", text)
        if m is None:
            continue
        above = n - 1
        while above >= 1 and lines[above - 1].lstrip().startswith("assert ") and not re.match(r"\s*assert perm\(lvloc\(GB_[\w$']+\(\)\)\.lv\) >= ", lines[above - 1]):
            above -= 1
        if above < 1 or not re.match(r"\s*assert perm\(lvloc\(GB_", lines[above - 1]):
            continue
        indent, a, b = m.group("i"), m.group("a"), m.group("b")
        for cls, desc, new in (("s16-split-filled", "the case split given a body", f"{indent}if ({a} == {b}) {{ assert false }}"),
                               ("s16-split-operand", "the case split on an operand that is no reference", f"{indent}if ({a} == null) {{ }}")):
            if cls in classes:
                out.append(Mutant(cls, n, desc, {n: new}))
    return out


def arg_mutants(lines: list[str], classes: frozenset[str], scope: str) -> list[Mutant]:
    """Part M's classes (record 0075 items 17 and 18): one change of the entry's arguments at a time.  The rows, the head and the domain's lines are reached by every scope; the entry's body, by `contracts`."""
    out: list[Mutant] = []

    def want(c: str) -> bool:
        return c in classes

    f = arg_file(lines)
    meths = methods_of(lines)
    domain = next((i for i, l in enumerate(lines, start=1) if re.match(r"^domain Block \{", l)), 0)
    lvloc = next((i for i, l in enumerate(lines, start=1) if l.strip() == "function lvloc(b: Block): Ref"), 0)
    if domain and lvloc:
        if want("arg-extra-function"):
            out.append(Mutant("arg-extra-function", lvloc + 1, "domain Block: another function after `lvloc`", inserts=[(lvloc, "  function EXTRA(b: Block): Bool", 0)]))
        if f is None and want("arg-decl-added"):
            out.append(Mutant("arg-decl-added", lvloc + 1, "domain Block: `ARGV_LIVE` declared in a program with no entry arguments", inserts=[(lvloc, "  function ARGV_LIVE(b: Block): Bool", 0)]))
        if want("arg-axiom-added"):
            last = max((i for i, l in enumerate(lines, start=1) if i > domain and re.match(r"^\s*axiom ", l)), default=0)
            if last:
                tag = f"  // cerastes:axiom-ok 0033"
                out.append(Mutant("arg-axiom-added", last + 2, "domain Block: an axiom that makes `ARGV_LIVE` true of every block",
                                  inserts=[(last, tag, 0), (last, "  axiom argv_live_all { forall b: Block :: { ARGV_LIVE(b) } ARGV_LIVE(b) }", 0)]))
    if f is None:
        if want("arg-disjunct-no-entry"):
            for n, text in enumerate(lines, start=1):
                m = re.match(r"^(?P<head>\s*assert (?:.* ==> )?\((?P<x>[^=]*?) != null\) ==> )(?P<live>\(.*\))$", text)
                if m and f"perm(lvloc(block_of({m.group('x')})).lv) > none" in m.group("live") and "ARGV_LIVE" not in text:
                    x = m.group("x")
                    out.append(Mutant("arg-disjunct-no-entry", n, "a use row of a program with no entry arguments with the disjunct", {n: f"{m.group('head')}({m.group('live')} || ARGV_LIVE(block_of({x})))"}))
        if want("arg-live-comment"):
            out.append(Mutant("arg-live-comment", 1, "the word in a comment (a control)", inserts=[(1, "// ARGV_LIVE is stated by program_start only", 0)]))
        return out
    if want("arg-decl-dropped") and f.decl:
        out.append(Mutant("arg-decl-dropped", f.decl, "the declaration of `ARGV_LIVE` dropped", drops={f.decl}))
    if want("arg-decl-doubled") and f.decl:
        out.append(Mutant("arg-decl-doubled", f.decl, "the declaration of `ARGV_LIVE` stated twice", double_after=f.decl))
    if want("arg-decl-moved") and f.decl and f.domain:
        out.append(Mutant("arg-decl-moved", f.decl, "the declaration of `ARGV_LIVE` moved to the top of the domain", drops={f.decl}, inserts=[(f.domain, lines[f.decl - 1], 0)]))
    if want("arg-decl-type") and f.decl:
        for what, new in (("unique", "  unique function ARGV_LIVE(b: Block): Bool"), ("an `Int` result", "  function ARGV_LIVE(b: Block): Int"), ("a `Ref` parameter", "  function ARGV_LIVE(b: Ref): Bool")):
            out.append(Mutant("arg-decl-type", f.decl, f"the declaration of `ARGV_LIVE` with {what}", {f.decl: new}))
    h = lines[f.head - 1]
    a, v = f.a, f.v
    for cls, what, new in (("arg-head-formal-dropped", "the second formal", f"method program_start({a}: Int)"), ("arg-head-formal-dropped", "the first formal", f"method program_start({v}: Ref)"),
                           ("arg-head-formal-type", "the second formal an `Int`", f"method program_start({a}: Int, {v}: Int)"), ("arg-head-formal-type", "the first formal a `Ref`", f"method program_start({a}: Ref, {v}: Ref)"),
                           ("arg-head-formal-added", "a third formal", f"method program_start({a}: Int, {v}: Ref, x__2: Int)"), ("arg-head-renamed", "the first formal renamed", f"method program_start(p_other__0: Int, {v}: Ref)")):
        if want(cls):
            out.append(Mutant(cls, f.head, f"program_start: the head with {what}", {f.head: new}))
    out += _arg_row_mutants(lines, f, want)
    if want("arg-live-elsewhere"):
        text = lines[f.rows[12] - 1]
        body = CLAUSE_RE.match(text).group(3)
        leak = [(f.dec, "", 0), (f.dec, "// cerastes:trusted-contract a function of another unit", 0), (f.dec, "method f_leak__9(p_x__0: Int, p_y__1: Ref)", 0), (f.dec, f"  ensures {body}", f.rows[12]), (f.dec, "  decreases _", f.dec)]
        out.append(Mutant("arg-live-elsewhere", f.dec + 4, "row 13's text as the `ensures` of another bodyless method", inserts=leak))
    if want("arg-live-comment"):
        out.append(Mutant("arg-live-comment", 1, "the word in a comment (a control)", inserts=[(1, "// ARGV_LIVE is stated by program_start only", 0)]))
    if scope != "contracts" or f.entry is None:
        return out
    head, body, end = f.entry
    if want("arg-call-dropped"):
        out.append(Mutant("arg-call-dropped", f.call, "the call of `program_start` dropped", drops={f.call}))
    if want("arg-call-actuals"):
        for what, args in (("the formals swapped", f"{v}, {a}"), ("a copy of `argv`", f"{a}, v_{v[2:]}"), ("a zero", f"0, {v}"), ("null", f"{a}, null"), ("the same formal twice", f"{a}, {a}")):
            out.append(Mutant("arg-call-actuals", f.call, f"the call of `program_start` with {what}", {f.call: f"  program_start({args})"}))
    if want("arg-call-doubled"):
        out.append(Mutant("arg-call-doubled", f.amt_assign + 1, "a second call of `program_start` in the entry", inserts=[(f.amt_assign, lines[f.call - 1], 0)]))
        others = [m for m in meths if m.has_body and m.line != head]
        for m in others[:1]:
            nb = next((i for i in range(m.line, len(lines) + 1) if lines[i - 1] == "{"), 0)
            if nb:
                out.append(Mutant("arg-call-doubled", nb + 1, f"a call of `program_start` in `{m.name}`", inserts=[(nb, lines[f.call - 1], 0)]))
    if want("arg-call-moved"):
        out.append(Mutant("arg-call-moved", f.call, "the call of `program_start` after the assignment of `amt_0`", {f.call: lines[f.amt_assign - 1], f.amt_assign: lines[f.call - 1]}))
    if want("arg-entry-formal"):
        for what, new in (("a formal dropped", f"method {lines[head - 1].split('(')[0].split()[1]}({a}: Int) returns (res: Int)"), ("a formal retyped", f"method {lines[head - 1].split('(')[0].split()[1]}({a}: Int, {v}: Int) returns (res: Int)"),
                          ("a third formal", f"method {lines[head - 1].split('(')[0].split()[1]}({a}: Int, {v}: Ref, x__2: Int) returns (res: Int)"),
                          ("a `Perm` formal", f"method {lines[head - 1].split('(')[0].split()[1]}({a}: Int, {v}: Ref, amt_0: Perm) returns (res: Int)")):
            out.append(Mutant("arg-entry-formal", head, f"the entry's head with {what}", {head: new}))
    if f.amt_var:
        if want("arg-amt-decl-dropped"):
            out.append(Mutant("arg-amt-decl-dropped", f.amt_var, "`var amt_0: Perm` dropped", drops={f.amt_var}))
        if want("arg-amt-decl-doubled"):
            out.append(Mutant("arg-amt-decl-doubled", f.amt_var, "`var amt_0: Perm` stated twice", double_after=f.amt_var))
    if f.amt_assign:
        n = f.amt_assign
        if want("arg-amt-assign-other"):
            for what, new in (("`write`", "  amt_0 := write"), ("`write / 3`", "  amt_0 := write / 3"), ("`none`", "  amt_0 := none")):
                out.append(Mutant("arg-amt-assign-other", n, f"`amt_0` assigned {what}", {n: new}))
        if want("arg-amt-assign-moved") and n + 1 < end:
            out.append(Mutant("arg-amt-assign-moved", n, "`amt_0 := write / 2` after the next statement", {n: lines[n], n + 1: lines[n - 1]}))
        if want("arg-amt-assign-doubled"):
            out.append(Mutant("arg-amt-assign-doubled", n, "`amt_0 := write / 2` stated twice", double_after=n))
        if want("arg-amt-assign-dropped"):
            out.append(Mutant("arg-amt-assign-dropped", n, "`amt_0 := write / 2` dropped", drops={n}))
    for n in f.use_rows:
        text = lines[n - 1]
        guards = re.findall(r"\((?P<x>[^=]*?) != null\) ==> ", text)
        x = guards[-1] if guards else None
        seg = f"ARGV_LIVE(block_of({x}))" if x is not None else None
        if x is None or seg not in text:
            continue
        if want("arg-disjunct-other-var"):
            out.append(Mutant("arg-disjunct-other-var", n, "a use row with the disjunct of another block", {n: text.replace(seg, "ARGV_LIVE(block_of(null))", 1)}))
        plain = f"(perm(lvloc(block_of({x})).lv) > none) || {seg}"
        if want("arg-disjunct-order") and plain in text:
            out.append(Mutant("arg-disjunct-order", n, "a use row with the disjunct first", {n: text.replace(plain, f"{seg} || (perm(lvloc(block_of({x})).lv) > none)", 1)}))
        if want("arg-disjunct-and"):
            out.append(Mutant("arg-disjunct-and", n, "a use row with `&&` for the disjunct's `||`", {n: text.replace(f"|| {seg}", f"&& {seg}", 1)}))
        if want("arg-disjunct-negated"):
            out.append(Mutant("arg-disjunct-negated", n, "a use row with the disjunct negated", {n: text.replace(seg, f"(!{seg})", 1)}))
        if want("arg-disjunct-guard"):
            out.append(Mutant("arg-disjunct-guard", n, "a use row whose guard is another pointer", {n: text.replace(f"({x} != null) ==> ", "(null != null) ==> ", 1)}))
        if want("arg-disjunct-second-statement"):
            out.append(Mutant("arg-disjunct-second-statement", n, "a use row followed by a second statement on its line", {n: text + " t__0 := 0"}))
        if want("arg-disjunct-crafted"):
            crafted = "t__0) || ARGV_LIVE(block_of(t__1"
            out.append(Mutant("arg-disjunct-crafted", n, "a use row whose pointer term closes the guard and opens a disjunct", {n: text.replace(x, crafted)}))
    if want("arg-disjunct-contract") and f.use_rows:
        fact = f"ARGV_LIVE(block_of({v}))"
        out.append(Mutant("arg-disjunct-contract", head + 1, "`ARGV_LIVE` as the entry's `requires`", inserts=[(head, f"  requires {fact}", 0)]))
        out.append(Mutant("arg-disjunct-contract", head + 1, "`ARGV_LIVE` as the entry's `ensures`", inserts=[(head, f"  ensures {fact}", 0)]))
        inv = next((i for i in range(body, end) if lines[i - 1].lstrip().startswith("invariant ")), 0)
        if inv:
            out.append(Mutant("arg-disjunct-contract", inv + 1, "`ARGV_LIVE` as an invariant of the entry's loop", inserts=[(inv, f"    invariant ({v} != null) ==> {fact}", inv)]))
    if want("arg-live-assume"):
        out.append(Mutant("arg-live-assume", f.amt_assign + 1, "an `inhale` of the fact (with its tag)", inserts=[(f.amt_assign, f"  inhale ARGV_LIVE(block_of({v})) // cerastes:inhale-ok test", 0)]))
    if want("arg-live-value"):
        out.append(Mutant("arg-live-value", f.amt_assign + 1, "the fact read as a value in an assignment", inserts=[(f.amt_assign, f"  {a.replace('p_', 'v_')} := ARGV_LIVE(block_of({v})) ? 1 : 0", 0)]))
    return out


LANDING_LABEL = re.compile(r"^  label l_ret__(?P<k>[0-9]+)$")
LANDING_GOTO = re.compile(r"^\s*goto l_ret__(?P<k>[0-9]+)$")
LANDING_ARRAY = re.compile(r"^\s*(?P<v>[A-Za-z_$][\w$']*) := alloc_arr_(?:struct|row|mat)_")
LANDING_ADDED = (("a store", "  v_mut.v_int := 0"), ("a bare `fold`", "  fold acc(PL_node__0(null), write)"), ("the value's assignment", "  res := res"))


def landing_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The landing classes: one change of the landings of one method (`label l_ret__<k>` to its `goto l_end`)."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        span = range(meth.line, stop)
        labels = [n for n in span if LANDING_LABEL.match(lines[n - 1])]
        if not labels:
            continue
        gotos = [n for n in span if LANDING_GOTO.match(lines[n - 1])]
        ends = [next(n for n in range(a, stop) if lines[n - 1] == "  goto l_end") for a in labels]
        landings = list(zip(labels, ends))

        def emit(cls: str, line: int, desc: str, **kw) -> None:
            if cls in classes:
                out.append(Mutant(cls, line, f"{meth.name}: {desc}", **kw))

        for a, b in zip(gotos, gotos[1:]):
            emit("landing-jump-swapped", a, "two landings' jumps exchanged", edits={a: lines[b - 1], b: lines[a - 1]})
            emit("landing-jump-doubled", b, "two jumps to one landing", edits={b: lines[a - 1]})
        fall = next((n for n in range(labels[0] - 1, meth.line, -1) if lines[n - 1].strip()), 0)
        if fall and lines[fall - 1] == "  goto l_end":
            emit("landing-fall-dropped", fall, "the fall-through's `goto l_end` dropped", drops={fall})
        arrays = {m.group("v") for n in span if (m := LANDING_ARRAY.match(lines[n - 1]))}
        for a, e in landings:
            emit("landing-label-dropped", a, "a landing's label dropped", drops={a})
            emit("landing-end-dropped", e, "a landing's `goto l_end` dropped", drops={e})
            for what, text in LANDING_ADDED:
                emit("landing-statement-added", e, f"{what} set into a landing", inserts=[(e - 1, text, 0)])
            for n in range(a + 1, e):
                for v in sorted(arrays):
                    if lines[n - 1].strip() == f"exhale acc(lvloc(block_of({v})).lv)":
                        emit("landing-exit-dropped", n, f"the exit of the array `{v}` dropped from a landing", drops={n})
            rows = {n for n in range(a + 1, e) if lines[n - 1].lstrip().startswith("assert ") and (RO_PERM_ROW.match(lines[n - 1]) or RO_RETURN_LIVE.match(lines[n - 1]) or "(LIT_" in lines[n - 1])}
            if rows:
                emit("landing-return-rows-dropped", min(rows), "a holder's rows dropped from a landing", drops=rows)
    return out


# record 0071 item 6, last bullet (question 1421): the guarded `unfold` of a node before a `return`'s rows, over a formal or the result
_RETURN_UNFOLD_HEAD = re.compile(r"^(?P<ind>\s*)if \(\(\((?P<x>[A-Za-z_$][\w$']*) != null\) && \(perm\(loc\(member\((?P=x), [0-9]+\), 0\)\.[A-Za-z0-9_]+\) == none\)\) && "
                                 r"\(perm\((?P<pred>PL_[A-Za-z0-9_]+__[0-9]+)\((?P=x)\)\) >= write\)\) \{$")


def return_unfold_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The classes of the guarded `unfold` before a `return`'s rows: the block dropped, its guard weakened, its pointer a local, moved behind the first row, stated twice, two blocks of one run exchanged, and
    its map row's category changed.  A block over a formal or the result only: the other guarded `unfold`s of a body are the lint's older ones."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        span = range(meth.line, stop)
        names = set(re.findall(r"([A-Za-z_$][\w$']*):", lines[meth.line - 1].split("//")[0]))
        blocks = [n for n in span if (m := _RETURN_UNFOLD_HEAD.match(lines[n - 1])) and m.group("x") in names and n + 2 < stop and lines[n].strip() == f"unfold acc({m.group('pred')}({m.group('x')}), write)"]

        def emit(cls: str, line: int, desc: str, **kw) -> None:
            if cls in classes:
                out.append(Mutant(cls, line, f"{meth.name}: {desc}", **kw))

        for n in blocks:
            m = _RETURN_UNFOLD_HEAD.match(lines[n - 1])
            x = m.group("x")
            three = {n, n + 1, n + 2}
            emit("return-unfold-dropped", n, f"the `unfold` of `{x}` before the rows of a return dropped", drops=three)
            emit("return-unfold-guard", n, f"the guard's `== none` of `{x}` written `> none`", edits={n: lines[n - 1].replace(" == none)", " > none)")})
            emit("return-unfold-guard", n, f"the guard's `>= write` of `{x}` written `> none`", edits={n: lines[n - 1].replace(">= write)", "> none)")})
            local = "v_" + x[2:] if x.startswith("p_") else ""
            if local and any(lines[k - 1].strip().startswith(f"var {local}:") for k in span):
                emit("return-unfold-pointer", n, f"the block of `{x}` over the local `{local}`", edits={n: lines[n - 1].replace(x, local), n + 1: lines[n].replace(x, local)})
            if lines[n + 2].strip().startswith("assert "):
                emit("return-unfold-moved", n, f"the block of `{x}` moved behind the first row", drops=three, inserts=[(n + 3, lines[n - 1], 0), (n + 3, lines[n], n + 1), (n + 3, lines[n + 1], 0)], carry=True)
            emit("return-unfold-doubled", n, f"the block of `{x}` stated twice", inserts=[(n + 2, lines[n - 1], 0), (n + 2, lines[n], n + 1), (n + 2, lines[n + 1], 0)])
            if n + 3 in blocks:
                emit("return-unfold-order", n, f"the block of `{x}` and the next one exchanged", edits={n + k: lines[n + 2 + k] for k in range(3)} | {n + 3 + k: lines[n - 1 + k] for k in range(3)})
            emit("return-unfold-row", n + 1, f"the map row of `{x}`'s `unfold` given another category", retags={n + 1: ("permission", "returns")})
    return out


# record 0073 item 17: the nested blocks of a fold on demand, `if (((((a != null) && (perm(V) > none)) && D) && (V != null)) && (perm(Q(V)) < write)) {` ... `}`, V a link of `a`.  Every class is one change the lint must
# refuse.  What it cannot know from the text, and so no class here, is the DEPTH (a function's `open_nodes`, record 0073 item 17): a list's one nested block dropped whole leaves the form of depth 1, which is
# `viper_mutate.py`'s, as is every row that names no predicate (a block row, a liveness row, a sibling row) and the separation rows of a hand-over dropped from the root and every level together.
_DEEP_HEAD = re.compile(r"^(?P<ind>\s*)if \(\(\(\(\((?P<a>.+?) != null\) && \(perm\((?P<v>loc\(member\(.+, [0-9]+\), 0\)\.v_ptr_struct_[A-Za-z0-9_]+)\) > none\)\) && (?P<d>.+?)\) && \((?P=v) != null\)\) && "
                        r"\(perm\((?P<q>PL_[A-Za-z0-9_]+__[0-9]+)\((?P=v)\)\) < write\)\) \{$")
_DEEP_LINK = re.compile(r"^loc\(member\((?P<a>.+), (?P<k>[0-9]+)\), 0\)\.(?P<f>v_ptr_struct_[A-Za-z0-9_]+)$")


def _deep_head(ind: str, conds: list[str], bare: str) -> str:
    """The head of a nested block over `conds`, the conjuncts grouped to the left, each in its own parentheses but the flag cell `bare` (the emitter prints a bare field access without them)."""
    wrap = lambda c: c if c == bare else f"({c})"
    text = wrap(conds[0])
    for c in conds[1:]:
        text = f"({text} && {wrap(c)})"
    return f"{ind}if {text} {{"


def deep_blocks(lines: list[str], first: int, stop: int) -> list[tuple[int, int, "re.Match[str]"]]:
    """(head line, closing line, the head's match) of each nested block among the lines `first` to `stop` - 1."""
    out = []
    for n in range(first, stop):
        m = _DEEP_HEAD.match(lines[n - 1])
        if m is None:
            continue
        close = next((k for k in range(n + 1, stop) if lines[k - 1] == m.group("ind") + "}"), None)
        if close is not None:
            out.append((n, close, m))
    return out


_LIST_UNIT = re.compile(r"acc\(PL_[A-Za-z0-9_]+__[0-9]+\((?P<l>loc\(member\((?P<root>[A-Za-z_$][\w$']*), [0-9]+\), 0\)\.v_ptr_struct_[A-Za-z0-9_]+)\), write\)")


_ROOT_FOLD_HEAD = re.compile(r"^(?P<ind>\s*)if \(perm\((?P<pred>PL_[A-Za-z0-9_]+__[0-9]+)\(.+\)\) < write\) \{$")


def one_level_payload_rows(lines: list[str], first: int, stop: int) -> list[int]:
    """The (C2) payload rows of the blocks of a fold on demand of ONE level among the lines `first` to `stop` - 1 (record 0073 item 17, question 1208): the direct `assert .. != block_of(..)` lines of
    a block `if (perm(PL(a)) < write) {` that holds no nested block (a root's own separation rows stand before the run of blocks, never inside one)."""
    out: list[int] = []
    for n in range(first, stop):
        m = _ROOT_FOLD_HEAD.match(lines[n - 1])
        if m is None:
            continue
        ind = m.group("ind")
        close = next((k for k in range(n + 1, stop) if lines[k - 1] == ind + "}"), None)
        if close is None or deep_blocks(lines, n + 1, close):
            continue
        out += [k for k in range(n + 1, close) if lines[k - 1].startswith(f"{ind}  assert ") and "!= block_of(" in lines[k - 1]]
    return out


def list_unit_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`list-unit-dropped` (audit FL-1): in a clause of a method with a body that holds list units over two or more roots, the units of one root (each `acc` and its liveness permission) written `true`
    while the other roots' stand: that root's block site then has no unit, and is no plain site either."""
    out: list[Mutant] = []
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf"):
            continue
        for n in meth.rows:
            line = lines[n - 1]
            units = [(m.group("root"), m.group("l"), m.group(0)) for m in _LIST_UNIT.finditer(line)]
            roots = sorted({root for root, _l, _t in units})
            if len(roots) < 2:
                continue
            for root in roots:
                new = line
                for r, leaf, text in units:
                    if r == root:
                        new = new.replace(text, "true").replace(f"acc(lvloc(block_of({leaf})).lv, write)", "true")
                out.append(Mutant("list-unit-dropped", n, f"{meth.name}: the units over the leaves of `{root}` dropped", edits={n: new}))
    return out


# record 0077: a walk that keeps its structure: the step, the wand rows, the give-back
_KEPT_WAND = re.compile(r"acc\((?P<pw>PW_[A-Za-z0-9_]+__[0-9]+)\((?P<a>[A-Za-z_]\w*)\), write\) --\* acc\((?P=pw)\((?P<b>[A-Za-z_]\w*)\), write\)")
_KEPT_STEP = re.compile(r"^\s*if \((?P<v>\w+) != w_p_[0-9]+\) \{$")
_KEPT_BACK = re.compile(r"^\s*if \(w_r_[0-9]+ && \(perm\(acc\(PW_.*\)\) > none\)\) \{$")
# record 0077 item 7, K2: `if (w_r && (perm(W) > none) && (perm(P(w_c)) >= write)) {`
_KEPT_USER_BACK = re.compile(r"^\s*if \(\(w_r_[0-9]+ && \(perm\(\(?acc\(PW_.*\) > none\)\) && \(perm\(P_[A-Za-z0-9_]+__[0-9]+\(w_c_[0-9]+\)\) >= write\)\) \{$")
# a wand line with a clause conjunct on a side: the conjunct behind the `acc` of that side
_KEPT_CONJUNCT = re.compile(r"\(acc\(PW_[A-Za-z0-9_]+__[0-9]+\([A-Za-z_]\w*\), write\) && ")
_KEPT_OLD = re.compile(r"old\[lhs\]\((pgw_[A-Za-z0-9_]+__[0-9]+\([A-Za-z_]\w*\))\)")
_KEPT_GHOST_SET = re.compile(r"^\s*w_(?P<l>[gn])(?P<k>[0-9]+)_(?P<n>[0-9]+) := (?P<e>.+)$")
# record 0077 question 1417: the ghost that says whether the walk ran
_KEPT_RAN = re.compile(r"^\s*w_r_[0-9]+ := false$")
_KEPT_RESET = re.compile(r"^\s*w_(?=[hpc]_[0-9]+ := null$|r_[0-9]+ := false$|[gn][0-9]+_[0-9]+ := (?:0|false|sq_empty\(\))$)(?:[hpcr]|[gn][0-9]+)_(?P<n>[0-9]+) := (?:null|false|0|sq_empty\(\))$")
_KEPT_ROW = re.compile(r"^\s*assert (?:forperm (?:a: Ref, b: Ref(?:, e[0-9]+: (?:Int|Bool|Seq\[Int\]))* \[\(?acc\(PW_|x: Ref \[PW_)|\(+w_h_[0-9]+ != null\)|w_r_[0-9]+ ==> \()")
# record 0077 item 5: the link row, `assert (w_p != null) && ((v == <w_p.m>) || ...)`, which is what makes the wand sound
_KEPT_LINK = re.compile(r"^(?P<head>\s*assert \(w_p_[0-9]+ != null\) && )\((?P<reach>.*)\)$")


def _block_end(lines: list[str], n: int) -> int:
    """The line (1-based) of the `}` that closes the block whose head is line `n`."""
    ind = lines[n - 1][:len(lines[n - 1]) - len(lines[n - 1].lstrip())]
    return next(k for k in range(n + 1, len(lines) + 1) if lines[k - 1] == ind + "}")


def _openers(lines: list[str]) -> dict[int, int]:
    """For each line (1-based) the line whose `{` opens the innermost block around it (0: none)."""
    out: dict[int, int] = {}
    stack: list[int] = []
    for n, line in enumerate(lines, start=1):
        out[n] = stack[-1] if stack else 0
        for ch in line.split("//")[0]:
            if ch == "{":
                stack.append(n)
            elif ch == "}" and stack:
                stack.pop()
    return out


def _group_close(text: str, start: int) -> int:
    """The index of the `)` matching the `(` at `start`."""
    depth = 0
    for i in range(start, len(text)):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        if depth == 0:
            return i
    return len(text) - 1


def kept_move_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The classes of record 0077 items 2 and 6 that move a line: a row of a walk to the top of its block, or before a `continue`'s label (`kept-row-moved`); a give-back between the leak rows of a method's end or
    of a back edge (`kept-give-back-behind-rows`); a walk's ghost reset from the top of its block to right before the walk's give-back, behind the walk (`kept-reset-moved`)."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)
    opener = _openers(lines)

    def moved(cls: str, src_lines: list[int], dest: int, desc: str) -> None:
        if cls in classes:
            out.append(Mutant(cls, src_lines[0], desc, drops=set(src_lines), inserts=[(dest, lines[n - 1], n) for n in src_lines], carry=True))

    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        span = range(meth.line, stop)
        if not any("PW_" in lines[n - 1] for n in span):
            continue
        end_label = next((n for n in span if lines[n - 1].strip() == "label l_end"), 0)
        rows = [n for n in span if _KEPT_ROW.match(lines[n - 1])]
        for n in rows:
            block = opener[n]
            if end_label and n > end_label:
                moved("kept-row-moved", [n], end_label - 1, f"{meth.name}: a row of the method's end before its label")
                continue
            # (behind the walk's `w_p := v`, which must stay first: the move is refused for where the row stands)
            top = block + 1 if block and lines[block].strip().startswith("w_p_") else block
            if block and n > top + 1:
                moved("kept-row-moved", [n], top, f"{meth.name}: a row of a back edge at the top of the body")
            conts = [k for k in span if block < k < n and opener[k] == block and lines[k - 1].strip().startswith("label l_cont")]
            if conts:
                moved("kept-row-moved", [n], conts[0] - 1, f"{meth.name}: a row of a back edge before the label a `continue` lands on")
        for n in span:
            rm = _KEPT_RESET.match(lines[n - 1])
            if rm is None:
                continue
            behind = next((k for k in span if k > n and (_KEPT_BACK.match(lines[k - 1]) or _KEPT_USER_BACK.match(lines[k - 1])) and f"(w_r_{rm.group('n')} && " in lines[k - 1]), 0)
            if behind:
                moved("kept-reset-moved", [n], behind - 1, f"{meth.name}: a ghost of a walk reset behind the walk, before its give-back")
        for n in span:
            if not (_KEPT_BACK.match(lines[n - 1]) or _KEPT_USER_BACK.match(lines[n - 1])):
                continue
            give_back = list(range(n, _block_end(lines, n) + 1))
            for block in sorted({opener[r] for r in rows}):
                first = next((r for r in span if opener[r] == block and r > (end_label if block == opener[end_label] else 0) and lines[r - 1].strip().startswith("assert forperm ")), 0)
                if first and first not in give_back:
                    moved("kept-give-back-behind-rows", give_back, first, f"{meth.name}: a give-back behind the first leak row of a block")
    return out


# record 0077 item 10: the loop's own test, `if (!..) {`, `goto l_brk__N`, `}`
_KEPT_TEST = re.compile(r"^\s*if \(!(?:\(.*\)|t__[0-9]+|loc\((?:member\(.*\), [0-9]+|GB_[\w$']+\(\), 0)\)\.v_bool)\) \{$")
_KEPT_UNFOLD = re.compile(r"^\s*unfold acc\(PL_[A-Za-z0-9_]+__[0-9]+\((?P<a>.+)\), write\)$")


def kept_head_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """Record 0077 item 10 (`kept-head-unfold`): the inserted `unfold`s before a walk's test over another variable (the walk's `w_p`, which is not the cursor), moved behind the rows that read their node (every block of
    one path, to right before the test), and one copied into an ordinary loop of the method that does not hold the cursor.  (A block moved behind the test itself, or dropped, is not one: with no `unfold` of the node
    before the test the lint asks for none, and Silicon's `permission` row reports it.)"""
    out: list[Mutant] = []
    if not classes & {"kept-head-unfold", "chain-condition"}:
        return out
    heads = sorted(m.line for m in meths)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        loops: list[tuple[int, int, int, list[str]]] = []  # (the `while`, its `{`, its `}`, its invariants)
        for n in range(meth.line, stop):
            if not lines[n - 1].strip().startswith("while ("):
                continue
            invariants: list[str] = []
            k = n + 1
            while lines[k - 1].strip() != "{":
                invariants.append(lines[k - 1].strip())
                k += 1
            loops.append((n, k, _block_end(lines, k), invariants))
        walks = [lp for lp in loops if any("--*" in i for i in lp[3])]
        for _head, open_, close, _inv in walks:
            first = lines[open_].strip()
            pm = re.fullmatch(r"w_p_(?P<n>[0-9]+) := (?P<v>\w+)", first)
            if pm is None:
                continue
            v, ghost = pm.group("v"), f"w_p_{pm.group('n')}"

            def blocks(lo: int, hi: int) -> list[tuple[int, str]]:
                """(the head line, the argument) of the guarded `unfold` blocks over the cursor or a chain from it between the lines `lo` and `hi`."""
                found = []
                for n in range(lo, hi):
                    um = _KEPT_UNFOLD.match(lines[n])
                    if um is not None and lines[n - 1].strip().startswith("if (") and lines[n + 1].strip() == "}" and re.search(rf"(?<![\w$']){v}(?![\w$'])", um.group("a")):
                        found.append((n, um.group("a")))
                return found

            body_ind = lines[open_][:len(lines[open_]) - len(lines[open_].lstrip())]
            test = next((n for n in range(open_ + 2, close) if _KEPT_TEST.match(lines[n - 1]) and lines[n - 1].startswith(body_ind + "if")
                         and lines[n].strip().startswith("goto l_brk__") and lines[n + 1].strip() == "}"), 0)
            if test:
                head_blocks = blocks(open_ + 1, test)
                if "chain-condition" in classes:
                    for n, a in head_blocks:
                        head_ind = lines[n - 1][:len(lines[n - 1]) - len(lines[n - 1].lstrip())]
                        if "loc(member(" in a:
                            out.append(Mutant("chain-condition", n, f"{meth.name}: a condition on a chain's block before a kept walk's test", edits={n: _with_condition(head_ind, lines[n - 1], f"({v} != null)")}))
                if "kept-head-unfold" not in classes:
                    continue
                for n, a in head_blocks:
                    edits = {k: re.sub(rf"(?<![\w$']){v}(?![\w$'])", ghost, lines[k - 1]) for k in (n, n + 1, n + 2)}
                    out.append(Mutant("kept-head-unfold", n, f"{meth.name}: a head `unfold` over another variable", edits=edits))
                for a in sorted({a for _n, a in head_blocks}):
                    moved = [k for n, b in head_blocks if b == a for k in (n, n + 1, n + 2)]
                    reads = f"loc(member({a}, "
                    if not any(reads in lines[k - 1] for k in range(moved[-1] + 1, test) if not any(k in (n, n + 1, n + 2) for n, _b in head_blocks)):
                        continue  # no row reads that node between the block and the test
                    out.append(Mutant("kept-head-unfold", moved[0], f"{meth.name}: the head `unfold` of `{a}` behind the rows that read it", drops=set(moved),
                                      inserts=[(test - 1, lines[k - 1], k) for k in moved], carry=True))
            every = blocks(open_ + 1, close)
            if not every or "kept-head-unfold" not in classes:
                continue
            n = every[0][0]
            for other in loops:
                if other in walks or any(other[0] <= w[0] and w[2] <= other[2] for w in walks) or any(re.search(rf"PL_\w+\({v}\)", i) for i in other[3]):
                    continue
                out.append(Mutant("kept-head-unfold", other[1], f"{meth.name}: a head `unfold` in an ordinary loop that does not hold the cursor", inserts=[(other[1], lines[k - 1], k) for k in (n, n + 1, n + 2)]))
    return out


def loop_test_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """`loop-test-dropped` (audit R2, S14): a loop's own test, the block `if (!..) {`, `goto l_brk__N`, `}`, dropped where it holds the method's only `goto l_brk__N`.  The loop then has no exit (`while (true)`, or
    a `do` that never ends) and everything behind it holds vacuously."""
    out: list[Mutant] = []
    if "loop-test-dropped" not in classes:
        return out
    heads = sorted(m.line for m in meths)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        jumps = collections.Counter(lines[n - 1].strip() for n in range(meth.line, stop) if lines[n - 1].strip().startswith("goto l_brk__"))
        for n in range(meth.line, stop - 2):
            jump = lines[n].strip()
            if lines[n - 1].strip().startswith("if (!") and jumps[jump] == 1 and lines[n + 1].strip() == "}":
                out.append(Mutant("loop-test-dropped", n, f"{meth.name}: a loop's test dropped", drops={n, n + 1, n + 2}))
    return out


# Record 0082 item 11: mutants of the lines with a user quantifier (`forall q0: Int ...`), read by patterns of this file's own, never by the lint's.  Every class is to be refused.
_FQ_QUANT = re.compile(r"(?<![\w$'])forall\s+q[0-9]+\s*:")
_FQ_NAME = r"[A-Za-z_$][\w$']*"
_FQ_READ = re.compile(rf"loc\(block_of\((?P<x>{_FQ_NAME})\), (?P<q>q[0-9]+)\)\.(?P<f>[vd]_[\w$']+)")
_FQ_FREE = re.compile(rf"loc\(block_of\((?P<x>{_FQ_NAME})\), offset_of\((?P=x)\) \+ (?P<e>{_FQ_NAME}|[0-9]+)\)\.[vd]_")
_FQ_HEAD = re.compile(rf"^(?:method|function) (?P<name>{_FQ_NAME})\(")
_FQ_REF = re.compile(rf"({_FQ_NAME}): Ref\b")


def _fq_body_at(line: str) -> int:
    """Where the body of the line's first user quantifier starts: behind the trigger sets that follow its `::`, or -1."""
    m = _FQ_QUANT.search(line)
    i = -1 if m is None else line.find("::", m.start())
    if i < 0:
        return -1
    i += 2
    while True:
        j = i
        while j < len(line) and line[j] == " ":
            j += 1
        if j >= len(line) or line[j] != "{":
            return j
        depth = 0
        while j < len(line):
            depth += (line[j] == "{") - (line[j] == "}")
            j += 1
            if depth == 0:
                break
        i = j


def _fq_group_end(text: str, at: int) -> int:
    depth = 0
    for i in range(at, len(text)):
        depth += (text[i] == "(") - (text[i] == ")")
        if depth == 0:
            return i
    return -1


def _fq_cover_mutants(lines: list[str]) -> list[Mutant]:
    """The entry row of an unframed read's literal `false` (a quantified `assert .. ==> false` in the run before a `while`) taken to another state than the loop's entry: moved above the
    assignment before it, followed by that assignment once more, or jumped over by a `goto`."""
    out: list[Mutant] = []
    for h, text in enumerate(lines, start=1):
        if not re.match(r"\s*while\b", text):
            continue
        n, row = h - 1, 0
        while n > 0 and (lines[n - 1].lstrip().startswith("assert ") or re.match(r"\s*label lh_[0-9]+\s*$", lines[n - 1])):
            if _FQ_QUANT.search(lines[n - 1]) and lines[n - 1].endswith("==> false)"):
                row = n
            n -= 1
        if not row or n < 1 or ":=" not in lines[n - 1]:
            continue
        out.append(Mutant("fq-cover-moved", row, "an unframed read's entry row above the assignment before it", inserts=[(n - 1, lines[row - 1], row)], drops={row}, carry=True))
        out.append(Mutant("fq-cover-moved", row, "an assignment between an unframed read's entry row and its loop", inserts=[(row, lines[n - 1], 0)]))
        out.append(Mutant("fq-cover-moved", row, "a `goto` over an unframed read's entry row", inserts=[(row - 1, "  goto l_fq_jump", 0), (row, "  label l_fq_jump", 0)]))
    return out


def _fq_position_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Record 0086 item 11 (S19): a claim of an `invariant` or an `assert` whose quantifier stands under guards or arms, its first quantifier moved to a position the record refuses: under a `!`, on the
    left of a `==>`, in the condition of a conditional, as an operand of `==`, `!=` or `<==>`, and in the guard of a row of its method beside it (question 2229)."""
    forms = (("fq-pos-not", "a quantifier of a claim under a `!`", "!{g}"), ("fq-pos-implies", "a quantifier of a claim on the left of a `==>`", "({g} ==> true)"),
             ("fq-pos-condition", "a quantifier of a claim in the condition of a conditional", "({g} ? true : true)"), ("fq-pos-eq", "a quantifier of a claim as an operand of `==`", "({g} == true)"),
             ("fq-pos-ne", "a quantifier of a claim as an operand of `!=`", "({g} != true)"), ("fq-pos-iff", "a quantifier of a claim as an operand of `<==>`", "({g} <==> true)"))
    out: list[Mutant] = []
    heads = [i for i, t in enumerate(lines, start=1) if _FQ_HEAD.match(t)] + [len(lines) + 1]
    for head, stop in zip(heads, heads[1:]):
        for n in range(head, stop):
            line = lines[n - 1]
            text = line.strip()
            kw = text.split(" ", 1)[0]
            at = line.find("(forall q")
            # a claim is a line whose quantifier stands behind a guard or in an arm: `(G) ==> (forall ..)`, `v_g ==> (..)`, `C ? (forall ..) : ..`
            if kw not in ("invariant", "assert") or at < 0 or text.startswith(f"{kw} forall") or "wildcard" in text:
                continue
            end = _fq_group_end(line, at)
            if end < 0 or "==>" not in line[:at] and "?" not in line[:at]:
                continue
            group = line[at:end + 1]
            for cls, desc, form in forms:
                if cls in classes:
                    out.append(Mutant(cls, n, desc, edits={n: line[:at] + form.format(g=group) + line[end + 1:]}))
            # (a `__wf` row's prior may hold the quantifiers of the clauses before it: the sibling rule is a claim's alone)
            if "fq-pos-sibling" in classes and line.startswith(" && ", end + 1) and not _FQ_HEAD.match(lines[head - 1]).group("name").endswith("__wf"):
                for k in range(head, stop):
                    other = lines[k - 1]
                    m = re.match(r"^(\s*(?:invariant|assert) )(\(.*?) ==> (\(.*\))$", other)
                    if m is not None and "forall" not in other and k != n:
                        out.append(Mutant("fq-pos-sibling", k, "a row of the quantifier's sibling under its quantifier too", edits={k: f"{m.group(1)}({m.group(2)} && {group}) ==> {m.group(3)}"}))
                        break
    return out


def fq_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    out: list[Mutant] = []
    heads = [(i + 1, m.group("name")) for i, t in enumerate(lines) if (m := _FQ_HEAD.match(t))]
    unframed = any("==> false" in t for t in lines)  # (a file with a row of an unframed read holds the one admitted literal `false`: no `invariant` line of it is a mutant of `fq-false-guard`)
    declared = {m.group(1) for t in lines if (m := re.match(r"\s*function (hvq_[\w$']+)\(", t))}
    for k, (head, meth) in enumerate(heads):
        stop = heads[k + 1][0] if k + 1 < len(heads) else len(lines) + 1
        refs: list[str] = []
        for t in lines[head - 1:stop - 1]:
            if t.startswith(("method ", "function ")) or t.lstrip().startswith("var "):
                refs += _FQ_REF.findall(t)
        wf = meth.endswith("__wf")

        def other(x: str) -> str | None:
            return next((r for r in refs if r != x), None)

        def add(cls: str, n: int, desc: str, new: str) -> None:
            if cls in classes and new != lines[n - 1]:
                out.append(Mutant(cls, n, f"{meth}: {desc}", edits={n: new}))

        for n in range(head, stop):
            line = lines[n - 1]
            b = _fq_body_at(line)
            if b < 0 or line.lstrip().startswith(("//", "function ")):
                continue
            kw = line.split()[0]
            read = _FQ_READ.search(line, b)
            if read is not None and kw in ("requires", "ensures", "assert", "invariant"):
                add("fq-false-condition", n, "a read of the body behind a condition that holds a literal `false`",
                    f"{line[:read.start()]}((true && false) ? {read.group(0)} : 0){line[read.end():]}")
            if read is not None:
                x, q, f = read.group("x"), read.group("q"), read.group("f")
                head_text, tail = line[:read.start()], line[read.end():]
                y = other(x)
                if y is not None:
                    add("fq-read-root", n, "a read of the body over another root", f"{head_text}loc(block_of({y}), {q}).{f}{tail}")
                add("fq-read-slot", n, "a read of the body at a slot that is no trigger term", f"{head_text}loc(member({x}, 0), {q}).{f}{tail}")
                add("fq-read-member-index", n, "a read of the body with the binder as a member number", f"{head_text}loc(member({x}, {q}), 0).{f}{tail}")
                add("fq-read-leaf", n, "a read of the body at a member of the trigger term", f"{head_text}loc(member(loc(block_of({x}), {q}), 0), 0).{f}{tail}")
                both = re.search(rf"\{{ loc\(block_of\((?P<a>{_FQ_NAME})\), q0\), loc\(block_of\((?P<b>{_FQ_NAME})\), q1\) \}}", line[:b])
                # (two classes of ONE root: the read at the other binder is a trigger term of the quantifier too, and no rule of the lint reads which class a user's read is)
                if both is not None and both.group("a") != both.group("b"):
                    add("fq-read-crossed", n, "a read of the body with the other class's binder", f"{head_text}loc(block_of({x}), {'q1' if q == 'q0' else 'q0'}).{f}{tail}")
                elsewhere = "\n".join(lines[head - 1:n - 1] + [head_text, tail] + lines[n:stop - 1])
                if re.search(rf"(?:loc\(block_of\({re.escape(x)}\), [^\n]{{0,80}}?\)|(?<![\w$'.]){re.escape(x)})\.[vd]_", elsewhere):
                    wrong = f[0] + ("_uint" if f[2:] != "uint" else "_int")
                    add("fq-read-field", n, "a read of the body at another cell field", f"{head_text}loc(block_of({x}), {q}).{wrong}{tail}")
            free = _FQ_FREE.search(line, b)
            if free is not None:
                x, e = free.group("x"), free.group("e")
                add("fq-free-receiver", n, "a read the binder does not index at an index that is no offset from its root", line.replace(f"loc(block_of({x}), offset_of({x}) + {e}).", f"loc(block_of({x}), {e}).", 1))
            trig = re.search(rf"\{{ loc\(block_of\((?P<x>{_FQ_NAME})\), q0\)", line[:b])
            if trig is not None and (y := other(trig.group("x"))) is not None:
                add("fq-trigger-root", n, "the trigger term over another root", line[:trig.start()] + trig.group(0).replace(trig.group("x"), y) + line[trig.end():])
            if wf and kw == "assert":
                slot = re.compile(rf"block_of\(loc\(block_of\((?P<x>{_FQ_NAME})\), (?P<q>q[0-9]+)\)\)").search(line, b)
                if slot is not None and (y := other(slot.group("x"))) is not None:
                    add("fq-wf-slot-root", n, "the framing row's slot over another root than the trigger's ghost", line[:slot.start()] + f"block_of(loc(block_of({y}), {slot.group('q')}))" + line[slot.end():])
            if kw not in ("requires", "ensures", "assert", "invariant") or (wf and kw == "requires"):
                continue
            end = _fq_group_end(line, b) if line[b:b + 1] == "(" else -1
            if end > 0 and line[end + 1:].startswith(" ==> "):
                antecedent = line[b:end + 1]
                if not (kw == "invariant" and unframed):
                    # (a row whose antecedent already holds the dummy of an unframed read says nothing either way)
                    if "&& false)" not in antecedent:
                        add("fq-false-guard", n, "a literal `false` conjunct in the antecedent", f"{line[:b]}({antecedent} && false){line[end + 1:]}")
                at = end + 1 + len(" ==> ")
                if line[at:at + 1] == "(" and (close := _fq_group_end(line, at)) > 0:
                    add("fq-true-consequent", n, "a literal `true` as the whole consequent", f"{line[:at]}true{line[close + 1:]}")
                    # (an `assert` may say `==> false`, and so may the `invariant` line that restates an unframed read's row)
                    if kw in ("requires", "ensures") or (kw == "invariant" and not unframed):
                        add("fq-false-consequent", n, "a literal `false` as the whole consequent of an assumed clause", f"{line[:at]}false{line[close + 1:]}")
            prior = re.match(rf"^(?P<kw>\s*(?:assert|invariant) )(?=\()", line)
            if prior is not None and (close := _fq_group_end(line, prior.end())) > 0 and line[close + 1:].startswith(" ==> (forall q"):
                add("fq-false-prior", n, "a literal `false` in the condition before the quantifier", f"{line[:prior.end()]}({line[prior.end():close + 1]} && false){line[close + 1:]}")
    if "fq-cover-moved" in classes:
        out += _fq_cover_mutants(lines)
    # a ghost function renamed everywhere it stands
    for name in sorted(declared)[:2]:
        m = re.fullmatch(r"(?P<stem>hvq_[\w$']+?__(?P<root>p_[\w$']*?__[0-9]+))_(?P<state>pre|post)", name)
        if m is None:
            continue
        word = re.compile(rf"(?<![\w$']){re.escape(name)}(?![\w$'])")
        stem, state = m.group("stem"), m.group("state")
        for cls, new in (("fq-ghost-suffix", f"{stem}_m1_{state}"), ("fq-ghost-root", f"{stem[:-len(m.group('root'))]}p_zz__99_{state}")):
            edits = {i + 1: word.sub(new, t) for i, t in enumerate(lines) if word.search(t)}
            if cls in classes and edits and new not in declared:
                out.append(Mutant(cls, min(edits), f"{name}: the ghost function renamed to `{new}`", edits=edits))
    return out


# a leaf receiver over a binder's slot (record 0082 item 3), its member steps outermost last
_FQ_LEAF = re.compile(rf"(?:loc\(member\()+loc\(block_of\((?P<x>{_FQ_NAME})\), (?P<q>q[0-9]+)\)(?:, (?:0|[1-9][0-9]*)\), 0\))+")
_FQ_TRIGGER_SET = re.compile(r"\{(?P<terms>[^{}]*)\}")
_FQ_LEAF_GHOST = re.compile(r"(?P<stem>hvq_[\w$']+?__p_[\w$']*?__[0-9]+)(?P<steps>(?:_m[0-9]+)+)_(?P<state>pre|post)")
_FQ_LEAF_WORD = re.compile(r"(?P<type>struct_[0-9]+_[A-Za-z0-9_]+)=(?P<leaves>[0-9_]+:[\w$']+(?:,[0-9_]+:[\w$']+)*)")


_FQ_MEMBER_GHOST = re.compile(r"(?P<stem>hvq_[\w$']+?__(?:p_[\w$']*?__[0-9]+|GB_[\w$']*?__[0-9]+))(?P<steps>(?:_r[0-9]+)+)_(?P<state>pre|post)")
_FQ_BLOCK = re.compile(r"GB_[\w$']*__[0-9]+\(\)")
_FQ_BLOCK_DECL = re.compile(r"^\s*unique\s+function\s+(?P<g>GB_[\w$']+)\(\)\s*:\s*Block\s*$")
_FQ_BLOCK_TRIGGER = re.compile(r"\{ (?:loc\(member\()*loc\((?P<g>GB_[\w$']*__[0-9]+\(\)), (?P<q>q[0-9]+)\)")
_FQ_BLOCK_GHOST = re.compile(r"hvq_[\w$']*__(?P<g>GB_[\w$']*?__[0-9]+)(?:_m[0-9]+)*_(?:pre|post)")


def kw_of(line: str) -> str:
    return line.split()[0] if line.split() else ""


# record 0082 items 8 and 11 (M4.5e3, Part A1): a trailing argument of a quantifier that reads memory
_FQ_ARG_BOUND = re.compile(r"^(?P<i>\s*)(?P<t>t__[0-9]+) := (?P<v>.*\.v_[\w$']+.*)$")
_FQ_ARG_DECL = re.compile(r"^\s*var (?P<t>t__[0-9]+): (?P<y>Int|Bool)$")
_FQ_ARG_PLAIN = re.compile(r"^(?P<l>[^?]+)\.v_(?P<s>[\w$']+)$")
_FQ_ARG_GLOBAL_READ = re.compile(r"(?P<r>loc\(member\(loc\((?P<g>GB_[\w$']*__[0-9]+)\(\), 0\), (?P<k>[0-9]+)\), 0\)|loc\((?P<h>GB_[\w$']*__[0-9]+)\(\), 0\))(?P<f>\.v_[\w$']+)")
_FQ_ARG_CHAIN = re.compile(r"\? (?P<r>loc\(member\((?P<x>[\w$']+), (?P<k>[0-9]+)\), 0\))(?P<f>\.v_[\w$']+) : ")
_FQ_ARG_DUMMY = re.compile(r"\? (?P<r>loc\(member\([\w$']+, [0-9]+\), 0\))\.v_int : 0\)")


def _fq_arg_before_while(lines: list[str], h: int) -> list[int]:
    """The `assert` lines (1-based) of the run before the `while` at line h."""
    out, n = [], h - 1
    while n > 0 and (lines[n - 1].lstrip().startswith(("assert ", "label ", "var ")) or ":=" in lines[n - 1] or not lines[n - 1].strip()):
        if lines[n - 1].lstrip().startswith("assert "):
            out.append(n)
        n -= 1
    return out


def _fq_arg_ends_body(lines: list[str], h: int) -> list[int]:
    """The `assert` lines (1-based) of the run that ends the body of the `while` at line h (the body between the braces at the `while`'s indentation)."""
    indent = lines[h - 1][:len(lines[h - 1]) - len(lines[h - 1].lstrip())]
    opened = next((n for n in range(h + 1, len(lines) + 1) if lines[n - 1] == indent + "{"), None)
    close = None if opened is None else next((n for n in range(opened + 1, len(lines) + 1) if lines[n - 1] == indent + "}"), None)
    out, n = [], (close or 1) - 1
    while n > h and (lines[n - 1].lstrip().startswith("assert ") or not lines[n - 1].strip()):
        if lines[n - 1].lstrip().startswith("assert "):
            out.append(n)
        n -= 1
    return out


def _fq_arg_conclusion_names(line: str, read: str) -> bool:
    """Whether the row's final conclusion (after its last `==>` outside every parenthesis, a quantifier's after its own) holds `read`."""
    text = line.strip().removeprefix("assert ")
    while True:
        depth, cut = 0, -1
        for i, c in enumerate(text):
            depth += c in "([{"
            depth -= c in ")]}"
            if depth == 0 and text.startswith("==>", i):
                cut = i
        if cut >= 0:
            text = text[cut + 3:].strip()
            continue
        if text.startswith("(") and _fq_group_end(text, 0) == len(text) - 1:
            text = text[1:-1]
            continue
        if text.startswith("forall ") and (m := re.search(r"\} ", text)) is not None:
            text = text[m.end():]
            continue
        return read in text


def _fq_arg_reads(value: str) -> list[tuple[str, str]]:
    """(receiver, type suffix) of each `.v_<t>` read of `value`, in order, each once: the receiver a name, or the application `loc(..)` that ends before the field."""
    out: list[tuple[str, str]] = []
    for m in re.finditer(r"\.v_(?P<s>[\w$']+)", value):
        start = m.start()
        if value[start - 1:start] == ")":
            depth = 0
            while start > 0:
                start -= 1
                depth += value[start] == ")"
                depth -= value[start] == "("
                if depth == 0:
                    break
        while start > 0 and (value[start - 1].isalnum() or value[start - 1] in "_$'"):
            start -= 1
        read = (value[start:m.start()], m.group("s"))
        if read[0] and read not in out:
            out.append(read)
    return out


def _fq_arg_own_row(line: str, read: str) -> bool:
    """Whether the row's final conclusion tests `read` as what it frames: `read == ..` or `block_of(read) == ..` at the start or behind a `(`."""
    text = line.strip().removeprefix("assert ")
    while True:
        depth, cut = 0, -1
        for i, c in enumerate(text):
            depth += c in "([{"
            depth -= c in ")]}"
            if depth == 0 and text.startswith("==>", i):
                cut = i
        if cut >= 0:
            text = text[cut + 3:].strip()
            continue
        if text.startswith("(") and _fq_group_end(text, 0) == len(text) - 1:
            text = text[1:-1]
            continue
        if text.startswith("forall ") and (m := re.search(r"\} ", text)) is not None:
            text = text[m.end():]
            continue
        return any(text.startswith(f"{x} == ") or f"({x} == " in text for x in (read, f"block_of({read})"))


def _fq_arg_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    out: list[Mutant] = []
    if not any(c.startswith("fq-arg-") for c in classes):
        return out
    category = {}
    for row in (map_text or "").split("\n"):
        f = row.split("\t")
        if f[0].isdigit():
            category.setdefault(int(f[0]), set()).add(f[2])

    def add(cls: str, n: int, desc: str, **kw) -> None:
        if cls in classes:
            out.append(Mutant(cls, n, desc, **kw))

    def edit(cls: str, n: int, desc: str, new: str) -> None:
        if new != lines[n - 1]:
            add(cls, n, desc, edits={n: new})

    heads = [i + 1 for i, t in enumerate(lines) if _FQ_HEAD.match(t)]
    for k, head in enumerate(heads):
        stop = heads[k + 1] if k + 1 < len(heads) else len(lines) + 1
        body = range(head, stop)
        bools = {m.group("t"): m.group("y") for n in body if (m := _FQ_ARG_DECL.match(lines[n - 1]))}
        for n in body:
            b = _FQ_ARG_BOUND.match(lines[n - 1])
            if b is None or b.group("t") not in bools:
                continue
            t, value = b.group("t"), b.group("v")
            word = re.compile(rf"(?<![\w$']){re.escape(t)}(?![\w$'])")
            rows = [m for m in range(n + 1, stop) if word.search(lines[m - 1]) and "forall q" in lines[m - 1]]
            if not rows:
                continue
            edit("fq-arg-local-src", n, f"{t} bound to a literal", f"{b.group('i')}{t} := {'2' if bools[t] == 'Int' else 'true'}")
            edit("fq-arg-local-src", n, f"{t} bound to the flag field", lines[n - 1].replace(".v_", ".d_"))
            add("fq-arg-local-never", n, f"{t} never bound", drops={n})
            add("fq-arg-local-twice", n, f"{t} bound twice", inserts=[(n, f"  {t} := {'0' if bools[t] == 'Int' else 'false'}", n)])
            add("fq-arg-local-late", n, f"{t} bound after its first row", inserts=[(rows[0], lines[n - 1], n)], drops={n}, carry=True)
            # the argument's own rows: the run of assertions directly before the binding, back to the first statement that is none or to a quantifier's row (an earlier `check`'s)
            m = n - 1
            while m > head and (not lines[m - 1].strip() or lines[m - 1].lstrip().startswith("assert ") and "forall q" not in lines[m - 1]):
                m -= 1
            before = [k for k in range(m + 1, n) if lines[k - 1].lstrip().startswith("assert ")]
            # the binding and its rows moved up over an assignment of a local or a store
            if before and re.match(r"\s*(?:v_[\w$']+|\S+\.[vd]_[\w$']+) := ", lines[m - 1]):
                block = list(range(before[0], n + 1))
                add("fq-arg-local-early", n, f"{t} and its rows moved above the assignment before them", inserts=[(m - 1, lines[k - 1], k) for k in block], drops=set(block), carry=True)
            for read, suffix in _fq_arg_reads(value):
                perm = [k for k in before if f"perm({read}.v_{suffix}) > none" in lines[k - 1]]
                flag = [k for k in before if lines[k - 1].endswith(f"{read}.d_{suffix}")]
                if perm:
                    add("fq-arg-perm-row", n, f"{t}: the permission row of `{read}` dropped", drops=set(perm))
                    add("fq-arg-local-early", n, f"{t} bound before the rows of `{read}`", inserts=[(perm[0] - 1, lines[n - 1], n)], drops={n}, carry=True)
                if flag:
                    add("fq-arg-flag-row", n, f"{t}: the flag row of `{read}` dropped", drops=set(flag))
            plain = _FQ_ARG_PLAIN.match(value.strip())
            if plain is None:
                continue
            read, suffix = plain.group("l"), plain.group("s")
            add("fq-arg-local-stale", n, f"a store between the binding of {t} and its rows", inserts=[(n, f"  {read}.v_{suffix} := 0", 0)])
            edit("fq-arg-fact-heap", rows[-1], f"the fact reads the location where it has {t}", word.sub(value.strip(), lines[rows[-1] - 1]))
            edit("fq-arg-fact-heap", rows[0], f"a row's antecedent reads the location where it has {t}", lines[rows[0] - 1].replace(f"< {t}", f"< {value.strip()}", 1))
        whiles = [n for n in body if lines[n - 1].lstrip().startswith("while ")]
        for n in body:
            line = lines[n - 1]
            words = line.split()
            if not words or words[0] not in ("requires", "ensures", "invariant"):
                continue
            quantified = "forall q0" in line
            if not quantified:
                continue
            reads = [m for m in _FQ_ARG_GLOBAL_READ.finditer(line)]
            if reads:
                r, fld = reads[0].group("r"), reads[0].group("f")
                g = reads[0].group("g") or reads[0].group("h")
                for what, new in (("an index of the global 1", r.replace(f"loc({g}(), 0)", f"loc({g}(), 1)", 1)), ("an undeclared global", r.replace(f"{g}()", "GB_zz__99()", 1))):
                    edit("fq-arg-receiver", n, f"a read of a global: {what}", line.replace(f"? {r}{fld} : ", f"? {new}{fld} : "))
            chain = next((m for m in _FQ_ARG_CHAIN.finditer(line)), None)
            if chain is not None:
                r, x, kk, fld = chain.group("r", "x", "k", "f")
                edit("fq-arg-arm", n, "an arm of a read chain over another member", line.replace(f"? {r}{fld} : ", f"? loc(member({x}, {int(kk) + 1}), 0){fld} : ", 1))
            # a later arm of a chain behind a test of another location
            for read, _suffix in _fq_arg_reads(line):
                at = line.rfind(f"(({read} == ")
                if at >= 0 and "q0" not in read and f"? {read}.v_" in line:
                    edit("fq-arg-arm", n, f"an arm of the chain of `{read}` behind a test of another location", line[:at + 1] + "(null == null)" + line[_fq_group_end(line, at + 1) + 1:])
                    break
            dummy = _FQ_ARG_DUMMY.search(line)
            if dummy is not None:
                edit("fq-arg-dummy", n, "a read chain's dummy changed", line[:dummy.end() - 2] + "1" + line[dummy.end() - 1:])
        for h in whiles:
            clauses = [n for n in range(h + 1, stop) if lines[n - 1].lstrip().startswith("invariant ") and "forall q0" in lines[n - 1] and category.get(n, set()) & {"invariant-entry", "invariant-preserved"}]
            for n in clauses:
                # the flag lines of a read since the clause before this one
                m = n - 1
                while m > h and not category.get(m, set()) & {"invariant-entry", "invariant-preserved"}:
                    if "forall q" not in lines[m - 1] and ".d_" in lines[m - 1] and lines[m - 1].rstrip(") ").endswith(": false"):
                        add("fq-arg-loop-flag", m, "a flag line of a read dropped", drops={m})
                    m -= 1
            framed = set()
            for n in clauses:
                for m in re.finditer(r"loc\(member\([\w$']+, [0-9]+\), 0\)", lines[n - 1]):
                    if f"{m.group()}.v_" in lines[n - 1] and f"{m.group()} == " in lines[n - 1]:
                        framed.add(m.group())
            runs = {"entry": _fq_arg_before_while(lines, h), "end": _fq_arg_ends_body(lines, h)}
            tested = {read for n in clauses for read, _s in _fq_arg_reads(lines[n - 1]) if "q0" not in read and re.search(r"__[0-9]+", read) and f"{read} == " in lines[n - 1]}
            for read in sorted(tested):
                for which, run in runs.items():
                    rows = {n for n in run if category.get(n, set()) == {"permission"} and _fq_arg_own_row(lines[n - 1], read)}
                    if rows:
                        add("fq-arg-loop-framing", min(rows), f"the framing rows of its own of `{read}` of the {which} run dropped", drops=rows)
            for read in sorted(framed):
                for which, run in runs.items():
                    rows = {n for n in run if category.get(n, set()) == {"permission"} and _fq_arg_conclusion_names(lines[n - 1], read)}
                    if rows:
                        add("fq-arg-loop-framing", min(rows), f"the framing rows of `{read}` of the {which} run dropped", drops=rows)
    return out


def _fq_block_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Record 0082 item 7 (Part F3): a quantifier over a global array, its slot `loc(GB_g(), q)`: a read or a trigger at another block or slot, a site test over part of the array, the antecedent's
    index spelled as a pointer's, the framing row widened, the keep fact's bounds, a ghost renamed to another block's, its tie to another state, a fact between two blocks."""
    out: list[Mutant] = []
    blocks = [f"{m.group('g')}()" for line in lines if (m := _FQ_BLOCK_DECL.match(line))]
    meth = ""

    def add(cls: str, n: int, desc: str, new: str) -> None:
        if cls in classes and new != lines[n - 1]:
            out.append(Mutant(cls, n, f"{meth}: {desc}", edits={n: new}))

    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth = h.group("name")
            continue
        wf = meth.endswith("__wf")
        stripped = line.strip()
        if wf and stripped.startswith("requires ") and (hv := re.search(r"\) == (?P<name>hv_e[0-9]+(?:_m[0-9]+)*_(?P<state>pre|post))$", line)):
            other = "post" if hv.group("state") == "pre" else "pre"
            add("fq-block-tie", n, "the tie to the other state's scalar ghost", line[:hv.start("state")] + other)
            add("fq-block-tie", n, "the tie to a formal's own place", line[:hv.start("name")] + "hv_0" + hv.group("name")[hv.group("name").index("_", 4):])
        if wf and stripped.startswith("requires ") and (kp := re.search(r"\(\(0 <= s\) && \(s < (?P<n>[0-9]+)\)\) ==>", line)):
            add("fq-block-keep", n, "the keep fact over one slot more", line[:kp.start("n")] + str(int(kp.group("n")) + 1) + line[kp.end("n"):])
            add("fq-block-keep", n, "the keep fact from slot 1", line.replace("((0 <= s) &&", "((1 <= s) &&", 1))
        q = re.search(r"forall (?P<q>q[0-9]+): Int", line)
        if q is None:
            continue
        b = _fq_body_at(line)
        if b < 0:
            continue
        head, body = line[:b], line[b:]
        if (trig := _FQ_BLOCK_TRIGGER.search(head)) is not None:
            g = trig.group("g")
            for other in (x for x in blocks if x != g):
                add("fq-block-trigger", n, "the trigger term over another block", line[:trig.start("g")] + other + line[trig.end("g"):])
                break
            add("fq-block-trigger", n, "the trigger term over a pointer's block", line[:trig.start("g") - len("loc(")] + "loc(block_of(p_zz__97)" + line[trig.end("g"):])
            for read in re.finditer(rf"\? (?P<r>(?:loc\(member\()*loc\({re.escape(g)}, (?P<q>q[0-9]+)\)(?:, [0-9]+\), 0\))*\.[vd]_[\w$']+)", body):
                r, name = read.group("r"), read.group("q")
                for label, new in (("at another slot", r.replace(f"loc({g}, {name})", f"loc({g}, {name} + 1)", 1)),
                                   ("over a pointer's block", r.replace(f"loc({g}, {name})", f"loc(block_of(p_zz__97), {name})", 1)),
                                   *(("over another block", r.replace(g, x, 1)) for x in blocks if x != g)):
                    add("fq-block-read", n, f"a read of the body {label}", line[:b + read.start("r")] + new + line[b + read.end("r"):])
        if kw_of(line) in ("requires", "ensures") and (own := _FQ_BLOCK_TRIGGER.search(head)) is not None:
            for test in re.finditer(rf"== (?P<g>{re.escape(own.group('g'))})\) && \(0 <= offset_of\(loc\({re.escape(own.group('g'))}, q[0-9]+\)\)\)", line):
                add("fq-block-read", n, "the read's own test over another block", line[:test.start("g")] + next((x for x in blocks if x != own.group("g")), "GB_zz__97()") + line[test.end("g"):])
        for site in re.finditer(r"== (?P<g>GB_[\w$']*__[0-9]+\(\))\) && \(0 <= offset_of\((?P<slot>loc\((?:block_of\([\w$']+\)|GB_[\w$']*__[0-9]+\(\)), q[0-9]+\))\)\)\) && \(offset_of\((?P=slot)\) < (?P<n>[0-9]+)\)", line):
            add("fq-block-count", n, "a site test over one element fewer", line[:site.start("n")] + str(int(site.group("n")) - 1) + line[site.end("n"):])
            low = line[site.start():site.end()].replace("(0 <= ", "(1 <= ", 1)
            add("fq-block-count", n, "a site test from slot 1", line[:site.start()] + low + line[site.end():])
        if (idx := re.search(rf"\(\(\(-?[0-9]+\) <= (?P<q>{q.group('q')})\) && \((?P=q) <= [0-9]+\)\)", body)) is not None and _FQ_BLOCK_TRIGGER.search(head) is not None:
            g = _FQ_BLOCK_TRIGGER.search(head).group("g")
            spelled = body[idx.start():idx.end()].replace(f" {idx.group('q')})", f" ({idx.group('q')} - offset_of({g})))").replace(f"({idx.group('q')} <=", f"(({idx.group('q')} - offset_of({g})) <=")
            add("fq-block-index", n, "the range of the bound variable spelled as a pointer's index", head + body[:idx.start()] + spelled + body[idx.end():])
        if wf and stripped.startswith("assert "):
            test = re.search(r"\(\(\(block_of\((?P<slot>loc\((?:block_of\([\w$']+\)|GB_[\w$']*__[0-9]+\(\)), q[0-9]+\))\) == (?P<g>GB_[\w$']*__[0-9]+\(\))\) && "
                             r"\(0 <= offset_of\((?P=slot)\)\)\) && \(offset_of\((?P=slot)\) < [0-9]+\)\)", line)
            if test is not None and _FQ_BLOCK_GHOST.search(head) is not None:
                add("fq-block-frame", n, "a framing test without its interval", line[:test.start()] + f"(block_of({test.group('slot')}) == {test.group('g')})" + line[test.end():])
                add("fq-block-frame", n, "a framing test without its block", line[:test.start()] + f"(0 <= offset_of({test.group('slot')}))" + line[test.end():])
    names = sorted({m.group() for line in lines for m in _FQ_BLOCK_GHOST.finditer(line)})
    for name in names[:2]:
        m = _FQ_BLOCK_GHOST.fullmatch(name)
        others = [x[:-2] for x in blocks if x[:-2] != m.group("g")] + ["GB_zz__97"]
        for cls_new in others[:1]:
            new = name.replace(m.group("g"), cls_new)
            edits = _fq_renamed(lines, name, new)
            if "fq-block-ghost" in classes and edits and new not in names:
                out.append(Mutant("fq-block-ghost", min(edits), f"{name}: the ghost function renamed to `{new}`", edits=edits))
    if "fq-block-fact-c" in classes:
        heads = [i for i, t in enumerate(lines, start=1) if t.startswith("method ") and "__wf(" in t]
        for name in (x for x in names if x.endswith("_pre")):
            g = _FQ_BLOCK_GHOST.fullmatch(name).group("g")
            other = next((x[:-2] for x in blocks if x[:-2] != g), None)
            declared_at = next((i for i, t in enumerate(lines, start=1) if t.lstrip().startswith(f"function {name}(")), None)
            at = None if not heads else next((i for i in range(heads[0], len(lines) + 1) if lines[i - 1].lstrip().startswith("requires forall s: Int")), None)
            if other is None or declared_at is None or at is None:
                continue
            twin = name.replace(g, other)
            inserts = [] if twin in names else [(declared_at, lines[declared_at - 1].replace(name, twin), declared_at)]
            inserts.append((at, f"  requires {g}() == {other}() ==> forall s: Int :: {{ {name}(s) }} {{ {twin}(s) }} {name}(s) == {twin}(s)", at))
            out.append(Mutant("fq-block-fact-c", at, f"{name}: a fact between two blocks", inserts=inserts))
            break
    return out


_FQ_MEMBER_TRIGGER = re.compile(r"\{ (?=loc\(member\()")


def _fq_member_blocks(line: str) -> list[tuple[str, str]]:
    """(block, binder) of each trigger set of `line` over a member array's slot `loc(member(C, k), q)`."""
    out = []
    for m in _FQ_MEMBER_TRIGGER.finditer(line):
        end = _fq_close(line, m.end() + 3)
        term = line[m.end() + 4:end]
        block, comma, binder = term.rpartition(", ")
        if comma and re.fullmatch(r"q[0-9]+", binder):
            out.append((block, binder))
    return out


def _fq_block_other(block: str, blocks: list[str]) -> list[str]:
    """Other member blocks: the last member step changed (`p->a` for `p->b`, member 0 for member 1), and another block of the file."""
    head, _, k = block.rpartition(", ")
    return [f"{head}, {int(k[:-1]) + 1})"] + [b for b in blocks if b != block][:1]


def _fq_member_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Record 0082 items 6 and 10 (Part F2): a quantifier over a member array, its slot `loc(member(C, k), q)`: a read, a trigger or a test at another array, a site test over part of the array, the
    bound changed, the antecedent's index spelled as a pointer's, a framing test widened or dropped, a ghost renamed to another root path's, a row dropped."""
    out: list[Mutant] = []
    meth = ""
    blocks: list[str] = []
    for line in lines:
        for block, _q in _fq_member_blocks(line):
            if block not in blocks:
                blocks.append(block)

    def add(cls: str, n: int, desc: str, new: str) -> None:
        if cls in classes and new != lines[n - 1]:
            out.append(Mutant(cls, n, f"{meth}: {desc}", edits={n: new}))

    invariant_lines = {n for n, t in enumerate(lines, start=1) if t.lstrip().startswith("invariant ")}
    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth = h.group("name")
            continue
        wf = meth.endswith("__wf")
        stripped = line.strip()
        own = _fq_member_blocks(line)
        b = _fq_body_at(line) if own else -1
        if b < 0:
            continue
        block, q = own[0]
        slot = f"loc({block}, {q})"
        head, body = line[:b], line[b:]
        trigger = f"{{ {slot} }}"
        for other in _fq_block_other(block, blocks):
            add("fq-block-trigger", n, "the trigger term over another member array", line.replace(trigger, f"{{ loc({other}, {q}) }}", 1))
        add("fq-block-trigger", n, "the trigger term over a pointer's block", line.replace(trigger, f"{{ loc(block_of(p_zz__97), {q}) }}", 1))
        for read in re.finditer(rf"\? {re.escape(slot)}\.(?P<f>[vd]_[\w$']+)", body):
            start = read.start() + 2
            for label, new in (("at another slot", f"loc({block}, {q} + 1)"), ("over a pointer's block", f"loc(block_of(p_zz__97), {q})"),
                               *(("over another member array", f"loc({other}, {q})") for other in _fq_block_other(block, blocks))):
                add("fq-block-read", n, f"a read of the body {label}", head + body[:start] + new + body[start + len(slot):])
        for test in re.finditer(rf"\(block_of\({re.escape(slot)}\) == block_of\((?P<base>loc\((?:member\()(?:[^?]*?)\)|t__[0-9]+)\)\)(?= && )", line):
            base = test.group("base")
            if base == f"loc({block}, 0)":
                add("fq-block-read", n, "the read's own test over another member array", line[:test.start("base")] + f"loc({_fq_block_other(block, blocks)[0]}, 0)" + line[test.end("base"):])
        # (a test against a member array's block or its first slot; a pointer's range in the same chain is another block's, read after the array's own test)
        for site in re.finditer(rf"offset_of\((?P<slot>{re.escape(slot)})\) < (?:\(offset_of\((?:loc\(member\([^?]*?|t__[0-9]+)\) \+ (?P<a>[0-9]+)\)|(?P<b>[0-9]+))\)", line):
            g = "a" if site.group("a") is not None else "b"
            count = int(site.group(g))
            add("fq-block-count", n, "a site test over one element fewer", line[:site.start(g)] + str(count - 1) + line[site.end(g):])
            add("fq-block-count", n, "a site test over one element more", line[:site.start(g)] + str(count + 1) + line[site.end(g):])
        for low in re.finditer(rf"\(0 <= offset_of\({re.escape(slot)}\)\)", line):
            add("fq-block-count", n, "a site test from slot 1", line[:low.start()] + f"(1 <= offset_of({slot}))" + line[low.end():])
        for low in re.finditer(rf"\(offset_of\((?P<base>loc\(member\([^?]*?|t__[0-9]+)\) <= offset_of\({re.escape(slot)}\)\)", line):
            add("fq-block-count", n, "a site test from the second slot", line[:low.start()] + f"((offset_of({low.group('base')}) + 1) <= offset_of({slot}))" + line[low.end():])
        for bound in re.finditer(rf"!\(\({q} < 0\) \|\| \((?P<x>[0-9]+) <= {q}\)\)", line):
            count = int(bound.group("x"))
            add("fq-block-count", n, "a bound one more", line[:bound.start("x")] + str(count + 1) + line[bound.end("x"):])
            add("fq-block-count", n, "a bound one fewer", line[:bound.start("x")] + str(count - 1) + line[bound.end("x"):])
        for bound in re.finditer(rf"\(len\((?P<x>member\((?:[^?]*?)\))\) <= {q}\)", line):
            add("fq-block-count", n, "the bound of another member array", line[:bound.start("x")] + _fq_block_other(block, blocks)[0] + line[bound.end("x"):])
        # (a `check`'s `wildcard` row reads its range and no more of its index, as a pointer's does)
        if (idx := re.search(rf"\(\(\(-?[0-9]+\) <= (?P<q>{q})\) && \((?P=q) <= [0-9]+\)\)", body)) is not None and "wildcard" not in line:
            spelled = body[idx.start():idx.end()].replace(f" {q})", f" ({q} - offset_of(loc({block}, 0))))", 1).replace(f"({q} <=", f"(({q} - offset_of(loc({block}, 0))) <=", 1)
            add("fq-block-index", n, "the range of the bound variable spelled as a pointer's index", head + body[:idx.start()] + spelled + body[idx.end():])
        if wf and stripped.startswith("assert "):
            for test in re.finditer(rf"\(\(\(block_of\({re.escape(slot)}\) == block_of\((?P<base>loc\(member\([^?]*?\), 0\))\)\) && \(offset_of\((?P=base)\) <= offset_of\({re.escape(slot)}\)\)\) && "
                                    rf"\(offset_of\({re.escape(slot)}\) < \(offset_of\((?P=base)\) \+ [0-9]+\)\)\)", line):
                add("fq-block-frame", n, "a framing test without its interval", line[:test.start()] + f"(block_of({slot}) == block_of({test.group('base')}))" + line[test.end():])
                add("fq-block-frame", n, "a framing test without its block", line[:test.start()] + f"(0 <= offset_of({slot}))" + line[test.end():])
            for cell in re.finditer(rf"\((?P<cell>loc\(member\((?:[^=?|&]*?)\), [0-9]+\)) == {re.escape(slot)}\)", line):
                add("fq-block-frame", n, "a framing test of a cell that nothing holds", line[:cell.start("cell")] + "loc(member(p_zz__97, 0), 0)" + line[cell.end("cell"):])
        if n in invariant_lines and "forall" in line:
            # (not an application's obligation over `0 <= q < N`, whose presence no rule asks)
            if re.search(rf"==> \(!\(\({q} < 0\) \|\| \([0-9]+ <= {q}\)\)\)\)?$", line) and f"&& ((0 <= {q}) && ({q} <" not in line and "fq-block-frame" in classes:
                out.append(Mutant("fq-block-frame", n, f"{meth}: a bound line dropped", drops={n}))
            if re.search(rf"\.d_[\w$']+(?: : false\))*\)?$", line.rstrip(")")) and "?" in line and "fq-block-frame" in classes:
                out.append(Mutant("fq-block-frame", n, f"{meth}: a flag line dropped", drops={n}))
        # (a framing row of a loop's run: its consequent tests the slot and reads nothing; a call's or a return's row, whose presence no rule asks, reads it)
        if stripped.startswith("assert ") and not wf and "forall" in line and "block_of(" in (cons := line[line.rfind("==> "):]) and ".v_" not in cons and ".d_" not in cons and "acc(" not in cons and "fq-block-frame" in classes:
            out.append(Mutant("fq-block-frame", n, f"{meth}: a framing row of a run dropped", drops={n}))
    names = sorted({m.group() for line in lines for m in _FQ_MEMBER_GHOST.finditer(line)})
    for name in names[:2]:
        m = _FQ_MEMBER_GHOST.fullmatch(name)
        steps = m.group("steps").split("_r")[1:]
        for new in (f"{m.group('stem')}_r{int(steps[0]) + 1}{''.join('_r' + s for s in steps[1:])}_{m.group('state')}", re.sub(r"__[0-9]+(?=(?:_r[0-9]+)+_(?:pre|post)$)", "__97", name)):
            edits = _fq_renamed(lines, name, new)
            if "fq-block-ghost" in classes and edits and new not in names:
                out.append(Mutant("fq-block-ghost", min(edits), f"{name}: the ghost function renamed to `{new}`", edits=edits))
    if "fq-block-fact-c" in classes and len({_FQ_MEMBER_GHOST.fullmatch(x).group("steps") for x in names}) > 1:
        pre = [x for x in names if x.endswith("_pre")]
        heads = [i for i, t in enumerate(lines, start=1) if t.startswith("method ") and "__wf(" in t]
        at = None if not heads else next((i for i in range(heads[0], len(lines) + 1) if lines[i - 1].lstrip().startswith("requires forall s: Int")), None)
        if len(pre) > 1 and at is not None:
            out.append(Mutant("fq-block-fact-c", at, f"{pre[0]}: a fact between two member arrays", inserts=[(at, f"  requires forall s: Int :: {{ {pre[0]}(s) }} {{ {pre[1]}(s) }} {pre[0]}(s) == {pre[1]}(s)", at)]))
    return out


def _fq_wf_rows_dropped(lines: list[str], classes: frozenset[str], ghost: "re.Pattern[str]") -> list[Mutant]:
    """Every framing row of one ghost function of a block root (a global or a member array, `ghost`) dropped from its `f__wf` method."""
    out: list[Mutant] = []
    meth, rows = "", {}
    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth = h.group("name")
        elif meth.endswith("__wf") and line.lstrip().startswith("assert ") and "forall q" in line:
            for name in {m.group() for m in ghost.finditer(line[line.rfind("forall q"):].split("}")[0])}:
                rows.setdefault((meth, name), set()).add(n)
    for (meth, name), group in sorted(rows.items()):
        if "fq-block-frame" in classes:
            out.append(Mutant("fq-block-frame", min(group), f"{meth}: every framing row of `{name}` dropped", drops=group))
    return out


def _fq_close(text: str, start: int) -> int:
    """The index of the `)` matching the `(` at `start`, or -1."""
    depth = 0
    for i in range(start, len(text)):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        if depth == 0:
            return i
    return -1


def _fq_old_mutants(lines: list[str], add: "Callable") -> None:
    """Record 0082 item 9 (Part A2): the reads under `old(..)` of a member in a loop's invariant, and the framing rows they stand on: an `old` dropped or added on a value or a flag, the tests or the
    dummy of the read under it changed, one of two tests dropped, the old flag line dropped, every copy of a framing row of a run dropped."""
    meth = ""
    head = 1
    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth, head = h.group("name"), n
            continue
        if meth.endswith("__wf") or "forall q" not in line:
            continue
        stripped = line.strip()
        if stripped.startswith("assert ") and " ==> (((block_of(" in line.replace("((((block_of(", "(((block_of(") and n > 1 and lines[n - 2].strip() == stripped:
            # two identical rows of one run (the current read's and the read's under `old`): all of them gone
            group = {n - 1, n}
            if not (n < len(lines) and lines[n].strip() == stripped):
                add("fq-leaf-old", n, f"{meth}: every copy of a framing row of a run dropped", drops=group)
            continue
        if not stripped.startswith("invariant "):
            continue
        cut = line.rfind("forall q")
        # a clause stands again as the prior of later lines: every copy of its quantifier in the method is changed with it, or an older rule (the prior names no earlier clause) refuses the mutant
        quantifier_end = _fq_close(line, cut - 1) if line[cut - 1:cut] == "(" else len(line)
        stop = next((m for m in range(n + 1, len(lines) + 1) if _FQ_HEAD.match(lines[m - 1])), len(lines) + 1)

        def everywhere(changed: str, at: int = n, old_line: str = line, start: int = cut, end: int = quantifier_end) -> dict[int, str]:
            old_text = old_line[start:end]
            new_text = changed[start:end + len(changed) - len(old_line)]
            edits = {at: changed}
            for m in range(head, stop):
                if m != at and old_text and old_text in lines[m - 1]:
                    edits[m] = lines[m - 1].replace(old_text, new_text)
            return edits

        spans: list[tuple[int, int, str]] = []  # (the `old(`, its `)`, the term read under it)
        for m in re.finditer(r"(?<![\w$'])old\(", line[cut:]):
            at = cut + m.start()
            close = _fq_close(line, at + 3)
            term = None if close < 0 else _FQ_LOOP_TERM.search(line[at:close])
            if term is not None:
                spans.append((at, close, term.group(0)))
        twin = sum(1 for other in lines if other.strip() == stripped) > 1
        read_old = [t for _a, _c, t in spans]
        for at, close, term in spans:
            inner = line[at + 4:close]
            outer_flag = line[:at].rstrip().endswith("==>")
            if read_old.count(term) == 1 and not (twin and outer_flag):
                add("fq-leaf-old", n, f"{meth}: an `old` dropped from a read", everywhere(line[:at] + line[at + 3:]))

            def put(new: str, what: str, at: int = at, close: int = close) -> None:
                add("fq-leaf-old", n, f"{meth}: {what}", everywhere(line[:at + 4] + new + line[close:]))
            if "<= offset_of(loc(" in inner:
                put(inner.replace("<= offset_of(loc(", "< offset_of(loc(", 1), "the lower end of a test under `old` moved")
            if (base := re.search(r"== block_of\((?P<p>[\w$']+)\)\)", inner)) is not None:
                put(inner.replace(base.group(0), "== block_of(p_zz__97))", 1), "a test under `old` against another object")
            if inner.endswith(" : 0"):
                put(inner[:-1] + "1", "the dummy of a read under `old` changed")
            elif inner.endswith(" : false"):
                put(inner[:-5] + "true", "the dummy of a read under `old` changed")
            depth = 0
            for i, ch in enumerate(inner):
                depth += {"(": 1, ")": -1}.get(ch, 0)
                if depth == 0 and inner.startswith(" : (", i + 1):
                    deeper = i + 4
                    end = _fq_close(inner, deeper)
                    if end >= 0 and " ? " in inner[deeper:end]:
                        dummy = "false" if inner[:end].endswith("false") else "0"
                        put(inner[:deeper] + dummy + inner[end + 1:], "one of the tests under `old` dropped")
                    break
        # an `old` added: a flag line of the current state read at the entry
        if (flag := re.search(r" ==> (?P<body>\(\(.* \? loc\(member\(.*\.d_[\w$']+ : false\))\)$", line)) is not None and "old(" not in line[flag.start():] and not twin:
            add("fq-leaf-old", n, f"{meth}: an `old` put around a flag line's read", everywhere(line[:flag.start("body")] + "old" + line[flag.start("body"):]))


def _fq_step(chain: str, other: int) -> str | None:
    """`chain` with the last member number (the leaf's) replaced by `other`, or None if it is `other` already."""
    found = list(re.finditer(r", (?P<k>0|[1-9][0-9]*)\), 0\)", chain))
    if not found or int(found[-1].group("k")) == other:
        return None
    m = found[-1]
    return chain[:m.start("k")] + str(other) + chain[m.end("k"):]


def _fq_renamed(lines: list[str], name: str, new: str) -> dict[int, str]:
    word = re.compile(rf"(?<![\w$']){re.escape(name)}(?![\w$'])")
    return {i + 1: word.sub(new, t) for i, t in enumerate(lines) if word.search(t)}


_FQ_SLOT = r"loc\(block_of\((?P<x>[\w$']+)\), (?P<q>q[0-9]+)\)"
_FQ_FRAME_BLOCK = re.compile(r"\(block_of\((?P<slot>loc\(block_of\([\w$']+\), q[0-9]+\))\) == (?P<base>block_of\((?:loc\(GB_[\w$']+\(\), 0\)|[\w$']+)\)|GB_[\w$']+\(\))\)")


def fq_leaf_frame_mutants(lines: list[str], classes: frozenset[str], map_text: str | None = None) -> list[Mutant]:
    """The classes `fq-leaf-frame-*` and `fq-leaf-wf-witness` (record 0082 items 3, 4 and 11 (3) and (5)): in a framing row of a leaf class (a consequent over the element slot) one test weakened (the
    block test dropped or turned round, an interval end dropped or widened), the site moved to an object that holds no atom, the row's own leaf's trigger set printed second behind a guard that reads
    the other; the `false` of an unframed read's row (map entry `permission`), with or without a prior, turned into a spelling of true; and the type witness of an `f__wf` head changed."""
    out: list[Mutant] = []
    permission = {int(f[0]) for raw in (map_text or "").split("\n") if len(f := raw.split("\t")) > 2 and f[0].isdigit() and f[2] == "permission"}

    def add(cls: str, n: int, desc: str, edits: dict[int, str]) -> None:
        if cls in classes and edits and any(lines[i - 1] != new for i, new in edits.items()):
            out.append(Mutant(cls, n, desc, edits=edits))

    meth = ""
    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth = h.group("name")
            # (the witness of a head with no leaf table types no leaf rule)
            if meth.endswith("__wf") and "cerastes:struct-types" in line and "cerastes:struct-leaves" in line and (w := re.search(r"(?<==)struct_[0-9]+_[A-Za-z0-9_]+(?=\s*$)", line)) is not None:
                add("fq-leaf-wf-witness", n, f"{meth}: the last type of the witness changed", {n: line[:w.start()] + "struct_97_Zz" + line[w.end():]})
            continue
        if not meth.endswith("__wf") or not line.lstrip().startswith("assert ") or not re.search(r"hvq_[\w$']+_m[0-9]+_(?:pre|post)\(q[0-9]+\)", line):
            continue
        at = line.rfind(" ==> ")
        head, tail = line[:at], line[at:]
        if n in permission and tail in (" ==> false", " ==> false)"):
            for new in ("(0 == 0)", "(q0 == q0)"):
                add("fq-leaf-frame-test", n, f"{meth}: the `false` of an unframed read turned into a spelling of true", {n: head + tail.replace("false", new)})
        first = _FQ_FRAME_BLOCK.search(tail)
        if first is None:
            continue
        slot, base = first.group("slot"), first.group("base")

        def cut(old: str, new: str, cls: str, desc: str) -> None:
            if old in tail:
                add(cls, n, f"{meth}: {desc}", {n: head + tail.replace(old, new, 1)})

        cut(first.group(0), "(0 <= len(block_of(" + slot + ")))", "fq-leaf-frame-test", "the block test of a disjunct turned into another spelling of true")
        cut(first.group(0), f"({base} == block_of({slot}))", "fq-leaf-frame-test", "the sides of a block test swapped")
        cut(first.group(0), f"(block_of({slot}) == block_of({slot}))", "fq-leaf-frame-test", "the slot against its own block")
        offset = re.search(rf"\(offset_of\({re.escape(slot)}\) == offset_of\((?:loc\(GB_[\w$']+\(\), 0\)|[\w$']+)\)\)", tail)
        if offset is not None:
            cut(offset.group(0), f"(offset_of({slot}) == offset_of({slot}))", "fq-leaf-frame-test", "the offset test of a cell against itself")
        upper = re.search(rf"offset_of\({re.escape(slot)}\) < \(", tail)
        if upper is not None:
            cut(upper.group(0), f"offset_of({slot}) < 1 + (", "fq-leaf-frame-test", "a longer interval")
        lower = re.search(rf"\((?:offset_of\([\w$']+\)|\(offset_of\([\w$']+\) \+ [^()]+\)|0) <= offset_of\({re.escape(slot)}\)\)", tail)
        if lower is not None:
            cut(lower.group(0), "(0 <= 0)", "fq-leaf-frame-test", "the lower end of an interval dropped")
        # the site moved to an object that no atom of the method holds
        for old, new in ((base, "block_of(p_zz__97)"),):
            add("fq-leaf-frame-site", n, f"{meth}: a site moved to an object that holds no atom", {n: head + tail.replace(f"== {base})", f"== {new})", 1)})
        if (hv := re.search(r"block_of\((?P<g>hv_[\w$']+?)(?P<k>(?:_m[0-9]+)+)_(?P<st>pre|post)\)", tail)) is not None:
            moved = f"{hv.group('g')}_m97_{hv.group('st')}"
            add("fq-leaf-frame-site", n, f"{meth}: a site moved to another load", {n: head + tail.replace(f"{hv.group('g')}{hv.group('k')}_{hv.group('st')}", moved)})
        # the own leaf's set printed second: only where the antecedent reads the second set's ghost, so that the first leaf is the one not read
        sets = list(_FQ_TRIGGER_SET.finditer(head))
        sets = [x for x in sets if x.start() > head.find("==> (forall q")]
        if len(sets) == 2:
            terms = [x.group("terms").strip() for x in sets]
            body = head[sets[1].end():]
            if terms[1] in body and terms[0] not in body:
                add("fq-leaf-frame-order", n, f"{meth}: the framed leaf's trigger set printed second", {n: head[:sets[0].start()] + "{ " + terms[1] + " } { " + terms[0] + " }" + head[sets[1].end():] + tail})
    return out


_FQ_LOOP_SLOT_TEST = re.compile(r"block_of\((?P<slot>loc\(block_of\((?P<x>[\w$']+)\), (?P<q>q[0-9]+)\))\) == (?P<base>block_of\([\w$']+\))")
_FQ_LOOP_TERM = re.compile(r"loc\(member\(loc\(block_of\([\w$']+\), q[0-9]+\), [0-9]+\), 0\)")
_FQ_FLAG_READ = re.compile(rf"(?P<term>{_FQ_LOOP_TERM.pattern})\.d_(?P<t>[\w$']+)(?P<tail>(?: : false)?\)*)\s*(?://.*)?$")


def fq_leaf_row_mutants(lines: list[str], classes: frozenset[str], map_text: str | None = None) -> list[Mutant]:
    """The classes of Part F1b (record 0082 items 2, 4 and 11 (5)), over the rows of a loop and of a `check` that speak of a member of the element: in a framing row one test weakened, moved or its row
    dropped; the flag line or row dropped, moved to a sibling leaf or its test changed; the bound line dropped; a `check`'s flag row narrowed by a read; the row that reports an unframed read dropped or made vacuous."""
    out: list[Mutant] = []
    checks = {int(f[0]) for raw in (map_text or "").split("\n") if len(f := raw.split("\t")) > 6 and f[0].isdigit() and f[2] == "check" and f[6] == "this `check` may not hold"}

    def add(cls: str, n: int, desc: str, edits: dict[int, str] | None = None, drops: set[int] | None = None) -> None:
        if cls not in classes:
            return
        if edits and any(lines[i - 1] != new for i, new in edits.items()) or drops:
            out.append(Mutant(cls, n, desc, edits=edits or {}, drops=drops or set()))

    group: dict[int, int] = {}  # line -> the fact row of its `check`: a group ends at the fact row before it
    for fact in sorted(checks):
        n = fact
        while n > 0 and (n == fact or n not in checks) and re.match(r"^\s*(?:assert\b|[\w$']+ := perm\()", lines[n - 1]):
            group[n] = fact
            n -= 1

    def twins(n: int) -> list[int]:
        return [i for i, other in enumerate(lines, start=1) if other.strip() == lines[n - 1].strip()]

    def asked_over(line: str) -> str:
        return line[line.rfind("} ") + 2:line.rfind(" ==> ")]

    # (the lines of a read of an element the loop does not hold: a flag line under the literal `false` says nothing, and a bound line over what a row `==> false` reports cannot fail alone)
    unheld = {asked_over(other) for other in lines if other.lstrip().startswith("assert ") and other.rstrip().endswith(("==> false", "==> false)"))}

    def stands_for(n: int) -> bool:
        """Whether another line of the loop has the first trigger set and the consequent of line `n`: the same leaf's row under other conditions."""
        def key(line: str) -> tuple[str, str]:
            return line[line.find(":: {"):line.find("}")], line[line.rfind(" ==> "):].rstrip(")")

        return any(i != n and other.lstrip().startswith("invariant ") and key(other) == key(lines[n - 1]) for i, other in enumerate(lines, start=1))

    def narrowed(cls: str, n: int, what: str, term: str) -> None:
        """One more conjunct that hides elements in the antecedent of a row of `term`'s read: a test of the element slot, a condition on the array's length."""
        line, at = lines[n - 1], lines[n - 1].rfind(" ==> ")
        if at > 0 and (m := re.search(r"loc\(block_of\((?P<x>[\w$']+)\), (?P<q>q[0-9]+)\)", term)) is not None:
            x, q = m.group("x"), m.group("q")
            add(cls, n, f"{meth}: {what} narrowed by a test of the slot", {n: f"{line[:at - 1]} && (offset_of(loc(block_of({x}), {q})) < 0)){line[at:]}"})
            add(cls, n, f"{meth}: {what} narrowed by the array's length", {n: f"{line[:at - 1]} && (len(block_of({x})) <= 0)){line[at:]}"})
    # every flag and bound line of one clause gone together: the rows of another clause's read of the member stay
    clauses = {int(f[0]) for raw in (map_text or "").split("\n") if len(f := raw.split("\t")) > 6 and f[0].isdigit() and f[2] == "invariant-entry"}
    for clause in sorted(clauses):
        own_lines, n = set(), clause - 1
        while n > 0 and n not in clauses and lines[n - 1].lstrip().startswith("invariant "):
            if "forall q" in lines[n - 1] and (_FQ_FLAG_READ.search(lines[n - 1]) is not None or re.search(r"==> \(?!\(\(q[0-9]+ < 0\) \|\| \(len\(block_of\([\w$']+\)\) <= q[0-9]+\)\)\)+\s*(?://.*)?$", lines[n - 1])):
                own_lines.add(n)
            n -= 1
        if own_lines and "forall q" in lines[clause - 1]:
            add("fq-leaf-loop-flag", clause, "every flag and bound line of one clause dropped", drops=own_lines)

    _fq_old_mutants(lines, add)

    meth = ""
    for n, line in enumerate(lines, start=1):
        if (h := _FQ_HEAD.match(line)) is not None:
            meth = h.group("name")
            continue
        word = line.lstrip().split(" ", 1)[0]
        if meth.endswith("__wf") or word not in ("assert", "invariant") or "forall q" not in line or _FQ_LOOP_TERM.search(line) is None:
            continue
        flag = _FQ_FLAG_READ.search(line)
        if n in group:
            if flag is not None:
                if sum(1 for i in twins(n) if group.get(i) == group[n]) == 1:
                    add("fq-leaf-check-flag", n, f"{meth}: a `check`'s flag row dropped", drops={n})
                narrowed("fq-leaf-check-reach", n, "a `check`'s flag row", flag.group("term"))
                step = _fq_step(flag.group("term"), 97)
                if step is not None:
                    add("fq-leaf-check-flag", n, f"{meth}: a `check`'s flag row at another leaf", {n: line[:flag.start("term")] + step + line[flag.end("term"):]})
                at = line.rfind(") ==> ")
                if at > 0:
                    add("fq-leaf-check-reach", n, f"{meth}: a `check`'s flag row narrowed by a read of the element", {n: f"{line[:at]} && {flag.group('term')}.v_int > 0{line[at:]}"})
                    add("fq-leaf-check-reach", n, f"{meth}: a `check`'s flag row narrowed by a condition on the index", {n: f"{line[:at]} && (q0 > 0){line[at:]}"})
            continue
        if word == "assert":
            if line.rstrip().split(" //")[0].endswith(("==> false", "==> false)")):
                # (a row whose own antecedent holds the dummy of an earlier read says nothing: dropping it changes nothing)
                if "&& false" not in line:
                    add("fq-leaf-cover", n, f"{meth}: the row that reports an unframed read dropped", drops={n})
                    at = line.rfind(" ==> false")
                    add("fq-leaf-cover", n, f"{meth}: the row that reports an unframed read made true of every element", {n: line[:at] + " && false" + line[at:]})
                continue
            tail = line[line.rfind(" ==> "):]
            first = _FQ_LOOP_SLOT_TEST.search(tail)
            # (a consequent that reads a member is a clause restated, no framing row: a test changed in a value's membership is a listed limit)
            if first is None or ".v_" in tail:
                continue
            head = line[:len(line) - len(tail)]
            slot, base = first.group("slot"), first.group("base")
            add("fq-leaf-loop-test", n, f"{meth}: the block test of a loop's framing row turned into another spelling of true", {n: head + tail.replace(first.group(0), f"block_of({slot}) == block_of({slot})", 1)})
            add("fq-leaf-loop-test", n, f"{meth}: a loop's framing row tests an object that holds no place", {n: head + tail.replace(first.group(0), f"block_of({slot}) == block_of(p_zz__97)", 1)})
            if (lower := re.search(rf"\((?:offset_of\([\w$']+\)|0) <= offset_of\({re.escape(slot)}\)\)", tail)) is not None:
                add("fq-leaf-loop-test", n, f"{meth}: the lower end of a loop's framing test dropped", {n: head + tail.replace(lower.group(0), "(0 <= 0)", 1)})
            if (upper := re.search(rf"offset_of\({re.escape(slot)}\) < ", tail)) is not None:
                add("fq-leaf-loop-test", n, f"{meth}: the upper end of a loop's framing test widened", {n: head + tail.replace(upper.group(0), f"offset_of({slot}) < 1 + ", 1)})
            narrowed("fq-leaf-loop-row", n, "a loop's framing row", _FQ_LOOP_TERM.search(head).group(0))
            # (two reads alike write two identical rows each way, and one of them dropped leaves the other: one read has two, the entry's and the end's)
            if len(twins(n)) <= 2:
                add("fq-leaf-loop-row", n, f"{meth}: a loop's framing row dropped", drops={n})
            continue
        if flag is not None:
            narrowed("fq-leaf-loop-flag", n, "a loop's flag line", flag.group("term"))
            # (of two identical flag lines, one dropped leaves the other; of two over different conditions, neither)
            if len(twins(n)) == 1 and not (re.search(r"&& false\)*$", asked_over(line)) is not None and stands_for(n)):
                add("fq-leaf-loop-flag", n, f"{meth}: a loop's flag line dropped", drops={n})
            if (step := _fq_step(flag.group("term"), 97)) is not None:
                add("fq-leaf-loop-flag", n, f"{meth}: a loop's flag line at another leaf", {n: line[:flag.start("term")] + step + line[flag.end("term"):]})
            at = line.rfind(" ==> ")
            add("fq-leaf-loop-flag", n, f"{meth}: a loop's flag line narrowed by a condition on the index", {n: f"{line[:at - 1]} && (q0 > 0)){line[at:]}"})
            # the whole framing test taken out (a named array's flag line guarded by its bound alone): the last group of the antecedent that opens at a slot test
            if (a := line[:at].rfind("(((block_of(loc(block_of(")) >= 0:
                depth = 0
                for end in range(a, at):
                    depth += (line[end] == "(") - (line[end] == ")")
                    if depth == 0:
                        add("fq-leaf-loop-flag", n, f"{meth}: the framing test taken out of a loop's flag line", {n: line[:a] + "(q0 == q0)" + line[end + 1:]})
                        break
            # (the framing test is the antecedent's last: an earlier one is a value's membership)
            if tests := list(_FQ_LOOP_SLOT_TEST.finditer(line[:at])):
                test = tests[-1]
                add("fq-leaf-loop-flag", n, f"{meth}: the test of a loop's flag line moved to another object", {n: line[:test.start("base")] + "block_of(p_zz__97)" + line[test.end("base"):]})
        elif re.search(r"==> \(?!\(\(q[0-9]+ < 0\) \|\| \(len\(block_of\([\w$']+\)\) <= q[0-9]+\)\)\)+\s*(?://.*)?$", line):
            if len(twins(n)) == 1 and not (asked_over(line) in unheld and stands_for(n)):
                add("fq-leaf-loop-bound", n, f"{meth}: a loop's bound line dropped", drops={n})
            if (term := _FQ_LOOP_TERM.search(line)) is not None:
                narrowed("fq-leaf-loop-bound", n, "a loop's bound line", term.group(0))
            at = line.rfind(" ==> ")
            add("fq-leaf-loop-bound", n, f"{meth}: a loop's bound line narrowed by a condition on the index", {n: f"{line[:at - 1]} && (q0 > 0)){line[at:]}"})
    return out


def fq_leaf_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The classes `fq-leaf-*` (record 0082 items 3, 5 and 11 (3)): one change of a leaf under a binder, of the trigger sets that spell the leaves, of a leaf ghost, a fact over it or of the leaf table."""
    out: list[Mutant] = []
    heads = [(i + 1, m.group("name")) for i, t in enumerate(lines) if (m := _FQ_HEAD.match(t))]

    def add(cls: str, n: int, desc: str, edits: dict[int, str]) -> None:
        if cls in classes and edits and any(lines[i - 1] != new for i, new in edits.items()):
            out.append(Mutant(cls, n, desc, edits=edits))

    for k, (head, meth) in enumerate(heads):
        stop = heads[k + 1][0] if k + 1 < len(heads) else len(lines) + 1
        wf = meth.endswith("__wf")
        for n in range(head, stop):
            line = lines[n - 1]
            b = _fq_body_at(line)
            if b < 0 or line.lstrip().startswith(("//", "function ")):
                continue
            kw = line.split()[0]
            leaves = list(_FQ_LEAF.finditer(line, b))
            sets = list(_FQ_TRIGGER_SET.finditer(line, 0, b))
            if leaves:
                first = leaves[0]
                # (a read of another leaf of the class is a trigger term of the clause: the lint refuses it only where the leaf it was taken from is then read by no field)
                reads = [m for m in leaves if re.match(r"\.[vd]_", line[m.end():])]
                if reads and kw in ("requires", "ensures"):
                    m = reads[0]
                    others = [x for x in {int(s) for s in re.findall(r", ([0-9]+)\), 0\)", line)} if x != int(re.findall(r", ([0-9]+)\), 0\)", m.group(0))[-1])]
                    if sum(1 for r in reads if r.group(0) == m.group(0)) == 1:
                        for other in sorted(others)[:1]:
                            if (new := _fq_step(m.group(0), other)) is not None:
                                add("fq-leaf-read", n, f"{meth}: a read of a leaf at another leaf", {n: line[:m.start()] + new + line[m.end():]})
                    add("fq-leaf-read", n, f"{meth}: a read of a leaf that no member number names", {n: line[:m.start()] + _fq_step(m.group(0), 97) + line[m.end():]})
                    field = re.match(r"\.(?P<f>[vd])_(?P<t>[\w$']+)", line[m.end():])
                    wrong = "uint" if field.group("t") != "uint" else "int"
                    add("fq-leaf-field", n, f"{meth}: a leaf read at another cell field", {n: line[:m.end()] + f".{field.group('f')}_{wrong}" + line[m.end() + field.end():]})
                add("fq-leaf-binder-member", n, f"{meth}: the binder as a member number of a leaf receiver", {n: line[:first.start()] + re.sub(r", [0-9]+\), 0\)$", f", {first.group('q')}), 0)", first.group(0)) + line[first.end():]})
            if sets and any(_FQ_LEAF.search(s.group("terms")) for s in sets):
                t = next((m for s in sets for m in _FQ_LEAF.finditer(s.group("terms"))), None)
                at = line.index(t.group(0))
                add("fq-leaf-trigger", n, f"{meth}: a trigger term at another leaf", {n: line[:at] + (_fq_step(t.group(0), 97) or t.group(0)) + line[at + len(t.group(0)):]})
                if len(sets) >= 2:
                    add("fq-leaf-set-dropped", n, f"{meth}: a trigger set dropped", {n: line[:sets[-1].start()] + line[sets[-1].end() + 1:]})
                    add("fq-leaf-set-merged", n, f"{meth}: two trigger sets made one", {n: line[:sets[0].end() - 1].rstrip() + ", " + line[sets[1].start() + 1:].lstrip()})
                    two = [m.group(0) for m in _FQ_LEAF.finditer(sets[0].group("terms"))]
                    # (two leaves of one root and path at the two binders: crossing the binders is the same set written the other way round, no mutant)
                    if len(two) == 2 and len({t.replace("q0", "q").replace("q1", "q") for t in two}) == 2:
                        crossed = sets[0].group(0).replace(two[0], "@1").replace(two[1], "@2")
                        crossed = crossed.replace("@1", two[0].replace(", q0)", ", q1)").replace("q0", "q1")).replace("@2", two[1].replace("q1", "q0"))
                        add("fq-leaf-set-crossed", n, f"{meth}: the binders of one trigger set crossed", {n: line[:sets[0].start()] + crossed + line[sets[0].end():]})
        # the leaf table of the head
        if (w := _FQ_LEAF_WORD.search(lines[head - 1])) is not None and "cerastes:struct-leaves" in lines[head - 1]:
            entries = w.group("leaves").split(",")
            path, suffix = entries[0].split(":")
            wrong = f"{path}:{'uint' if suffix != 'uint' else 'int'}"
            add("fq-leaf-table", head, f"{meth}: a leaf of the table at another cell field", {head: lines[head - 1][:w.start('leaves')] + ",".join([wrong, *entries[1:]]) + lines[head - 1][w.end('leaves'):]})
            add("fq-leaf-table-dropped", head, f"{meth}: the leaf table dropped", {head: lines[head - 1][:lines[head - 1].index("// cerastes:struct-leaves")] +
                                                                              (lines[head - 1][lines[head - 1].index("cerastes:struct-types") - 3:] if "cerastes:struct-types" in lines[head - 1] else "")})
    # facts over leaf ghosts: a scalar ghost of another leaf (b), another leaf in (c) or (d)
    for n, line in enumerate(lines, start=1):
        if not line.lstrip().startswith("requires") or (g := _FQ_LEAF_GHOST.search(line)) is None:
            continue
        other = f"{g.group('stem')}{g.group('steps')[:-1]}{(int(g.group('steps')[-1]) + 1) % 10}_{g.group('state')}"
        tie = re.search(r"== (?P<hv>hv_[\w$']+?)(?P<steps>(?:_m[0-9]+)+)_(?P<st>pre|post)\s*$", line)
        if tie is not None:
            new = f"== {tie.group('hv')}{tie.group('steps')[:-1]}{(int(tie.group('steps')[-1]) + 1) % 10}_{tie.group('st')}"
            add("fq-leaf-tie", n, "a tie to a scalar ghost of another leaf", {n: line[:tie.start()] + new})
        if "block_of(" in line.split("==>")[0] and " ==> " in line and "forall s" in line:
            add("fq-leaf-fact-c", n, "a fact about two parameters at two leaves", {n: line.replace(g.group(0), other, 1)})
        elif "forall s" in line and "_post(" in line and "_pre(" in line:
            add("fq-leaf-fact-d", n, "a keep fact over another leaf", {n: line.replace(g.group(0), other, 1)})
    # a leaf ghost renamed to the scalar ghost of the same root, or to a path no leaf has
    declared = [m.group(1) for t in lines if (m := re.match(r"\s*function (hvq_[\w$']+)\(", t))]
    for name in [x for x in declared if _FQ_LEAF_GHOST.fullmatch(x)][:2]:
        g = _FQ_LEAF_GHOST.fullmatch(name)
        for new in (f"{g.group('stem')}_{g.group('state')}", f"{g.group('stem')}{g.group('steps')}_m97_{g.group('state')}"):
            if new not in declared:
                add("fq-leaf-ghost", next(i + 1 for i, t in enumerate(lines) if name in t), f"{name}: the leaf ghost renamed to `{new}`", _fq_renamed(lines, name, new))
    return out


def kept_jump_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """Record 0077 item 5 (`kept-jump-step-dropped`): the whole step dropped at a `break` or `return` of a walk (the fold on demand, the step's block and `w_c := v`), leaving the jump's `goto`.  A `break` only where an
    assignment of the cursor stands before it in the walk's loop: before one the cursor is still `w_p`, the step does nothing, and the block that remains may read as the loop's own test."""
    out: list[Mutant] = []
    if "kept-jump-step-dropped" not in classes:
        return out
    heads = sorted(m.line for m in meths)
    opener = _openers(lines)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        for n in range(meth.line, stop):
            sm = _KEPT_STEP.match(lines[n - 1])
            if sm is None:
                continue
            close = _block_end(lines, n)
            while close < len(lines) and re.fullmatch(r"\s*w_g[0-9]+_[0-9]+ := w_n[0-9]+_[0-9]+", lines[close]):
                close += 1
            wm = re.fullmatch(r"\s*w_c_[0-9]+ := (?P<v>\w+)", lines[close])
            if wm is None or not re.fullmatch(r"\s*goto l_(?:brk|ret)__[0-9]+", lines[close + 1]):
                continue
            v = wm.group("v")
            loop = opener[n]
            while loop and not lines[loop - 1].strip() == "{":
                loop = opener[loop]
            assigned = re.compile(rf"\s*(?:[\w$']+\s*,\s*)*{re.escape(v)}(?:\s*,\s*[\w$']+)* := ")
            if lines[close + 1].strip().startswith("goto l_brk__") and (not loop or not any(assigned.match(lines[k - 1]) for k in range(loop + 1, n))):
                continue
            start = n
            while start > 1 and re.fullmatch(r"\s*w_n[0-9]+_[0-9]+ := .+", lines[start - 2]):
                start -= 1
            if n > 1 and lines[n - 2].strip() == "}" and (top := opener[n - 1]) and lines[top - 1].strip().startswith("if (perm(PL_"):
                start = top
            out.append(Mutant("kept-jump-step-dropped", n, f"{meth.name}: the whole step dropped at a jump", drops=set(range(start, close + 2))))
    return out


def kept_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The classes of record 0077: one change of one line or block of a kept walk, in a method with a body."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)

    def emit(cls: str, line: int, desc: str, **kw) -> None:
        if cls in classes:
            out.append(Mutant(cls, line, desc, **kw))

    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        span = range(meth.line, stop)
        if not any("PW_" in lines[n - 1] for n in span):
            continue
        outside = None
        for n in span:
            line = lines[n - 1]
            text = line.strip()
            ind = line[:len(line) - len(line.lstrip())]
            if _KEPT_STEP.match(line):
                close = _block_end(lines, n)
                emit("kept-step-guard-dropped", n, f"{meth.name}: the step without its guard", drops={n, close})
                for k in range(n + 1, close):
                    inner = lines[k - 1].strip()
                    if inner.startswith(("unfold acc(PW_", "fold acc(PL_", "fold acc(P_", "fold acc(PW_", "apply acc(PW_", "apply (acc(PW_")):
                        emit("kept-script-line-dropped", k, f"{meth.name}: the script without `{inner.split('(')[0]}`", drops={k})
            elif _KEPT_RAN.match(line):
                emit("kept-ran-ghost", n, f"{meth.name}: the walk's ran ghost not reset", drops={n})
                emit("kept-ran-ghost", n, f"{meth.name}: the walk's ran ghost reset to `true`", edits={n: line.replace(":= false", ":= true")})
            elif _KEPT_BACK.match(line) or _KEPT_USER_BACK.match(line):
                if _KEPT_USER_BACK.match(line):
                    emit("kept-ran-ghost", n, f"{meth.name}: a give-back without its ran conjunct", edits={n: re.sub(r"if \(\(w_r_[0-9]+ && ", "if ((", line)})
                    emit("kept-ran-ghost", n, f"{meth.name}: a give-back without its held conjunct", edits={n: re.sub(r"\) && \(perm\(P_[A-Za-z0-9_]+__[0-9]+\(w_c_[0-9]+\)\) >= write\)", ")", line)})
                else:
                    emit("kept-ran-ghost", n, f"{meth.name}: a give-back without its ran conjunct", edits={n: re.sub(r"if \(w_r_[0-9]+ && \((perm\(.*\) > none)\)\) \{$", r"if (\1) {", line)})
                close = _block_end(lines, n)
                for k in range(n + 1, close):
                    inner = lines[k - 1]
                    t = inner.strip()
                    if inner.startswith(ind + "  ") and not inner.startswith(ind + "    "):
                        if t.startswith("if (perm(PL_"):
                            end = _block_end(lines, k)
                            emit("kept-giveback-fold-dropped", k, f"{meth.name}: a give-back without its fold on demand", drops=set(range(k, end + 1)))
                        elif t.startswith(("assert perm(PL_", "assert (w_c_", "fold acc(PW_", "apply acc(PW_", "apply (acc(PW_", "unfold acc(PW_")):
                            emit("kept-giveback-line-dropped", k, f"{meth.name}: a give-back without `{t[:40]}`", drops={k})
                        if _KEPT_USER_BACK.match(line) and t.startswith("assert ") and not t.startswith("assert (w_c_"):
                            emit("kept-when-row", k, f"{meth.name}: a give-back without its `when` row", drops={k})
                            emit("kept-when-row", k, f"{meth.name}: a give-back's `when` row that asks nothing", edits={k: inner[:len(inner) - len(inner.lstrip())] + "assert true"})
            if (lr := _KEPT_LINK.match(line)) is not None:
                emit("kept-link-row-dropped", n, f"{meth.name}: the step without its link row", drops={n})
                emit("kept-link-row-weakened", n, f"{meth.name}: the link row weakened by a disjunct", edits={n: f"{lr.group('head')}(({lr.group('reach')}) || true)"})
                if (cm := re.search(r"(?P<v>\w+) == loc\(member\((?P<wp>w_p_[0-9]+), ", line)) is not None:
                    emit("kept-link-row-reaimed", n, f"{meth.name}: the link row over the passed node itself", edits={n: line.replace(f"{cm.group('v')} ==", f"{cm.group('wp')} ==", 1)})
                    emit("kept-link-row-reaimed", n, f"{meth.name}: the link row against a constant", edits={n: f"{line[:cm.start()]}{cm.group('v')} == null))"})
            if (wm := _KEPT_WAND.search(line)) is not None and text.startswith(("package ", "apply ", "invariant ", "assert forperm", "if (perm(", "if (w_r_")):
                swapped = f"acc({wm.group('pw')}({wm.group('b')}), write) --* acc({wm.group('pw')}({wm.group('a')}), write)"
                emit("kept-sides-swapped", n, f"{meth.name}: the wand's sides swapped", edits={n: line[:wm.start()] + swapped + line[wm.end():]})
            wand_line = "--* " in line and "PW_" in line
            if wand_line and (cm := _KEPT_CONJUNCT.search(line)) is not None:
                # the conjunct on the left (`when`) or on the right (`then`) of one occurrence of a wand
                for i, m in enumerate(_KEPT_CONJUNCT.finditer(line)):
                    open_ = m.start()
                    end = _group_close(line, open_)
                    acc_end = _group_close(line, open_ + line[open_:].index("acc(") + 3)
                    weaker = line[:open_] + line[open_ + 1:acc_end + 1] + line[end + 1:]
                    if "--*" in line[:open_]:
                        emit("kept-fact-weakened", n, f"{meth.name}: the fact of one occurrence of the wand dropped", edits={n: weaker})
                        inner_at = line.index(" && ", acc_end) + 4
                        emit("kept-fact-weakened", n, f"{meth.name}: the fact of one occurrence of the wand replaced by `true`", edits={n: line[:inner_at] + "true" + line[end:]})
                    else:
                        emit("kept-when-dropped", n, f"{meth.name}: the condition dropped from one occurrence of the wand", edits={n: weaker})
            if wand_line and (om := _KEPT_OLD.search(line)) is not None:
                emit("kept-old-dropped", n, f"{meth.name}: `old[lhs]` dropped from one occurrence of the wand", edits={n: line[:om.start()] + om.group(1) + line[om.end():]})
            if (gm := _KEPT_GHOST_SET.match(line)) is not None and not re.fullmatch(r"(?:0|false|sq_empty\(\))", gm.group("e")):
                emit("kept-ghost-assignment", n, f"{meth.name}: a ghost's assignment dropped", drops={n})
                emit("kept-ghost-assignment", n, f"{meth.name}: a ghost's assignment stale", edits={n: f"{ind}w_{gm.group('l')}{gm.group('k')}_{gm.group('n')} := w_{'n' if gm.group('l') == 'g' and not gm.group('e').startswith('w_n') else 'g'}{gm.group('k')}_{gm.group('n')}"})
                if gm.group("l") == "n":
                    at = next((k for k in range(n + 1, stop) if _KEPT_STEP.match(lines[k - 1])), 0)
                    if at:
                        emit("kept-ghost-assignment", n, f"{meth.name}: a ghost's assignment moved behind the step's head", drops={n}, inserts=[(at, "  " + line.lstrip().rjust(len(line)), n)], carry=True)
            if re.match(r"^invariant w_g[0-9]+_[0-9]+ == ", text):
                emit("kept-ghost-invariant", n, f"{meth.name}: a ghost's invariant dropped", drops={n})
                emit("kept-ghost-invariant", n, f"{meth.name}: a ghost's invariant weakened", edits={n: line.replace(" == ", " <= ", 1)})
            if re.match(r"^if \(.*w_n[0-9]+_[0-9]+ != w_g[0-9]+_[0-9]+.*\) \{$", text):
                emit("kept-else-untested", n, f"{meth.name}: the `else` package without its test", edits={n: f"{ind}if (true) {{"})
                if " || " in text:
                    emit("kept-else-untested", n, f"{meth.name}: the test of the `else` package over one ghost only", edits={n: f"{ind}if ({text[len('if ('):text.index(' || ')].lstrip('(').rstrip(')')}) {{"})
            if text.startswith("fold acc(P_") and "P_" in text and any(lines[k - 1].strip().startswith("package ") for k in range(max(1, n - 3), n)):
                emit("kept-marks-swapped", n, f"{meth.name}: the two marked rows of the script's `fold` swapped", swap_ids={n})
            if _KEPT_ROW.match(line):
                emit("kept-wand-row-dropped", n, f"{meth.name}: a row of the walk dropped", drops={n})
                if line.rstrip().endswith(":: false"):
                    emit("kept-wand-row-weakened", n, f"{meth.name}: the row exempts everything", edits={n: line.rstrip()[: -len("false")] + "true"})
                elif "< write" in line:
                    emit("kept-wand-row-weakened", n, f"{meth.name}: the K1 row admits a whole instance", edits={n: line.replace("< write", "<= write")})
                elif " && (b == " in line:
                    emit("kept-wand-row-weakened", n, f"{meth.name}: the row exempts any second end", edits={n: re.sub(r"\(b == \w+\)", "true", line)})
                if (rm := re.match(r"^(\s*)assert w_r_[0-9]+ ==> (.*)$", line)) is not None:
                    emit("kept-wand-row-weakened", n, f"{meth.name}: K2's row never holds the wand against the method", edits={n: f"{rm.group(1)}assert false ==> {rm.group(2)}"})
            if text == "label l_end":
                outside = (n, ind)
        if outside is not None:
            pw = next((m.group("pw") for n in span if (m := _KEPT_WAND.search(lines[n - 1])) is not None), None)
            entry = next((lines[n - 1].strip() for n in span if lines[n - 1].strip().startswith("package ") and not lines[n - 1].rstrip().endswith("{")), None)
            n, ind = outside
            if pw is not None:
                emit("kept-package-outside", n, f"{meth.name}: a `package` outside a shape", inserts=[(n - 2, f"{ind}package acc({pw}(null), write) --* acc({pw}(null), write)", 0)])
            elif entry is not None:
                emit("kept-package-outside", n, f"{meth.name}: a `package` outside a shape", inserts=[(n - 2, f"{ind}{entry}", 0)])
    return out


def deep_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The classes of record 0073 item 17's nested blocks: one change of one nested block of one method."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)
    predicates = sorted({m.group(1) for line in lines if (m := re.match(r"^predicate (PL_[A-Za-z0-9_]+__[0-9]+)\(p: Ref\)", line))})
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        for k in one_level_payload_rows(lines, meth.line, stop):
            if "deep-separation-dropped" in classes:
                out.append(Mutant("deep-separation-dropped", k, f"{meth.name}: a payload's separation row of a fold on demand of one level dropped", drops={k}))
        blocks = deep_blocks(lines, meth.line, stop)
        if not blocks:
            continue
        others = [m.group("v") for n in range(meth.line, stop) if (m := re.match(r"^\s*var (?P<v>[A-Za-z_$][\w$']*): Ref\s*$", lines[n - 1]))]

        def emit(cls: str, line: int, desc: str, **kw) -> None:
            if cls in classes:
                out.append(Mutant(cls, line, f"{meth.name}: {desc}", **kw))

        payload_rows: set[int] = set()    # the (C2) payload rows of the levels that hold nested blocks, the root's included
        for n, close, m in blocks:
            ind, a, v, d, q = m.group("ind"), m.group("a"), m.group("v"), m.group("d"), m.group("q")
            conds = [f"{a} != null", f"perm({v}) > none", d, f"{v} != null", f"perm({q}({v})) < write"]
            for i in range(len(conds)):
                emit("deep-head-conjunct-dropped", n, f"conjunct {i + 1} of the head of a nested block dropped", edits={n: _deep_head(ind, conds[:i] + conds[i + 1:], d)})
            lm = _DEEP_LINK.match(v)
            if lm is not None:
                for k in ("0", "1", "2", "3"):
                    w = f"loc(member({lm.group('a')}, {k}), 0).{lm.group('f')}"
                    if w == v:
                        continue
                    w_d = f"loc(member({lm.group('a')}, {k}), 0).d_{lm.group('f')[2:]}"
                    emit("deep-head-link-other", n, f"the head of a nested block over the member {k}", edits={n: _deep_head(ind, [conds[0], f"perm({w}) > none", w_d, f"{w} != null", f"perm({q}({w})) < write"], w_d)})
            for p in [x for x in predicates if x != q] + ["PL_other__9"]:
                emit("deep-head-predicate-other", n, f"the head of a nested block over `{p}`", edits={n: _deep_head(ind, conds[:4] + [f"perm({p}({v})) < write"], d)})
            emit("deep-head-link-other", n, "the head of a nested block with the value for the flag", edits={n: _deep_head(ind, [conds[0], conds[1], v, conds[3], conds[4]], v)})
            # after the held row: the block moved behind the first held row of the enclosing block that follows it
            held = next((k for k in range(close + 1, stop) if lines[k - 1].startswith(f"{ind}assert ") and "(perm(PL_" in lines[k - 1]), None)
            if held is not None:
                text = lines[n - 1:close]
                moved = lines[close:held] + text
                edits = {n + i: line for i, line in enumerate(moved)}
                emit("deep-after-held", n, "a nested block after a held row", edits=edits)
            for k in range(n + 1, close):
                line = lines[k - 1]
                if line.startswith(f"{ind}  assert ") and "(perm(PL_" in line:
                    emit("deep-held-dropped", k, "a held row of a nested block dropped", drops={k})
                if line.startswith(f"{ind}  assert ") and "!= block_of(" in line:
                    emit("deep-separation-dropped", k, "a separation row of a nested block dropped", drops={k})
            parent = next((k for k in range(close + 1, stop) if lines[k - 1].startswith(f"{ind}fold acc(")), close)
            payload_rows.update(k for k in range(close + 1, parent) if lines[k - 1].startswith(f"{ind}assert ") and "!= block_of(" in lines[k - 1])
            am = _DEEP_LINK.match(v)
            if am is not None:
                word = re.compile(rf"(?<![\w$'.]){re.escape(a)}(?![\w$'])")
                for other in [o for o in others if o != a and re.fullmatch(r"[A-Za-z_$][\w$']*", a)][:1]:
                    edits = {k: new for k in range(n, close + 1) if (new := word.sub(lambda _m: other, lines[k - 1])) != lines[k - 1]}
                    emit("deep-foreign-link", n, f"a nested block over a link of `{other}`, another node", edits=edits)
            if n >= 4 and lines[n - 2] == ind + "}" and lines[n - 3].lstrip().startswith("fold acc(") and lines[n - 4].lstrip().startswith("if ("):
                emit("deep-null-fold-dropped", n - 3, "the null instance's fold before a nested block dropped", drops={n - 3, n - 2, n - 1})
        for k in sorted(payload_rows):
            emit("deep-separation-dropped", k, "a payload's separation row of a block with nested blocks dropped", drops={k})
        # one subtree less deep or one link without its block: only where a sibling block stands, so that what is left is no uniform form (record 0073 item 17)
        for n, close, m in blocks:
            siblings = [b for b in blocks if b[2].group("ind") == m.group("ind") and b[2].group("a") == m.group("a")]
            if len(siblings) > 1:
                emit("deep-subtree-dropped", n, "one nested block of a node of several links dropped", drops=set(range(n, close + 1)))
    return out


# record 0073 item 18: the inserted `unfold` over a chain of links, `if (G) {`, `unfold acc(PL(V), write)`, `}` with `V` a link cell and `G`'s last conjunct `perm(PL(V)) >= write`
_CHAIN_UNFOLD = re.compile(r"^(?P<ind>\s*)unfold acc\((?P<q>PL_[A-Za-z0-9_]+__[0-9]+)\((?P<v>loc\(member\(.+, [0-9]+\), 0\)\.v_ptr_struct_[A-Za-z0-9_]+)\), write\)$")


def _conjuncts(text: str) -> list[str]:
    """The conjuncts of the left-nested `(a) && (b)` chain `text`, each without its parentheses."""
    depth = 0
    for i in range(len(text) - 1, -1, -1):
        depth += {")": 1, "(": -1}.get(text[i], 0)
        if depth == 0 and text.startswith(" && ", i):
            left, right = text[:i], text[i + 4:]
            return _conjuncts(left[1:-1]) + [right[1:-1]]
    return [text]


def _chain_head(ind: str, conds: list[str], cond: str = "") -> str:
    """The head of a chain's block over `conds`, grouped to the left, each in its own parentheses; `cond` (record 0073 item 19), printed as it stands in the file, is the first conjunct in front of them."""
    text = conds[0] if not cond else f"{cond} && ({conds[0]})"
    for c in conds[1:]:
        text = f"({text}) && ({c})"
    return f"{ind}if ({text}) {{"


_CHAIN_ROOT = re.compile(r"(?<![\w$'.])v_[\w$']*__[0-9]+(?![\w$'])")


def chain_condition_split(head: str, ind: str, v: str) -> tuple[str, str]:
    """(the condition of record 0073 item 19, "" for none; the text between `if (` and `) {` of item 18's head) of the chain's block over the link cell `v` whose head is `head`."""
    text = head[len(ind) + 4:-3]
    found = _CHAIN_ROOT.search(v)
    if found is None:
        return "", text
    root = found.group(0)
    opening = "(" * (2 * v.count("loc(member(") + 2)
    anchor = f" && ({root} != null))"
    at = text.rfind(anchor)
    if not text.startswith(opening) or at < len(opening) or text.startswith(f"{opening}{root} != null)"):
        return "", text
    return text[len(opening):at], f"{opening}{root} != null)" + text[at + len(anchor):]


def chain_blocks(lines: list[str], first: int, stop: int) -> list[tuple[int, "re.Match[str]", list[str]]]:
    """(head line, the `unfold` line's match, the head's conjuncts) of each chain's block among the lines `first` to `stop` - 1; the conjuncts are item 18's, the condition of record 0073 item 19
    is `chain_condition_split`'s."""
    out = []
    for n in range(first, stop - 2):
        m = _CHAIN_UNFOLD.match(lines[n])
        ind = m.group("ind")[:-2] if m is not None else None
        head = lines[n - 1]
        if m is None or not head.startswith(f"{ind}if (") or not head.endswith(") {") or lines[n + 1] != ind + "}":
            continue
        conds = _conjuncts(chain_condition_split(head, ind, m.group("v"))[1])
        if conds[-1] == f"perm({m.group('q')}({m.group('v')})) >= write":
            out.append((n, m, conds))
    return out


# record 0071 item 6: the inserted `unfold` of a variable's own node, whose head no condition may stand in (record 0073 item 19)
_VARIABLE_UNFOLD = re.compile(r"^(?P<ind>\s*)unfold acc\((?P<q>PL_[A-Za-z0-9_]+__[0-9]+)\((?P<v>v_[\w$']*__[0-9]+)\), write\)$")


def _with_condition(ind: str, head: str, cond: str) -> str:
    """The head `head` of a guarded `unfold` with `cond` in front of its first conjunct."""
    text = head[len(ind) + 4:-3]
    at = len(text) - len(text.lstrip("("))
    end = text.find(")", at)
    return f"{ind}if ({text[:at]}{cond} && ({text[at:end]}){text[end:]}) {{"


def chain_condition_mutants(lines: list[str], meth: Method, n: int, m: "re.Match[str]", conds: list[str]) -> list[Mutant]:
    """`chain-condition` for one chain's block (record 0073 item 19)."""
    ind, v = m.group("ind")[:-2], m.group("v")
    root = _CHAIN_ROOT.search(v).group(0)
    cond, _head = chain_condition_split(lines[n - 1], ind, v)
    # (for a block with none: a condition of the grammar that is not the root's own conjunct, else "moved behind the root's conjunct" would be the text of a condition in front of it)
    own = cond or f"(!({root} == null))"
    bare = own[1:-1] if own.startswith("(") else own
    changes = [("a field read", _chain_head(ind, conds, f"({v} != null)")),
               ("a `perm`", _chain_head(ind, conds, f"(perm({v}) > none)")),
               ("an application", _chain_head(ind, conds, f"(offset_of({root}) == 0)")),
               ("a temporary", _chain_head(ind, conds, "(t__0 != null)")),
               ("a variable the method has not", _chain_head(ind, conds, "(v_absent__999999 != null)")),
               ("stated twice", _chain_head(ind, conds[:1] + [bare] + conds[1:], own))]
    if bare != conds[0]:
        # (a condition that is the root's own conjunct, `n != NULL && n->next->value`, moved behind it is the same text)
        changes.append(("moved behind the root's conjunct", _chain_head(ind, conds[:1] + [bare] + conds[1:])))
    return [Mutant("chain-condition", n, f"{meth.name}: the condition of a chain's block: {what}", edits={n: head}) for what, head in changes]


def chain_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The classes of record 0073 items 18 and 19: one change of one chain's block."""
    out: list[Mutant] = []
    heads = sorted(m.line for m in meths)
    for meth in meths:
        stop = next((h for h in heads if h > meth.line), len(lines) + 1)
        for n, m, conds in chain_blocks(lines, meth.line, stop):
            ind, q, v = m.group("ind"), m.group("q"), m.group("v")

            def emit(cls: str, line: int, desc: str, **kw) -> None:
                if cls in classes:
                    out.append(Mutant(cls, line, f"{meth.name}: {desc}", **kw))

            head_ind = ind[:-2]
            condition = chain_condition_split(lines[n - 1], head_ind, v)[0]
            if "chain-condition" in classes:
                out += chain_condition_mutants(lines, meth, n, m, conds)
            for i in range(len(conds)):
                emit("chain-head-conjunct", n, f"conjunct {i + 1} of the head of a chain's block dropped", edits={n: _chain_head(head_ind, conds[:i] + conds[i + 1:], condition)})
            for i in range(len(conds) - 1):
                if conds[i] != conds[i + 1]:
                    emit("chain-head-conjunct", n, f"conjuncts {i + 1} and {i + 2} of the head of a chain's block exchanged",
                         edits={n: _chain_head(head_ind, conds[:i] + [conds[i + 1], conds[i]] + conds[i + 2:], condition)})
            lm = _DEEP_LINK.match(v)
            if lm is None:
                continue
            base, k, f = lm.group("a"), lm.group("k"), lm.group("f")
            others = {"the path a step shorter": base if _DEEP_LINK.match(base) else None,
                      "the root variable": re.search(r"(?<![\w$'.])v_[\w$']*__[0-9]+(?![\w$'])", v).group(0),
                      "another member": f"loc(member({base}, {0 if k != '0' else 1}), 0).{f}",
                      "a path a step longer": f"loc(member({v}, {k}), 0).{f}"}
            for what, w in others.items():
                if w is not None:
                    emit("chain-unfold-other-path", n + 1, f"the `unfold` of a chain's block over {what}", edits={n + 1: f"{ind}unfold acc({q}({w}), write)"})
        if "chain-condition" not in classes or not chain_blocks(lines, meth.line, stop):
            continue
        for n in range(meth.line, stop - 2):
            vm = _VARIABLE_UNFOLD.match(lines[n])
            if vm is None:
                continue
            head_ind, x = vm.group("ind")[:-2], vm.group("v")
            if lines[n - 1].startswith(f"{head_ind}if (") and lines[n - 1].endswith(") {") and f"({x} != null)" in lines[n - 1]:
                out.append(Mutant("chain-condition", n, f"{meth.name}: a condition on the block of the variable `{x}`", edits={n: _with_condition(head_ind, lines[n - 1], f"({x} != null)")}))
    return out


# record 0076 (M4.7 Part A): the two methods of a function type.  The classes: an `ensures` of the trusted method (it is assumed) replaced by `ensures false`, or dropped; its trusted tag
# dropped; a `function-type` entry of the map unwrapped (its row's own category and text), given to a row of the tail, or given the message of another branch's (another function's name);
# a whole branch of the dispatcher dropped (an implementer without a branch: the lint sees it where the function's number is written down).  Both scopes.
_FNPTR_BRANCH = re.compile(r"^  if \(v_[\w$']+ == [1-9][0-9]*\) \{$")
_FUNCTION_TYPE_MSG = re.compile(r"^`[^`]+` does not satisfy `[^`]+`: \[(?P<row>[a-z][a-z-]*)\] (?P<msg>.*)$")


def fnptr_branches(lines: list[str], meth: Method) -> list[range]:
    """The line ranges of the branches of the dispatcher `meth`."""
    out: list[range] = []
    n = meth.line
    while n < len(lines) and not METHOD_RE.match(lines[n]):
        if _FNPTR_BRANCH.match(lines[n]):
            end = next(k for k in range(n + 1, len(lines)) if lines[k] == "  }")
            out.append(range(n + 1, end + 2))
            n = end
        n += 1
    return out


_STATIC_CELL = re.compile(r"acc\((?P<cell>loc\(GB_[\w$']+\(\), 0\)\.v_(?:schar|uchar|short|ushort|int|uint|long|ulong))\)")


# the lowering's mark of a clause that a contract type writes (record 0076 items 1 and 5)
TYPE_CLAUSE_MARK = "// cerastes:type-clause"
_FNPTR_NONNULL_ROW = re.compile(r"^  requires [\w$']+ != 0$")


def type_clause(text: str) -> bool:
    return text.endswith(" " + TYPE_CLAUSE_MARK)


def fnptr_differs(lines: list[str], call: Method, ext: Method) -> list[Mutant]:
    """The mutants of class `fnptr-contract-differs` for one type: one method alone changed, or an implicit atom twice."""
    out: list[Mutant] = []
    cls = "fnptr-contract-differs"
    for meth in (call, ext):
        for n in meth.rows:
            text = lines[n - 1]
            cm = CLAUSE_RE.match(text)
            if cm is None or _FNPTR_NONNULL_ROW.match(text):
                continue
            out.append(Mutant(cls, n, f"{meth.name}: a clause dropped from one method", drops={n}))
            changed = f"{cm.group(1)}{cm.group(2)} true" + (" " + TYPE_CLAUSE_MARK if type_clause(text) else "")
            if changed != text:
                out.append(Mutant(cls, n, f"{meth.name}: a clause of one method made `true`", {n: changed}))
    last = ext.rows[-1]
    out.append(Mutant(cls, last, f"{ext.name}: `ensures false` added", inserts=[(last, "  ensures false", last)]))
    for n in call.rows:
        if _FNPTR_NONNULL_ROW.match(lines[n - 1]):
            out.append(Mutant(cls, n, f"{call.name}: the non-null clause moved to the trusted method", drops={n}, inserts=[(last, lines[n - 1], last)]))
    for n in call.rows:
        if not _STATIC_ATOM.search(lines[n - 1]):
            continue
        twin = next((k for k in ext.rows if lines[k - 1] == lines[n - 1]), None)
        if twin is not None:
            out.append(Mutant(cls, n, f"{call.name}: an implicit atom twice in both methods", inserts=[(n, lines[n - 1], n), (twin, lines[twin - 1], twin)]))
    return out


def fnptr_type_clauses(lines: list[str], call: Method, ext: Method) -> list[Mutant]:
    """The mutants of class `fnptr-type-clause` for one type."""
    out: list[Mutant] = []
    cls = "fnptr-type-clause"
    mark = " " + TYPE_CLAUSE_MARK
    marked = [n for meth in (call, ext) for n in meth.rows if type_clause(lines[n - 1])]
    plain = {meth.name: [n for n in meth.rows if not type_clause(lines[n - 1]) and not _FNPTR_NONNULL_ROW.match(lines[n - 1])] for meth in (call, ext)}
    if marked:
        for n in marked:
            out.append(Mutant(cls, n, f"a mark dropped from one method", {n: lines[n - 1].removesuffix(mark)}))
        out.append(Mutant(cls, marked[0], f"{call.name}: every mark dropped from both methods", {n: lines[n - 1].removesuffix(mark) for n in marked}))
        said = {}
        for meth in (call, ext):
            n = meth.line - 1
            while n >= 1 and lines[n - 1].startswith("//"):
                if lines[n - 1].startswith("// C/C++ contract type "):
                    said[n] = lines[n - 1].replace("// C/C++ contract type ", "// C/C++ function type ", 1)
                n -= 1
        if said:
            out.append(Mutant(cls, min(said), f"{call.name}: the marks under `function type`", said))
        for meth in (call, ext):
            if plain[meth.name]:
                n = plain[meth.name][0]
                out.append(Mutant(cls, n, f"{meth.name}: a mark on a clause the type does not write, one method", {n: lines[n - 1] + mark}))
    elif plain[call.name] and plain[ext.name]:
        first = (plain[call.name][0], plain[ext.name][0])
        out.append(Mutant(cls, first[0], f"{call.name}: a mark on a plain type's clause, both methods", {n: lines[n - 1] + mark for n in first}))
    for n in call.rows:
        if _FNPTR_NONNULL_ROW.match(lines[n - 1]):
            out.append(Mutant(cls, n, f"{call.name}: a mark on the non-null clause", {n: lines[n - 1] + mark}))
    body = next((n for n in range(call.line, len(lines) + 1) if re.fullmatch(r"  v_[\w$']+ := p_[\w$']+", lines[n - 1])), None)
    if body is not None:
        out.append(Mutant(cls, body, f"{call.name}: a mark on a statement", {body: lines[body - 1] + mark}))
    return out


def fnptr_stronger(lines: list[str], call: Method, ext: Method) -> list[Mutant]:
    """The mutants of class `fnptr-contract-stronger` for one type: the same change to both methods, on the lines no mark admits."""
    def clauses(meth: Method, keyword: str) -> list[int]:
        return [n for n in meth.rows if lines[n - 1].strip().startswith(keyword + " ") and not type_clause(lines[n - 1])]

    out: list[Mutant] = []
    head = lines[call.line - 1]
    if re.search(r"returns \(res: Int[,)]", head):
        out.append(Mutant("fnptr-contract-stronger", call.line, f"{call.name}: `ensures res == 7` by both methods",
                          inserts=[(m.rows[-1], "  ensures res == 7", m.rows[-1]) for m in (call, ext)]))
        narrowed = {n: "  ensures (7 <= res) && (res <= 7)" for m in (call, ext) for n in clauses(m, "ensures") if re.search(r"<= res\) && \(res <=", lines[n - 1])}
        if narrowed:
            out.append(Mutant("fnptr-contract-stronger", min(narrowed), f"{call.name}: the range of `res` narrowed in both methods", narrowed))
    cells = {c.group("cell") for n in clauses(call, "ensures") for c in _STATIC_CELL.finditer(lines[n - 1])}
    for cell in sorted(cells):
        edits = {n: f"{lines[n - 1]} && ({cell} == 7)" for m in (call, ext) for n in m.rows if f"acc({cell})" in lines[n - 1] and not type_clause(lines[n - 1])}
        if edits:
            out.append(Mutant("fnptr-contract-stronger", min(edits), f"{call.name}: a value of `{cell}` stated by both methods", edits))
    return out


_STATIC_ATOM = re.compile(r"acc\(.*\bGB_[\w$']+__[\w$']+__[0-9]+\(\)")


def static_bodiless(lines: list[str], meth: Method) -> list[Mutant]:
    """The mutants of class `static-atom-bodiless` for one method without a body: the first clause of a `static` local's atom under each keyword."""
    out: list[Mutant] = []
    returns_not = any(lines[n - 1].strip() == "ensures false" for n in meth.rows)
    for keyword in ("ensures",) if returns_not else ("requires", "ensures"):
        n = next((n for n in meth.rows if lines[n - 1].strip().startswith(keyword + " ") and _STATIC_ATOM.search(lines[n - 1])), None)
        if n is None:
            continue
        out.append(Mutant("static-atom-bodiless", n, f"{meth.name}: the `{keyword}` of a `static` local's atom dropped", drops={n}))
        if keyword == "ensures" and (cell := _STATIC_CELL.search(lines[n - 1])) is not None:
            out.append(Mutant("static-atom-bodiless", n, f"{meth.name}: a value of `{cell.group('cell')}` in the `ensures`", {n: f"{lines[n - 1]} && ({cell.group('cell')} == 7)"}))
    return out


def fnptr_results(lines: list[str], meth: Method) -> list[Mutant]:
    """The mutants of class `fnptr-result-replaced` for one dispatcher."""
    cls = "fnptr-result-replaced"
    m = re.search(r" returns \((?P<r>.*)\)", lines[meth.line - 1].partition("//")[0])
    if m is None:
        return []
    types = {n.strip(): t.strip() for n, _c, t in (r.partition(":") for r in m.group("r").split(","))}
    end = next((k + 1 for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines) + 1)
    found = []
    for n in range(meth.line, end):
        am = re.fullmatch(r"(?P<indent>\s+)(?P<name>[\w$']+) := (?P<value>.+)", lines[n - 1])
        if am is not None and am.group("name") in types:
            found.append((n, am.group("indent"), am.group("name"), am.group("value")))
    out: list[Mutant] = []
    for n, indent, name, value in found:
        out.append(Mutant(cls, n, f"{meth.name}: the assignment of `{name}` dropped", drops={n}))
        out.append(Mutant(cls, n, f"{meth.name}: `{name}` assigned twice", double_after=n))
        if types[name] == "Perm":
            continue
        constant = {"Ref": "null", "Bool": "true"}.get(types[name], "0")
        out.append(Mutant(cls, n, f"{meth.name}: `{name}` a constant", {n: f"{indent}{name} := {constant}"}))
        out.append(Mutant(cls, n, f"{meth.name}: `{name}` the call's temporary plus 1", {n: f"{indent}{name} := {value} + 1"}))
        other = next((v for _n, _i, m_, v in found if m_ == name and v != value), None)
        if other is not None:
            out.append(Mutant(cls, n, f"{meth.name}: `{name}` another path's temporary", {n: f"{indent}{name} := {other}"}))
    return out


_FNPTR_GHOST_BIND = re.compile(r"^(?P<ind>\s+)(?P<g>t__[0-9]+) := \(offset_of\((?P<p>p_[\w$']+)\) \+ (?P<sl>sl_[\w$']+)\) - offset_of\((?P<t>t__[0-9]+)\)$")
_FNPTR_GHOST_BOUND = re.compile(r"^  requires \(0 <= (?P<sl>sl_[\w$']+)\) && \(\((?P=sl) \+ 1\) <= [0-9]+\)$")
_FNPTR_PASSED_CALL = re.compile(r"^(?P<head>\s+(?:t__[0-9]+ := )?(?:f_|fnptr_ext_)[\w$']+\()(?P<args>.*)\)$")


def fnptr_strings(lines: list[str], call: Method, ext: Method, classes: frozenset[str]) -> list[Mutant]:
    """The mutants of classes `fnptr-string-ghost` and `fnptr-string-bound` for one type."""
    stems = re.findall(r"(?<![\w$'.])sl_([\w$']+): Int", lines[call.line - 1])
    out: list[Mutant] = []
    if not stems:
        return out
    end = next((k + 1 for k in range(call.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines) + 1)
    if "fnptr-string-ghost" in classes:
        cls = "fnptr-string-ghost"
        bound_names = set()
        for n in range(call.line, end):
            if (m := _FNPTR_GHOST_BIND.match(lines[n - 1])) is None:
                continue
            ind, g, p, sl = m.group("ind", "g", "p", "sl")
            bound_names.add(g)
            out.append(Mutant(cls, n, f"{call.name}: `{g}` the whole string's length, `{sl}`", {n: f"{ind}{g} := {sl}"}))
            out.append(Mutant(cls, n, f"{call.name}: `{g}` the constant 0", {n: f"{ind}{g} := 0"}))
            for stem in stems:
                if f"sl_{stem}" != sl:
                    edits = {k: re.sub(rf"(?<![\w$']){re.escape(p)}(?![\w$'])", f"p_{stem}", lines[k - 1]).replace(sl, f"sl_{stem}") for k in (n, n - 1) if p in lines[k - 1] and sl in lines[k - 1]}
                    out.append(Mutant(cls, n, f"{call.name}: `{g}` bound from the string `p_{stem}`, not `{p}`", edits))
        for n in range(call.line, end):
            if (cm := _FNPTR_PASSED_CALL.match(lines[n - 1])) is None:
                continue
            args = cm.group("args").split(", ")
            at = [k for k, a in enumerate(args) if a in bound_names]
            if len(at) >= 2:
                args[at[0]], args[at[1]] = args[at[1]], args[at[0]]
                out.append(Mutant(cls, n, f"{call.name}: two ghost lengths exchanged at a call", {n: f"{cm.group('head')}{', '.join(args)})"}))
    if "fnptr-string-bound" in classes:
        cls = "fnptr-string-bound"
        rows = {meth.name: {m.group("sl"): n for n in meth.rows if (m := _FNPTR_GHOST_BOUND.match(lines[n - 1])) is not None} for meth in (call, ext)}
        for sl, n in rows[call.name].items():
            other = rows[ext.name].get(sl)
            out.append(Mutant(cls, n, f"{call.name}: the bound row of `{sl}` dropped", drops={n}))
            if other is None:
                continue
            out.append(Mutant(cls, other, f"{ext.name}: the bound row of `{sl}` dropped", drops={other}))
            out.append(Mutant(cls, n, f"{call.name}: the bound row of `{sl}` dropped from both methods", drops={n, other}))
            out.append(Mutant(cls, n, f"{call.name}: the bound row of `{sl}` marked in both methods", {k: f"{lines[k - 1]} {TYPE_CLAUSE_MARK}" for k in (n, other)}))
    return out


def fnptr_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    out: list[Mutant] = []
    entries: dict[int, list[str]] = {}
    for row in (map_text or "").split("\n"):
        f = row.split("\t")
        if len(f) in (7, 8) and f[0].isdigit():
            entries.setdefault(int(f[0]), f)
    for meth in meths:
        if meth.name.endswith("__wf"):
            continue
        if "static-atom-bodiless" in classes and not meth.has_body and meth.name.startswith(("f_", "fnptr_ext_")):
            out += static_bodiless(lines, meth)
        if "fn-range-added" in classes and meth.name.startswith("fnptr_call_") and meth.rows:
            stem = meth.name.replace("fnptr_call_", "fnptr_ext_")
            ext = next((m for m in meths if m.name == stem and m.rows), None)
            formals = [p.partition(":")[0].strip() for p in lines[meth.line - 1].partition("(")[2].partition(")")[0].split(",") if not p.strip().endswith("Perm")]
            if ext is not None and formals:
                row = f"  requires ((-2147483648) <= {formals[-1]}) && ({formals[-1]} <= 2147483647)"
                out.append(Mutant("fn-range-added", meth.line, f"{meth.name}: a range on the pointer, by both methods",
                                  inserts=[(meth.rows[0] - 1, row, meth.rows[0]), (ext.rows[0] - 1, row, ext.rows[0])]))
        if meth.name.startswith("fnptr_call_") and meth.rows:
            ext = next((m for m in meths if m.name == meth.name.replace("fnptr_call_", "fnptr_ext_") and m.rows), None)
            if ext is not None:
                if "fnptr-contract-stronger" in classes:
                    out += fnptr_stronger(lines, meth, ext)
                if "fnptr-contract-differs" in classes:
                    out += fnptr_differs(lines, meth, ext)
                if "fnptr-type-clause" in classes:
                    out += fnptr_type_clauses(lines, meth, ext)
                if classes & {"fnptr-string-ghost", "fnptr-string-bound"}:
                    out += fnptr_strings(lines, meth, ext, classes)
        if meth.name.startswith("fnptr_ext_"):
            if "fnptr-ext-ensures-changed" in classes:
                for n in meth.rows:
                    if (cm := CLAUSE_RE.match(lines[n - 1])) is not None and cm.group(2) == "ensures":
                        out.append(Mutant("fnptr-ext-ensures-changed", n, f"{meth.name}: `ensures false`", {n: f"{cm.group(1)}ensures false"}))
                        out.append(Mutant("fnptr-ext-ensures-changed", n, f"{meth.name}: the `ensures` dropped", drops={n}))
            if "fnptr-ext-tag-dropped" in classes:
                for n in range(meth.line - 1, 0, -1):
                    if not lines[n - 1].startswith("//"):
                        break
                    if "cerastes:trusted-contract" in lines[n - 1]:
                        out.append(Mutant("fnptr-ext-tag-dropped", n, f"{meth.name}: the trusted tag dropped", {n: DROPPED}))
                        break
        if not meth.name.startswith("fnptr_call_"):
            continue
        if "fnptr-result-replaced" in classes:
            out += fnptr_results(lines, meth)
        branches = fnptr_branches(lines, meth)
        if "fnptr-branch-dropped" in classes:
            for b in branches:
                out.append(Mutant("fnptr-branch-dropped", b.start, f"{meth.name}: a branch dropped", drops=set(b)))
        if "function-type-moved" not in classes:
            continue
        wrapped = [[n for n in b if n in entries and entries[n][2] == "function-type"] for b in branches]
        inside = {n for b in branches for n in b}
        end = next((k + 1 for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines) + 1)
        tail = [n for n in range(meth.line, end) if n in entries and n not in inside]
        for k, rows in enumerate(wrapped):
            for n in rows:
                m = _FUNCTION_TYPE_MSG.match(entries[n][6])
                if m is not None:
                    out.append(Mutant("function-type-moved", n, f"{meth.name}: the wrapper taken off", retags={n: (m.group("row"), m.group("msg"))}))
                if tail:
                    out.append(Mutant("function-type-moved", n, f"{meth.name}: a row of the tail given the wrapper", retags={tail[-1]: ("function-type", entries[n][6])}))
                other = next((o[0] for j, o in enumerate(wrapped) if j != k and o), None)
                if other is not None:
                    out.append(Mutant("function-type-moved", n, f"{meth.name}: the row of another branch's function", retags={n: ("function-type", entries[other][6])}))
    return out


_CELL_FIELD_RE = re.compile(r"\.v_fn_[0-9]+_[A-Za-z0-9_]+")
_CELL_LINE_RE = re.compile(r"^(?P<head>\s*(?P<kw>requires|ensures|invariant|assert) )(?P<body>.*?)(?P<tail>\s*//.*)?$")


def first_cell_read(text: str) -> str | None:
    """The first read `R.v_fn_..` of a line, `R` a name or a call."""
    m = _CELL_FIELD_RE.search(text)
    if m is None:
        return None
    at = m.start()
    if at and text[at - 1] == ")":
        depth = 0
        while at:
            at -= 1
            depth += {")": 1, "(": -1}.get(text[at], 0)
            if depth == 0:
                break
    while at and (text[at - 1].isalnum() or text[at - 1] in "_$'"):
        at -= 1
    return text[at:m.end()]


def cell_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """`fn-cell-fact` and `fn-cell-literal`: the rows of the bodiless methods, and with `contracts` every clause, invariant and assertion, that read a cell of a function pointer."""
    out: list[Mutant] = []
    trusted = {n: meth.name for meth in meths if not meth.has_body for n in meth.rows}
    for n, line in enumerate(lines, start=1):
        if scope != "contracts" and n not in trusted:
            continue
        m = _CELL_LINE_RE.match(line)
        if m is None or (read := first_cell_read(m.group("body"))) is None:
            continue
        head, body, tail = m.group("head"), m.group("body"), m.group("tail") or ""
        where = trusted.get(n, m.group("kw"))
        if "fn-cell-fact" in classes:
            for what, fact in (("a lower bound", f"0 <= {read}"), ("an upper bound", f"{read} <= 2147483647"),
                               ("a range under its flag", f"{read.replace('.v_fn_', '.d_fn_')} ==> ((0 <= {read}) && ({read} <= 1))"), ("`!= -1`", f"{read} != -1")):
                out.append(Mutant("fn-cell-fact", n, f"{where}: {what} of a cell's value", {n: f"{head}({body}) && ({fact}){tail}"}))
        if "fn-cell-literal" in classes:
            for found in re.finditer(r"(?P<pre>\.v_fn_[0-9]+_[A-Za-z0-9_]+\)* (?:==|:=) )[0-9]+(?![0-9])", body):
                new = body[:found.start()] + found.group("pre") + "-1" + body[found.end():]
                out.append(Mutant("fn-cell-literal", n, f"{where}: a known value of a cell made -1", {n: head + new + tail}))
    return out


# a row of the lowering over elements (`forall k: Int ..`, a matrix `forall k: Int, j: Int ..`), one line each; `cons` is what follows the last `==>`
_ELEM_ROW_RE = re.compile(r"^(?P<ind>\s*)(?P<kw>requires|ensures|invariant|assert|exhale) (?P<head>forall k: Int(?:, j: Int)? :: \{ [^{}]* \} )(?P<ante>.*) ==> (?P<cons>.*?)$")
_ELEM_ACC_RE = re.compile(r"^acc\((?P<r>loc\(.*\))\.(?P<f>[vd])_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+)(?:, [\w$']+(?: / [0-9]+)?)?\)$")
_ELEM_FLAG_RE = re.compile(r"^(?:\(!(?P<r>loc\(.*\))\.d_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+)\)|(?P<r2>loc\(.*\))\.d_(?P<t2>fn_[0-9]+_[A-Za-z0-9_]+))$")
_ELEM_NULL_RE = re.compile(r"^\((?P<r>loc\(.*\))\.v_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+) == 0\)$")
_ELEM_FRAME_RE = re.compile(r"^\((?P<r>loc\(.*\))\.v_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+) == old\[(?P<l>\w+)\]\((?P=r)\.v_(?P=t)\)\)$")
_ELEM_USER_RE = re.compile(r"(?P<pre>\.v_fn_[0-9]+_[A-Za-z0-9_]+ : 0\)) (?P<op>==|!=) 0\)")
_TABLE_VALUE_RE = re.compile(r"^(?P<head>\s*(?:requires|ensures|invariant) loc\((?P<g>GB_[\w$']+)\(\), [0-9]+\)\.v_fn_[0-9]+_[A-Za-z0-9_]+ == )(?P<n>[0-9]+)$")
_TABLE_TAG_RE = re.compile(r"^\s*// cerastes:read-only-global (?P<g>GB_[\w$']+)$")


# a value row of the trusted array copy of function pointers: `d` or `s` (`x`) keeps the old value of `s`, one field `v_<t>` on both sides
_COPY_ROW_RE = re.compile(r"^(?P<head>\s*ensures forall k: Int :: \{ loc\(block_of\((?P<x>[ds])\), k\) \} \(\(0 <= k\) && \(k < n\)\) ==> )"
                          r"\(loc\(block_of\((?P=x)\), k\)\.v_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+) == old\(loc\(block_of\(s\), k\)\.v_(?P=t)\)\)$")
_COPY_OTHER_FIELD = "v_fn_999_lint_mutate"


def copy_field_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`fn-copy-field` (record 0076 item 10; decision 0063 item 13): a value row of `copy_arr_fn_*` that would put a value of another cell or function type where the copy says the source's own is."""
    out: list[Mutant] = []
    others = [m for m in meths if not m.has_body and m.rows and not m.name.startswith("copy_arr_")]
    for meth in meths:
        if meth.has_body or not meth.name.startswith("copy_arr_fn_"):
            continue
        for n in meth.rows:
            m = _COPY_ROW_RE.match(lines[n - 1])
            if m is None:
                continue
            head, x, t = m.group("head", "x", "t")
            to, src, other = f"loc(block_of({x}), k)", "loc(block_of(s), k)", _COPY_OTHER_FIELD
            field_line = next(k for k, line in enumerate(lines, start=1) if line == f"field v_{t}: Int")
            for what, row, new_field in (("another field on the old side", f"({to}.v_{t} == old({src}.{other}))", True),
                                         ("another field on the new side", f"({to}.{other} == old({src}.v_{t}))", True),
                                         ("another field on both sides", f"({to}.{other} == old({src}.{other}))", True),
                                         ("another index of the source", f"({to}.v_{t} == old(loc(block_of(s), (k + 1)).v_{t}))", False),
                                         ("the destination's old value", f"({to}.v_{t} == old(loc(block_of(d), k).v_{t}))", False),
                                         ("no `old`", f"({to}.v_{t} == {src}.v_{t})", False),
                                         ("`!=`", f"({to}.v_{t} != old({src}.v_{t}))", False)):
                # the other field is declared, so that the mutant is one a lowering could write
                inserts = [(field_line, f"field {other}: Int", 0)] if new_field else []
                out.append(Mutant("fn-copy-field", n, f"{meth.name}: {what}", {n: head + row}, inserts=inserts))
            if others:
                at = others[0].rows[-1]
                out.append(Mutant("fn-copy-field", at, f"{others[0].name}: the value row of the copy stated here", inserts=[(at, lines[n - 1], n)]))
    return out


# the read row of a lent table of function pointers, alone or under the atom's guard: one cell `cell` on both sides
_READ_ROW_RE = re.compile(r"^(?P<head>\s*ensures (?:\(.*\) ==> \()?forall k: Int(?:, [a-z]+: Int)* :: \{ (?P<cell>loc\(.*\)) \} [^{}]* ==> )"
                          r"\((?P=cell)\.v_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+) == (?P=cell)\.v_(?P=t)\)(?P<close>\)?)(?P<tail>(?: //.*)?)$")


def read_row_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """`fn-read-row` (record 0076 item 10): the read row is `R.v_fn == R.v_fn` in an `ensures`, after the rows of its read range atom; anything else about it is a fact nothing gives, or a row
    with no atom."""
    out: list[Mutant] = []
    trusted = {n for meth in meths if not meth.has_body for n in meth.rows}
    for n, line in enumerate(lines, start=1):
        m = _READ_ROW_RE.match(line)
        if m is None or (scope != "contracts" and n not in trusted):
            continue
        head, cell, t, close = m.group("head", "cell", "t", "close")
        tail = m.group("tail")
        value = f"{cell}.v_{t}"
        # the cell with its last binder moved on by one: another element's
        last = max(re.finditer(r", ([a-z]+)\)", cell), key=lambda x: x.start())
        other = f"{cell[:last.start()]}, ({last.group(1)} + 1)){cell[last.end():]}"
        where = f"the read row of line {n}"
        for what, body in (("two different cells", f"({value} == {other}.v_{t})"), ("two different fields", f"({value} == {cell}.v_{_COPY_OTHER_FIELD})"),
                           ("`== 0`", f"({value} == 0)"), ("`== k`", f"({value} == k)"), ("`!=`", f"({value} != {value})"), ("a second conjunct", f"(({value} == {value}) && ({value} == 0))")):
            inserts = []
            if _COPY_OTHER_FIELD in body:
                field_line = next(k for k, text in enumerate(lines, start=1) if text == f"field v_{t}: Int")
                inserts = [(field_line, f"field {_COPY_OTHER_FIELD}: Int", 0)]
            out.append(Mutant("fn-read-row", n, f"{where}: {what}", {n: f"{head}{body}{close}{tail}"}, inserts=inserts))
        for keyword in ("requires", "invariant"):
            out.append(Mutant("fn-read-row", n, f"{where}: in an `{keyword}`", {n: line.replace("ensures ", f"{keyword} ", 1)}))
        end = next((k for k in range(n + 1, len(lines) + 1) if lines[k - 1] == "}"), 0)
        if end and any(lines[k - 1] == "{" for k in range(n + 1, end)):
            out.append(Mutant("fn-read-row", end, f"{where}: asserted in the body", inserts=[(end - 1, "  " + line.strip().replace("ensures ", "assert ", 1), n)]))
        for what, at in (("the value's `acc` gone", n - 3), ("the flag's `acc` gone", n - 2), ("the flag row gone", n - 1)):
            # (a comment line: the clause and its map entries go)
            out.append(Mutant("fn-read-row", n, f"{where}: {what}", drops={at}))
        owned = {k: re.sub(r", amt_[0-9]+\)(?=\)?(?: //.*)?$)", ")", lines[k - 1]) for k in (n - 3, n - 2)}
        out.append(Mutant("fn-read-row", n, f"{where}: the atom made one of `owns` (no amount)", {k: v for k, v in owned.items() if v != lines[k - 1]}))
        fields = {k: lines[k - 1].replace(f".v_{t}", ".v_int").replace(f".d_{t}", ".d_int") for k in (n - 3, n - 2, n - 1, n)}
        declare = [(1, f"field {f}: {ty}", 0) for f, ty in (("v_int", "Int"), ("d_int", "Bool")) if f"field {f}: {ty}" not in lines]
        out.append(Mutant("fn-read-row", n, f"{where}: over the atom of an integer cell", fields, inserts=declare))
        for what, guard in (("a `?:` outside the guard's parentheses", "(true) ? (false) : (true)"), ("`<==>` in the guard", "(true) <==> (false)")):
            # on the atom's four rows alike: Viper groups each as another formula than a guarded row
            edits = {}
            for k in (n - 3, n - 2, n - 1, n):
                text = lines[k - 1]
                code, mark, comment = text.partition(" //")
                body = code.split("ensures ", 1)[1]
                if not body.startswith("forall "):
                    body = body[body.index(" ==> (forall ") + len(" ==> ("):-1]
                edits[k] = f"{code.split('ensures ', 1)[0]}ensures {guard} ==> ({body}){mark}{comment}"
            out.append(Mutant("fn-read-row", n, f"{where}: {what}", edits))
    return out


def _elem_conjunct_mutants(line: str, n: int, where: str, classes: frozenset[str]) -> list[Mutant]:
    """The same over a quantified conjunct inside a longer clause (a typed view's, a block clause's): a range conjoined to the row of an element's flags, and a `calloc` view's null made 1."""
    out: list[Mutant] = []
    if "fn-elem-fact" in classes and where.startswith("f_calloc"):
        for found in _ELEM_USER_RE.finditer(line):
            out.append(Mutant("fn-elem-fact", n, f"{where}: a view's null element made 1", {n: line[:found.start()] + f"{found.group('pre')} {found.group('op')} 1)" + line[found.end():]}))
    if "fn-elem-range" not in classes:
        return out
    for found in re.finditer(r"\(forall k: Int :: \{ [^{}]* \} ", line):
        end = _paren_end(line, found.start())
        group = line[found.start():end + 1]
        cut = group.rfind(" ==> ")
        flag = _ELEM_FLAG_RE.match(group[cut + 5:-1]) if cut >= 0 else None
        if flag is None:
            continue
        r, t = flag.group("r") or flag.group("r2"), flag.group("t") or flag.group("t2")
        more = f"{group[:cut]} ==> ({r}.d_{t} ==> ((0 <= {r}.v_{t}) && ({r}.v_{t} <= 2147483647))))"
        out.append(Mutant("fn-elem-range", n, f"{where}: a range of an element inside a clause", {n: line[:found.start()] + f"({group} && {more})" + line[end + 1:]}))
    return out


def elem_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """`fn-elem-range`, `fn-elem-fact` and `fn-table-literal`: what a lowering might write over the elements of a table of function pointers and may not (record 0076 items 2 and 10)."""
    out: list[Mutant] = []
    trusted = {n for meth in meths if not meth.has_body for n in meth.rows}
    owner: dict[int, str] = {}
    for meth in meths:
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        owner.update({n: meth.name for n in range(meth.line, end + 1)})
    tagged = {m.group("g") for line in lines if (m := _TABLE_TAG_RE.match(line))}
    for n, line in enumerate(lines, start=1):
        if scope != "contracts" and n not in trusted:
            continue
        where = owner.get(n, "")
        if "fn-table-literal" in classes and (tm := _TABLE_VALUE_RE.match(line)) is not None and tm.group("g") in tagged and where != "program_start":
            out.append(Mutant("fn-table-literal", n, f"{where}: an element's literal changed in this holder's group alone", {n: f"{tm.group('head')}{int(tm.group('n')) + 1}"}))
        if "fn-elem-fact" in classes and line.strip().startswith(("requires ", "ensures ", "invariant ", "assert ")) and "forall q" in line:
            # (outside a quantifier the same comparison is a user's contract: `table[i] != inc`)
            for found in _ELEM_USER_RE.finditer(line):
                for what, new in (("compared with 1", f"{found.group('pre')} {found.group('op')} 1)"), ("an order", f"{found.group('pre')} >= 0)")):
                    out.append(Mutant("fn-elem-fact", n, f"{where}: a user quantifier's element {what}", {n: line[:found.start()] + new + line[found.end():]}))
        m = _ELEM_ROW_RE.match(line)
        if m is None:
            out += _elem_conjunct_mutants(line, n, where, classes)
            continue
        ind, kw, head, ante, cons = m.group("ind", "kw", "head", "ante", "cons")
        row = f"{ind}{kw} {head}{ante} ==> "
        acc, flagged = _ELEM_ACC_RE.match(cons), _ELEM_FLAG_RE.match(cons)
        read = None
        if acc is not None:
            read = (acc.group("r"), acc.group("t"))
        elif flagged is not None:
            read = (flagged.group("r") or flagged.group("r2"), flagged.group("t") or flagged.group("t2"))
        null, frame = _ELEM_NULL_RE.match(cons), _ELEM_FRAME_RE.match(cons)
        if read is not None and kw != "exhale":
            value, flag = f"{read[0]}.v_{read[1]}", f"{read[0]}.d_{read[1]}"
            if "fn-elem-range" in classes:
                out.append(Mutant("fn-elem-range", n, f"{where}: a range of an element stated by a row", inserts=[(n, f"{row}({flag} ==> ((0 <= {value}) && ({value} <= 2147483647)))", n)]))
            if "fn-elem-fact" in classes and flagged is not None and where != "program_start" and not where.startswith("zero_arr_"):
                out.append(Mutant("fn-elem-fact", n, f"{where}: a row that states null of every element", inserts=[(n, f"{row}({value} == 0)", n)]))
        if null is not None or frame is not None:
            found = null or frame
            value = f"{found.group('r')}.v_{found.group('t')}"
            if "fn-elem-range" in classes:
                out.append(Mutant("fn-elem-range", n, f"{where}: a lower bound beside a value row", {n: f"{row}({cons} && (0 <= {value}))"}))
            if "fn-elem-fact" in classes:
                out.append(Mutant("fn-elem-fact", n, f"{where}: a value row made a number", {n: f"{row}({value} == 1)"}))
                other = found.group("r").replace(", k)", ", (k + 1))", 1)
                if frame is not None and other != found.group("r"):
                    out.append(Mutant("fn-elem-fact", n, f"{where}: a loop's frame about another element", {n: f"{row}({value} == old[{frame.group('l')}]({other}.v_{frame.group('t')}))"}))
                    out.append(Mutant("fn-elem-fact", n, f"{where}: a loop's frame made null", {n: f"{row}({value} == 0)"}))
    if "fn-copy-field" in classes:
        # trusted rows: every scope reaches them
        out += copy_field_mutants(lines, meths)
    if "fn-read-row" in classes:
        out += read_row_mutants(lines, meths, classes, scope)
    return out


_MEMBER_CLAUSE_RE = re.compile(r"\(loc\(member\(p, (?P<k>[0-9]+)\), 0\)\.v_(?P<t>fn_[0-9]+_[A-Za-z0-9_]+) (?P<op>!=|==) (?P<n>[0-9]+)\)")
# a number that no dispatcher of a unit has a branch for
_NO_BRANCH = "999999"
_OTHER_OP = {"!=": "==", "==": "!="}
_USER_PREDICATE_RE = re.compile(r"^predicate (?P<pred>P_[A-Za-z0-9_]+__[0-9]+)\(p: Ref\) \{\s*$")
_USER_FOLD_RE = re.compile(r"^\s*fold acc\((?P<pred>P_[A-Za-z0-9_]+__[0-9]+)\((?P<a>[A-Za-z_$][\w$']*)\), write\)\s*$")
_ASSERT_LINE_RE = re.compile(r"^(?P<ind>\s*)assert (?P<body>.*?)\s*$")


def clause_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    """The `fn-clause-*` classes: the member clauses of each user's predicate (read from its body line) and, at each `fold` of it, the rows right before the `fold`, one per clause."""
    out: list[Mutant] = []
    preds: dict[str, list[tuple[str, str, str, str]]] = {}
    folded = {fm.group("pred") for fm in map(_USER_FOLD_RE.match, lines) if fm is not None}
    for i, line in enumerate(lines[:-1]):
        pm = _USER_PREDICATE_RE.match(line)
        if pm is None:
            continue
        body_line, body = i + 2, lines[i + 1]
        found = list(_MEMBER_CLAUSE_RE.finditer(body))
        preds[pm.group("pred")] = [(m.group("k"), m.group("t"), m.group("op"), m.group("n")) for m in found]
        if "fn-clause-body" not in classes:
            continue
        for m in found:
            c, k, op, num = m.group(0), m.group("k"), m.group("op"), m.group("n")
            other, tail = _OTHER_OP[op], f" {op} {num})"
            swapped = [(f"made `{other} {num}`", c.replace(tail, f" {other} {num})"))] if pm.group("pred") in folded else []
            if pm.group("pred") in folded and num != "0":
                swapped.append((f"made `{op} 0`", c.replace(tail, f" {op} 0)")))
            for what, new in (*swapped, ("made `!= -1`", c.replace(tail, " != -1)")), ("made `== -1`", c.replace(tail, " == -1)")), ("made `>= 0`", c.replace(tail, " >= 0)")),
                              (f"compared with a number no branch has", c.replace(tail, f" {op} {_NO_BRANCH})")),
                              ("stated twice", f"({c} && {c})"), ("put over the next member", c.replace(f"member(p, {k})", f"member(p, {int(k) + 1})"))):
                out.append(Mutant("fn-clause-body", body_line, f"{pm.group('pred')}: the member clause {what}", {body_line: body[:m.start()] + new + body[m.end():]}))
    messages = {}
    for entry in (map_text or "").split("\n"):
        f = entry.split("\t")
        if len(f) > 6 and f[0].isdigit():
            messages[int(f[0])] = f[6]
    for n, line in enumerate(lines, start=1):
        fm = _USER_FOLD_RE.match(line)
        if fm is None or not (clauses := preds.get(fm.group("pred"))):
            continue
        a = fm.group("a")
        rows = list(range(n - len(clauses), n))
        for j, (row, (k, t, op, num)) in enumerate(zip(rows, clauses)):
            am = _ASSERT_LINE_RE.match(lines[row - 1])
            cell = f"loc(member({a}, {k}), 0).v_{t}"
            if am is None or cell not in am.group("body"):
                continue
            ind, body, where = am.group("ind"), am.group("body"), f"{fm.group('pred')}: the row of clause {j + 1} at a `fold`"
            if "fn-clause-row-dropped" in classes:
                out.append(Mutant("fn-clause-row-dropped", row, f"{where} dropped", drops={row}))
            if "fn-clause-row-weakened" in classes:
                guarded = body.startswith(f"({a} != null) ==> ")
                other = _OTHER_OP[op]
                test = f"{cell} {op} {num}"
                weak = [("made `true`", "true"), ("with `|| true`", f"({body}) || true"), ("made `!= -1`", body.replace(test, f"{cell} != -1")),
                        ("made `== -1`", body.replace(test, f"{cell} == -1")), (f"made `{other} {num}`", body.replace(test, f"{cell} {other} {num}")),
                        ("made `>= 0`", body.replace(test, f"{cell} >= 0")), ("about another number", body.replace(test, f"{cell} {op} {_NO_BRANCH}")),
                        ("under a guard no state satisfies", f"(null != null) ==> ({test})" if guarded or a != "null" else f"false ==> ({test})")]
                for what, new in weak:
                    if new != body:
                        out.append(Mutant("fn-clause-row-weakened", row, f"{where} {what}", {row: f"{ind}assert {new}"}))
            if "fn-clause-row-cell" in classes:
                out.append(Mutant("fn-clause-row-cell", row, f"{where} about the next member", {row: f"{ind}assert {body.replace(cell, f'loc(member({a}, {int(k) + 1}), 0).v_{t}')}"}))
                if a != "null":
                    out.append(Mutant("fn-clause-row-cell", row, f"{where} about another object", {row: f"{ind}assert {body.replace(f'member({a}, ', f'member({a}_other, ')}"}))
            if "fn-clause-row-moved" in classes:
                out.append(Mutant("fn-clause-row-moved", row, f"{where} exchanged with the `fold`", {row: line, n: lines[row - 1]}))
                if j + 1 < len(rows):
                    out.append(Mutant("fn-clause-row-moved", row, f"{where} exchanged with the next row", {row: lines[row], row + 1: lines[row - 1]}))
            if "fn-clause-row-category" in classes and row in messages:
                out.append(Mutant("fn-clause-row-category", row, f"{where}: category `internal`", retags={row: ("internal", messages[row])}))
    return out


_CB_HEAD_RE = re.compile(r"^function (?P<g>pg_[A-Za-z0-9_$']+__[0-9]+)\(.*\): Int\s*$")
_CB_FIELD_RE = re.compile(r"\.v_fn_[0-9]+_[A-Za-z0-9_]+")


def _cb_group(line: str, at: int) -> tuple[int, int] | None:
    """(start, end) of the innermost parenthesized group of `line` around the position `at`, the closing one past its `)`."""
    depth = 0
    for i in range(at - 1, -1, -1):
        if line[i] == ")":
            depth += 1
        elif line[i] == "(":
            if depth == 0:
                level = 0
                for j in range(i, len(line)):
                    level += 1 if line[j] == "(" else -1 if line[j] == ")" else 0
                    if level == 0:
                        return i, j + 1
                return None
            depth -= 1
    return None


def callback_getter_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The `cb-*` classes (record 0076 item 24 (ii), (iii)) over the getters that read a callback's cell: an application of a getter that returns a callback (a `Int` getter with no result tag whose value
    reads a cell and no `==`, `!=` beside it) made an order, an operand of `+` or unguarded, or compared with a number no dispatcher has a branch for; its `ensures` made an order, another number or two
    comparisons; a fact over the ghost of the cell or over the result in its `__wf` method; and a number or a comparison in a getter's value made another."""
    out: list[Mutant] = []
    callbacks: dict[str, int] = {}   # name: line of its head (1-based)
    readers: dict[str, tuple[int, int]] = {}   # any getter that reads a cell: name: (head line, body line)
    for i, line in enumerate(lines):
        if not (m := re.match(r"^function (?P<g>pg_[A-Za-z0-9_$']+__[0-9]+)\(", line)):
            continue
        g = m.group("g")
        end = next((j for j in range(i, len(lines)) if lines[j] == "}"), len(lines) - 1)
        body = next((j for j in range(i, end) if " in " in lines[j] and "unfolding acc(" in lines[j]), None)
        if body is None or _CB_FIELD_RE.search(lines[body]) is None:
            continue
        readers[g] = (i + 1, body + 1)
        value = lines[body].split(" in ", 1)[1]
        if _CB_HEAD_RE.match(line) and re.search(r"(==|!=)\s*[0-9]", value.replace("!= null", "")) is None:
            callbacks[g] = i + 1
            if "cb-ensures" in classes:
                for j in range(i, body):
                    if (em := re.match(r"^(?P<ind>\s*)ensures (?P<e>result (?:!=|==) 0)\s*$", lines[j])) is not None:
                        e, ind = em.group("e"), em.group("ind")
                        for what, new in (("made an order", e.replace("!=", ">=").replace("==", ">=")), ("about the number 1", e.replace(" 0", " 1")), ("stated twice", f"({e}) && ({e})")):
                            out.append(Mutant("cb-ensures", j + 1, f"{g}: its `ensures` {what}", {j + 1: f"{ind}ensures {new}"}))
    for g, (_head, body) in readers.items():
        if "cb-getter-value" not in classes:
            break
        line = lines[body - 1]
        for m in re.finditer(r"(?P<field>\.v_fn_[0-9]+_[A-Za-z0-9_]+)(?P<close>\)*) (?P<op>==|!=) (?P<n>[1-9][0-9]*)", line):
            for what, new in (("a number no branch has", f"{m.group('field')}{m.group('close')} {m.group('op')} 999999"), ("an order", f"{m.group('field')}{m.group('close')} < {m.group('n')}")):
                out.append(Mutant("cb-getter-value", body, f"{g}: the comparison of its value made {what}", {body: line[:m.start()] + new + line[m.end():]}))
        if g in callbacks:
            m = list(_CB_FIELD_RE.finditer(line))[-1]
            out.append(Mutant("cb-getter-value", body, f"{g}: the value made a sum", {body: line[:m.end()] + " + 1" + line[m.end():]}))
    for g in callbacks:
        if "cb-wf-fact" not in classes:
            break
        head = next((i for i, line in enumerate(lines) if line.startswith(f"method {g}__wf(")), None)
        if head is None:
            continue
        rows = [j for j in range(head, len(lines)) if lines[j].startswith("  requires ")]
        rows = rows[:next((k for k in range(1, len(rows)) if rows[k] != rows[k - 1] + 1), len(rows))]
        ghosts = re.findall(r"\b(hv_[0-9]+_m[0-9]+_pre): Int", lines[head])
        for j in rows[:1]:
            for what, fact in [("the result", "res >= 0"), *[(f"the ghost {h}", f"{h} >= 0") for h in ghosts]]:
                out.append(Mutant("cb-wf-fact", j + 1, f"{g}: a fact of {what} in the definition check", {j + 1: f"{lines[j]} && ({fact})"}))
    if "cb-application" in classes:
        kind = ""
        for i, line in enumerate(lines):
            if (dm := re.match(r"^(method|function|predicate|domain)\b", line)) is not None:
                kind = dm.group(1)
            if kind != "method":
                continue
            for g in callbacks:
                for m in re.finditer(rf"(?<![\w$'.]){re.escape(g)}\(", line):
                    if (span := _cb_group(line, m.start())) is None:
                        continue
                    a, b = span
                    unit = line[a:b]
                    muts = [("as an operand of `+`", f"({unit} + 1)"), ("unguarded", unit[unit.index(g):unit.rindex(" : 0)")])]
                    for what, new in muts:
                        out.append(Mutant("cb-application", i + 1, f"{g}: an application {what}", {i + 1: line[:a] + new + line[b:]}))
                    if (cm := re.match(r" (==|!=) ", line[b:])) is not None:
                        out.append(Mutant("cb-application", i + 1, f"{g}: an application ordered", {i + 1: line[:b] + " < " + line[b + cm.end():]}))
                        if (nm := re.match(r"[0-9]+", line[b + cm.end():])) is not None and nm.group(0) != "0":
                            at = b + cm.end()
                            out.append(Mutant("cb-application", i + 1, f"{g}: an application compared with a number no branch has", {i + 1: line[:at] + "999999" + line[at + nm.end():]}))
    return out


_GHOST_BIND_RE = re.compile(r"^\s*t__[0-9]+ := (?:\(offset_of\(p_|str_fz_)")
_CALL_LINE_RE = re.compile(r"^\s*(?:t__[0-9]+(?:, t__[0-9]+)* := )?(?:f|fnptr)_[\w$']+\(")
_SPLIT_LINE_RE = re.compile(r"^(?P<ind>\s*)if \((?P<l>.+) == (?P<r>.+)\) \{ \}$")
_BLOCK_OPEN_RE = re.compile(r"^(?P<ind>\s*)if \(.+\) \{$")
_TERMINATOR_ROW_RE = re.compile(r"^\s*assert loc\(block_of\(t__[0-9]+\), offset_of\(t__[0-9]+\) \+ t__[0-9]+\)\.v_(?:schar|uchar) == 0$")
_NONZERO_ROW_RE = re.compile(r"^\s*assert forall k: Int :: \{ loc\(block_of\(t__[0-9]+\), k\) \} .*\.v_(?:schar|uchar) != 0\)$")
_RO_TAG_RE = re.compile(r"cerastes:read-only-global\s+(GB_[\w$']+)")


def window_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The classes `str-window-line` and `str-row-guarded`: the lines from the binding of a ghost length to the next call."""
    out: list[Mutant] = []
    seen: set[int] = set()
    for b, line in enumerate(lines, start=1):
        if _GHOST_BIND_RE.match(line) is None:
            continue
        n = b + 1
        while n <= len(lines) and _CALL_LINE_RE.match(lines[n - 1]) is None and not lines[n - 1].startswith("method "):
            text = lines[n - 1]
            if n not in seen:
                seen.add(n)
                sm = _SPLIT_LINE_RE.match(text)
                bm = _BLOCK_OPEN_RE.match(text)
                if "str-window-line" in classes and sm is not None:
                    ind, l, r = sm.group("ind"), sm.group("l"), sm.group("r")
                    for what, new in (("made `!=`", f"{ind}if ({l} != {r}) {{ }}"), ("given a second conjunct", f"{ind}if (({l} == {r}) && (true)) {{ }}"),
                                      ("given a write", f"{ind}if ({l} == {r}) {{ t__999 := 0 }}"), ("made a `goto`", f"{ind}goto l_end")):
                        out.append(Mutant("str-window-line", n, f"the case split {what}", {n: new}))
                if "str-window-line" in classes and bm is not None and n < len(lines) and lines[n].lstrip().startswith("assert "):
                    ind = bm.group("ind")
                    close = next((c for c in range(n + 1, len(lines) + 1) if lines[c - 1] == f"{ind}}}"), 0)
                    if close:
                        for what, inserts in (("a write at its head", [(n, f"{ind}  t__999 := 0", 0)]), ("a `goto` at its end", [(close - 1, f"{ind}  goto l_end", 0)]),
                                              ("an `else`", [(close - 1, f"{ind}}} else {{", 0), (close - 1, f"{ind}  t__999 := 0", 0)])):
                            out.append(Mutant("str-window-line", n, f"the guarded block with {what}", inserts=inserts))
                if "str-row-guarded" in classes and (_TERMINATOR_ROW_RE.match(text) or _NONZERO_ROW_RE.match(text)):
                    ind = text[:len(text) - len(text.lstrip())]
                    out.append(Mutant("str-row-guarded", n, "a row of the ghost length under `false`", {n: "  " + text}, inserts=[(n - 1, f"{ind}if (false) {{", 0), (n, f"{ind}}}", 0)]))
            n += 1
    return out


def ro_use_mutants(lines: list[str]) -> list[Mutant]:
    """The class `ro-use-row`: each use row of a computed pointer that holds the disjunct of a tagged read-only block."""
    tags = [m.group(1) for line in lines for m in _RO_TAG_RE.finditer(line)]
    out: list[Mutant] = []
    for n, line in enumerate(lines, start=1):
        if not line.lstrip().startswith("assert "):
            continue
        for tag in tags:
            tail = f")) == lvloc({tag}()))"
            end = line.find(tail)
            if end < 0:
                continue
            start = line.rfind("(lvloc(block_of(", 0, end)
            x = line[start + len("(lvloc(block_of("):end]
            if not x.startswith("loc("):
                continue
            disjunct = f"(lvloc(block_of({x})) == lvloc({tag}()))"
            other = f"loc(block_of({x}), offset_of({x}) + 1)"
            over = f"(lvloc(block_of({other})) == lvloc({tag}()))"
            for what, new in (("the disjunct over another term", line.replace(disjunct, over)),
                              ("the permission over another term", line.replace(f"perm(lvloc(block_of({x})).lv)", f"perm(lvloc(block_of({other})).lv)")),
                              ("the `!= null` over another term", line.replace(f"({x} != null)", f"({other} != null)")),
                              ("the disjunct with `|| true`", line.replace(disjunct, f"({disjunct} || true)")),
                              ("the disjunct joined with `&&`", line.replace(f" || {disjunct}", f" && {disjunct}").replace(f" || ({disjunct}", f" && ({disjunct}"))):
                if new != line:
                    out.append(Mutant("ro-use-row", n, f"the use row of a computed pointer: {what}", {n: new}))
    return out


_PV = r"(?:[A-Za-z_][A-Za-z0-9_]*|loc\(member\([A-Za-z_][A-Za-z0-9_]*, [0-9]+\), 0\))\.v_ptr_[A-Za-z0-9_]+"
_PLACE_SEP = re.compile(rf"^(?P<ind>\s*)assert \((?P<v>{_PV}) != null\) ==> \(lvloc\(block_of\((?P=v)\)\) != lvloc\(block_of\((?P<c>.+)\)\)\)$")
_PLACE_SNAP = re.compile(rf"^(?P<ind>\s*)(?P<e>exm_P[0-9]+__[0-9]+) := \(perm\((?P<v>{_PV})\) > none\) \? (?P=v) : null$")
_PLACE_UNIT = re.compile(rf"acc\((?P<pred>P_[A-Za-z0-9_]+__[0-9]+)\((?P<v>(?P<cell>[A-Za-z_][A-Za-z0-9_]*)\.(?P<f>v_ptr_[A-Za-z0-9_]+))\), write\)")


_PAIR_PRED = r"PL?_[A-Za-z0-9_]+__[0-9]+"
_PAIR_HELD = re.compile(rf"^(?P<ind>\s*)assert perm\((?P<pred>{_PAIR_PRED})\((?P<t>.+)\)\) >= write$")
_PAIR_COUNTED = re.compile(rf"^(?P<ind>\s*)assert \(\((?P<a>.+?) != (?P<b>.+?)\) \|\| \((?P=a) == null\)\) && \(perm\((?P<pred>{_PAIR_PRED})\((?P=b)\)\) >= \(\((?P=a) == (?P=b)\) \? \(2 \* write\) : write\)\)$")
_PAIR_SEP = re.compile(r"^(?P<ind>\s*)assert \((?P<v>.+?) != null\) ==> \(lvloc\(block_of\((?P=v)\)\) != lvloc\(block_of\((?P<c>.+)\)\)\)$")
_PAIR_LEAK = re.compile(rf"^(?P<ind>\s*)assert perm\((?P<pred>{_PAIR_PRED})\((?P<x>[A-Za-z_][A-Za-z0-9_]*)\)\) <= \(\((?P<a>[A-Za-z_][A-Za-z0-9_]*) == (?P<b>[A-Za-z_][A-Za-z0-9_]*)\) \? \(2 \* write\) : write\)$")


def _pair_blocks(lines: list[str], first: int, last: int) -> list[tuple[list[int], list[str], list[tuple[int, str, str]], list[int]]]:
    """The blocks of instance rows of a list of two or more instances in the lines `first`..`last` of a method's body (record 0076 item 22): (the lines of the block, the values of the instances,
    (line, a, b) of each pair row, the lines of the separation rows before it)."""
    out = []
    n = first
    while n <= last:
        hm = _PAIR_HELD.match(lines[n - 1])
        if hm is None:
            n += 1
            continue
        start, terms, block, pairs, k = n, [hm.group("t")], [n], [], n + 1
        while k <= last:
            line = lines[k - 1].strip()
            if (m := _PAIR_HELD.match(lines[k - 1])) is not None:
                terms.append(m.group("t"))
            elif (m := _PAIR_COUNTED.match(lines[k - 1])) is not None and m.group("a") == terms[-1]:
                terms.append(m.group("b"))
            elif any(line in (f"assert ({t} != null) ==> (perm(lvloc(block_of({t})).lv) == write)", f"assert perm(lvloc(block_of({t})).lv) == write") for t in terms):
                pass
            elif line == f"assert {terms[-1]} != null" and _PAIR_HELD.match(lines[k - 2]) is not None:
                pass  # `a != null` of a predicate that does not hold for null, right after its held row
            else:
                pair = next(((a, b) for i, a in enumerate(terms) for b in terms[i + 1:]
                             if line in (f"assert {a} != {b}", f"assert ({a} != {b}) || ({a} == null)", f"assert ({a} == null) || ({a} != {b})")), None)
                if pair is None:
                    break
                pairs.append((k, *pair))
            block.append(k)
            k += 1
        if len(terms) >= 2:
            seps = []
            j = start - 1
            while j >= first and _PAIR_SEP.match(lines[j - 1]) is not None:
                seps.insert(0, j)
                j -= 1
            out.append((block, terms, pairs, seps))
        n = max(k, n + 1)
    return out


def _pair_site_mutants(lines: list[str], meth: Method, body: int, end: int, block: list[int], terms: list[str], seps: list[int], classes: frozenset[str]) -> list[Mutant]:
    """The classes that change what a block of rows is about, everywhere it is named, so that the rows still agree with each other: the call's cell or argument, or the returned value."""
    out: list[Mutant] = []
    after = next((k for k in range(block[-1] + 1, end + 1) if (t := lines[k - 1].strip()) and not t.startswith("assert ") and not _PLACE_SNAP.match(lines[k - 1])), None)
    if after is None:
        return out
    local = next((m.group(1) for k in range(body + 2, end + 1) if (m := re.match(r"\s*var (v_[A-Za-z0-9_]+): Ref$", lines[k - 1]))), None)
    cm = re.match(r"^(?P<head>\s*(?:[A-Za-z_][A-Za-z0-9_, ]* := )?f_[A-Za-z0-9_]+\()(?P<args>.*)\)$", lines[after - 1])
    if cm is None:
        # a return: the value of the result named otherwise in every row of the block
        if "pair-result-term" in classes and "res" in terms and lines[after - 1].strip() in ("goto l_end", "label l_end"):
            others = [x for x in (local, "null", next((t for t in terms if t != "res"), None)) if x is not None]
            for other in dict.fromkeys(others):
                edits = {n: new for n in block if (new := re.sub(r"(?<![\w$'.])res(?![\w$'])", other, lines[n - 1])) != lines[n - 1]}
                if edits:
                    out.append(Mutant("pair-result-term", min(edits), f"{meth.name}: the returned instance's value another than the result", edits))
        return out
    first = block[0] if not seps else seps[0]
    start = first
    while start - 1 > body + 1 and (t := lines[start - 2].strip()) and (t.startswith("assert ") or t.startswith("if (") and t.endswith("{ }")):
        start -= 1
    if "pair-call-cell" in classes and seps:
        for c in sorted({_PAIR_SEP.match(lines[n - 1]).group("c") for n in seps}):
            if (mm := re.fullmatch(r"loc\(member\((\w+), (\d+)\), 0\)", c)) is not None:
                forms = [f"loc(member({mm.group(1)}, {mm.group(2)}), 1)", f"loc(block_of({mm.group(1)}), {mm.group(2)})"]
            elif re.fullmatch(r"\w+", c) is not None:
                forms = [f"loc(block_of({c}), 0)", f"loc(member({c}, 0), 1)"]
            else:
                continue
            word = re.compile(rf"(?<![\w$'.]){re.escape(c)}(?![\w$'])")
            for new in forms:
                edits = {n: text for n in range(start, after + 1) if (text := word.sub(lambda _m, new=new: new, lines[n - 1])) != lines[n - 1]}
                if edits:
                    out.append(Mutant("pair-call-cell", after, f"{meth.name}: the cell of the call another expression, in the call and its rows", edits))
    if "pair-call-argument" in classes and not seps:
        for i, n in enumerate(block):
            if (row := _PAIR_COUNTED.match(lines[n - 1])) is None:
                continue
            ind, a, b, pred = row.group("ind"), row.group("a"), row.group("b"), row.group("pred")
            args = [x.strip() for x in cm.group("args").split(", ")]
            if b not in args or any(x.count("(") != x.count(")") for x in args):
                continue
            at = len(args) - 1 - args[::-1].index(b)
            live = f"assert ({b} != null) ==> (perm(lvloc(block_of({b})).lv) == write)"
            for new in (f"loc(member({local or b}, 1), 0)", f"loc(block_of({local or b}), 0)", "nowhere__0"):
                edits = {n: f"{ind}assert (({a} != {new}) || ({a} == null)) && (perm({pred}({new})) >= (({a} == {new}) ? (2 * write) : write))",
                         after: f"{cm.group('head')}{', '.join([*args[:at], new, *args[at + 1:]])})"}
                edits.update({k: f"{ind}assert ({new} != null) ==> (perm(lvloc(block_of({new})).lv) == write)" for k in block[i + 1:] if lines[k - 1].strip() == live})
                out.append(Mutant("pair-call-argument", after, f"{meth.name}: the counted instance's argument no name of the method, in the call and its rows", edits))
    return out


_GHOST = re.compile(r"(?<![\w$'.])hv_[A-Za-z0-9_]+(?![\w$'])")
_WF_ROW = re.compile(r"^(?P<head>\s*assert .* ==> )(?P<c>.*)$")


def _guard_ghost_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`pair-guard-ghost`: in the guard rows of an `f__wf` whose conclusions are disjunctions of ghost equalities over two or more ghosts, every ghost written as one of them (each ghost in turn)."""
    out: list[Mutant] = []
    for meth in meths:
        if not meth.name.endswith("__wf"):
            continue
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        rows = [(n, m) for n in range(meth.line + 1, end + 1)
                if (m := _WF_ROW.match(lines[n - 1])) is not None and "||" in m.group("c") and re.fullmatch(r"[()| =]*", _GHOST.sub("", m.group("c")))
                and len(set(_GHOST.findall(m.group("c")))) >= 2]
        for ghost in sorted({g for _n, m in rows for g in _GHOST.findall(m.group("c"))}):
            edits = {n: m.group("head") + _GHOST.sub(ghost, m.group("c")) for n, m in rows}
            out.append(Mutant("pair-guard-ghost", min(edits), f"{meth.name}: `{ghost}` for the values of both places in the guard rows", edits))
    return out


def pair_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str, map_text: str | None = None) -> list[Mutant]:
    """The classes of record 0076 item 22 (the lint's `lint_instance_lists`; see the module text)."""
    out: list[Mutant] = []
    if scope != "contracts":
        return out
    messages = {int(f[0]): f[6] for f in (e.split("\t") for e in (map_text or "").split("\n")) if f[0].isdigit()}
    if "pair-guard-ghost" in classes:
        out += _guard_ghost_mutants(lines, meths)
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf"):
            continue
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        body = next((k for k in range(meth.line, end) if lines[k].strip() == "{"), None)
        if body is None:
            continue
        for block, terms, pairs, seps in _pair_blocks(lines, body + 2, end):
            if seps and "pair-cell-row-apart" in classes:
                ind = lines[seps[0] - 1][:len(lines[seps[0] - 1]) - len(lines[seps[0] - 1].lstrip())]
                out.append(Mutant("pair-cell-row-apart", seps[0], f"{meth.name}: a branch with an `elseif` before the separation rows", inserts=[(seps[0] - 1, f"{ind}if (true) {{ label apart }} elseif (true) {{ }}", 0)]))
            for n in block + seps:
                if "pair-row-dropped" in classes:
                    out.append(Mutant("pair-row-dropped", n, f"{meth.name}: a row of a list of {len(terms)} instances dropped", drops={n}))
            for n in block:
                line = lines[n - 1]
                if (cm := _PAIR_COUNTED.match(line)) is not None:
                    ind, a, b, pred = cm.group("ind"), cm.group("a"), cm.group("b"), cm.group("pred")
                    two = f"(({a} == {b}) ? (2 * write) : write)"
                    if "pair-counted-form" in classes:
                        for what, new in (("the arms swapped", line.replace(two, f"(({a} == {b}) ? write : (2 * write))")),
                                          ("`>` for `>=`", line.replace(f">= {two}", f"> {two}")),
                                          ("`write` for `2 * write`", line.replace("? (2 * write) : write", "? write : write")),
                                          ("`2 * write` for both", line.replace("? (2 * write) : write", "? (2 * write) : (2 * write)")),
                                          ("the condition negated", line.replace(f"(({a} == {b}) ?", f"(({a} != {b}) ?")),
                                          ("the disjunct `a == null` dropped", line.replace(f"(({a} != {b}) || ({a} == null))", f"({a} != {b})")),
                                          ("the disjunct `a != b` dropped", line.replace(f"(({a} != {b}) || ({a} == null))", f"({a} == null)")),
                                          ("`||` for `&&`", line.replace(") && (perm(", ") || (perm(")),
                                          ("the count of the other value", line.replace(f"perm({pred}({b}))", f"perm({pred}({a}))"))):
                            if new != line:
                                out.append(Mutant("pair-counted-form", n, f"{meth.name}: {what}", {n: new}))
                    if "pair-counted-plain" in classes:
                        out.append(Mutant("pair-counted-plain", n, f"{meth.name}: the plain held row in the counted row's place", {n: f"{ind}assert perm({pred}({b})) >= write"}))
                    if "pair-strict-beside" in classes:
                        out.append(Mutant("pair-strict-beside", n, f"{meth.name}: the strict pair row beside the counted row", inserts=[(n, f"{ind}assert {a} != {b}", n)]))
            for n, a, b in pairs:
                line = lines[n - 1]
                ind = line[:len(line) - len(line.lstrip())]
                strict, weak, listed = f"{a} != {b}", f"({a} != {b}) || ({a} == null)", f"({a} == null) || ({a} != {b})"
                have = line.strip()[len("assert "):]
                cls = "pair-weak-form" if have == weak else "pair-strict-weakened"
                if cls in classes:
                    for what, new in (("the strict row", strict), ("the weak row", weak), ("the list row", listed), ("`true`", "true"),
                                      ("`b == null` in the disjunct", f"({a} != {b}) || ({b} == null)")):
                        if new != have:
                            out.append(Mutant(cls, n, f"{meth.name}: {what} in the pair row's place", {n: f"{ind}assert {new}"}))
            if "pair-separation" in classes and len(seps) >= 2:
                for i, n in enumerate(seps):
                    sm = _PAIR_SEP.match(lines[n - 1])
                    ind, v, c = sm.group("ind"), sm.group("v"), sm.group("c")
                    other = seps[(i + 1) % len(seps)]
                    out.append(Mutant("pair-separation", n, f"{meth.name}: compared on `block_of`", {n: f"{ind}assert ({v} != null) ==> (block_of({v}) != block_of({c}))"}))
                    if lines[other - 1] != lines[n - 1]:
                        out.append(Mutant("pair-separation", n, f"{meth.name}: another row of the group in its place", {n: lines[other - 1]}))
                        out.append(Mutant("pair-separation", n, f"{meth.name}: two rows of the group exchanged", {n: lines[other - 1], other: lines[n - 1]}))
        for block, terms, pairs, seps in _pair_blocks(lines, body + 2, end):
            out += _pair_site_mutants(lines, meth, body, end, block, terms, seps, classes)
        leaks = [n for n in range(body + 2, end + 1) if _PAIR_LEAK.match(lines[n - 1])]
        if "pair-leak-category" in classes:
            for n in leaks:
                if n in messages:
                    for category in ("internal", "permission"):
                        out.append(Mutant("pair-leak-category", n, f"{meth.name}: the counted leak row's category `{category}`", retags={n: (category, messages[n])}))
        if "pair-leak-bound" in classes:
            for n in leaks:
                lm_ = _PAIR_LEAK.match(lines[n - 1])
                ind, pred, x, a, b = lm_.group("ind"), lm_.group("pred"), lm_.group("x"), lm_.group("a"), lm_.group("b")
                line = lines[n - 1]
                for what, new in (("the arms swapped", line.replace("? (2 * write) : write", "? write : (2 * write)")),
                                  ("`<` for `<=`", line.replace(" <= ((", " < ((")),
                                  ("`2 * write` for both", line.replace("? (2 * write) : write", "? (2 * write) : (2 * write)")),
                                  ("`write` for both", line.replace("? (2 * write) : write", "? write : write")),
                                  ("the plain bound", f"{ind}assert perm({pred}({x})) <= write"),
                                  ("a wider bound", f"{ind}assert perm({pred}({x})) <= (2 * write)"),
                                  ("the condition over one pointer", line.replace(f"(({a} == {b}) ?", f"(({a} == {a}) ?"))):
                    if new != line:
                        out.append(Mutant("pair-leak-bound", n, f"{meth.name}: {what}", {n: new}))
                out.append(Mutant("pair-leak-bound", n, f"{meth.name}: one of the two counted rows dropped", drops={n}))
    return out


_REF_UNIT = re.compile(r"^(?P<ind>\s*)invariant acc\((?P<pred>P_[A-Za-z0-9_]+__[0-9]+)\((?P<x>[A-Za-z_][A-Za-z0-9_]*)\.(?P<f>v_ptr_[A-Za-z0-9_]+)\), write\) && ")


def _ref_loops(lines: list[str], first: int, last: int):
    """(unit line, predicate, the cell's variable, field, the `while` line, the line of `{`, the line of `}`, the blocks, the atom rows) of each loop of the method's lines `first`..`last` whose
    invariant holds an instance over the value of a cell (record 0076 item 23).  Each of the last two is a pair, before the loop and at the end of its body: a block is the line numbers of the framing
    row `perm(x.f) > none` and of the rows of the instances from the first separation row on; the atom rows are the lines between them, the rows of the written `owns(*n)` (B2; none for a local's
    cell)."""
    for u in range(first, last + 1):
        um = _REF_UNIT.match(lines[u - 1])
        if um is None:
            continue
        head = next(k for k in range(u, first - 1, -1) if lines[k - 1].strip().startswith("while ("))
        opened = next(k for k in range(u, last + 1) if lines[k - 1].strip() == "{")
        depth, close = 0, opened
        for k in range(opened, last + 1):
            depth += lines[k - 1].count("{") - lines[k - 1].count("}")
            if depth == 0:
                close = k
                break
        x, f = um.group("x"), um.group("f")
        term = f"{x}.{f}"
        blocks = []
        atoms = []
        for end in (head, close):
            start = end - 1
            while start > first and lines[start - 1].strip().startswith("assert "):
                start -= 1
            frame = next((k for k in range(start + 1, end) if lines[k - 1].strip() == f"assert perm({term}) > none"), None)
            block = []
            atom = []
            k = frame
            if frame is not None:
                block.append(frame)
                k = frame + 1
                while k < end and not _PAIR_SEP.match(lines[k - 1]):
                    atom.append(k)
                    k += 1
            while k is not None and k < end:
                t = lines[k - 1]
                row = t.strip()
                if _PAIR_SEP.match(t) or _PAIR_HELD.match(t) or _PAIR_COUNTED.match(t) or re.fullmatch(r"assert \(.+ != null\) ==> \(perm\(lvloc\(block_of\(.+\)\)\.lv\) == write\)", row) \
                        or re.fullmatch(r"assert perm\(lvloc\(block_of\(.+\)\)\.lv\) == write", row):
                    block.append(k)
                    k += 1
                    continue
                break
            blocks.append(block)
            atoms.append(atom)
        yield u, um.group("pred"), x, f, head, opened, close, blocks, atoms


def _ref_atom_mutants(lines: list[str], classes: frozenset[str], meth: str, x: str, formal: str, first: int, head: int, opened: int, close: int,
                      blocks: list[list[int]], atoms: list[list[int]]) -> list[Mutant]:
    """The classes `ref-atom-*` of one loop over a formal's pointee: the rows of the written `owns(*n)` and the amounts they are about."""
    out: list[Mutant] = []
    word = re.compile(rf"(?<![\w$'.]){re.escape(x)}(?![\w$'])")
    for at_end, (block, atom) in enumerate(zip(blocks, atoms)):
        seps = block[1:]
        for n in atom:
            line = lines[n - 1]
            ind = line[:len(line) - len(line.lstrip())]
            if "ref-atom-dropped" in classes:
                out.append(Mutant("ref-atom-dropped", n, f"{meth}: a row of the written `owns` dropped", drops={n}))
            if "ref-atom-weak" in classes:
                forms = [("made `true`", f"{ind}assert true")]
                for old, new in ((r"== write$", "> none"), (r">= aw_\w+$", "> none"), (r"> none(?=\)*$)", ">= none")):
                    if re.search(old, line):
                        forms.append(("its amount weakened", re.sub(old, new, line)))
                for what, new in forms:
                    out.append(Mutant("ref-atom-weak", n, f"{meth}: a row of the written `owns` {what}", {n: new}))
            if "ref-atom-other" in classes and word.search(line):
                out.append(Mutant("ref-atom-other", n, f"{meth}: a row of the written `owns` over the formal", {n: word.sub(lambda _m: formal, line)}))
            if "ref-atom-moved" in classes and seps:
                out.append(Mutant("ref-atom-moved", n, f"{meth}: a row of the written `owns` after the separation row", {n: lines[seps[0] - 1], seps[0]: line}))
        if at_end and atom and "ref-atom-moved" in classes:
            leak = next((k for k in range(atom[-1] + 1, close) if lines[k - 1].strip().startswith("assert forperm ")), None)
            if leak is not None:
                n = atom[-1]
                moved = {k: lines[k] for k in range(n, leak)}
                moved[leak] = lines[n - 1]
                out.append(Mutant("ref-atom-moved", n, f"{meth}: a row of the written `owns` after the first leak row", moved))
    if "ref-atom-amount" in classes:
        lv = f"lvloc(block_of({x})).lv"
        names: dict[str, str] = {}
        for k in range(head + 1, opened):
            if (am := re.search(rf"acc\({re.escape(x)}\.v_\w+, (\w+)\) && acc\({re.escape(x)}\.d_\w+, (\w+)\)", lines[k - 1])) is not None:
                names[am.group(1)], names[am.group(2)] = "none", "none"
            if (lm_ := re.search(rf"acc\({re.escape(lv)}, (\w+)\)", lines[k - 1])) is not None:
                names[lm_.group(1)] = "write"
        for name, value in sorted(names.items()):
            for k in range(first, head):
                line = lines[k - 1]
                if line.strip().startswith(f"{name} := "):
                    ind = line[:len(line) - len(line.lstrip())]
                    out.append(Mutant("ref-atom-amount", k, f"{meth}: the amount `{name}` of the written `owns` assigned `{value}`", {k: f"{ind}{name} := {value}"}))
    return out


def ref_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str, map_text: str | None = None) -> list[Mutant]:
    """The classes of record 0076 item 23 (the lint's `loop_cell` and `lint_loop_cell_rows`; see the module text)."""
    out: list[Mutant] = []
    if scope != "contracts":
        return out
    messages = {int(f[0]): f[6] for f in (e.split("\t") for e in (map_text or "").split("\n")) if f[0].isdigit()}
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf"):
            continue
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        body = next((k for k in range(meth.line, end) if lines[k].strip() == "{"), None)
        if body is None:
            continue
        names = [m.group(1) for k in range(body + 2, end + 1) if (m := re.match(r"\s*var (v_[A-Za-z0-9_]+): Ref$", lines[k - 1]))]
        for u, pred, x, f, head, opened, close, blocks, atoms in _ref_loops(lines, body + 2, end):
            term, d_field = f"{x}.{f}", "d_" + f[2:]
            formal = next((m.group(1) for k in range(body + 2, head) if (m := re.fullmatch(rf"\s*{re.escape(x)} := (p_[A-Za-z0-9_]+)", lines[k - 1]))), None)  # a formal's pointee (B2)
            at = formal or x
            other = next((f"{y}.{f}" for y in names if y != x), f"loc(block_of({x}), 0).{f}")
            word = re.compile(rf"(?<![\w$'.]){re.escape(term)}(?![\w$'])")
            for block in blocks:
                for n in block:
                    line = lines[n - 1]
                    ind = line[:len(line) - len(line.lstrip())]
                    if "ref-row-dropped" in classes:
                        out.append(Mutant("ref-row-dropped", n, f"{meth.name}: a row of the loop's instances dropped", drops={n}))
                    if "ref-row-other-cell" in classes and word.search(line):
                        out.append(Mutant("ref-row-other-cell", n, f"{meth.name}: over another cell", {n: word.sub(lambda _m: other, line)}))
                    if (sm := _PAIR_SEP.match(line)) is not None and "ref-sep-form" in classes:
                        v, c = sm.group("v"), sm.group("c")
                        for what, new in (("compared on `block_of`", f"{ind}assert ({v} != null) ==> (block_of({v}) != block_of({c}))"),
                                          ("the value against its own block", f"{ind}assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({v})))"),
                                          ("about another cell", f"{ind}assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of(loc(block_of({c}), 0))))")):
                            out.append(Mutant("ref-sep-form", n, f"{meth.name}: {what}", {n: new}))
                    if "ref-row-category" in classes and n in messages:
                        out.append(Mutant("ref-row-category", n, f"{meth.name}: the row's category `internal`", retags={n: ("internal", messages[n])}))
                if block and "ref-frame-moved" in classes and len(block) >= 3:
                    rows = [lines[n - 1] for n in block]
                    moved = rows[1:] + rows[:1]
                    out.append(Mutant("ref-frame-moved", block[0], f"{meth.name}: the framing row after the instances' rows", dict(zip(block, moved))))
            if formal is not None:
                out += _ref_atom_mutants(lines, classes, meth.name, x, formal, body + 2, head, opened, close, blocks, atoms)
            if "ref-exempt-stale" in classes:
                for n in range(opened + 1, close):
                    line = lines[n - 1]
                    if (line.strip().startswith("assert forperm x: Ref [P_") or line.strip().startswith("assert perm(P_") and " <= " in line) and word.search(line):
                        for stale in ("t__0", other):
                            out.append(Mutant("ref-exempt-stale", n, f"{meth.name}: a leak row names `{stale}` for the cell's value", {n: word.sub(lambda _m, stale=stale: stale, line)}))
            carry = [n for n in range(head + 1, opened) if any(f"acc({y}.{f}, " in lines[n - 1] or f"acc(lvloc(block_of({y})).lv, " in lines[n - 1] for y in (x, at)) and "acc(P_" not in lines[n - 1]]
            if "ref-unit-early" in classes and carry and min(carry) < u:
                first_carry = min(carry)
                out.append(Mutant("ref-unit-early", u, f"{meth.name}: the unit before the line that carries the cell", {first_carry: lines[u - 1], u: lines[first_carry - 1]}))
            if "ref-carry" in classes:
                for n in carry:
                    line = lines[n - 1]
                    out.append(Mutant("ref-carry", n, f"{meth.name}: a line that carries the cell dropped", drops={n}))
                    if (am := re.search(rf"acc\({re.escape(at)}\.{f}, (\w+)\) && acc\({re.escape(at)}\.{d_field}, (\w+)\)", line)) is not None:
                        kv, kd = am.group(1), am.group(2)
                        swapped = line.replace(f"{at}.{f}, {kv})", f"{at}.{f}, {kd})").replace(f"{at}.{d_field}, {kd})", f"{at}.{d_field}, {kv})")
                        if swapped != line:
                            out.append(Mutant("ref-carry", n, f"{meth.name}: the two amounts exchanged", {n: swapped}))
                        for k in range(body + 2, head):
                            if lines[k - 1].strip() == f"{kv} := perm({at}.{f})":
                                ind = lines[k - 1][:len(lines[k - 1]) - len(lines[k - 1].lstrip())]
                                out.append(Mutant("ref-carry", k, f"{meth.name}: the value's amount the snapshot of another slot", {k: f"{ind}{kv} := perm({at}.{d_field})"}))
            if "ref-second-cell" in classes:
                ind = _REF_UNIT.match(lines[u - 1]).group("ind")
                unit = f"{ind}invariant acc({pred}({other}), write) && (({other} != null) ==> acc(lvloc(block_of({other})).lv, write))"
                out.append(Mutant("ref-second-cell", u, f"{meth.name}: a second unit, over another cell", inserts=[(u, unit, u)]))
            if "ref-getter-other" in classes:
                for n in range(head + 1, opened):
                    line = lines[n - 1]
                    if n != u and "pg_" in line and word.search(line) and "acc(" not in line:
                        out.append(Mutant("ref-getter-other", n, f"{meth.name}: the getter over another cell", {n: word.sub(lambda _m: other, line)}))
                    if formal is not None and n != u and "old(" in line and f"pg_" in line and f"({formal}.{f})" in line:
                        out.append(Mutant("ref-getter-other", n, f"{meth.name}: the old value over another cell", {n: line.replace(f"{formal}.{f}", f"loc(block_of({formal}), 0).{f}")}))
                        out.append(Mutant("ref-getter-other", n, f"{meth.name}: the old value over the copy", {n: line.replace(f"{formal}.{f}", term)}))
                    if n != u and "pg_" in line and "acc(" not in line and (am := re.search(rf"\((kv_\w+) > none\)\)? \? {re.escape(term)} : ", line)) is not None:
                        kv = am.group(1)
                        out.append(Mutant("ref-getter-other", n, f"{meth.name}: the guarded read under another amount", {n: line.replace(f"({kv} > none)", f"(kd_{kv[3:]} > none)")}))
    return out


_GUARD_ROW = re.compile(r"^(?P<ind>\s*)assert (?P<g>\(.+\)) ==> \(perm\((?P<pred>PL?_[A-Za-z0-9_]+__[0-9]+)\((?P<a>[A-Za-z_][A-Za-z0-9_]*)\)\) > none\)$")


def guard_row_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The framing rows under a condition of a `check`'s getter (the lint's `ghost_getter_units`; see the module text): the rows whose run of `assert` lines below holds a unit `(perm(P(a)) > none) ? pg_`."""
    out: list[Mutant] = []
    if scope != "contracts":
        return out
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf"):
            continue
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        for n in range(meth.line + 1, end + 1):
            m = _GUARD_ROW.match(lines[n - 1])
            if m is None:
                continue
            ind, g, pred, a = m.group("ind"), m.group("g"), m.group("pred"), m.group("a")
            below = n + 1
            while below <= end and lines[below - 1].strip().startswith("assert ") and f"(perm({pred}({a})) > none) ? pg_" not in lines[below - 1]:
                below += 1
            if below > end or f"(perm({pred}({a})) > none) ? pg_" not in lines[below - 1]:
                continue  # a loop's framing row: no unit reads it
            if "guard-row-dropped" in classes:
                out.append(Mutant("guard-row-dropped", n, f"{meth.name}: the framing row under a condition dropped", drops={n}))
            if "guard-row-condition" in classes:
                other = next((x for k in range(meth.line, end) if (vm := re.match(r"\s*var (v_[A-Za-z0-9_]+): Int$", lines[k])) and (x := vm.group(1)) not in g), "nowhere__0")
                word = re.search(r"(?<![\w$'.])[vp]_[A-Za-z0-9_]+", g)
                forms = [("negated", f"(!{g})"), ("`true`", "(true)"), ("with a further conjunct", f"({g} && ({other} == 0))")]
                if word is not None:
                    forms.append(("about another variable", g.replace(word.group(0), other)))
                for what, new in forms:
                    out.append(Mutant("guard-row-condition", n, f"{meth.name}: the condition {what}", {n: f"{ind}assert {new} ==> (perm({pred}({a})) > none)"}))
    return out


def place_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """The classes of record 0076 items 13 to 16 (the lint's `lint_place_lists` and `lint_place_rows`; see the module text)."""
    out: list[Mutant] = []
    if scope != "contracts":
        return out
    for meth in meths:
        if not meth.has_body or meth.name.endswith("__wf"):
            continue
        end = next((k for k in range(meth.line, len(lines)) if METHOD_RE.match(lines[k])), len(lines))
        body = next((k for k in range(meth.line, end) if lines[k].strip() == "{"), None)
        if body is None:
            continue
        head_names = re.findall(r"[(,]\s*([A-Za-z_][A-Za-z0-9_]*): Ref", lines[meth.line - 1])
        for n in range(body + 2, end + 1):
            line = lines[n - 1]
            if (sm := _PLACE_SEP.match(line)) is not None:
                ind, v, c = sm.group("ind"), sm.group("v"), sm.group("c")
                nxt = next((lines[k].strip() for k in range(n, end) if not lines[k].strip().startswith("assert ") and not _PLACE_SNAP.match(lines[k])), "")
                cls = "place-sep-return-dropped" if nxt in ("goto l_end", "label l_end") else "place-sep-call-dropped"
                if cls in classes:
                    out.append(Mutant(cls, n, f"{meth.name}: the separation row dropped", drops={n}))
                if "place-sep-blockof" in classes:
                    out.append(Mutant("place-sep-blockof", n, f"{meth.name}: compared on `block_of`", {n: f"{ind}assert ({v} != null) ==> (block_of({v}) != block_of({c}))"}))
                if "place-sep-other" in classes:
                    others = [x for x in head_names if x != c]
                    forms = [("the value against itself", f"assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({v})))"),
                             ("the guard over the cell", f"assert ({c} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({c})))")]
                    if others:
                        forms.append(("another pointer's block", f"assert ({v} != null) ==> (lvloc(block_of({v})) != lvloc(block_of({others[0]})))"))
                    for what, new in forms:
                        out.append(Mutant("place-sep-other", n, f"{meth.name}: {what}", {n: ind + new}))
                if "place-sep-moved" in classes and n < end and lines[n].strip().startswith("assert perm(P_"):
                    out.append(Mutant("place-sep-moved", n, f"{meth.name}: after the held row", {n: lines[n], n + 1: line}))
            elif (am := _PLACE_SNAP.match(line)) is not None:
                ind, e, v = am.group("ind"), am.group("e"), am.group("v")
                if "place-snapshot-early" in classes:
                    out.append(Mutant("place-snapshot-early", n, f"{meth.name}: the snapshot at the start of the body", drops={n}, inserts=[(body + 1, line, n)]))
                if "place-snapshot-other" in classes:
                    cell, _, f = v.rpartition(".")
                    other = next((x for x in head_names if x != cell), None)
                    other_v = f"{other}.{f}" if other else f"loc(member({cell}, 0), 0).{f}"
                    out.append(Mutant("place-snapshot-other", n, f"{meth.name}: the snapshot of another cell", {n: f"{ind}{e} := (perm({other_v}) > none) ? {other_v} : null"}))
        if "place-exempt-unsnapped" in classes:
            snaps = {am.group("e"): (k, am.group("v")) for k in range(body + 2, end + 1) if (am := _PLACE_SNAP.match(lines[k - 1])) is not None}
            for n in range(body + 2, end + 1):
                fm = re.match(r"^(?P<head>\s*assert forperm x: Ref \[P_[A-Za-z0-9_]+\(x\)\] :: x == )(?P<e>exm_P[0-9]+__[0-9]+)$", lines[n - 1])
                if fm is None or fm.group("e") not in snaps:
                    continue
                drop = {k for k in range(body + 2, end + 1) if (am := _PLACE_SNAP.match(lines[k - 1])) is not None and am.group("e") == fm.group("e")}
                out.append(Mutant("place-exempt-unsnapped", n, f"{meth.name}: the exemption names the value, no snapshot", {n: fm.group("head") + snaps[fm.group("e")][1]}, drops=drop))
        for n in meth.rows:
            text = lines[n - 1]
            um = _PLACE_UNIT.search(text)
            if um is None:
                continue
            v, cell, f, pred = um.group("v"), um.group("cell"), um.group("f"), um.group("pred")
            unit = um.group(0)
            clause = CLAUSE_RE.match(text)
            if clause is None:
                continue
            ind, kw, cbody = clause.groups()
            if "place-live-unguarded" in classes:
                guarded = f"(({v} != null) ==> acc(lvloc(block_of({v})).lv, write))"
                if guarded in text:
                    out.append(Mutant("place-live-unguarded", n, f"{meth.name}: the liveness line unguarded", {n: text.replace(guarded, f"acc(lvloc(block_of({v})).lv, write)")}))
            if "place-unit-amount" in classes:
                out.append(Mutant("place-unit-amount", n, f"{meth.name}: the unit at half", {n: text.replace(unit, f"acc({pred}({v}), write / 2)")}))
            atom = [f"acc({cell}.{f})", f"acc({cell}.d_{f[2:]})"]
            live = re.search(rf"acc\(lvloc\(block_of\({re.escape(cell)}\)\)\.lv, (?P<a>amt_[0-9]+)\)", text)
            if live is not None:
                atom.append(live.group(0))
            for a in atom:
                if a not in text:
                    continue
                if "place-owns-half" in classes:
                    half = a[:-1] + " / 2)" if a.startswith("acc(lvloc") else a[:-1] + ", write / 2)"
                    out.append(Mutant("place-owns-half", n, f"{meth.name}: `{a}` at half", {n: text.replace(a, half, 1)}))
                if "place-owns-after" in classes:
                    out.append(Mutant("place-owns-after", n, f"{meth.name}: `{a}` moved after the instance", {n: f"{ind}{kw} ({cbody.replace(a, 'true', 1)}) && {a}"}))
            if "place-second-instance" in classes:
                out.append(Mutant("place-second-instance", n, f"{meth.name}: a second instance", {n: f"{ind}{kw} ({cbody}) && acc({pred}({cell}), write)"}))
                # with its liveness, so that only the rule of its argument can refuse it: `owns(*n)` holds that cell
                whole = f"(acc({pred}({cell}), write) && (({cell} != null) ==> acc(lvloc(block_of({cell})).lv, write)))"
                out.append(Mutant("place-second-instance", n, f"{meth.name}: an instance over the place's own pointer, with its liveness", {n: f"{ind}{kw} ({cbody}) && {whole}"}))
            if "place-live-line" in classes:
                live_v = f"acc(lvloc(block_of({v})).lv, write)"
                for what, row in (("guarded", f"({v} != null) ==> {live_v}"), ("unguarded", live_v)):
                    for where, after in (("before", n - 1), ("after", n)):
                        out.append(Mutant("place-live-line", n, f"{meth.name}: the liveness on a line of its own, {what}, {where} the clause of `{kw}`", inserts=[(after, f"{ind}{kw} {row}", n)]))
    return out


GP_VALUE_ROW = re.compile(r"^(?P<i>\s*)ensures .*&& \(loc\((?P<g>GB_[\w$']+)\(\), 0\)\.v_(?P<s>ptr_[\w$']+) == loc\((?P<k>GB_[\w$']+)\(\), 0\)\)\) && acc\(lvloc\((?P=g)\(\)\)\.lv\)$")
GP_TERM_RE = re.compile(r" - (?=\(\()")


def gp_term_spans(text: str) -> list[tuple[int, int]]:
    """(start, end) of every subtracted held-group term ` - (<condition> ? (write / 2) : none)` of the line."""
    out: list[tuple[int, int]] = []
    for m in GP_TERM_RE.finditer(text):
        depth, i = 0, m.end()
        while i < len(text):
            depth += (text[i] == "(") - (text[i] == ")")
            i += 1
            if depth == 0:
                break
        if depth == 0 and text[m.end():i].endswith(" ? (write / 2) : none)"):
            out.append((m.start(), i))
    return out


def ro_gp_stored_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """`ro-gp-address-stored`: a store `X.v_ptr_T := loc(block_of(ga_M), offset_of(ga_M) + 0)` (`M` not tagged) in a method that sets up the address local `ga_K` of a tagged block `K` stores `K`'s address instead, in
    code's own spellings (Audit PL SF5); `ro-gp-address-spelled`: in the other spellings that reach the same address (Audit L1 S1)."""
    tagged = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    store = re.compile(r"^(?P<i>\s*[\w$']+\.v_ptr_[\w$']+ := )loc\(block_of\((?P<a>ga_[\w$']+)\), offset_of\((?P=a)\) \+ 0\)$")
    heads = sorted(m.line for m in meths)
    out: list[Mutant] = []
    for meth in meths:
        if not meth.has_body:
            continue
        end = next((h for h in heads if h > meth.line), len(lines) + 1)
        body = range(meth.line, end)
        ks = [g for g in sorted(tagged) if any(lines[n - 1].strip() == f"ga_{g[3:]} := loc({g}(), 0)" for n in body)]
        for n in body:
            m = store.match(lines[n - 1])
            if m is None or "GB_" + m.group("a")[3:] in tagged:
                continue
            for k in ks[:1]:
                a = f"ga_{k[3:]}"
                if "ro-gp-address-stored" in classes:
                    for what, value in (("its first element's", f"loc(block_of({a}), offset_of({a}) + 0)"), ("its second element's", f"loc(block_of({a}), offset_of({a}) + 1)"), ("the address local's", a)):
                        out.append(Mutant("ro-gp-address-stored", n, f"{meth.name}: the pointer stored at {n} is `{k}`'s, {what}", {n: m.group("i") + value}))
                if "ro-gp-address-spelled" in classes:
                    step = f"loc(block_of({a}), offset_of({a}) + 1)"
                    for what, value in (("a second element step", f"loc(block_of({step}), offset_of({step}) + 1)"), ("an element under `member`", f"loc(member({a}, 0), 0)"),
                                        ("under `block_of` of the block's own term", f"loc(block_of(loc({k}(), 0)), 0)"), ("an arm of a conditional", f"loc(block_of((true ? {a} : {m.group('a')})), 0)")):
                        out.append(Mutant("ro-gp-address-spelled", n, f"{meth.name}: the pointer stored at {n} is `{k}`'s, {what}", {n: m.group("i") + value}))
                    indent = m.group("i")[:len(m.group("i")) - len(m.group("i").lstrip())]
                    for what, value in (("a temporary that holds it", "t__990"), ("a step from a temporary that holds it", "loc(block_of(t__990), offset_of(t__990) + 1)")):
                        out.append(Mutant("ro-gp-address-spelled", n, f"{meth.name}: the pointer stored at {n} is `{k}`'s, {what}", {n: m.group("i") + value},
                                          inserts=[(n - 1, f"{indent}t__990 := loc(block_of({a}), offset_of({a}) + 0)", 0)]))
    return out


def ro_gp_guard_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`ro-gp-guard` (Audit L1 S2): a lend through a `gp` behind a guard `G` (the antecedent of a `G ==> (perm(..) > none)` row of a method with a body, and the condition of a `(G ? .. : write)` amount) with `(false)`,
    or `!G`, in the place of `G`: in the holding rows, in the amounts, in the call's argument alone, in the range row, or as the condition of the `if` of the range's rows."""
    reads = tuple(f"loc({m.group('g')}(), 0).v_ptr_" for text in lines if (m := GP_VALUE_ROW.match(text)))
    if not reads:
        return []
    out: list[Mutant] = []
    heads = sorted((m.line, m) for m in meths)
    for idx, (ln, meth) in enumerate(heads):
        end = heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1
        if not meth.has_body:
            continue
        body = range(ln, end)
        if not any(r in lines[n - 1] for n in body for r in reads):
            continue
        guards = list(dict.fromkeys(m.group("g") for n in body if (m := re.match(r"^\s*assert (?P<g>\(.*?\)) ==> \(perm\(.*\) > none\)$", lines[n - 1]))))
        for g in guards:
            holding = [n for n in body if lines[n - 1].lstrip().startswith(f"assert {g} ==> (perm(") and " >= " in lines[n - 1]]
            amounts = [n for n in body if f"({g} ? " in lines[n - 1] and ": write)" in lines[n - 1]]
            if not amounts:
                continue
            calls = [n for n in amounts if re.match(r"^\s*(?:[\w$']+ := )?f_[\w$']+\(", lines[n - 1])]
            ranged = [n for n in body if lines[n - 1].lstrip().startswith(f"assert {g} ==> ((") and " <= 0) || " in lines[n - 1]]
            opened = [n for n in body if lines[n - 1].strip() == f"if {g} {{"]
            for g2, word in (("(false)", "false"), (f"(!{g})", "its negation")):
                def put(rows: "list[int]", old: str, new: str) -> "dict[int, str]":
                    return {n: lines[n - 1].replace(old, new) for n in rows}

                for what, edits in (("the holding rows", put(holding, f"assert {g} ==>", f"assert {g2} ==>")),
                                    ("the amounts", put(amounts, f"({g} ? ", f"({g2} ? ")),
                                    ("the call's argument alone", put(calls[:1], f"({g} ? ", f"({g2} ? ")),
                                    ("the range row", put(ranged, f"assert {g} ==>", f"assert {g2} ==>")),
                                    ("the `if` of the range's rows", put(opened, f"if {g} {{", f"if {g2} {{"))):
                    if edits:
                        first = min(edits)
                        out.append(Mutant("ro-gp-guard", first, f"{meth.name}: the guard of the lend through a `gp` is {word} in {what}", edits))
    return out


def ro_gp_other_call_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`ro-gp-other-call` (Audit L2 B1): in a method whose calls of holders each take one liveness row of a `const` block, the k-th row and the k-th call, what belongs to the rows of a call stands in the rows of the next:
    its place (the temporary formed from the `gp`) in the next call's amounts and argument, its range count in the next call's quantified rows, its guard in the next call's argument, holding rows or both."""
    if not any(GP_VALUE_ROW.match(text) for text in lines):
        return []
    tagged = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    live = re.compile(r"^\s*assert perm\(lvloc\((?P<g>GB_[\w$']+)\(\)\)\.lv\) >= \(write / 2\)$")
    heads = sorted((m.line, m) for m in meths)
    out: list[Mutant] = []
    for idx, (ln, meth) in enumerate(heads):
        end = heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1
        if not meth.has_body:
            continue
        rows = [n for n in range(ln, end) if (m := live.match(lines[n - 1])) and m.group("g") in tagged]
        calls = [n for n in range(ln, end) if re.match(r"^\s*(?:[\w$']+ := )?f_[\w$']+\(", lines[n - 1])]
        if len(rows) < 2 or len(rows) != len(calls):
            continue

        def section(k: int) -> "list[int]":
            stop = min([n for n in rows[k + 1:k + 2]] + [c for c in calls if c > rows[k]])
            return [*range(rows[k], stop), calls[k]]

        def first(k: int, pattern: str) -> "str | None":
            return next((m.group(1) for n in section(k) if (m := re.search(pattern, lines[n - 1]))), None)

        for k in range(1, len(rows)):
            sec = section(k)

            def mutant(what: str, edits: "dict[int, str]") -> None:
                edits = {n: t for n, t in edits.items() if t != lines[n - 1]}
                if edits:
                    out.append(Mutant("ro-gp-other-call", min(edits), f"{meth.name}: {what} of call {k} stands in the rows of call {k + 1}", edits))

            place = r"perm\(lvloc\(block_of\((t__[0-9]+)\)\)\.lv\) > none"
            a, b = first(k - 1, place), first(k, place)
            if a and b and a != b:
                mutant("the place", {n: re.sub(rf"(?<![\w$']){b}(?![\w$'])", a, lines[n - 1]) for n in sec if "write" in lines[n - 1] and lines[n - 1].lstrip().startswith(("t__", "assert none <", "assert ((", "assert ("))})
            count = r"\(k < \(offset_of\(t__[0-9]+\) \+ (t__[0-9]+)\)\)\) ==> acc\("
            a, b = first(k - 1, count), first(k, count)
            if a and b and a != b:
                mutant("the count", {n: lines[n - 1].replace(f" + {b}))) ==> acc(", f" + {a}))) ==> acc(") for n in sec if ") ==> acc(" in lines[n - 1]})
            guard = r"^\s*assert (\(.*?\)) ==> \(perm\(.*\) > none\)$"
            a, b = first(k - 1, guard), first(k, guard)
            if a and b and a != b:
                mutant("the guard, in the argument,", {calls[k]: lines[calls[k] - 1].replace(f"({b} ? ", f"({a} ? ")})
                mutant("the guard, in the holding rows,", {n: lines[n - 1].replace(f"assert {b} ==>", f"assert {a} ==>") for n in sec if " >= " in lines[n - 1]})
                # (in the `> none` rows too it would be one wrong guard in all the call's rows, which only the callee's `requires` could tell)
                mutant("the guard, everywhere but in the `> none` rows,", {n: lines[n - 1].replace(b, a) for n in sec if not lines[n - 1].endswith(" > none)")})
    return out


def ro_gp_between_calls_mutants(lines: list[str]) -> list[Mutant]:
    """`ro-gp-between-calls` (Audit L3 SF-A): between two calls on adjacent lines (the calls of one expression), an amount temporary of the second call assigned again, to half of its block's liveness amount without the
    held groups' terms."""
    if not any(GP_VALUE_ROW.match(text) for text in lines):
        return []
    call = re.compile(r"^\s*(?:[\w$']+ := )?f_[\w$']+\((?P<args>.*)\)$")
    out: list[Mutant] = []
    for n in range(2, len(lines) + 1):
        a, b = call.match(lines[n - 2]), call.match(lines[n - 1])
        if a is None or b is None:
            continue
        for temp in re.findall(r"(?<![\w$'.])t__[0-9]+(?![\w$'])", b.group("args")):
            defs = [lines[k - 1] for k in range(n - 1, 0, -1) if lines[k - 1].lstrip().startswith(f"{temp} := ")]
            if defs and (m := re.search(r"perm\(lvloc\(block_of\((?P<x>[\w$']+)\)\)\.lv\)", defs[0])) is not None:
                indent = lines[n - 2][:len(lines[n - 2]) - len(lines[n - 2].lstrip())]
                out.append(Mutant("ro-gp-between-calls", n - 1, f"`{temp}` assigned again between the calls of one expression",
                                  inserts=[(n - 1, f"{indent}{temp} := perm(lvloc(block_of({m.group('x')})).lv) / 2", 0)]))
    return out


def ro_gp_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], scope: str) -> list[Mutant]:
    """Record 0078 item 11 (b), a pointer global whose initial value is a read-only block's address: `program_start`'s value row of `gp` pointed elsewhere (trusted); in a body, the own amount of a lend read out of
    `gp` without its held-group terms, the range row dropped, weakened or short of a block, a designation that names another object (contracts)."""
    tagged = [m.group("g") for text in lines if (m := RO_TAG.match(text))]
    values = [(n, m) for n, text in enumerate(lines, start=1) if (m := GP_VALUE_ROW.match(text)) is not None and m.group("k") in tagged and m.group("g") not in tagged]
    stored = ro_gp_stored_mutants(lines, meths, classes) if scope == "contracts" and classes & {"ro-gp-address-stored", "ro-gp-address-spelled"} else []
    if not values:
        return stored
    out: list[Mutant] = stored
    if scope == "contracts" and "ro-gp-guard" in classes:
        out += ro_gp_guard_mutants(lines, meths)
    if scope == "contracts" and "ro-gp-other-call" in classes:
        out += ro_gp_other_call_mutants(lines, meths)
    if scope == "contracts" and "ro-gp-between-calls" in classes:
        out += ro_gp_between_calls_mutants(lines)
    if scope == "trusted" and "ro-gp-value-row" in classes:
        for n, m in values:
            old = f"== loc({m.group('k')}(), 0)"
            head = f"program_start: `{m.group('g')}`'s value"
            other = next((x for x in tagged if x != m.group("k")), None)
            if other is not None:
                out.append(Mutant("ro-gp-value-row", n, f"{head} is another block's", {n: lines[n - 1].replace(old, f"== loc({other}(), 0)")}))
            out.append(Mutant("ro-gp-value-row", n, f"{head} is the next cell's address", {n: lines[n - 1].replace(old, f"== loc({m.group('k')}(), 1)")}))
    if scope != "contracts":
        return out
    reads = tuple(f"loc({m.group('g')}(), 0).v_ptr_" for _n, m in values)
    targets = {m.group("g"): m.group("k") for _n, m in values}
    owner: dict[int, Method] = {}
    heads = sorted((m.line, m) for m in meths)
    for idx, (ln, meth) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = meth
    derived: dict[str, set[str]] = {}
    for n, text in enumerate(lines, start=1):
        if n in owner and (m := re.match(r"^\s*(t__[0-9]+) := (.*)$", text)) is not None:
            rhs, seen = m.group(2), derived.setdefault(owner[n].name, set())
            if any(r in rhs for r in reads) or any(re.search(rf"(?<![\w$']){t}(?![\w$'])", rhs) for t in seen):
                seen.add(m.group(1))
    for n, text in enumerate(lines, start=1):
        meth = owner.get(n)
        if meth is None or meth.name == "program_start" or not meth.has_body:
            continue
        near = any(r in text for r in reads) or any(re.search(rf"(?<![\w$']){t}(?![\w$'])", text) for t in derived.get(meth.name, ()))
        if near and "ro-gp-term-dropped" in classes and (spans := gp_term_spans(text)):
            new = text
            for a, b in reversed(spans):
                new = new[:a] + new[b:]
            out.append(Mutant("ro-gp-term-dropped", n, f"{meth.name}: the lend amounts at {n} without their held-group terms", {n: new}))
        stripped = text.strip()
        row = re.fullmatch(r"assert (?:.+ ==> \()?\(.+ <= 0\) \|\| (?P<blocks>.*!= (?:GB_[\w$']+\(\)|block_of\(loc\(GB_[\w$']+\(\), 0\)\)).*)", stripped)
        if row is not None and any(r in stripped for r in reads):
            ind = text[:len(text) - len(text.lstrip())]
            if "ro-gp-range-row" in classes:
                out.append(Mutant("ro-gp-range-row", n, f"{meth.name}: the range row dropped", drops={n}))
                out.append(Mutant("ro-gp-range-row", n, f"{meth.name}: the range row at one element", {n: text.replace(" <= 0) || ", " <= 1) || ", 1)}))
                for g in tagged:
                    old = next((x for x in (f"!= {g}())", f"!= block_of(loc({g}(), 0)))") if x in stripped), None)
                    other = next((x for x in tagged if x != g), None)
                    if old is not None and other is not None:
                        out.append(Mutant("ro-gp-range-row", n, f"{meth.name}: the range row over `{other}` instead of `{g}`", {n: text.replace(old, old.replace(g, other))}))
        # (a clause is assumed, so another object there gives a fact; an `assert` or a case split with another object is only another check, or none)
        if "ro-gp-designation" in classes and near and stripped.startswith(("requires ", "ensures ", "invariant ")):
            for gp, k in targets.items():
                for op in ("==", "!="):
                    pattern = re.compile(rf"(?<![\w$'.])(?P<l>loc\({re.escape(gp)}\(\), 0\)\.v_ptr_[\w$']+|t__[0-9]+) {op} loc\({re.escape(k)}\(\), 0\)(?![\w$'.(])")
                    if pattern.search(text) is None:
                        continue
                    other = next((x for x in tagged if x != k), None)
                    if other is not None:
                        out.append(Mutant("ro-gp-designation", n, f"{meth.name}: `{gp}` compared with `{other}`", {n: pattern.sub(lambda m: f"{m.group('l')} {op} loc({other}(), 0)", text, 1)}))
                    out.append(Mutant("ro-gp-designation", n, f"{meth.name}: `{gp}` compared with `{k}`'s next cell", {n: pattern.sub(lambda m: f"{m.group('l')} {op} loc({k}(), 1)", text, 1)}))
    return out


def ro_guard_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """Record 0078 item 13 (S15 session 5), the texts beside a guarded range place (contracts): a holder's run of rows of its `const` blocks moved into the `if` of assert rows behind it (`ro-guard-rows-hidden`); in a
    clause or a row of a method with a body that is no definition check, the guard of a pointer's cover beside a framed read replaced by a read of the block's cell (`ro-guard-cover`)."""
    tagged = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    if not tagged:
        return []
    heads = sorted((m.line, m) for m in meths)
    owner: dict[int, Method] = {}
    for idx, (ln, meth) in enumerate(heads):
        for n in range(ln, (heads[idx + 1][0] if idx + 1 < len(heads) else len(lines) + 1)):
            owner[n] = meth
    out: list[Mutant] = []
    if "ro-guard-rows-hidden" in classes:
        for run in ro_runs(lines, owner):
            rows = [n for n, _g, _k in run]
            # the block behind the rows: at a `return` behind `assert` rows, before a call also behind the statements that compute the lend
            n = rows[-1] + 1
            while n <= len(lines) and owner.get(n) is owner.get(rows[0]) and not (stops := lines[n - 1].strip()).startswith(("if (", "goto ", "label ", "}", "{", "while ")) and " := f_" not in stops:
                n += 1
            if n > len(lines) or not (lines[n - 1].lstrip().startswith("if (") and lines[n - 1].endswith(") {")) or rows[0] not in owner:
                continue
            out.append(Mutant("ro-guard-rows-hidden", rows[0], f"{owner[rows[0]].name}: the rows of the `const` blocks at {rows[0]} stand under the guard of the block at {n}",
                              drops=set(rows), inserts=[(n, "  " + lines[r - 1], r) for r in rows], carry=True))
    if "ro-guard-cover" in classes:
        guard = re.compile(r"\(!\(\(\([\w$']+ == null\) \? 1 : 0\) != 0\)\)(?= && \(\(\(block_of\(loc\((?P<k>GB_[\w$']+)\(\), )")
        for n, text in enumerate(lines, start=1):
            meth = owner.get(n)
            if meth is None or meth.name == "program_start" or not meth.has_body or meth.name.endswith("__wf"):
                continue
            if not text.strip().startswith(("requires ", "ensures ", "invariant ", "assert ")):
                continue
            m = guard.search(text)
            if m is None or m.group("k") not in tagged or (f := re.search(rf"loc\({re.escape(m.group('k'))}\(\), [0-9]+\)\.(v_[a-z]+)", text)) is None:
                continue
            out.append(Mutant("ro-guard-cover", n, f"{meth.name}: the guard of the cover at {n} reads a cell of `{m.group('k')}`",
                              {n: text[:m.start()] + f"(loc({m.group('k')}(), 0).{f.group(1)} == 1)" + text[m.end():]}))
    if "ro-guard-cover-atom" in classes:
        atom = r"\(!\(\(\([\w$']+ == null\) \? 1 : 0\) != 0\)\)"
        covered = re.compile(rf"(?P<g>{atom})(?= && \(\(\(block_of\(loc\(GB_[\w$']+\(\), )|(?P<g2>{atom})(?= && \([\w$']+ == loc\(GB_)")
        for n, text in enumerate(lines, start=1):
            meth = owner.get(n)
            if meth is None or meth.name == "program_start" or not meth.has_body or not text.strip().startswith(("requires ", "ensures ", "invariant ", "assert ")):
                continue
            m = covered.search(text)
            if m is None:
                continue
            g = m.group("g") or m.group("g2")
            body = [x for x in range(meth.line, n + 1)] if not meth.name.endswith("__wf") else list(range(1, len(lines) + 1))
            others = [h for x in body for h in re.findall(rf"(?:requires|ensures) ({atom}) ==> ", lines[x - 1]) if h != g]
            for what, new in (("`(true)`", "(true)"), ("`(false)`", "(false)"), ("its negation", f"(!{g})"), *([("another atom's guard", others[0])] if others else [])):
                out.append(Mutant("ro-guard-cover-atom", n, f"{meth.name}: the guard of the cover at {n} is {what}", {n: text[:m.start()] + new + text[m.end():]}))
    return out


CM_WORDS = re.compile(r"(?P<head>// cerastes:const-leaves)(?P<words>(?: struct_[0-9]+_[\w$']+=[\w$':,]+)+)(?P<rest>.*)$")
CM_HALF_ACC = re.compile(r"(?P<acc>acc\((?P<r>[^;]*?)\.(?P<f>[vd]_[\w$']+), )write / 2\)")


def cm_words(line: str) -> list[tuple[str, list[str]]]:
    """[(type, [path:suffix])] of the `cerastes:const-leaves` words of a head line."""
    m = CM_WORDS.search(line)
    return [] if m is None else [(w.split("=")[0], w.split("=")[1].split(",")) for w in m.group("words").split()]


def cm_rewrite(line: str, types: dict[str, list[str]]) -> str:
    """The head line with the words of `types` replaced (a type with no entry left loses its word; no word left loses the token)."""
    m = CM_WORDS.search(line)
    assert m is not None
    words = [f"{t}={','.join(types.get(t, entries))}" for t, entries in cm_words(line) if types.get(t, entries)]
    head = line[:m.start()]
    if not words:
        rest = m.group("rest").strip()
        return head + "// " + rest if rest else head.rstrip()
    return head + m.group("head") + " " + " ".join(words) + m.group("rest")


def cm_accs(line: str):
    """Every `acc(R.v_T[, a])` of a line: (start, end, R, field, amount) with `[start, end)` the `, a` (empty span at the `)` when there is none)."""
    for m in re.finditer(r"(?<![\w$'.])acc\(", line):
        depth, i = 1, m.end()
        while i < len(line) and depth:
            depth += {"(": 1, ")": -1}.get(line[i], 0)
            i += 1
        body = line[m.end():i - 1]
        depth, cut = 0, -1
        for k, c in enumerate(body):
            depth += {"(": 1, ")": -1}.get(c, 0)
            if c == "," and depth == 0:
                cut = k
        target, amount = (body, None) if cut < 0 else (body[:cut], body[cut + 1:].strip())
        fm = re.search(r"\.(?P<f>[vd]_[\w$']+)$", target)
        if fm is None:
            continue
        start = m.end() + len(target)
        yield start, i - 1, target[:fm.start()], fm.group("f"), amount


def cm_whole(text: str, recv: str | None = None) -> str:
    """The line with the half of the cells of `recv` (of every cell without one) turned to `write`."""
    if recv is None:
        return re.sub(r"(!=|==) \(write / 2\)", r"\1 write", text).replace(", write / 2)", ")")
    for f in ("v_", "d_"):
        text = re.sub(rf"(perm\({re.escape(recv)}\.{f}[\w$']+\) (?:!=|==)) \(write / 2\)", r"\1 write", text)
        text = re.sub(rf"(acc\({re.escape(recv)}\.{f}[\w$']+), write / 2\)", r"\1)", text)
    return text


def cm_array_mutants(lines: list[str], meths: list[Method], classes: frozenset[str], types: dict[str, list[str]]) -> list[Mutant]:
    """The two classes of record 0078 item 10 for the local arrays of structures: the freeze gone whole, and the word on an allocation that owes none."""
    out: list[Mutant] = []
    bodies = [(m.line, next((o.line for o in meths if o.line > m.line), len(lines) + 1), m) for m in meths]
    for t, entries in types.items():
        of_local = re.compile(rf"\s*fz_carr_{re.escape(t)}\(v_[\w$']+, [0-9]+\)$")
        calls = [n for n, text in enumerate(lines, start=1) if text.strip().startswith(f"fz_carr_{t}(")]
        local = [n for n in calls if of_local.match(lines[n - 1])]
        if local and "cm-array-freeze-gone" in classes:
            first = next(n for n, text in enumerate(lines, start=1) if text.startswith(f"method fz_carr_{t}("))
            last = next(n for n in range(first, len(lines) + 1) if lines[n - 1] == "}")
            drops = set(calls) | set(range(first, last + 1))
            edits: dict[int, str] = {}
            for a, b, meth in bodies:
                if meth.name.startswith("fz_") or not any(a <= n < b for n in calls):
                    continue
                edits.update({n: new for n in range(a, b) if n not in drops and not lines[n - 1].strip().startswith(("requires ", "ensures ")) and (new := cm_whole(lines[n - 1])) != lines[n - 1]})
            out.append(Mutant("cm-array-freeze-gone", local[0], f"the freeze of the local arrays of {t} gone, with the half of every exit and row", edits, drops=drops))
        if not local and "cm-array-word-added" in classes:
            head = f"method alloc_arr_{t}("
            for n, text in enumerate(lines, start=1):
                if text.startswith(head) and "//" not in text:
                    out.append(Mutant("cm-array-word-added", n, f"the const-leaves word of {t} on the allocation of an array that owes no freeze", {n: f"{text} // cerastes:const-leaves {t}={','.join(entries)}"}))
    return out


CM_AW_SNAP = re.compile(r"^(?P<head>\s*(?P<name>aw_(?P<a>a?)[vd][0-9]+__[0-9]+) := )(?P<e>.+)$")
CM_AW_PERM = re.compile(r"^perm\((?P<x>.+)\)$")
CM_AW_MARKED = re.compile(r"acc\((?P<r>loc\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*, k\))(?P<f>\.(?P<k>[vd])_[\w$']+)(?P<a>, write / 2)?\)")
CM_AW_ASSERT = re.compile(r"^(?P<head>\s*assert )(?P<e>.+)$")


def cm_aw_elsewhere(lines: list[str], span: range, meth: Method, snaps: dict[int, re.Match]) -> list[Mutant]:
    """Every `acc` of one other receiver than the `const` array members of the atoms, in the method's quantified rows and invariants, given the first atom's amounts."""
    arrays = [(m.group("name"), CM_AW_PERM.match(m.group("e"))) for m in snaps.values() if m.group("a")]
    values = [(name, pm.group("x")) for name, pm in arrays if pm is not None and name.startswith("aw_av")]
    if not values:
        return []
    name, x = values[0]
    member, field = x.rsplit(", 0)", 1)
    amounts = {"v": name, "d": name.replace("aw_av", "aw_ad")}
    others: dict[str, dict[int, str]] = {}
    for n in span:
        if not lines[n - 1].strip().startswith(("invariant ", "assert ")):
            continue
        for a in CM_AW_MARKED.finditer(lines[n - 1]):
            recv = a.group("r")[:-len(", k)")]
            if recv != member and a.group("f")[3:] == field[3:]:
                others.setdefault(recv, {})[n] = CM_AW_MARKED.sub(lambda g: f"acc({g.group('r')}{g.group('f')}, {amounts[g.group('k')]})" if g.group("r")[:-len(", k)")] == recv else g.group(0), lines[n - 1])
    return [Mutant("cm-aw-elsewhere", min(rows), f"{meth.name}: the `acc`s of `{recv}` at `{name}`", rows) for recv, rows in others.items()]


def cm_aw_share_mutants(lines: list[str], span: range, meth: Method, shares: dict[str, list[int]], aw_back: dict[str, list[int]], classes: frozenset[str]) -> list[Mutant]:
    """The `cm-aw-share-` classes over the const-share rows (`shares`, per amount name) of one method."""
    out: list[Mutant] = []

    def under(n: int, form: str) -> str:
        return CM_AW_ASSERT.sub(lambda g: g.group("head") + form.format(g.group("e")), lines[n - 1])

    for name, asked in shares.items():
        for n in asked:
            if "cm-aw-share-amount" in classes:
                out.append(Mutant("cm-aw-share-amount", n, f"{meth.name}: the const share of `{name}` at {n} is `write / 20`", {n: lines[n - 1].replace("(write / 2)", "(write / 20)")}))
            if "cm-aw-share-guard" in classes:
                for form in ("false ==> ({})", "({}) || true", "!({})"):
                    out.append(Mutant("cm-aw-share-guard", n, f"{meth.name}: the const share of `{name}` at {n} is `{form.format('..')}`", {n: under(n, form)}))
                out.append(Mutant("cm-aw-share-guard", n, f"{meth.name}: the const share of `{name}` at {n} stands in an `if (false)`", inserts=[(n - 1, "if (false) {", 0), (n, "}", 0)]))
        if "cm-aw-share-guard" in classes and aw_back.get(name):
            every = {n: under(n, "false ==> ({})") for n in [*asked, *aw_back[name]]}
            out.append(Mutant("cm-aw-share-guard", asked[0], f"{meth.name}: every row of `{name}` at the entry and the back edge under `false ==>`", every))
    # every row of one cell atom, the positivity rows too: all gone, or all under one wrong guard
    atoms: dict[str, set[int]] = {}
    for name, asked in shares.items():
        if not name.startswith("aw_a"):
            atoms.setdefault(name[len("aw_v"):], set()).update(asked)
    for key, rows in atoms.items():
        rows.update(n for n in span if lines[n - 1].strip().startswith("assert ") and re.search(rf"(?<![\w$'])aw_[vd]{key}(?![\w$'])", lines[n - 1]))

        def wrong(n: int) -> str:
            guarded = re.match(r"^(?P<head>\s*assert ).* ==> (?P<e>\(.*\))$", lines[n - 1])
            return guarded.group("head") + "false ==> " + guarded.group("e") if guarded else under(n, "false ==> ({})")

        if "cm-aw-share-guard" in classes:
            out.append(Mutant("cm-aw-share-guard", min(rows), f"{meth.name}: every row of the atom `{key}`, the positivity too, under `false ==>`", {n: wrong(n) for n in rows}))
        if "cm-aw-share-all" in classes:
            out.append(Mutant("cm-aw-share-all", min(rows), f"{meth.name}: every row of the atom `{key}` dropped", {}, drops=rows))
    cells = {n for name, asked in shares.items() if not name.startswith("aw_a") for n in asked}
    if "cm-aw-share-all" in classes and cells:
        out.append(Mutant("cm-aw-share-all", min(cells), f"{meth.name}: every const-share row of the cell atoms dropped", {}, drops=cells))
    return out


def cm_aw_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The `cm-aw-` classes: a loop's written atom over `const` leaves and `const` array members (record 0078 item 10)."""
    out: list[Mutant] = []
    bodies = [(m.line, next((o.line for o in meths if o.line > m.line), len(lines) + 1), m) for m in meths]
    for first, end, meth in bodies:
        span = range(first, end)
        snaps = {n: m for n in span if (m := CM_AW_SNAP.match(lines[n - 1])) is not None}
        if not snaps:
            continue
        whiles = [n for n in span if lines[n - 1].strip().startswith("while (")]

        def loop_of(n: int) -> int | None:
            return min((w for w in whiles if w > n), default=None)

        def row(cls: str, n: int, what: str) -> None:
            if cls in classes:
                weak = re.sub(r">= \(write / 2\)", "> none", lines[n - 1])
                out.append(Mutant(cls, n, f"{meth.name}: {what} at {n} asks `> none`", {n: weak}))
                out.append(Mutant(cls, n, f"{meth.name}: {what} at {n} dropped", {}, drops={n}))

        cells: dict[str, str] = {}
        shares: dict[str, list[int]] = {}
        aw_back: dict[str, list[int]] = {}
        if "cm-aw-elsewhere" in classes:
            out += cm_aw_elsewhere(lines, span, meth, snaps)
        for n, m in snaps.items():
            pm = CM_AW_PERM.match(m.group("e"))
            w = loop_of(n)
            if pm is None or w is None:
                continue
            name = m.group("name")
            if m.group("a"):
                pair = re.compile(rf"\s*assert \(.*(?<![\w$']){name} >= \(write / 2\)")
                asked = [k for k in span if k > n and pair.match(lines[k - 1])]
            else:
                x = pm.group("x")
                want = f"perm({x}) >= (write / 2)"
                back = [k for k in span if f"perm({x}) >= {name}" in lines[k - 1]]
                if not back:
                    continue
                asked = [k for k in span if (n < k < w or k > back[0]) and lines[k - 1].strip().startswith("assert") and want in lines[k - 1]]
                if not asked:
                    continue
                cells[name] = x
                aw_back[name] = back
            shares[name] = asked
        for name, asked in shares.items():
            at = next(n for n, m in snaps.items() if m.group("name") == name)
            m = snaps[at]
            w = loop_of(at)
            for n in asked:
                row("cm-aw-entry" if n < w else "cm-aw-back", n, f"the const share of `{name}`")
            x = CM_AW_PERM.match(m.group("e")).group("x")
            if "cm-aw-source" in classes:
                if m.group("a"):
                    others = [re.sub(r", 0\)(\.[vd]_[\w$']+)$", r", 1)\1", x), re.sub(r"^(loc\(member\(.*), ([0-9]+)\), 0\)", lambda g: f"{g.group(1)}, {int(g.group(2)) + 1}), 0)", x)]
                else:
                    others = sorted({y for y in cells.values() if y != x and y.rsplit(".", 1)[1] == x.rsplit(".", 1)[1]})
                    others += [re.sub(r"\), 0\)(\.[vd]_[\w$']+)$", r"), 1)\1", x)]
                for y in dict.fromkeys(others):
                    if y != x:
                        out.append(Mutant("cm-aw-source", at, f"{meth.name}: `{name}` taken from `{y}`", {at: m.group("head") + f"perm({y})"}))
            if "cm-aw-amount" in classes:
                for n in span:
                    line = lines[n - 1]
                    if line.strip().startswith(("invariant ", "assert ")) and re.search(rf", {name}\)", line):
                        out.append(Mutant("cm-aw-amount", n, f"{meth.name}: the `acc` at {n} at `write` instead of `{name}`", {n: re.sub(rf", {name}\)", ")", line)}))
        if "cm-aw-mutable" in classes:
            for n, m in snaps.items():
                if m.group("e") != "write" or m.group("a"):
                    continue
                name = m.group("name")
                held = [a.group("x") for k in span if lines[k - 1].strip().startswith("invariant") for a in re.finditer(rf"acc\((?P<x>(?:[^,]|, )+?\.v_[\w$']+), {name}\)", lines[k - 1])]
                if held:
                    x = held[0][held[0].rfind("acc(") + 4:] if "acc(" in held[0] else held[0]
                    out.append(Mutant("cm-aw-mutable", n, f"{meth.name}: `{name}` takes what is held of `{x}`", {n: m.group("head") + f"perm({x})"}))
        out += cm_aw_share_mutants(lines, span, meth, shares, aw_back, classes)
    return out


def cm_judged(recv: str, tagged: set[str]) -> bool:
    return "LIT_" not in recv and "p_argv__" not in recv and not any(g + "(" in recv for g in tagged)


def cm_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The `cm-` classes (record 0078 item 10): the words, the freeze of a local with `const` members, `program_start`, the atoms and the rows."""
    out: list[Mutant] = []
    heads = {n: cm_words(text) for n, text in enumerate(lines, start=1) if text.startswith("method ") and cm_words(text)}
    if not heads:
        return out
    tagged = {m.group("g") for text in lines if (m := RO_TAG.match(text))}
    types = {t: entries for words in heads.values() for t, entries in words}
    if "cm-word-dropped" in classes:
        for n, words in heads.items():
            out.append(Mutant("cm-word-dropped", n, f"the const-leaves word of the head at {n} dropped", {n: cm_rewrite(lines[n - 1], {t: [] for t, _e in words})}))
    for t, entries in types.items():
        mine = [n for n, words in heads.items() if any(x == t for x, _e in words)]
        for k, entry in enumerate(entries):
            path, suffix = entry.split(":")
            if "cm-word-leaf" in classes:
                rest = [e for e in entries if e != entry]
                out.append(Mutant("cm-word-leaf", mine[0], f"leaf {entry} of {t} taken out of every word", {n: cm_rewrite(lines[n - 1], {t: rest}) for n in mine}))
            if "cm-word-renamed" in classes:
                steps = path.split("_")
                steps[-1] = str(int(steps[-1]) + 1)
                other = "_".join(steps) + ":" + suffix
                if other not in entries:
                    new = [other if e == entry else e for e in entries]
                    out.append(Mutant("cm-word-renamed", mine[0], f"leaf {entry} of {t} renamed to {other}", {n: cm_rewrite(lines[n - 1], {t: new}) for n in mine}))

    out += cm_array_mutants(lines, meths, classes, types)
    out += cm_aw_mutants(lines, meths, classes)
    bodies = [(m.line, next((o.line for o in meths if o.line > m.line), len(lines) + 1), m) for m in meths]
    for first, end, meth in bodies:
        span = range(first, end)
        if meth.name.startswith("fz_"):
            continue
        # the locals of a type with a word: the only ones these classes' freezes are about
        worded = {m.group("x"): m.group("t") for n in span if (m := re.match(r"\s*(?P<x>v_[\w$']+) := alloc_(?P<t>struct_[0-9]+_[\w$']+)\(\)$", lines[n - 1])) and m.group("t") in types}
        mine = lambda text: any(re.search(rf"(?<![\w$']){re.escape(x)}(?![\w$'])", text) for x in worded)
        freezes = [n for n in span if lines[n - 1].strip().startswith("exhale acc(") and "write / 2" in lines[n - 1] and "lvloc(" not in lines[n - 1] and mine(lines[n - 1])]
        calls = [n for n in span if re.match(r"\s*fz_(?:arr|sarr|carr)_", lines[n - 1]) and worded]

        def whole(n: int, recv: str | None = None) -> str:
            return cm_whole(lines[n - 1], recv)

        if (freezes or calls) and "cm-freeze-pair" in classes and not meth.name.startswith("program_start"):
            drops = set(freezes) | set(calls)
            edits = {n: new for n in span if n not in drops and (new := whole(n)) != lines[n - 1] and not lines[n - 1].strip().startswith(("requires ", "ensures "))}
            out.append(Mutant("cm-freeze-pair", min(drops), f"{meth.name}: the freeze and the half of every exit dropped", edits, drops=drops))
        if "cm-freeze-leaf" in classes:
            for n in freezes:
                m = re.match(r"\s*exhale acc\((?P<r>.+?)\.v_[\w$']+, write / 2\) && acc\(", lines[n - 1])
                if m is None or len(freezes) < 2 and not calls:
                    continue
                recv = m.group("r")
                edits = {k: new for k in span if k != n and not lines[k - 1].strip().startswith(("requires ", "ensures ")) and (new := whole(k, recv)) != lines[k - 1]}
                out.append(Mutant("cm-freeze-leaf", n, f"{meth.name}: the freeze of the leaf at {n} and its share of the exits dropped", edits, drops={n}))
        if "cm-object-leaf" in classes:
            for n in freezes:
                m = re.match(r"\s*exhale acc\((?P<r>loc\(member\((?P<x>v_[\w$']+), (?P<k>[0-9]+)\), 0\))\.v_[\w$']+, write / 2\) && acc\(", lines[n - 1])
                if m is None or m.group("x") not in worded or any(e.split(":")[0].split("_")[0] == m.group("k") for e in types[worded[m.group("x")]]):
                    continue
                recv = m.group("r")
                edits = {k: new for k in span if k != n and not lines[k - 1].strip().startswith(("requires ", "ensures ")) and (new := whole(k, recv)) != lines[k - 1]}
                out.append(Mutant("cm-object-leaf", n, f"{meth.name}: of a `const` object the freeze of `{recv}` and its share of the exits dropped", edits, drops={n}))
        if "cm-row-temp" in classes:
            rooted = {m.group("t") for n in span if (m := re.match(r"\s*assert perm\(loc\(member\((?P<t>t__[0-9]+), [0-9]+\), 0\)\.[vd]_[\w$']+\) >= \(write / 2\)$", lines[n - 1]))}
            for n in span:
                if (m := re.match(r"(?P<head>\s*(?P<t>t__[0-9]+) := )(?P<e>.+)$", lines[n - 1])) and m.group("t") in rooted:
                    out.append(Mutant("cm-row-temp", n, f"{meth.name}: {m.group('t')} bound to no place", {n: m.group("head") + "null"}))
                    out.append(Mutant("cm-row-temp", n, f"{meth.name}: {m.group('t')} bound to a member that no word names", {n: m.group("head") + f"loc(member({m.group('e')}, 99), 0)"}))
            # the pointer to a global array that a half row's place starts from, bound to no place and to another global's block
            halved = {x for n in span if "write / 2" in lines[n - 1] and lines[n - 1].strip().startswith(("assert ", "invariant ")) for x in re.findall(r"(?<![\w$'])ga_[\w$']+", lines[n - 1])}
            blocks = [m.group("g") for text in lines if (m := re.match(r"\s*unique function (?P<g>GB_[\w$']+)\(\): Block$", text))]
            for n in span:
                if (m := re.match(r"(?P<head>\s*(?P<t>ga_[\w$']+) := )loc\((?P<g>GB_[\w$']+)\(\), 0\)$", lines[n - 1])) and m.group("t") in halved:
                    out.append(Mutant("cm-row-temp", n, f"{meth.name}: {m.group('t')} bound to no place", {n: m.group("head") + "null"}))
                    for g in [g for g in blocks if g != m.group("g")] or ["GB_no_such_global__99"]:
                        out.append(Mutant("cm-row-temp", n, f"{meth.name}: {m.group('t')} bound to the block of {g}", {n: m.group("head") + f"loc({g}(), 0)"}))
        if "cm-global-loop-write" in classes:
            of_global = lambda e: re.search(r"(?<![\w$'])(?:GB|ga)_", e) is not None
            bound = {m.group("t") for n in span if (m := re.match(r"\s*(?P<t>t__[0-9]+) := (?P<e>.+)$", lines[n - 1])) and of_global(m.group("e"))}
            for n in span:
                if not lines[n - 1].strip().startswith("invariant "):
                    continue
                for start, stop, recv, field, amount in cm_accs(lines[n - 1]):
                    if amount == "write / 2" and (of_global(recv) or bound & set(re.findall(r"(?<![\w$'])t__[0-9]+", recv))):
                        out.append(Mutant("cm-global-loop-write", n, f"{meth.name}: the loop row at {n}, {recv}.{field} at `write`", {n: lines[n - 1][:start] + lines[n - 1][stop:]}))
        if meth.name == "program_start":
            done: set[str] = set()
            for n in span:
                for start, stop, recv, field, amount in cm_accs(lines[n - 1]):
                    if not cm_judged(recv, tagged) or "GB_" not in recv or (recv, field) in done:
                        continue
                    done.add((recv, field))
                    if amount == "write / 2" and "cm-global-write" in classes:
                        out.append(Mutant("cm-global-write", n, f"program_start at {n}: {recv}.{field} at `write`", {n: lines[n - 1][:start] + lines[n - 1][stop:]}))
                    elif amount is None and "cm-global-half" in classes:
                        out.append(Mutant("cm-global-half", n, f"program_start at {n}: {recv}.{field} at the half", {n: lines[n - 1][:start] + ", write / 2" + lines[n - 1][stop:]}))
            continue
        # the atoms: the `requires` and `ensures` of a method
        contract = [n for n in span if lines[n - 1].strip().startswith(("requires ", "ensures "))]
        stated: dict[str, list[tuple[int, int, int, str, str, str | None]]] = {"requires": [], "ensures": []}
        for n in contract:
            for start, stop, recv, field, amount in cm_accs(lines[n - 1]):
                if cm_judged(recv, tagged):
                    stated[lines[n - 1].split()[0]].append((n, start, stop, recv, field, amount))
        if "cm-block-half" in classes:
            witness = dict(re.findall(r"(?<![\w$'])([\w$']+)=(struct_[0-9]+_[\w$']+)(?![\w$',:])", lines[meth.line - 1]))
            done: set[tuple[str, str]] = set()
            for n, start, stop, recv, field, amount in [r for rows in stated.values() for r in rows]:
                m = re.match(r"loc\(member\((?P<x>[\w$']+), (?P<k>[0-9]+)\), 0\)$", recv)
                if m is None or amount is not None or (m.group("x"), field) in done:
                    continue
                kind = lines[n - 1].split()[0]
                if f"acc(lvloc(block_of({m.group('x')})).lv)" not in "".join(lines[k - 1] for k in contract if lines[k - 1].split()[0] == kind):
                    continue
                entries = types.get(witness.get(m.group("x"), ""), [])
                if not any(e.split(":")[0] == m.group("k") for e in entries):
                    continue
                done.add((m.group("x"), field))
                out.append(Mutant("cm-block-half", n, f"{meth.name}: {recv}.{field} at the half beside the block's full liveness", {n: lines[n - 1][:start] + ", write / 2" + lines[n - 1][stop:]}))
        halves = {(r, f) for rows in stated.values() for _n, _a, _b, r, f, amount in rows if amount == "write / 2"}
        if not halves:
            continue
        if "cm-atom-write" in classes:
            for n, start, stop, recv, field, amount in stated["requires"]:
                if amount == "write / 2" and any(r == recv and f == field and a == "write / 2" for _n, _x, _y, r, f, a in stated["ensures"]):
                    out.append(Mutant("cm-atom-write", n, f"{meth.name}: {recv}.{field} of the requires at `write`", {n: lines[n - 1][:start] + lines[n - 1][stop:]}))
        if "cm-atom-half" in classes:
            for rows in stated.values():
                for n, start, stop, recv, field, amount in rows:
                    if amount is None:
                        out.append(Mutant("cm-atom-half", n, f"{meth.name}: {recv}.{field} at the half", {n: lines[n - 1][:start] + ", write / 2" + lines[n - 1][stop:]}))
                        break
    if "cm-row-ge" in classes:
        for first, end, meth in bodies:
            span = range(first, end)
            if not any(">= (write / 2)" in lines[n - 1] for n in span):
                continue
            for n in span:
                text = lines[n - 1]
                m = re.match(r"^(?P<i>\s*assert perm\(loc\(member\(.*\)\.[vd]_[\w$']+\)) == write$", text)
                if m is not None:
                    out.append(Mutant("cm-row-ge", n, f"{meth.name}: the row at {n} asks the half", {n: m.group("i") + " >= (write / 2)"}))
    return out


def wf_own_tie_mutants(lines: list[str], meths: list[Method]) -> list[Mutant]:
    """`wf-own-tie` (record 0082 item 5 (b); contracts): in a definition check, the tie `hvq_..(offset_of(p) + 0) == hv_n_st` of the formal's own place at `offset_of(p) + 1`, and to `hv_<n+1>_st`."""
    tie = re.compile(r"^(?P<a>\s*requires hvq_[\w$']+\(offset_of\([\w$']+\)) \+ 0(?P<b>\) == hv_)(?P<n>[0-9]+)(?P<c>(?:_m[0-9]+)*_(?:pre|post))$")
    out: list[Mutant] = []
    for n, text in enumerate(lines, start=1):
        if (m := tie.match(text)) is None:
            continue
        out.append(Mutant("wf-own-tie", n, f"the tie at {n} is at the next slot", {n: f"{m.group('a')} + 1{m.group('b')}{m.group('n')}{m.group('c')}"}))
        out.append(Mutant("wf-own-tie", n, f"the tie at {n} is to another number's ghost", {n: f"{m.group('a')} + 0{m.group('b')}{int(m.group('n')) + 1}{m.group('c')}"}))
        head, rest = m.group("a").split("requires ", 1)
        out.append(Mutant("wf-own-tie", n, f"the tie at {n} is at the next slot, in parentheses", {n: f"{head}requires ({rest} + 1{m.group('b')}{m.group('n')}{m.group('c')})"}))
    return out


def _rank_operand(s: str, i: int) -> str:
    """The balanced text that starts at `s[i]` and ends before the first unmatched `)`."""
    depth = 0
    j = i
    while j < len(s) and (s[j] != ")" or depth):
        depth += {"(": 1, ")": -1}.get(s[j], 0)
        j += 1
    return s[i:j]


def _rank_parts(a: str, b: str, op: str) -> dict[str, str]:
    """The arms of the emitter's order of `a` and `b` (record 0088 item 1a), as text."""
    strict = "<" if op[0] == "<" else ">"
    edge = (f"(!((index_of(block_of({a})) < index_of(block_of({b}))) ? ((offset_of({a}) == len(block_of({a}))) && (offset_of({b}) == 0)) : "
            f"((offset_of({b}) == len(block_of({b}))) && (offset_of({a}) == 0))))")
    return {"block": f"(block_of({a}) == block_of({b}))", "offsets": f"(offset_of({a}) {op} offset_of({b}))",
            "sibling": f"(parent_of(block_of({a})) == parent_of(block_of({b})))", "edge": edge,
            "index": f"(index_of(block_of({a})) {strict} index_of(block_of({b})))", "rank": f"(rank({a}) {op} rank({b}))"}


def _rank_text(q: dict[str, str]) -> str:
    return f"{q['block']} ? {q['offsets']} : (({q['sibling']} && {q['edge']}) ? {q['index']} : {q['rank']})"


def _rank_uses(line: str) -> list[tuple[str, str, str, str]]:
    """(a, b, op, the order's text) of every order in `line`."""
    out = []
    for m in re.finditer(r"\(rank\(", line):
        a = _rank_operand(line, m.end())
        rest = line[m.end() + len(a):]
        if not (o := re.match(r"\) (<=|<|>=|>) rank\(", rest)):
            continue
        b = _rank_operand(line, m.end() + len(a) + o.end())
        whole = _rank_text(_rank_parts(a, b, o.group(1)))
        if whole in line:
            out.append((a, b, o.group(1), whole))
    return out


def rank_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """Record 0088 item 1a: one change of one order of two pointers, of the test of one complete object that stands for it, or of `rank`'s declaration."""
    out: list[Mutant] = []
    dropped: set[int] = set()  # the rows that `rank-row-of-two-dropped` has taken, one mutant a row
    for n, line in enumerate(lines, start=1):
        if "rank-axiom" in classes and line.strip() == "function rank(r: Ref): Int":
            out.append(Mutant("rank-axiom", n, "`rank` given an axiom", inserts=[(n, "  axiom rank_mutant { forall r: Ref :: { rank(r) } rank(r) > 0 }", 0)]))
        for a, b, op, whole in dict.fromkeys(_rank_uses(line)):
            parts = _rank_parts(a, b, op)
            def change(cls: str, what: str, **new: str) -> None:
                if cls in classes and a != b:
                    out.append(Mutant(cls, n, f"the order of `{a}` and `{b}`: {what}", {n: line.replace(whole, _rank_text({**parts, **new}), 1)}))
            strict = "<" if op[0] == "<" else ">"
            change("rank-edge-dropped", "the edge test taken out", edge="true")
            change("rank-index-weak", "the index comparison not strict", index=parts["index"].replace(f")) {strict} index_of", f")) {strict}= index_of"))
            change("rank-index-turned", "the index comparison turned round", index=parts["index"].replace(f")) {strict} index_of", f")) {'>' if strict == '<' else '<'} index_of"))
            swapped = _rank_parts(b, a, op)
            for arm in ("offsets", "index", "rank"):
                change("rank-refs-swapped", f"the references exchanged in the {arm} arm", **{arm: swapped[arm]})
            if "rank-plain-offsets" in classes and a != b:
                out.append(Mutant("rank-plain-offsets", n, f"the order of `{a}` and `{b}`: the offsets alone", {n: line.replace(whole, f"offset_of({a}) {op} offset_of({b})", 1)}))
            other = {"<": "<=", "<=": "<", ">": ">=", ">=": ">"}[op]
            change("rank-op", "another operator in the rank arm", rank=_rank_parts(a, b, other)["rank"])
            if not classes & {"rank-one-dropped", "rank-one-weakened", "rank-row-of-two-dropped"}:
                continue
            nonnull = f"(({a} != null) && ({b} != null))"
            same = f"(lvloc(block_of({a})) == lvloc(block_of({b})))"
            one = f"{nonnull} && {same}"
            changes = [("rank-one-dropped", "the test taken away", one, "true"), ("rank-one-weakened", "no `lvloc` equality", one, f"{nonnull} && true"),
                       ("rank-one-weakened", "no null test", one, f"true && {same}")]
            joined = f"(({one}) && ({whole}))"
            starts = [m.line for m in meths if m.line <= n]
            first = max(starts) if starts else 1
            last = min([m.line - 1 for m in meths if m.line > n], default=len(lines))
            rows = [k for k in range(first, last + 1) if lines[k - 1].strip().startswith("assert") and lines[k - 1].rstrip().endswith((one, f"({one})"))]
            if joined in line:
                # a row of the two earlier in the method states the same fact: the conjuncts are then no news, the mutant would be an equivalent one
                for cls, what, old, new in [] if any(k < n for k in rows) else changes:
                    if cls in classes:
                        out.append(Mutant(cls, n, f"the order of `{a}` and `{b}`: {what}", {n: line.replace(joined, f"(({new}) && ({whole}))", 1)}))
                continue
            if not rows:
                continue
            if "rank-row-of-two-dropped" in classes:
                tail = f" ==> ({one})"
                guards = [lines[k - 1].strip()[len("assert "):-len(tail)] for k in rows if lines[k - 1].rstrip().endswith(tail)]
                if len(rows) == 2 == len(guards) and (guards[1] == f"(!{guards[0]})" or guards[0] == f"(!{guards[1]})"):
                    # the row nearest before the use is the one the use leans on: without it only the row of the opposite guard is left
                    k = max((k for k in rows if k < n), default=None)
                    if k is not None and k not in dropped:
                        dropped.add(k)
                        out.append(Mutant("rank-row-of-two-dropped", n, f"the order of `{a}` and `{b}`: its row at line {k} dropped, the row of the opposite guard left", drops={k}))
            if "rank-one-dropped" in classes:
                out.append(Mutant("rank-one-dropped", n, f"the order of `{a}` and `{b}`: its {len(rows)} row(s) dropped", drops=set(rows)))
            if "rank-one-weakened" in classes:
                for _cls, what, old, new in changes[1:]:
                    out.append(Mutant("rank-one-weakened", n, f"the order of `{a}` and `{b}`: its rows with {what}", {k: lines[k - 1].replace(old, new) for k in rows}))
                edits = {k: re.sub(r"^(\s*assert )(.*)$", r"\1false ==> (\2)", lines[k - 1]) for k in rows}
                out.append(Mutant("rank-one-weakened", n, f"the order of `{a}` and `{b}`: its rows behind `false ==>`", edits))
    return out


# record 0086 item 11: an assignment of a named amount or of a step of a minimum, as the lowering writes it
_AMOUNT_LINE = re.compile(r"^(?P<ind>\s*)(?P<x>(?:amt|mn)__\d+) := (?P<rhs>.+)$")
_AMOUNT_STEP = re.compile(r"^\((?P<a>.+?) < (?P<b>.+)\) \? (?P=a) : (?P=b)$")
_OUTPUT_TERM = re.compile(r"\(\(none < (?P<o>t__\d+)\) \? (?P=o) : write\)")


def amount_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The amount classes: per assignment of a named amount, its place (twice, behind its first row, a statement or a call before its readers), its value (a cap alone, the other minimum, a sum, a skipped step,
    the guard of an output term) and the call that takes it."""
    out: list[Mutant] = []
    heads = [i for i, l in enumerate(lines) if l.startswith("method ")] + [len(lines)]
    for start, end in zip(heads, heads[1:]):
        body = range(start + 1, end + 1)
        word = {}
        rows = [(n, m) for n in body if (m := _AMOUNT_LINE.match(lines[n - 1]))]
        for n, m in rows:
            ind, x, rhs = m.group("ind"), m.group("x"), m.group("rhs")
            name = lines[start].split("(")[0].removeprefix("method ")

            def add(cls: str, desc: str, **kw) -> None:
                if cls in classes:
                    out.append(Mutant(cls, n, f"{name}: {x}: {desc}", **kw))

            def value(cls: str, desc: str, new: str) -> None:
                if new != rhs:
                    add(cls, desc, edits={n: f"{ind}{x} := {new}"})

            w = re.compile(rf"(?<![\w$']){x}(?![\w$'])")
            readers = [k for k in body if k > n and w.search(lines[k - 1])]
            add("amt-doubled", "assigned twice", double_after=n)
            value("amt-wildcard", "a `wildcard`", "wildcard")
            if readers:
                first = readers[0]
                if lines[first - 1].strip().startswith("assert "):
                    add("amt-after-row", "assigned behind the row that reads it", drops={n}, inserts=[(first, lines[n - 1], 0)], carry=True)
                add("amt-barrier", "a field assignment before its first reader", inserts=[(n, f"{ind}v_amt__0.v_int := 0", 0)])
            call = next((k for k in readers if re.match(r"^\s*(?:[\w$']+(?:, [\w$']+)* := )?f_[\w$']+\(", lines[k - 1])), 0)
            if call:
                add("amt-second-call", "taken by a second call", double_after=call)
                add("amt-between-call", "a call in front of its first reader", inserts=[(n, lines[call - 1].replace(f"{x}", "write"), 0)])
            if (d := re.search(r" / (\d+)$", rhs)) is not None:
                value("amt-cap-alone", "`write` alone", f"write / {d.group(1)}")
                if "amt_0" in lines[start]:
                    value("amt-cap-alone", "the caller's amount alone", f"amt_0 / {d.group(1)}")
            if (s := _AMOUNT_STEP.match(rhs)) is not None:
                a, b = s.group("a"), s.group("b")
                value("amt-max", "the maximum", f"({a} < {b}) ? {b} : {a}")
                value("amt-turned", "the comparison turned round", f"({b} < {a}) ? {a} : {b}")
                value("amt-sum", "a sum", f"{a} + {b}")
            for used in re.findall(r"(?<![\w$'])mn__(\d+)(?![\w$'])", rhs):
                if int(used) > 1:
                    value("amt-step-skipped", f"`mn__{used}` replaced by the step before it", re.sub(rf"(?<![\w$'])mn__{used}(?![\w$'])", f"mn__{int(used) - 1}", rhs))
            if (o := _OUTPUT_TERM.search(rhs)) is not None:
                term, t_o = o.group(0), o.group("o")
                value("amt-guard-dropped", "the output term without its guard", rhs.replace(term, t_o))
                value("amt-guard-swapped", "the output term's arms exchanged", rhs.replace(term, f"((none < {t_o}) ? write : {t_o})"))
                value("amt-not-output", "a guarded term over no output temporary", rhs.replace(term, f"((none < {x}) ? {x} : write)"))
    return out


# record 0086 item 10 (b): a temporary assigned an expression that holds a conditional, as the lowering writes it
_BOUND_LINE = re.compile(r"^(?P<ind>\s*)(?P<x>(?:t|b|bl)__\d+) := (?P<rhs>.*\?.*)$")


def bound_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The bound-argument classes: per temporary of a conditional that a call takes, its assignment (twice, behind the row that reads it), what its value reads (assigned or written between) and the call
    that takes it (the value written out)."""
    out: list[Mutant] = []
    heads = [i for i, l in enumerate(lines) if l.startswith("method ")] + [len(lines)]
    for start, end in zip(heads, heads[1:]):
        body = range(start + 1, end + 1)
        types = {m.group(1): m.group(2) for n in body if (m := re.match(r"^\s*var ([\w$']+): (\w+)", lines[n - 1]))}
        name = lines[start].split("(")[0].removeprefix("method ")
        for n in body:
            m = _BOUND_LINE.match(lines[n - 1])
            if m is None or types.get(m.group("x")) not in ("Ref", "Int", "Bool"):
                continue
            ind, x, rhs = m.group("ind"), m.group("x"), m.group("rhs")
            w = re.compile(rf"(?<![\w$']){x}(?![\w$'])")
            readers = [k for k in body if k > n and w.search(lines[k - 1])]
            call = next((k for k in readers if re.match(r"^\s*(?:[\w$']+(?:, [\w$']+)* := )?f_[\w$']+\(", lines[k - 1])), 0)
            if not call:
                continue

            def add(cls: str, desc: str, **kw) -> None:
                if cls in classes:
                    out.append(Mutant(cls, n, f"{name}: {x}: {desc}", **kw))

            add("ba-doubled", "assigned twice", double_after=n)
            if readers[0] != call and lines[readers[0] - 1].strip().startswith("assert "):
                add("ba-after-row", "assigned behind the row that reads it", drops={n}, inserts=[(readers[0], lines[n - 1], 0)], carry=True)
            operand = next((v for v in re.findall(r"(?<![\w$'.])[\w$']+", rhs) if types.get(v) in ("Ref", "Int", "Bool")), None)
            if operand is not None:
                zero = {"Ref": "null", "Int": "0", "Bool": "false"}[types[operand]]
                add("ba-operand-assigned", f"`{operand}` assigned before the call", inserts=[(call - 1, f"{ind}{operand} := {zero}", 0)])
            if re.search(r"\.\s*[A-Za-z_]", rhs):
                add("ba-memory-written", "a field assignment before the call", inserts=[(call - 1, f"{ind}v_amt__0.v_int := 0", 0)])
            line = lines[call - 1]
            add("ba-written-out", "the call takes the value written out", edits={call: line[:line.index("(")] + w.sub(lambda _m: rhs, line[line.index("("):])})
    return out


# record 0087 item 5: a row of a held group as a loop asserts it (a `const` block's or a literal's permission rows and liveness row)
_GL_ROW = re.compile(r"^\s*assert (?:acc\(loc\((?:member\(loc\()*GB_|forall k: Int(?:, j: Int)? :: \{ loc\((?:block_of\(LIT_|GB_|member\(loc\(GB_)|(?:acc|perm)\(lvloc\((?:GB_|block_of\(LIT_))")
# the liveness row of a group in its two forms: the permission row of a loop, the comparison of a return or a call
_GL_HELD = re.compile(r"^(\s*)assert acc\((lvloc\((?:GB_[\w$']+\(\)|block_of\(LIT_[0-9]+\(\)\))\)\.lv), (write / [0-9]+)\)$")
_GL_COMPARED = re.compile(r"^(\s*)assert perm\((lvloc\((?:GB_[\w$']+\(\)|block_of\(LIT_[0-9]+\(\)\))\)\.lv)\) >= \((write / [0-9]+)\)$")


# record 0087 item 5: a joined row, the conjunction of the rows of one field
_GL_JOINED = re.compile(r"^\s*assert .*\) && (?:acc\(|\(forall )")


def gl_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The `gl-` classes (record 0087 item 5): the group's rows directly before a loop's `while` and at the end of its body, dropped (one row, one run, both), doubled, two permission rows exchanged, at another share,
    moved above the statement before them, stated at the two places of a loop that has none, or mapped to another category; a loop's liveness row restated as the comparison of a return, and that comparison,
    where a return or a call makes it, restated as the permission row."""
    out: list[Mutant] = []
    heads = [(n, len(t) - len(t.lstrip())) for n, t in enumerate(lines, start=1) if t.lstrip().startswith("while (")]
    loops = []
    joins_of: dict[int, tuple[list[int], list[int]]] = {}
    for head, indent in heads:
        close = next((m for m in range(head + 1, len(lines) + 1) if lines[m - 1] == " " * indent + "}"), 0)
        if not close:
            continue
        entry: list[int] = []
        end: list[int] = []
        joined: tuple[list[int], list[int]] = ([], [])
        for run, joins, at in ((entry, joined[0], head - 1), (end, joined[1], close - 1)):
            while at >= 1 and (_GL_JOINED.match(lines[at - 1]) is not None or (run is entry and not joins and lines[at - 1].lstrip().startswith("label "))):
                if _GL_JOINED.match(lines[at - 1]) is not None:
                    joins.insert(0, at)
                at -= 1
            while at >= 1 and ((_GL_ROW.match(lines[at - 1]) is not None and _GL_JOINED.match(lines[at - 1]) is None) or (run is entry and not run and lines[at - 1].lstrip().startswith("label "))):
                if _GL_ROW.match(lines[at - 1]) is not None:
                    run.insert(0, at)
                at -= 1
        loops.append((head, close, entry, end))
        joins_of[head] = joined

    def add(cls: str, line: int, desc: str, **kw) -> None:
        if cls in classes:
            out.append(Mutant(cls, line, desc, **kw))

    with_runs = [x for x in loops if x[2] or x[3]]
    for head, close, entry, end in with_runs:
        for name, run, joins in (("before the loop", entry, joins_of[head][0]), ("at the end of the body", end, joins_of[head][1])):
            for n in joins:
                add("gj-dropped", n, f"a joined row {name} dropped", drops={n})
                add("gj-operand", n, f"a joined row {name} without its last operand", edits={n: lines[n - 1].rpartition(" && ")[0]})
            # a conjunction over a field of `const` objects alone, after the run: no literal among its rows, so it is not due
            const = next((n for n in run if "acc(loc(" in lines[n - 1] and "GB_" in lines[n - 1]), 0)
            if const:
                row = lines[const - 1].split("assert ", 1)[1]
                after = (joins or run)[-1]
                add("gj-const-field", after, f"a joined row over a field of `const` objects alone {name}", inserts=[(after, f"{lines[const - 1]} && {row}", const)])
            if not run:
                continue
            for n in run:
                add("gl-row-dropped", n, f"a group row {name} dropped", drops={n})
                add("gl-row-doubled", n, f"a group row {name} stated twice", double_after=n)
                share = re.sub(r"write / ([0-9]+)", lambda m: f"write / {2 * int(m.group(1))}", lines[n - 1])
                if share != lines[n - 1]:
                    add("gl-share", n, f"a group row {name} at half its share", edits={n: share})
                add("gl-category", n, f"a group row {name} mapped to `check`", retags={n: ("check", "another text")})
                if (m := _GL_HELD.match(lines[n - 1])) is not None:
                    add("gl-live-compared", n, f"the liveness row {name} as a comparison of `perm`", edits={n: f"{m[1]}assert perm({m[2]}) >= ({m[3]})"})
            for a, b in zip(run, run[1:]):
                if "acc(" in lines[a - 1] and "acc(" in lines[b - 1]:
                    add("gl-rows-swapped", a, f"two permission rows {name} exchanged", edits={a: lines[b - 1], b: lines[a - 1]})
            # above the line that stands before the run
            above = run[0] - 1
            add("gl-run-early", run[0], f"the rows {name} stand above the statement before them", drops=set(run) | set(joins), inserts=[(above - 1, lines[n - 1], n) for n in run + joins], carry=True)
        add("gl-entry-run-dropped", head, "the rows before the loop dropped", drops=set(entry) | set(joins_of[head][0]))
        add("gl-end-run-dropped", head, "the rows at the end of the body dropped", drops=set(end) | set(joins_of[head][1]))
        add("gl-runs-dropped", head, "the rows at both places dropped", drops=set(entry) | set(end) | set(joins_of[head][0]) | set(joins_of[head][1]))
    at_loops = {n for _h, _c, entry, end in loops for n in entry + end} | {n for two in joins_of.values() for n in two[0] + two[1]}
    if with_runs:
        for n, t in enumerate(lines, start=1):
            if n not in at_loops and (m := _GL_COMPARED.match(t)) is not None:
                add("gl-live-elsewhere", n, "the liveness comparison of a return or a call as a permission row", edits={n: f"{m[1]}assert acc({m[2]}, {m[3]})"})
        first, _c, entry, end = with_runs[0]
        entry, end = entry + joins_of[first][0], end + joins_of[first][1]
        for head, close, a, b in loops:
            if a or b:
                continue
            indent = lines[head - 1][:len(lines[head - 1]) - len(lines[head - 1].lstrip())]
            add("gl-run-planted", head, "the rows of another loop at this loop's two places", inserts=[(head - 1, indent + lines[n - 1].strip(), n) for n in entry] + [(close - 1, indent + "  " + lines[n - 1].strip(), n) for n in end])
    return out


# record 0087 items 2 and 4: a carried ghost's assignment
_CG_ASSIGN = re.compile(r"^(\s*)(lpb|lob)_([0-9]+__[0-9]+) := (.+)$")


def _method_spans(lines: list[str], meths: list[Method]) -> list[tuple[int, int]]:
    """(the first line, the last line) of every method, 1-based."""
    starts = [m.line for m in meths] + [len(lines) + 1]
    return [(a, b - 1) for a, b in zip(starts, starts[1:])]


def cg_mutants(lines: list[str], meths: list[Method], classes: frozenset[str]) -> list[Mutant]:
    """The `cg-` classes (record 0087 items 2 and 4), over every carried site of a method: a run of assignments dropped or made a third time, the flag true whatever the pointer or the guard,
    the body's end taking the entry's pointer, taking its values before the site's rows or after a read under the flag, a conjunct dropped, without its guard, or assumed, another guard in
    every place that takes it, a read comparing the current pointer or another member or giving a value where its guard fails, an entry ghost beside, and no block read through the ghosts."""
    out: list[Mutant] = []

    def add(cls: str, line: int, desc: str, **kw) -> None:
        if cls in classes:
            out.append(Mutant(cls, line, desc, **kw))

    for first, last in _method_spans(lines, meths):
        sites: dict[str, list[int]] = {}
        for n in range(first, last + 1):
            if m := _CG_ASSIGN.match(lines[n - 1]):
                if m[2] == "lpb":
                    sites.setdefault(m[3], []).append(n)
        for t, at in sorted(sites.items()):
            pg, og = f"lpb_{t}", f"lob_{t}"
            pairs = [(n, m) for n in at if (m := _CG_ASSIGN.match(lines[n])) is not None and m[2] == "lob" and m[3] == t]
            entry = [(n, m) for n, m in pairs if not re.fullmatch(r"t__[0-9]+", lines[n - 1].split(":= ", 1)[1])]
            end = [(n, m) for n, m in pairs if re.fullmatch(r"t__[0-9]+", lines[n - 1].split(":= ", 1)[1])]
            if len(entry) != 1 or len(end) != 1:
                continue
            (a, am), (z, zm) = entry[0], end[0]
            indent, pointer = am[1], lines[a - 1].split(":= ", 1)[1]
            taken = lines[z - 1].split(":= ", 1)[1]
            for n, name in ((a, "the entry's"), (z, "the body's end")):
                add("cg-entry-dropped" if n == a else "cg-end-dropped", n, f"{name} values of `{og}` dropped", drops={n, n + 1})
                add("cg-entry-dropped" if n == a else "cg-end-dropped", n, f"{name} flag `{og}` dropped", drops={n + 1})
            add("cg-assigned-again", a, f"`{og}` assigned a third time", double_after=a + 1)
            for n, value, what in ((a, am[4], pointer), (z, zm[4], taken)):
                null = re.search(r" != null\)?$", value)
                if null and " && " in value:
                    guard = value[: value.rindex(" && ")]
                    add("cg-live-always", n, f"`{og}` true where the pointer is null", edits={n + 1: f"{indent if n == a else zm[1]}{og} := {guard}"})
                    rest = value[value.rindex(" && ") + 4:]
                    add("cg-guard-dropped", n, f"`{og}` true where the site's guard is false", edits={n + 1: f"{indent if n == a else zm[1]}{og} := {rest}"})
            add("cg-end-stale", z, f"`{pg}` takes the entry's pointer at the body's end", edits={z: f"{zm[1]}{pg} := {pointer}"})
            # before the site's rows: right after the locals that hold the pointer and the guard
            locals_ = [n for n in range(z - 1, first, -1) if re.match(r"^\s*t__[0-9]+ := ", lines[n - 1]) and (lines[n - 1].split(":= ", 1)[0].strip() == taken or lines[n - 1].split(":= ", 1)[0].strip() in zm[4])]
            if locals_:
                after = max(locals_)
                add("cg-end-early", z, "the body's end values taken before the site's rows", drops={z, z + 1}, inserts=[(after, lines[z - 1], z), (after, lines[z], z + 1)], carry=True)
            read = next((n for n in range(z + 2, last + 1) if og in lines[n - 1] and re.match(r"^\s*(t__[0-9]+ := |if \(.*\) \{ \}$)", lines[n - 1])), 0)
            if read:
                add("cg-end-late", z, "the body's end values taken after a read under the flag", drops={z, z + 1}, inserts=[(read, lines[z - 1], z), (read, lines[z], z + 1)], carry=True)
            # one wrong guard in all three places that take it: only the site's own `guard ==> pointer != null` still says what it is
            live = next((n for n in range(first, last + 1) if lines[n - 1].lstrip().startswith(f"invariant {og} == ")), 0)
            if live and " && " in am[4] and " && " in zm[4]:
                add("cg-guard-everywhere", a, f"`{og}` takes the null test alone wherever it takes the guard",
                    edits={a + 1: f"{indent}{og} := {am[4][am[4].rindex(' && ') + 4:]}", z + 1: f"{zm[1]}{og} := {zm[4][zm[4].rindex(' && ') + 4:]}",
                           live: f"{lines[live - 1].split(' == ', 1)[0]} == {am[4][am[4].rindex(' && ') + 4:]}"})
            conjuncts = [n for n in range(first, last + 1) if lines[n - 1].lstrip().startswith((f"invariant {og} == ", f"invariant {og} ==> "))]
            for n in conjuncts:
                add("cg-conjunct-dropped", n, f"a conjunct of `{og}` dropped", drops={n})
                head = lines[n - 1].lstrip()
                if head.startswith(f"invariant {og} == ") and " && " in am[4]:
                    add("cg-conjunct-unguarded", n, "the liveness conjunct without the site's guard", edits={n: lines[n - 1].split(" == ", 1)[0] + " == (" + am[4][am[4].rindex(" && ") + 4:] + ")"})
                add("cg-conjunct-assumed", n, f"a conjunct of `{og}` assumed", inserts=[(a + 1, indent + "inhale " + head[len("invariant "):], 0)])
            reads = [n for n in range(first, last + 1) if f"member({pg}, " in lines[n - 1]]
            for n in reads[:2] + reads[-1:]:
                add("cg-read-pointer", n, "a read under the flag compares the current pointer", edits={n: lines[n - 1].replace(f"member({pg}, ", f"member({pointer}, ", 1)})
                other = re.sub(rf"member\({pg}, ([0-9]+)\)", lambda m: f"member({pg}, {int(m[1]) + 1})", lines[n - 1], count=1)
                add("cg-read-member", n, "a read under the flag compares another member of the block", edits={n: other})
                wrong = re.sub(r"(&& true\)\) \? .*?) : (?:null|false|0)(?=\)|$)", lambda m: f"{m[1]} : {pointer}", lines[n - 1], count=1)
                if wrong != lines[n - 1]:
                    add("cg-read-else", n, "a read under the flag gives the entry's pointer where its guard fails", edits={n: wrong})
            tokens = {n for n in range(first, last + 1) if lines[n - 1].lstrip().startswith("invariant ") and re.search(rf"acc\(loc\(block_of\(\(*(?:{og}|lob_[0-9]+__[0-9]+) && ", lines[n - 1]) and og in lines[n - 1]}
            if tokens:
                add("cg-no-site", min(tokens), "no site of the loop holds a block that is read through the ghosts", drops=tokens)
            decl = next((n for n in range(first, last + 1) if re.match(rf"^\s*var {og}: Bool$", lines[n - 1])), 0)
            if decl:
                add("cg-entry-ghost", decl, "an entry ghost beside the carried ones", inserts=[(decl, lines[decl - 1].replace(og, f"eob_{t}"), 0)])
    return out


def generate(lines: list[str], classes: frozenset[str], scope: str, map_text: str | None = None) -> list[Mutant]:
    """Every mutant of the requested classes of one file, in a deterministic order."""
    meths = methods_of(lines)
    types = struct_types(lines)
    out: list[Mutant] = []
    in_scope = [m for m in meths if scope == "contracts" or not m.has_body]
    if classes & FNPTR_CLASSES:
        out += fnptr_mutants(lines, meths, classes, map_text)
    if classes & CELL_CLASSES:
        out += cell_mutants(lines, meths, classes, scope)
    if classes & ELEM_CLASSES:
        out += elem_mutants(lines, meths, classes, scope)
    if classes & PLACE_CLASSES:
        out += place_mutants(lines, meths, classes, scope)
    if classes & CLAUSE_CLASSES:
        out += clause_mutants(lines, classes, map_text)
    if classes & CB_CLASSES:
        out += callback_getter_mutants(lines, classes)
    if classes & PAIR_CLASSES:
        out += pair_mutants(lines, meths, classes, scope, map_text)
    if classes & GUARD_ROW_CLASSES:
        out += guard_row_mutants(lines, meths, classes, scope)
    if classes & REF_CLASSES:
        out += ref_mutants(lines, meths, classes, scope, map_text)
    if classes & {"str-window-line", "str-row-guarded"}:
        out += window_mutants(lines, classes)
    if "ro-use-row" in classes:
        out += ro_use_mutants(lines)
    if classes & OFFSET_CLASSES:
        for meth in in_scope:
            out += offset_mutants(lines, meth, classes)
    if classes & STRING_CLASSES:
        for meth in in_scope:
            out += string_mutants(lines, meth, classes)
    if classes & LIT_CLASSES:
        out += lit_mutants(lines, meths, classes, scope)
    if classes & RO_CLASSES:
        out += ro_mutants(lines, meths, classes, scope)
    if classes & RO_CELL_CLASSES:
        out += ro_cell_mutants(lines, meths, classes, scope)
    if classes & RO_LV_CLASSES:
        out += ro_lv_mutants(lines, meths, classes, scope)
    if classes & RO_ST_CLASSES or "ro-clause-value-added" in classes:
        out += ro_st_mutants(lines, meths, classes, scope)
    if classes & RO_ARR_CLASSES:
        out += ro_arr_mutants(lines, meths, classes, scope)
        out += ro_copy_mutants(lines, classes) if scope == "contracts" else []
    if classes & RO_GP_CLASSES:
        out += ro_gp_mutants(lines, meths, classes, scope)
    if classes & (GL_CLASSES | GJ_CLASSES) and scope == "contracts":
        out += gl_mutants(lines, meths, classes)
    if classes & CG_CLASSES and scope == "contracts":
        out += cg_mutants(lines, meths, classes)
    if classes & AR_CLASSES and scope == "contracts":
        out += ar_mutants(lines, classes, map_text)
    if "wf-own-tie" in classes and scope == "contracts":
        out += wf_own_tie_mutants(lines, meths)
    if classes & CM_CLASSES and scope == "contracts":
        out += cm_mutants(lines, meths, classes)
    if classes & RO_GUARD_CLASSES and scope == "contracts":
        out += ro_guard_mutants(lines, meths, classes)
    if classes & FREEZE_CLASSES and scope == "contracts":
        out += freeze_mutants(lines, classes, map_text)
    if classes & RO_CAST_CLASSES and scope == "contracts":
        out += ro_cast_mutants(lines, classes, map_text)
    if classes & CH_CLASSES:
        out += ch_mutants(lines, meths, classes)
    if classes & AV_CLASSES:
        out += av_mutants(lines, meths, classes)
    if classes & S16_CLASSES:
        out += s16_mutants(lines, meths, classes)
        out += s16_route_mutants(lines, meths, classes)
        out += s16_split_mutants(lines, classes)
    if classes & TG_CLASSES and scope == "trusted":
        out += tg_mutants(lines, meths, classes)
    if classes & ARG_CLASSES:
        out += arg_mutants(lines, classes, scope)
    if classes & HELD_CLASSES and scope == "contracts":
        out += held_mutants(lines, classes)
    if classes & LEND_CLASSES and scope == "contracts":
        out += lend_mutants(lines, classes)
    if classes & LANDING_CLASSES and scope == "contracts":
        out += landing_mutants(lines, meths, classes)
    if classes & RETURN_UNFOLD_CLASSES and scope == "contracts":
        out += return_unfold_mutants(lines, meths, classes)
    if classes & KEPT_CLASSES and scope == "contracts":
        out += kept_mutants(lines, meths, classes) + kept_move_mutants(lines, meths, classes) + kept_head_mutants(lines, meths, classes) + kept_jump_mutants(lines, meths, classes)
    elif "chain-condition" in classes and scope == "contracts":
        out += kept_head_mutants(lines, meths, classes)
    if classes & DEEP_CLASSES and scope == "contracts":
        out += deep_mutants(lines, meths, classes)
    if classes & FQ_CLASSES and scope == "contracts":
        out += fq_mutants(lines, classes) + _fq_position_mutants(lines, classes) + fq_leaf_mutants(lines, classes) + fq_leaf_frame_mutants(lines, classes, map_text) + fq_leaf_row_mutants(lines, classes, map_text) + _fq_block_mutants(lines, classes) + _fq_member_mutants(lines, classes) + _fq_wf_rows_dropped(lines, classes, _FQ_BLOCK_GHOST) + _fq_wf_rows_dropped(lines, classes, _FQ_MEMBER_GHOST)
        out += _fq_arg_mutants(lines, classes, map_text)
    if "loop-test-dropped" in classes and scope == "contracts":
        out += loop_test_mutants(lines, meths, classes)
    if "list-unit-dropped" in classes and scope == "contracts":
        out += list_unit_mutants(lines, meths)
    if classes & CHAIN_CLASSES and scope == "contracts":
        out += chain_mutants(lines, meths, classes)
    if classes & (CALL_CLASSES | ORDERD_CLASSES) and scope == "contracts":
        out += call_mutants(lines, classes)
    if classes & LOOP_CLASSES and scope == "contracts":
        for meth in meths:
            out += loop_mutants(lines, meth, classes)
    if classes & RDTRIG_CLASSES and scope == "contracts":
        out += rdtrig_mutants(lines, classes)
    if classes & BELOW_CLASSES and scope == "contracts":
        out += below_mutants(lines, classes)
    if classes & TIE_CLASSES and scope == "contracts":
        out += tie_mutants(lines, classes)
    if classes & K_CLASSES and scope == "contracts":
        out += k_mutants(lines, classes)
    if classes & SCALAR_TIE_CLASSES and scope == "contracts":
        out += scalar_tie_mutants(lines, classes)
    if classes & LEAST_CLASSES and scope == "contracts":
        out += least_mutants(lines, meths, classes)
    if classes & KR_CLASSES and scope == "contracts":
        out += kr_mutants(lines, classes)
    if classes & AMOUNT_CLASSES and scope == "contracts":
        out += amount_mutants(lines, classes)
    if classes & BOUND_CLASSES and scope == "contracts":
        out += bound_mutants(lines, classes)
    for meth in in_scope:
        for n in meth.rows:
            text = lines[n - 1]
            cm = CLAUSE_RE.match(text)
            if cm is None:
                continue
            ind, kw, body = cm.groups()
            if "ensures-false" in classes and kw == "ensures" and body.strip() != "false":
                out.append(Mutant("ensures-false", n, f"{meth.name}: `ensures false` for the row", {n: f"{ind}ensures false"}))
            if "row-dropped" in classes:
                out.append(Mutant("row-dropped", n, f"{meth.name}: the row dropped", drops={n}))
            if "row-doubled" in classes:
                out.append(Mutant("row-doubled", n, f"{meth.name}: the row stated twice", double_after=n))
            if classes & {"clause-regrouped", "clause-regrouped-equiv"}:
                for tag, new in regroupings(body):
                    cls = "clause-regrouped-equiv" if tag == "R4" else "clause-regrouped"
                    if cls in classes:
                        out.append(Mutant(cls, n, f"{meth.name}: {tag} regrouping", {n: f"{ind}{kw} {new}"}))
    if "count-restated" in classes:
        unit = sorted({v for m in meths if m.name.startswith("alloc_struct_") for n in m.rows for _s, _e, v in count_positions(lines[n - 1])})
        for meth in in_scope:
            if meth.name.startswith("alloc_struct_"):
                continue
            groups: dict[str, list[int]] = {}
            for n in meth.rows:
                groups.setdefault(receiver_of(lines[n - 1]), []).append(n)
            for recv, rows in groups.items():
                own = sorted({v for n in rows for _s, _e, v in count_positions(lines[n - 1])})
                for old in own:
                    for new in unit:
                        if new == old:
                            continue
                        edits = {n: restate(lines[n - 1], old, new) for n in rows}
                        edits = {n: t for n, t in edits.items() if t != lines[n - 1]}
                        if edits:
                            out.append(Mutant("count-restated", min(edits), f"{meth.name} [{recv or '-'}]: counts {old} restated as {new} in {len(edits)} rows", edits))
    if "loaded-restated" in classes:
        unit = sorted({v for m in meths if m.name.startswith("alloc_struct_") for n in m.rows for _s, _e, v in count_positions(lines[n - 1])})
        for meth in in_scope:
            for n in meth.rows:
                text = lines[n - 1]
                if not loads_pointer(text):
                    continue
                for old_count in sorted({v for _s, _e, v in count_positions(text)}):
                    for new_count in unit:
                        if new_count != old_count:
                            out.append(Mutant("loaded-restated", n, f"{meth.name}: a row that loads a pointer, counts {old_count} restated as {new_count}", {n: restate(text, old_count, new_count)}))
    if classes & {"witness-added-head", "witness-added-formal"}:
        for meth in meths:
            head = lines[meth.line - 1]
            names = REF_FORMAL_RE.findall(head.split("//", 1)[0])
            if meth.name == "program_start":
                names = [m.group(1) for line in lines if (m := GB_DECL_RE.match(line))]
            if not names:
                continue
            w = witness_of(head)
            have = {e.partition("=")[0] for e in w[1]} if w else set()
            c_built = meth.name.startswith(("f_", "fnptr_call_", "fnptr_ext_")) or meth.name == "program_start"
            cls = "witness-added-formal" if c_built else "witness-added-head"
            if cls not in classes:
                continue
            for ref in names:
                if ref in have:
                    continue
                for typ in types:
                    what = "has no entry for" if c_built else "should carry no witness: entry for"
                    out.append(Mutant(cls, meth.line, f"{meth.name}: the head {what} `{ref}`, given {typ}", {meth.line: with_entry(head, f"{ref}={typ}")}))
    witness_classes = classes & {"witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled", "witness-comment-dropped"}
    if witness_classes:
        for meth in meths:
            w = witness_of(lines[meth.line - 1])
            if w is None:
                continue
            before, entries, after = w
            n = meth.line
            if "witness-comment-dropped" in classes:
                out.append(Mutant("witness-comment-dropped", n, f"{meth.name}: the whole witness comment dropped", {n: rebuild(before, [], after)}))
            for k, entry in enumerate(entries):
                ref, _, typ = entry.partition("=")
                if "witness-entry-renamed" in classes:
                    for other in types:
                        if other != typ:
                            new = entries[:k] + [f"{ref}={other}"] + entries[k + 1:]
                            out.append(Mutant("witness-entry-renamed", n, f"{meth.name}: `{ref}` renamed from {typ} to {other}", {n: rebuild(before, new, after)}))
                if "witness-type-bogus" in classes:
                    new = entries[:k] + [f"{ref}=struct_999_Nowhere"] + entries[k + 1:]
                    out.append(Mutant("witness-type-bogus", n, f"{meth.name}: `{ref}` given a type no allocation declares", {n: rebuild(before, new, after)}))
                if "witness-ref-bogus" in classes:
                    new = entries[:k] + [f"{ref}_nowhere={typ}"] + entries[k + 1:]
                    out.append(Mutant("witness-ref-bogus", n, f"{meth.name}: entry for `{ref}_nowhere`, which the head does not declare", {n: rebuild(before, new, after)}))
                if "witness-entry-dropped" in classes and len(entries) >= 2:
                    new = entries[:k] + entries[k + 1:]
                    out.append(Mutant("witness-entry-dropped", n, f"{meth.name}: the entry for `{ref}` dropped", {n: rebuild(before, new, after)}))
                if "witness-entry-doubled" in classes:
                    new = entries[:k + 1] + [entry] + entries[k + 1:]
                    out.append(Mutant("witness-entry-doubled", n, f"{meth.name}: the entry for `{ref}` stated twice", {n: rebuild(before, new, after)}))
    if classes & RANK_CLASSES and scope == "contracts":
        out += rank_mutants(lines, meths, classes)
    return out


# the words of the map message of the row of a written atom's own read, and those that end it for `owns`, `reads` and `live` (record 0087 item 7; `lint_viper.ATOM_READ_ROW_RE`; the harness takes its lint from
# `--new`, so it names the text itself)
ATOM_READ_ROW_WORDS = ", which the loop does not hold before that atom"
ATOM_READ_ORDER_WORDS = " (`owns`, `reads` and `live` are read before every `owns_block`)"


def ar_mutants(lines: list[str], classes: frozenset[str], map_text: str | None) -> list[Mutant]:
    """The `ar-` classes (record 0087 item 7), over every row of a written atom's own read, which the map's message names: the row dropped (at the loop's entry, at the end of its body), its condition weakened,
    assumed for asserted, another category, another message, and moved in front of the last statement that is no `assert`, where the state is not yet the one the row speaks of."""
    out: list[Mutant] = []

    def add(cls: str, line: int, desc: str, **kw) -> None:
        if cls in classes:
            out.append(Mutant(cls, line, desc, **kw))

    rows: dict[int, tuple[str, str]] = {}
    for e in (map_text or "").split("\n"):
        f = e.split("\t")
        if len(f) >= 7 and f[0].isdigit() and ATOM_READ_ROW_WORDS in f[6]:
            rows[int(f[0])] = (f[2], f[6])
    for n, (category, message) in sorted(rows.items()):
        code = lines[n - 1]
        body = code.strip().removeprefix("assert ")
        indent = code[: len(code) - len(code.lstrip())]
        # the row stands before a `while` with only `assert`s and labels between, or in the run that closes a body
        after = next((lines[k] for k in range(n, len(lines)) if lines[k].strip() and not lines[k].lstrip().startswith(("assert ", "label "))), "")
        end = after.lstrip().startswith("}")
        add("ar-end-dropped" if end else "ar-entry-dropped", n, f"the row at the loop's {'end' if end else 'entry'} dropped", drops={n})
        add("ar-weakened", n, "the row holds whatever is held", edits={n: f"{indent}assert ({body}) || true"})
        add("ar-assumed", n, "the row assumed", edits={n: f"{indent}assume {body}"})
        add("ar-category", n, "the row in another category", retags={n: ("invariant-entry", message)})
        add("ar-message", n, "the row says that the loop holds the read", retags={n: (category, message.replace(ATOM_READ_ROW_WORDS, ", which the loop holds"))})
        state = next((k for k in range(n - 1, 0, -1) if lines[k - 1].strip() and not lines[k - 1].lstrip().startswith(("assert ", "label "))), 0)
        if state:
            add("ar-end-early" if end else "ar-entry-early", n, "the row moved in front of the last statement that is no `assert`", drops={n}, inserts=[(state - 1, code, n)], carry=True)
    # the other kind's text at every row of one message, where the atom it names shows its kind
    for message in sorted({message for _category, message in rows.values()}):
        if named := re.search(r" for `(?:cerastes(?:::|_))?(?P<name>[a-z_]+)\(", message):
            swapped = message.removesuffix(ATOM_READ_ORDER_WORDS) if message.endswith(ATOM_READ_ORDER_WORDS) else message + ATOM_READ_ORDER_WORDS
            at = [n for n, (_c, said) in rows.items() if said == message]
            add("ar-kind", min(at), f"the rows of `{named['name']}` take the other kind's text", retags={n: (rows[n][0], swapped) for n in at})
    # the exemption term of a `forperm` row that only the loop's invariant restates: `((G && (P != null)) && (t == loc(block_of(P), -1)))`
    stated: dict[tuple[str, str], list[int]] = {}
    for n, line in enumerate(lines, start=1):
        if m := re.match(r"^\s*invariant (?P<a>\(.* && \((?P<p>v_[\w$']+) != null\)\)) ==> .*offset_of\((?P=p)\) == 0", line):
            stated.setdefault((m["a"], m["p"]), []).append(n)
    for (guarded, pointer), at in stated.items():
        # a guard that is the pointer's own null test is the family `replaced`: no restatement is asked for there
        if re.fullmatch(rf"\(\(!\(+{re.escape(pointer)} == null\)(?: \? \d+ : \d+\) != \d+\))?\)+ && \({re.escape(pointer)} != null\)\)", guarded):
            continue
        term = f"({guarded} && (t == loc(block_of({pointer}), (-1))))"
        for n, line in enumerate(lines, start=1):
            if "assert forperm " in line and term in line:
                add("ar-stated-guard", n, "the exemption term takes another guard", edits={n: line.replace(term, term.replace(guarded, f"(true && ({pointer} != null))", 1))})
                add("ar-stated-dropped", n, "the invariant that restates the offset dropped", drops=set(at))
                add("ar-stated-other-guard", n, "the invariant states the offset under another guard", edits={k: lines[k - 1].replace(guarded, f"(true && ({pointer} != null))", 1) for k in at})
                add("ar-stated-offset", n, "the invariant says nothing of the offset", edits={k: lines[k - 1].replace(f"offset_of({pointer}) == 0", "true") for k in at})
                slot = f"loc(block_of({pointer}), (-1)).tok"
                carried = f"invariant {guarded} ==> (acc({slot}) && {slot})"
                if gone := {k: text.replace(carried, "invariant true") for k, text in enumerate(lines, start=1) if text.strip() == carried}:
                    add("ar-stated-token", n, "the invariant that carries the exempted token dropped", edits=gone)
    return out


def apply(lines: list[str], map_text: str | None, mut: Mutant) -> tuple[str, str | None]:
    """The text and the map of the mutant (the numbering of unmutated lines kept, but after a doubled row, which shifts the later lines and the map with them)."""
    new = list(lines)
    for n, t in mut.edits.items():
        new[n - 1] = t
    for n in mut.drops:
        new[n - 1] = DROPPED
    entries = [e for e in map_text.split("\n") if e.strip()] if map_text is not None else None
    if entries is not None and mut.retags:
        retagged = []
        for e in entries:
            f = e.split("\t")
            if f[0].isdigit() and int(f[0]) in mut.retags:
                f[2], f[6] = mut.retags[int(f[0])]
            retagged.append("\t".join(f))
        entries = retagged
    if entries is not None and mut.swap_ids:
        for n in mut.swap_ids:
            at = [i for i, e in enumerate(entries) if e.split("\t")[0] == str(n)]
            if len(at) == 2:
                a, b = (entries[i].split("\t") for i in at)
                a[1], b[1] = b[1], a[1]
                entries[at[0]], entries[at[1]] = "\t".join(a), "\t".join(b)
    before = entries
    if entries is not None and mut.drops:
        entries = [e for e in entries if not (re.match(r"\d+", e) and int(re.match(r"\d+", e).group()) in mut.drops)]
    if mut.double_after:
        a = mut.double_after
        new.insert(a, new[a - 1])
        if entries is not None:
            shifted: list[str] = []
            for e in entries:
                f = e.split("\t")
                if f[0].isdigit():
                    n = int(f[0])
                    shifted.append("\t".join([str(n + 1 if n > a else n), *f[1:]]))
                    if n == a:
                        shifted.append("\t".join([str(a + 1), *f[1:]]))
                else:
                    shifted.append(e)
            entries = shifted
    if mut.inserts:
        templates = {t: [e.split("\t") for e in ((before if mut.carry else entries) or []) if e.split("\t")[0] == str(t)] for _a, _x, t in mut.inserts if t}
        for _i, (after, text, t) in sorted(enumerate(mut.inserts), key=lambda x: (-x[1][0], -x[0])):
            new.insert(after, text)
            if entries is not None:
                shifted2: list[str] = []
                for e in entries:
                    f = e.split("\t")
                    if f[0].isdigit() and int(f[0]) > after:
                        f[0] = str(int(f[0]) + 1)
                    shifted2.append("\t".join(f))
                shifted2 += ["\t".join([str(after + 1), *f[1:]]) for f in templates.get(t, [])]
                entries = shifted2
    return "\n".join(new), ("\n".join(entries) + "\n" if entries is not None else None)


_LOADED: dict[str, object] = {}


def _init_worker(new_spec: str, base_spec: str | None) -> None:
    _LOADED["new"] = lintcmp.load_lint(new_spec, "new")
    _LOADED["base"] = lintcmp.load_lint(base_spec, "base") if base_spec else None


def problem_line(p: str) -> int:
    m = re.match(r".*?:([0-9]+): ", p)
    return int(m.group(1)) if m else 0


def judge_file(job: tuple[str, frozenset[str], str, int, int]):
    """Every mutant of one file: the file's own verdicts and a record per mutant."""
    path, classes, scope, cap, seed = job
    text, map_text = lintcmp.read_pair(path)
    lines = text.split("\n")
    new_lint, base_lint = _LOADED["new"], _LOADED["base"]
    own_new = lintcmp.lint_text(new_lint, text, map_text, "F")
    own_base = lintcmp.lint_text(base_lint, text, map_text, "F") if base_lint else None
    if own_new:
        return path, False, None, []
    muts = generate(lines, classes, scope, map_text)
    if cap:
        by_class: dict[str, list[Mutant]] = {}
        for m in muts:
            by_class.setdefault(m.cls, []).append(m)
        muts = []
        for cls in sorted(by_class):
            group = by_class[cls]
            if len(group) > cap:
                group = sorted(random.Random(f"{seed}:{path}:{cls}").sample(group, cap), key=lambda m: (m.line, m.desc))
            muts += group
    records = []
    for m in muts:
        mt, mm = apply(lines, map_text, m)
        pn = lintcmp.lint_text(new_lint, mt, mm, "F")
        pb = lintcmp.lint_text(base_lint, mt, mm, "F") if base_lint else None
        records.append({"cls": m.cls, "kind": kind_of(m.desc.split(":", 1)[0].split(" [", 1)[0]), "line": m.line, "desc": m.desc, "new_clean": not pn, "at_line": any(problem_line(p) in (m.line, *m.edits, *m.drops) for p in pn),
                        "base_clean": (not pb) if pb is not None else None, "first": pn[0][:200] if pn else ""})
    return path, True, (own_base == [] if own_base is not None else None), records


def collect(paths: list[str]) -> list[str]:
    files: list[str] = []
    for p in paths:
        pp = Path(p)
        files += [str(pp)] if pp.is_file() else sorted(str(x) for x in pp.rglob("*.vpr") if not x.name.startswith("._"))
    return files


by_kind: dict[tuple[str, str], collections.Counter] = {}


def summarize(results, expect: frozenset[str]):
    """The per-class table and the failures: regressions (new clean, base refused, base also clean on the unmutated file) and clean mutants of expected classes."""
    table: dict[str, collections.Counter] = {}
    by_kind.clear()
    regressions: list[tuple[str, dict]] = []
    expected_clean: list[tuple[str, dict]] = []
    for path, judged, base_ok, records in results:
        if not judged:
            continue
        for r in records:
            t = table.setdefault(r["cls"], collections.Counter())
            t["mutants"] += 1
            t["new_clean"] += r["new_clean"]
            k = by_kind.setdefault((r["cls"], r["kind"]), collections.Counter())
            k["mutants"] += 1
            k["new_clean"] += r["new_clean"]
            t["refused_at_line"] += (not r["new_clean"]) and r["at_line"]
            if r["base_clean"] is not None:
                t["base_clean"] += r["base_clean"]
            if r["cls"] in CONTROLS:
                continue
            if r["new_clean"] and r["base_clean"] is False and base_ok:
                t["regressions"] += 1
                regressions.append((path, r))
            if r["new_clean"] and r["cls"] in expect:
                expected_clean.append((path, r))
    return table, regressions, expected_clean


def run(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--new", required=True)
    parser.add_argument("--base")
    parser.add_argument("--classes", help="comma separated; each class named here must run at least one mutant (default: every class)")
    parser.add_argument("--scope", choices=("trusted", "contracts"), default="trusted")
    parser.add_argument("--expect-refused", default="")
    parser.add_argument("--max-per-class", type=int, default=0, help="per file and class: a deterministic sample of this many mutants (0: all)")
    parser.add_argument("--seed", default="0")
    parser.add_argument("--jobs", type=int)
    parser.add_argument("--out")
    parser.add_argument("--show", type=int, default=5)
    parser.add_argument("--by-kind", action="store_true", help="also a row per (class, kind of method), the way the audits reported")
    parser.add_argument("paths", nargs="+")
    args = parser.parse_args(argv)
    asked = frozenset(c for c in (args.classes or "").split(",") if c)
    classes = asked if args.classes is not None else frozenset(CLASSES)
    expect = frozenset(c for c in args.expect_refused.split(",") if c)
    unknown = (classes | expect) - set(CLASSES)
    if unknown:
        print(f"lint_mutate: unknown classes {sorted(unknown)}", file=sys.stderr)
        return 2
    if not classes:
        print("lint_mutate: `--classes` names no class: the run would check nothing", file=sys.stderr)
        return 2
    if expect - classes:
        print(f"lint_mutate: `--expect-refused` names classes that `--classes` does not ask for, so no mutant of them runs: {sorted(expect - classes)}", file=sys.stderr)
        return 2
    try:
        lintcmp.lint_path(args.new)
        if args.base:
            lintcmp.lint_path(args.base)
    except FileNotFoundError as err:
        print(f"lint_mutate: {err}", file=sys.stderr)
        return 2
    files = collect(args.paths)
    jobs = lintcmp.job_count(args.jobs)
    work = [(f, classes, args.scope, args.max_per_class, args.seed) for f in files]
    if jobs > 1 and len(work) > 1:
        with multiprocessing.Pool(jobs, _init_worker, (args.new, args.base)) as pool:
            results = pool.map(judge_file, work, chunksize=1)
    else:
        _init_worker(args.new, args.base)
        results = [judge_file(w) for w in work]
    table, regressions, expected_clean = summarize(results, expect)
    judged = sum(1 for r in results if r[1])
    present = attributed = 0
    for f in files:
        a, b = row_coverage(Path(f).read_text(errors="replace").split("\n"))
        present += a
        attributed += b
    print(f"lint_mutate: rows present {present}, attributed to a method {attributed}" + ("" if present == attributed else f"  ** {present - attributed} ROWS NOT READ: the battery misses them **"))
    print(f"lint_mutate: {len(files)} files, {judged} clean under the NEW lint (the rest are not mutated), scope {args.scope}")
    print(f"{'class':28}{'mutants':>9}{'clean(new)':>12}{'refused@line':>14}" + (f"{'clean(base)':>13}{'REGRESSIONS':>13}" if args.base else ""))
    for cls in CLASSES:
        if cls not in table:
            continue
        t = table[cls]
        row = f"{cls:28}{t['mutants']:>9}{t['new_clean']:>12}{t['refused_at_line']:>14}"
        if args.base:
            row += f"{t['base_clean']:>13}{t['regressions']:>13}"
        print(row + ("   (control)" if cls in CONTROLS else ""))
    ran = {cls: table[cls]["mutants"] if cls in table else 0 for cls in CLASSES if cls in classes}
    if asked:
        print("lint_mutate: mutants run of each class asked for: " + ", ".join(f"{cls}={n}" for cls, n in ran.items()))
    none_ran = [cls for cls, n in ran.items() if n == 0] if asked else []
    if args.by_kind:
        print(f"{'class':28}{'method kind':20}{'mutants':>9}{'clean(new)':>12}")
        for (cls, kind), t in sorted(by_kind.items()):
            print(f"{cls:28}{kind:20}{t['mutants']:>9}{t['new_clean']:>12}")
    if args.out:
        with open(args.out, "w") as o:
            for path, judged_, _b, records in results:
                for r in records if judged_ else []:
                    if r["new_clean"]:
                        o.write(f"CLEAN\t{r['cls']}\t{path}\t{r['line']}\t{r['desc']}\tbase_clean={r['base_clean']}\n")
    for title, found in (("REGRESSION (clean under NEW, refused under BASE)", regressions), ("CLEAN mutant of an expected class", expected_clean)):
        for path, r in found[:args.show]:
            print(f"  {title}: {path}:{r['line']}: {r['cls']}: {r['desc']}")
    print(f"lint_mutate: regressions {len(regressions)}, clean mutants of expected classes {len(expected_clean)}")
    if none_ran:
        print(f"lint_mutate: NO MUTANT RAN of {', '.join(none_ran)}: a class asked for by name checked nothing (the scope is {args.scope})")
    return 1 if regressions or expected_clean or none_ran else 0


if __name__ == "__main__":
    sys.exit(run())
