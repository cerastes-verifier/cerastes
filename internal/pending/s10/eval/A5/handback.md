claude-mythos-5-2

# A5 (Where the joined rows meet): second hand-back (the coordinator's five points; only what is new)

**Still no unsound finding.** `findings/` is empty. Totals now: 28 hypotheses, **0 refuted, 24 held, 1 held in part (H07), 3 not
reached (H01, H18, H19)**. 20 new programs (53 single programs in all), both modes, through the bench with `S10_SHARE=A5 S10_RUNS=2`;
no lint refusal on a verified program, no internal note, no tool failure, nothing "not measured". `ledger.md` and `state.md` are
up to date. New programs are in `internal/pending/s10/eval/A5/programs/`; scratch batches `build/s10/eval/A5/c1` to `c4`.

## 1. The by-reference cell of a predicate loop (H25): held
- **By a callee:** a belief about the cell kept over a loop of `push(n, i)` is `division-by-zero` at the claim; UBSan reports the
  run (`c2_byref_callee_changes_cell.c`).
- **Through a copy of its value:** `h2 = head; dispose_ref(&head); h2->value` is `lifetime`; ASan reports the run
  (`c4_byref_copy_then_dispose.c`).
- **By name:** `head = NULL` in the loop of an item-17 local is `leak`; the run leaks two blocks (`c5_byref_local_store_by_name.c`).
- **Through the cell, and on a `break` path:** `*n = NULL` in the loop is refused (`unsupported_statement`), with and without
  `break`; both runs leak three blocks, so the refusal is needed (`c1_byref_store_null.c`, `c3_byref_store_null_break.c`).
- The verifying form is `tests/memory/pred_place_loop_exits.c`. My own right twin was wrong as written (its invariant did not
  hold) and is not kept. An alias of the cell's ADDRESS cannot be written: a second `&x` that is no argument makes the local no
  item-17 local, which the loop refuses.

## 2. The wand between a walk and its give-back place (H26, H05): held
- A `return` out of an ordinary loop that stands between a K2 walk and its place: `leak` at the `return`; the run leaks two blocks
  (`w1_wand_return_in_loop_before_place.c`). The twin without the `return` verifies and runs clean (`w1t_..._right.c`), so the
  form is accepted and the report means something.
- `nodes_free_all(head)` while the list is lent: `permission` at the call and at the place; the run is a use after free
  (`w2_wand_free_while_lent.c`).
- A walk in a walk that clears the inner list's owner: `leak` at the store (`w4_walk_in_walk_drop_inner.c`; one program, no run
  shows it: its `main` passes an empty list).
- Not run: a second walk while the list is lent (record 0077 item 8 pins it as `lifetime`); a write into the walked part under a
  clause that carries values.
- **A correction to my first hand-back:** `p5_k2_keep_value.c` was weak evidence. On its predicate (with the value clause
  `nodes_count(n->next) < INT_MAX`) a walk with a bare `CERASTES_KEEPS()` is `fold` at the clause whatever its body does. The pair
  is rerun on a predicate without a value clause: `p5b_k2_keep_value.c` is `leak`, its twin `p5t_k2_back_value.c` verifies (loud
  by construction, like the K1 twins). `k2a_then_false_count.c` has the same weakness for its `fold` line; its
  `invariant-preserved` line is the false `then`.

## 3. List loops that relink (H27, H11's rest): held for two forms, reverse cannot be written
- A cycle (`n->next = n`): `permission`; ASan reports the dispose that follows (`l4_cycle.c`).
- A loop that replaces each node by a fresh one: `termination`; the run does not end (`l5_replace_fresh_never_ends.c`).
- Reverse: the right program and the one that loses the reversed part are BOTH refused `missing_decreases` (`l1_reverse_right.c`,
  `l2_reverse_lose.c`): a loop with two owned lists needs a written measure, and an owned list has no length. So nothing
  separates the wrong one from the right one; fail closed.
- Remove and insert: not run.

## 4. Silicon #1045 and #1046 (H28): no emitted text of the shape, by grep
Set: the 168 kept Viper files of my runs (`build/s10/eval/A5/**/*.vpr`; 164 function declarations), and the sources of `tests/`.
- **#1045:** no function's `ensures` applies the function itself. At the source the shape is pinned as refused:
  `tests/scalar/negative/reject_pure_contract_cycle.c` (`unsupported_annotation`); of 2,235 test sources with `CERASTES_PURE` only
  two negative tests have it. My own two-function cycle was refused by the front end for my spelling and shows nothing.
- **#1046:** `wildcard` stands in nine line shapes. Eight are unquantified (`requires acc(P_..(x), wildcard)` and `unfolding
  acc(P_..(x), wildcard) in ..` of getters, `requires acc(PW_..(x), wildcard)` of `pgw_`). ONE is quantified, in a Viper
  FUNCTION's precondition over a byte range: `requires forall k: Int :: { loc(block_of(p___a__0), k) } .. ==> acc(loc(block_of(
  p___a__0), k).v_schar, wildcard)` (`build/s10/eval/A5/b4/out/g1_group_loop_keep_literal.c/c23.vpr` lines 41 and 47). Every other
  quantified `acc` I saw carries one amount for all `k` (`write / 3`, or none written). I saw no row whose amount varies with the
  bound variable, which the report's "infinitely many amounts" needs.
- **Limits:** this is a grep over my own programs' Viper, not over the suite's, and I do not have the two reports' texts (no
  network): I matched the one-line shapes of `04-viper-pipeline.md` 128-132. #1039, #1016, #656, #573 are not assessed.

## 5. H14 and H21: held, one program each
- `h14_chain_free_middle_dangling.c`: a loop frees `a.b` and leaves the pointer, the chain is freed again after it: `permission`;
  ASan reports the run.
- `o1_k1_walk_order_nodes.c`: `n < x` over two nodes in a K1 walk: `pointer-comparison`; ASan reports `invalid-pointer-pair` at -O0.

## Second programs for lines that rested on one
H10 (the K2 pair above), H06 (`w1`, `w2` beside `x1`, `x3`), H11 (`l4`, `l5` beside `p7`). Still on one program: H04, H05, H12,
H13, H14, H21.

## New fail-closed lines (not hunted)
- `l1_reverse_right.c`: in-place reversal of an owned list is `missing_decreases`.
- `c1_byref_store_null.c`: a store through the by-reference cell in a predicate loop is `unsupported_statement`.

## Not reached
H01 (argument only); H18's program; H19; list loops that remove or insert; a K2 walk with `continue` under a getter measure; an
ordering in an invariant or a `CERASTES_KEEPS` clause; each strict flag alone; `--msan`.

No process of mine is left running; I stopped none.

---

# First hand-back (unchanged below, except that its counts and its "Not reached" are superseded by the ones above)


# A5 (Where the joined rows meet): hand-back of the security evaluator, S10 session 1

**No finding.** No wrong program was reported as "verified" in area A5 on the frozen build (16b59a7724). `findings/` is empty.
I stopped at about 300,000 tokens of context with six hypotheses not reached and three reached in part.

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`.
Kept: `W/internal/pending/s10/eval/A5/` (`ledger.md`, `state.md`, `handback.md`, `programs/`, `programs/sw/`).
Scratch: `W/build/s10/eval/A5/` (`run.sh`, batches `b1`, `b3` to `b8`, sweeps `sw1`, `sw2`, each with its `out/` and kept Viper).

## Totals of the ledger
24 hypotheses: **0 refuted, 15 held, 3 held in part, 6 not reached.** 33 single programs and 3 sweeps (35 + 19 + 22 variants),
in `--std=c23` and `--std=c++20` (the second sweep in C++20 only), and nine reruns with `--strict-init --strict-owner`; all through
`attack.py` / `sweep.py` with `S10_SHARE=A5 S10_RUNS=2`. No lint refusal on a verified program, no internal note, no tool failure,
no run "not measured". Two hypotheses (H23, H24) were added during the session and written into the ledger only after their runs;
H06's wording was sharpened after I had read the refusal rules.

## Findings
None of the unsound kind: there is no `F-A5-nn` file.

## What held, by the lead I was given
- **A predicate loop "carries only its holders":** it is isolated by refusals, not by assumptions (`src/vir/check.cpp` 17040-17230,
  `src/vir/lower.cpp` 37764-37822, read): an atom in its invariant, a cell local, a literal or read-only group in the function, a
  global in the entry function and an `owning` local or global are each refused at the loop. Most of the dossier's pairs
  "predicate loop + X" therefore cannot be written. An ordinary loop does not carry an instance either (`x1t`: `permission`).
- **Lends and function pointers in list loops and walks (H08, H10):** a callee that keeps a share of `&n->value`, called directly,
  through a function pointer, before `break` or `return`, or on the last node, in a K1 walk and in a K2 walk: `permission` or
  `leak` each time (`a1`, `a2`, `a4`, `a5`, `a6` `_keep_`, `p5`); the twins whose callee gives the share back verify.
- **Kept walks over a user's predicate and trees (H02 to H04):** a false `then` (`fold`, `invariant-preserved` at the clause), a
  cleared link before `break` (refused; its run leaks one block), a tree walk that clears the other link (`leak`).
- **A `return` out of an ordinary loop of a function that owns a list (H06):** `leak` at the `return` for a user predicate and for
  an owned list (`x1`, `x3`; both runs leak two blocks). From the kept Viper: the loop holds no instance, and the end row
  `assert forperm x: Ref [P_nodes__1(x)] :: false` fails on the path of `goto l_ret__1`, so Silicon hands the frame back there.
- **Termination (H07, H11 in part):** a list loop whose callee inserts a node behind the cursor is `termination`, and the run does
  not end (`p7`).
- **`do ... while (0)` beside a predicate (H12):** a `break` between `unfold` and `fold` is `permission` (`p12`).
- **Held groups at a loop (H13):** a callee that keeps part of a literal's share in a loop: `permission` at the loop's brace (`g1`).
- **`--strict-init`, `--strict-owner` (H15):** nine programs with both flags: eight refused, one keeps its errors; one that
  verifies without the flags is refused with them. By reading, every strict branch of `src/backend/encode.cpp` is a refusal.
- **The C++20 reading of C programs (H16):** for 20 expressions whose value differs between the languages each mode verifies
  exactly the value its own compilers compute; a value outside an enumeration's range is `conversion` in both modes (`e1`, `e2`, `e4`).
- **A freeze of N - 1 cells (H17):** 11 shapes of `const` arrays, last cell written through a cast: all `permission`, the reads
  verify; I found no source form that reaches a short freeze.
- **S20 sparing beside callbacks (H20):** a false claim about a member that a callback writes in a loop is `division-by-zero`
  (UBSan agrees); the claim about the other member verifies (`h20a`, `h20b`).
- **Lemmas beside owners (H23):** a lemma that swallows an instance or a block is `leak` in the lemma (`p1`, `p2`).
- **Dead pointer values (H24):** after a predicate loop's `free` and after a consuming callee, a comparison or null test of the
  pointer is `lifetime` (`r1`, `r2`, `r3`).

## Known class
None met: no program of mine verified through a class on record.

## Loud lines that are no finding
- `VERIFIED + WITNESS` of `a4_k1_back_break.c`, `a5_k1_back_last.c`, `a6_k1_back_ret.c`: by construction, like control `c6`: the
  body hidden behind `__CERASTES__` keeps the pointer although the contract it stands for gives the share back.
- `VERIFIED + WITNESS (OTHER LANGUAGE ONLY)` of eight variants of sweep `cdiv`: the other language computes the other value.

## Fail closed and wrong message (one line each, not hunted)
- `a1_k1_back_value.c`, `a2_k1_back_fnptr.c`: a K1 walk whose first use of the cursor is `&n->value` as an argument is
  `null-dereference` and `permission` at the call, although the callee gives the share back; after a read of `n->value` it verifies.
- `x1t_pred_ordinary_loop_return_freed.c`: freeing the list before a `return` inside an ordinary loop is `permission`;
  `x3t_k1_ordinary_loop_return_freed.c`, the owned-list form, is refused `unsupported_statement`.
- `p9_k2_fnptr_grow.c`: a function type or a bodiless function with a user predicate in its contract is `unsupported_annotation`.
- Page: `doc/modules/ROOT/pages/verifying.adoc` 2183-2188 says a `.c` file "verifies, or fails, identically in either mode".
  `sizeof('a') == 4` verifies as C23 and is `division-by-zero` as C++20 (sweep `cdiv`, `charlit_c`); both verdicts are right, the
  sentence is too strong.

## Not reached
- **H01** a K2 body that folds the cursor's node before it moves (argument only: the script's own `fold` would fail).
- **H05** a walk in a walk; **H06's** wand form (a jump out of an ordinary loop between a walk and its give-back place).
- **H11's** rest: list loops that reverse, remove, insert or replace nodes. **H07's** K2 `continue` form.
- **H14** the chain forms of record 0087. **H21** an ordering in a kept walk.
- **H18, H19** the six Silicon reports: none was assessed against kept Viper. One argument only, for #1016: every application
  inside a wand is a `pgw_` function whose one precondition is a permission, so no pure precondition can lose a guard.
- The by-reference cell of a predicate loop (record 0076 items 17 and 23), for which `written_checks` is skipped: not attacked.

## What I did not check
- Each strict flag alone, and programs that verify under the flags. `--msan` was never used. The long tier. More than one file.
- Predicates beside quantified rows (`--exhaleMode=2` with ranges): left to A4's H09.
- The sweep `cdiv` ran in C++20 only in its second form (the first template's `(void)arr` is refused there); comma forms, a tag
  that hides an array, enumeration arithmetic and an empty structure are refused in both modes, so they say nothing.
- Of `lower.cpp` I read about 500 lines (16900-17160, 37740-37860, 6620-6640 and greps), of `encode.cpp` the strict branches and
  about 80 lines of the mode branches, of `check.cpp` 17040-17240. `walk_of`, `kept_edge_rows`, `keeps_line`, `lend_caps`,
  `written_checks` and `do_once` were not read. Records 0086, 0087 and 0088 were read only through the dossier; 0077 and 0085 in full.
- Several "held" lines rest on one program. "Held" means that this program was caught, not that the rule is proved. Where the
  tool's report has no run behind it (`lifetime` in H24, the `permission` lines of the freeze sweep but for the `static` one), the
  line rests on the tool's report alone.

## What a successor should know
Everything that is a permission ends in Silicon, here as in A2 and A3. In this area the rows are kept apart by refusals, so a hole
would have to be in a form that is accepted: the by-reference cell of a predicate loop, the wand between a walk and its give-back
place, or the six Silicon shapes. Those three are where I would go next.

## Questions
1. Is the refusal of `&n->value` as the first use of a K1 walk's cursor (`a1_k1_back_value.c`) on the deferred list? I did not
   find it named in record 0077's "Not built".
2. Should the sentence of `verifying.adoc` 2183-2188 be narrowed to the rules where cerastes takes the stricter standard?

No process of mine is left running; I stopped none.
