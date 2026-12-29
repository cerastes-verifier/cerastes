# Crashes, internal errors and costs around calls and aggregates (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

Nothing was run: "fixes" below means inferred from reading. L = `W/src/vir/lower.cpp`, E = `W/src/backend/encode.cpp`, T = `W/scripts/lint_viper.py`. No entry looks fixed at HEAD. Only the notes' line numbers have moved.

| Entry | Evidence; program | Site | Cause | Cheapest correct outcome | Existing Viper | Lint | Size |
|---|---|---|---|---|---|---|---|
| **N2** | OK. `blk2(rp, ap, n, &ret)` with `owns_range(rp,n)` | `call_atoms` L:22803-24573; amount L:24088-24127; ranges get no split, L:23746-23749 | Lent amount not capped by the caller's own share | Fix: cap with the caller's `amt_j` | Range lends of a caller's parameter; count unknown | `_range_amount_inner` T:3503 takes only the bare liveness for `owns_range` | M |
| **N3** | OK. `g=get(); h=get(); give(g);` | L:24175-24228; `given_result_splits` L:28998-29077 never compares two results | As N2, for results | Fix: cap with the result's returned amount | Only callers holding two or more given results, if so gated | `_min_leaves` T:3389 refuses `Perm` locals | M |
| **E3, F14** | OK. `r=obj_new(); t=obj_new(); obj_delete(r); obj_delete(t);` / `p=get(); *p=3; put(p);` beside `owns(n)` | As N3; `less_kept_statics` L:16913 covers `static` locals only | As N3 | With N3 | As N3 | As N3 | with N3 |
| **C5** | Report OK. `push(&head, i)` ten times | L:24227-24228 (was 20185), still inline unless the call has array parts | Silicon's permission terms grow about 4 times per call | Fix: always `bind` | Every lending call: 2,618 of 16,082 (the report's count) | See (c) | S code, M landing |
| **C5 by value** | Same report. `head = push(head, i)` | `result_splits` L:29118-29124, called at L:25036 | Two paths per call | Narrow the split, after a corpus run | 816 of 16,082 (the report's count) | not read | M |
| **Q1528** | Notes only, no saved file found. `struct S s; f(&s);` with `reads(*p)` | `min_perm` L:408-411; chain L:24180-24220 | See below | Fix: bind each minimum | See below | See below | S code, M lint |
| **E2** | No file found (`sx_big4095.c` is named in `internal/pending/m4.5e1e2d/recovered/auditor-report-S5-handback.md`). 63 members of a 65-`int` structure, by value | See below | Stack exhaustion | Diagnostic | None | None | S |
| **C3** | No file found. Eight escaped `static` locals and a bodiless function | `add_static_local_atoms` E:28105-28258; edges E:42934-42948, E:43384 | One atom per static on every bodiless function and caller; pair sums are quadratic | Drop sum terms between two different globals | Calls with two or more global atoms | not read | S |
| **C4** | OK. `i01_owning_both_correct.c`, `four_outputs_no_verdict.c` | As C3 | Cannot tell without running | Measure after C3 and C5 | unknown | unknown | L |
| **Q1982** | OK. `struct W v[2]`, 16 stores | `cell_write` L:21249, row at L:21360 | Undiagnosed; inferred: eight quantified chunks share `v_int` | Diagnose first; the owner's option (c), refusal, breaks verified programs | unknown | unknown | L |
| **Q1922** | OK. `call_struct3_keep_*`, `call_struct2_cell_*` | L:24097-24127; `least_statement` L:14541 | Partly Q1528's chain, over `lm__N` names | Re-time after Q1528 | with Q1528 | with Q1528 | S, else L |

**Task 2: two mechanisms on one line of code.**
- **N2, N3, E3 (and F14, inferred)** share one. `perm(lvloc(..).lv)` sums every chunk that may alias, so the amount can exceed the one chunk Silicon draws from.
  - The spikes fit this. `m4g` verifies because `n > 0` makes the caller's `amt_j` cap apply. `m9` lacks `n > 0`, so its empty branch is uncapped. `m4e` and `m4f` lend an `owns_range`, which is never capped.
- **C5** is a different problem: term size.

(a) Naming changes one line in `call_atoms`. It adds one `Perm` assignment per cell site, and the amount rows and the call argument then print the name.

(b) Naming cures none of N2, N3 or E3. They need `min(perm(..), own share)`:
- **N2:** the share is `amt_j`, with the parameter found by `formal_param_of_place` (L:17072).
- **N3 and E3:** the share is the output temporary made at L:25052-25055. Nothing records it today, so a map from pointer local to temporary is needed.
- **Fallback:** a reassigned pointer has no single initializer. It needs a case split like step 3c (L:24000-24058), at the cost of extra paths.
- Lending less is fail closed. Try it on hand-edited Viper first.

(c) Two lint rules read these rows:
- **`lint_perm_locals`** (T:3960, through `perm_value_ok` T:3608). By reading, it already accepts `perm(lvloc(block_of(v)).lv) / N` for a plain variable `v`, and refuses other roots.
- **`_row_before`** (T:10433), used by `lint_place_rows` (T:10609) and `lint_instance_lists` (T:10770). It stops at any assignment that is not a place or list snapshot.

Nine `src/viper/selftest_cases*.inc` files hold 53 lines with `lvloc(`, and none prints a lent quotient. However, 360 files in `scripts/testdata` and 387 in `tests/viper-smoke/memory` do, so the lint should accept both forms.

**Q1528**
- `min_perm(a,b)` is `a < b ? a : b`. L:24186 applies it twice per cell, so the text grows about 4 times per member. L:24106 (ranges) and L:24205 (array parts) do the same.
- **Change:** bind each minimum when the site has two or more leaves. Scalar lends then keep their text.
- **Affected:** calls that lend a whole structure by `reads`, or a `reads_range` over structures. A rough grep finds 258 test files with `reads(*p)` over a structure pointer, an upper bound. The 958 with only `owns(*p)` are unaffected, because the chain is built for `reads` only.
- **Lint:** `_min_leaves`, `_site_amount_inner` (T:3412), `_struct_range_minimum_ok` (T:3485) and `perm_value_ok` must accept a once-assigned minimum local.
- **Fallback:** a balanced tree of minima needs no new lint shape by reading, but its text is quadratic.

**E2**
- `collect_cells` (`W/src/vir/vir.cpp:338`) recurses by type depth, not by cell, so it is not the cause. A recursive walk of a long conjunction is likely (inferred).
- The diagnostic belongs in `signature_vtype` (E:784, beside the limit at E:832) and `reject_array_value` (E:45295).
- The record gives no N; the only number in the code is the 4,096 cut (`W/src/vir/vir.h:377`). The audit saw no crash at 3,000 cells within 25 s, but no finish either. I suggest 1,024.

**C3 and Q1982**
- The split loop already skips pairs of globals (L:23750), but the sum row at L:24516-24528 does not. Block functions are `unique`, so those terms are always `none`.
- The nested `? 1 : 0` is printed by `BoolToInt` (L:21727-21731). It cannot explain Q1982, because `w8_writes_only.c` has no `&&` and still gets no answer.

**Task 6**
- None of these sits in `loop()` (L:34696-37178). `loop_range_least` (L:31980) calls `min_perm` once, without a chain, and needs no change.
- N2, N3, E3, F14, C5, Q1528, Q1922 and C3's sums are in the call lowering. Q1982 is in the store lowering. E2 and C3's atoms are in the encoder. None is in returns or `program_start`.
- S15's live diff of `lower.cpp` touches nothing between L:18436 and L:33922, so the call work does not collide with it.
- N2, N3, C5 and Q1528 all edit L:24060-24228 and the same lint functions, so give them one owner and one regeneration.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/vir.h
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/internal/pending/m4.7/s8/il-analyst-2-report-1.md
