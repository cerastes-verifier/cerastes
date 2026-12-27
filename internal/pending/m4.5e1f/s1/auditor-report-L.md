# Audit L (Opus), M4.5e1f session 1: the Viper lint of Part A

Tree: AW = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/l1-wt (ref refs/tmp/e1f-s1-l1, 1262f0b77a), against 207d71e43d; oracle: base-wt's lint. 19:34 to 19:59 New York, 2026-12-26. S below is /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1; LV is AW/scripts/lint_viper.py. My scripts: S/auditor-l/.

## Verdict

**No.** I found no text with an `inhale` or an `assume` that lint and token table accept and that is not a statement of record 0081 item 1's form, and none whose formula can cut a path. **No blocking issue.** Two should-fix: one is in D5 (`element_row_at_offset`), not in `lint_least`.

Why the barrier holds, as I read it and tried it:
- An accepted `inhale` line equals, character for character, the line written again from its parsed parts (LV 27179 to 27241). So bound, witness, receiver, field and count cannot disagree, and an inner bound is a literal of at least 1.
- Its names stand nowhere else (the sweep at the end of `lint_least`), and one number belongs to one statement of a method.
- The token check parses with Silicon's own parser: a statement starts its line, one per line, and the lint's code view is what Silicon tokenizes. An `inhale` that Silicon sees is therefore one the default deny sees.

## BLOCKING

None.

## SHOULD-FIX

**S1. D5 loosens the offset check for two-binder rows in the callee's body.** LV 13631 (`element_row_at_offset`), 19172 (its use), 15696 (rule L1, which should catch it).
- `element_row_at_offset` accepts an `assert` row at any offset K of the offset grammar. L1 ties a body row's K to the `requires` atom's K, but it parses only one-binder rows (`parse_range_quantifier_full`, `parse_leaf_row`), so it never reads a row with an inner binder.
- Evidence, on testdata/least/element_array.base.vpr: in `f_peek_elem__0`, rows 93, 94, 99 and 101 (leaf `a`) with `p_i__1` replaced by `7`, `amt_0`, `(p_i__1 + 1)` or `v_i__1` lint clean, all four together; with `7` also each one alone. The same edits on the one-binder rows of leaf `n` are refused by L1. The base lint refuses every two-binder row at an offset.
- The tree's own mutator shows it: class `loop-assert-bounds-differing` has 4 survivors on that file (lines 93, 94, 99, 101).
- Not unsound: these rows repeat the `ensures`, which Silicon checks itself. The cost is that a wrong offset written by the encoder there would pass the lint.
- Fix: let L1 also read `parse_index_row` rows (first range against `gate[x]`), with a twin in `ElementRowAtOffsetTests`.
- Elsewhere D5 is tight. A changed K in the callee's `requires` or `ensures`, a changed inner bound in any callee row, another member or field there, a count other than one slot, `t__3 := 1` moved, dropped or put inside an `if`, and a changed K at the call are all refused. At the call, a wrong inner bound, member or base lints clean, as it does under the base lint for the zero-offset form.

**S2. The battery does have clean mutants, and the record says it has none.** Record 0081 T-L: "No mutant of the battery is expected to survive".
- S/lint-owner/battery-tests.log: 9 files, 2,828 mutants, **2 clean**, both `call-dropped` on range_least_loop_body.c23.vpr. (The 12-shape log now reads 2,812 mutants, 0 clean, not the 2,601 in my call.)
- Reproduced: with the lend's call (line 219) dropped, both statements stay accepted, because `_least_rows` (LV 27252) takes the first call of any method as the row's call, here `f_abort__4()` at line 222.
- So item 7 (2)'s "in the same call" is not checked: the call need not take the binding's amount or the statement's base. The statement stays satisfiable, and the base lint also accepts the same text without the statements, so nothing is lost against the base.
- Fix: word it in T-L and item 7 (2), or require the statement's base or the binding's local among the call's arguments.

## NOTES

1. **Count literal 0** is accepted (`_LEAST_NUM`, LV 27131), also with the marked rows at 0 while the call passes `t__3`. Item 1 says "a positive literal". Harmless: the guard is false, `lm` is free and only checks read it. `[1-9][0-9]*` for the count would match the record.
2. **Accepted, and the statement stays satisfiable:** the marked row inside `if (false) { }`; the marked row at amount `none`, `write` or `amt_0`; the amount reassigned after the binding (`t__4 := write`); the least bound to another `Perm` local; one leaf and field stated twice with both numbers in the binding. The base accepts the `if (false)` row, the reassignment, the never-assigned amount and marked rows with count 0 as well.
3. **The lint does not check item 2** (that the function holds a keeping call). T-L section 3 says so; it is sound.
4. **Loops with a write are still refused by the lint.** `owns(p[i])` over a structure with an array member, in a function whose loop writes the element: 5 refusals (invariant rows; S/auditor-l/p/wloop_elem.c). Fail closed, and D5 excludes `invariant` on purpose, but a test of that shape would turn the check red. The read-only loop lints clean.
5. **D5 admits three binders too** (`len(ir.binders) < 2` is its only limit); the encoder rejects that contract today (`unsupported_annotation`), so nothing emits it.
6. **Weakenings re-run:** 1, 20, 38 and 41 are killed now (their old logs are stale). 5, 36 and 37 survive. 5 and 37 are covered by a later comparison (the canonical line; `ir.ranges[0]`). 36 (the one-binder guard) I did not settle.
7. Your three questions. (a) Every problem in the list is a refusal: `main` prints each and exits 1. (b) Both returns of `lint_vpr` go through `least_default_deny`, on the text as written. (c) The two silent `lint_least` runs are covered by the reporting run in `_lint_vpr_once`, which reads no table, so no variant can clear its refusals.
8. Tests: test_lint_viper.py 217 now expects exactly one problem, with the right text. The token tests keep a refusal for `assume` and for the glued forms.

## What I ran

- 21 stray-assumption and lexical forms in another method (tagged, glued to a digit, split over lines, after `;`, in braces, tab, no-break space, byte-order mark, annotation, other keywords): all refused. In comments, NEL, U+2028 and NUL lint clean, and Silicon's parser reads them as comment too.
- A stray `inhale` or `assume` at a random line of 397 emitted files (23 with a kept walk, 9 with return unfolds, 1 with two tables): 397 refused at that line.
- Fuzz of `lint_least`: 6,023 mutants, 655 with an accepted statement, each distinct one evaluated over small models by my own evaluator: none unsatisfiable. (The evaluator does flag `<` for `<=` and a dropped guard.) Matrix had only 40 mutants.
- New lint against base lint on the text without the statements: 147 cases from a1/vpr, 142 identical. 3 differ by D5's rows, 2 because a dropped marked row is now refused.
- Backward `goto` round the statement, a landing, 11 other method names, stray `lm`/`lw` names, map rows on the statement's lines: refused.
- The battery on scalars.c++20: 197 mutants, 0 clean.

## A departure from the call

I ran **five verifier runs outside `memrun`**, and not for a surviving text. I wanted only the emitted Viper of my probe programs and set `CERASTES_JAVA=/bin/false`, which did not stop the driver. They ran one after the other (elem_expr, elem_zero, kept_loop, loop_elem, wloop_elem); elem_zero was cut off by my 60 s limit, so its result is unknown. No process of mine is left; the verifiers I saw running belong to Audit A and the m5b session, and I did not touch them. At times up to three of my single-job lint processes ran at once.

## Not checked

- A call with a statement inside a kept walk's loop body, outside the step: the post-check (LV 27546) covers only lines the walk reads.
- The full 12-shape battery, `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` and the corpus test of the token table: read, not run.
- Files with two structure tables beyond one random case.
- The emitter and record 0081's proof (Audit A). No accepted statement was given to Silicon.
- Parts C and D: not in this diff.
