# Survey of `src/vir/lower.cpp` for M4.5e3 (main at c29229d6fd, 40,375 lines)

`L` is `src/vir/lower.cpp`. I read code only: nothing was built or run. Silicon's behaviour on any new form is not confirmed.

## 0. Headlines
1. **All eight traps are still true. Trap 2 is worse than its old text.** `MemberAddr` stores the *member number* in `->index` (`src/vir/vir.cpp` 1534). So `p->a` with `a` as member 1 would take **formal 1**'s ghost, not formal 0's. Only a `GlobalAddr` gives 0 (default, `src/vir/vir.h` 717).
2. **Fact (c) and member roots.** Written over the formals' blocks, as today, fact (c) would be unsound for a member-array root. `block_of(p) == block_of(q)` does not make `p->a` and `q->a` the same array.
3. **The ghost key (root, member path, state) is ambiguous.** `p->a[i]` has its path before the index, `p[i].x` after it. The key needs both a root path and a leaf path.
4. **Byte identity needs gating by path or argument kind.** Lifting the skips at L 16623, 16677, 7441, 7454, 7636, 7647, 37837 or 37845 for *scalar* classes or arguments changes accepted programs.
5. **The syntactic framing rule cannot be used literally in loops.** The class root is the local copy; the place's base is the formal or a `t__N`.
6. **The third false-alarm pin needs more than F2.** Loop annotations are never framed by a heap structure's array part (L 6893).
7. **Two leaves in one body make a multi-class quantifier.** With "(argument, offset, path) = class", today's checker then refuses `!p[i].used || p[i].v >= 0` and `p[i].x + p[i].y <= 10`.

## 1. Site table
"Holds" means the old description is still right.

| Site | Today | What it does; does the old description hold |
|---|---|---|
| `FqClass` | 15431-15440 | `{arg, c, binder, ghosts, ac}`. New: `ac`, the argument's constant offset. No path. |
| `FqRead` | 15445-15455 | `check` rows, `base` + `type`, no path. Holds. |
| `Fq`, `fq_`, `fq_arena_`, `fq_subst_` | 15456-15473 | New: `vals`, `aoff`, `roots` (the argument's root node). |
| `wf_hvq_` | 15475 | Key (formal, post), value `Type`. Holds. |
| `fq_base_formals` | 15562-15609 | Formals a call must bind to a local. Finds the `ElemAddr` below a `MemberAddr`, so F1 needs no change. Takes only a `Formal` root (15585), so F2's `p->a` never binds `p`. |
| `fq_collect` | 15658-15699 | Matches only `Deref(ElemAddr(ForallArg))` (15665-15667). Dedupe is on (arg, c). Holds. |
| `fq_binder_class` | 15701-15722 | Same shape; -1 for anything else. Holds. |
| `fq_ival`, `fq_slot_from`, `fq_slot` | 15771-15787, 15789-15801, 15803-15810 | Arithmetic over raw `offset_of(arg)`. No `off_of` or member-block folding. |
| `hvq_name` | 15815-15819 | `hvq_<method>__<formal>_<pre/post>`, no path. Holds. |
| `forall_expr` | 15836-16099 | `trigger_of` at 15905-15920 needs a `Var` base (15913, internal error) and writes the element slot. Holds. |
| `fq_loop_read` | 16225-16326 | Slot at 16273. New entry-read branch at 16231-16238 and 16295-16299. |
| `fq_check_rows` | 16331-16409 | Slot at 16343. Holds. |
| `contract_read` | 16430-16926 | Class branch 16479-16487. Structure element 16519-16551. |
| – internal error with a quantifier open | 16539-16546 | Holds. |
| – binder exclusions | 16623-16626 (range over an aggregate), 16677-16680 (array part of aggregates) | Hold. |
| – `f__wf` branch | 16794-16825 | Holds. |
| `leaf_in_range`, `leaf_meets`, `range_covers_cell` | 17460-17504, 17611-17615, 17643-17674 | Recover the slot by `parent_of(block_of(.))`. Hold. |
| `array_place_hit`, `range_place_hit` | 7341-7398, 28085-28092 | Same recovery for a leaf. Hold. |
| `inv_range_chain` | 7429-7460 | Exclusions at 7441, 7454. |
| `inv_read_at` | 7461-7516 | Passes `fq_class >= 0` as `binder` (7477, 7492). |
| `inv_interval_frame` | 7542-7592 | Skips leaves at 7558, 7571. |
| `inv_framing_any` | 7594-7672 | Exclusions at 7636, 7647. |
| `is_named_array` | 15255-15259 | `AddrOf` an array or an array global, never a member. Holds. |
| Member-array loop places | 31099-31143 (locals), 31153-31183 (`main`'s structure globals), 28192-28242 (held atoms), 29314-29340 (heap parts) | Each binds a fresh `t__N` per loop. No map from (root, path) to that name. |
| `split_invariant` | 15541-15560, called 32534 | Neutral to paths. |
| `pf_atom_quants` | 37396-37433 | Scalar atoms of a `pure` function. Not touched by F1. |
| `apply_frame` | 37819-37870 | Skips a path or a load (37837) and an aggregate (37845-37848). Holds. |
| `apply_node` | 38177-38296 | Holds. |
| `apply_inv` | 38369-38528 | `Var` base at 38403. |
| `apply_check` | 38582-38727 | `Var` base at 38619. |
| `wf_keep_facts` | 39000-39099 | Skips paths and globals (39033-39034), ranges over structures or rows (39038), non-`Var` arguments (39061). |
| `wf_application_facts` | 39101-39198 | Holds. |
| `wf_method` ghost facts | block 39893-40055: (a) 39923-39945, (b) 39946-39983, (c) 39984-40004, (d) 40005-40054 | Hold. The Part F skip is 39956-39960. |

**New sites since 2026-12-01**
- `fq_arg_root` 3073-3087 (the root and constant of `p + c`). `AppArg` / `app_arg` 38301-38326 is the same for applications.
- `fq_resolve`'s offset guard, 15733-15743.
- **Entry reads in loops:** `fq_old_` 6913, `old_in_invariant` 16117-16142, `entry_range_places` 16147-16187, `inv_entry_read` 16192-16224.
  - The shape is `Deref(ElemAddr(ForallArg, Bound))` only (16121-16122).
  - Structure ranges are no entry place (16162).
  - Record 0064 item 14 does not mention `cerastes_old(p[k].x)` in a loop. It must be built or refused.
- **Heap-array places:** `inv_harr_hit` 7400, `inv_harr_chain` 7408, 7578-7590, 7654-7665. No binder exclusion and no leaf test, only `h.whole && h.cmp == sfx`.
- **Negated quantifier:** `neg_site_`, `neg_clause_` 15477-15480; `binary` 19128-19138; `unary` 18983-18993; the `__wf` prior 39543-39557. Neutral to paths.
- **Read-only blocks in `contract_read`:** 16755-16779. It needs a `GlobalAddr` base, which a class read (base `ForallArg`) never has. `check.cpp` 13093-13097 refuses a read-only block in a quantifier or as an application's argument (M8).
- **`quantified_callee_offset`:** `vir.cpp` 4640. It walks quantifier arguments recursively (4604-4619), so `p` inside `p->a` counts as named and an element-address argument is refused.
- **Neutral, read and found insensitive to class or path:** `poison_in` 1040-1098, `lstmts_mention` 38956, `expr_touches` 27633, the `check` split 24513, the return split 27602, the call split 21327, `push_clauses` 36541, `closed_expr` 36015.
- **Kept walks (0077):** they use the same `user_invariants` path. Nothing there reads a class.
- **`const` locals (0078):** `ap_perm` is an internal error for a frozen place over structures (27899-27906).
- There is no "moving-pointer" range place. A range place exists only for a parameter the function never assigns (28243).

## 2. The traps
**1. One ghost per formal: TRUE.**
```
16800  const std::string ghost {hvq_name(*cf_, formal, post)};
16801  wf_hvq_[{formal, post}] = t;
```
The stored type is overwritten, so fact (a) would take the last leaf's range. A per-(root, path, state) key must reach:
- the only writer, 16801, and the clear, 39321
- the readers 39896, 39923 (a), 39976 (b), 39985-39987 (c), 40006-40008 (d)
- the name builders 16800, 39902, 39925 (all through `hvq_name`)
- `FqClass::ghosts` (names as triggers, 15910, 16803-16806, 16822)
- `has_atom_field` 39912-39922 (keyed by `site_key == formal`)
- `formal_var` 39905-39908 (every block and offset in the facts)

Names are parsed only by the prefix `hvq_` (15964, 39188), so a path in the name is safe there. `src/viper/emit.cpp` 469-484 prints names as given.

**2. A non-formal argument becomes a parameter: TRUE, worse than written.**
```
16799  const int formal {fq_->roots[...classes[...].arg)]->index};
```
A global gives 0. A member decay gives its **member number**. If that number is no parameter, `formal_name` indexes `f.params` out of range (L 96). `apply_*` use `site_key` of the callee's atoms, not `->index`, so they do not have this fault.

**3. Fact (c): TRUE.** 39989-39991 compares state, formal and `cell_suffix` only. The guard is `block_of(formal_var(a)) == block_of(formal_var(b))` (39997-39998). That guard is right for leaf ghosts (absolute slot of `p`'s block) and **wrong for member-array roots**: those need equality of the member blocks.

**4. The class key in several walkers: TRUE.** In `L` two of three need the path (`fq_collect`, `fq_binder_class`); `fq_base_formals` already finds the element.
- `check.cpp`: 8274, 8301, and `forall_widened_read` 8330 (which matches a plain element read only).
- `encode.cpp`: 27226, 27252, 27675, 27725.

**5. Receivers without the path: TRUE.** 15919 (trigger), 16273, 16343, 16486. In applications 38481 and 38649 are right for scalars. A leaf read would name the element slot, which no structure range grants: a false `permission`, fail closed.

**6. A member array is not "named": TRUE, but loud first.** The unbound decay is `loc(member(p, k), 0)`, not a `Var`, so 15913, 38403 and 38619 stop. Once it is bound to a local, the pointer rows would be written silently. **Added hazard:** `named_array_name` (15260-15263) reads `a.var->name` for anything but a global. Widening `is_named_array` alone dereferences null.

**7. Computed `parent_of` terms: TRUE** (7352, 17489, 7443, 7456).

**8. `marked_reads` misses `p[i].x`: TRUE.** `check.cpp` 7531-7532 peels only an `ElemAddr`. The lowering has a second stop: marked sites never frame a pre-state read (L 16615-16619, 16647-16651). Leaf framing must keep both tests.

**Further traps**
- **9. Silent fallback to class 0 in loop invariants.** If a gate opens and `fq_binder_class` returns -1:
  - 16239-16254 goes to `inv_deref`, then `inv_member_elem` (7244-7256 or 7292-7309).
  - The index is class 0's `fq_ival` (18550), and the read is recorded with `fq_class` -1.
  - The binder exclusions are therefore off, and the row goes on class 0's binder and trigger (16043).
  - The location is right, so this is not unsound; the trigger is wrong and the terms are computed.
  - It needs another class in the body; with none, 15878 is loud. Contracts (16539) and `check`s (16241) are loud.
- **10. Path before or after the index** (headline 3). One struct member is either scalar or array, so names cannot collide for one formal. The fact writers still need to know which kind they hold.
- **11. Facts (b) and (d) use `offset_of(formal)`** (39967-39974, 40036, 40048). For a member-array root the slot is the index itself (offset 0 of the member block).
- **12. `k` must stay `kNoPlaceKey` for a class read.** The disjunct is dropped as "the very place read" when `site_key(s) == k && full_path == path` (16665, 16736). Setting `k` to the formal and `path` to the leaf would frame **every** slot by one cell atom: unsound.
- **13. Call binding.** Once `trigger_of` admits `loc(member(X, k), q)`, a call `g(&v[1])` puts arithmetic in the trigger unless `fq_base_formals` binds the member chain's root.

## 3. What a leaf class can reuse
- **Paths** are plain `std::vector<int>`. `vir::LeafPath` is not used in `L` (comment only, 3113). The leaf list is `ElemLeaf`, from `elem_leaves_ext` 3210.
- **Receiver:** `leaf_slot(base, k, path)` 3514-3517 is exactly `loc(member(loc(block_of(base), k), j), 0)`, and the plain slot for an empty path. It fits the trigger, the marked rows, the flag row and the value, and keeps old text for an empty path.
- **Atom rows with the same receiver as trigger:** `range_perm` 6413, `range_quant` 6501, `arr_quant` 12729, `leaf_perm` 3519, `ap_slot` 27882, `rp_slot` 28016.
- **Not reusable under a binder:** `leaf_in_range`, `leaf_meets`, `range_covers_cell`, `array_place_hit`, `range_place_hit`.
- **Reusable as a pattern:** the same-leaf test of `range_row_amount` (28127-28136): `block_of(o.base) == block_of(rp.base) && o.lo <= k && k < o.hi`. It has no `parent_of`.
- **Array member of scalars:** in a contract, `first_slot_block` 18965 / `arr_block_term` 12716 give `member(X, k)`. `block_of()` does not fold it (4022-4031 folds only array globals), so a class must use them to match the atoms' trigger text.
- **Global array:** `array_global_ref` 15281-15288 is `ga_<g>` in code (bound in every method body, 37036-37044) and `loc(GB_g(), 0)` in a contract. `block_of` folds to `GB_g()`; the offset folds only through `off_of` (6468).

## 4. Where structure sites are skipped
The note in `internal/notes/m8.md` 136-142 is too broad for `contract_read`.
- `contract_read` skips only under a binder, and only two kinds of site:
  - ranges over aggregates: `if (fq_cls >= 0 && agg_t(site_pointee(s))) continue;` (16623)
  - array parts of aggregates: `if (fq_cls >= 0 && (al.element.is_struct() || is_row(al.element))) continue;` (16677)
- A structure cell atom's cells (16655-16670) and its **array parts of scalars** (16672-16695, by `in_range`) do frame a class read today. So most of F2's contract framing under `owns(*p)` and `owns(p->a)` exists.
- `apply_frame` skips more: any path or load (37837) and any aggregate pointee (37845). `owns(*p)` and `owns(p->a)` frame no application of `p->a`.
- `owns(g)` of a scalar array is a range atom (12509-12513) and passes `apply_frame`.

What would frame a leaf class:
- the `requires` / `ensures` range on the same formal, with the element's leaf at that path (an interval on the binder)
- `owns(*p)`'s cell at that path, by the existing equality `c.recv == p` (16667)
- for F3, `owns(g)` / `reads(g)`

Scalar ranges on other parameters should not be written for it.

## 5. The loop side
**Today, scalar range place:**
- 32537-32578 lowers each split conjunct. The framing asserts come from `inv_reads_` through `framing_condition` (7530, quantified at 7533-7537).
- The flag line is guarded by the framing (`frame_flag_line` 16103). The value is the `ite` chain of `inv_range_chain`.

**Today, local array:** `fq_loop_read` 16306-16325 writes the bound row, the flag row under the bound, the framing read, and `ite(in, value, dummy)`.

**Existing leaf places**
- `RangePlace` (27986-28012) has one place per leaf, built at 28307-28324.
- `ArrayPlace` (27848-27878) has `agg` and `leaf`. For `main`'s global arrays of structures: 31206-31232.
- For a local array of structures the struct comment (27866) describes the same. I did not read its construction, which is above L 31070.
- Each has:
  - marked entry rows (32140-32160)
  - two `acc` conjuncts whose trigger is the leaf receiver (32186-32187, 32237-32244)
  - flags kept, type range, and values kept only when nothing reaches the field (32214, 32267)
- The leaf rows can be written directly against these.

**The pins**

| Pin | Expects | What it needs |
|---|---|---|
| `array_struct_loop_keep_false_alarm.c` | `check` at L24 | Its header names Part F and M4.8. A single conjunct `v[0].x == 0` may do (not confirmed). |
| `range_struct_loop_keep_false_alarm.c` | `postcondition` | Its own header says a plain conjunct `p[1].y == 3` already verifies. |
| `struct_array_loop_malloc_fill_false_alarm.c` | `uninitialized` | `p->a` of a **heap** structure in an invariant. |

The third needs F2 **and** framing by non-whole heap parts, which 7418, 7582 and 7658 refuse ("only a WHOLE one", 6893). A fourth false alarm is the `must_init` loop filler over a structure range (`src/viper/selftest_cases36.inc` 2052).

## 6. Byte identity
Each of F1a, F1b, F2 and F3 can keep old text, under these conditions:
- **Ghost names:** the empty path keeps `hvq_<m>__<formal>_<state>`. The `_m<k>` spelling already exists (`path_suffix` 116, `ghost_name` 14393).
- **Map order fixes the order of the ghost functions and facts.** A tuple (root int, paths, post) keeps today's (formal, post) order for empty paths. Globals can use `kGlobalKeyBase + id`, as `site_key` does.
- **Class numbers `q<j>`** follow traversal order. Only the dedupe key may grow.
- **Framing disjuncts are the real risk.** Write leaf disjuncts only for classes with a path, and structure-site disjuncts in `apply_frame` only for a member argument. `tests/memory/range_struct_forall_beside.c` (`in_range`) already has a scalar `forall` beside structure sites; its text would change otherwise.
- **`t__N`:** bind a member argument only where one is written. `fq_base_formals` may add only roots of member arguments.
- **`off_of` in `fq_ival`:** safe for globals. In code the argument is already the local `ga_…`, and in contracts it is rejected today.

## 7. Size (`lower.cpp` only, without self-tests; my estimate)
The old table gives Part F **1,550-2,600 `src/` lines** (all files) and 500-900 of lint, with no split by file.

| Slice | `L` lines |
|---|---|
| F1-0 traps (key, name, facts (a)-(d), walkers, loud non-formal) | 150-260 |
| F1-2 contracts | 130-240 |
| F1-3 loops and checks (entry reads refused, not built) | 180-320 |
| F1-4 nested steps, local array in a `check` | 20-60 |
| F2 | 350-600 |
| F3, scalars / plus structures | 80-160 / +30-80 |
| **Sum** | **940-1,720** |

- **Larger than on 2026-12-01:** heap-array places, entry reads, argument offsets, and the second consumer `app_arg`.
- **Smaller:** F3 (atoms, `block_of` and `apply_frame` already work for a scalar global) and F1-4 (`chain_ref` takes any path).
- **F2 is the least certain.** No (root, path) → bound-local lookup exists, and a pointer the loop assigns has no bound local at all.
- The old plan's own calibration was 1.3 to 1.9 times the upper estimate.

## 8. Conflicts with item 14 and "Before Part F"
1. **Item 14's class (argument, member steps) lacks the offset.** "Before Part F" corrects it to (argument, offset, path). The ghost must be keyed by the argument's **root**, not the argument: `p` and `p + 1` share one ghost, as today.
2. **The ghost key "(root, member path, state)" is under-specified** (trap 10).
3. **Fact (c)'s condition is not enough for member roots.** The guard must also compare the member blocks (trap 3).
4. **"An interval test on the binder alone":**
   - Fine in a contract for the same formal.
   - In a loop the class base is the local copy and `rp.base` is the formal (28250). The block equality must be written, or the test restricted to a never-assigned parameter's own copy.
   - Taken strictly, it also makes two forms false alarms that scalars accept: `requires(q == p)` with the atom on `p`, and `struct P *r = p` in a loop. The bases-only form in section 3 would cover both without `parent_of`.
5. **"Two classes with two binders' rows, never one"** makes every two-leaf body multi-class. Consequences today:
   - a guard that reads memory and arithmetic over two leaves are refused (`check.cpp` 8369-8381)
   - in loops and `check`s, so is arithmetic on any leaf but the first (8382-8386)
   - a fact is instantiated only where a term of *every* leaf occurs (record 0061 item 6, listed limit)
   - reads with the same argument and offset share one slot, so these limits are not forced by the location model; whether one binder works in Silicon is not confirmed (S50 (a))
6. **"Its bound local in code" (F2)** exists only per loop, as an anonymous `t__N`, and not at all in a `check`.
7. **F3 excludes `const` global arrays.** Record 0075 item 11 keeps them M8. Item 14 says "a named global array" without that exception.
8. **Stale "Part F" texts still in the tree:** L 16522, 39959; `check.cpp` 10154, 14636; `encode.cpp` 2140, 2785, 27503; `selftest_cases37.inc` 916. My search was for the literal "Part F", so other spellings may remain.

I found nothing that makes F1a, F1b, F2 or F3 impossible.
