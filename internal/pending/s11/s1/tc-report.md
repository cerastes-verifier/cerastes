# T-C (S11 session 1): residual 3, "a range parameter whose base may be null leaves the range test of a whole-block place undecided"

il-analyst-a. Binaries: `S/frozen/base/` and the sub-step-3 snapshot `S/il-analyst-a/snap-sub3/` (same outcome on both
wherever both were run). Probes: `S/il-analyst-a/tc/`, `S/il-analyst/tc/` (the first il-analyst), planning `spike4/`.
C23 only.

## Outcome

**Row 1 for residual 3: no correct program fails because of the range test or a null base.** 19c records the argument and
the shapes; `m8.md`'s residual-3 bullet closes as unreachable. **One shape on the plan's list fails a correct program for
another reason** (a liveness share given away before the loop): T-C's row 3, pre-existing on the base, not the range test.

## The argument [R from the emitted contract; I for Silicon's derivation]

The range test of a whole-block place is `rp.guard && block_of(rp.base) == block_of(B)` (`heap_arr_range_hit`,
`src/vir/lower.cpp`). It is undecided only if Silicon can neither prove the guard false nor the blocks different.
- Guard false: the test is false, whatever the base is (null included).
- Guard true: the contract states `guard ==> p != null` and `guard ==> acc(lvloc(block_of(p)).lv, amt)`, `amt > none`
  (`spike4/out/r3f_*.vpr` lines 36 and 44). So a null base under a true guard is impossible.
- The whole-block place is on only where the function holds the block's token at the loop's entry. A function that holds
  the token of a block normally holds that block's liveness cell whole (`write`); `write + amt > write` makes
  `block_of(base) != block_of(B)`, which Silicon derives from the two chunks (every program below).

## Shapes

| Shape | Program | Outcome |
|---|---|---|
| maybe-null base, used in the loop (`a == NULL \|\| owns_range(a, m)`) | `spike4/r3f`; `tc/pair_range_maybe_null.c` | verified (both binaries) |
| empty range, owned and read | `spike4/r3b`, `r3c`; `il-analyst/tc/c5`, `c6` | verified |
| read range at a fraction | `spike4/r3d` | verified |
| range under a guard unrelated to the base (`c == 0 \|\| owns_range(a, 0)`) | `tc/t1_guard_unrelated.c` | verified (both) |
| B is not a `malloc` view: a block from a callee's `ensures(q, ... owns_block(q))`, beside `reads_range(a, 0)` | `tc/t2_callee_block.c` | verified (both) |
| array part of a parameter's structure, unguarded and under `x == NULL \|\|` | `il-analyst/tc/c7`; `tc/t3_guarded_part.c` | verified |
| `cerastes_string` range beside a `char` buffer | `il-analyst/tc/c10` | verified |
| range over a global array, a member, a loaded base | `il-analyst/tc/c1` to `c4` | rejected by the front end |
| range atom only in the loop's invariant | `il-analyst/tc/c11` | rejected |
| range beside `owns_block` of the same parameter | `il-analyst/tc/c9` | rejected |
| array part of a **global** structure | `il-analyst/tc/c8`, `c16` | **not run**: internal error / SIGSEGV on the base (report 1 §8 of il-analyst) |
| a range with no liveness line | none found: every range atom emits the liveness line [I] | - |
| a liveness share given away before the loop | `tc/t4e_abort_norange.c` | **a correct program fails, for another reason** (below) |

## The share given away (row 3)

`tc/t4e_abort_norange.c` (no range parameter at all): `p = malloc(...)`; `p[0] = 1`; `keep(p)` with
`requires(cerastes_reads(*p))` and no `ensures`; a loop writes `p[1]`; `abort()`.
`19: error: permission: writes `p[1]` without owning it: the object it points to may have ended`, on the base and on the
new binary. The same function without the loop verifies (`tc/t4f_noloop.c`). With `free(p)` instead of `abort()` the
program is wrong anyway (`invalid-free`), so the false alarm needs a function that never ends the block (`abort`).

Cause [R: `tc/t4e.vpr` lines 111 and 129]: the whole-block range place takes **every slot's amount from slot 0**
(`kav := perm(loc(block_of(p), 0).v_int)`; record 0065 item 19, spike S53 F1: "all slots of a held block hold one
amount"). After `keep(p)` slot 0 is held at `write - amt`, so the invariant carries only that for slot 1 too. Not the range
test, not a null base, and not changed by 19a (the one-cell place is off: the token is held). Fail closed. A range
parameter beside it changes nothing (`tc/t4b_share_kept.c` fails at the same line).

**Proposed:** pin it as a false alarm with its home in `internal/notes/m8.md` (beside the residual's bullets; the owner
told at the close). Not a fix for S11: it is the range place's amount rule.

## Two programs for the test-mutator (a pair)

- positive: `S/il-analyst-a/tc/pair_range_maybe_null.c` (a maybe-null range used in the loop beside a `malloc`'d block);
  verified on the base and on the new binary (so it pins the argument, not a change).
- twin: `S/il-analyst-a/tc/pair_range_maybe_null_wrong.c` (the same with `CERASTES_CHECK(i == n + 1);` after the loop):
  `22: error: check: this `check` may not hold`, both binaries. (The twin's line moves with the header lines the test adds.)

A second pair, if wanted for row 3: `t4f_noloop.c` (verified) and `t4e_abort_norange.c` as the pinned false alarm.
