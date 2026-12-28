# Re-read U-R (Opus), S18 session 2, u2 = 9889b5b49d against u1 and w0, scope: src

**Verdict: PASS.** No blocking finding in src, no unsoundness. Two documents to correct before Commit 3 (R-1, R-2), one test to add (R-3).

## Findings
- **R-1, should fix (page), `doc/modules/ROOT/pages/memory.adoc`, new bullet "in a function that writes a `fold` or an `unfold`".** The list is given as complete and lacks two things that verify on w0 and fail on u2:
  (a) `lifetime`: a pointer loaded from the node before a written fold above it (`k1.c:28`; record item 19 has it);
  (b) `permission` at a read through a form item 18 does not open: `(*pp)->value` (`i6.c:43`), `(c ? n->next : m)->value` (`i6.c:58`), and a `switch (m->value)` in an ordinary loop, `m` a local equal to the link (`i6.c:22`). The record covers the class; the `switch` is not among its examples.
- **R-2, should fix (document), `internal/encoding.md`, "What can newly fail".** Still says every later use is `permission` and names two. The record says also `null-dereference`, `pointer-comparison`, `lifetime` (counsel's B3).
- **R-3, should fix (test).** No draft or self-test case has a condition kept by a written `unfold` ALONE (all have a pair; two drafts have a fold alone), so a mutant of `holds_written_fold` (`src/vir/vir.cpp:4393`) that counts only `Fold` should survive. Ready program: `probes/q/unfold_only.c` (w0: `permission` L31; u2: verified; also covers a `case` and a nested `switch` head).
- **R-4, note, `src/vir/vir.h:1750`.** "every other use folds on demand, so a wrong opening can meet only a written step" omits the record's exception (the fold cap).

## The five questions
1. Not broken. 419 files (Audit U's probes, the drafts), both modes, three builds: 14,748 text blocks, each byte-identical to u1 where the function has a written node step and to w0 where not; 0 exceptions; acceptance and messages identical to w0. Own probes: 28 places of a written step (branch, else, nested block, loop, `for`, `do while (0)`, `switch`, nested `switch`, after `return`, behind `goto`, dead code, macro, no braces, fold alone, unfold alone), alone and interleaved in one file with functions without one; a user's predicate alone (no C) and beside a node step (C); a kept walk. Templates are refused, lemmas over nodes too.
2. No counterexample. On w0 a wrong opening in front of a kept walk, a consuming loop, a `return` that hands the list over, a call, a recursion with the list as measure, and inside a loop body all verify. A user's predicate over a node or a holder is refused (three forms). A walk that failed (`q6.c`) fails mended too (`q7.c`): the loop's form.
3. New forms only as in R-1. No category outside item 19's.
4. Not broken: steps behind stacked labels, fall-through, `default`, declarations in the body, `return`, `goto`, a `switch` in a loop, a head-only step before a nested `switch` whose body writes the flag: accepted, text = w0's plus C.
5. No. Without a written step the text is w0's; with one it is w0's plus the leading conjunct (checked by removing it). Five wrong functions in `switch` forms (`wrong.c`) are refused at w0's lines and categories (one leak is reported twice: U-5).

Self-test emitter: 5,887 lowering cases, 1,887 rejections, 0 problems (no Silicon).

## Not determined
- The fold-cap exception: `q3.c` (stopped by me after about 160 s) and `q8.c` (no verdict in 180 s) on w0. By reading (`fold_depth`) it stands as the record says.
- Not reached: the corpus, `run_tests.py`, the lint, the mutation lane, Silicon over the drafts, Silicon in C++20, calls through function pointers with a list (`q4.c` is refused for its type).

## Slip
`cerastes-vir-selftest --help` took `--help` as its output directory and wrote 3,652 files into `<worktree>/--help/` at 18:07:55. I checked birth time, contents and that nothing was tracked, and removed that directory only.
