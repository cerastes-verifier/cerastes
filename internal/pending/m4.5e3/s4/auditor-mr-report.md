# Re-read M-R, report 5 (Opus, M4.5e3 s4): the repairs of Commit 6's sources, refs/tmp/e3-m1..e3-m2 (fca4f57eac), `src/` alone

A = S/auditor-mr. Programs and outputs: A/p (`<name>.c`, `<name>.<m1|m2>.out`, `.vpr`), text only: A/txt, hand-edited Viper: A/hyp. 13:08 to 13:33 New York time.
Frozen m1 against frozen m2 (SHA256SUMS of m2 checked).

## Verdict: no blocking finding. Nothing found that verifies under m2 and did not under m1, nor the reverse. The repair of finding 1 is sound but PARTIAL.

## Findings
1. **SHOULD-FIX (fails closed, exit 3): the ground line does nothing where the method holds no permission on the element's field: the atom missing in `requires` AND `ensures`, the most ordinary form.**
   `assert perm(loc(member(X, k), c).v_int) >= none` stands in the `.vpr` before the row, and the internal error still comes beside the right errors:
   - A/p/x1.c (no `requires`; `ensures(r, r == 1 && cerastes_forall(pos_at, p->a, 4))`): m1 exit 3, m2 exit 3. A/p/x2.c (a call from a caller that holds nothing): m2 exit 3.
     A/p/x3.c (`owns(p->b)`, `b` an array of `long`, is given back; `p->a` is not held): m2 exit 3. Also A/p/w4.c `none_held`.
   - Cause (inferred, not read in Silicon): with no chunk of the field the line is `none >= none`, which Silicon settles itself, so Z3 never gets the term.
   - A form that works in the three programs, tried by hand: `assert block_of(loc(member(X, k), c)) == member(X, k)`, a truth by the axiom `loc_inv`. A/hyp/x1b.vpr, x2b.vpr, x3b.vpr (that one
     line replaced): Silicon reports the user's errors only. It needs no field. lower.cpp:25001 (`note_member_ground`) writes the line; f2-wt's lint (`_GROUND_LINE_RE`) pins the present form and must move too.
   - `forall_member_unheld_wrong.c` has the atom in every `requires`, so it does not see this; owed: a function with no atom at all, and x2's caller.
2. **SHOULD-FIX (comment, a false reason): lower.cpp:24980 to 24985 says that a parameter has a ground term (`p == loc(block_of(p), offset_of(p))`).** It has one only from an atom in the
   `requires`: A/p/x4.c (a formal `const int *q`, no atom at all) is exit 3 under m2. So the exit 3 for a formal is wider than il-analyst-l4's report says (`a[i + 1]`, a guard from 1). Older than F2.
   If the limit is recorded, it must name this form. A global array with no atom: not determined (not run).
3. **NOTE (fails closed, exit 3): `held` means "some site has a cell of this type", not "a site holds the slot"** (lower.cpp:19346: `trivial || !ds.empty()`; the comment at 17064 says "holds the slot"). With the
   sibling `p->b` (int) held in both clauses and a body over `cerastes_old(a[i])` and `a[i]`, no line is written and the run is exit 3 in m1 and m2 (A/p/w4.c `new_held`). With the line added by hand it is
   clean (A/hyp/w4b.vpr). One read beside a sibling is clean without it (w4.c `sibling`; a30.c `i02`, `i03`).
4. **NOTE (confirmed residual): a body false only at some i != 0**: A/p/h8.c, and the natural `!(1 <= i && i < n) || a[i - 1] > 0` (A/p/w5.c `prev`, line at slot -1): exit 3. As il-analyst-l4 says.
5. **NOTE (text): the shorter refusal reason admits forms that it refuses.** encode.cpp:2185 now ends "in a loop invariant or a `check` also of a local structure or through a pointer variable"; it is printed for
   `q->a` with `q` a pointer variable whose address is taken (A/p/t2.c:20, auditor-m/p/r2.c:19) and for `gp->a`, `gp` a global pointer (r2.c:18). The old text had "a pointer variable whose address is not
   taken". Proposed: "through a local pointer variable whose address is not taken". The other reasons fit their forms (parameter not read through, getter, `pure` contract, function-pointer type, `const`).

## The questions
1. **Always a truth, nothing assumed:** yes. The line is an `assert` of `perm(..) >= none`; no `inhale`, `assume` or axiom in the diff. After a share was given away (`ask(p); eats(p); ask(p); ask(q)`, A/p/x5.c)
   it raises no error of its own. **Where an array is held:** it is not written there (a class with any read that has a disjunct); if it were, it would be true still.
   **Hiding an error:** no. The row follows the line unchanged, and Viper's own `ensures`/`requires` stays. The one effect is that Silicon's second report of a row that has already failed goes away.
   **Text:** 502 programs emitted by both binaries (three of them mine; six more file names collided and count once): where the `.vpr` differs, the difference is this line alone, directly before the row; 358 of the 502 are identical, 20 have the line, 124 are rejected.
   98,980 map rows: no category, file or line differs. By that, a verdict can differ only in the programs that have the line.
   **The map `member_ground_`:** the key owns the node (`shared_ptr`), so no address is reused; it is never cleared, but the line is over the same base term as its node, so it is in scope wherever the node is; equal lines
   are written once. Read, and seen over several returns, two clauses, two arrays, calls with two arguments. The lines are not counted by `drop_assert`.
   **Runs, m2 against m1:** clean (exit 1, the user's errors only) and exit 3 under m1: w1.c (a bodiless function, three returns, two arrays), w8.c (calls with `&w->u` and `&gn.u`; a global, two returns), w9.c
   (recursion), w2.c (a guard, the default satisfies the body, missing in both clauses with a body true of the default). Clean under m2: a28.c, a30.c, forall_member_unheld_wrong.c (its 11 expected
   errors, line by line). Same under both: w7.c, x5.c (exit 1), x6.c (`n == 0`, a guard that is off: verified, exit 0, with the line), w4.c (exit 3).
2. **Texts:** in the maps of A/p/t1.c the names are `s.t.a`, `go.u.a`, `p->u.a`, `q->a` (written `(*q).a`) in place of `&s.t.a`, `(&go.u.a)[0..4)`; none empty, none wrong. The 10 changed
   self-test maps: the member's name alone ( `p->a` became `s.a` where the case passes `s.a`: the old name was wrong).
3. **Refusals:** 307 rejections in 125 files: the same tag at the same line in the same order under both. Reasons: finding 5.

## Reproduced / not
Reproduced: self-test of m2, 6,050 lowering and 1,948 rejection cases, 0 problems; against S/m1-v0/st 10 `.vpr.map` differ and 4 files are new, as reported. f2-wt's lint is clean on w8 and x1; **m2's own lint
refuses both (15 problems)**: the sources must land with the lint, as planned.
No verdict: A/p/w3.c (m1 and m2) and w6.c (m2) gave no answer in 280 s; both have calls on elements of a local array of structures; w8 and w9 cover the rest of them. t1.c: texts only.
Not run: `run_tests.py`, the C++ mode of my programs, the whole-corpus V-0, Silicon on the two new self-test cases.
**Rule broken by me:** from about 13:20:30 to 13:23:30 a waiter of mine that I took for ended started a second batch, so up to 4 verifier runs of mine ran at once (the limit is 2), all inside memrun's slice. I
stopped that batch by its process tree. No verdict above comes from a run that was stopped. None of my processes is running now.
