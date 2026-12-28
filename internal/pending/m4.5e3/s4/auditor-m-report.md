# Audit M, report 3 (Fable, round M, M4.5e3 s4): Commit 6, Part F2, snapshot m1 = 04ad499d11 (parent c5a = 3698cd9701)

A = S/auditor-m. Programs and outputs: A/p (`<name>.c`, `<name>.m1.out`, `<name>.m1.vpr`, `<name>.m1.log`; text only: `<name>.t.m1.out`). One run: `S/tools/memrun A/v.sh m1|f3 <file>`
(the frozen binary, `--timeout=280`); text only, no prover: `A/txt.sh <file> [m1|f3]`. Every marked line against the tool's output: `python3 A/tally.py` (result: A/tally.txt).
10:57 to 12:11 New York time. The machine had load 40 to 150 the whole time (other sessions); at most 2 prover runs of mine at once; none is running now.

## Verdict: no blocking finding. No wrong program and no wrong contract that I wrote verified.
60 prover runs on m1 (C, and five files again as C++): 45 answered, 15 gave no answer in 280 s (finding 2; no answer is exit 3, never "verified"). 267 lines marked as wrong:
263 are in runs that answered and every one has its error (261 at the marked line or as the note of the error; q1.c:31 at the loop's line 33; c1.c:108 stood behind a failed
`check` of the same function and fails in its own run, c12d.c:9); 4 are in one-function programs that gave no answer (d6.c:24, j03.c:24, j04.c:24, j06.c:24), whose twins
without a member array give none either. 30 of 32 controls verify; the other two are one line in C and in C++ that I had marked as uncertain (e1.c:69, a false alarm).
One should-fix that is new with F2, six notes.

## Findings
1. **SHOULD-FIX (new with F2; fails closed, exit 3).** A quantifier over a member array in an `ensures` whose array no `ensures` atom holds ends in
   ``internal check: Silicon's own check of the postcondition of `f` (cerastes bug: Postcondition of f_.. might not hold ..)`` beside the two right errors (`permission` at the
   clause, `postcondition`). The mistake is the ordinary one: the atom is not given back.
   - Programs: A/p/a27m.c (8 lines: `requires reads(*p)`, `ensures r == 1 && cerastes_forall(pos_at, p->a, 4)`), a28.c (`a28g`: a global structure, `gs.b`), a30.c (`i01`:
     `owns(*p)`, the body does not touch the array), a2.c (`a27`). Four of four runs: exit 3.
   - The twins are clean (exit 1, the same two errors, no internal check): a formal `const int *q` and a global array `g` on f3 (A/p/a27f.c), the formal in the same file and
     binary as the member (a28.c, `a28f`), and the member form where the body writes the array (a29.c).
   - Cause, read and tested: the unowned read is the default `0` in the method's row, so the row holds no heap term; it is emitted as the `assert` before the return and again as
     the Viper `ensures` (a27m.m1.vpr lines 72 and 64; lower.cpp:39197 names the second "Silicon's own check of the postcondition"). After the `assert` has failed Silicon proves
     the `ensures` from it only by an instance of the trigger `loc(member(p_p__0, 0), q0)`. A formal always has one (`p == loc(block_of(p), offset_of(p))` in its `requires`), a
     global array has `loc(GB_g(), 0)`, a member array has none unless the body touches it. With one ground term added by hand (A/hyp/ground2.vpr:
     `assert perm(loc(member(p_p__0, 0), 0).v_int) >= none` after `res := 1`) Silicon reports the two right errors only (A/hyp/ground2.vpr.out: 2 errors; A/hyp/orig.vpr.out: 3).
     A trivially true `x == x` over the same term does not help (A/hyp/ground.vpr.out: 3).
   - Owed: the fix, or the limit recorded, and a must-fail test of this form with `permission`. No test of Commit 6 that I read has it; today it would be exit 3.
2. **NOTE (performance, older; exit 3 = fails closed).** Fifteen runs gave no answer in 280 s. Three shapes remain after splitting to one function, and none is F2's: each has
   a twin without a member array that does the same, with the same text under f3 and m1.
   (a) A `check` with two applications of a three-parameter `pure` function joined by `&&` (`at(s.val, 4, 3) == 4 && at(u.val, 4, 3) == 8`: A/p/c12e.c, 10 lines; c12b.c,
   c12b1.c); twin over named local arrays: c12t.c. One application a `check`, or one structure, answers (c12d.c, c12c1.c).
   (b) Three calls over two loaded pointers (`gives(h->q); needs(h->q); needs(k->q)`: d6.c); twin with scalar clauses: d6s.c.
   (c) Two calls of functions whose contract applies a `pure` function (`head(&w->t); head(&w->u)`: j03.c; j04.c; j06.c); twin over a parameter and a global array: j06t.c.
   One such call answers (j01.c, j02.c, j05.c, j07.c, j08.c). d1.c, d1b.c, j1.c, j1a.c, j1b.c were several functions in one file.
   Not determined: whether (a), (b), (c) answer on an idle machine (load 100 to 150 here; beside them b1x.cpp, 13 loops, answered in 81 s and s1.c, 11 functions, in 133 s).
3. **NOTE (false alarm, older, the same for a formal and a global array).** A fact stated by a quantifier in `requires` under `reads` does not reach a single element read in
   `ensures` (`100 / p->a[0]`: `division-by-zero`): A/p/a17f.c lines 11 (formal), 16 (member), 21 (global array); also m1.c:65. With a quantifier in `ensures` the keep fact (d)
   works for the member (a17f.c `a17q`). Also a2.c:50: atoms under a guard in both clauses give no keep fact.
4. **NOTE (false alarm, recorded).** No keep fact (iii) for an application over a member: `reads(*p) && first(p->a, 4) > 0`, then `100 / first(p->a, 4)` in `ensures` is
   `division-by-zero` (A/p/n1.c:61). The owned twin is refused for the right reason (e1.c:42). Two applications of different functions over one array are not related in
   `f__wf` (e1.c:69, :87).
5. **NOTE (texts).** The array is named as an address in the messages: "whose index may be outside `&s.val`" (c1.c:65), "reads `(&gs.a)[0..4)`" (g1.c:61), "forms `&q->val`"
   (c1.c:13). The lines are right (invariant 7); the user wrote `s.val`.
6. **NOTE (one spelling, two verdicts by mode).** `first(&*gs.b, 4)` is taken in C and is `gs.b` there (g1.c `g01` verifies, `g03` fails), and is refused in C++ as "the address
   of a cell" (g1x.cpp, line 15 of its first form). Both are sound.
7. **NOTE (self-test coverage).** check.cpp refuses a member argument in a `do ... while (0)` invariant (`in_invariant_ = !once`, line 9668) and in `CERASTES_KEEPS`; the
   `fqa_rej_*` cases have neither (the C test forall_member_reject_forms.c has both, lines 86 and 129, where the encoder refuses first).

## `wf_keep_facts` (lower.cpp:41828): sound, and complete for the internal error
- Sound: the change only leaves a fact out. Before, `rs` was skipped where `range && (struct || row)`; now where `struct || (range && row)`: the one new case is a `reads(*t)` of a
  structure, which went on to `use_cell_type` and the internal error. No keep fact comes from a structure atom: A/p/k2.c `k01`, `k04`, `k05` (an owned range, another range, an
  owned range beside two structures) give `division-by-zero`; `k02`, `k03` keep the range atom's own fact beside the structure (no division error).
- Reproduced: the base binary ends in `internal_inconsistency: a struct has no cell fields of its own` on S/il-analyst-l3/kf/keep_struct_holder.c (A/p/k1.c); m1 verifies it.
- Complete: `use_cell_type(site_pointee(..))` has three callers (lower.cpp:40560, 41835, 41853); the other two ask it of a `pure` callee's atom, whose pointee is a scalar. A
  non-range atom on a row is refused by the encoder (A/p/k3.c), so the regrouped condition loses no case. The tests before it skip a member path, a load, a global and the result.
- V-0: the changed path had no successful output on the base. The pair pure_range_beside_struct.c / _wrong.c in S/f2-wt pins it. Cost: finding 4.

## What I tried that held (by the briefing's points; file: marked lines, all flagged)
1. Formal against member, every order, equal numbers and types: a1.c (10), e1.c e14/e15, l1.c (8: a leaf `p[i].x` against `p->a`, paths {0,1} against {1,0}, a structure
   pointer `q` against `p->i`), s1.c (8: a member beside a formal and beside `q + 1` in one quantifier: the right slot proved, its neighbour refused), u1.c u09 (a variable index).
2. Two arrays, one fact: `p->a`/`q->a` (a06, and with `q == p + 1`, n1.c:15), `p->a`/`p->b`, `p->t.a`/`p->u.a`, `gs.a`/`ht.a`, global against formal both ways, `p[1].a[0]` under a
   range (n1.c:21), `gv[0].a[0]`, `p->q->a[0]`, a by-value parameter's and a by-value result's array, the result pointer's array, a copy (w1.c w08), `bool` and `char` arrays
   beside `int` ones (v1.c). `reads(*p)` beside `reads(p[1])` is refused, so `p[1].a` is only ever under a range, which frames no quantifier.
3. Keep fact: none from `owns`, from `reads(p->b)` or `reads(p->len)` for the other member, from another structure, from the global for a formal, from a range (n1.c n07:
   `permission`), under `c ? reads : owns` (n09), where the atom is returned under a guard (a17u), for an application (e08). Old against new state: m1.c t01 to t08, o1.c (4).
4. Framing: sibling member, another structure, `p[1]`, a range, the atom after the quantifier, the other state, a guard (u01, e17), a marked parameter (m04); 5 slots of 4 in a
   contract, a loop and a `check`, for the quantifier and for the application; slot -1 (b1.c:133, c1.c:72, n1.c:65: `val[-1]` is not `len`). `apply_frame` keys on the argument's
   NODE (`app->args[site_key(gs)]`, `member_array_arg`): a row is an `ElemAddr`, a matrix member's element is an array, `&p->x` has no array pointee; the three callers without
   `app` pass `frames == false`. Its disjuncts go over every unmarked cell site with no load, by block equality and the part's count: semantic, not by root.
5. Loops (b1.c 13, h1.c 13, u1.c u06, q1.c): a write by the member, by `&t->val[1]`, by a decayed `int *r = s.val`, through `q == &s` and by the name under `q->val`, through a
   loaded pointer, a whole copy, a call with `&s`, with `s.val`, with `t`, with `&gt`, an inner loop, `q = &u`, `break`, `continue`, `goto`, `return`, never written but wrong at
   entry, partly initialized, a kept object. No `inhale` or `assume` in any emitted file (0 lines in 107 files).
6. `check`: null `q` (also with count 0), freed, ended scope, partly written, past the bound, what it teaches afterwards (c1.c 16, c12c1.c, c12d.c).
7. Calls (d1a.c, d1c.c, d5.c, d7.c, d8.c, j01.c, j02.c, j05.c, j07.c, j08.c, v1.c): `&s`, `&v[0]`/`&v[1]`, `&w->t`/`&w->u`, `h->q`, `&gt`, recursion on both sides, a callee without a body
   (its `f__wf`: d1c.c:20), an application in the callee's contract; item 10 at `p->a`, `gs.a`, `s.a` in a contract, a `check` and a loop, also with `a[0]` and `a[n - 1]` in the
   callee's clause, which this diff newly admits outside a `check`, for a global array too (f1.c 10, f2.c 8: only the bound part known, only one end known, the ends of `b`,
   another array, 5 slots). A parameter reassigned in the body: `ensures` still reads the entry pointer (w1.c w03, w04).
8. Folded address: the admitted spellings are `gs.a`, `(gs).b`, `go.u.a`, `ns::gs.b`, in C also `&*gs.b`; each builds the array written (g1.c 9, g1x.cpp 8). Refused, each with a
   diagnostic: `(&gs)->a`, `(&gs + 0)->a`, `(&gs + 1)->a`, `(&gs)[0].a`, `(const int *)&gs`, `offsetof` arithmetic, `&gs.a[0]`, `&gs.a[1]`, `gs.a + 1`, `gs.a - 0`, `*&gs.a`,
   `(int *)gs.b`, `1 ? gs.a : gs.b`, `sizeof(int) == 4 ? ..`, `&gs == &gs ? ..`, `(true ? gs : ns::gs).a`, a comma (r1.c 31 to 50, r2.c, x1.cpp 44 to 52). The encoder builds
   from the written node and compares the constant's variable, offset and path with it (`member_argument_admitted`).
9. Refused at the C line, never an internal error: 131 rejections read in r1.c, r2.c, x1.cpp, y1.c, z1.c, z2.c, m1_rej.c (`p[1].a`, `(p + 1)->a`, `gv[1].a`, `gv->a`, matrix
   members and rows, a flexible member, unions, structures of structures, `&p->x`, a by-value parameter in a contract, the result, a loaded and a global pointer, an address-taken
   pointer, `const`, `constexpr`, `volatile`, `mutable`, `thread_local`, references, base classes, lambdas, pointers to members, `pure` bodies and contracts, predicates,
   `decreases`, a trailing argument that reads memory, wrong element types, a marked parameter in `requires` and `ensures`), and the four draft files in both modes (27 expected
   lines, all met, A/drafts). Admitted beyond the briefing's list, and right: a by-value parameter's array in code (w1.c w01), a `static` local (w05), `(&*p)->a`, `(*q).a`.
10. V-0: 400 existing tests whose names hold forall, pure_, matrix, rows, quant, struct_member_array, array_struct or range_ (of 1,412 such; 9,518 files in all): 322 emit the same
    `.vpr` and `.vpr.map` under f3 and m1, 78 are rejected with the same output, 0 differ (A/v0.sh, A/v0.log). `fq_from_zero` and `fq_block` go by the LOWERED shape
    `loc(member(X, k), 0)`, not by the node. With `block_of(loc(b, i)) == b` and `offset_of(loc(b, i)) == i` the two spellings are one location, so the change of shape is no
    change of meaning; for the text: in `f__wf` no such base passed lower.cpp:17812 before, a row as the argument is refused in a contract, a `check` and a loop by both
    binaries with one text (A/p/row1.c), and the nearest older form, a pointer variable into a member array or into a member matrix's row, has the same text under both and
    verifies (row2.c). The whole-corpus proof is the orchestrator's.

## Reproduced / not
Reproduced: the m1 self-test, 6,048 lowering and 1,946 rejection cases, 0 problems, and the 11,938 files of S/base/st byte-identical (A/st, A/st.log); the base's internal error
and its fix; the tags and lines of the four draft rejection files in both modes; two positive drafts verify (forall_member_code.c, pure_member_quantified.c: A/p/draft_code.c,
draft_pq.c); the planted faults of mutator-ts section 3 at the C level (x_formal, x_twostruct, x_p1a, x_global, x_range_d, x_celld, x_c_mm, x_noatom, x_appkeep, x_appqrow: each
wrong program fails); no `inhale`, `assume` or axiom in the diff of `src/`.
Not run by me: Silicon on the 41 `fqa_*` cases; the mutation lane; `run_tests.py` on Commit 6's tests; the whole-corpus V-0 (the orchestrator's S/m1-v0). Not audited: the lint,
the documents. Not covered: lemmas and function-pointer contracts over a member; `CERASTES_KEEPS` beyond the draft's line; `for` and `do ... while (c)` loops; a heap
structure's member in a loop (the draft's listed limit); arrays of pointers and of enumerations past their admission (y1.c); three levels of nesting; x_c_mf and x_wide (no
program reaches them); libstdc++.
