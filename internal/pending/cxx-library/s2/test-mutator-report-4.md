# test-mutator (third instance), report 4
## STOP: a pinned self-test outcome flips that no approval covers
`MacroChannelCommandLineTests.test_a_command_line_macro_expanded_in_a_system_header_is_refused_without_a_position`, its accepted twin, c23
and c++20. Program: `#include <cerastes.h>` / `#undef putchar` / `#include <stdio.h>`, run with
`-Dputchar(c)=putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)`.
Base 9a8af61c23: every check passes. frozen/w2: exit 2 `verifier_header_name`, no position (the command-line body holds CERASTES_ENSURES).
gcc 16 compiles the file with that -D. It is the filed text of item 10 ("a command-line body ... is refused whatever the program includes"),
but the message then says "unless the program includes that header by its name: write `#include <cerastes.h>`", which the program does:
the remedy is wrong for the command-line route. Not edited. (a) the twin expects the new refusal; (b) item 10 changes.
## 2153's three rows: changed exactly so; UserHeaderPassedByTests 41 of 41 OK on frozen/w2.
## The other driver-calling classes (35) on frozen/w2
317 tests, 111 failures, of which all but the flip above are my runner's: it replaced the fake verifiers too, and the copy has its
fixture directories compiled in from S/audit-w2. Rerun with only the real driver replaced and those paths moved (S/test-mutator3/
frozen2class.py): the 11 failing classes, 146 tests, only the 2 subtests of the flip and 2 of the relative-path case; VlibcSourceFixtureTests
alone with REAL_ROOT moved too: 9 OK. Logs classes2.log, classes3.log, classes4.log.
## Set 1 (half B's programs): written and run on frozen/w2, 28 of 28 OK
- toupper: stdlib_toupper_libstdcxx (rejected call_without_contract), _libcxx (verified, returns 7 natively), _libcxx_wrong.
- make_signed: refused `unsupported_type` under libstdc++, verified 4 under libc++ with its wrong twin (native 3 and 4).
- openmode: refused `unsupported_type`, at the declaration and at the use (I had pre-registered the declaration only: L26 added).
- the six streamoff/catalog tests and doc library_types.cpp now pass a declared variable, not `T{}`; no expect line of theirs moved.
## Set 2 (2155): written, pre-registered, NOT RUN (15799 headers ok); red until edg-backend-B's rule stands
scalar/negative/noexcept_operand_{call,typedef,library_type,noreturn_type,library_value,definition,negated_literal,named_constant,alias,
parameter,pointer,macro}.cpp, scalar/noexcept_literal_operand.cpp (+negative/_wrong), scalar/headers/noexcept_pick.h. All compile with
g++ 16 and clang 21; the positive returns 22122 in g++, clang and clang with libc++, as its contract says. No cast, member or lambda
case: those forms are refused by other rules first, I expect; say if each needs its own test.
