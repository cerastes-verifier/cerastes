# Audit Q, second re-read (S19 session 2; Opus): the fix b3 to b4 (record 0086 item 8, question 2239)

A = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-q3. Source lines: S/b4-wt (src/ and include/cerastes.h equal the worktree's, `diff`).

VERDICT: no blocking issue. In the opened positions I found no program whose quantifier compares a pointer, in its body or in an argument, and that b4 accepts. One false refusal to fix (`cerastes_strlen`).

## BLOCKING
None.

## SHOULD FIX
1. **`cerastes_strlen(s)` as an argument is refused as "compares or converts a pointer"** (fails closed; new in b4). src/backend/encode.cpp:38955 and src/vir/check.cpp:8674: `StrLen` is not in the switch, so its operand,
   a pointer `Formal`, is asked with `address` false. `c > 0 || cerastes_forall(nz, s, cerastes_strlen(s))`, the ordinary form for a string, ends in exit 2 in all 15 opened positions, C23 and C++20
   (also `cerastes_strlen(s) - 1`, and strlen as a trailing argument). b3 accepts all of them and verifies A/v/r_strlen_inv.c and r_strlen_req.c in Silicon; the base refuses them for their position.
   The text is wrong for the user, and cerastes.h says "reading through it is accepted".
   Fix: `case Expr::Kind::StrLen:` beside `Deref` in both layers (`return forall_uses_pointer(x->a, true)`), and `StrRest` (the strlen of a result, two pointer operands `a` and `b`: A/x/resA.c gets the same text);
   one verifying test and one self-test lowering case.

## NOTES
2. **An offset argument over a dead pointer with count 0** (not fail-closed, older, no comparison, so not blocking by the brief). `c > 0 || cerastes_forall(nonneg, p + 1, 0)` in a loop invariant with `p` pointing to an ended block-local
   (A/v2/d_off0_inv.c), and `cerastes_forall(nonneg, q + 1, 0) || c > 0` in an `ensures` after `free(q)` (A/v/w_freed_off0.c): both **verified** on b4. The base refuses both for their position, and verifies the older
   positions of the same claim (d_off0_top.c, freed_off0_right.c). In a `check`, `p + 1` gives `lifetime` (d_off0_chk.c, exit 1), plain `p` verifies (d_plain0_chk.c).
   So the last sentence of question 2239 ("as a `check` accepts it") holds for `p`, not for `p + c`. Refusing `a + 1` would be a false refusal; it belongs to 2235 (b). One sentence in 2239 is enough.
3. The checker asks the body question on contracts only (`!loop_site`, check.cpp:9714) and leaves loop sites to `forall_shape`; the encoder asks both. By reading `forall_shape` (9170) refuses every `ForallArg` pointer and `ElemAddr` used as a value there. Not a hole.
4. Function pointers in an argument (`fp != NULL`, `t->fn != NULL`) are refused too. The record names function pointers for elements only; the rule is the same.

## THE QUESTIONS
1. **Comparisons left over: none found.** A/gen.py, gen2.py and the C++ set: 45 body forms and 95 argument forms, 22 more in C++ and 23 over locals, strings and function pointers, by 15 opened and 4 older positions, C23 and C++20, front end and lowering (A/tab-c23.txt, tab-cpp.txt, cpp.txt, xc-cpp.txt).
   Every comparing form is refused in all 15 opened positions, by the new texts or by an older rule. Among them: `!`, `!!`, `?:`, `p ?: a`, `&*p`, `typeof` casts, `const_cast`, `static_cast<bool>`, `bool{..}`, `and`/`not_eq`, a comparison inside arithmetic, a shift, a `char` cast,
   an index (`p[p != NULL]`, `&p[p != NULL]`) or a selection (`*(p ? p : a)`), members of a by-value or local structure, globals, named arrays.
   Kinds the walk takes as reading through (`Deref`, `MemberAddr`, `ElemAddr` base, `Cond` arms, `Convert`, `ReportAt`, `Old`): the condition of a `Cond` and the index of an `ElemAddr` are asked as values. Every other kind asks all operands as values, so an unknown kind fails closed (issue 1 is such a case).
   Kinds with operands outside `a`, `b`, `c`, `args`: only `str_args` of a call, and calls are refused in both places.
   Dead pointers that are read, not compared, do not verify: `*p` in an argument (loop invariant, `check`, `ensures`) and in the body (loop invariant, `ensures`): `permission`, 5 programs in Silicon.
2. **The layers agree.** The two walks are the same node by node and the marking of positions has the same cases. No internal error in about 6,800 front-end runs, so nothing the encoder lets through is refused by the checker. The other direction is by reading and by the self-test cases.
3. **False refusals:** issue 1 only. Accepted in every opened position (those that read memory not in a do-once, by item 8 (c)): `s->n`, `s->in.len`, `(*s).len`, `*n`, `s.n` by value, `a + 1`, `&p[1]`, a named array and `&ga[1]`, `s->val`, `s->val[1]`, `(char)*p`, `(char)c`, `sizeof(*p)`, `c > 0 ? c : 0`, an enumeration.
   `&s->val[1]`, `s->next` and `p ? p : a` as the array are refused by older rules in every position. A string literal is refused by an older rule (record 0075) in every position.
4. **`cerastes_old` in a do-once:** correct. Six forms (plain, in a sum, at an offset, in parentheses, `*a`, under a cast), alone and under `||`: `old_outside_ensures` at the clause's line, the same as a `check`. For other loops the condition is unchanged (by reading); the plain form is still accepted there.

## RAN
Silicon, local, C23, two at a time: b4 15 runs, base 2, b3 2. None killed by a limit. The base was also run without Silicon on the 14 programs of A/v and the strlen forms.
Self-test reproduced: 6279 lowering, 2048 rejection cases, 0 problems. The nine new rejection tests in tests/memory/negative end in exit 2 with the first expected tag and line, both modes; for the two `_opened` ones I also counted the errors (10 and 4, as expected).
The diff adds no `inhale`, `assume` or axiom.
## NOT RUN
The lane; C++20 through Silicon; mutants of the new lines; the regeneration; run_tests.py, check.sh, the lint; the later `expect:` lines of the other seven tests. Templates, references and `<=>` are refused before the quantifier is read.
One slip: a subshell `cd /tmp` in one command; nothing depended on it.
