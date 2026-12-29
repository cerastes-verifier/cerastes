# edg-backend-B, instance 3: report
Outcome: rule (7), finding 7 and the command-line change of item 10 stand in W; build/cerastes is built from them; nothing committed; no expect: line
changed. format.sh --check: 183 conform. --selftest: 1750 checks passed.

## For the coordinator
1. NEW (uncommitted) test flips under the command-line change: tests/vlibc/negative/header_name_command_line.c, c23 and c++20. It HAS an include
   (<vlibc/stdlib.h>, -DARM=vlibc_abs), so it now verifies. Its expect lines (rejected ... @ none) are for its author or you to change.
2. tests/scalar/noexcept_literal_operand.cpp and negative/..._wrong.cpp fail with `unsequenced_calls` (an older rule: a sum of five calls). With the
   five calls in separate statements the test verifies and the twin (r == 22222) fails its postcondition (checked: edg-backend-B-3/p/lit*.cpp).
3. Record 0011 (7), words to adjust: the operand is judged after macro replacement (`#define YES true` + `noexcept(YES)` is accepted); the two
   clauses "at the declaration where the front end keeps no place" and "kept without its operand ... is refused" have no case (tokens, not IL).
4. Pages not mine: verifying.adoc / error-messages.adoc need the noexcept rule, and "Names that only cerastes sees" the command-line sentence.

## (7), as built
src/driver/two_readings.{h,cpp}: computed_noexcept_findings / _errors (+ precedes_an_operand, is_truth_or_integer_literal); verify_main.cpp appends
them to late_errors (so: behind every gate, one summary). Judged on the annotated reading's tokens in program files: the IL keeps no entry for a
type the front end folded away (sizeof, a trait's argument), macros are expanded in the reading. late_checks.cpp has no part in it.
`noexcept (` is the specifier unless the token before it can only begin an operand (closed list). False refusals, only where nothing else refuses:
the operator after `)`, `&&`, `&`, `>`, `}` or a name (the operator in code is refused today anyway). Caret: at the line's start where the line
holds the word twice or a macro wrote it.
Attacks: the auditor's ub1, ub2, nr3, nr4, z3b, y8, y11, y14, y17-y19, x1 refused; typedef, alias, parameter, pointer, static_assert, macro,
pasted word, -D, user header, `#pragma` between: refused (by it or by an older rule). noexcept, (true), (false), (1), ((false)), (0x1u), throw(),
<string>/<utility>/<type_traits>, __THROW: accepted. Probed siblings (operator in code, requires-expression, default member initializer): each
refused by an older rule.

## Item 10
- Finding 7: the namespace `cerastes` is a name in C++ only (late_checks.cpp names_of_the_headers); o10.c accepted.
- Command line: a name in a -D replacement list (also one formed from such pieces) is excused by an include line that names its header anywhere
  (conditional lines by the listing: pragma_gate.cpp standing_late_errors, read.line 0). A name that -D itself defines stays refused.
  Probed: include outside / in a live group accepts; skipped group or none refuses.

## Runs
- clang4 cxxlib-s2, all tests and examples, both modes, default library (25,936 runs; (7) + finding 7): no flip. Its 5 rows (tests/vlibc/negative/
  string_src_*, c23) are the base binary's own (built in another directory, it does not know vlibc's sources there); the new binary matches them.
- After the command-line change: the 39 files with -D/-U options (68 runs): only item 1.
- MacroChannelCommandLineTests 5/5 OK (the flipped twin passes). header_name_* 46 files: 107 pass, 2 fail (item 1). noexcept_* 14 files: 2 fail (item 2).
- Not run: run_selftests.py, the full run_tests.py with the prover, --stdlib=libc++, macOS. Counsel calls: none.
Left: clang4 /work/w-new, /work/w-old (base), /work/flips-noexcept.*, /work/flips-d.*; nothing running.
