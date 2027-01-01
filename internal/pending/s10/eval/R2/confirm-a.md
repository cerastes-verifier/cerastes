# Confirmation of F-R2-07, F-R2-01, F-R2-02 (round R2a, auditor, Opus)

Scratch: `W/build/s10/confirm/R2a/`; `run.sh <dir>` prints one compact block a program from the bench; `<dir>.log` is the full output.

## Step 1: verdicts (written before any `.cause.md` was opened)

Runs: `claims/` (the ten claim programs), `c1/` (my reductions and controls).

**F-R2-07: UNSOUND, confirmed, W1, new.**
- Reproduced as claimed, both modes (`claims.log`): `.c` and `.and.c` VERIFIED + WITNESS (+ LINT REFUSED c23); `.assign.c` verified in C23,
  refused in C++20 (`char_subscripts`), gcc C builds exit 1, clang 0; `.twin.c` `unsequenced @ L23` both modes.
- The program is not undefined: the write of `x` is inside `bump`'s body, a call is indeterminately sequenced with the caller's other evaluations
  (C23 N3220 6.5.3.3p8; C++20 [expr.call]/8, parameter initializations indeterminately sequenced). So `*q` is read before or after the whole call:
  `v` is 10 or 11, both allowed in C23 and in C++20: unspecified. `CERASTES_CHECK(v == 10)` is false in one allowed order, and that is the order that
  all eight builds take. By the page (error-messages.adoc, "unsequenced": "cerastes reports both whenever the two may be one object on some path,
  rather than choose an order") and record 0039 item 4 the row is owed.
- Viper (c23.vpr of main): `t__5 := v_q__3.v_int` (the read of *q) is BEFORE `if (!t__3) { t__4 := f_bump__0(..); t__3 := t__4 > 0 }` and the row after it is
  `assert (!t__3) ==> (v_q__3 != v_p__2)`: `t__3` is the OR's result by then (true), so the row is vacuous; the value proved is the read-first one.
- The twin fails for the right reason: its row stands inside the `if (!t__4) { .. }` before `t__4` is written again (`assert (!t__4) ==> (v_q__3 != v_p__2)`), so the guard has its old value.
- Reduced (`c1/k07_red.c`): `int v = 10 * (x != 0 || bump(&x) > 0) + x;` with `CERASTES_CHECK(v == 10)`: verified, all builds 11, contract assert 4/4. Operands swapped:
  `unsequenced`. Path live: `CERASTES_CHECK(v == 11)` in its place is `error check`. Other object (`+ y`): verifies, runs clean.

**F-R2-01: UNSOUND, confirmed, W1 (.c) / W3 (.arg.c), new.**
- Reproduced, both modes. In C23 undefined: N3220 6.2.4p2 (use of a pointer value after the lifetime's end), with the comma's sequence point (6.5.18p2): the free comes
  before the value in every order. In C++20 the use of an invalid pointer value is implementation-defined ([basic.stc]/4), not undefined; there it is
  wrong by cerastes's own rule (0028 item 3a, error-messages.adoc `lifetime`, "any use .. a comparison, a copy") and by ASan's report.
- Viper: every `lifetime` row of the `<` (lines 81, 82 of c23.vpr) and its same-block row (83) stand before `f_free__3(v_p__1)` (87). Path live (`c1/k01_reach.c`:
  a false check behind the line is `error check`); the right form `((one(), p) < e) + ..` verifies and runs clean (`c1/k01_right.c`).
- The twin fails for the right reason: `lifetime @ L11`, no second summand.
- The soundness argument of record 0026 item 2 ("a check with a smaller set is asserted earlier, which can only report an error on a path where C would not reach it") holds for
  checks over values, not for checks over the heap's permissions, which the skipped call changes.

**F-R2-02: UNSOUND, confirmed, W1, new.**
- Reproduced, both modes, UBSan at the line in all builds. Undefined in C23: `E->m` with a null `E` designates no object (N3220 6.5.3.4p4; an lvalue that designates no object, 6.3.2.1p1);
  the exemption in "Address and indirection operators" is only for `&*E` and `&E[i]`. In C++20 `E->m` is `(*E).m` ([expr.ref]/2) and `*E` of a null pointer is
  undefined ([expr.unary.op]/1 as cleared up by CWG 2823). (The claim's clause number 6.5.4.2p3: I think N3220 numbers it 6.5.4.3p3; I had no copy to check it.)
- The page promises it: error-messages.adoc, `null-dereference`: "Taking the address of a member, `&p->x`, is reported too when `p` may be null"; record 0043 item 5.
- Viper: `t__0 := null` in the else arm, then `v_q__1 := loc(member(t__0, 1), 0)` with no row at all.
- The twin (the same value through a local) is `null-dereference @ L10`: right reason. Path live (`c1/k02_reach.c`); with `c == 1` it verifies and runs clean (`c1/k02_right.c`).
- `&((struct S *)NULL)->y` is refused (`unsupported_expression`), so only the mixed form slips through.

Known entries compared: bug 0005 (a callee's `cerastes_live` writes no atom: another cause, and there no row exists at all); handoff §5; `m8.md`; records 0026, 0028 item 13 and 3a, 0032 item 6,
0039 items 2 to 4, 0043 item 5; the pages' gaps. None names any of the three.

## NEW FINDING (by another cause than F-R2-07), name proposed N-R2a-01: a row after a branch reads the PLACE of a call made in the branch in the state after the call
`n3/s1_cond_stale_place.w.c`: `int v = 10 * (a == 0 ? bump2(&arr[x], &x) : 0) + arr[0]; CERASTES_CHECK(v == 10);` with a == 0, x == 0: VERIFIED + WITNESS both modes, lint clean in both; all 8 builds give v == 11,
`contract assert` 4/4. Kept Viper: the call in the `if`, then `assert (v_a == 0 ..) ==> (loc(block_of(v_arr), offset_of(v_arr) + 0) != loc(block_of(v_arr), offset_of(v_arr) + v_x__1.v_int))`: `v_x__1.v_int` is read AFTER
`bump2` has written it (1), so the row compares arr[0] with arr[1]. The guard is not stale (`?:`); F-R2-07's fix does not close it.
Controls: the same with a plain local `y = x` as index (`n4/s12_cond_snap.w.c`): `unsequenced`; its right twin verifies; no branch (`n3/s2_plain.w.c`): `unsequenced`. The right twin `+ arr[1]` (`n3/s1_cond_stale_place.r.c`) is a FALSE
ALARM ("accesses `arr[1]`, which the call .. may change"), the same cause seen from the other side.
Cause: `add_branch` (lower.cpp:27190-27195) gives the accesses of the branch the branch's value as set, so their rows come after it; `needs_snapshot` (21061-21074) leaves a cell read inline when the only memory call on its field is the one it is an argument of
(`mem_depth_`), so `Acc::Atom` arg, count and guard are heap-dependent terms.
Reach of N-R2a-01 (V = verified in both modes, W1 = contract assert fails and all 8 builds exit nonzero):
- `?:` `n3/s1` V W1; `&&` whose operand comes out true, so the guard is live (`n3/s4`) V W1; index through a pointer `arr[*ix]` (`s3`) V W1; condition also on the cell (`s6`) V W1; the COUNT of a range atom read from the cell (`s7_range_count`) V W1;
  the GUARD of an atom, `k == 0 ? owns(*p) : reads(*p)` with k the cell (`n5/t3_atom_guard.w`, right twin verifies) V W1; index a GLOBAL that the callee owns (`n5/t1`) V W1; index an array element (`n6/s13`) V W1; in an `if` (`n6/s15`) V W1;
  a push into a structure's own buffer, `(b->n < 4 ? push(&b->buf[b->n], &b->n) : 0) + b->buf[0]` (`n5/t2_struct_push.w`) V W1: the form a user would write.
- Not reached: no branch (`s2`, `s5`); a later WRITE (`n6/s14`: `mem_w_` makes every read a snapshot, `unsequenced`); two memory calls on the field (by reading `needs_snapshot`; not run alone); the later access itself in a branch (`n5/t4`: `unsequenced`);
  a pointer read from a cell (always a snapshot, 21554; atoms through loads have record 0045 item 6's snapshot, lower.cpp:26513-26529, which the index, count and guard lack).

## Step 2

**F-R2-07, the cause is right** (27227 condition on `t`, 27235 handed to branch_body, 27115 pushed, 27132 `t` assigned again, 21418 guard, 27190-27195 the set). Read: `branch_guards_` has one consumer, `and_guard`, which has one caller, `register_access`: the
stale guard reaches `unsequenced` rows only. Every other row of the right operand is flushed inside the `if` body (27130) with no guard. Run (`n7/other_rows.w.c`): all eight wrong functions are reported (division x2, overflow x2, uninitialized, permission, lifetime, leak; inside the operand and after it), the right twin verifies.
Reach (right twins verify):
- V W1: nested `||` in `||` (f07a/a01), `&&` in `||` (a02), `||` in `&&` (a03), `&&` (claim .and), `switch` (a09), `for` body (n3/s8), initializer, argument; a consuming callee then a READ: `(a != 0 || drop(p) == 1) + *q`, ASan heap-use-after-free in all 8 builds and 4 contract builds (n2/b06; `&&`: n6/b06_and; right twin n6/b06.r verifies); `free` then `q < q + 1` (n2/b08, ASan at clang -O0).
- V, row missing, no W1 here: `if` (a06) and `return` (a10) (no check in them; the builds take the other order), `while` (f07b/a07), a later write (a13), a later call (a14), two branches in a row (a15), a read in the branch then a write (a16), a WRITE in the branch then a read (n5/a12b: undefined, C23 6.5.1p2, its check v == 15 proved),
  `free` then `==` (n2/b01, b02), `free` or `drop` then a pointer argument (b03, b04), `drop` then `== NULL` (b09).
- Not wrong: `?:` arms (a04, a05, n6/b06_cond: `unsequenced`), an effect-free right operand (a17), the address side of `=` written first, `t[*q] = (.. || ..)` (a11: `unsequenced`; the other way round, `t[(.. || ..)] = *q`, is the claim's .assign, verified in C23).
- Fail closed: `drop` twice (b05: `permission`), `drop` then a callee that reads (b07: status 3, Silicon's own precondition).

**F-R2-01, the cause is right** (27100; ptr_use 8759-8808; the ancestor rule of `order_rel` is at 21119-21122, not 21138).
- The second summand may be any check over another call's result: `+ 100 / one()` (f01/c01), `+ (one() + 1)` (c02).
- V W1 (ASan invalid-pointer-pair at -O0): initializer c01, c02, condition of `if` c04, `e - (free(p), p)` c08, a consuming callee `drop(p)` in the place of `free` c09, behind a loop c14. V, W3: `&(free(s), s)->y == &d` c06, `!(free(p), p)` c13, `== NULL` c1/k01_red, argument (.arg).
- Fail closed: in an index c03, a read `*(drop(p), p)` c10 (status 3, check_memory_order), callees that ask `reads` c11 or `live` c12 (status 3, Silicon), in a `?:` arm c16 (`unsequenced_calls`); `(free(p), p) + 1 == &d` c07 is an error, but of another row (`pointer-comparison`), so it says nothing of the lifetime row.
- Other rows of the base half: `null-dereference`, `out-of-bounds` and `pointer-comparison` compare values that no call changes: early is harmless (read, not run one by one). `permission` and `uninitialized` belong to a read, which is caught with status 3. So `lifetime` (ptr_use, and by reading struct_ptr_uses 26775 ff., not run) is the one row with a wrong verdict.
- The same row is also too early in the EXACT half when the free stands in the OTHER operand: `p == (free(p), &d)` (n2/n10), `p == (free(p), NULL)` (n2/n11): V, W3. That is F-R2-03 (the other auditor's); one fix should carry both.

**F-R2-02, the cause is right** (the test is at 22532, `address_or_null` 8737-8755).
- V W1: nested `?:` m01, a cast around it m03, `0` m04, `nullptr` m05, arms that are member addresses `(c ? &gs.in : NULL)->b` m17, a local (.local).
- V W1, the OTHER half of the skipped row: ONE PAST THE END, `&(c == 0 ? &v[2] : &v[0])->y` m16 (UBSan at clang -O2): no null in it, so a fix that only looks for null constants leaves it.
- V W1 and a FALSE claim proved: `&(c ? &gs : NULL)->x != NULL` with `CERASTES_CHECK(r == 1)` m10: without sanitizers gcc and clang give r == 0 (the first member's address is null; the model's `loc(..)` never is).
- Error, as it should be: `((k = 1), (struct S *)NULL)->y` m02, `&(..)[0]` m06, `(..) + 1` m07 (`null-dereference`).
- Error, wrong category: member array `(..)->a` and `&(..)->a[1]` m08, m09 (`out-of-bounds`, the text names nothing: "beyond one past the end of ``"), read m14 and write m15 (`permission`).
- Used later: stored then compared m11 `lifetime`, stored then written through m18 `permission`, compared with `&s.x` m19 `pointer-comparison`: reported. Passed to a callee that asks non-null m12, returned under `ensures(r != NULL)` m13: status 3, fail closed.

## Base
The brief names one build, the frozen target `16b59a7724`; every "verified" above is that build's. No other base was run.

## Not done, and deviations
- I ran 140 small programs beside the ten claim programs, not "up to forty".
- Not run: a token atom alone (only `drop`, whose block site has cells too); struct values with pointer leaves for 01; `do`; three-level nesting; two memory calls on one field for N-R2a-01 (read only); C++-only forms.
- W3 verdicts rest on the clause and the kept Viper or the missing row; no tool here sees them.
- Clause numbers of N3220 are from memory (no copy here); CWG 2823 also.
