# Audit AL, round 1: the lint's Part A rules (record 0071 item 14) - soundness-auditor report

Snapshot: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-AL (0d050da1). Wall-clock used: about 21 of 60 minutes (14:51 to 15:12 EST). Advisor not called. Silicon: one run at a time, pinned jar and Z3, `--numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2`.

## Verdict

**Two blocking findings, one cause: the lint does not read WHERE a leaf snapshot `exm_L<n>__<m>` is assigned, nor HOW MANY snapshots stand over one leaf.** The kept Viper of two must-fail tests (`expect: error leak`), each with a hand edit of one to three lines, is lint-clean and Silicon verifies it. Every other attempt was refused by the lint or failed in Silicon. Three shapes that Part A's encoder never writes pass the lint (not positively identified), and the lint refuses the encoder's own output for a function with two returns.

## Claims reproduced / not reproduced

Reproduced (the lint run from the worktree, whose `scripts/lint_viper.py` and `scripts/test_lint_viper.py` are byte-identical to the snapshot's by `cmp`; the snapshot has no `build/tools/viper-tokens.jar`):
- `python3 scripts/test_lint_viper.py ListPredicateTests`: 9 tests OK (23 s).
- The 74 kept own_list files (`build/m4.5f4/s1/lint-owner-a/ol/*.vpr`): 74 files clean. The two fixtures `list_stack.vpr`, `list_pair.vpr`: clean.
- The fixtures are emitter output in shape (the same text as fresh output of the frozen driver for my own probes).

Not reproduced (time box): the full `test_lint_viper.py` (1904 tests), `test_lint_mutate.py` (59), `test_viper_tokens.py` (110), the 4245-file and 4242-file self-test corpora.

One claim of lint-owner report 3 does not hold as worded: "null fold ... outside a block" (N8) is refused because of the `if` line; the bare `fold acc(PL(null), write)` line alone is accepted (SF2 below).

## Hand-made attempts (all under /tmp/claude-1000/al/; generators gen1.py to gen7.py, helper mk.py, runner run.sh)

| # | File | What | Lint | Silicon |
|---|---|---|---|---|
| 1 | e1_forget_head_snapshot_moved.vpr | kept Viper of tests/memory/negative/own_list_forget_head_leak.c (c23), ONE line moved: the snapshot from before `label l_end` to the method's entry | clean | **verifies** (unedited fh.vpr: 1 error at the PL row, line 87) |
| 2 | e2_push_drops_rest_second_snapshot.vpr | kept Viper of tests/memory/negative/own_list_push_drops_rest.c (c23): `var exm_L1__0: Ref`, a second snapshot of the same leaf at entry, row `((x == null) \|\| (x == exm_L0__0)) \|\| (x == exm_L1__0)` | clean | **verifies** (unedited dr.vpr: 1 error at the PL row, line 116) |
| 3 | a1_moved_snapshot.vpr / a1_control.vpr | the fixture's `push` cut to `s->head = NULL`; snapshot at entry / in place | clean / clean | **verifies** / 1 error (PL row) |
| 4 | a2_extra_snapshot.vpr / a2_control.vpr | the fixture's `push` with `n->next = NULL`; second snapshot at entry / none | clean / clean | **verifies** / 1 error (PL row) |
| 5 | b8_snapshot_in_if.vpr | the snapshot inside `if (v_v__1 == 0) { }` at entry | clean | not run (same class as 1) |
| 6 | b9_row_without_snapshot_term.vpr | row `x == null` where the `ensures` hands a list back | clean | not run (stricter row, fail closed) |
| 7 | b1_rows_swapped_fold_between.vpr | after `label l_end`: PL row, a fold on demand, token row | refused (0067 item 15) | - |
| 8 | p4_no_label_rows_first.vpr | `label l_end` deleted, rows at the top | refused | - |
| 9 | b1b_fold_local_before_rows.vpr | push that never links `n`; fold on demand over the local `v_n__2` (with the null fold) before the snapshot | clean | 1 error (PL row): fail closed |
| 10 | b10_fold_on_demand_over_formal.vpr | fold on demand over the stack formal | clean | 1 error (permission in the nested row) |
| 11 | b2a_bare_fold.vpr | bare `fold acc(PL_node__0(v_n__2), write)` outside any block | clean | verifies (the program is the correct push) |
| 12 | b2b_bare_unfold_mapped.vpr | bare `unfold acc(PL_node__0(t__1), write)` with an `unfold.failed`/`internal` entry (with a `fold.failed` entry, b2b_bare_unfold.vpr, only the map entry is refused) | clean | 1 error (nested held row; my unfold broke a correct push) |
| 13 | b2c_bare_null_fold.vpr | bare `fold acc(PL_node__0(null), write)` outside any block | clean | verifies (correct push) |
| 14 | b7_assert_semicolon_statement.vpr | `assert true; t := ...` inside the block | refused (0067 item 17) | - |
| 15 | b6a_unit_partial_site.vpr | `requires (F != null) && acc(<leaf cell>) && acc(PL(leaf), write) && (leaf != null ==> lv)`: no token, no liveness, no flag | clean | 1 error (no permission to the `d` cell in the body) |
| 16 | b11_bare_name_list_unit.vpr, b11e_..._ensures.vpr | `requires` / `ensures acc(PL_node__0(p_m__1), write) && (p_m__1 != null ==> lv)`, row `(x == null) \|\| (x == p_m__1)` | clean, clean | not run |
| 17 | p1_unfolding_in_tail.vpr, p2_atom_in_other_clause.vpr | `unfolding` in the user's tail; a cell atom in another clause | refused, refused | - |
| 18 | b4_value_rule_wrong_variable.vpr | kept Viper of own_list_store_unheld.c, the value rule's row over `v_s__0` while the store writes `v_m__1` | clean | 1 error: only the `lifetime` row; the value rule's `permission` error is gone |
| 19 | b5a, b5c, b5g, b5g2, b5h, b5i, b5j, b5k, b5l, b5m | `PL_` body without token / nested liveness / value flag / link flag / with inverted guard / without `offset_of == 0` / range widened / lengths dropped / nested `write/2` / `lvloc` equation dropped | all 10 refused | - |

Emitter cross-checks with the frozen driver (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/a/bin/cerastes, `--keep-vpr` into /tmp):
- /tmp/claude-1000/al/tr/two_returns.c (early `return;` then a push): **verified**; its emitted Viper two_returns.vpr is **refused by the lint, 5 problems** (SF1).
- /tmp/claude-1000/al/lp/loop_list.c (ordinary loop, list contract): verified, lint clean. /tmp/claude-1000/al/lp/loop_leak.c (a loop that allocates a node): refused by the encoder, "internal inconsistency: the leak row of a list predicate at a loop's back edge ... is built in Part C".
- /tmp/claude-1000/al/vr/smash_local.c (a local `struct node`): refused, `unsupported_declaration` (M8).

## Findings

### Blocking

**B1. The position of a leaf snapshot is not read: a snapshot taken before the leaf changes exempts the dropped list.** scripts/lint_viper.py:5024 (`list_snapshots`) and :5529 (`lint_list_snapshots`) check the snapshot's text, its `var`, "assigned once" and that its leaf is an `ensures` unit's; nothing says it stands at the return. Attempts 1, 3, 5. Attempt 1 is the kept Viper of `own_list_forget_head_leak.c` (`s->head = NULL`, `expect: error leak @ L23`) with one line moved: lint clean, "Silicon finished verification successfully". The old list's instance is held at the end and the row exempts it because `exm_L0__0` holds the OLD head.

**B2. Several snapshots may stand over one leaf: a second name taken at entry exempts the dropped list beside the handed-back one.** scripts/lint_viper.py:5958: `want |= {e for e, (_l, leaf) in snaps.items() if (pred, leaf) in ensures_instances}` takes every snapshot whose leaf is an `ensures` unit, with no "one per unit". Attempts 2, 4. Attempt 2 is the kept Viper of `own_list_push_drops_rest.c` (`expect: error leak @ L29`) plus two lines and one changed row: lint clean, Silicon verifies. Test L6 covers only the SAME name assigned twice.

Fix for both (one rule, in `lint_list_snapshots`; it matches every emitted file I saw, including the two-return one):
1. Every assignment of a list snapshot stands in a **return tail**: the lines after it, in the same block, up to and including the first `goto l_end` or `label l_end`, are only other list-snapshot assignments and `assert` lines (no assignment, store, call, `fold`, `if`, brace).
2. In one tail each snapshot name is assigned at most once; over the method, the snapshots and the `ensures` link units are one-to-one (group `list_snapshots` by leaf; refuse a leaf with two names).
3. Drop "assigned exactly once" for "once per return tail" (see SF1).
4. Mutants to add: the snapshot moved to the method's entry; inside an `if` at entry; a second name over the same leaf; a store or call between the snapshot and `goto l_end`.

A path that reaches `l_end` without a tail leaves the snapshot unassigned (arbitrary), which fails closed. Alternative on the encoder side: write the snapshots after `label l_end`, where `lint_leak_row_placement` (:5977) already allows only rows and snapshots (its `EXEMPTION_SNAPSHOT_RE`, :5974, would then name the exact list text).

### Should fix

**SF1. The lint refuses the encoder's own output for a function with two returns.** src/vir/lower.cpp:10270-10276 creates one snapshot name per `ensures` node and assigns it at every return; scripts/lint_viper.py:5555 demands one assignment. Reproduced: two_returns.c verifies, its Viper gets 5 lint problems (lines 88 and 157 assign `exm_L0__0`). Fail closed, but check.sh goes red on the first test with an early return and an `ensures` list, and the rule does not describe what the encoder writes. Fix: item 3 above; add such a test file to the fixtures.

**SF2. A bare `fold` / `unfold` of a list predicate is accepted anywhere.** scripts/lint_viper.py:5776-5789 (the generic 0069/0070 fold rule) reads `PL_` through `PRED_ID` (:4946): `fold acc(PL(x), write)`, `fold acc(PL(null), write)` and `unfold acc(PL(x), write)` pass outside any fold-on-demand block (attempts 11 to 13). Those are Part B's shapes (items 6 and 9). No wrong program found: fold and unfold move no permission past the leak rows (attempt 9 fails at the PL row). Fix: at :5777, refuse a `PL_` name unless the line was classified by `lint_list_blocks` (the block's last line, the null fold), until Commit 2 names the spellings; add the three bare lines as mutants.

**SF3. `_is_block_site_of` accepts a partial site.** scripts/lint_viper.py:5401-5421 needs only `F != null` first and the leaf's own cell; attempt 15 (`F != null && acc(<leaf cell>)`, no token, no liveness, no flag) passes. That is a unit beside a permission atom, which the encoder refuses (record 0071 item 4), and without F's token in the clause a self-pointing leaf (`F->head == F`) is consistent. No wrong program built (the body fails in Silicon; a callee with a body can neither drop nor mint the token). Fix: require the block atom's core lines each once in the prefix (`offset_of(F) == 0`, `acc(...tok)`, the token's value, `lvloc(block_of(F)) == loc(block_of(F), (-2))`, `acc(lvloc(block_of(F)).lv)`, the leaf's `v` and `d` cells and its flag), reusing the check that reads a predicate body ("a block atom has each of its core lines once").

**SF4. The value rule's row is not tied to the store it guards.** scripts/lint_viper.py:5509-5526 checks the row's text and that `x` is a variable of the method; attempt 18 puts it over another variable and passes. In own_list_store_unheld.c the `permission` error disappears and only the neighbouring `lifetime` row fails. I found no C route where the value rule is the only failing row (a local node is M8, `cerastes_live(m)` beside a list is refused), so not blocking today. Fix: the statement after the row's `}` is `<t>.v_ptr_struct_<T> := x` with the row's `x` and `T` the predicate's own link type.

**SF5. A bare-name unit of a list predicate in a contract is accepted** (attempt 16), with the row `(x == null) || (x == p)`. Part A writes a unit only over a loaded leaf beside a block site. Sound by 0070's rules as far as I read them; no Silicon run. Fix: refuse `pred_arg_root(pred, x) == x` for a `PL_` unit in a contract until a part writes it, or list it as admitted.

### Nits

- N1. scripts/lint_viper.py:5948: a row `x == null` is accepted where the `ensures` hands a list back (attempt 6; the `continue` runs before the term comparison). Stricter, fail closed; same as a user's `false`.
- N2. Dead code in `lint_list_blocks`: `closing()` (:5438) is never called; `if root != a: pass` (:5506).
- N3. The fold-on-demand block is read wherever it stands and over any local or link of a local (attempts 9, 10): not tied to a call or a return. Fail closed in Silicon.
- N4. Outside AL's scope, for Audit A: an ordinary loop that allocates in a list file is reported as "internal inconsistency in the encoder" (loop_leak.c). Fail closed; the wording is for a user's supported-looking program.

## Does every rule identify positively?

No. Refused as they should be: every `PL_` body variant, the row order after `l_end`, the missing label, `unfolding` and atoms in a list contract, a second statement on a line. Accepted although Part A's encoder never writes them: a snapshot anywhere and in any number (B1, B2), a bare `fold`/`unfold` (SF2), a partial site (SF3), a bare-name list unit (SF5), a value rule over any variable (SF4).

## Not determined

- A fold on demand inside a loop and the list predicate's back-edge row: Part A has no emitted fixture (the encoder refuses it). By reading `lint_loop_row_presence` (:6136) a loop body that calls a granting method needs one PL row whose exemption is `x == null`, which would fail for a folded node; not run. Settled by a hand-built loop fixture or Commit 3's emitted one.
- Whether any C program has the value rule as its only failing row (SF4).
- The member index `k` of the owning leaf (the lint-owner's listed limit): not attacked.
- Silicon was not run for attempts 5, 6 and 16.

## Housekeeping

- No process of mine is running (checked with `pgrep`). All my files are under /tmp/claude-1000/al/.
- One side effect to disclose: my first lint invocation was run from inside the snapshot (it failed for the missing jar) and Python left a git-ignored bytecode cache there: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-AL/scripts/__pycache__/run_tests.cpython-314.pyc (14:54). `git status` of the snapshot is clean; I did not delete it. Nothing else was written in the repository (the worktree's `scripts/__pycache__` files all predate my start; `git status --short` count unchanged at 91).