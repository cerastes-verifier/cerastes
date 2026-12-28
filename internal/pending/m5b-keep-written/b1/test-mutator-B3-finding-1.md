# test-mutator-B3 finding 1 (2026-12-27 12:40 NY): a correct program that `main` verifies is refused by frozen/dev14 (fail closed, not unsound)
C: `struct S { int* p; int n; }; struct T { struct S in; int m; }; static const struct T s = {.m = 2};` then `s.in.p == 0` in a function.
Also `struct U { int m; struct S in; }; static const struct U s = {2};` and `static const struct T s = {};` (C).
Pin (S/frozen/base): verified with Silicon (k01, k02); gcc 16 and clang 21 binaries agree. dev14: unsupported_expression, "a null pointer that the front end computed". No initializer at all, and `{{}, 2}`, are accepted by dev14.
Cause by reading: `member_of_const_object` sets `*left_out` only when the member the list leaves out is the LAST step of the path (`f + 1 == path.rend()`); a left-out
outer member (`s.in`) leaves `s.in.p` out too. Question 2021 as settled: "the list leaves the member out". A must-verify draft holds the three forms: drafts/tests/memory/null_const_member.c.

## Finding 2 (12:52 NY): a written null read from a C++ temporary's member
`struct S { int* p; int n; }; int* p = S{nullptr, 1}.p;` : pin verified with Silicon; dev14 refuses it (NULL rule). The C compound literal `(struct S){0, 1}.p` is accepted by both.
C2's comment on `member_of_const_object` excludes temporaries on purpose ("a list that was not written (a copy, a temporary)"); the list here IS written. Draft: drafts/tests/memory/null_temporary_member.cpp.
