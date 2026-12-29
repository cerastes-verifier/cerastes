# T-P, lint survey: the lint's third form of `lint_least` (lint-owner, M4.5e1f session 2; 2026-12-29 03:2xZ)

Tree: W at 9591cb2729, `scripts/lint_viper.py` 39,114 lines, unchanged. No prover, no build, no repository file changed. Lint runs in process only, CERASTES_JOBS=1.
Scripts and texts: S/lint-owner/{model.py, run1.py, run2.py, run3.py, model/full.vpr(.map)}. The model is `planning/loop/loop_after_keep.vpr` (the pin's emission at
437e6667b9 with its map; lints clean here) with record 0081 item 6's text written into it in the EMITTED one-`inhale` form, map lines shifted. It is not the lowering's output.

## 1. What refuses the text on the base, one by one

12 problems on the one-loop model (values and flags of one scalar range place). The hand file `loop_after_keep.min.vpr` itself (two inhales, tag 0080, no map): 15, the same rules.
Token check: nothing new (`kw inhale` is in allowed.txt; no `kr_` name is refused).

| Lines | Rule | Text of the refusal (short) |
|---|---|---|
| the two `var lm`/`var lw` pairs, both `inhale`s, the `kr` binding (7) | `lint_least` sweep; reason from `_least_rows` | "no call follows the binding over the lines of a call's rows" |
| the `kr` binding | `lint_perm_locals` | a snapshot is `perm(..)`, `none`, `write` or a conditional of those |
| the two `inhale`s | `lint_quantified_rows` | `forall` outside the shapes of 0059 |
| the two permission conjuncts | `lint_quantified_rows`, `_loop_conjunct` | amount is nothing or the method's own `Perm` formal |

The default deny adds nothing (every such line has a refusal already). NOT refused: the entry rows, `assert none < kr`, the back-edge rows.
`kr := amt_0` alone is refused too (`lint_perm_locals`: a formal may not be copied), so a view cannot leave `kr := amt_k` behind: the binding must be blanked.

**The view is enough:** statements and binding blank, every other `kr` read as `amt_0` (`assert none < kr` becomes `assert none < amt_0`, a check line that keeps its map entry): 0 problems.

## 2. What reads a loop's amount today

Probes on the base text (amounts at `amt_0`), all 0 problems: one or both entry rows dropped; the value conjunct dropped; one or both back-edge rows dropped; an entry row or
the conjunct at full permission; an entry or back-edge row at another local (`kl_`); the conjunct at field `d` beside the `d` one; entry rows over `[0, 1)`.
Also clean: `kr := write`, or `kr` never assigned, in entry and back-edge rows with the conjuncts at `amt_0`.

So the only rules that judge a range place's amount are `_loop_conjunct` (a `Perm` formal; or, for a heap array part, a snapshot `perm(X.f)` of `amount_snapshots`) and
`lint_perm_locals` (assignment grammar; not assigned inside a loop whose invariant names it). No presence rule covers a place's rows (`lint_loop_row_presence` is leak rows
only); `lint_offset_loops` reads bounds only; marked `assert` rows take any amount.

| Wrong `kr` | Which rule would be satisfied after a plain "substitute `kr` by `amt_k`" view | Unsound? | Third form |
|---|---|---|---|
| **assigned again in the body** | all: the view turns the second assignment into text no rule ties to the invariant. Today `lint_perm_locals` catches it (run V9) | **yes**: the head havocs `kr`; `acc(.., kr)` with `kr > write` empties the body | refuse: the name sweep allows ONE `:=`, the binding, before the `while`, never inside that loop |
| binding inside the body of the loop that names it | as above | yes | the binding stands before the `while`, in its block |
| least over another range, base or field than the rows | all (no older rule sees the statement) | no: the invariant is exhaled | tie each statement's (receiver, field, range) to rows |
| one place's `kr` in another place's row or conjunct | all (conjunct: any formal) | no | row head = the `kr` of the group that owns (R, f, range) |
| conjunct at `amt_k`, entry rows at `kr` | all | no: the program fails at the loop | refuse the mix |
| back-edge row dropped, or entry row dropped | all (no presence rule today) | no: Viper checks the invariant itself; the category changes | require all three (cheap; positive identification) |
| `kr` in a second loop, a call argument, a contract, `old` | a second loop: all | no, but not the design | sweep |

## 3. The third form (design)

Same `lint_least`, a third kind of group, chosen by the binding's target; the call and copy forms stay byte for byte.

**A. Range place** (`kr_`). Lines, one indent:
```
<the group's statements, consecutive>
kr_X := ((C > 0) ? ((L < A) ? L : A) : A)
assert none < kr_X
```
- `C` = every statement's count. `L` = a canonical min tree `((a < b) ? a : b)` whose leaves are exactly the group's `lm__n` (parsed, then written again and compared), optionally divided (below).
- `A` = a `Perm` formal of the method, or the entry's `amt_0` (the method holds `amt_0 := write / 2`; `lint_least` runs before `lint_entry_args`, so it reads that line itself).
- `var kr_X: Perm` once in the method; this binding is the only `:=` of `kr_X`.
- Forward to the loop: allowed lines `assert`, assignments, `var`, accepted `inhale`s, `if (..) {`, `}`, one-line case splits, `label lh_<n>` (new: the call form ends at a label), then `while`.
  Anything else (`exhale`, `fold`, `unfold`, `package`, `apply`, `goto`, other label, a depth below the start) ends the reading: refused.
- Before the `while`: for each statement, the marked row `assert forall .. { R } RANGE ==> acc(R.f, kr_X[ + addend ..])`, inside `if (g) { }` or not.
- That loop: the conjunct `invariant [g ==> ] forall .. ==> acc(R.f, kr_X)` for each statement; in its body, the back-edge marked row for each.
- Addends of the sum form: `((<cond naming block_of(B_o)>) ? kr_o : none)` with `kr_o` an accepted binding of the same field (or a formal for a place without least), bound before the row.
- No row or conjunct of this loop over a statement's (R, f, RANGE) has another head.
- Sweep: a `kr_` word stands in its `var` line, its binding, its `assert none <`, the heads and addends above. Nowhere else.

**B. Heap array part** (`kav_`, `kad_`): group of exactly ONE statement, binding `kav_X := lm__n` (exactly), then the existing `if (kav_X > none) { }`.
The reading goes to the `while` (not a call) and needs the marked row `acc(R.f, kav_X)` over the statement's range. The view puts back **`perm(B.f)`**, not
`perm(loc(block_of(B), offset_of(B)).f)`: `amount_snapshots` reads `perm(X.f)` of a variable only. The conjuncts and antecedents are then tied by the existing rules.

**Divisor / `M`.** Soundness does not depend on `M` (too small: the exhale fails; too large: a smaller lend). The lint needs the shapes fixed: `L`, `(L / M)` with `M >= 2`,
and, only if il-analyst takes it, `((block_of(B) == block_of(B_o)) ? (L / 2) : L)`. It will not check which `M` is right.

**View.** Blank the statements, the binding and the `var kr_X` line; `assert none < kr_X` -> `assert none < A`; every other `kr_X` -> `A`. Heap: blank the statements,
`lm__n` -> `perm(B.f)`. Then every older rule reads the base text. `walked` (the kept-walk post-check) gets the binding and all the tied rows.

**Default stays deny.** A group that fails any check is accepted in no part; its names are reported by the sweep and its `inhale` by the older rules.

**With the code:** `LEAST_GATE_RE`/`LEAST_WORD_RE` take `kr_`; `test_lint_viper.py` positives from the lowering's output and one negative per row of section 2's table; `test_lint_mutate.py`
and `lint_mutate.py` classes (kr reassigned, other field, swapped places, conjunct at `amt_k`, row dropped, divisor, heap view); `S/tools/lint_battery.py`.

## 4. What no lint rule can see

1. Whether the function holds a keeping call (item 2); a statement anywhere is sound.
2. A place that should take `kr` and was left at `amt_k`: it is the base text (today's false alarm only).
3. Whether `M` is right; whether `A` is the amount of the atom this place stands for (two formals are indistinguishable for array parts, whose bound base is not the `requires` receiver).
4. Whether the range is the one the C++ atom names (the statement is tied to the loop's rows, not to the source).
5. Whether `kr == amt_k` is provable where nothing was kept (the G programs), and the time cost.
6. Heap part: a least of `none` leaves the part unheld and NO row fails at the loop (there is no `none <` row), where today's slot-0 amount can give `permission` there. Sound (nothing is held), invisible to the lint.

## 5. For the il-analyst and the orchestrator (found while reading lower.cpp; not lint matters)

- **Whole-block heap parts** (`HeapArr::whole`, record 0065 item 19) take slot 0's amount too, but their count is `len(block_of(B))`: item 1 allows a local or a positive literal only,
  and `least_statement`'s form `offset_of(B) <= k` does not fit either (range `0 <= k < len`). Item 6 needs either a bound count local and a lint form for it, or slot 0 stays there (my suggestion: stays; fail closed).
- Section 4 item 6 (heap part's missing entry error): test-mutator's shapes 9 and 16 should record it.
- Question (b) of the il-analyst's brief, by grep: `.amount` of a `RangePlace` is read only at `range_row_amount` (31645, 31647, 31684) and the two conjuncts (35839, 35843). So a replacement there reaches rows and conjuncts only, which is what the form accepts.
