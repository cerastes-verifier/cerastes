# T-L: the lint's reading (lint-owner, M4.5e1f session 1, Step 0, 2026-12-26 22:58-23:15Z; read only)

Tree: W at 57ece29be0; `scripts/lint_viper.py` 30,522 lines, unchanged from 437e6667b9. Nothing was built or run.
New text read: `internal/pending/m4.5e1f/planning/min/*.one.vpr` (the one-inhale form), `orderd/*.d.vpr`,
`scripts/testdata` (rows, matrices, struct ranges). No T-S file existed yet. L = scripts/lint_viper.py.

## 0. Conclusion

- **A view does it.** `lint_least` runs first; an accepted statement is blanked and every `lm__<n>` of its binding
  is put back as `perm(F.f)`. Every later rule then reads the base text. No row rule needs a change for items 1-3
  (the amount grammar, `lint_quantified_rows`, `_string_call_problem`, RO4, dispatcher, kept walk included).
- Changes: new `lint_least`; default deny for tagged `inhale`/`assume`; a kept-walk post-check; `allowed.txt`
  (`kw inhale`); `lint_offset_calls` (Part D). Part C needs only a 0-based form of `lint_least` (F = the bound slot).
- **No text the design accepts cuts a path** (section 3).
- One test pin outside the plan's list: `test_viper_tokens.py` line 346 (section 5): the orchestrator's word needed.

## 1. The survey's rules against the tree (line numbers checked: all right)

"as is" = what the rule does with the new lines unviewed. All of them read the view.

| Rule | L | As is | Disposition |
|---|---|---|---|
| token table `viper_tokens/allowed.txt` | (file, line 6) | refuses `inhale` everywhere (reads RAW code) | add `kw inhale` (between `kw in` and `kw invariant`), fix line 6's comment |
| tag text rule | 27271-27282 | accepts ANY tagged inhale/assume | stays; default deny added (2.5) |
| amount grammar `_min_leaves` .. `perm_value_ok`, `lint_perm_locals` | 3338-3605, 3909 | refuses a `Perm` local `lm__n` in an amount | **unchanged**: the view writes the first slot back, so "admits lm exactly where it requires the first slot's perm" holds by construction |
| `_capped_dividend_ok`, `_cap_local_ok` | 3514, 3547 | same | unchanged |
| `lint_quantified_rows` | 18860 (dispatch 19034-19070, refusal 19328) | refuses the line (`forall` in no shape) | view |
| `_string_call_problem` | 22102 (walk up 22117-22140) | refuses `var`/`inhale` between `g`'s binding and the call | view (a blank line is skipped) |
| RO4 / `ro_boundary` | 24570-24575 / 24146 | `inhale` of a block tied to a const array refused; `var `/`inhale ` end a holder's row window | view |
| dispatcher `statement` | 28273 (in `lint_fnptr_body` 28199) | refuses both lines | refused by `lint_least` itself (method name), not blanked, so this rule still refuses too |
| kept walk `_lint_kept_method` | 26209 | refuses in a step | view would hide it: post-check (2.6) |
| `return_landings` / `landing_statement_problem` | 29685 / 29770 (word list 29744) | refuses in a landing | no call follows in a landing, so `lint_least` accepts none there (2.4) |
| `lint_offset_calls` | 15441 (window `range(q, n)`) | indifferent to the statement; loses rows under order D | Part D (section 6) |
| `lint_mutate.call_mutants` | lint_mutate.py 892 (`range(q, call)`) | same | Part D |
| `array_copy_call_problem` | 12996 | `first` is the first-slot text: refuses `rd` from lm | unchanged: the view (F = `S`) gives `first` back (Part C) |
| `fn_row_problems` through `lint_fn_cells` | 29104 / 29207, called at 27268 with `unviewed` | refuses the line over a function-pointer range | **`unviewed` (assigned at 27223) must be taken AFTER `lint_least`** (the survey did not say this) |
| `_held_lend_context_ok`, `lint_held_lends`, `lint_kept_static_lends` | 25428, 25831, 25740 | read amounts and call windows | view (they see the base text) |
| duplicate `acc` 7766, token field 4856/11109, keyword spacing 10146, user quantifiers 16338, pure 19362, LIT_ 23516, ARGV 25126, delimiter lists 599/28487/28790 | | none refuses | no change |

**Rules the survey missed that walk a call's rows** (all fine under the view):
- `_row_before` (10319; place and instance rules, 10524, 10761, 10768): the run of `assert` and snapshot lines before
  a line ENDS at a `var` or `inhale`; blank lines are passed over.
- `_offset_amount_windows` (3879): the shape-row-to-call window of an offset lend.
- `call_row_site_counts` (17622): from an `assert` row forward to the next call, reading single assignments.
- `_assert_block_start` (22083), `member_bound_slots` (3859), `amount_snapshots` (16185: a `Perm` local assigned
  once `perm(X.f)`; only a binding that is a bare `lm` could make one through the view; harmless).
- `lint_jumps` (refuses backward `goto` and jumps into a block): item 1 (b)'s premise is already linted.

Lexical gates on the new line: no `[`, `"`, `@`, `/*`, `*/`; `DIGIT_GLUED_RE` does not match `lm__0`;
`KEPT_WORD_RE` (25864) does not match `lw__0` (`w_` preceded by a letter). `viper_mutate.py` never mutates an inhale.

## 2. Design of `lint_least` (positive identification)

Placement: a new section right before `def lint_vpr` (L 27091; more than 400 lines from S15's hunk at 27513).
Called in `_lint_vpr_once` directly after `masked_source` (27222), BEFORE `unviewed = src`, `_load_tables` and
`lint_held_snapshots`: `least = lint_least(src, decls, add); src = least.view(src)`, then `unviewed = src`.
Fast path: no code line matches `(?<![\w$'])(?:inhale|assume|(?:lm|lw|lwj|lwl)__)` -> the source unchanged.

### 2.1 The lines of one statement (code part, after `split_source`, `rstrip`ped; consecutive physical lines, one indent)

```
NAME   = r"(?!(?:lm|lw|lwj|lwl)__)[A-Za-z_][A-Za-z0-9_]*__[0-9]+"     # t__2, p_n__1, v_x__0, ga_g__0
NUM    = r"(?:0|[1-9][0-9]*)"
VAR_LM = rf"^(?P<ind>(?:  )+)var lm__(?P<n>{NUM}): Perm$"
then, same ind and n, one to three lines in this order:  "var lw__<n>: Int", "var lwj__<n>: Int", "var lwl__<n>: Int"
then:  ind + "inhale ..."  with comment EXACTLY
       "// cerastes:inhale-ok the least share over a range (record 0081 item 1)"
```
The number of `lw` lines = the number of binders (1: `k`; 2: `k, j`; 3: `k, j, l`).

### 2.2 The `inhale` line: parse the parts, REGENERATE the line, compare for equality

Parse:
```
^inhale \((?P<C>NAME|NUM) > 0\) ==> \(\(forall (?P<binders>k: Int(?:, j: Int(?:, l: Int)?)?) :: \{ (?P<T>[^{}]+) \}
 (?P<range>[^{}]+?) ==> \((?P<lm>lm__NUM) <= perm\((?P<R>[^{}]+?)\.(?P<f>[vd]_[\w$']+)\)\)\) && .*$
```
From `range`: B and the lower bound X (`offset_of(B)` or `(offset_of(B) + TO)`, TO = NAME|NUM); inner bounds
N1 (`(0 <= j) && (j < N1)`), N2 (for `l`), each `[1-9][0-9]*` (**a bound of 0 would empty the range: refused**).

Canonical text (one set of parts, the mirror of emit.cpp's single writer):
```
RANGE(k,j,l): o = f"(({X} <= {k}) && ({k} < ({X} + {C})))"
              1 inner:  f"({o} && ((0 <= {j}) && ({j} < {N1})))"
              2 inner:  f"(({o} && ((0 <= {j}) && ({j} < {N1}))) && ((0 <= {l}) && ({l} < {N2})))"
R(k,j,l): grammar  R := loc(block_of(B), k) | loc(member(R, NUM), 0|j|l)
          recursive fullmatch; each declared inner binder exactly once, j inside l; same B as RANGE
line = f"inhale ({C} > 0) ==> ((forall {binders} :: {{ {T} }} {RANGE(k,j,l)} ==> ({lm} <= perm({R}.{f}))) && "
       f"({RANGE(lw,lwj,lwl)} && ({lm} == perm({R(lw,lwj,lwl)}.{f}))))"
```
`lm`, `lw*` carry the var lines' `n`; `T == R(k,j,l)` (every marked row's trigger is its receiver: `range_perm`);
binder substitution is whole-word (R and RANGE hold no other bare `k`/`j`/`l`: every name ends `__<n>`).
The statement is accepted only if `code == ind + line`.

| Part | Compared how |
|---|---|
| guard | the same C as RANGE's upper bound (regeneration); `> 0` literal |
| bound | `<=`, the canonical RANGE, `perm(R.f)` |
| witness | RANGE over `lw*` (exact: neither wider nor narrower), `==`, the same `lm`, R over `lw*`, the same `f` |
| receiver | the grammar, the same B as RANGE; equal in the marked row |
| trigger | `== R`, and equal in the marked row |
| field | `[vd]_<sfx>`, the same twice, equal in the marked row |
| reason | the fixed comment, byte for byte |

### 2.3 The group and its binding

- Context: inside the body of a method whose name matches `^f_[A-Za-z0-9_]+__[0-9]+$`. That is every method of a C
  function (`method_name`, lower.cpp 69-95; `sanitize` leaves `[A-Za-z0-9_]` only), lemmas and C++ members
  included; it excludes `__wf` (ends `__wf`), `fnptr_call_`/`fnptr_ext_`, `program_start`, prelude and trusted
  methods (no body anyway), functions and predicates.
- A **group** is one or more statements on consecutive lines, followed on the very next line, at the same indent, by
  the **binding** `^ind(NAME) := (rhs)$`, NAME a `Perm` local of the method (`perm_local_names`). So the amount, or
  a literal holder's dividend (the grammar's `_cap_local_ok` judges it in the view); a sibling leaf's or field's
  statements stand between; nothing else does.
- `rhs` holds every `lm` of the group at least once (`min_perm` writes operands twice), no other `lm`, no `lw*`,
  and not the term `perm(F.f)` of any statement of the group (no first slot left beside its least).
- `n` is used by one statement only per method (so a doubled statement or a reused name is refused).

### 2.4 The marked row it must agree with

From the binding's next line forward, within the same call:
- allowed lines: `assert ..`, assignments, `var ..`, other least statements, `if (..) {`, a one-line case split
  `if (..) { }`, the matching `}` (brace depth never below the statement's); `label`, `goto`, `while`, `exhale`,
  `inhale` (outside a least statement), `fold`, `unfold`, `package`, `apply` or a depth below end the window;
- no line of the window before the marked row assigns B, TO or C;
- the window holds, before its first call statement (`CallStatement`, a method of the file), a line
  `assert forall {binders} :: { R } {RANGE} ==> acc({R}.{f}, <A>)` (same parts, `)` closing `acc` at the line's
  end, an amount present, A anything; the amount may be the sum form), and such a call statement exists.
  Calls of a full expression are written after all their rows, so the first call is the right boundary.
This works inside `if (g) { }`, in a loop body and in an `if` arm. A landing holds no call: nothing is accepted
there. Copy (Part C): X is absent, RANGE `((0 <= k) && (k < NUM))`, the call `copy_arr_..`, `if (D != S) {`
is one of the allowed openings, F = the bound slot `B` (not `loc(block_of(B), ..)`); T-C decides struct elements.

### 2.5 The view, the sweep, the default deny

- **View** (only accepted groups): the statement's lines blank; in the binding, each `lm__n` (word) becomes
  `perm(F.f)` with `F = R(k := X without outer parentheses, j := 0, l := 0)`:
  `loc(block_of(B), offset_of(B))`, `.. offset_of(B) + TO)`, `loc(member(loc(block_of(B), offset_of(B)), m), 0)`,
  rows `loc(member(loc(member(..), 0), 0), 0)`: the texts the grammar already demands (`_first_slot_leaf`,
  `_site_amount_inner` through `member_bound_slots`, the offset windows). The grammar then judges the whole amount,
  the liveness block against B included. Line numbers are kept; blank lines carry no map entry.
- **Sweep** (whole file, every code line): a word `(?<![\w$'.])(?:lm|lw|lwj|lwl)__[0-9]+(?![\w$'])` is refused
  unless it stands in an accepted statement of its method (var and inhale lines) or, `lm` only, in that group's
  binding. That covers contracts, invariants, `old`, another amount, a marked row, an assignment, a second var.
- A group that fails any check is accepted in no part: its lines stay, each name is reported by the sweep with
  the reason of the first failed check, and its `inhale` falls to the default deny.
- **Default deny:** in `lint_vpr` (not inside `_lint_vpr_once`, so the append is far from S15's hunk, covers both
  exits and the table variants, and uses the file's own line numbers): every code line with the word `inhale` or
  `assume` that is not the last line of an accepted statement AND has no other problem gets "`inhale` that is no
  least statement (record 0081 item 7)". "No other problem on the line" keeps the single-problem expectations of
  the existing tagged-inhale tests (e.g. `test_lint_viper.py` 4957, 27169); every such line still has a refusal.
  An implementation detail: `lint_vpr` needs the accepted set, so it calls `lint_least` once on the unit's own
  source with a silent `add`.

### 2.6 Kept-walk post-check

`lint_kept_walks` (27248) runs after the view and would not see a statement in a step. After it: an accepted
statement whose binding, marked row or call line is in `kept.done` (or `kept.inv_lines`) is refused. A step's
rows are `assert` lines the walk reads, and no call or amount stands in a step.

## 3. What a wrong emitter could write that is still accepted. Does it cut a path?

Why none can: for `C > 0` the regenerated formula quantifies over a finite non-empty set (`[X, X+C)`, inner
`[0, N)` with N >= 1), bound and witness are the same function `perm(R.f)` (total, heap-free arguments) over that
same set, and `lm`, `lw*` occur nowhere else (sweep, one `n` per method), declared in place in braces that no
backward edge re-enters (`lint_jumps`). For `C <= 0` the formula is true. So a value always exists.

| Accepted wrong text | Cut? | Why tolerated |
|---|---|---|
| a statement in a function with no keeping call | no | sound anywhere; T-U / V-A prove the bytes |
| a statement in a lemma, or for a range over a const block | no | sound; the encoder writes none |
| only one of value/flag (or one leaf) takes the least | no (false alarm at most) | the grammar accepts a missing leaf today; rows check |
| the amount drops the caller's own `amt_<k>` | no | the base grammar accepts it today; `exhale` checks |
| rows AND statement over the same wrong count/base/field | no | the base lint accepts those rows today; rows and Silicon check the amount |
| the binding belongs to another atom over the same block | no | the amount is checked by `none <`, `< write`, the rows |
| marked row's amount is unrelated to the binding | no | rows are checks, not assumptions |
| the statement over a literal count 0 | no | guard false: `lm` free, `assert none < amt` then fails |
The lint does not check that the function holds a keeping call (that would re-state item 2 in the lint).

## 4. The battery (`S/tools/lint_battery.py`, to be written with the lint)

Input: each T-S / regenerated file with a statement (positive control: lints clean); each mutant once per file
where it applies; verdict from `lint_viper.lint_vpr` plus the token check (`--mutants-dir` writes the files so
that any CLEAN one can go to Silicon with item 1's smoke probe). **Expected: every row REFUSED; no Silicon run
needed unless one lints clean.** Check letters: S shape (2.1-2.2), B binding (2.3), M marked row (2.4),
W sweep, D default deny/tag, C context, K kept, T token.

| Mutant | Why (check) |
|---|---|
| guard dropped; `(C >= 0)`; guard on another count; `(g && C > 0)` | S, D |
| bound `<=` -> `<`, `>=`; witness `==` -> `<=`, `>=` | S |
| witness RANGE: another count, another base, narrowed (`< X + C - 1`), shifted, lower conjunct dropped, upper dropped, whole range dropped; same for the bound | S |
| witness receiver on another base / other leaf member; witness field `d_` for `v_` | S |
| inner bound `j < 0`; witness inner bound another N; `lwj` range dropped; binder dropped from the forall | S |
| trigger changed or dropped | S / M |
| formula wrapped `true \|\| (..)`, `(..) && false`; outer parens moved | S |
| two inhales (bound, then witness) as the planning's min form | S, D |
| var line dropped / doubled / moved to the braces' top / other type (`lm: Int`, `lw: Perm`) | S, W |
| (the plan's T-L lists the moved var lines as possibly sound text: this design refuses it, contiguity) | |
| `lm := write` before/after; `lm` in an `if` condition, in an invariant, a `requires`, an `ensures`, `old[l](..)` | W |
| `lm` in another call's amount; in a marked row's amount; a second binding | W, B |
| the statement doubled verbatim; two statements with one `n` | B/W |
| the binding without `lm` (first slot put back); `lm` beside `perm(F.f)` | B |
| a statement between the least statement and the binding, between `var` and `inhale`, between two statements of a group: `assert true`, an assignment, a call, `exhale`, `label`, a comment line | S, B |
| in a `__wf` method; a dispatcher; a landing; a kept-walk step; a function body | C, M, K |
| `inhale false`, `inhale acc(..)`, `assume false`, each with the tag; the right formula with another reason; untagged; `assume` with the least formula | D |
| two inhales on the line behind one tag; `assert true inhale ..`; `0inhale`; `inhale` in a block comment | D, T |
| marked row removed; its RANGE/R/f changed; marked row behind the call only; in the next call only; C, TO or B assigned between statement and marked row | M |
| Part D: an owned marked row left behind the shape row at an offset call | lint_offset_calls |

## 5. Tests that change

`scripts/test_lint_viper.py`:
- 216-220 `test_a_tag_with_a_reason_passes`: rewritten (a tagged `inhale`/`assume` that is no least statement is
  refused, one problem). The only planned change. 221-247 keep passing (each already expects a problem).
- new class `LeastStatementTests`, fixtures `scripts/testdata/least/` from T-S's outputs (encoder output once Part A
  emits it): accepted shapes, the view's text equal to the base's, every mutant of section 4.
- Not run yet: whether another tagged-inhale test expects its one problem on a different line than the inhale
  (the default deny would add a second). If the suite shows one: report, do not change it on my own.
`scripts/test_viper_tokens.py`:
- 181: `inhale false` -> `assume false` (the lone-CR repro needs a never-allowed word); 185-186: drop the second
  assertion (`inhale` not in the allow-list), the "word characters touch" one stays; 312: keep the `assume` half,
  add an `inhale` clean case; 335: `assume` records; 607: `45` -> `46` keywords; 614, 758: `inhale` leaves the
  never list, plus an assertion that it is in the table.
- **346 `test_problems_are_listed_up_to_a_limit` (NOT in the plan's list):** it feeds `inhale false` lines and
  would find no problem once `inhale` is allowed; `assume false` keeps its meaning. **Orchestrator's approval.**
- 156-176, 234, 814 keep passing (refused by the string/annotation, tokenizer or comment rules).

## 6. `lint_mutate.py`, and Part D

- New classes, prefix `least-`, `LEAST_CLASSES = frozenset(c for c in CLASSES if c.startswith("least-"))`
  (by prefix, like `RO_CAST_CLASSES`, so no index slice moves; insert the names in `CLASSES` right after
  `"loop-test-dropped"`, outside every slice and 44 lines from S15's hunk; never at the end, which is
  `LEND_CLASSES`' open slice): least-guard-dropped, least-guard-weak, least-bound-op, least-witness-op,
  least-witness-range, least-witness-field, least-inner-bound, least-split, least-var-moved, least-var-doubled,
  least-var-dropped, least-lm-assigned, least-lm-other, least-between, least-doubled, least-binding-first-slot,
  least-reason, least-bare-inhale, least-marked-row, least-in-wf. Generator `least_mutants(lines, meths, classes)`
  and the frozenset beside `call_mutants` (S15's hunks start at 1668); dispatch in `generate` at the end of its
  dispatch block (40+ lines from S15's 5073). `test_lint_mutate.py`: a class test on a `testdata/least` fixture
  (counts per class, all refused).
- **Part D:** callee atom owned (its `requires` row's `acc` has no amount): the window starts at the first row of
  the contiguous run of marked rows (and their `if (g) {` / `}`) over the base directly above the shape row;
  T and N assigned before THAT line; an owned marked row over the base AFTER the shape row is refused (old order).
  `call_mutants` finds the same start; class `orderd-row-behind-shape` (prefix `orderd-`, `generate` calls
  `call_mutants` when `classes & (CALL_CLASSES | ORDERD_CLASSES)`). Existing fixtures with owned atoms at offsets in
  the old order (testdata) must be found before Part D's commit: a fixture that must change is a report first.

## 7. Notes for others

- il-analyst: the lint holds emit.cpp to exactly this text: consecutive lines, one indent, no comment lines, the
  comment byte for byte, `T` = the receiver, `lm` numbered per method with no reuse, the binding right after.
  A base or count that is not a `__<n>` name or a literal (a `LIT_k()`, a `loc(GB_g(), 0)` as base of a whole
  global's rows) is refused: if the lowering would use one, say so.
- il-analyst-T: every self-test `.vpr` is linted; a `drop_assert` case that drops the marked row of a statement's
  leaf and field is refused by 2.4 (intended by item 7(2)); such a case needs a word before it is written.
