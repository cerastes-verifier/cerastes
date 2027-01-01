# A5 evaluator: state at hand-back

Scratch: `build/s10/eval/A5/` (`run.sh <batchdir> [files]` runs the bench and prints one line a program, `V=1` adds the native
lines, `ATTACK_OPTS` is passed on; batches `b1`, `b3`, `b4`, `b5` (strict flags), `b6`, `b7`, `b8`; sweeps `sw1` (C against C++
values), `sw2` (const array freeze)). Kept: this directory (`ledger.md`, `handback.md`, `programs/`, `programs/sw/`; `findings/`
is empty).

## Done
24 hypotheses: 0 refuted, 15 held, 3 held in part, 6 not reached. 33 single programs and 3 sweeps (35 + 19 + 22 variants), nine
reruns with both strict flags. No lint refusal on a verified program, no internal note, no tool failure, nothing "not measured".

## What I learned about the code (for a successor)
- A predicate loop is isolated by refusals (`src/vir/check.cpp` 17040-17230; the lowering's backstop `src/vir/lower.cpp`
  37764-37822): no atom in its invariant, no cell local in the function, no literal or read-only group in the function, no global
  in the entry function, no `owning` local or global. So most of the dossier's pairs "predicate loop + X" cannot be written; what
  stands beside an instance is plain locals and the by-reference cell of record 0076 item 23 (`owns(*n) && nodes(*n)`), which I
  did not attack.
- An ordinary loop does not carry an instance; Silicon gives the frame back at a jump out of a loop, so the end rows of a `return`
  inside such a loop see the list (kept Viper of `x1`, method `f_f__4`).
- A function type's contract and a bodiless function's contract may not hold a user predicate (`unsupported_annotation`), so a
  callback cannot take a list by its predicate; through `owning` members it can (`tests/memory/own_walk_callback.c`).
- Instance measures do not survive a call that returns the instance (`p7`): the termination row is Silicon's.
- `--strict-*`: every branch in `src/backend/encode.cpp` is `if (strict) reject`, or an `allow_*` that only a strict refusal reads.
- Integer and enumeration rules are the stricter of the two standards in both modes; types (`sizeof`) follow the mode.
- Dead pointer values after a predicate loop's `free` or a consuming callee are `lifetime` at the use.

## Second part (the coordinator's list)
Batches `c1` (by-reference cells), `c2` and `c3` (wand forms, walk in walk, list loops; `c3` is `c2`'s K2 programs on a predicate
without a value clause), `c4` (ordering, chain). 28 hypotheses now: 0 refuted, 24 held, 1 in part, 3 not reached. 53 single
programs in all. Learned:
- On a predicate with a value clause (`nodes_count(n->next) < INT_MAX`) a walk with a bare `CERASTES_KEEPS()` is `fold` at the
  clause: use the clause of `tests/memory/pred_walk_count.c`, or a predicate without a value clause, or every program fails alike.
- A store through the by-reference cell inside a predicate loop is refused (`unsupported_statement`); a store by name to an
  item-17 local is accepted and checked (`leak`).
- A loop with two owned lists in its invariant needs a written measure (`missing_decreases`), so reversal cannot be written.
- Quantified `wildcard` stands only in the `requires` of Viper functions over byte ranges; no emitted function's `ensures`
  applies itself.

## Not reached (a successor's list, best first)
- H01 (a K2 body that folds the cursor's node before it moves): argument only.
- H19 and the Silicon reports #1039, #1016, #656, #573 against kept Viper; H18's program.
- List loops that remove or insert nodes; a K2 walk with `continue` under a getter measure; a second walk while a list is lent.
- An ordering in an invariant or a `CERASTES_KEEPS` clause; more chain forms of 0087 (H14 has one program).
- Each strict flag alone; programs that verify under the flags; `--msan` (never used).
