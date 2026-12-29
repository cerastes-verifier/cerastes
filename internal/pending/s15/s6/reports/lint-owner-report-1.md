# lint-owner, report 1 (S15 session 6)

**Item 1 (the gap) is done. Item 2 (Part E's rules) is implemented as far as the texts allow. One thing needs your decision now, before the lowering is written (A).**

## A. The decided words are not enough for member arrays
"The E word on every head with a witness of an outer structure" does not tell the lint WHICH member holds E: no line of the Viper names the element type of a member array (`alloc_struct_1_shelf` has only shapes).
With two member arrays of different element types and equal shapes (`struct a {const int x; int y;}` and `struct b {int x; const int y;}`) the lint could not tell which leaf is `const`, so it would accept a freeze of the wrong leaf.
**Proposal (what I built):** the OUTER type's own word lists the elements' `const` leaves through the member, path = member index then the leaf's path in the element: `struct_1_shelf=0_0:int`.
The grammar is unchanged; `const_place` already yields exactly these paths; no text a program has today changes (such a struct is refused today). The lowering change is in `const_leaf_words` (`src/vir/lower.cpp` 1045: descend into a member array of structures when `has_const_leaf(element)`).
E's own word then stands only where E is named: `fz_carr_<E>`, a witness `=<E>` (params, `program_start` of a global array). `il-analyst-L` needs this; I have no SendMessage, so please pass it on.
Also for `il-analyst-L` / the lowering: (1) a member array's freeze call passes a `fz__` temporary bound once, as `fz_arr_`/`fz_sarr_` do (the hand texts pass `loc(member(v_s__0, 0), 0)`; the lint refuses that);
(2) before the call, the `assert forall .. acc(..)` value and flag rows of every `const` leaf (`internal`, `insufficient.permission`), and at an exit the exact row `perm(..v_T) == write / 2`, all as the `fz_sarr_` path does;
(3) `fz_carr_<E>`: the name is `fz_carr_struct_<k>_<tag>`, text = `freeze_sarr_text` over E's `const` leaves (all requires, all halves, all values), as `S/hand-r/mk.py` has it.

## Item 1: `lint_gcall.c`
- Cause: a row's place started from a temporary (`t__0 := loc(GB_g(), 0)`, bound for the array member's lend), which the `const`-leaf rule did not follow.
- Repair: `const_place(.., bound=)`: an untyped expression is read as the text of a temporary with exactly one assignment in the method, above the row. Default deny otherwise. It only turns refusals into accepts.
- Run: `lint_gcall.c` and the `later/count/*.c` programs (frozen base) all lint clean; HEAD's lint refused `lint_gcall`, `e1w`, `e2` and two probes of mine (nested structure, two globals).
- Tests: class `ConstLeafTempRootTests` (3), new fixtures `scripts/testdata/part_sp/cm_lend_member.vpr{,.map}` (new files outside my four: say if that is wrong); mutant class `cm-row-temp`.
- **For test-mutator:** `e2.c` can become a test now (copies: `S/lint-owner/e2.c`, `e1w.c`). NOT verified with Silicon by me.

## Item 2: rules built (lint_viper.py) | fault it stops | mutant or check
- `fz_carr_<E>` by its exact text made from E's word; called; no trusted tag | a freeze that takes a non-`const` leaf, misses one, halves short, or assumes its `ensures` | `freeze-method-*`, `freeze-sarr-flag-dropped`/`-hole`, `cm-word-*`
- the call: only as a freeze, E = the local array's element type, every word entry a leaf, count = the allocation's | wrong `fz_carr`, short count | `freeze-count-*`, `freeze-type-swapped`, `freeze-call-*`; hand text `r3_w_short`, `r2_w_short` refused
- a local array or a member array of such a structure with no freeze is refused | a freeze the lowering forgot (silent with a missing exit row) | `freeze-dropped`; `r2_w_nofreeze` refused
- `program_start` at no more than `write / 2` of an element's `const` leaf, the trusted text saying so | the silent site | `cm-global-write`; `r1_w_psWrite_mainstore` refused
- contracts and loop rows: each leaf's own amount; a caller's range rows' half read off behind the freeze rules (`ConstLeaves.taken`) | a half on a mutable leaf, two amounts in the two lists | `cm-atom-*`, `freeze-loop-row-amount`
- `const_word_table`: an `fz_carr_<E>` head requires E's word; `const_word_evidence` reads `alloc_arr_<E>` where there is no `alloc_<E>`.
`lint_mutate.py`: `FZ_CALL`, `FZ_METHOD`, `fz_sarr_mutants` and the `cm-` freeze calls take `fz_carr_`.

**Cannot see:** whether a named leaf is `const` in the C++ type (only the word says so); a caller's range row weakened to `write / 2` on a mutable leaf (the call's precondition is Silicon's check of the amount); the pointer constants of an element beyond what the existing rules read (not looked at yet).

## What was run
- Prototype on il-analyst-L's hand texts (`S/hand-r/`), with words and position maps I synthesised (`S/lint-owner/e/words.py`): `r1`, `r2` (member array, with proposal A), `r3`, `r5` lint clean; 0 survivors of the `cm-`/`freeze` mutants on them (`e/survivors.py`). These are not the tool's output.
- New lint over the 372 files of `S/base/vpr` that carry a `const` word: all clean.
- Classes green: `ConstLeafTempRootTests`, `ConstMemberTests`, `TestFrozenLocals`, `TestFrozenArrays`, `StringFzTests`, `CmClassTests`, `TestFreezeClasses`; `TestFreezeSarrClasses`.
- **Not run:** the other classes, `run_selftests.py` (your Commit 10L), the lint over the whole corpus.

## Open
- Unit tests, fixtures and mutant tests for the Part E rules: need the tool's real output (after the lowering). State: `S/lint-owner-state.md`.
- No counsel calls.
- Note, not mine: an untracked directory `W/--help/` (self-test Viper written at 10:39:30 local; some run took `--help` as its output directory). I left it; it should be removed before a commit.
