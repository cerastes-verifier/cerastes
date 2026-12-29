# The planning of S15's session 6: the cold read (counsel, Opus, 2026-12-29)

Read of the plan's first text against `main` = `647a0f9f3f`, before the owner's approval. It read the code and ran nothing
(plan mode). Its report, as handed back; `lower.cpp` is `src/vir/lower.cpp`. **What the plan did with each finding stands
at the end.**

**Verdict: proceed after the changes.** Three blocking findings; each is fixed by editing the plan's text.

## BLOCKING

**B1. §1 and §7 forbid edits in `loop()`, but Part E cannot be built without them.**
- `loop()` runs from `lower.cpp` 34530 to about 37000. The builders of its array places are inside it: 34814 (local array
  of structures), 34919 and 34961 (member arrays, `ap.is_const = al.is_const`), 35010 (global array).
- None of them copies the element leaf's own flag. `ap_perm` (31452) therefore reads "not const" and asks `write`. Every
  loop that carries such an array would then report a false `permission` at its start.
- The value row of an array place (36036, `!ap.reach` only) is also in `loop()`, and so is that of a range place (36080,
  `!rp.reach || !rp.owns`).
- Fix: add these sites to §1 for il-analyst-L, and narrow the stop to `loop_range_least`, `least_statement` and the rest
  of `loop()`.

**B2. Most of Part W's array scope does not exist for any element type, and 1554 guards nothing.**
- `owns_range` in an invariant is refused for every type: `encode.cpp` 35515 to 35522, `check.cpp` 11474 to 11480. It is
  pinned by `range_reject_range_in_invariant.c` and `range_struct_reject_later.c` L58, and is M8 by record 0065 items 1
  and 14.
- An element atom in an invariant goes through `invariant_atom`, which refuses any place that is not `*P` or a member.
- A whole-object `owns` over a structure that holds an array of structures is refused at `encode.cpp` 37178 to 37187 and
  `check.cpp` 11647 to 11664 (record 0064 item 15, question 348).
- As written, §2 row W, §3's "Loops" bullets and the test "`owns_range` in an invariant" would add new semantics and
  change existing `expect:` lines.
- Fix: cut Part W to `owns(*c)`, including its `const` array members of scalars (`WArr`).

**B3. 1552's rule, put in the functions the plan names, would never run for a range atom.**
- `reject_unchecked_const_reads` returns at `encode.cpp` 16824 when `atoms.held` is empty, before it calls
  `reject_unrestated_const_leaves` (16853). Only whole-object atoms fill `held`.
- `whole_const_atom` (16325) wants kind `Owns` and a structure pointee. A range, an element atom and a global's
  whole-array atom are all `OwnsRange` (`make_range_atom`; `Builder::global_atom` in `vir.cpp`). For the global, the
  pointee is the array type.
- Worse, `const_atoms_of` files these atoms under `safe`, which licenses reads of the `const` leaf.
- The checker's copy has the same two tests (`check.cpp` 5909 and 6051). If both copies are left keyed this way, the 1552
  program verifies.
- Fix: test `has_const_leaf(pointee)` for `Owns` and `OwnsRange`, ahead of the early return and in both copies. The
  plan's `is_const_owns` does not exist; the function is `whole_const_atom`.

## SHOULD-FIX

1. **The main call site is missing from §1.** For `owns_range` over structures, the marked rows come from the
   `owned_first` branch at `lower.cpp` 23357 to 23361, with amount `E()` (`write`). The site near 24142 is skipped for
   them (24219). If this is missed it fails closed.
2. **`unsaid_const_fields` (13802) is missing from §1.** It skips `OwnsRange` atoms, and array members whose element has
   the `const` leaf. A loop over a frozen `struct item a` that calls `g(&a, 1)` with `owns_range` would keep `a.id`'s
   value although the callee does not restate it. The invariant then fails as `internal` (exit 3) on a correct program.
3. **A global's net is missing from §1.** `global_rule` (`check.cpp` 3491) refuses a non-`const` global that holds such an
   array. If it stays, Part E's global form ends in an internal error.
4. **A frequent program loses its values.** An array place keeps values only when nothing in the loop writes the field.
   A loop that writes `a[i].count` therefore forgets every `a[k].id`, since both are `int`. A local structure keeps it
   (`kv < write`, about 35905). Either add that row for `const` leaves at the half and not `unsaid`, or put the limit on
   the page.
5. **§3 names a form that does not exist.** `owns(p[i].id)` is refused (`place_through_element`, `encode.cpp` about
   35325). Drop the sentence.
6. **The plan predates the owner's rule of 2026-12-29** (`main` = `ff9789120b`; `plan.md` 538): sessions stop by context,
   never by hours, and one full check covers a batch of sessions.
7. **The walking-pointer test needs a baseline first.** `written_notauto_v` (34206) looks only at `places`, never at
   array or range places. So `c = &a[i]` with `owns(*c)` may claim the cells twice. No existing test of it was found,
   even without `const`. T-W should try the version without `const` on the base; if that fails, the form is not Part W's.

## NOTE

- **1556 has no soundness content.** A range atom's `__wf` returns only its shape line, so no "differ" fact is taken. The
  caller's rows are asserted (23579 and the leaf rows above it). The worst case is a false alarm.
- **An implicit range atom bypasses `make_range_atom`:** the counted `owning` parameter (`encode.cpp` 11077). It is in
  `contract_atoms`, so B3's fix covers it, but T-F needs a test.
- **Sites checked that need nothing:** `array_copy_stmt` handles scalar members only (the source is read at what is held,
  the target asked at `write`); `least_statement` and `loop_range_least` work per leaf; the frames of quantified reads
  state no amount.
- **Not re-checked:** `gp_lend`, `own_cell_perm` and the heap rows; for those the read relies on table T-M.
- **Plan claims confirmed:** marked range rows are `assert forall .. acc(.., amount)`, so a heap owner's `write` passes
  (6829, 6872). `has_new_pointer_cells` does answer false for such an array (24703).

**Pins, expected outcomes (by reading):**

| Pin | Expected |
|---|---|
| `_local`, `_member`, `_owns_range`, `_reads_range`, `_heap` | `verified` |
| `_global` | `permission` at L19: `f` has no contract and holds nothing of `g`; deleted by the flip rule |
| `const_mem_loop_owns_local`, `_param` | `verified`, but exit 3 if the `hold` row is missed |

No reason for a time limit in any of the eight.

## Recommendations

**1555 (what a loop's written `owns` takes).** Build the snapshot, not the fixed half; it is sound, because every row is
checked by Silicon. A wrong row costs an exit 3, not a wrong "verified".
- **Rows that assume `write`:** the `hold` row in `written_rows` (34404, `kv == write`) must become "at least the half"
  for a `const` leaf. The entry check in `written_checks` (`== write`) must become `>=`.
- **Rows that are already right:** the value row (`av < write`), given that `unsaid` clears the snapshot, and the
  back-edge row (`>= av`).
- **Array members:** `WArr` has no ghost amount and no flag. Take `perm` of the first slot, then the marked row at that
  amount, as `HeapArr` does.
- **T-W must try:** the atom on an automatic place, and a pointer that moves between two objects; entry at `write` with a
  back edge at the half (expect `permission`); two `owns` atoms over an all-`const` type; a `const` array member, and a
  call that takes the half without restating it.

**1554 (a guard for loop clauses between the two commits).** Drop it: every array form is refused in a loop clause
today, by rules Part E does not touch. If a guard is still wanted, `cx_.loop_clause` is known in the encoder; in the
checker, `const_member_function_rules` walks `loop_atoms` apart from `contract_atoms` (6151 to 6170), so a flag argument
is enough. `owns(*c)` with `c = &a[i]` does reach `written_atoms` once the `array_vtype` gate goes. Until Commit 11 it
asks `write` of the `const` leaf, so it fails closed as `permission` and needs no refusal in Commit 10.

## What the plan did with it (the planner)

- B1: §1 names the builders and the two value rows inside `loop()`; the stop is on `loop_range_least`, `least_statement`
  and the rest of `loop()`.
- B2: Part W is `cerastes_owns(*c)` alone, with its `const` array members of scalars (question 1554); the loop clauses
  over arrays are in "Not built".
- B3: §1 and §3 key 1552's rule by the pointee's type for `Owns` and `OwnsRange` alike, ahead of the early return, in both
  copies, and say that such an atom licenses no read.
- Should-fix 1 to 3, 5, 7 and the counted `owning` parameter: in §1, §3 and Step 0's tables. Should-fix 4: the value row
  is built if table T-R's text holds, else the limit goes on the page (§3, "Loops, automatic places"). 6: the plan
  follows `ff9789120b`.
