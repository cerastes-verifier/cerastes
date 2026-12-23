# il-analyst report 1: table T-A (S11 session 1, phase 1)

Tree `ae534ff6`; `src/` not edited. All line numbers are `src/vir/lower.cpp` unless said. [R] = read in code or output
produced this session; [I] = inferred. Probes: `S/il-analyst/{p,tc}/` on `S/frozen/base/`.

## 0. Outcome

**No stop.** Every site can follow 0047 item 10; no base line has to be removed or moved; a unit without an array does
not change. T-A is complete. Four points for the record (Commit R):

1. **`flag_follows`' early return (32371-32375) goes.** Shown by runs, not only argued (§2.1).
2. **A site the plan does not list would remove a base line** (28757, the pairwise `b.recv == a.recv` split). It needs a
   superset condition (§2.3).
3. **Conjunct 2 (`!tk`) is also added to the read chains** (T-A's second outcome), by setting the place's `wg` (§2.2).
4. **A fifth line kind** outside V-A's four: new separation rows/invariants of a written `owns_block` site (or written
   array part) against the cell place (§5). No program of `va-list.txt` has a written site [R: grep]. The record should
   name it.

Outside S11, found while probing: two pre-existing exit-3 bugs on the base (§8).

## 1. Table T-A

"Without" = a cell place in a unit without the array. "Today" = the unit with it. Kinds are in §5.
Row: **1** = follows as without the array / no change; **2** = `!tk` added.

| Site | Without | Today with the array | Must do | Kind | Row |
|---|---|---|---|---|---|
| 2904-2918 `array_allocated(_loud)`; users 5532, 9473, 9557, 20222, 33644 (free, block, views) | not loop places | same | nothing | - | 1 |
| 26384-26446 which variable is a holder | - | same | nothing (19a keeps the set) | - | 1 |
| 26503-26520 `whole_place`, `cell_less`, `pl.value`, `pl.suffix` | value place | `value` false, suffix "" | `cell_less` loses `whole_place`; new `Place::whole` | 1 | 1 |
| 26522-26525 `pl.gv = gnull` | `B != null` | unread (no value) | `gnull && !tk`; `pl.wg = !tk` | 1 | 2 |
| 26527-26546 earlier heap places | `recv != o.recv`; `gl` | `gl` only | code unchanged; later places now gain `R != B` | 1, 2 | 1 |
| 26550-26567 owners' entry terms | `same_block` on `gv` (suffix match) | `gl` only | unchanged, now applies (conjunct 3) | 1 | 1 |
| 26568-26603 token/liveness place (`gl`, `kt`, `gt`) | as is | as is | nothing | - | 1 |
| 26605-26632 range place, `tk_` ghost | - | the place | only the name `held` moves above the `ci` loop; push and assign stay | - | 1 |
| 26720-26740 against cells | applies | `gl` only | unchanged | 1 | 1 |
| 26742-26751 `reach` | set | skipped | unchanged | 1 | 1 |
| 28181-28205 array places (28190) | `block_of(B) != block_of(a)` | `gl` only | unchanged | 1 | 1 |
| 28209-28223 range places (28217) | `!range_hit` | skipped | unchanged | 1 | 1 |
| 28228-28262 part against part | - | as is | nothing (Part B) | - | 1 |
| **28265-28270 place against part** | no whole parts | skipped by `suffix` | **conjunct 4** (§2.4) | 1 | 1 |
| **28556-28564 part splits against places** | none | skipped | new splits after the part-part and holder splits; none for whole cell place x whole part (§2.4) | 3 | 1 |
| 28688-28716 parameter-atom cell splits (`a->value`) | emitted | skipped | unchanged | 3 | 1 |
| **28757-28761 heap pairwise `b.recv == a.recv`** (no `value` test) | emitted | **emitted: suffix "" == ""** | superset condition (§2.3) | 3 | 1 |
| 28766-28795 holder splits | emitted | cells skipped | unchanged | 3 | 1 |
| 28796-28852 splits against cells, arrays, ranges (`value`) | emitted | skipped | unchanged | 3 | 1 |
| 28865-28871, 28901-28927 `catch_all`, snapshots | emitted | skipped | unchanged | 1 | 1 |
| 28931-28939, 28955-29000 `acc` and value invariants | emitted | skipped | unchanged | 1 | 1 |
| 29548-29566 body splits of assigned pointers (29562 `suffix`) | emitted | "" never matches | unchanged. vlibc: `case_split_once(v == lroot)` is now suppressed by the split just before it: same text, same place [I] | 3 | 1 |
| 29716-29785 back edge | value row, flag/value/range asserts | skipped | unchanged (`one` stays false) | 1 | 1 |
| 26987-27070 `resolve_written`; 29197-29262 `inv_all`; `resolve_blocks` (31173) chains | arm | none | unchanged | 4 | 1 |
| 27134, 31933, 31976 written part/block splits | emitted | skipped | unchanged | 3 | 1 |
| 27347 `written_notauto_v`; 27407; 27520 hold rows | conjunct / split / rows | skipped | unchanged (guarded by `gv`) | 4, 3, 1 | 1 |
| 31385-31391 `wblock_part_distinct`; 31531-31541 `wblock_distinct_from_places` (rendered 31694 and about 31868) | new rows | skipped | unchanged (guarded by `gv`) | **5** | 1 |
| 31116-31165 `loop_token_exemption` | `kt`, `gt` | same | nothing | - | 1 |
| 32244-32253, 32540-32617 `olinks` rows | `lroot` | same | nothing | - | 1 |
| **32371-32375 `flag_follows` early return** (callers 32345, 32634) | clause emitted | no clause | **remove** (§2.1) | 1 | 1 |
| 32488 owner `len == 1` row | - | as is | nothing | - | 1 |
| **7068-7096, 7197-7210, 7216-7228 invariant read chain, flag chain, framing** (with `inv_place_disjunct` 7108) | arm per value place | no arm (the range arm frames) | arm, guarded by `wg = !tk` (§2.2) | 4 | 2 |
| 6990-7015 `inv_harr_chain`; 7171-7190 `inv_interval_frame`; 6513/6524 `inv_cell` | cell places frame no interval; cell locals only | same | nothing | - | 1 |
| `src/vir/check.cpp` | no reader of loop places [R: grep] | | nothing | - | 1 |

## 2. The arguments

### 2.1 `flag_follows`: the early return goes

- **No n-slot block reaches it** [R]. Both callers run for `lo.full && !lo.keyed` only (`owner_invariants` after
  `if (!lo.full) continue` and the keyed `continue`; `owner_flag_rows` `lo.keyed || !lo.full || !lo.written`). For such
  an owner the loop's invariant itself states `offset_of(v) == 0` and `block_lens` = `len(block_of(v)) == 1` (32318,
  `block_lens` 9180), and the ending row at 32488 reports an array at entry and back edge.
- **It is the no-array clause** [R]: the code after the return is unchanged, and it is a proved invariant/assert, never
  assumed, so it cannot make a wrong program verify [I].
- **It only adds lines for the new places** [R/I]: it needs `pl.heap && pl.value`, `c.type == pl.type`, equal paths; for
  an owner of non-structure `T` only a pointer local's cell place of type `T` matches.
- **It must NOT be under `!tk`.** It reads the entry snapshots `kd`/`ds`, taken whatever the guard, and it is needed
  exactly where the token is held.
- **Runs** [R] (`tests/memory/owning_loop_handoff_read.c`, `p/handoff*`):
  - alone: verified;
  - plus one unrelated function allocating an `int` array: **`uninitialized`: `*w` may be read** (today, base);
  - that Viper with the cell place added by the planning's script, no clause: still 1 error, `v_w.d_int` might not hold;
  - with the two `flag_follows` lines copied from the no-array Viper (invariant and back edge): **verified**, 9.9 s;
  - the same with `assert false` after the loop: reported.
  So without the removal Part U fails on this test.

### 2.2 `!tk` in the read chains

With `wg` null the cell place's arm `q == B && kv > none` is on even when the token is held (`kv` is the entry `perm`,
which the range place makes positive), so two places claim one read. Both arms read the same term, so it is not a
soundness matter [I]; but where the range place is off and nothing else holds the cell, the framing assert would pass
through an arm whose `acc` is off, and Silicon would then fail on the invariant itself (a worse message). With
`wg = !tk` every reader of the new place is silent where the token is held: **where `tk` is true everything is as on
the base** (`flag_follows` excepted, §2.1). `wg` is read only by the chains (7085, 7112, 7114) [R: grep], and is null
for loop places today. A read the token-holding case needs is framed by the range arm or the owner's `op` place.

### 2.3 The pairwise split that would disappear (28757)

`if (a->suffix == b->suffix && ...)` has no `value` test, and every cell-less place has suffix "". So the base emits
`if (B1 == B2) { }` for two whole places **of any element types**, and for a whole place against the valueless place of a
structure with only array members. [R]: `p/two_types.c` (`int *p`, `char *c`), base Viper line 121
`if (v_p__1 == v_c__2) { }`. With suffixes set, that line would vanish. Fix (a superset of the old condition):

```cpp
auto old_suffix = [](const Place& p) { return p.whole ? std::string() : p.suffix; };
if ((a->suffix == b->suffix || old_suffix(*a) == old_suffix(*b)) && /* the ptee/mpath test as today */)
```

In the partial baseline (76 of the files with `tk_h`) every loop with two whole places has one type [R]; the fix is
needed for user programs and for V-A's claim. Self-test case for it: an `int` and a `char` whole place.

### 2.4 Conjunct 4 and the skip `pl.heap && pl.ptee == h.ptee`

For a non-structure `ptee` the only parts with that `ptee` are whole ones, so the skip hides exactly: the variable's own
range place (conjunct 2 covers it) and **other variables' range places of the same type** (conjunct 4). A structure
`ptee` part is not hidden from a scalar cell place; a `long`/`long long` whole part already gets `G_H ==> apart`. So:

```cpp
const bool other_whole {pl.whole && h.whole && !same_expr(pl.lroot, h.hb)};
if (!pl.cell && pl.value && pl.suffix == h.cmp && (!(pl.heap && pl.ptee == h.ptee) || other_whole))
```

`h.guard` is final there (arrays, ranges, earlier parts are added above in the same iteration) [R].

The **splits** at 28558 need nothing for whole x whole: the part-part loop already emits
`block_of(hb_j) == block_of(hb_i)` for every pair of whole parts [R]. New splits are wanted only against non-whole
parts, and they must be emitted **after** the part-part and holder splits of the iteration: `case_split_once` would
otherwise find the new one first and suppress the base's identical `block_of(hb_B) == block_of(part)` line, moving it
above the array/range splits [I]. So: the existing loop skips `pl.whole`; a second loop after the holders' splits
handles `pl.whole && !h.whole`.

### 2.5 The other outcome-2 candidates

Written hold rows, `written_notauto_v`, the wblock rows, the value and back-edge rows: all under `pl.gv`, which has
`!tk` [R]. Case splits and snapshots claim nothing. No other site.

### 2.6 Units without an array: nothing changes [R from the code paths]

Every change is under `whole_place`/`Place::whole` (never set), or `h.whole` (no whole part exists), or removes a branch
taken only when `array_allocated` is true; the 28757 condition is the old one when no place is whole. A structure
pointer's places change only in a unit with the array, and only by kind 2.

## 3. The position, and the entry block's order

`held = "tk_" + tag + suffix_of_loop` is computed above the `ci` loop; `fn_.snapshots.push_back` and
`assign(heap_entry_, held, ...)` stay at 26626-26628. All `var`s are at the method top, so the guard may name it.
Lines marked `+` are new; all others keep their relative order.

`spike1/s01_member_local_unit.c` (`r` = `h1`; `s` is a holder):

```
    tk_h1 := perm(loc(block_of(v_r), (-1)).tok) > none          (heap_entry_, unchanged)
    holder splits of s: member blocks, lvloc, block
  + holder splits of s: if (loc(member(v_s,0),0) == v_r) { }  if (loc(member(v_s,1),0) == v_r) { }
    kl_h1 := ... ; if (kl > none) { } ; kt_h1 := ... ; if (kt > none) { }
  + kv_h1 := perm(v_r.v_int); if (kv > none) { }; kd_h1 := perm(v_r.d_int); if (kd > none) { }
  + ds_h1 := false; if (kd > none) { ds := v_r.d_int }; if (kv > none) { vs := v_r.v_int }
    kav_h1_0 := ... ; kad_h1_0 := ... ; (marked rows)
  invariants: + acc(v_r) under (v_r != null && !tk_h1); live; tok; tok value; + value, range, flag rows;
              then the range place's invariants
```

`spike1/s18_array_and_member.c` (`p` = `h1`, `r` = `h2`, `s` a holder):

```
    tk_h1 := ...; tk_h2 := ...
    holder/part splits as today (no new part split: §2.4)
    pair splits r/p: lvloc, block, v_p == v_r                    (all exist today)
    holder splits of p and r against s; + the cell splits member(s,i) == v_p, == v_r
    kl_h1, kt_h1  + kv_h1 kd_h1 ds_h1 vs_h1 (of v_p)   kl_h2, kt_h2  + kv_h2 kd_h2 ds_h2 vs_h2 (of v_r)
    kav_h1_0, kad_h1_0, kav_h2_0, kad_h2_0 ...
  invariants: + acc(p), live p, tok p (2), + acc(r), live r, tok r (2), + value rows of p, + of r, range places
  guards:  p: (v_p != null && !tk_h1) && (G_r ==> block_of(v_p) != block_of(v_r))
           r: ((v_r != null && !tk_h2) && v_r != v_p) && (G_p ==> block_of(v_r) != block_of(v_p))
```

`p` itself now gets a cell place too (on never, where its token is held). That is why all 38 programs change.

## 4. Implementation order

1. `Place::whole`; `cell_less` without `whole_place`; `held` above the loop; `gv`/`wg` with `!tk`; the 28757 superset.
2. Conjunct 4 (28265) and the split ordering (28558).
3. Remove `flag_follows`' early return (comment rewritten: why no n-slot block reaches it).
   T-C.
4. T-C's fix only if its table says so (so far it will not).
5. Self-test `s11a_*` (the plan's list, plus: the `int` + `char` pair for 28757; an owner of `int` beside a cell place
   for the flag clause; a written `owns_block` site beside a cell place for kind 5), then the floors.

Sub-step 1 alone already makes V-A's lines; 2 and 3 are proved the same way.

## 5. Line kinds for `classify_va.py`

A **cell tag** is `h<k>__<L>` for which the method declares `tk_h<k>__<L>` (structure places are `h<k>` too but never
have a `tk_`). `B` = that tag's `v_..` or `hb_v_..`; `F` = its field (`int`, `schar`, ...);
`G` = `(B != null) && (!tk_h<k>__<L>)` with further conjuncts left-associated after it:
`(X != Y)`, `(G_H ==> (block_of(B) != block_of(C)))`, `(block_of(B) != block_of(a))`, `(!(range test))`, `(!ad..)`.

**Kind 1: new lines naming the cell tag's own ghosts** (`kv_`, `kd_`, `vs_`, `ds_` of that tag):
- 1a `var kv_T: Perm` / `var kd_T: Perm` / `var vs_T: Int` / `var ds_T: Bool`
- 1b `kv_T := perm(B.v_F)`, `kd_T := perm(B.d_F)`, `ds_T := false`, `if (kv_T > none) { }`, and the three-line blocks
  `if (kd_T > none) {` / `ds_T := B.d_F` / `}` and `if (kv_T > none) {` / `vs_T := B.v_F` / `}`
- 1c `invariant (G) ==> (acc(B.v_F, kv_T) && acc(B.d_F, kd_T))`;
  `invariant ((G) && (kv_T > none)) ==> (B.v_F == vs_T)` (or `((none < kv_T) && (kv_T < write))`);
  `invariant ((G) && (((kv_T > none) && (kd_T > none)) && B.d_F)) ==> (((lo) <= B.v_F) && (B.v_F <= hi))`;
  `invariant ((G) && ((kd_T > none) && ds_T)) ==> B.d_F`
- 1d the back edge: `if (!((G) ==> (!((perm(B.v_F) < kv_T) || (perm(B.d_F) < kd_T))))) {` / `assert false` / `}`,
  then `assert` forms of the flag, value and range rows
- 1e written hold rows: `invariant ((g && (G)) && (q == B)) ==> ((kv_T == write) && (kd_T == write))` (or both `> none`)
- 1f `flag_follows` (`invariant` and `assert`): `((((v != null) && (!ad)) && (((B != null) && (offset_of(B) == 0)) &&
  (block_of(v) == block_of(B)))) && ((kd_T > none) && ds_T)) ==> v.d_F`

**Kind 2: a changed line: another place's guard gains a conjunct** `(R != B)`, `R` that place's receiver (only places of
pointer locals declared after `B`'s: in its invariants and back-edge rows).

**Kind 3: a new empty case split** `if (C) { }` where `C` has `B` or `block_of(B)` as an operand: `X == B`,
`block_of(X) == block_of(B)`, a range test or array test of `B` (which is a longer conjunction).

**Kind 4: a changed line: one arm or conjunct added.**
- value chain: `(((!tk_T) && ((X == B) && (kv_T > none))) ? X.v_F : OLD)`, outermost
- flag chain (also the `uninitialized` clause): `(((!tk_T) && ((X == B) && (kd_T > none))) ? X.d_F : OLD)`
- framing: an added disjunct `((!tk_T) && ((X == B) && (kv_T > none)))`. The disjunction is re-associated
  (`(a || b)` becomes `((cell || a) || b)`), so compare **flattened** `||` and `?:` lists, not strings
- a written atom's row: conjunct `((G) ==> (q != B))` added inside its guard

**Kind 5: new rows of a written `owns_block` site or written array part against the cell place:**
`invariant known ==> ((G) ==> (c != B))` and `if (!(known ==> ((G) ==> (c != B)))) {` / `assert false` / `}`; the part
form has `block_of(B) != block_of(first)`. No program of V-A's list should show it (self-test cases may).

Nothing else: no base line removed or moved; `.map` differs by line shifts.

## 6. T-C so far (not finished; due during Part A)

- Range places come only from a parameter's range atom or an array part of a parameter's or held global's structure [R].
  Rejected by the front end [R]: `owns_range` of a global, a member, a loaded pointer; a range atom in a loop invariant;
  a range beside `owns_block` of the same parameter.
- Under the range's guard the base is not null (the contract states `guard ==> p != null` [R: `r3` Viper line 6]); with
  the guard false the test is false. With it true, the range holds a share of the block's liveness cell and the whole
  block's holder holds `write`, so the blocks differ [I].
- Verified on the base [R]: empty `owns_range(a, 0)` and `reads_range(a, 0)`; an array part `owns(x->a)`; a
  `cerastes_string` parameter beside a `char` buffer.
- Still to do: an array part of a **global** (crashes, §8, unrelated); a block whose liveness share was given away.
- So far: T-C's first row (no correct program fails).

## 7. How "every site" was searched

`grep` over `lower.cpp` for: `array_allocated`; `whole_place|cell_less|.whole`; `.value`; `.suffix|.gv|.kv|.kd|.vs|.ds|
.reach|.recv|.full`; `: places|places[|std::vector<Place>|Place [&*]`; `.ptee|.heap`; `.cell`; `heap_holders_|holders`;
`wg`; `keyed`; `flag_follows`; `case_split(_once)`; every function taking `Place`/`std::vector<Place>`. `check.cpp`:
`whole|array_alloc|loop place|cell place`. Each hit in the loop code was read.

## 8. Found outside S11 (pre-existing on the base, exit 3, fail closed; not mine to fix)

1. **A pointer local into a string literal used in a loop of a heap program**: internal check, "Loop invariant ...
   acc(... v_schar, write / 2) might not hold on entry" (`p/lit_heap.c`: no array in the unit; verified when the unit has
   no heap call, `p/lit.c`). With a `char` array in the unit it fails too, on the liveness row (`p/lit_unit.c`). The heap
   place claims the literal's share a second time. S11 does not change the verdict.
2. **SIGSEGV**: a `requires cerastes_owns(gs.a)` of a global structure's array member, with a `malloc`'d pointer used in
   a loop (`tc/c16_global_part_scalar_ptr.c`, no array in the unit): `cell_range_inv` of an array-typed place,
   `lower.cpp:28988` (gdb). `tc/c8_part_global.c` is the same with an `int` array.
Both want a line in `internal/notes/` (I found none by grep). The orchestrator's call.
