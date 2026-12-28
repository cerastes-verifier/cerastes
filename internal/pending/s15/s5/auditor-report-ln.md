# Audit LN (Opus, 2026-12-28, 20:55Z to 21:17Z): Audit ML's fixes and `ro_result_split`, snapshot ln = 6907fe3af2 (lint_viper.py 6022a843285e, the hash of LINT8-READY's new block)
**Verdict: nothing blocking. B1, S1 and S2 are closed as far as the text can show them, and `ro_result_split` accepts a statement that does nothing.** One limit stays under B1 (the flag, already an admission). Two small gaps in the mutant classes (should fix), five notes.

[R] = run or read by me; [I] = inferred. **No Silicon run.** The new probe texts are from `frozen/m5` through the silicon_timeout hook. `x/*.py` the edits, `src2/`, `g2/` the new probes and their texts.

## (1) B1: closed for a one-place fault in the text [R]
`_freeze_problem` takes the word's leaves only when every row and call entry says "the `const` members of `", every leaf only when all say "the `const` object `". Applies where the type has both kinds of leaf.
| edit (`x/b1.py`) | edits | clean |
|---|---|---|
| a `const` object left with a members-only freeze, exits at `write`, messages kept: a local, a parameter's copy, a mutable scalar, `fz_arr_`, `fz_sarr_` | 13 | 0 |
| whole freeze, one message says members / all say members | 57 / 13 | 0 / 0 |
| members-only freeze whose messages say object / name neither | 10 / 10 | 0 / 0 |
| a `const` object's members-only freeze whose messages name neither | 13 | 0 |
| members-only freeze, one message says object | 57 | 2, both the entry of a statement the edit deleted, so the next row's case |
| members-only freeze of a `const` object AND all messages say members | 13 | 8 |
- `fz_sarr_`: my generic edit left the element exits at the half, so I repeated it with them at `write` (`x/sarr.py`, `x/last.py`; a local, a parameter, a nested `const` structure): refused, with the B1 text first.
- The last table row is the one way to name the wrong set and pass: `Var::frozen_members` wrong writes message, leaves and exits together (lower.cpp 6527, 6648, 6671 in m5-wt). It is the owner's admission (b). The 5 of 13 refused there are the `fz_sarr_` ones, refused for my incomplete edit, not by a rule: count them as open too [I]. The nets are must-fail tests: `const_mem_const_object_store.c` (local) and the new `const_mem_param_const_store.c` (parameter) stand in ln [R, read; verdicts not run by me].
- Audit ML's `fz.py` on 6 texts: 142 edits, 0 clean. Its `cobj.py`: the 4 clean B1 edits of lm are refused. Still clean there: the whole freeze of `const struct plain` (no `const` member) dropped with its exits; same in lm, record item 13's admission.

## (2) S1: closed [R]
`x/s1.py`: the half of one leaf in a list that holds the block's liveness in full, in 46 texts: 84 scalar leaves and 8 range leaves, 0 clean. With them: `free`, `malloc`, `owns_block` with and without a body, under `p == NULL ||`, a nested leaf, a `const` array member, an `owning` result. By hand: a contract type's `fnptr_ext_` and `fnptr_call_` (12 more, 0 clean) and a predicate's node: refused.
Audit ML's `uaf.py` and `misc.py`: every edit it found clean under S1 is refused.

## (3) S2: closed [R]
- `disp.c`, `disp2.c` (two structures, nested, arrays) and the two fixtures: 0 reports.
- 16 edits of `cm_dispatch` (`x/s2.py`) and 4 of `disp2` (`x/last.py`): a store behind the copy-in (direct, by a temporary, in a branch, through a second name), a second store in it, a wrong or missing part, a half at the exit, a freeze, a fill, an `inhale`, the address given to a call: refused. Clean: an exit that lacks a leaf, or no exit at all; that only drops permission.
- "In `fnptr_call_<k>` alone": the same unfrozen local in `f_main` is refused; so is that method renamed `fnptr_call_7` (no `fnptr_ext_7`).
- The function does not check that the local IS an argument's copy, nor that its exits are at `write` (its docstring says both). Record 0076 item 5's rule on a dispatcher's statements and arguments does the first, the "no accepted freeze" rule the second.

## (4) `ro_result_split`: sound [R text, I meaning]
Exact text: the whole line `if (t__N == loc(GB_K(), 0)) { }`, K a tagged read-only block, `t__N` a target of an `f_` call directly above (blank or comment lines and other empty splits between).
- An empty body assumes nothing and both branches go on, so I found no wrong text that gains by it. Dropping or doubling it is clean and harmless; a K the file does not declare is clean here and fails in Viper [I].
- Refused (`x/rs.py`): `!=`, an `else`, a body with `assume` or `assert`, another offset, the liveness cell, a conjunct, `while`, before the call, an `assert` or a temporary between, inside a branch, a `fnptr_call_` above. The taint stays: a store, `inhale`, `assume` or `exhale` through `t` or a copy of it is refused.
- It skips only the line's own place check (`ro_body_line_problem`); it takes K of any kind, a scalar or structure too, which `ro_alias_split` already took.

## Other changes in the diff [R]
- `_fz_want` now ignores the counts of an exact element row: safe, `_frozen_exit` refuses the row one short, one long, empty, from 1, at `write`, or gone (7 edits, 0 clean).
- `_const_contract` skips `program_start` clauses without `GB_`: 7 extra clauses and 2 extra conjuncts, all refused by the older readers. `ps.py` on 9 texts: 262 edits, 0 clean.
- Right texts: ML's 377, 0 reports; 277 of `m5/vpr` (`const_mem_*`, `const_member*`, the tutorial's `constants*`), 0 reports, `constants_find_error.c` in both modes with them. `ConstMemberTests` and `GuardedRowTests` (22), `CmClassTests` (2): OK.

## Should fix (tests, not soundness)
1. `cm-object-leaf` (lint_mutate.py, `cm_mutants`) edits a scalar leaf only: no class or unit test drops a `const` object's `fz_arr_` or `fz_sarr_` leaf.
2. `cm-block-half` edits a first-level scalar only: no class or test halves a range or a nested leaf beside the full liveness.
The rules hold for all four today; nothing would show it if that changed.

## Notes
1. S1 hangs on the liveness cell's exact text. In a function without a body the lint does not judge that cell of `owns_block`: at `write / 2`, `write`, `1/1`, respelled or gone it is clean alone, for a type without `const` members too, and then the half passes as well. Two places, and the first is older. `owns_block`'s own `.tok` cell in the same list would be a second anchor.
2. **An older false refusal, not Part M's:** `CERASTES_REQUIRES(f != NULL && cerastes_owns_block(p))` in one clause, over a structure with an array member, is refused at the `requires` line ("`forall` outside the shapes of decision 0059"), with and without `const`, in l3, lm and ln (`src2/fnp.c`, `fnp_nc.c`). A test with that shape would turn the lint stage red.
3. ML's other clean edits stay as they were (amounts other than none and the half in a contract without a body).
4. `lint-owner-c-report-1.md` still ends in the placeholder `PROOF_LINES`: its whole-suite proof is not in it.
5. The B1 message reads "are of the `const` members of" with nothing behind it; the local's name is missing.

## Not reached
Silicon on any text; verdicts of the new must-fail tests; the freeze edits over the other test texts; `ct.py`, `ps2.py`, `adm.py`, `dist.py`, `wf.py` on ln; edge freezes in a `switch` with changed messages. A first right-text run read C files by mistake and one `ps.py` run timed out; neither is counted.
