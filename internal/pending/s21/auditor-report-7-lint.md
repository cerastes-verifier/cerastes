# Audit OL, S21 session 1: the lint of L1, L2 and L3

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1. Line numbers are of S/l2src/scripts/lint_viper.py.

## Verdicts
- **L1 (7e4f49eef3): PASS.**
- **L2 (1ae91979c3): PASS WITH SHOULD-FIX.** One claim about the leak row is wrong (item 1). It is a gap, not a loosening: the base accepts the same edits, and no emitted file has the shape.
- **L3 (732a1bc30e, held): PASS.** What it still waits for is the owner's word on the two listed expectation changes.

**Blocking: none.** I found no edit that the base's lint refused, that the new lint accepts, and that could hide a wrong program. No verifier run was made, so what an edit would do in Silicon is by reading.

## 1. What got looser
I linted every emitted file that differs from the base's emission or is new (288: 234 corpus, 54 self-test) with both lints. L2: 0 findings. Base: 558 findings in 87 files, all in these two families:

| Loosening | Emitted files | Can a mistake there hide a wrong program? |
|---|---|---|
| Group rows at a loop (L1) | 81 | No. They are only `assert`s, and the loop's invariant stays. An `inhale`, `assume` or `exhale` in their place is refused. |
| `abp_` shapes (a) and (b), and `held_flag_guard` (L2) | 6 (`owning_field_loop_root_array*`) | No. The tie is an invariant. A row skipped by a wrong guard is still asked by the invariant. |

The other named candidates:
- **`wea_` starting `false`:** no emitted file was refused by the base for it. A false start only drops a conjunct, so a later read loses its proof.
- **Carried cell in an `assert`'s disjunct:** new names, so nothing the base refused. 8 emitted rows use it. The row can be trivially true (a disjunct `true` is accepted), but the base accepts that too and the invariant's own read remains.
- **`held_flags` for `assert` rows:** needed. It decides 18 `assert` results and 72 invariant results. In all 18 the guard is also the guard of one of the method's loop invariants (item 3).
- **L3, subtracted snapshot:** not looser. The plain form, another share, a missing range test, `+` for `-` and another place are all refused. `none` or `write` as the snapshot is accepted, as in the base.
- **L3, `blank_ok=True`:** correct. The rule now sees a loop that it missed, and still refuses a short range or another amount.
- **Other loosening found in the diff:** `_lit_return_kind` and `ro_row_kind` know a new kind `A`. Their other callers use it only to skip the lowering's own rows. At a return the literal's form `A` is refused (tried).

## 2. Should fix
1. **L2, `_lint_closure_exemptions` (4859, skip at 4903): one slip is enough to exempt a block that the loop does not carry.** lint-owner-4's report says two slips are needed. `if pointer not in under: continue` passes any pointer that no `hdb_` clause carries. Each of these single edits of `owning_field_loop_write_element_by_name.c.c++20.vpr`, whose loop allocates, lints clean:
   - the closure's token clause dropped (line 368);
   - that clause holding `acc(..tok, write / 2)`, or `true` in place of the token (the test at 4870 does not look at the amount);
   - `t__31 := t__18` (line 552): the row then exempts this iteration's `malloc`, under the guard as emitted.

   If the lowering wrote one of these, a leak per iteration could go unreported. The base accepts all of them (s9.md lines 198 and 545, the older form of the gap).

   *Fix:* require each exemption without a `kt_` amount to name a pointer whose token some clause of that loop holds whole, under the same guard. I measured that rule with S/auditor-OL/strict.py over all 2468 emitted files with an exemption: 844 terms bound, 353 `kt_` terms (left to `carried_binding_problem`), **0 exceptions**. It refuses all three edits, the "known gap" of two slips, and the older gap at back edges. The smallest version is a finding when the guard names a `hdb_` ghost and the pointer is not in `under`, plus the amount check. It leaves the two-slip gap open.
2. **Missing mutants for item 1.** The `hd-exemption-*` classes change only the guard. Add: token clause dropped, token clause at a part, exemption pointer replaced.

## 3. Small tightenings (optional)
3. `held_flag_guard` (4278): for a row that is no clause, also ask that its guard is the guard of an invariant of its loop. All 18 emitted cases have a guard that some loop invariant of the method has. This closes the weakness its author names.
4. `_carried_read` (4461) reads only the start of the "then" branch. `(lob && ..) ? A.f : v_v__0` and another pointer field in `A.f` are accepted, though the comment above the rule says `: null`. Emitted: 8090 reads end in `null`, 4 (`d_ptr_int`) in `false`.
5. `gl-run-planted` makes no mutant on any of the 81 emitted files with loop rows. It makes 2 on the fixture.

## 4. Mutant classes
Run on 10 emitted files with L2: every other new class (`gl-`, `cg-`, `ff-`, `hd-`, `nu-`, `ab-`, `hf-`) makes mutants, with 0 survivors. All are refused by their own rule except `gl-category` (30), which the older map rule of record 0075 refuses, as intended. L3 on 4 files: `gj-` 26 and `held-` 68 mutants, 0 survivors. `held-order-swapped` makes none there, because each loop has one group.

## 5. Fixtures
- `snap_mb_range_lit_consume` (.vpr and .map) equals S/p4/st byte for byte.
- `CARRIED_VPR`, `CLOSURE_VPR`, `HELD_FLAG_VPR` are hand-written miniatures. Every kind of ghost line in them occurs in emitted files (a coarse check: keyword and ghost names, not the whole text).
- `snap_mb_beside_heap_ro` (L3) is no whole re-emission, as its report says. Not checked against an emission.

## 6. Existing assertions
- **L1, L2:** no line of the two test files is removed or changed. The one changed fixture is the listed one; its two `// expect:` lines move from L170/L171 to L188/L189 with the same errors.
- **L3:** exactly the listed changes: `NEW_FORM`, `COUNTS` (178 to 212, sums checked), `snap_mb_beside_heap_ro`, and helpers of this session's own `HeldGroupLoopRowTests`.
- No `expect:` line of an existing file under `tests/` changes between the base and L3.

## 7. Edits tried
Each on a copy of an emitted file, linted with its adjusted map by both lints.

| Edit | Result |
|---|---|
| Group row, run or both runs dropped; share `/ 4` or `wildcard`; `false ==>`; inside `if (false)` | refused, record 0087 item 5 or the group's row rule |
| Group rows as `inhale` (also with a tag), `assume`, `exhale`; an `inhale` before the `while` or after the loop | refused |
| Group row: category `internal`, map entry gone; loop form at a return, return form at a loop | refused |
| Group's invariants and rows all dropped | accepted, base too; the loop then has no share |
| Entry rows after a `goto` | accepted; the invariant remains |
| Leak row: guard without `hdb_`, `true`, the parent's guard, `hdb_` or `lob_` alone, second assignment of the temporary | refused, exemption binding |
| Leak row: extra `!hdb`, `nul`, `lob` term; row `true`; row under `if (hdb)`; other message or no map entry | refused, older leak-row rules |
| **Leak row: token clause dropped or partial; pointer replaced** | **accepted, base too (item 1)** |
| Leak row: pointer and guard both respelled with raw loads | accepted, base too (the known gap) |
| Leak row dropped | refused where the body allocates; else accepted, base too (s9.md line 192) |
| `hdb_`, `nul_` reassigned in the body or after the loop, constant, inhaled, assumed; `nul_` clause dropped | refused, record 0087 item 2 |
| `hdb_` asks only for the token, or lacks a separation | accepted; entry rows and invariants still ask (documented) |
| `lob_`, `lpb_` assigned elsewhere, constant, end pair early or dropped, a conjunct dropped, weakened, inhaled or assumed | refused, record 0087 item 2 |
| Carried read: other cell, no address test, `!lob` | refused |
| Carried read: other field, other "else" value | accepted, base too (item 4) |
| `abp_`: other pointer, weaker or no guard, no retake, no tie, second retake, after the loop, `inhale` | refused, `abp_` rule |
| `abp_` entry assignment dropped | accepted; the tie fails at the entry |
| Row guard with the flag of another member, or negated | refused |
| Row guard with `&& false`, or without the flag | accepted; the invariant is proved as written |
| Fill flag set in the body, after its take, after the loop; clause dropped; other cell; `inhale`, `assume` | refused, record 0087 item 3 |
| Fill flag `true` for `false`; clause under `!wef` or `false`; its body row dropped | accepted; proved or lost, never assumed (documented) |
| L3: joined row dropped, doubled, cut, `||`, other share, `inhale`, `assume`, after `l_end` | refused, joined-row rule |
| L3: heap snapshot slips listed in section 1 | refused, except `none` and `write` |

## 8. For internal/notes/s9.md
- Item 1, if it is not fixed now; the measured rule also closes the back-edge half of the notes at lines 198 and 545.
- Items 3 to 5.
- 16 methods have a callee judged only "may" and no rows at their loops, against 81 "surely" with rows and 456 with no keeping callee. Rows missing there would not be seen. The invariant remains (exit 3).

## 9. Reproduced and not run
- **Reproduced:** L2 clean on 1205 files (all with a ghost, a fill flag or loop rows, plus a sample). L3 clean on the 5 and 9 changed self-test files of g7a and g7b, and on the 605 files of the g6b regeneration that hold a group in a loop. New test classes, one at a time: L2 10 classes, L3 8 classes, all OK.
- **Not run:** the two whole suites, any verifier run, the whole corpus with L2 or L3, any corpus emitted by g7a or g7b (only their self-test output was read), and the lint-owners' other class runs.
