# Audit Q, the re-read (S19 session 2; Opus): the fixes of Part B, snapshot refs/tmp/s19-s2-b3

A = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-q2. Source lines: S/b3-wt (src/ and include/ equal the worktree's, `diff -rq`).

VERDICT: one blocking issue, by the brief's own rule for question 2: on the left of `||` in a contract, a predicate may still compare a pointer whose object has ended, when that pointer
is a plain argument beside the array. Everything else holds: `unname_gapped_lends`, the do-once invariant and the texts.

## BLOCKING
1. **A plain pointer argument compared by the predicate, on the left of `||` in a contract** (not fail-closed). src/backend/encode.cpp:39517 and src/vir/check.cpp:9645 ask `forall_reads_pointer`, which by its
   comment (38927) leaves out "a pointer argument used as a value"; the older refusal of that form stands for loop invariants, `check`s and do-once only (`forall_loop_body_ok`; check.cpp:9145, `loop_site`).
   `apart(i, a, n, q)` = `!(0 <= i && i < n) || (q != NULL && a[i] >= 0)`; `f` frees `q` and ensures `cerastes_reads_range(a, 2) && (cerastes_forall(apart, a, 2, q) || c > 0)`: **verified** on b3, C23 and C++20.
   The base refuses it for its position (exit 2, line 14).
   Programs in A/p/q2: w_ens_freed_left.c, w_ens_result_left.c (the result is the address of a dead local), w_ens_ne_left.c (`a != q`); in A/p/q2x: c_bool_left.c (`q && ..`), c_cond_left.c (`q ? .. : ..`).
   Is it older? The base verifies the same claim as `c > 0 || cerastes_forall(..)`, as a conjunct, and as the scalar `q != NULL` (A/r2-base.txt, r3-base.txt): the semantics (record 0037 item 12: identity)
   are older, the position is new. That is what 2235 (c) was decided on, so il-analyst-Q5's sentence "no wrong program found that only the position refused" does not hold.
   Fix: in a position of `forall_opened_` refuse a pointer argument used as a value too, in the encoder and in the checker, with a rejection test and a self-test case; one phrase in cerastes.h and on the page.
   If the orchestrator reads 2235 (c) as pointer *elements* only (the record's words: "a pointer that a predicate reads under the quantified variable"), this is a question for the owner, not a pass.
   Bounded: a caller that passes a dead `q` to such a `requires` gets `lifetime` at the call (w_req_dead_left.c, exit 1).

## SHOULD FIX
2. **The fourth place where `check` alone is tested** (question 3): encode.cpp:46230, `cerastes_old` in the predicate: `cx_.loop_invariant && !cx_.check_clause` sends the invariant of a `do ... while (0)` the way of a loop's.
   Fails closed: the checker refuses it (check.cpp:11273), exit 2, but as `unsupported_expression` at the predicate's body (line 3), where a `check` gives `old_outside_ensures` at the clause (line 7).
   Fix: `&& !do_once_invariant()`, and a rejection test (I saw none). A/p/q3/old_unch__{once,chk}.c. Base: refuses it for the position.

## NOTES
3. A dead pointer compared in an *argument* of the quantifier, not by the predicate: `c > 0 || cerastes_forall(flagged, a, 2, p != NULL)` in a loop invariant, or `s[0] != NULL`, verifies (w_argcmp_inv_or, w_argcmp_inv_left,
   w_argload_inv_or; c_cmparg_left in a contract). The base refuses the position and verifies the top-level form and the bare `c > 0 || p != NULL`. Not fail-closed, older (2235 (b)). I do not count it as blocking,
   because the comparison is the site's and no predicate's; the brief's last sentence taken alone would. In a `check` and a do-once: `lifetime`.
4. A dead array pointer with count 0 (`cerastes_forall(nonneg, p, 0)`) verifies in the new positions; on the base it does at the top level of a `check` and of a loop invariant. Nothing is read or compared. Older.
5. The page (annotations.adoc) says "not over an array of pointers"; cerastes.h also names pointer members, which the code refuses. In a `check` the 2235 text names only the way through a loop invariant, although function-pointer elements and members stand as a top-level conjunct of a `check`.

## THE QUESTIONS
1. `unname_gapped_lends`: no stale name found. (a) A/stale.py walks all 20,085 regenerated files: between the assignment of an `amt__` or `mn__` name and the call that uses it there is no call, fold, unfold, inhale, exhale,
   field write or assignment of a variable it reads (0 of 9,123 uses; it finds five planted ones). 210 uses of range amounts (`t__`) do have a call (204) or an `inhale` (6) between, as record item 1 says of ranges; the base has 204 in all,
   the other 6 are files of new tests. (b) The claim "never a proof", on hand-edited Viper of `call_lend_held_result_literal*`: first call's names at the second call without its rows; the same with its rows; any amount at all;
   an amount raised after its rows: all four fail in Silicon (`f_put__2`'s precondition, or a row); the unedited right program verifies. (c) 19 wrong programs (two or three places, beside a literal, two calls in one expression, branches, loops, a callee that keeps a share, overlap): 16 exit 1, 3 exit 3, none verified (the 3 exit 3 are so on the base).
   Folds, unfolds and havocs between: by reading only (`breaks_lend`'s default is true; they are statements, so they do not stand inside one full expression).
2. Shapes tried in the opened positions and refused: elements, members, `(_Bool)a[i]`, `!a[i]`, global arrays, rows, nested `||` and `?:`, `cerastes_old`, a nested `pure` application, C++ `nullptr`, `nullptr_t`, pointers to members, reference parameters, templates.
   Loaded pointer arguments (`*pp`), `void *` and function-pointer parameters, `&a[i]` and `<` are refused in a contract too. Left over: issue 1.
3. 22 kinds of predicate and argument by {do-once, do-once under `||`, `check`, `check` under `||`, loop, loop under `||`}, C23 and C++20: no do-once form is accepted that a `check` refuses; do-once refuses more (members, member arrays, arguments that read memory).
   For five accepted kinds, plain and under `||`, the method's Viper is that of the `check`, line for line, but for `assert !(0 != 0)` of the loop's condition. Six other spellings of the zero condition (`false`, `1 - 1`, `'\0'`, ..) are treated the same. Fourth place: issue 2.
4. Ways out: `g || cerastes_forall(..)` over pointers in a `requires`, the top-level conjunct in a loop invariant, `a[k] < 0` in a `check` and in a `requires`: all four verify (r_ptr_req_right, r_ptr_inv_top, r_way_neg_chk, r_way_neg_req).
5. Regressions: none found but function pointers in the new positions, refused by the record's own choice. All 80 new or changed test and example files, 160 runs, give their expected refusal or pass the front end (A/exp.py).
   Better than the base: r_reassign, r_three, r_keepq verify (exit 3 on the base); w_and, w_cond_take, w_reassign_between, w_take_then_look report `permission` (exit 3 before).
   As on the base: r_look_twice, r_keep_twice, r_loop_new (right programs) end in exit 3. Fail closed.

## RAN
Silicon, local, C23: b3 77 runs (A/r1-b3, r2-b3, r3-b3, r4-b3 .txt), base 45 (r1-base, r2-base, r3-base, r4-base, r5-base); C++20: 2 local, 38 on the lane (audq2-1, binary b3 built there), outcomes as in C23; 5 hand-edited `.vpr`. No run was killed by a limit.
Self-test reproduced: 6276 lowering, 2038 rejection cases, 0 problems, files identical to S/b3/st.
## NOT RUN
a2 through Silicon; --exhaleMode=2 (a declared predicate); the regeneration (I read S/b3/vpr); the new tests through Silicon; the lint; run_tests.py, check.sh, run_contracts. The other parts of Part B were not read again.
Probe mistakes that count for nothing: plain_old_written (`cerastes_old` outside a quantifier), w_pure_ens_* (their `ensures` does not follow), r_store_between and r_two (`unsequenced`, rightly).
No `inhale`, `assume` or axiom is added by the diff (0 added lines).
