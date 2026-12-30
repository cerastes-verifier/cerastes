# il-analyst-Q6, report 1 (S19 session 2): the fixes after Audit Q's re-read

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2, W = the worktree.

## Outcome
Points 1 to 3 are built in both layers and in W; frozen build `S/frozen/b4` with `S/b4-wt` (snapshot `refs/tmp/s19-s2-b4`; `src/`, `include/` in W equal it). Audit Q's wrong programs end in exit 2. No wrong program was found that the new build still accepts in an opened position.
One thing to know: the regeneration differs from b3 in 6 files, of 2 tests that were **edited** between the two snapshots (`call_lend_range_local_literal_kept.c`, `forall_or_right_check_dangling.c`), not by the code: b3's binary over b4's copies of the two gives b4's bytes (`S/q6/regen-b3`).

## Places
- `src/backend/encode.cpp`: new `forall_uses_pointer` (38955); `forall_site_read`: `opened` (39329); the argument refusal in the argument loop (39497); the body refusal after `forall_loop_body_ok` (39588); `old_c` (46296): `&& !do_once_invariant()`.
- `src/vir/check.cpp`: new `forall_uses_pointer` (8674); `forall_node`: both refusals after the pointer-elements one (9699).
- `include/cerastes.h`: the sentence near 113 to 117 now adds "uses no pointer argument's value (`q != NULL`; reading through it is accepted), and no argument compares or converts a pointer (`p != NULL`)".
- `src/viper/selftest_cases120.inc`: 10 rejection, 3 lowering cases. The checker's refusal of 3 is its older "`old` outside an `ensures`" (`fqp_rej_once_old`).

## Texts (tag `unsupported_annotation`; the pointer-elements texts are unchanged)
1. "a quantifier on the left of `||` whose function compares, converts or passes on a pointer argument or an element's address (`q != NULL`, `!q`; reading through the pointer is accepted) (M8, record 0086 item 8: write the plain condition first, `g || cerastes_forall(...)`)"
2. contract: "a quantifier on the left of `||` with an argument that compares or converts a pointer (`p != NULL`) (M8, record 0086 item 8: write the plain condition first, `g || cerastes_forall(...)`)"; elsewhere: "a quantifier under `||`, in a `?:` arm or in the invariant of a `do ... while (0)` with an argument that compares or converts a pointer (`p != NULL`) (M8, record 0086 item 8: in the invariant of a `while` or `for` loop it stands as a top-level `&&` conjunct)"
3. now the `check`'s `old_outside_ensures` at the clause's line.

Argument rule 2 also covers a do-once invariant's top-level quantifier (`p != NULL` argument), accepted on b3 (its rows give `lifetime`): "every position that (a) to (c) open", as for pointer elements. Today's positions (loop conjunct, `check` conjunct, contract conjunct and right of `||`) accept what they did.

## Point 4
- Refused before by older rules: pointer difference, ordering, pointer to integer, `void *` cast, `&a[i]`/`q + 1` as values, a nested `pure` application, a structure by value, `cerastes_old(p)` in an argument.
- Passed b3 in an opened position, refused now by the same walk: `q ?: a`, `&*q != NULL`, `a != NULL`, a structure pointer or function-pointer table `t != NULL`, C++ `bool(q)`, `bool{q}`, `static_cast<bool>(q)` (body and argument), and a pointer argument whose **selection** compares (`q == NULL ? p : a`).
- `check` alone tested: no fifth place found that lets a do-once accept what a `check` refuses (by reading; the whole-array test that passes `check` only is covered for do-once by item 7's refusal below it). Not probed.

## Ran
- Build; `scripts/format.sh --check`: 192 files conform.
- Self-test: 6279 lowering, 2048 rejection, 0 problems (b4's too); against b3 the files differ only by the 6 new ones. The 3 new lowering cases pass Silicon.
- Probes (no Silicon): `S/q6/{gen,gen2,run,tab}.py`, about 350 programs, b3 against new (`tab.txt`, `m-b3.txt`, `m-new.txt`).
- Regeneration: 20,085 of 20,085 (`S/b4/vpr`), against `S/b3/vpr` as above.
- `S/q6/rejcmp.py`: every `.c`/`.cpp` under `tests/` with `cerastes_forall`, b3 against b4, 1405 runs: status, tags and text differ in 0 (`rejcmp.log`). No test pins the new refusals yet.

## Rejection tests to add (tests/memory/negative/; test-mutator-7)
Lines are those of the source program named.
| name | form | tag, line | copy from |
|---|---|---|---|
| forall_reject_pointer_value_ensures_left_of_or.c | `free(q)`; `ensures (forall(apart,a,2,q) || c > 0)`, body `q != NULL && ..` | unsupported_annotation, L14 | audit-q2/p/q2/w_ens_freed_left.c |
| forall_reject_pointer_value_not_left_of_or.c | the same with `!q` | unsupported_annotation, L17 | q6/p/b_not_ctl.c |
| forall_reject_pointer_argument_invariant.c | loop `c > 0 || forall(flagged,a,2,p != NULL)` | unsupported_annotation, L17 | q6/p/a_ne_iol.c |
| forall_reject_pointer_argument_left_of_or.c | `ensures forall(flagged,a,2,s[0] != NULL) || c > 0` | unsupported_annotation, L13 | q6/p/a_s0_ctl.c |
| forall_reject_pointer_argument_do_while.c | do-once, argument `!p` / `p != NULL` | unsupported_annotation, L14 / L16 | q6/p/a_not_once.c, audit-q2/p/q2x/w_argcmp_once_top.c |
| forall_reject_pointer_bool_left_of_or.cpp | argument `p != nullptr`; body `static_cast<bool>(q)` | unsupported_annotation, L7 each | q6/m/cppanullptr.cpp, cppbsc.cpp |
| forall_reject_do_while_old_predicate.c | do-once, predicate with `cerastes_old(a[i])` | old_outside_ensures, L7 | audit-q2/p/q3/old_unch__once.c |
Verifying controls worth having: a loop conjunct with a `p != NULL` argument; `c > 0 || forall(.., p != NULL)` in a contract; a `check` under `||` with argument `*p > 0`.

## Open
- `doc/.../annotations.adoc` (not mine) needs the same phrase on pointer arguments.
- Not run: Silicon over `tests/`, run_tests.py as a whole, check.sh, the lint, mutants of the new lines. No counsel calls.
- One rule slip: I ran `cd` once, into `S/b4-wt`, for the regeneration of the two tests; nothing changed by it.
