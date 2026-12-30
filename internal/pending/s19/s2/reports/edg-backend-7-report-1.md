# edg-backend-7, report 1 (S19 session 2): Part C on Commit 2

S = build/s19/s2, W = the s19 worktree.

## Outcome
Part C is merged into W on 1965ce83ee (`part-c.patch`, equal to c3's diff, applied cleanly with --3way; nothing staged). It builds with no warnings, the self-test gives 6,296 lowering and 2,049 rejection cases with 0 problems, format is clean, `order.py` over the self-test files finds only the known hit in a comment. **No wrong program verified.** The whole-tree proof was not run (yours).
Frozen S/frozen/d1, worktree S/d1-wt, refs/tmp/s19-s2-d1 = 39c7897797 (it also holds the tests test-mutator-9 had written by then), lane binary d1.
After the freeze, src changed by one comment only (your point 1, the clause rows in `call()`): no new freeze. The text says the join is wider than a `b__`/`bl__` local needs, a stated limit (should-fix 1); no code change.

## The audit's programs on the merged build (your point 2)
Lane run eb7-aud, C23 (the three .cpp in C++20), binary d1: **58 of 58 as expected**, none wrong verified.
S/audit-c2/y and z (13): the same error lines and categories as c3 in the auditor's o-y/o-z tables. S/tests-c/c9 (45): each gives its header's expectation.
`python3 S/e7/cmpaud.py` prints 3 "differences": the three `rejected` headers its parser does not read; all three are refused at the expected line.

## Where Part B and Part C meet
Both change `call_atoms`' callers and `call()`; `unname_gapped_lends` then `unbind_gapped_values` run in that order.
**An argument that is bound for a quantifier and holds a conditional takes one local**, on all three paths:
- range atom: the range root's `t__` (the quantifier block reuses it through `bound_args`);
- structure pointer with a matrix member, quantifier over `w->a` through a `pure` function: `struct_pointer_rows`' `b__` (the block sees a variable and takes none);
- cell atom `*p` only: the block's own `t__`.
Rows stand behind the binding: `order.py` is clean on every probe.
Probes (S/e7/src, pure-function quantifier of item 6 with sibling calls; right and wrong, Silicon): range_right verified, range_wrong `precondition`; o_right verified, o_wrong `precondition` (matrix struct); cell_right verified, cell_wrong `precondition`; m_/h_ pairs likewise (ternary over two objects); q_comma, comma2, store, two, nest (orderings like Audit C's B1) all verified (lane eb7-q).
One difference from record 10 (b)'s wording: "the rows about what the call touches keep the expression" holds for item 10 (b)'s locals only. A range root's or a quantifier base's local is what those rows read (`written.formals[j]` = the local), as at HEAD and on a2. The q_ shapes show no early read from it.
The unbinding (`unbind_gapped_values`) does not apply to those two kinds either: they are bound and passed as before.

## unname.py
`S/tools/unname.py` now also takes item 10 (c)'s form back (`!((!(L)) || (!(W)))` -> L, W exactly the well-formedness of one pointer; any other W is left, so the comparison fails). `--test` has 6 new cases, all ok. `internal/pending/s19/tools/unname.py` is the same file.
Against s1/base: C9's 10 files 10 of 10 restored (S/c9/vpr); Commit 2's ten still restore (S/eb6/five).
For your proof: `bash S/tools/proof.sh <name> S/d1-wt d1 8`, then `python3 S/tools/unname.py S/<name>/vpr W/build/s19/s1/base/vpr`.

## Encoding
`internal/encoding.md`: Part C's section at the end (5 bullets), after Part B's.

## Notes
- Five emission-only runs (`--timeout=1`, for `order.py`) ran without `memrun`; all other local verifier runs went through it, one at a time.
- Lane e7-both1 and e7-both3 gave no result (my input path; a form the front end refuses); e7-both2 and e7-both4 replace them.
- Not run: check.sh, run_tests.py, the lint and its suites, mutants, the self-test through Silicon, C++20 for audit programs other than the three .cpp.
- Counsel calls: none.
