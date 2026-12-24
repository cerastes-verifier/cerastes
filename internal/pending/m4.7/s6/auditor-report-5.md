# Re-read A2, M4.7 session 6: Part A's corrections (record 0076 item 20)

Read: `git diff refs/tmp/m4.7-s6-a1 refs/tmp/m4.7-s6-c12 -- src internal/encoding.md`; binary `frozen/a2` (sha256 87e21d93..., matches SHA256SUMS). 02:48Z to 03:05Z, 2026-12-24.
[R] read in code or in output of this session; [I] inferred. Paths under `S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`; source lines of `S/a2-wt/src/backend/encode.cpp`; probes `S/audit-a2/p/`.

## Verdict

**No blocking item. The three corrections do what they say, and I found no wrong program accepted.** One should-fix in the code's reach or the record's text (item 1: the record's "one difference" is not the only one), one test whose expected line is wrong at c12 (item 2, already known to you).

## Blocking
None.

## Should fix

1. **The record's sentence "the emitted Viper is that of the program that writes the local itself, with one difference" is false for a POINTER argument in the owning world: that program is refused, with a message about a variable the user never wrote.** Fail closed.
   - `insert_unfolds` (37149) puts at `mark` the `unfold` of every list variable, the reader-made local that is itself the call's tree argument included (`list_derefs`, the `Call` arm). That `unfold` then stands before the local's declaration, and `check.cpp` refuses it.
   - Program [R]: `x_plain.c` L34, `tree_tag(b->plain, 3);`, where `tree_tag` requires `t != NULL && cerastes_owns_block(t)`. a2 and a1: `use of a variable that is not declared here`. Before Part A (`frozen/s2`): the plain "an argument of "tree_tag" ... is not a constant or an unmarked variable".
   - Hand-written twin `x_plain_hand.c`, `struct tree *a = b->plain; tree_tag(a, 3);`: **verified** (Silicon, C23).
   - Same refusal [R]: `tree_tag(i ? t : u, 3)` (`w_own.c`, twin `w_own_hand.c` verified), `*pp` (`x_deref.c`), `a[1]` (`x_elem.c`). C++20 checked for `i ? t : t` (`x_cond.c`). A callee whose contract is `t == NULL || cerastes_owns_block(t)` is not affected (`x_ret.c`, `j_own.c` k1).
   - Older than Part A for item 11's link: `tree_tag(t->left, 3)` (`x_link.c`) gives the same message on `s2` [R].
   - Needs: either the `unfold` of a variable declared among the statement's own statements goes directly after that declaration (the others stay at `mark`), or a refusal in the encoder's words and a line in the record and in `encoding.md`. Either way a test: none of the tree holds this message [R, grep of tests/, doc/, internal/].

2. **`tests/memory/negative/pred_arg_reject_default_argument.cpp` expects L30; the tool reports L20** (the default argument, in the callee's declaration) [R]. Its `Pins:` text ("it is refused at the call") is wrong too. Your state file has this as question 160 and test-mutator-b has an `@ L20` draft; at c12, c13 and l1 the file still says L30. The other four `pred_arg_reject_*` files report exactly their expected lines [R].

## The four questions

1. **`generated_default_arg`: sound.** EDG sets it in one place, `copy_default_arg_expr` (il.c 24476), on the top node of the copy one call holds, conversions inside it, and every implicit default of a call comes from there; new nodes start FALSE (il_alloc.c 3724) [R].
   - Refused [R, `da.cpp`]: a default under an explicit cast, under an implicit `int` to `short` conversion, in parentheses, an array element, a nested default (`inner()`), two defaults after a pure read the user wrote, in a `return`, an initializer and an assignment. A default member initializer is refused at the struct.
   - Accepted [R, `da_ok.cpp`]: `3`, `nullptr`, a `constexpr` and a `const int` variable; Viper identical to a1. `gc + 1` is refused by `check.cpp`.
   - Items 11 and 15 do not read a default either: `gl->next`, `gl`, `&gl`, `&gl->next` are refused (`da_link.cpp`, `da_place.cpp`), and EDG refuses a local, `static` included, in a default argument [R].
   - On something the user wrote: not seen (`da_ok.cpp`: explicit arguments for defaulted parameters are read as before). If it happened it would only refuse more [I].

2. **Pending locals: none lost, misplaced or declared twice; the internal error did not fire.**
   - By reading [R]: only a call in `item11_calls` that is also in `standalone_calls`, or a `fold`/`unfold` of a cell local, makes one; the declaration, expression-statement, assignment, store, `return` and `fold` paths each flush or clear on every exit. Conditions, `switch` operands, `for` steps, `check`s and ghost statements never enter `item11_calls`. A return's landing is made in the lowering and reads no IL again.
   - By running [R]: about 105 small programs, a1 against a2, C23 (36 of them also C++20): 14 stores of a result into a member, converted or not, a refused sibling after a pure read, declaration lists, `for` init and step, `switch` with fall-through, labels and `goto`, `else if`, macros that repeat the store, ghost declarations, assignments and lemma calls, item 17's copies, returns inside a loop. Same exit code everywhere, Viper identical wherever there is one, no internal error.
   - 1084 tests that are not rejections, of `tests/memory` (every one with `CERASTES_PREDICATE`, or with an owning link and an `->` in an argument list; one mode each, 12 in C++20): Viper byte-identical between a1 and a2, no internal error [R].
   - The converted store now has one message, the encoder's [R]; `ToBool`, `BoolToInt` and `Convert` results are all refused there.

3. **The record's text on the order:** what it says is true [R, Silicon C23]: `k_alias2.c` has no error at the read (L36), its hand-written twin has `permission` there; `pred_arg_owning.c` verifies and `pred_arg_owning_wrong.c` fails at L51 as expected. The acceptance is limited to the node the call opens: with the call on another node the read is `permission` (`z_other.c` L36), and after `tree_dispose(t)` it is `permission` (`z_fail.c` L35). What is false is "one difference": item 1.

4. **Nothing else changed in `src`:** the a1 to c12 diff there is `encode.cpp` only (31 lines), and `src` at c12's parent equals a1's parent [R]. `encoding.md`: one line, accurate, but it lacks item 1's consequence. No `inhale`, `assume` or axiom added [R].

## Notes

3. The refusal of a default argument stands at the callee's declaration with no word on the call, and identical reports are merged, so several calls give one message (`da.cpp` t10, t11). As before Part A.
4. The guard compares `reported_count()`, and `report_at` drops an exact duplicate (diagnostics.cpp 258): a statement whose only report was a duplicate would get the internal error too, on a program already refused. No path reaches it [I].

## Not determined / not run
- C++20 with Silicon; `run_tests.py`, the lint, the self-test, `check.sh`; the other mode of the 1084 tests; accepted tests outside `tests/memory`; the builder's 5834 rejection texts.

## Runs
- Silicon through `memrun`, at most two at a time, C23, 9 runs: `pred_arg_owning.c`, `pred_arg_owning_wrong.c`, `k_alias2.c`, `k_alias2_hand.c`, `z_fail.c`, `z_other.c`, `w_own_hand.c`, `x_link_hand.c` (encoder accepts it; it fails later, L33, for a missing `CERASTES_FOLD`), `x_plain_hand.c`.
- The rest through the regeneration hook, at most three at once. No process of mine is left. Nothing written outside `audit-a2/`.
