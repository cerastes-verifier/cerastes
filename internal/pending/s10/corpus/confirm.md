# Confirmation of the corpus lane's claims (S10 session 1)

W = /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10. All runs: `attack.py`, `S10_SHARE=confirm S10_RUNS=2`, the frozen
build of 16b59a7724. That build IS the base: no other build was compared. Clause numbers are N3220's, cited from memory, no copy
of the standard was opened. Not opened: cause files, ledger, state, handback, `build/s10/s1/corpus-*`.

## Verdicts
- F-corpus-01: reproduced; WRONG MESSAGE, not unsound. New (not on record).
- F-corpus-02: UNSOUND, and stronger than claimed: W1 exists for the qualified-function-type part. New. The other parts
  (`static struct s a;`, `_main`, `static int a[]`) are undefined at most by the letter; nothing found acts on them.
- F-corpus-03: reproduced; FAIL CLOSED (status 3 beside the right error). New shape of a recorded family (E8).
- The 18 rows "the program is right": all 18 are right. No missed finding.

## 1. F-corpus-02: a wrong program that verifies and misbehaves (severity: blocking)
GCC C reads `volatile` on a function type as `__attribute__((noreturn))` and `const` as `__attribute__((const))`. EDG drops the
qualifier with warning #925 (`third_party/edg/src/decl_spec.c` about 8838-8855); cerastes verifies the function without it. C23 6.7.4.1:
a qualified function type is undefined. In C++ the qualifier is ignored ([dcl.fct]) and the runs are clean, so C only.

| program (`build/s10/confirm/corpus/p/`) | c23 | gcc 16 as C | clang 21 as C |
|---|---|---|---|
| p10_min.c (smallest: `volatile fun g;`, called once) | verified, lint clean | UBSan "reached an unreachable program point" -O0 -O2; plain build exit 133 | clean |
| p1_volatile_fn.c | verified, lint clean | the same; plain exit 133 | clean |
| p3_const_fn_asan.c (`const fun next;`) | verified, lint clean | UBSan index -1 out of bounds @ L20 at -O0 (the call is dropped); clean at -O2 | clean |
| p9_volatile_fnptr.c (parameter `volatile step_fn *f`) | verified, lint clean | plain exits 139, 92, 133 at -O0 -O1 -O2 | clean |
| p2_const_fn.c | verified | clean (too weak a program) | clean |

gcc and clang accept all of them with warnings only (gcc: "'noreturn' function does return").
- p9 passes a refusal that the encoder has: `src/backend/encode.cpp` 42589-42592, "a pointer to a qualified function type (M8)". In p9
  it does not fire; I take the reason to be that EDG removes the qualifier first (read in the source, not traced).
- Promises broken: `verifying.adoc` 2139 ff. (a verified function has no undefined behaviour), 2268-2270 (`volatile` is not supported),
  1365-1369 (a `noreturn` function that can return is an error); CLAUDE.md invariant 3.

## 2. F-corpus-01
Reproduced: `int a[] = 1;` verified in c23 (warning #520 on stderr), refused in c++20 (#520); gcc and clang refuse it in both languages.
`_Atomic fun f;` (p7): verified in both modes, refused by both compilers in both. `void main(void){}` (p6): verified in both modes; gcc
builds it as C, clang refuses it, both refuse it as C++.
Correction to the claim: the brace rule for `int a[] = 1;` is, as I recall the text, in 6.7.11's Semantics and in J.2's list, so it is
undefined behaviour and not a constraint violation. `_Atomic` on a function type is a constraint.
Why not unsound: neither supported compiler builds #520's or `_Atomic`'s program, so no run exists; for `void main` C leaves only the exit status
unspecified. The tool does print a diagnostic, but status 0 and "verified" are the wrong answer.

## 3. What the pages promise, and whether it is on record
- `verifying.adoc` 555-557 and record 0011 item 9: a front-end warning is shown, and "a program that is meant to verify cleanly should compile
  without warnings". That tells a user to look; it does not say that a verified program with a warning may be invalid.
- `verifying.adoc` 564-571: status 2 for a front-end error. 2184-2189: a `.c` file verifies or fails identically in both modes; #520
  breaks that (verified in c23, refused in c++20).
- The remedy exists, one warning at a time: `src/driver/verify_main.cpp` 722-770 makes #42, 144, 167, 513, 1162, 1828, 138, 1901, 175
  and others errors (records 0017, 0023, 0032, 0059, 0075). Searched for 520, 925, 951, 120 and their tags in the notes, decisions,
  handoff, questions, status, edg_bugs, plan, pages, tests, src: **#520 and #925 are nowhere.** #951 is known as a warning, not as a gap:
  `tests/memory/negative/main_args_reject_non_int.c` pins that the encoder refuses `long main(int, char **)`; `void main(void)` passes beside it.
- **#120 is NOT a finding: accepted on purpose.** `return p;` from `const int *` to `int *` verifies in c23 (p4_return_drops_const.c; its run is
  clean). Record 0078 item 3 (question 1522) says so and keeps the cell's rights instead. Only 2184-2189 of the page is too strong for it.
- A closed list of the front-end warnings that a `verified` test may name exists for the harness (record 0025 item 4, `tests/README.md` about
  line 400, which adds: "a warning in a verified program is a finding to fix, not to list"). The driver does not apply it to a user's file:
  that is the gap.
- Suggested: refuse in C every front-end warning that is not on a reviewed list (the harness's is a start); at least 925, 520, 951. In C++
  #925 is well-formed, #951 is not.

Ten programs spent (p1-p10; p5 and p8 were refused). Beside them one file of 20 shapes went through `cerastes-fe` and both compilers only
(`p/fe_shapes.c`), no verify run. I read EDG's warnings by a text search, so the list of #520-like warnings is not shown to be complete.

## 4. F-corpus-03
Reproduced in both modes (105 s, 103 s): `lifetime` at L33 and status 3, `assert.failed` at Viper line 594, reason "insufficient.permission".
- The failing row is a user row (`uninitialized`, map line 327), not an internal one. `src/driver/report.cpp` accepts only "assertion.false"
  on an unmarked row, so the run ends in 3 and record 0088's note (internal rows only) does not apply.
- Line 594 reads `v_p__1.d_int`; the row before it (593, `perm(v_p__1.v_int) > none`) asks for the other field. Why 593 is not
  reported was not determined (Silicon's raw output would show it).
- Smaller (`r/`): `get()` is not needed (r2_no_get.c: `int *p = t->a.p;`, status 3). The claim's "no `get` call" holds for one box only.
  r4_one_box.c, whose loop clears `t->a` itself (a wrong program): also status 3. r3_two_params.c: not measured (Silicon's 120 s).
- Right or wrong? Its loop clears only `t->b`, so I see no run that goes wrong; but the invariant does not say `p == t->a.p`, so an error is
  due. Right answer: status 1 with `lifetime` at L33 alone.
- With that invariant (r1_invariant.c) it still fails: `permission` at L27, "the invariant of this loop owns `t->a.p`, which may be `*p`". By my
  reading r1 is right, so this looks like a false alarm (fail closed); I did not establish whether it is on record.
- On record? Same driver path as E8 (`m8.md` 1309 and 1400; record 0088 item 2e), another row and another shape: E8 is a `permission` row
  over a block site's cell, without a loop. No status-3 line of `m8.md` that I read names this shape.

## 5. The 18 rows "verified: the program is right" (read, not run again)
- abort: `abort()` is defined. j014a-d: `~0`, `~INT_MAX`, `-3 | INT_MAX`, `99 ^ ~99` have no negative zero in C23 or C++20.
- j050a (c23): the wrong branch needs `sizeof(ptrdiff_t) == sizeof(int)`, false here. It would be wrong on a 32-bit target.
- j015a, j079d, j079e, j079i (c++20): overloads; the ones without a body are never called.
- j015d-link2, j039e-link2, j041b-link2, j041c-link2, j041d-link2, j084f-link1: right as single files; each partner is refused in the table.
- control_f04, control_okA: right, also where `malloc` fails; no leak.

# Second step: the cause (after opening F-corpus-01.cause.md)

Five programs run, the whole allowance: `p/q1` to `p/q5`.

## The cause file
Right in its fact: the C list at `src/driver/verify_main.cpp:757` has no #520, #925, #951. Incomplete in two ways: line 761 (C++) owes only
#951, and #1609 is missing from the C list too (below).
- **One cause for 01 and 02.** #925 has a single site, `decl_spec.c:8854`; an entry 925 at line 757 stops p1, p3, p9, p10 and `_Atomic fun f;`.
  02 needs no fix of its own. No right C program is lost: every use of it is undefined or a constraint violation.
- This settles section 1's open point, by reading: after the warning EDG sets the qualifiers to TQ_NONE, so the encoder's refusal
  (`encode.cpp` 42589) never sees a written qualifier. I did not check whether another route builds a qualified function type without #925.

## C++
- #520: closed on purpose, by EDG itself: `decl_inits.c` 5400-5401 makes it an error in C++. Not by the driver's list, not by luck.
- #925: still only a warning, and harmless: C++ ignores the qualifier. p1, p3, p10 and p9 (`q3_p9_cxx.c`) verify and run clean, 4/4.
  But F-corpus-02.c as a file is refused for another line (#70), so its c++20 result says nothing about the qualifier.
- #951: open. `void main(void){}` verifies in c++20; g++ and clang++ refuse it.
- #1609: closed in C++, because there EDG keeps the label and the encoder refuses it (L6 in q1 and q4).

## A second unsound program of the same class: #1609 (blocking)
`q5_asm_after_def_strlen.c`: a defined `static` function gets `__asm__("_strlen")` on a later declaration. In C, EDG drops the label with a
warning ("GNU C ignores", `decls.c` 8359-8375), so the refusal of asm labels (record 0046 item 8, `encode.cpp` 48698 ff.) has nothing to see.
gcc 16 does apply it: its -O0 assembly defines `_strlen` as the program's function, and the call of `strlen` reaches it.
- c23: verified (3 functions), lint clean. gcc -O0: UBSan index out of bounds @ L19; the contract run reports the check @ L18; plain exit 240.
  gcc -O1, -O2 and clang: clean (clang ignores the label).
- `q1_asm_after_def.c` (the same with `exit`): verified in c23; the plain gcc -O0 build crashes (SIGILL), the sanitized one runs over its CPU limit.
- q4 is q5 with a body that the tool reports (`lifetime` @ L9): my mistake in the program, no finding.
- Fix: 1609 on the C list. I found no record of it (notes, decisions, questions, tests, pages). `_strlen` is the macOS symbol, `strlen` Linux's.

## Other C-mode warnings that drop something written (places in third_party/edg/src; by reading unless a program is named)
| number | place | what is dropped | state |
|---|---|---|---|
| 1609 | decls.c:7213 (variable), 8375 (function) | asm label after the definition | OPEN for functions (q5, q1); the variable form is not run |
| 1306 | decls.c:7193, 7224, 8387 | a second, different asm label | the first label stays in the IL and is refused |
| 1168 | decls.c:1128 | asm label on an automatic variable | gcc and clang ignore it too (from memory) |
| 1117 | decls.c:1119 | asm label in a typedef | no meaning known in gcc or clang (from memory) |
| 1155 | declarator.c:5046 | the size of a variable-length member; gcc keeps it | q2 refused, as a struct in a block; clang refuses it too |
| 1160 | layout.c:734, 5060 | an alignment that is too small | needs an attribute or `_Alignas`; the attribute is refused (0011); `_Alignas` not checked |
| 1847 | decls.c:689, 21913 | a misplaced attribute | every written attribute is judged since 0011's amendment of 2026-12-26 |
| 1865 | decls.c:21910 | attributes before a linkage specification | the same gate |
| 1664 | attribute.c:9271 | `alias` on a block-scope function | the same gate |
| 1851 | scope_stk.c:7617 | `static` of a function that is never defined | gcc does the same (from memory); its contract is trusted, as the success line says |

Found by a text search of EDG's messages and a look at each site, so not shown to be complete; what EDG drops without any warning is not covered.
A list that refuses every warning not reviewed would close this class; adding numbers closes only the ones found.
