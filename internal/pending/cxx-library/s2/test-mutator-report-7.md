# test-mutator (fourth instance), report 7: record 0011 (8), GNU `noreturn` in C++ (question 2042)
Done: 18 files under tests/scalar/, prefix noreturn_gnu_type_, appended to S/test-mutator4/c2-files.txt (now 50; list of these: n-files.txt).
With frozen/x2: 28 passed, 0 failed; --stdlib=libc++: 18 passed, 0 failed; --check-headers 15844/15844. No file of HEAD touched.
Must fail under (8), 8: address_of_exit, decltype_abort, bracket_spelling, added_later, through_macro, audit_e1, audit_e2, operator.
All 8 VERIFY with frozen/c1d (no rule). Seven of them: g++-16 and g++ return 0, clang++-21 returns 1 (claim false for clang);
operator has no run (the operator has no definition), it is the rule's own clause.
Older rule first, 2 pins: auto_variable (`auto p = &die`: `unsupported_type`, pointer to a noreturn function, with and without (8));
c_address.c (C: `unsupported_expression`, same driver answer as before). No `auto` form reaches (8): a pointer variable is refused by
the older rule, and `__is_same` in code is refused too (`enk_builtin_operation`).
Verified, each with a `_wrong` twin: calls (exit, abort, std::exit), err_names (<err.h>: local, member, parameter `err`),
standard_address (`[[noreturn]]`, address under decltype as a template argument), using_declaration (namespace and block scope).
## Finding for edg-backend-B / the audit (not pinned by a test)
`__attribute__((noreturn)) void ex(int);` with `#define DIE ex` and `decltype(&DIE)`: TWO errors for one mention, one at the `#define`
line (the IL's place) and one at the use (the token pass). Fail-closed; the text says one report a line, and the `#define` line is a
poor place. Program: S/test-mutator4/n/macro2.cpp. A function-like macro that gets the name as an argument gives one (through_macro).
Note: W's build/cerastes was rebuilt at 15:49 and now has the rule. Not run: macOS. No process of mine runs.
