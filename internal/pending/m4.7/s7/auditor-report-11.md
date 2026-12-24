# Audit J: the joined tree (M4.7 session 7 + S13 + S17), `joined` 2f6e482538

## Verdict: no blocking item. I found nothing the two sides do together that is unsound.
- No wrong program verified. Every wrong twin that reached Silicon and finished was refused, on a line that matches its fault.
- Every `CERASTES_CHECK(1 == 2)` probe that finished was reported.
- No run ended in exit 3. Five runs were killed by my own 300 s limit (should-fix 2).
- I took about 39 of the 45 minutes.

Paths: `$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Probes are in `$S/audit-j/p/`, outputs in `$S/audit-j/out/joined/`. [R] = run or read by me, [I] = inferred.

## Blocking
None.

## Should fix
1. **No test uses both features at depth.** [R]
   - The only positive test I found with an `owning` list beside a cell loop is `tests/memory/pred_place_loop_owning_framed.c` (its twin is `_leak`). It opens one node, so S13's nested fold never runs beside M4.7's framed or carried cell. I found it by a text search, not by reading every test.
   - These probe pairs behaved as expected and could be adopted:

   | Verifies | Must fail | What it covers |
   |---|---|---|
   | `p/a3_ret_ok.c` | `p/a3_ret_w_free.c`, `p/a3_ret_w_lost.c` | `*n` framed, `return` in the loop with two nodes open |
   | `p/b/b1_brk_ok.c` | `p/b/b1_brk_twice.c`, `p/b/b1_brk_leak.c` | `push(&head, c)` in the outer loop, chain read and `break` in an inner owning loop |
   | `p/c/c7_ok.c` | `p/c/c7_w_freed.c`, `p/c/c7_w_lost.c` | an owning list made and opened inside a cell loop |

2. **A function that opens four tree nodes is near or over the default 300 s limit.** It fails closed (tool failure), and the cost is S13's, not the merge's. [R]
   - `p/g/n5_s13only.c`, which has no by-reference list: 225 s on `joined`, 224 s on `s13` alone.
   - `p/a5_ok.c`, the same tree plus a cell loop: 315 s, verified, with `--timeout=480`. At the default limit a user would get exit 3.
   - These times were taken with four runs side by side.

3. **`scripts/lint_viper.py` refuses correct output for a getter in a `check`.** This is not caused by the merge.
   - It happens when the `check` also has an `&&` with a second read, or a chain: `CERASTES_CHECK(nodes_count(head) == 1 && o->value == v)` or `... == o->next->value`.
   - The encoder writes a temporary, or a second predicate term, between the held row and the statement. The lint wants an unbroken run of `assert` lines there.
   - The same complaints appear on `c839` alone (`p/d/d3_two.c`, `d5_chain.c`) and on `s13` alone with a plain variable (`p/k/k1_plain.c`). [R]
   - It only turns `check.sh` red if a test of this form is added. `p/e/e9_ok.c` is such a form, so adopting it needs the lint fixed first.

## Notes
- **An assumption to revisit in M8.** `loop_unit_rows` (`src/vir/lower.cpp`, about line 35905) passes no block sites to the nested fold, because "a loop's invariant has no block site beside an instance".
  - It still holds. `predicate_loop_by_ref` refuses a list instance over a cell, `requires_place_pair_atom` takes only user predicates, and an instance beside a cell must have the same predicate. So the written `cerastes_owns(*n)` never meets a list instance in one invariant. [R]
  - Opening list instances over cells would break it.
- **A second lint complaint, the same on `joined`, `c839` and `s13`:** the leak-row exemption in an ordinary loop that calls `push(&m->bag, i)` (`p/a12_loop.c`). The program itself fails with `permission`. [R]
- **Correct programs refused or false alarms, all fail closed:**
  - `termination` after a write into a node that is folded back in a loop. This is the listed limit 0071 D5, and `s13` alone gives it too (`p/g/n4_s13only.c`).
  - `cnt == 3` for a `static` local after a call to a function without a body. No list is needed to see it (`p/l/l1_static_alone.c`).

## What I found sound
1. **The merge is the plain union of both diffs.** [R] In `lower.cpp`, `check.cpp`, `encode.cpp` and `lint_viper.py` the changed lines are identical. In `vir.cpp` only braces differ, from diff alignment. I found no new `inhale`, `assume` or axiom in code lines under `src`.
2. **Shared functions.** [R]
   - All three `fold_on_demand` calls pass S13's new parameters.
   - `loop_stack` is pushed at all three loop readers, and M4.7 adds no fourth.
   - `loop_held_nodes` takes list predicates only, so M4.7's cells never enter it.
   - `AddressFlow` skips `Unfold`. S13 inserts no other statement kind and no new expression kind.
   - The merged argument rule in `check.cpp` keeps the chain case and the place case apart.
3. **Programs that use both.** The positives verify and the wrong twins fail in each of these:
   - a cell loop with an owning list open three deep before, during and after it (also a tree one link deep);
   - `return`, `break` and `continue`, nested loops both ways round, and a `for` initializer that reads a chain;
   - `do { } while (0)` with a holder chain, a `switch` over a chain, and recursion over a tree beside a cell;
   - two places with one unnamed, and a user list inside an owning node two links down;
   - a `static` local beside deep folds.
4. **Combinations that are refused, so they cannot go wrong:**
   - a user instance and an owning list in one contract;
   - a loop that names both a cell and an owning variable;
   - a `goto` out of the loop past a framed cell;
   - `n->next->value` as an argument beside an instance;
   - a predicate loop in a function with a `static` local;
   - an owning list in the contract of a function without a body.
5. **Lint.**
   - 106 emitted files: 96 clean, 10 with complaints, all of the kind in should-fix 3. Three files with the complaints above were left out of that count. Five later files are clean.
   - Both sides' new mutant classes pass on the joined lint: 76 tests, OK.
   - 16 mutants I made from one combined program were all refused, and the unchanged copy is clean. They include a list's leak row exempting the user's cell, a nested fold of the other predicate, and an `inhale` in a nested block.
6. **S17.** The run-time contract mode in `include/cerastes.h` is off when `__CERASTES__` is defined, so it cannot drop a contract during verification. [R, read only]

## Native runs
- gcc-16 and clang-21, at -O0 and -O2, with address and undefined sanitizers.
- 29 verified programs, plus the S13-only tree program: no sanitizer report. All exit 0 except `g4_read_cont.c`, whose 1 is its own return value, about which it claims nothing.
- Of 12 wrong twins, 9 show the use after free or the leak. The other 3 (`a1_w_free`, `a1_w_cutlost`, `h5_w_freed`) go wrong only on other inputs.
- My first native pass was invalid: the script printed the wrong exit status, and the wrong twins exposed it. I fixed it and reran. Only the second pass is reported.
- `CERASTES_CHECK` is erased natively, so these runs test memory errors and leaks, not the checked values.

## Not reached, or not determined
- `a5_vac`, `a5_w_freed` and `a5_w_framed_value` (four-deep tree beside a cell loop) did not finish in 300 s. The smaller tree set `p/e/e5_*` did, and so did `a5_w_shared` with a longer limit (refused, `permission`).
- C++20: only 9 programs. The rest ran as C23.
- Lemmas beside cell loops, payloads beside cell loops, and M4.7's name and pragma refusals with S13 code were not run.
- I did not check the self-test counts (5282 / 1642) or the byte-identity proof.
- At 15:19 EST `frozen/c839` could no longer find `cerastes.h`, although it worked at 15:01. `frozen/base` also gave exit 2 on that probe, and I did not read why. So `k1_plain` is compared on `s13` and `joined` only.

## Runs
- 156 probe outputs on `joined`: 33 exit 0, 85 exit 1, 32 exit 2, 5 killed at 300 s, and 1 repeat that was interrupted. That program had verified before and again later.
- One probe on `s13`, then 4 timed runs. At most 6 verifier runs at a time, all through `memrun`.
- A first batch of 55 was refused because my helper contracts were wrong. I rewrote and reran it.
- The safety check blocked one `rm` of my own probe files. I left it out and overwrote the files instead.
- I wrote only under `$S/audit-j` (231 MB, can be deleted). None of my processes are left running.

