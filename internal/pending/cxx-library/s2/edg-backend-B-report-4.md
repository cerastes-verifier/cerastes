# edg-backend-B: question 2042, GNU `noreturn` in C++ (briefing 4; for the second commit)
Outcome: the WIDE rule is built. Diff against c1c: edg-backend-B-4/noreturn-c1c.diff (also applies to ea5ea37979). No existing test or example changes.
--selftest 1794 passed; the six changed files conform to clang-format. Nothing committed; W untouched; diagnostics.def unchanged.

## Rule text as built (0011, clause (8))
In C++, a function to which any declaration of the unit gives the GNU attribute `noreturn` (`__attribute__((noreturn))`, `((__noreturn__))`,
`[[gnu::noreturn]]`; a system header's `abort`, `exit`, `std::terminate` included; the standard `[[noreturn]]` alone is none) is named in a file
of the program only as the function of a direct call, in a declaration of it, or in a using-declaration. Every other mention is refused
(`unsupported_expression`, at the name): its address, `decltype`, `__typeof__`, `sizeof`, `noexcept`, a template argument, `auto`'s initializer,
an argument of a call. The attribute on an operator (a lambda's), a conversion or a literal operator is refused. Written elsewhere than on a
function, the attribute is refused by item 7 already (tried: variable, typedef, field, parameter, cast, template argument, a second declarator).

## How
- late_checks.cpp `noreturn_functions`: from the IL, the marked functions; every expression node naming one that is no callee is refused; the names
  and, per line and name, the places of the program's OTHER entities of that name go to the driver (VerifyOutput::noreturn, verify_config.h).
- two_readings.cpp `noreturn_findings` (additive, instance D's file) + verify_main.cpp: over the ERASED reading (what compilers compile; contracts
  are not in it), a second net for a mention that leaves no node. A name is passed over before `(`, `::`, `*` or another name, after `.`/`->`
  (unless a static member function), as a declarator after a type's name, after a class key / `goto`, as a label, in a hand `[[cerastes::]]`
  group, and where the line holds that many other entities of the name. One report a line, also against rule (7)'s.

## Measured
- Front end drops noreturn from every type. clang keeps GNU's (also `[[gnu::]]`); g++ keeps it on a pointer's declarator only; `[[noreturn]]` and
  a program's own undeclared-attribute `abort`: none of the three. In the IL every mention tried (20 contexts) has a node.
- Flips (clang4, every test and example, both modes, default library, 25,961 runs): first run 3 (my prototype's faults, sent to you, fixed);
  final: none. The 5 rows left are the base binary's own (vlibc string_src_*). The last edit after that run only accepts more (declarators).
- Refused: audit e1, e2; half B's j2-j4, noreturn_member_type, noreturn_of_the_library_abort; typedef, alias by macro and pasting, static_assert,
  sizeof, using-declared exit, std::terminate, namespace function. Many others are refused earlier by older rules (pointer to noreturn).
- Accepted, 24 programs of own names with <stdlib.h>/<err.h>: variables, parameters, members (`p.exit`, `q->err`), namespace functions and
  variables of the same spelling, contracts naming them, prototypes, labels `exit:`, direct calls.

## Refused though right (the tokens and the IL cannot tell)
`(abort)()` and `(die)(1)`; `void (die)(int);`; a program type, namespace alias or enumerator of such a name where neither `(`, `::`, `*` nor a
name follows (`sizeof(err)` of a type); a prototype's parameter after `>` or `&&` (`std::vector<int>& err`); another entity's mention on a line
of a macro invocation that spans several lines.

## Not covered
Not run: run_selftests.py, the full suite with the prover, --stdlib=libc++, macOS. Tests (tests/**) and pages are not mine and not written.
Old, seen on the way and not this rule: half B's datasizeof.cpp still verifies (`__datasizeof`).
Left: scratch worktree edg-backend-B-4/wt (git worktree, detached) with frozen/edg-backend-B-4-base; clang4 /work/w-old (c1c), /work/w-new,
/work/flips-nr4.*. Nothing of mine is running. Counsel calls: none.
