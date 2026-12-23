# Survey: Viper lint, tools and self-test for S12 (landing blocks)

Main checkout at 849b4b64. `LV` = `/home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py`. `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees`.
Nothing was run except my own read-only text scans; those results are tagged [scan].

**Bottom line**
- No general rule restricts label names. The lint accepts `l_ret__<k>` today in every file without a `read-only-global` tag, so a landing block would be an unread region.
- Four existing rules falsely refuse the new text: the literal-block, read-only, aggregate scope-exit and loop-local-variable rules.
- The 13,086-program regeneration exercises none of the first three, so a green regeneration would not show the breakage. The VIR self-test exercises only the literal rule.
- S12 needs one new G rule plus five or six small edits.

**Corpus facts** [scan of `W/m5b/build/m5b/s1b/diff/base-vpr`]
- 113 files, 113 methods, 113 in-loop returns, never two in one method. 105 are at loop depth 1 and 8 at depth 2.
- 99 methods end `goto l_end / assert false / label l_end`. The other 14 are void and fall through.
- Between the value rows and `goto l_end` I saw only `assert`, `if` blocks (ending rows, folds on demand), `exhale`, `fold` and snapshots. No store appeared. (For void returns the scan starts at the block's opening, so it also caught one user call.)
- No `var` is declared inside a body, so moving rows creates no scoping problem.
- Methods with an in-loop return that also hold a literal, a read-only tag or an aggregate array allocation: 0, 0, 0.

---

## 1. `lint_viper.py`

### (a) How a body is read
There is no statement AST. Each rule scans lines or tokens itself.

| Reader | Site | Reads |
|---|---|---|
| `viper_loops` | LV:15150-15183 | loops by line: head, one clause per line, `{` alone, close [read] |
| `while_loops` | LV:3448 | the same by tokens [read] |
| `method_blocks` | LV:7509-7521 | line to enclosing `{` [read] |
| `enclosing_conditions` | LV:14969-14983 | the `if (C)` conditions around a line [read] |
| `block_nesting` | LV:22897-22919 | brace stack for labels and gotos [read] |
| `skip_block`, `_enclosing_loop_start`, `loop_clause_scopes` | LV:7566, 3958, 14577 | block end; innermost loop; entry and back-edge runs [read] |

`END_LABEL_RE` and `GOTO_END_RE` are at LV:9892-9893 [read].

### (b) Rules on label names and `goto` targets
- **`lint_jumps`, LV:22774-22814.** No name rule. It checks forward only, no `invariant` on a label, no duplicate label, and no jump into a block. An undefined target is skipped (22789-22790). `goto l_ret__k` to a later top-level label passes. **No change needed.** [read]
- **`RO_GOTO_TARGET_RE`, LV:20793, used in `ro_body` at 21203-21210.** This is the only name allow-list, and it applies only to files with a read-only tag. It refuses `goto l_ret__1`. Change: add `|l_ret__[0-9]+`, and the message at 21208. Its "label stands once" check then covers the new label. [read]
- **`viper_loops`, LV:15181.** Takes the label directly above a `while` as the loop's own. A landing label is never there. Unaffected. [read]

### (c), (d) Rules that depend on position

| Rule | Lines | Effect of the new text |
|---|---|---|
| `return_tail_reaches_end` | 8031-8046 | Accepts only `goto l_end`. A fold left in the loop before `goto l_ret__k` is refused, which is right. **The in-loop exception becomes dead code: remove it** [read] |
| `loop_has_fold` | 7578-7597 | Uses that exception at 7590. With the folds moved out, the loop stays ordinary [read] |
| `lint_list_loops` | 8064-8150 | Exception at 8122. Only judges folds inside a loop (`inner is not None`), so **landing folds are not judged here** [read] |
| `lint_null_fold_runs` | 6638-6671 | Exception at 6661. Clean outside a loop [read] |
| `body_local_of` | 8049-8061 | **False refusal.** Any mention of `v` outside the loop's braces makes it no longer the loop's own. A landing row naming a loop-declared node variable then refuses that loop's folds [read] |
| `lint_list_blocks`, `lint_list_separation` | 6413, 6599 | Local shape only. Clean [read] |
| `snapshot_tail_end`, `list_snapshots`, `lint_list_snapshots` | 5669, 5695, 6677 | Forward walk to the first `goto l_end`. Each landing ends in its own, so clean [read] |
| `lint_leak_row_placement` | 7249-7305 | Needs one `label l_end` at top level with only leak rows after it. Clean [read] |
| `lint_leak_row_presence` | 7311-7380 | Same. Clean [read] |
| `lint_loop_row_presence`, `lint_predicate_loops` | 7408, 7778 | Read a loop's own block and closing run. Clean [read] |
| `lint_exemption_ghosts` | 4452 | Handles `exm_<n>` (static owners), not `exm_L..`. Unaffected [read] |
| **`lint_scope_exits`** | 9924-10059, walk at 10036-10059 | **False refusal; see (e)** [read] |
| **`_lit_return_rows`** | 20520-20564 | **False refusal; see (e)** [read] |
| **`ro_body` return rows** | 21237-21245, 21262-21275 | **False refusal; see (e)** [read] |
| `ro_label_is_last_at_top` | 21180-21192 | Reads only what follows `l_end`. Clean [read] |
| `bound_row_guard_problem` | 15095-15108 | Refuses a row over a local bound under `if (G)` when the row leaves that `if`. Possible for a structure with an array member declared in a branch of the loop [inferred]. No corpus tail uses a temporary that lives only in the loop [scan] |
| `_loop_of_line`, `lint_cell_place_chains` | 15655, 15667 | A chain with a cell-place arm in no loop is refused (15761-15764). The fall-through's copy already stands outside loops, so landing copies should be clean [inferred] |
| `lint_flags`, `lint_offset_loops`, `lint_perm_locals` | 22833, 12724, 3720 | Neighbour, text or loop-body rules. Unaffected [inferred] |

General argument: contract rows already stand outside every loop in the fall-through copy and are clean there. Only rows about scopes opened **inside** the loop (exhales, lifetime rows, owner-drop rows) are new at top level [inferred].

### (e) What the lint does today with the candidate text
**Plain scalar, list and heap programs:** no refusal found, because no rule reads the label.

**Refused:**
1. **Read-only files:** every `goto l_ret__k` (LV:21207).
2. **Literal holders, value-returning.** The body becomes `goto l_end / assert false / goto l_end / label l_ret__1 ...`.
   - The added `goto l_end` has no rows before it, so 20555-20557 refuses it.
   - `label l_end` now follows `goto l_end` instead of `assert false`, so 20562-20564 refuses it.
   - `lit_loop_return` in the self-test has exactly this shape.
3. **Read-only holders:** the same two refusals at 21263-21265 and 21272-21275.
4. **Aggregate arrays:** `have` is reset after each `goto l_end` (10058).
   - The goto after `assert false` is refused (10054).
   - The end label is refused because the line above it is no longer `assert false` (10052).
   - A landing block for a return where the array is out of scope is refused.
5. **Loop-local node variables:** through `body_local_of`, as above.

**Design choice that removes half of this:** after a value-returning body's `assert false`, do not emit the extra `goto l_end`. Then only the "line above `l_end`" checks need changing. Whether Silicon continues past a *failing* `assert false` (a missing-return test) into the first landing block must be checked by the Silicon survey; I did not verify it.

### Smallest changes
1. **New G rule `lint_return_landings`** (about 80-110 lines, called beside `lint_jumps` at LV:22567):
   - `l_ret__` labels are numbered 1..n, each with exactly one `goto`, in the same order.
   - Each such `goto` stands inside at least one `while`. No `goto l_end` stands inside a `while`. The emitter has one site that writes `goto l_end` (`lower.cpp:22813`) [read].
   - All landing labels stand at the top level, in one region that ends at `label l_end`.
   - The line before the region is a `goto l_end`, or `assert false` if the design above is taken.
   - Each block ends with its own `goto l_end`.
   - A block holds only `assert`, `exhale`, ending rows, fold-on-demand blocks with their null folds, and leaf snapshots. It holds no `while`, call, store, `var`, `inhale`, `unfold` or other label.
   - All map entries of one block share one C position. The rows I read in `ret()` use `s.loc` (`lower.cpp:22743-22815`); confirm for all of `scope_end` and `postconditions` [inferred].
2. **`RO_GOTO_TARGET_RE`:** 1-2 lines.
3. **`_lit_return_rows` and `ro_body`:** accept `label l_end` after a valid landing region, and apply the `assert false` exemption at the region's start. About 8-12 lines each, with a shared helper.
4. **`lint_scope_exits`:** judge each landing by its own `goto l_ret__k`. If the array is in scope at the goto, the landing must hold its exit; if not, it must hold none. About 25-35 lines.
5. **`body_local_of`:** also allow mentions in the landing blocks whose `goto` stands in that loop. About 6-10 lines.
6. **Remove the return-tail exception** at 7590, 8122 and 6661, and the docstring text at 265-271 and 8073-8075. About -15 lines.

---

## 2. Other tools

| Tool | Affected | Site |
|---|---|---|
| `viper_mutate.py` | No. Classes (line 87) are keyed on row text and map entries, not on region or `goto`. `exhale-dropped` takes every `exhale` in the method (332-348). Moved rows stay reachable [read] | Survivor results may change; that is information |
| `vprdiff.py` | Tool no; it needs an allow-list for the 113 entries (`--allow`, exit 1 otherwise) [read] | `vprdiff.py` `main` |
| `regen_vpr.py`, `rejections.py` | No `goto` or label text in either [read, by grep] | - |
| `run_tests.py` | No. `compare_errors` (1238-1287) matches by category and line, regardless of order. Hand-written `.vpr` tests use Viper lines and are not regenerated [read] | - |
| `.vpr.map` writer | No. One entry per printed line, keyed by the line counter; no assumption about C-line order or loops (`src/viper/emit.cpp:192-219`, `posmap.cpp:22-46`) [read] | - |
| Driver `map_errors` | No. Looks up by (Viper line, id), then **sorts by C position and removes identical messages** (`src/driver/report.cpp:115-226`) [read] | - |
| `test_viper_tokens.py` | No. Works on token kinds; `goto` and `label` are already used [inferred] | - |
| `lint_mutate.py` | Partly. `ro-label-*` match only `"  goto l_end"` at two-space indent (1467-1468), so in-loop returns are missed today and landing ones would be found [read] | Add landing classes |

---

## 3. VIR self-test

**Cases with an in-loop return: 37 of 5,067** [scan of the emitted set in `W/m4.7/build/m4.7/s5/m1/st`]. All appear to come from files also on main; two (`fql_*_vacuity`) have generated names.

| File | Cases |
|---|---|
| `selftest_cases2.inc` | 3 |
| `selftest_cases9.inc` | 8 |
| `selftest_cases17.inc` | 2 |
| `selftest_cases22.inc` | 1 |
| `selftest_cases25.inc` | 1 |
| `selftest_cases29.inc` | 2 |
| `selftest_cases30.inc` | 7 |
| `selftest_cases32.inc` | 4, including the two generated |
| `selftest_cases36.inc` | 2 |
| `selftest_cases43.inc` | 3 |
| `selftest_cases68.inc` | 1 (`lit_loop_return`) |
| `selftest_cases79.inc` | 1 (`s16c_t_return_in_loop`) |

(The table sums to 35 because two further emitted cases were not matched to a file by my name lookup; treat the per-file numbers as a lower bound.)

- **Text pins:** no self-test file names `l_end` or `goto l_end` [read, by grep]. None of the 37 cases appears to use `text_checks` [inferred from a name scan and a look at the two candidates].
- **Order pins:** `only_hit` selects by Viper line order among checks of one C line (`selftest.cpp:1794-1822`). `mem_loop_return_owns_consumed` uses it on the return rows. It stays valid if the rows keep their relative order [inferred].
- **Floors:** `VIR_CASES_MIN=4890` (`check.sh:164`, compared at 170). `VIR_CASES_FLOOR = 2448` (`test_run_tests.py:4292`) only bounds the pin from below. `--expect-passed` then requires exactly the stated count. All three branches have the same values [read].
- **File numbers:** main 79, `m5b` 79, `m4.7` 82 committed and **83 uncommitted in its worktree**. S12 should take **84 or higher**; agree the number with M4.7 [read].

Planner note: there is no local `s16` branch. S16's work is in main (`selftest_cases79.inc` came from `c820ad4f`).

---

## 4. `check.sh` stages and goldens

- **Harness self-test (line 126 on):** the fixture tests below.
- **Tests and `viper lint`:** changed programs re-verify; `lint_viper.py` reads `build/vpr`.
- **VIR self-test (from line 158):** the 37 cases through Silicon and the lint. `lit_loop_return` fails here unless change 3 lands with the emitter.
- **Token table:** no change expected.
- **Docs:** no doc page holds `l_end` text. `leave_block.c` is a doc example whose Viper changes.
- **`viper_mutate.py`:** not run as a `check.sh` stage; only its own test is.
- **Goldens:** none under `tests/` holds emitted Viper with an in-loop `goto l_end` [scan, 9,685 non-`.vpr` files].
- **`tests/viper-smoke/memory`:** 23 hand-written files have the old shape. They are inputs, not outputs, so leave them.
- **Lint fixtures copied from the emitter, to refresh:** `scripts/testdata/predicates/list_return_in_loop.vpr` and `scripts/testdata/part_c/e2c3b3_loop_search_ok.vpr`.
- **Tests that pin the old shape:** `test_lint_viper.py:25577` and `:25590`; also `:19741` and `test_lint_mutate.py:592` through the second fixture.
- **Text to amend:** `internal/encoding.md:370-372`, `:1541`, `:2400`.

---

## 5. Traps

1. **Unread region (most serious).** Without the new rule, a landing block may hold a store, a call, a `while` or an `unfold`, and no rule would object to its *place*. Existing per-line rules still read the text.
2. **Swapped or dead landings.** `goto l_ret__2` where `l_ret__1` is meant, or a label nobody jumps to, passes `lint_jumps`. Rows on a dead label are never checked by Silicon. The one-to-one, in-order rule closes this.
3. **Undefined target is skipped** (LV:22789-22790). The lint is silent and leaves it to Silicon.
4. **`lint_scope_exits` can silently accept a missing exit.** If the goto after `assert false` is simply exempted without resetting `have`, an earlier block-end exit satisfies a landing whose own exhales were dropped. The per-return judgement prevents it.
5. **Presence satisfied by another return's rows.** `lint_list_snapshots` asks for at least one assignment per method (LV:6704-6706), not one per return. This gap exists today; Silicon should then fail the leak row.
6. **Folds in a landing are not judged for whose variable they fold** (`lint_list_loops`, `inner is None`). Today's in-loop tail is equally exempt, so nothing is lost, but the new rule should limit them to fold-on-demand blocks.
7. **Leaving the old exception in place** would let the emitter regress to in-loop end rows with a clean lint. Remove it and refuse `goto l_end` inside a `while`.
8. **A green regeneration proves little here.** It has no literal, read-only or aggregate-array method with an in-loop return, and no method with two in-loop returns. S12 must add those cases itself.
9. **Dropped lifetime rows stay invisible to the lint** except for aggregates, literals and read-only blocks. `viper_mutate.py` remains the check for the rest [inferred].

---

## Files and functions a lint-owner must touch

| File | What | Lines (estimate) |
|---|---|---|
| `scripts/lint_viper.py` | new `lint_return_landings` and its call | 80-110 |
| | `lint_scope_exits` | 25-35 |
| | `_lit_return_rows`, `ro_body`, `RO_GOTO_TARGET_RE`, shared helper | 20-30 |
| | `body_local_of`; removal of the return-tail exception; docstrings | 20-30 changed |
| `scripts/test_lint_viper.py` | new class with about 15-20 mutants; the two tests at 25577 and 25590; literal, read-only and scope-exit twins | 250-350 |
| `scripts/testdata/` | 2 refreshed fixtures, 4-5 new: two returns, literal, read-only, aggregate array, loop-local node | emitted files |
| `scripts/lint_mutate.py` | classes such as landing-goto-swapped, landing-label-dropped, landing-goto-end-dropped, landing-statement-added | 50-80 |
| `scripts/test_lint_mutate.py` | their tests | 40-60 |
| `src/viper/selftest_cases84.inc` or later | the cases the regeneration lacks (trap 8) | 150-250 |

Total: about 150-200 lines of lint and 350-500 lines of tests, plus fixtures.

**Ordering and conflicts**
- The lint change must land in the same commit as the emitter change. Removing the old exception refuses the old text, and `lit_loop_return` refuses the new text until the lint is changed.
- `m4.7` changes `lint_viper.py` by about 2,400 lines and has uncommitted edits to it. The functions named here are still present there at shifted lines (for example `lint_scope_exits` at 10069 and `lint_jumps` at 25272).
- Its new `lint_fnptr_body` pins `goto l_end / assert false / label l_end` for dispatcher methods. Those appear to have no loops, so they should be unaffected [inferred].
