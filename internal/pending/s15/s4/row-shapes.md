# S15 session 4: rows tried by hand (il-analyst-l; tables T-S and T-P2; 2026-12-28)

Binary: copy of `build/cerastes` (BUILD-READY, sha256 ab01fb86...) at `il-analyst-l/bin/`. Pinned Silicon through `memrun`
(`il-analyst-l/sil.sh`), 3 runs at a time; load on the machine 16-28, so times are +-50%. Programs: `il-analyst-l/{ts,tp}/`; Viper
and outputs: `il-analyst-l/out/`; the hand edits are the `il-analyst-l/mk_*.py`/`mk_a.sh` scripts. Line numbers of `lower.cpp`
are of HEAD 5ce420dd50 (the working file now has +5 lines after 20846, il-analyst-v-b's placeholder). Every mark is [R] unless [I].

## Verdicts

- **T-S: BUILD.** No new row in Part S: the caller side is today's string rows with the result in the argument's place (encoder
  ties the root, `interface-notes.md`), the callee side is `StrResult` -> `true`, `StrRest` -> a term. Parameter and literal
  roots 8-12 s. **An array root costs 64-101 s for one method (224 s with a store between), stock 20-34 s:** correct, slow.
- **T-P2: BUILD (a) and (b)**, with one thing the plan does not have: **a lend through a loaded `gp` while it points at `K` ends
  today's way in Silicon's own precondition failure (`call.precondition`, `internal`, exit 3)**, for a cell lend and a range
  lend. Part P needs the rows of P-3 below in the same commit.

## T-S

### Rows (caller, `p` tied; all printed by `str_block`, lower.cpp 21837, and the callee's atom rows; none new)
Argument binding `t := v_p` (no arithmetic rows), then per root:
- own string parameter `s`: `assert !((offset_of(t) < offset_of(p_s)) || ((offset_of(p_s) + sl_s) < offset_of(t)))` (`out-of-bounds`);
  `g := (offset_of(p_s) + sl_s) - offset_of(t)`;
- literal (`LiteralBlock`): the marked wildcard row and `g := str_fz_schar(block_of(t), offset_of(t), offset_of(LIT()) + size) - offset_of(t)`;
- array, `const` array: the same with `end = offset_of(first) + count`;
- then the unchanged rows: range bound, `t != null`, permissions, `cell(t + g) == 0`, no zero below, the call.
Callee (a body): `StrResult` -> `true`; `StrRest` -> `ghost(s) - (offset_of(r) - offset_of(s))` (tried as `sl_s - (offset_of(res) - offset_of(p_s))`).
The two nodes are the placeholder case in `lower_node`; nothing else in `lower.cpp` changes for Part S.

### Runs
| what | files | outcome |
|---|---|---|
| (a) tie, `p` under `p != NULL` | ts_a -> a0 | verified, 8-12 s |
| result one past the terminator | a1_past | fails: the range row |
| ordering row removed from `find` | a2_noorder | 4 errors: liveness of the result, range row, bound, permission |
| `assert false` before `strlen` | a3_false | fails (no vacuity) |
| (b) no null test | b0_nonull | fails: the range row ("points outside the string"), then `t != null`. No guard needed |
| (c) local array | c0a | verified, 64-101 s (stock pair c_stock_arr 21-34 s) |
| (c) `static const char K[4]` | c0t | verified, 26 s |
| (c) literal; one past; **tie to another literal of the same bytes** | c2; c2_past; c1 | 10 s; fails in `str_fz`; fails on permission |
| (d) `cerastes_strlen(r) == cerastes_strlen(s) - i`, and at the caller `n == len - i` | d0 | verified, 8 s |
| (d) wrong value in the body / only at the caller | d1, d2 | fail |
| (f) `assert false` after the tied call | f0_before | fails (no vacuity) |

### (e) stores between the call and `strlen(p)`: today's `sl` is the ENTRY length for a parameter root; every row reads the current heap
| program (e0_ghost rows) | the program | cerastes | which |
|---|---|---|---|
| `zero_before`: `s[1] = 0` before `p` | correct | verified | right |
| `zero_after` (row "set to 0"): `s[3] = 0` after `p` | correct (shorter string) | refused | **false alarm**, as `strlen(s)` itself today |
| `clobber_nul` (row "may no longer be 0"): `s[n0] = 'a'` | wrong: no terminator known | refused | **right** |
| `zero_at_p` (row "set to 0"): `*p = 0` | correct, `strlen(p) == 0` | refused | **false alarm**, today's parameter limit |
| `array_store` (row "set to 0"): `buf[1] = 0`, array root | correct | refused only by the saved-ghost variant; **verified by the root rows** (e0_arr, 224 s) | false alarm of the variant only |
No stale length can pass: the length is used only under `cell(t+g) == 0` and "no zero in [t, t+g)" over the current heap.

### Option not recommended
Saving the `find` call's bound pointer and ghost and using the parameter-root rows for every root (no `str_fz`): array tie 18-28 s
instead of 64-101 s, but `array_store` becomes a false alarm, and the lowering would need a per-variable tie map (also through
`q = p`). Root rows are the record's words and need no lowering code.

### Dropped rows (which twin notices)
range row dropped: `a1_past` still fails, at the internal bound row (a5): the category is lost. Terminator row dropped:
`clobber_nul` fails at Silicon's precondition (`internal`). No-zero-below row dropped: `zero_at_p` likewise. So a dropped row
is exit 3, not a wrong verification; the lint's B rules hold them. Permission rows: not dropped (not run).

## T-P2

### P-1 the value (`program_start_method`, `case Global::Init::Addr`, lower.cpp 2302; no change of text)
`... && (loc(GB_gp(),0).v_ptr_T == loc(GB_K(),0)) && acc(lvloc(GB_gp()).lv)`, the same for an array, a scalar and a structure
block (pa0, pd0). `K`'s own group is already in `program_start`; **no liveness term is added** for the target. C++ external `gp`:
no value row today (WF only), and it stays so; C external and `static`: known.

### P-2 holders (`read_only_group` 15637, `held_groups` 16194, `loop_carries_groups` 16140, the holder-call/return asserts)
Every function that mentions `gp` states `K`'s group in `requires`, `ensures`, each loop, and before holder calls and returns:
the rows of a function that names `K`, byte for byte. A function that names only `gp` may read `K`'s elements only where it
also knows `gp == K`; without it the group says nothing about `gp` (pb3). `main` has the group from `program_start`; the call
asks the group rows, which `main` holds. **Liveness:** counted in pa0, pb0, pc0, pc2, pd0: one row per block per clause list.

### P-3 lends through a loaded `gp` (NEW; the orchestrator's (1) and (2))
| program | today's way | result |
|---|---|---|
| `h` with `reads(gp) && reads(*gp)`, holds `K`, `gp -> K` (pe0) | Silicon "precondition of h might not hold ... insufficient permission" | `call.precondition`, `internal`, exit 3 |
| loaded `gp` as argument of `rd` with `reads(*p)`, `rd` holds `K` (pf0) | same | same |
| range lend `rd(gp)`, `reads_range(p, 3)` (pr0) | same | same |
| `gp` moved off `K` first (pe4_moved), or `gp -> g` (pe2_g) | verified | |
A mapped row before the call, per field `v`, `d`, `lv` of the lent cell (`permission`):
`assert perm(t.v_T) >= AMT + ((block_of(t) == block_of(loc(GB_K(),0))) ? write / 2 : none)` (pe1 fails at it for `gp -> K`,
pe3 passes it). The text I would give it: "lends `*gp` to `f`, which also holds the `const` object `K` that `gp` points to".
**Better for a cell lend: the own amount** of question 668 (`own_cell_perm` 16384, `own_live_perm` 16322, chosen by `own_param`
22836, which today takes only the caller's parameter places): subtract the group's share from `perm(..)` in the amount. Then
`gp -> K` fails at the existing `none < amount` row, category `permission` ("calls `h`, which needs to read `*gp`, without the
permission to read it"; pe_sub), `gp` moved verifies (pe4_sub), and for a pointer of unknown block the call's failure is gone
(pg_sub; its one remaining error is my program's own overflow). Apply it only where the argument is a read of a pointer global that
P-1 ties to a block, so no program that exists today changes. A range lend has no own amount: it needs the mapped row
(in the `perm` form, on its first slot). [I] A member lend `gp->x` is as the cell lend; not tried.
The plain K-rooted row (lower.cpp 22137) is unconditional `assert false`: it must NOT be extended to `gp` (false refusal after
reassignment).
**Already in the base, not Part P's:** `tp_g.c` (stock: `gp = p; return h();`, `h` names `K` and reads `*gp`) is a correct program
that fails with `call.precondition` (exit 3) today: the loaded-pointer limit of record 0075 (question 668's listed limits).

### P-4 runs
| what | outcome |
|---|---|
| (a) `main` reads `*gp`, `gp[1]` (pa0) / wrong value / `assert false` | 3 s verified / fails / fails |
| (b) `requires(gp == K)`, one function naming `K`, one only `gp` (pb0) | verified, 4 s |
| (b) no group rows / wrong value / no `gp == K` / `assert false` | each fails |
| (c) `gp = &g; gp[1]` in `main` (pc0); `gp = NULL; *gp` (pc3) | fail: out of bounds; null |
| (c) callee sets `gp = &g`: caller's `*gp == 5` (pc2) / callee without the value in `ensures`, then `gp[1]` | fails (reads `g`) / fails |
| (c) a loop that assigns `gp`, then `gp[1]` (px0) | fails |
| (d) loop that leaves `gp` alone with invariant `gp == K`, two globals to one block, scalar block, structure block (pd0) | verified, 8 s |
| must-fail: `*(int *)gp = 1` with `gp -> K` (pw0) | fails at the store's `write` row, `permission` |
`gp == K` for an array in a loop invariant lowers today (`loc(block_of(ga_K), offset_of(ga_K) + 0)`); in a `requires` I could not
run it (the encoder refuses): [I] the same `ElemAddr` case of `lower_node`, V's "Open" for L.

### Dropped or weakened rows
value row dropped: the positive (a) fails (no must-fail twin is made by it). Group rows dropped from a holder: (b) positive fails.
**Share weakened to `write` (program_start's two value/flag rows): the must-fail twin pw0 then verifies (pw1_write)** - that
twin is the guard of the share. Block liveness row doubled: nothing notices for an array block (pa3 verified, pa4 still fails at
`assert false`); only the lint's count.

## Not tried
`gp == K` in code (`if`); a `static` local pointer; C++ `constexpr` `K`; a member lend through `gp`; a range or string atom over a
structure block; a program with a predicate (exhale mode 2); the encoder's real output for any of this (none is written).
