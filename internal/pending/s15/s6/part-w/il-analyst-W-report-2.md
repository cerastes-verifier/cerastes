# il-analyst-W, report 2 (Part W against the filed record 0078 item 10), 2026-12-29

**Outcome:** `S/part-w.diff` is final: it applies on W's current tree (beside Part E's edits; `git apply --check` 0), self-test green, format clean.
The first patch had two defects, both fail-closed (exit 3 on a program that must get `permission`); both fixed. No wrong program verified.

## Fixed (probes `S/il-analyst-W/n2/`, `n3/`; table at the end of `S/t-w.md`)
1. Guard false at the entry (`i == 0 || cerastes_owns(*c)`), object held by `reads`: the amount taken was the read fraction, so the back edge passed
   and Silicon's own hold row failed: **exit 3** (`reads_guard.c`, `reads_guard_mixed.c`; base: permission). Now the back edge of a `const` leaf also
   asks the const share (`written_checks`): permission again. Without a holding place, the first patch would have verified an "owns" held by `reads`.
2. `c == NULL || cerastes_owns(*c)` over a `const` array member, `c` null at entry: **exit 3** `not.wellformed` (the amount is `none`, the flags are
   read under the `acc`s). Now the invariant states the amounts positive (`written_array_invariants`): permission at the back edge, as the base.

## Differences from the record's text (yours to rule; nothing unsound)
a. **The const share is asked at every back edge too**, not only "at the loop's entry". Proposed words after "it asks that amount at every back edge":
   "and at least the const share (a guard that was false at the entry leaves the amount smaller)". The array arm already did this in the first patch.
b. **`owns(c->inner)`**, `inner` a `const` structure member whose type has a `const` member: takes the half (base: permission; patch: verified),
   as a contract's `owns(p->inner)` does on the base. The record's sentence "`owns(c->id)` ... names a `const` object and asks `write`" reads against it.
   I would keep it (it is the whole-object atom over `struct one`) and say so; narrowing needs the cell arm to know the atom is a `const` member.
c. `c == NULL || owns(*c)`, then moved onto a local: cells verify (`null_local.c`), a `const` array member is `permission` (as base). "Limits" line.

## S5 and N2 (advisor), all with the final binary
- S5: only the whole-object atom's leaves get `is_const`. `owns(c->id)` and `owns(c->tag)`: same outcome on base and patch (local permission, heap verified).
- N2: nested loops (3 forms), null then local, null then heap block, `break` behind `c = &b`: verified or `permission`/`check`, each wrong twin fails; no exit 3.
- N3 (not in my list, cheap): a forgetting call through an inner loop gives `postcondition`, no exit 3; a restating call by pointer verifies.

## Runs
- Three item-8 programs verified by `w-wt/build/cerastes` (the two pins' flips; block). Viper against the first patch: each `.vpr` gains two back-edge rows.
- `cerastes-vir-selftest`: 6215 lowering (+4: `const_mem_written_{guard,guard_reads,null,null_array}`), 2005 rejections, 0 problems; all 12402 base
  files byte-identical. `run_tests.py -j 1` on the 14 `const_mem_written_*.vpr`: 14 passed. `scripts/format.sh --check`: 190 files conform.
- Item 8's exact list (five `.vpr`, five maps) is in `S/t-w.md`.
- Not run: the merged tree (W + patch) was not built or tested; `run_tests.py` over `tests/`; any doc build; whole-tree regeneration.
- Trap: `w-wt/build/env.sh` points `CERASTES_VERIFY` at `S/frozen/w` (base code), so `run_tests.py` over sources in `w-wt` tests the base.
- `counsel`: no call.

## For lint-owner
New shapes, all only for `const` leaves: at the back edge `assert g ==> (perm(x.v_T) >= (write / 2))` and the `d_T` row (same text as the entry's);
for an array part an invariant `nv ==> ((aw_av.. > none) && (aw_ad.. > none))` before its two `acc`s. W's current lint refuses Part W's Viper
(82 problems in 19 files: the three item-8 programs and the new self-test files; log `S/il-analyst-W/lint.log`): the Part W rules are not written yet.

## Apply
`git -C W apply S/part-w.diff` (`lower.cpp`, `selftest.cpp` +2 lines, new `selftest_cases118.inc`; `git add -N` or add the new file at the commit).
The include line now stands after `selftest_cases114.inc` and the define call before `define_s15s4_str_cases()`, so that Part E's lines do not collide.
