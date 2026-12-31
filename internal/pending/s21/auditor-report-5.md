# soundness-auditor O4, re-read of O3's fix (S21 session 1, p2 9abb4e5424 -> p3 c7cf967a0e)

W = .claude/worktrees/s21, S = W/build/s21/s1, D = S/auditor-O4, L = S/cm2src/src/vir/lower.cpp. Runs: `D/run.sh <list>` ->
`F=<base|o5|p2> LIMIT=300 S/tools/lane_verify.sh <file> --timeout=290 --std=<mode>`; logs D/res/<name>.<build>.<mode>.log.
Run natively under ASan/LSan: m1, m2, m3, m4, m10, m9z, b2z clean; x1, x2, x2z, x3, x7, x8, x8z, x9, x10, x12 report their
fault. Not run natively: m6, m8, b1, m9y, m10y, x6, x11, x11r. x4, x4z (the fault is in a contract) and x5 (an uninitialized
value) are faults the sanitizers do not name.

## Verdict: BLOCK

**No wrong program verified on o5** (15 run in C23: 14 refused at a mapped row, 1 not measured; 5 of them in C++20 too, refused). **The block is question 2:
three right programs that the base verifies are refused, and none is of the class of question 2308.** In two of them the
loop never names the member; in the third the use of the member **executes in every iteration**. So the claim "before the
record every executed load of such a member was refused, so only loops where the use never executes can lose" is false, and
question 2308 was put to the owner with too narrow a class. All fail closed.

## Blocking

| # | Program (D/r/) | base | o5 |
|---|---|---|---|
| B5 | `m10_arr_elem.c`: `a.b` from `calloc`, freed and nulled in the loop, `x` never named; the loop writes `*q[0]`, with `int *q[1]` a local array | verified (C23 84 s, C++20 29 s) | `leak @ 27`, the loop's brace (C23, C++20; p2 the same, C23) |
| B5 | `m1_other_struct.c`: the same, and the loop writes `*p.x` with `struct leaf p` **another** local | verified (C23, 190 s) | `leak @ 29` (C23, 256 s) |
| B6 | `m9z_callee_fill.c`: each iteration `fill(&a.b->x)` (its `requires` asks for the cell only) stores a new block, then `free(a.b->x); a.b->x = NULL;`, and an address-taken `z` is written | verified (C23, C++20: 34 s each) | `leak @ 32` and `@ 36` (C23, C++20: 113 s) |

- **B5, cause.** `reaches_member` (L:39016) matches by type, not by path: any load of the member's type at an address
  that is no member (an array element, `*pp`), or at the same member of any object of that structure type, is a "use" of
  `a.b->x`. The closure is taken in, `a.b->x` is null at the entry, the ghost is vacuously true, and freeing `a.b` is the
  false leak of 2308. The same holds for `callee_holds_through` (L:39031): any callee whose `requires` holds a block
  through a loaded `int *`, whatever object it is called on.
  **Narrow repair:** `reaches_member` returns false where `names_an_object(addr)` (L:37931, item 3's helper): a cell of a
  named object is no cell of the heap block. By reading it cures both programs. **Wider:** compare the path
  (`atom_place`) instead of the type, for loads and for the callee's argument; what it loses is lifts through an alias.
- **B6, cause.** A callee that may store the member before the loop's first load is neither `Stored` nor `Read` in
  `expr_member_use` (L:39056-39097), so the later `free(a.b->x)` counts as the first access. **Repair:** a call that
  reaches cells of the member's type and does not hold the block through it counts as `Stored`.
- Both repairs only leave more closures out, which is the base's lowering, so they cannot add a wrong `verified`. Neither
  is built or measured: the 3 pins and the `hdb_` tests need a regeneration compare after them.
- If they are not built, 2308 must be asked again with the true class: "the member may be null or without a value at the
  entry, the loop drops the parent or refills the member through a callee, and the loop loads **any** pointer of the member's
  type". The user's repair is the same and works: with `a.b->x == NULL` in the invariant `m9y` and `m10y` verify on o5
  (C23); the base refuses `m10y`.

## Runs

| Program | Mode | base | o5 |
|---|---|---|---|
| r/m2_calloc_fresh, r/m3_make_fresh (owner replaced each iteration) | C23 | verified | verified |
| r/m4_int_ptr_local (`*q = i`, `q` an address-taken `int *`) | C23 | verified | verified (no `hdb_`) |
| r/m6_other_param, r/m8_callee_other (`p->x` or a callee, `p` a parameter) | C23 | not measured (290 s) | not measured (290 s) |
| r/m9_callee_fill | C23 | error (my contract was wrong) | the same rows |
| r/b1_novalue_dead (u2 with `malloc`: the member has no value) | C23 | verified | `leak @ 25` (2308 class) |
| r/b2z_clause_compare (`a.b->x != NULL` in an invariant only) | C23 | `permission @ 19` | verified |
| r/x11r_out_return (right twin of x11) | C23 | not run | verified |
| w/x1_fresh_leak | C23, C++20 | not run | `leak @ 32`, and more |
| w/x2, x4, x7, x8 (no by-name write, so no ghost) | C23 | not run | `permission` |
| w/x2z freed in the loop, freed again after | C23 | not run | `permission @ 33` |
| w/x4z invariant reads a freed `*x` (ghost false) | C23 | not run | `permission @ 23` |
| w/x8z read of a freed `*q->x`, `q == a.b` | C23, C++20 | not run | `permission @ 24` (C++20 `@ 21`) |
| w/x3_shared_leaf_dfree (`a.b->x == c.b->x`, both freed) | C23 | not run | not measured (290 s) |
| w/x12 `a.b->x` is also the owning local `o` (ghost false by the owner row) | C23 | not run | `invalid-free @ 22, 23`, `permission @ 27` |
| w/x5 read of an uninitialized `*x` | C23, C++20 | not run | `uninitialized @ 21` |
| w/x6 `break` after dropping the shell | C23, C++20 | not run | `leak @ 32` |
| w/x9 m1 with a real block behind `x` | C23, C++20 | not run | `leak @ 30` |
| w/x10 three levels, the middle freed before the loop (two ghosts) | C23 | not run | `null-dereference`, `permission @ 27` |
| w/x11 closure out, only a `return` in the loop leaks | C23 | `leak @ 31` | `leak @ 31` |

`hdb_` is assigned exactly once per taken-in site, and there is no `inhale`/`assume`, in the Viper of x2z, x4z, x5, x6, x8z,
x9, x10 and m9z.

## Answers

1. **Soundness: nothing found.** By reading: `hdb_` is only a conjunct of `b.g` and `b.gb`, which the invariants
   (L:39549), the rows (L:39699), the pair rows and the leak row's exemption (`loop_token_exemption`, through `wblock_on`)
   all take from the same field, so no row drops a block that another still counts. A false ghost where the block is held leaves the token with the
   function, and its end or a `return` in the loop reports it (x11, x12). A vacuously true ghost is an ordinary proved
   invariant. An access that `stmt_member_use` misses or orders wrongly leaves the closure out: the base's lowering.
   Not probed by a run: `goto` or `switch` in the body, short circuit, a whole-structure copy, a nested loop, two loops in
   sequence with a ghost (x7 has none).
2. **Right programs:** B5, B6.
3. **Exit 3:** none on o5 but the time limits of m6 and m8 (the base too) and of x3 (base not run).
4. **Text that does not say what the code does:**
   - Record line 88 ("reads the member", "the loop's first access to the member") and encoding.md:3657: the code asks by
     type (B5).
   - The same lines, "an invariant ... reads the member" / "a clause reads it": a clause that only compares it does not
     count (`compared_member_use` serves clauses too, L:39106-39112). b2z's Viper has no `hdb_`.
   - Record line 91, "the Viper is the one of before this record": true of the closure only. The parent gets item 1's entry
     ghosts: d02s differs from the base in 46 diff lines (`epb_0`, `eob_0`, `vsb_0_0`); d01 and d03 are identical
     (read from O3's files, S/il-analyst-O3/emit against emit-base; I did not regenerate them).
   - Record lines 99-103, the limit: "only in code that never runs" is false (B5, B6); "may be null" leaves out "has no
     value" (b1); "that invariant was itself refused in such a loop" is false for the parent-null shape (S/orch/q2308 k4:
     verified on the base).
   - Only encoding.md, not the record, says that a closure whose block has array members always stays out.
   - "Why it is sound" and the *Held* bullet hold as written.
5. **What no test would notice losing** (the drafts of test-mutator-3 and -4 as they were at 06:56, and the self-test):
   1. What counts as a use of **another** object: m10 and m1, with x9 as the wrong twin. After a repair they are the must-verify pair.
   2. A callee that fills the member: m9z, with a twin that does not free.
   3. A **false** ghost in a right program end to end: only `lown_out_dead_use` has one. O3's `w/u4_dangling_flag_deref.c`
      (verified on both, by O3's report) with x4z as its twin.
   4. The `!=` separations inside the ghost (L:39421 on): no test; x12 is a wrong program that needs the owner's.
   5. `callee_holds_through` as the only use: no test and no self-test case; m8 is too slow, a smaller one is needed.

## Not done
The base was not run on the wrong programs except x11: none of the 14 measured verified on o5. x3 is open (a larger limit
settles it); x12 covers the same separation against an owner, not against another closure. C++20 only where the
table says. m1 in C++20: not run. The lint, the corpus and the self-test: not run. No local verifier run; nothing written
outside D; no process of mine is left.
