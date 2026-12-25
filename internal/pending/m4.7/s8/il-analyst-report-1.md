# il-analyst report 1: Part Q in VIR and the lowering (record 0076 item 24)

## Outcome
All three forms are built in `src/vir/` with self-test cases. Patches, each against the state after the one before (all against `caa3d2be2c`; [R] applying q0..q3 in order to HEAD reproduces the files of the tree byte for byte):
- `part-q0.patch`: the seal alone (`vir.h`, `vir.cpp`). The edg-backend's `q1b` calls it, so commit it with `q0b` or `q1b`.
- `part-q1.patch`: (i) `== NULL`, `selftest_cases101.inc` (new, `git add -N` done), its include and `define_sq_cases()` in `selftest.cpp`.
- `part-q2.patch`: (ii) `== f` / `!= f`.
- `part-q3.patch`: (iii) the getter, and the approved flip in `selftest_cases81.inc`.

## Evidence [R]
- Self-test of the final state: `5348 lowering cases ... 1662 rejection cases checked, 0 problems` (base: 5282 / 1642).
- Intermediate states q1 and q2 built apart (`il-analyst/stage.sh 1|2`, VIR + Viper + self-test only): `5293/1643, 0 problems` and `5321/1648, 0 problems`.
- `diff -rq base/st <st of the final state>`: only the new `sq_*` and `fnptr_pred_getter_reads_the_callback.*` files. No existing self-test program changed.
- Silicon (`run_tests.py -j 4` through `memrun`, on copies under `il-analyst/run1`): the final state's `sq_*` and the flipped case, `66 passed, 0 failed`; (i)+(ii) before (iii): `39` passed.
- `scripts/lint_viper.py` (the lint-owner's tree as of 18:38 local) over those 66 `.vpr`: `66 files clean`.
- Corpus, state q1 (`il-analyst/regen1`, the whole tree's binary with the encoder of that moment): every `.vpr`/`.map` of `base/vpr` identical; the only extra files are those of commit D1's new tests (tutorial, Audit J), MANIFEST and the lock differ.
- Corpus, state q3: see "Corpus at q3" below.

## What each step does
- (i): `MemberClause` got `op` (Eq/Ne) and `designator` (an `Expr`, null for a null pointer constant); not `fn` as the briefing proposed, because `fn_designator` gives the encoder the constant and no function pointer. The number is the constant's value; check.cpp requires it to be a number of the member's own type's `implementers`, the constant of exactly that type.
- Seal: `Program::seal_fn_types()`; after it `fn_convert` throws for a new number, a new implementer or an earlier site (stricter than asked; the orchestrator agreed). Case `sq_seal`; the "converted after the dispatcher's body" case is `sq_rej_converted_after_the_dispatcher`.
- (iii): `check.cpp` accepts by shape (`getter_shape`, `getter_value`, `getter_plain`, `getter_ensures`; an application only as an operand of `==`/`!=`, the orchestrator's `Result` included). `lower.cpp` needed two guards only: no `// cerastes:result` tag and no `__wf` range fact for a result of function type (`dec::range_of` throws on one, so a missed site is an internal error, never a range).
- The flip: `fnptr_pred_rej_getter_reads_the_callback` (a rejection) is now the lowering case `fnptr_pred_getter_reads_the_callback`. No other existing case changed.

## Cases per step (lowering / rejection)
- (i) 11 / 1: verify, guarded, calloc; must-fail `fold` (stored function, guarded), `check` (no clause), `uninitialized`, `null-dereference`, vacuity probes.
- (ii) 28 / 5: `==` and `!=` with `fold` over another function / null / unknown, `check`, `null-dereference` after `!=`, the type's contract only (`check(r == 2)` fails), a function only a clause names (verified; and one that breaks the type: `function-type` `[postcondition]` at the clause), two clauses, messages, the seal.
- (iii) 27 (with the flip) / 14 (+1 removed by the flip): result across `unfold`/call/`fold`, `postcondition` when changed, `ensures r != NULL`/`== NULL` with and without the clause, `r == g(p)` of the function that returns the callback and its twin, two holders, comparing and `bool` getters, a loop invariant, nullable predicate and the unguarded read (`null-dereference` in the getter).

## For the orchestrator
- No decision is needed from you.
- Worth a sentence on the page (behaviour, not a defect) [R] (`sq_get_compare` failed until the program unfolded): with the instance folded, a caller knows a getter's value only as far as the getter's `ensures` says, so `check(box_is_inc(p) == 1)` over a predicate that says `p->cb == inc` needs an `unfold box(p); fold box(p);` first. Same for an integer getter today.
- Also true and pinned: a getter of a callback over a nullable predicate cannot have `ensures r != NULL` (`p == NULL` gives null).
- check.cpp refuses (internal errors, the encoder's texts are the user's) also: the direct form over a callback, a K application in ghost code, as an argument of a lemma or of another application, in a value clause.
- The encoder's side (`src/backend`) is the edg-backend's; I did not read or check it.

## Corpus at q3
[R] `il-analyst/regen3` (the whole tree's binary of 18:54 local, encoder q3b included; `-j 8`): 16104 expected, **15902 written, 202 MISSING** (102 sources). Every file that was written is identical to `base/vpr` (only MANIFEST and the lock differ, plus D1's new tests).
The 202 are **refused by the encoder**, not by VIR: e.g. `doc/modules/ROOT/examples/annotations/ghost_getter_check.c` L21, `#cerastes-pure_function` "node_values" cannot be read ... "its value holds a pointer to a function other than as `p->m`" — a getter with no function pointer (`cerastes_seq_empty/concat/of`, a self-application). Still so with the 19:10 local build. **This is a regression in part-q3b: (iii) must not be committed with it.** Sent to edg-backend (SendMessage) with the repro. The list: `il-analyst/regen3.log`. After his fix the corpus proof has to be run again (mine covers the 15902 only).

## State
No process of mine is left running. Times: started about 23:24Z, done 00:11Z (Dec 24-25).
