# A1 rows by mode (for mutator-ts). Base: HEAD 155d4237e9, read from lower.cpp and from a probe (il-analyst-l/probe/p1.c, p1.vpr)

`R` = the argument's value, lowered EXACTLY as the same scalar read lowers outside a quantifier in that mode. No new VIR node, no new
Viper form except the `check` local. `E[n := R]` = the pure function's body with every use of parameter `n` printed as R (repeated verbatim,
no let). Program used below: `struct S { int top; int items[4]; };`, `nonneg(i, a, n)` = `!(0<=i && i<n) || a[i] >= 0`,
`cerastes_forall(nonneg, s->items, s->top)`; `T` = `member(p_s__0, 1)` (items), `top` = `loc(member(p_s__0, 0), 0)`.

## 1. Method `requires` / `ensures` (mode Method)
`forall q0: Int :: { loc(T, q0) } (-2147483648 <= q0 && q0 <= 2147483647) ==> E[n := R]`
R: the contract read: framed trivially (the atom holds the very place) -> plain `loc(member(p_s__0, 0), 0).v_int`; else the chain
`(D1 ? loc(..).v_int : (D2 ? loc(..).v_int : 0))` over the framing disjuncts of the clause's state (`ensures`: post-state = ensures sites).
No separate line for the argument in the method's own text. A guard stands outside: `G ==> (forall ...)` as today.
Fixture to copy: `P/planning/fx/c2_member_count_from_memory.vpr` (R = plain `loc(member(p, 0), 0).v_int`, verified at planning).

## 2. `f__wf` (mode Wf)
R = the scalar read's ghost formal `hv_<root>_m<k>_<pre|post>` (p1.vpr: `hv_0_m0_pre`; element `a[0]` -> `hv_e<n>_pre`; `*n` -> the ghost of
the pointer's object). It is a formal of `f__wf` with its type range `requires`, and today's ties/keep facts (`hv_0_m0_post == hv_0_m0_pre`
under `reads`). No hvq name for it. Rows, in obligation order:
  (a) the read's framing row, only where not trivial: `assert prior ==> D` (`permission`, "the contract of `peek` reads `s->top` without
      owning it"); then the argument's arithmetic row if any (`s->top - 1`: `assert prior ==> !(hv - 1 < MIN || MAX < hv - 1)`, `overflow`);
  (b) the class rows as today, their prior and antecedent holding the ghost:
      `(prior && 0 < hv_0_m0_pre && ..) ==> (forall q0 :: { hvq_<m>__p_s__0_r1_pre(q0) } (range && !(!(0<=q0 && q0 < hv_0_m0_pre))) ==> (slot framing D))`;
      the clause as a later row's prior: `forall q0 :: { hvq.. } range ==> !(..hv..) || hvq(q0) >= 0`.

## 3. Call rows (mode Call) and return rows (mode Ret)
Call: `assert forall q0 :: { loc(member(v_q__0, 1), q0) } range ==> E[n := R]` with R = `loc(member(v_q__0, 0), 0).v_int` (or the chain)
read through the ACTUAL (`&st` -> `loc(member(v_st__K, 0), 0)`, global -> `loc(member(<global ref>, 0), 0)`), in the caller's state before
the call; after the callee's permission rows, in clause order.  No ghost, no local, no framing row, no overflow row (the callee's `__wf`).
Return: the same assert over `p_s__0` in the state at the return (post-state).

## 4. Loop invariant (mode Inv)
R = today's plain invariant read: `(hit1 && kv > none ? loc(..).v_int : (.. : 0))` over the loop's places (p1.vpr's `s->top <= 4` chain).
Order in the loop:
  framing `assert`s (entry, and end of body): FIRST the argument's: `prior ==> (place disjuncts of top)` (unquantified, `permission`);
      then the class reads': `prior ==> (forall q0 :: { loc(T,q0) } (range && guard) ==> places)` where guard holds R (no conjunct is dropped);
  `invariant` lines: the argument's flag line `prior ==> (chain over d_int flag : false)` (`uninitialized`); [arithmetic row]; then the
      class's bound row (member/named: `!(q0 < 0 || 4 <= q0)`), class flag row, then the clause `forall q0 .. E[n := R]`.
The argument's flag line is NOT guarded by its framing (as a plain read's today).

## 5. `check` (mode None): the ONE new form
In order, all `assert`s of one `check` part:
  1. the rows of each argument in argument order: for `s->items` its formation rows (as today for a member array); for `s->top` the CODE read's:
     `assert v_s__0 != null`, `assert perm(loc(member(v_s__0,0),0).v_int) > none`, `assert loc(member(v_s__0,0),0).d_int`;
     [overflow assert for arithmetic]
  2. `t__N := loc(member(v_s__0, 0), 0).v_int`    (fresh method local `var t__N: Int`, Bool for a bool parameter; numbered by the
     method's temp counter; under a guard `G`: `t__N := (G ? R : 0)`, dummy `false` for Bool)
  3. the class rows: bound, marked `wildcard` v then d, flag, as today with `t__N` for n:
     `assert forall q0 :: { loc(member(v_s__0,1), q0) } (range && !(!(0 <= q0 && q0 < t__N))) ==> ...`
     (WITHOUT the local the reach would lose `q0 < ..` and ask the whole int range: a false alarm)
  4. the fact `assert forall q0 .. E[n := t__N]` (`check`).
Two checks: two locals (t__1, t__2). In a loop body: one declaration, assigned at each iteration.
Rows of a second class (two pointer arguments) use the same `t__N`.
A value that is not a heap read (constant, local, parameter) gets NO local: text unchanged.

## Faults a fixture should plant
argument read in the other state (`_pre` ghost or `old` in an ensures); R replaced by a constant/other field; framing row of the argument
dropped; `t__N` assigned after the class rows, or before the argument's permission row, or from another read; reach without `q0 < t__N`.
