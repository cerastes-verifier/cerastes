# Audit G, report 1 (Opus, round G, M4.5e3 s4): Commit 5, Part F3, snapshot f3 = a579ef1a23

Q = S/auditor-g/q (programs, `<name>.f3.out`, `.vpr`), logs S/auditor-g/batch3..10.log (batch2.log: a3, a4, a5, b1). One run: `S/tools/memrun S/auditor-g/v.sh f3|base <file>`;
text only, no prover: `S/auditor-g/txt.sh <file>`. 10:01 to 10:37 New York time.

## Verdict: no blocking finding. No wrong contract or program that I wrote verified, and none ended in an internal error.

## Findings
1. **Should-fix (known; W's copy is right).** `tests/memory/negative/forall_global_contract_arrow.c:1` in the snapshot expects `unsupported_expression @ L15`; the tool gives
   `unsupported_annotation @ L21`, so the test is red on f3. Commit 5 must take W's version. It is a changed `expect:` line of a new test; the reason stands in W's header.
2. **Should-fix (coverage).** Record 0082 item 7 (Session 4) and encoding.md claim forms that no C test holds. All behave correctly today; programs that can be used:
   (a) a lemma whose contract quantifies over or applies at a global: Q/l1.c (`lm_ok` verifies, `lm_bad` postcondition @5, its unproved call precondition @7);
   (b) a called function without a body with a wrong contract over a global: Q/x1.c (precondition @4, permission @5, from its `f__wf`);
   (c) a function with such a contract behind a function pointer whose type has a weaker one: Q/r3.c (`function-type` @9 and @12, two right twins verify);
   (d) the encoder's third text (encode.cpp, `reject_named_array_in_contract`: a parameter the callee does not read through, or a getter): Q/gt.c. The getter half exists only as the
   VIR case `fqg_rej_application_getter`; I did not run a getter.
3. **Note (exit 3, fails closed, not F3's).** Five range atoms of one element type with two quantifiers give no answer in 280 s: Q/a1_third_q.c (2 parameters, 3 globals). The
   all-parameter twin Q/pf5.c does the same on the BASE. Q/s2.c (7 functions over a global array of 8-leaf structures) also timed out; two of its functions alone take 28 s, and 28 s
   over a parameter (Q/s5g.c, Q/s5p.c). The machine had load 45 to 75. Globals make such contracts easier to write; the page could say it.
4. **Note (false alarm, older).** A quantifier over two arrays (`a[i] == b[i]`) gives nothing about one array unless the other's element is also mentioned (multi-pattern trigger):
   Q/a1_two_in_one.c; the parameter twin Q/f1.c gives the same errors on base and f3.
5. **Note (false alarm, recorded, item 10).** `reads(g) && first(g, 4) > 0`, then `100 / first(g, 4)` in `ensures`: division-by-zero (Q/b1.c:15), no keep fact for a global argument.
6. **Note (sound, not in the record).** Item 10's bare/indexed rule looks at the callee's `requires` only. A quantified `ensures` with `*a` or `a[0]` is accepted at a global (Q/q4.c, exit 0).
   Its clause is not written into the caller's `f__wf` (read in Q/q1.t.f3.vpr, Q/q4.t.f3.vpr), so nothing is assumed there.

## Attacks, all as they should be
1. Families: formal 0 / global, global / global, 3 globals + 2 formals, same-named globals in two namespaces, `x` / `y`, nested leaves, `v` / `w`, two structure types, scalar / structure array,
   function-pointer tables, old / new: a1_*, a2, d2.cpp, e2, s4, i2. Slots with `i + 1`, `i - 1`, `p + 1` against `g`: right slot proved, neighbours refused (c1, c2, c3).
   `f__wf` facts read in the text and code: (a) and (b) per key with its own atom; (c) formals only; (d) only `reads(g)`, 0 <= s < N, under both guards.
2. Atoms: none, another global's, after the quantifier, wrong guard, wrong arm of `?:` (both, and the else arm alone), only in `requires` or only in `ensures`, count N + 1, index -1, `a[r]` with free r (a3, e3, w1, k3, k2.cpp).
3. Keep fact: different guards, partner under a guard, `owns` in place of `reads`, `p == g` in code, a callee that writes g (a4, e3). Not vacuous: c3.c `vc`.
4. Calls: caller state, after a changing call, recursion, `main` with known values, no body, a callee writing through `&g[1]`; item 10's rows with two arrays, swapped arrays, formal for
   global, too short a clause, a guard (a5, b1, b2, d3, e1, q3, q5, s3, c3).
5. Refused at the C line with a diagnostic: r1.c (27 functions), t1.cpp, t2.cpp, n1.cpp, l2.c, m1 to m4, g1, u1_*, v1 to v12. A block-scope declaration with a contract is an EDG error (r2.c).
   `CERASTES_KEEPS` over a global: NOT tried.
6. Constants: of 18 C++ spellings of the application's argument only `((g))` is accepted (n1.cpp); `is_array_decay_constant` also checks the written expression, offset 0 and no path. Bounds
   from an enumerator, `sizeof`, `constexpr` and an initializer list: N holds, N + 1 is `permission`. `const` arrays: typedef element, typedef array, `constexpr` and dynamic initialization all
   carry `read_only` and are refused by that text; `extern const` is refused at its declaration.
7. V-0: at 10:36 the running regeneration had 14,548 of 18,856 programs, 0 differ from S/base/vpr (maps too); the 11,938 self-test files are identical. NOT complete: the rest is edg-backend's run.
   My own older-form programs: base and f3 texts equal (v0.c, 689 lines; f1.c; pf5.c).

## Reproduced / not
Reproduced: the tags and lines of forall_global_contract_reject.c, pure_global_quantified_reject.c, global_array_reject_expressions.c (both modes; its two retired rows are the plan's F-2);
no inhale, assume or axiom in the diff of src/. Not run by me: the self-test, Silicon on the `fqg_*` cases, the plantings, the new `error` tests through run_tests.py. Not audited: the lint
(the snapshot holds an unfinished state).
