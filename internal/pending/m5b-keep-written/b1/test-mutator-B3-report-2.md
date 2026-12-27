# test-mutator-B3 report 2: Parts 2, 3 and the rebase
**Outcome: done. No wrong program is accepted by frozen/dev14 in anything I ran. It refuses two kinds of correct program that the pin verifies (finding-1.md).**
1. `static const` object, a nested member left out with its whole struct (`= {.m = 2}`, `= {}`, `= {2}`; C): `s.in.p == 0` refused.
2. C++ `S{nullptr, 1}.p` refused; C's `(struct S){0, 1}.p` is accepted.
Both fail closed, by the NULL rule. Must-verify drafts fail on dev14 until fixed: memory/null_const_member_nested_left_out.c, memory/null_temporary_member.cpp (and twins).
Also refused, by design: `enum class G : unsigned char { A = true, B }` (only integer and character literals are carried); pinned as must-fail.

## Part 2
- S/flips-final.md: the nine files, today / c1 / dev14 preview; last column empty.
- drafts/replacements/: const_stat needs TWO files (in one, the 5 namespace-scope units are not reported once a function unit is refused), 8 + 5 lines, exact on c1 and dev14.
  The bound file: reject_constant_dropped_compare_bound_wrong.cpp, 7 lines, exact on dev14 (c1 exits 3 at its typedef).

## Part 3 (drafts/tests/)
- memory/: 9 verified, 22 must-fail (null_*, address_*), C and C++ where the form exists. No const_arr_ptr_* names.
- scalar/: constant_written_forms{,_wrong}.{c,cpp}, one false claim each for C1 (a)-(f) and C3 (i)-(iii) (9 + 9 lines, Silicon); reject_constant_typeof_string_wrong.c, _bool_enumerator_wrong.cpp.
- One-function probes: the pin accepts the computed nulls and picked addresses (globals, static locals, automatics, members, elements, arguments, returns, comparisons, predicate guard); dev14 refuses each.
  Older gates already refuse a cast in a contract, `free`, and a pick in an automatic object: no test pins the new rule there.
- On dev14 through the harness: all pass but the four files of the findings.

## Rebase, not run
drafts/commit2/selftest.diff (computed, generic), commit3/selftest.diff (C5 test, 5 header names): they apply over the landed tree; not run. Old diffs in drafts/superseded/.
Not run: step 4; my refusal tests on the pin as files; replacements through the harness. Headers: 15017 ok with every draft. Counsel 0 of 3. Nothing of mine is running.
