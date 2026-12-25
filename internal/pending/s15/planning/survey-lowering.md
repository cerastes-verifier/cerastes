**Paths.** W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15`. Short names used below:
- `lower`, `check`, `vir.h`, `vir.cpp` are in `W/src/vir/`. The lowering is **not** in `src/viper`.
- `enc` = `W/src/backend/encode.cpp`
- `lint` = `W/scripts/lint_viper.py`

W is at `cac04e8c37`, the same commit as `main` and `s14` (read: `git worktree list`). Nothing was run. The line numbers in `W/internal/notes/s15.md` are stale (e.g. "about 31229" is now enc:42323) (read).

## 1. VIR

**Structures**
- `Global::read_only` is one bool, vir.h:1109. Values sit in `elems`/`rest` for arrays, `leaves` for structs, and `init_kind`/`value`/`target` for scalars, vir.h:1062-1090 (read).
- `struct Literal {id, bytes, element, loc}` starts near vir.h:1386; `Program::literals()` 1491, `has_read_only()` 1500 (read).
- `struct Held {literals, globals}` vir.h:1912-1920 (read).

**Holders**
- `held_blocks` vir.cpp:5773-5836 walks the body, `requires_` and `ensures_`, and gives the entry everything (read).
- `holder_closure` vir.cpp:5747 is the fixed point. `literal_holders` 5839 and `read_only_holders` 5852 are views of it (read).
- `read_only_in_expr/stmt` 5693/5717 are type-agnostic: any `GlobalAddr` of a read-only global counts (read).

**Checker**, `read_only_rules` check:12817 and `ro_walk` check:12601:

| Rule | Where | Per array? |
|---|---|---|
| K1: one-dimensional array, integer or function-pointer element, known values, zero rest, no `leaves`/`init`/`target`/markers | 12481-12534 | **yes, wholly** (read) |
| Address only as `ElemAddr(K,e)` in a read, call argument or pointer local's value; bare `GlobalAddr(K)` only as a string root | 12612-12634, 12759-12767 | **yes** (read) |
| Stores, `ArrayZero`, `ArrayCopy` | 12680-12684, 12768-12774 | no; `ro_root` 12462 already peels `MemberAddr` (read) |
| Any atom on K | 12667-12672 | no (read) |
| K passed to a callee that owns the parameter | 12692-12714 | no (read) |
| `pure`, predicate, lemma; bodiless contract; `main`'s contract | 12540-12558, calls 12877-12895 | no (read) |
| `decreases`, `old`, quantifier, `Apply` argument | 12559-12564 | no (read) |
| No global initialized with K's address | 12799-12815, 12826 | no (read) |
| Predicate loop in a holder | 13936-13945 | no (read) |

`Deref(GlobalAddr(K))` is refused today (`rorej_k2_bare_deref`). `Deref(MemberAddr(GlobalAddr(K),m))` reaches the default arm with `RoAllow::No`, so it is refused too (inferred). A scalar block needs the first form and a struct block the second.

Literal rules L1 to L5: check:12366, 12398, 12900, 12927 (read).

## 2. Lowering

| Item | Where |
|---|---|
| `program_start` rows | lower:2097-2105 |
| Group builder | `read_only_group_rows` 14236, over `array_start_rows` 2493 with a `share` argument |
| Union of groups | `held_group_rows` 14279 |
| Holder `requires` / `ensures` | 35574 / 35644 |
| Loop invariants | 31265-31271, decided by `loop_carries_groups` 14297 |
| Lend cap | `literal_lend_cap` 14112, applied 20161 and 20245; only if the function holds a **literal** |
| Q657 snapshot terms | `own_live_perm` 14362, `own_cell_perm` 14420, used 30798-30845 |
| Q668 own amounts | 20034-20101, 20131, 20201-20211 |
| Rows at `return` | `literal_returns` 26320-26345 |
| Rows before a call of a holder | `held_group_call_rows` 19042, called 20792 |
| Lend-and-hold conflict (`assert false`) | 19402-19471 |

All (read).

**One field or several?**
- Everything group-shaped assumes **one** cell field. `HeldGroup` has a single `block/first/count/sfx` (14321-14329). `held_groups` dereferences `*g.type.element` (14341-14342). `read_only_group_rows` reports an internal error for a non-array (14238-14243) (read).
- Mutable struct rows are at 2040-2095: one conjunction over `object_leaves`, always full `acc`, plus array-leaf groups through `array_leaf_start_rows` 2238 (read).
- Only `array_start_rows` takes a share. `agg_array_start_rows` 2269, `matrix_start_rows` 2406 and `array_leaf_start_rows` do not (read).

**A read-only struct global needs** (inferred unless marked):
1. K1 and `ro_walk` cases for `MemberAddr`.
2. A struct branch in the group builder with a share. Separate clauses per permission fit both the marked rows and the lint's readers better than one conjunction.
3. A share parameter in the three builders above, if array, matrix or array-of-struct members are in scope.
4. One `HeldGroup` per leaf for cells, but **one** liveness term per block.
5. Return and call rows for every leaf, not `rows[0]` and `rows[1]` only (26339-26340, 19075-19076 (read)).
6. Contract framing. The read-only disjunct applies only to element reads (`elem && ea != nullptr`, 16378-16400 (read)).
7. The pre/post agreement fact at 38489-38499, which today covers element keys only (read).
8. Exclusion from the entry's loop places, 27766-27776 (see section 7).
9. A decision for pointer and `Addr` leaves; the mutable row allows `Null`/`Addr`/`Unknown` (2059-2079 (read)), K1 allows only `Value`.

**A read-only scalar cell needs** (inferred): items 1, 6, 7 and 8, plus a one-cell group. The share pattern `acc(cell, "v_"…, share)` exists. `HeldGroup` with `first = 0`, `count = 1` would make `own_cell_perm` correct unchanged. On the encoder side:
- A `const` scalar is a named constant today; `&K` is refused at enc:34060-34065 and, as an initializer, enc:19845-19849 (read).
- `static const` scalars are refused at enc:21739-21746 (read).
- Folded by-value reads can stay constants, so only an address-taken scalar needs a block.

## 3. Locals

**Lifetime.** Structure and array locals are always cells (enc:42323; `W/internal/decisions/0032-pointers-inside-one-function.md`:202); a scalar is one only when its address is taken. `scope_end` lower:6066 runs at block ends, jumps and returns (23467, 23605, 23906, 24025, 35937). `scope_exit` 6384 asserts `perm == write` on value, flag and liveness, then exhales all three at `write` (6401-6500; arrays 6273-6382) (read).

**If a `const` local were held below `write`:**
- **Scope exit and every `return`:** `may_write` tests equality with `write` (4296), so a correct program reports `lifetime`. The `exhale` would also fail inside Silicon (inferred).
- **Loops, scalar and struct leaves:** these survive. Snapshots are `perm(..)` amounts (30798 on), and `none < kv < write` keeps the value even if the loop writes the field (30905 (read)). That is a gain.
- **Loops, array places:** these break. The entry rows use `ap_perm` with no amount ("this loop begins without the permission", 30944 (read)).
- **Calls:** a `reads` lend works at any share (20203-20249 (read)); an `owns` lend fails, which is wanted (inferred).

**Existing mechanism to lower a local's share:** none found. The lowering builds `Exhale` statements only at the eight scope-exit sites (6302-6496 (read)). The nearest precedents are transient call lends and `main`'s `argv` place with `amt_0 := write / 2` (35781 (read)).

**Cheapest route** (inferred): record 0075 item 11(a)'s own choice. Keep the `const` local an ordinary cell at `write` and rely on the front end plus the laundering refusals. A lowered share would need a new `exhale`, a new scope exit, new array-place rows and new lint shapes.

## 4. Lint

| Reader | Where | Size |
|---|---|---|
| Literal blocks, `lint_literals` 22737 | 22363-22933 | ~570 lines |
| Read-only blocks, `lint_read_only` 23216, `ro_body` 23432 | 22937-23685 | ~750 |
| Snapshots, `lint_held_snapshots` 24173 | 24115-24220 | ~105 |
| Lends, `lint_held_lends` 24798 | 24223-24815 | ~590 (shared with the `static`-local lends) |
| Globals, `lint_globals` 2792 | 2801 on | read-only blocks enter as arrays, 2994-2997 |

Call order: 25773, 25776, 25784 (kept walks), 25790, 25791, 25957 (read).

**Accepted shapes today**
- Group text is `ro_group_texts` 23054: two `forall k` permission rows at `write/2`, a flag row, value rows, an optional zero rest, a liveness row (read).
- `ROBlock` is `(name, n, suffix, values)` 23033 (read).
- Suffixes: integers or function pointers only, 23118 (read).
- Body uses must go through `ga_K` (23641 on) (read). Struct and scalar globals have no `ga_` local (lower:35785-35793 (read)), so their direct `loc(GB_K(), 0)` reads would be refused (inferred).

**New shapes needed** (inferred)
- **Struct:** a multi-leaf `ROBlock`, member receivers `loc(member(..),0)`, member reads in contracts, per-leaf return and call rows, and a new `HELD_CELL_ROW_RE` (24132 area), which matches only `forall k` rows.
- **Scalar:** plain `acc(loc(GB_K(),0).v_F, write/2)` rows.
- **Share-reduced local:** a partial `exhale` and changed exit rows; `lint_scope_exits` 11784 pins full exits for aggregate arrays.

`W/scripts/viper_mutate.py` also has read-only classes (`ro_runs` 1476, `ro_mutants` 1495, `ro_use_mutants` 3819) (read).

**Self-test files** that set or name read-only blocks: `W/src/viper/selftest_cases{29,32,36,69,72,74,80,83,84,90}.inc`.
- **69** is the main one (`ro_*`, `rorej_*`, `roraw_*`).
- **72** is Q657, **74** is Q668, **83** and **84** are `const` function-pointer tables (read, headers).
- The hits in 29 and 36 are case names (`arrl_sum_read_only`, `e1e2c1_range_read_only`), and 32's is a local helper lambda, not `Global::read_only` (read).

## 5. Contracts

| Written in a `requires` | Outcome |
|---|---|
| `reads(K)` / `owns(K)` | refused, enc:24745-24751: "of the `const` array `K` (a read-only block is held through its implicit read group wherever it is named…; an explicit atom on a `const` place: S15…)" (read) |
| `reads(K[i])` | through `element_atom` 24615 to `offset_base_form`: "over something other than a pointer parameter at an offset (M8, decision 0065 item 1)", enc:24563-24567 (text read, route inferred) |
| `reads_range(K, n)` | "of something other than a pointer parameter (the result, a global, a member, …: M8…)", enc:25101-25107 (read) |
| `cerastes_string(K)` | "of something other than a pointer parameter as written (a local, a global, …)", enc:25440-25444 (read) |

A bare value read `K[i]` in a contract **is** allowed and makes the function a holder. The exceptions are `decreases`, lemma, `pure`, function type, no body and `main` (`contract_names_no_read_only` enc:10892 (read)).

**How a callee gets its share.**
- The encoder registers K's decay as a call-argument site (enc:31767).
- `call_atoms` (lower:19089) computes, for `reads_range`, the least of the first slot's value and flag permissions, the liveness permission and the caller's own read amounts. It divides by `n + 1` (20133-20163) (read).
- With one atom and K held at `write/2`, that lends `write/4` (inferred).
- If the callee also holds K, the call is an `assert false` row (19440-19470 (read)).

## 6. S14 session 2

Session 2 is Parts F, P, D and the close (plan §3). Rule items for F: 3 to 7, 11, 12, 13 (read).

| File | Regions |
|---|---|
| `vir.*` | `KeepsClause` vir.h:814, `kept_walk` vir.cpp:6272 (refuses at 6313), `place_give_backs` 6706 |
| `check` | kept-walk rules ~11400-11532; the refusal of a loop with `keeps` |
| `lower` | kept block 22955-23254, `loop()` ~31533-31857, `leak_row`/`predicate_leak_rows` 25675-25763, new `pgw_` functions near `predicate_decl` 10145 |
| `enc` | clause reader 41786-41910; `keeps_clause` uses 16531-16787, 17792 |
| `emit.cpp`, `lowered.h` | likely, for wand conjuncts and `old[lhs]` (inferred) |
| `lint` | `lint_kept_walks` 24939 on, header text, `KIND_IDS` |
| Other | `src/driver/report.cpp`, `scripts/viper_mutate.py`, `lint_mutate.py`, `test_run_tests.py`, `run_tests.py` counts, `check.sh` floors (5367/1684, lines 157-158), `selftest_cases101.inc` |
| Tests, docs | `pred_walk_*`, `verifast/push_all.c`; `annotations.adoc`, `error-messages.adoc`, `memory.adoc` (3069, 3111), `tutorial/{lists,trees,sequences}.adoc` |

`cerastes.h` already has the macros (66, 85, 170), so little change is likely there (inferred).

**Likely conflicts** (inferred)
- **Certain but trivial:** `check.sh` floors, `selftest.cpp`'s include list (1646-1654), `run_tests.py` counts, `plan.md`, the handoff, status, `m8.md`, `s9.md`, `internal/encoding.md`. S15 should take a new `.inc` number (103 or later) and agree it with S14.
- **Textual, moderate:** `loop()` in `lower` (the group insertion at 31265 sits between S14's entry and edge rows); `lint`'s header prose and the call-order block 25773-25796; `memory.adoc`.
- **Semantic, invisible to git:** `read_only_in_stmt` and `literals_in_stmt` do not visit `Stmt::keeps`, and S14's notes say no walker does. Once F lifts the refusal, a clause naming K makes no holder. Expected to fail closed.
- **Low:** the group builders (14060-14450), `call_atoms`, `scope_exit`, `ro_*` rules, `const` gates.

## 7. Silent traps

1. **Struct branch comes first in `program_start`.** `t.is_struct()` (lower:2040) `continue`s before the `read_only` test (2097). If K1 is widened and nothing else, a read-only struct gets **full `write`**. The scalar path (2111-2133) ignores `read_only` as well (read). In an entry-only program the entry's own contract carries no group rows, so no internal error fires unless a loop carries the groups (inferred). The lint would catch it: a tag without a group (23286).
2. **Entry loop places.** `held_keys` skips only arrays (27768-27776 (read)). A read-only struct or scalar would be both an automatic place and a carried group, so the loop asks for the share twice. Fails closed, probably exit 3 (inferred).
3. **`rows[0U]`, `rows[1U]` as "the permission rows"** (26339, 19075). With several leaves the rest go unasserted. Silicon's own check still fails, but as an internal error (inferred).
4. **One `HeldGroup` per leaf double-subtracts liveness**, since `own_live_perm` adds one term per entry (14365 (read)). The amount is too small, so false alarms (inferred).
5. **`*g.type.element` in `held_groups`** has no guard for a non-array (14342 (read)).
6. **`group_rooted`** knows only `ElemAddr(K, 0)` (14758-14761 (read)). `&K` of a struct or scalar would miss S16's older-text exemption (inferred).
7. **Implicit `owns(s)`** for `static` locals is skipped only through `read_only` (enc:21857 (read)). Forgetting the flag on a `static const` gives a write atom, not an error (inferred).
8. **Lint facts row.** `ro_is_facts_row` (23072) accepts only `len`/`lvloc` atoms. A struct global adds `len(member(..))` conjuncts (lower:14965-14967). So a **mutable** struct global beside a `const` array appears to fail the lint already (rule at 23303-23306). I found no such positive test (inferred; worth one run).
9. **Any new block makes `globals()` non-empty.** That adds the facts row to every non-entry method and refuses every predicate loop in `main` (check:13947-13952 (read)). Turning `const` scalars into blocks only when address-taken limits this.

## Surprises

- Read-only blocks already cover `const` tables of **function pointers** (vir.h:1106; check:12500), so "integers and characters" understates the present rule.
- The lend cap does not apply to functions that hold only read-only globals (lower:14114).
- `ro_root`, the store and atom rules, the holder computation and the lend arithmetic for `reads` cells are already shape-neutral. The array assumption is concentrated in K1, `ro_walk`'s address positions, the group builder, `HeldGroup`, contract framing and the lint.
- S14's session 2 seems to have started: `git worktree list` shows a detached worktree under `s14/build/s14/s2/`.
