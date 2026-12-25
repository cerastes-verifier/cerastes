# The planning of S15: the spikes (2026-12-25)

Run by the planning session with the owner's word (question 1500: 2 Silicon runs at a time), on S14 session 2's frozen
build of `cac04e8c37` (`.claude/worktrees/s14/build/s14/s2/frozen/base/cerastes`, read only), the pinned Silicon and Z3 of
that worktree's `build/env.sh`, in a memory slice of its own (10 GB a run). Files: `spikes/` (the programs, `run.sh`: one
`cerastes verify` run; `sil.sh`: Silicon on one Viper file, its output in `<file>.out`), `spikes/out/` (the emitted Viper,
the edited Viper, the outputs). Both scripts hard-code S14's frozen build of that day: copy and re-point.

## 1. A frozen `const` local (record 0078 item 2)

`cl.c`: `f` declares `const int k = 7;` with `&k` taken, `const int a[3] = {1, 2, 3};`, loops over `a`, lends `a` to a
`reads_range` callee without a body and `&k` to a `reads` callee, and returns. Today it verifies with both locals at
`write` (`out/cl.vpr`, 277 lines). `out/cl_frozen.vpr` is that text with, by hand:
- after `k`'s initializer: `exhale acc(v_k__0.v_int, write / 2) && acc(v_k__0.d_int, write / 2)`;
- after the array's last initializer store: the two `exhale forall k ... acc(loc(block_of(v_a__2), k).v_int, write / 2)`
  rows (value and flag);
- every row that states the array's whole permission (the loop's entry rows, its two permission invariants, the back
  edge's rows, both scope exits) at `write / 2`;
- the scalar's scope exit as `perm(..) != (write / 2)` for the value and the flag, `!= write` for the liveness, and the
  `exhale` of the two halves and the liveness.

| File | What it changes | Silicon |
|---|---|---|
| `cl_frozen.vpr` | nothing more | verified, 4 s |
| `cl_fail_store.vpr` | a store through `q` (`&k`) with the store's own row | 1 error, at the store's row (`perm != write`) |
| `cl_fail_store_arr.vpr` | a store into `a[0]` with its row | 1 error, at the store's row |
| `cl_fail_exit.vpr` | an eighth of `k`'s value cell exhaled before the exit | 1 error, at the scalar's exit row |
| `cl_fail_exit_arr.vpr` | an eighth of `a[1]`'s value cell exhaled before the exit | 1 error, at the array's exit row (insufficient permission) |
| `cl_fail_false.vpr` | `assert false` before the return | 1 error: no vacuity |
| `cl_fail_owns.vpr` | `assert perm(v_q__1.v_int) >= write` (what an `owns` lend asks) | 1 error |
| `cl_fail_oldexit.vpr` | the freeze with today's scope exit (`perm != write`) | 1 error, at the exit: the exit rule is needed |

Unchanged in text and still proved: the scalar's loop place (snapshots `kv := perm(..)`), the `reads` lend of `&k` (half of
the least of the three permissions), the `reads_range` lend of `a`.

Not spiked, found by the cold read and written into item 2: an exit *before* the declaration (the cell is allocated where
its block is entered, so `ret` and `leave_to` meet it at `write`), and a `goto` over the declaration.

## 2. A result that points into an argument (item 3, and item 12)

- `find_nc.c`: `char *find(char *s, char c)` with `ensures(cerastes_string(s) && (r == NULL || (s <= r && r <= s +
  cerastes_strlen(s))))`, a body that returns `s + i`, and a caller that reads `*p` under `p != NULL`: **verified today**.
  `find_range.c`: the same over `cerastes_reads_range(p, n)` with `p <= r && r < p + n`: **verified today**. (The first
  drafts used `r - s <= cerastes_strlen(s)`: `overflow`, "the difference may not fit in `long`", which is right: nothing
  bounds a string's length by `PTRDIFF_MAX`.) So the `const` form needs only what item 3 lifts: `const char *s`, `return
  (char *)(s + i)`, and the ordering across `const`.
- `tail_direct.c`: `strlen(p)` on such a result: refused today, `cerastes-string`, "the pointer "p" has no declared root".
  `tail_strlen.c`: `strlen(s + (size_t)(p - s))`: `overflow` at the difference (the same reason as above): not a way out.
- `ts.c` verifies today (`strlen(s + i)` beside a call of `find`). `out/ts_tie.vpr` is its Viper with the argument of
  `strlen` replaced by the result: `t__6 := v_p__3`, and with it today's rows for a string-rooted argument unchanged: the
  range row `!(offset_of(t__6) < offset_of(p_s__0) || offset_of(p_s__0) + sl_s__0 < offset_of(t__6))` and the ghost
  `t__5 := (offset_of(p_s__0) + sl_s__0) - offset_of(t__6)`.

| File | What it changes | Silicon |
|---|---|---|
| `ts_tie.vpr` | nothing more | verified, 7 s |
| `ts_tie_fail_past.vpr` | `find`'s `ensures` lets the result stand one past the terminator | 1 error, at the range row |
| `ts_tie_fail_noorder.vpr` | `find`'s ordering row is `true` | 4 errors, the first at the liveness row of the result |
| `ts_tie_fail_false.vpr` | `assert false` before the call of `strlen` | 1 error: no vacuity |

Not spiked: the result used where it may be null (table T-S adds it), and the `ensures`-side reading of
`cerastes_strlen(r)`.

## 3. What was not run

No program with a `const` structure, no static storage, no member, no `goto`. Items 4 to 7, 10 and 11 rest on the surveys
(`survey-lowering.md` sections 2 and 7) and on their tables.
