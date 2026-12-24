# lint-owner report 1: T-L's reading and the design note for Part L

`W` = the s12 worktree, `S` = `W/build/s12/s1`, `LV` = `scripts/lint_viper.py`, `O` = `S/lint-owner`. [R] read or run here; [I] inferred.

## 0. Outcome

- **Five readers would refuse a correct landing:** `lint_scope_exits`, `_lit_return_rows`, `ro_body` rows, `RO_GOTO_TARGET_RE`, and (by reading) `body_local_of`.
- **Without the new rule a landing is unread:** no rule restricts label names.
- **No rule has to read a text Silicon does not get** (T-L's last row is not hit).
- **One hole in 9a's wording** (section 3, `lint_scope_exits`): the `assert false` exemption at the fall-through's end needs "a jump to a landing counts as a `return` seen", or a correct value function is refused.

## 1. What was run (base lint, base binary `S/frozen/base`, no Silicon)

The lint over texts moved by the planning's `tools/move_ret.py`, maps renumbered by `O/remap.py`:
- **The 37 base self-test files with a `goto l_end` inside a `while`** (`O/st-moved`, log `O/st-moved.lint.log`): refused only `lit_loop_return.vpr` (lines 99, 106) and `s16c_t_return_in_loop.vpr` (191), both literal holders. (The fourth "problem" is the missing MANIFEST.) [R]
- **Probes** (`O/probe`): literal holder value and `void` refused; read-only holder refused (`goto l_ret__1`, `:101`, `:108`); array of structures refused (value function at "the end of the method"; `void` at the second landing). [R]
- **The two old-shape fixtures moved** (`list_return_in_loop.vpr`, `e2c3b3_loop_search_ok.vpr`, the only files under `scripts/testdata` with a `goto l_end` in a `while`): clean. [R]
- **2936 value-return tails of the 4890 base self-test files** (`O/tails.py`, `O/blocks.py`): the statement kinds of section 4; **0 tails with more than one C position**; 44 moved landings, 0 with more than one. [R]
- **All 113 corpus programs with a return in a loop** (`S/base/vpr`, regen 16:31Z; `O/corpus-moved`, log `O/corpus-moved.lint.log`): the base lint refuses nothing (the one "problem" is the missing MANIFEST), as the survey said: no holder and no aggregate array among them. [R]
- **`move_ret.py` over-moves in two of them** (`own_list_loop_handover_then_return.c`, both modes): a `void` return on the call's C line, so the call `f_consume__1(v_m__1)` and its rows went into the landing (two C positions). **The base lint passed it:** direct evidence of the unread region that (4) and (5) close. For edg-backend: `unland.py` must not take `move_ret.py`'s void cut as the lowering's. [R]
- Every other statement kind in the 113 corpus landings is in section 4's list, and every other landing has one C position. [R]

**Two false refusals already on `main`** (fail closed: a lint refusal, no user verdict; not S12's):
- P1. A `noreturn` literal holder with a `return`: `_lit_return_rows` wants return rows that `ret()` never writes for `noreturn` (`O/probe/litnr.c`, no loop). [R] A self-test case that is both would fail the lint stage.
- P2. A `void` function with an array of structures in an inner block and a `return` after the block: refused "before the end of the method" (`O/probe/arr.c`, base text). [R] for the in-loop return; [I] for one outside any loop. The plan's self-test case "in scope at one `return`, out of scope at another" is this shape: the design below admits its landing form.

## 2. Each T-L site

| Site (LV) | Reads today | On a landing | Change |
|---|---|---|---|
| `lint_jumps` 22774 | forward, no jump into a block, no duplicate; undefined target skipped | passes | none; the new rule's 1:1 closes the skip |
| `RO_GOTO_TARGET_RE` 20793 | name list, files with a read-only tag | refuses `l_ret__1` [R] | add `l_ret__[1-9][0-9]*`, and the message |
| `_lit_return_rows` 20520 | a run stands before any `goto` or `label l_end`; every `goto l_end` has one; the end has one or `assert false` | refuses the new `goto l_end` after `assert false`, and `label l_end` [R] | section 3 |
| `ro_body` 21237-21275 | the same three | the same [R] | section 3 |
| `lint_scope_exits` 9924 | linear walk from the allocation; reset at each `goto l_end`; end at `label l_end` | refuses [R] | section 3 |
| `return_tail_reaches_end` 8031 (6661, 7590, 8122) | a fold in a loop is excused if `goto l_end` follows | dead: a landing is in no loop | Commit L: none. Commit 1: removed |
| `body_local_of` 8049 | any mention outside the loop's braces disqualifies | would refuse [I] | question Q1 |

**Missed by the survey** (grep of `l_end`, `goto`, `label`, `assert false`, end-of-body, every `viper_loops`/`while_loops` user):
- RO6 at 21326 ("`assert false` not after a `goto` is a lend row candidate"): only permits the lend message on that line; no change. [R]
- `lint_loop_row_presence`, `loop_clause_scopes`, `_run_back`: a loop's closing run stops at any `goto`; no change. [R]
- `lint_perm_locals`, `lint_owner_loop_ghosts` ("not assigned in the loop that mentions it"): moving rows out only removes assignments. [R docstrings]
- `lint_cell_place_chains` 15761 refuses a cell-place arm outside every loop: a return's rows have no loop places (the fall-through copy is outside loops today). No moved file refused. [I]
- `snapshot_tail_end` 5669 ends at the landing's own `goto l_end`; `lint_leak_row_placement`/`presence` see one `label l_end`: no change. [R]
- `lint_mutate.py` `ro-label-*` (1464-1484) match `"  goto l_end"`: landings and the new first one are included; no change needed. [R]
- `method_blocks` (7509) misreads `} else {` (push then pop): do not use it for scope; see section 3.

## 3. The design

### Shared parser (structure only; positive)
`return_landings(src, d) -> (Landings | None, problems)`, `Landings(fall: int, items: [(k, jump, label, end)])`.
- No whole word `(?<![\w$'])l_ret__[\w$']*` in the method: `(None, [])`.
- Exact only if all hold: every line with such a word is `goto l_ret__K` or `  label l_ret__K` (two spaces, brace depth of the body), K = 1..n in canonical digits; n labels and n gotos; labels in order; gotos in order, each inside a `while` body (`while_loops`, token based); exactly one `label l_end`, at the body's depth; the line above `label l_ret__1` (blank lines skipped) is `  goto l_end` (= `fall`), and every `goto l_ret__` stands above it; each landing runs from its label to the next label or `label l_end`, its last line `  goto l_end`, no other `goto` in it.
- Otherwise `(None, [(line, why)])`. Readers given `None` behave as today (they refuse or do not), and the new rule reports.
- Parsed from the **unmasked** source (`full`): the literal and read-only views blank rows.

### `lint_return_landings` (beside `lint_jumps` at 22567, on `full` and the map)
(2), (3): the parser's problems. (4): kinds, section 4. (5): the map entries on all lines of one landing have one `(file, line, column)`. **Proposed addition for Commit L:** in a method that names `l_ret__` anywhere, `goto l_end` inside a `while` is refused already (a mixed shape no emitter writes). (1) for every method: Commit 1.
No rule that landings' positions differ from each other (a macro may expand two `return`s at one position).

### `lint_scope_exits` (landing methods only; others byte-identical behaviour)
- The linear walk runs from the allocation to `fall`, not to `label l_end`.
- A `goto l_ret__K` neither requires nor resets; it counts as a `return` seen.
- At `fall`: exempt when the line above is `assert false`; else require the exit only if the array is at the body's own level.
- Each landing is judged alone: the array is in scope at its jump iff the allocation is above the jump and the allocation's block is in the jump's block chain. In scope: exactly one liveness `exhale` of it in the landing ("not exhaled before this `goto l_end`"). Not in scope: none.
- Block chain: its own reader, braces in character order (handles `} else {` and trigger braces).

### `_lit_return_rows` and `ro_body`
- A valid run's follower is `goto l_end` or `label l_end`, no other `goto` (today any `goto`; `ret()` writes only `goto l_end` after these rows [R lower.cpp 22743-22815]). Without this, rows left before `goto l_ret__1` count as a return's rows.
- "Every `goto l_end` has a run": except `fall` when the line above it is `assert false`.
- "The end has a run or `assert false`": in a landing method this is `fall`'s (the line above); `label l_end` needs none.
- `ro_label_is_last_at_top`: unchanged.

### `body_local_of` (if Q1 keeps it)
A mention inside landing K is also allowed when `goto l_ret__K` is inside `lp`.

### Commit 1's step
- (1): `goto l_end` inside a `while` body refused in every linted method with a body.
- Remove `return_tail_reaches_end`; at 6661 `in_loop_leaf` loses its conjunct; `loop_has_fold`: any `_LIST_IF_FOLD_RE` line returns True; 8122: `if not ok:`, message without "in the tail of a `return`".
- Texts: 44-50, 265-274, 7500-7502, 7579-7583, 7646-7647, 8070-8076, 8123-8125.

## 4. (4) the statement kinds of a landing (from 2936 base tails and `lower.cpp`)

At the landing's own level (two spaces):

| Kind | Form | In the loop today, read by | In the landing, read by |
|---|---|---|---|
| row | `assert ...` (also `assert forall`, `assert false`); not `assert forperm` | map-entry, quantified, string, literal/RO return rows | the same, position-independent; literal/RO per section 3 |
| give-up | `exhale ...` (also `exhale forall`) | quantified rows, scope exits, RO4, duplicate `acc` | the same; scope exits per landing |
| temporary | `t__N := ...`, `out_N := ...` | perm locals, RO taint, bound slots | the same |
| leak ghost | `exm_L<n>__<m> := (perm(L) > none) ? L : null` | `lint_list_snapshots` | the same (tail ends at its `goto l_end`) |
| guarded rows | `if (G) {` holding only `assert` lines (the ending row's `assert false` among them) | quantified, carrier ending rows | the same |
| fold on demand | `_LIST_IF_FOLD_RE` head; body: `assert` lines, null-fold blocks, last line `fold acc(PL(a), write)` of the same `a` | `lint_list_blocks`, `lint_null_fold_runs`, `lint_list_loops` (excused), `lint_list_separation` | the same minus `lint_list_loops` (in no loop) |
| null fold | `if (...) {` / `fold acc(PL(null), write)` / `}` | `lint_list_blocks` | the same |

The right side of an assignment is never a call of a method of the file. Everything else is refused: `res...:=` (the value stays in the loop), a bare `fold`, `unfold`, `while`, `var`, `inhale`, `assume`, `label`, `goto`, a call, a field store, `else`, a one-line case split. The last line is `goto l_end`.
**For T-A to confirm:** every left side `ret()` can assign after the value is `t__`, `out_` or `exm_L`; no case split on the return path.

## 5. Tests, fixtures, mutants

**`test_lint_viper.py`, class `ReturnLandingTests`** (Commit L): each fixture clean; then refused: swapped jumps; two jumps to one label; a label without a jump; a numbering gap; a landing without `goto l_end`; `fall` dropped; a landing inside a loop; after `label l_end`; a `goto l_ret__` outside loops; each refused kind set into a landing (store, call, `inhale`, `while`, `res :=`, bare `fold`, `unfold`, `var`, `label`); a foreign C position; mixed shape. Literal and read-only twins: the landing's run dropped; left before `goto l_ret__1`; the fall-through's run dropped before `fall` (`void`). Scope exits: exit dropped from the in-scope landing; added to the out-of-scope one; fall-through exit dropped (`void`).

**Fixtures, new, `scripts/testdata/returns/`** (Commit L: emitted base text moved by script, said in each `.c` header; Commit 1: replaced by the emitter's own output): `two_returns`, `literal`, `literal_void`, `read_only`, `aggregate_array` (= `arr.c`), `aggregate_array_value`, and a list return (from `list_return_in_loop`).
**Commit 1:** the two old-shape fixtures refreshed; `test_lint_viper.py` 25577 (a fold block left in the loop before `goto l_ret__1` is refused) and 25590 (its synthetic tail moves to a landing) rewritten; 19741 and `test_lint_mutate.py` 592 use the second fixture.
**Sizes** [I]: about 180 lines of lint, 400 of tests.

**`lint_mutate.py` classes** (with tests): `landing-jump-swapped`, `landing-jump-doubled`, `landing-label-dropped`, `landing-end-dropped`, `landing-fall-dropped`, `landing-statement-added`, `landing-exit-dropped`, `landing-return-rows-dropped`.

**Battery:** the plan's T-L list, plus: a numbering gap; a `goto l_ret__` outside loops; `res :=` and a bare `fold` in a landing; an `exhale` inside an `if` in a landing; a row of one landing moved to another (position); the run left in the loop (literal, read-only); an exit added to an out-of-scope landing.
**Expected to lint clean, so each needs a must-fail run** (T-L rows 3 and 4): two landings' bodies exchanged; one body copied over another; a plain row dropped; a row moved back before its `goto`. The model for the first two: `p7_three_returns` with the second wrong.

## 6. Questions

- **Q1. `body_local_of`.** 9a lets a loop's own node variable be named in its landings. I found no emitted row that names one: `cerastes::owning` is refused on a list-node pointer [R `O/probe/listloc2.log`], and return rows are over formals, the result, holders and temporaries [I]. Default: build it only if T-A names such a row; otherwise leave `body_local_of` alone and drop that sentence of 9a (today's refusal is fail closed, and admitting an unwritten shape widens the lint).
- **Q2.** 9a's text: add "a jump to a landing counts as a `return` for the `assert false` exemption" (or section 3's `fall` sentence), and the mixed-shape refusal in Commit L. Default: both.
