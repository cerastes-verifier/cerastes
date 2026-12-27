# test-mutator-A, report 2: the fork's tests of the field (commit 2) and of the event (commit 4)

`S` = the session directory, `F` = the fork's worktree, `D` = `S/test-mutator-A/p2`.

## Outcome
The field's tests are written and in F (untracked, for edg-backend-A2's commit 2): 8 tests, 2 cases each (GNU 150000, clang
210108), 61+17+37+49+16+54+23+22 assertions (`//match_regex:`, each negative one with a twin that the record exists).
[run] On the pin (no field), both cases of every test compile, and the assertions that fail are exactly the positive ones
(value 1, 2 or 3 expected); every negative one finds its record. **Nothing is shown to bite yet:** there is no build with the
field. The event's sources are written but not in F: the line format is edg-backend-A2's and not known.

## The tests (F/tests/tests/changes/GH-constant-origin-*)
| test | what (record 0084) | positive / negative |
|---|---|---|
| birth/ (+ pre.h) | M2 and Table O: literals, parentheses, macros, header, keywords, strings, written lists, M5's two carries, enum initializers; lexer strings, `__func__`, pointer to member, UDL, implicit enumerator | value 1 / none |
| zero.sft.cpp | value 2: `{}`, `T{}`, `(T{})`, pointer, empty aggregate, left-out member, main's return; `__builtin_FILE`; M6: a zero and a computed zero of one value, both orders, and the same for a literal | value 2 / none, and the pair |
| operand.sft.cpp | M5 over a literal, template argument (no expression): Table C's grammar forms, `CHOOSE` (M9 blind), `F` (M9 sees), reads of named constant, element, `*p`, member, selection | 1 control / 26 none |
| zero-operand.sft.cpp | M5 over `T{}` | 2 controls / none |
| list-operand.sft.cpp | M4/M5: a braced list and its members through `?:`, comma, casts, `__extension__`, `arr[COND].s`, a named constant | lists as written value 1 / none |
| enum.sft.cpp | value 3 as named (initializer, element, case label, parentheses, argument, qualified); none for `+A`, casts, `?:`, comma, `A+0`, conversion, template parameter, named constant; a definition never holds 3 | value 3 / none |
| c.sft.c | C forms beside their kept expression (M4: no constant has both, asserted in every test), literal inside, braces, `{}`, static compound literal, cut string | |
| long-list.sft.c | M5's carry where no expression is recorded in C (static list > 1000): unchanged value kept; `'\xfe'`, `4294967293u`, `300`, `1.0`, `4294967292u`, `_Bool 2` not | |

## What no test can show, or does not show, and why
- `_Generic`, `__builtin_choose_expr`, statement expressions: C++ has no such form in a context that records none; in C every
  context records one, so M4 already gives no value there. They rest on M5 alone and **these tests cannot make their edits
  bite** (the C test only pins the result). `<?` `>?`: not accepted in any mode tried. `__builtin_addressof`: an address holds
  no value of the field anyway.
- Value 3 in C: every enumerator use found in C is converted or recorded, so only "a definition never holds 3" is asserted.
- A `static_assert` message is no constant record in the display; `#embed`, `#if`, pragma and module constants; a
  class-valued default argument; `P{}` of a class with members; the long list in C++.
- M5 alone by the record (M9 does not see): `__extension__`, `CHOOSE`, a builtin that keeps its argument's range, and what is
  folded on IL nodes. Which case each removed edit catches is the m9-bites run's to show (not run).
- Value 1 on the aggregate of `B9{2119, 2120}` (`list-operand`, c9) is my reading of Table O (R-TEMP) and C1 (e): if the
  implementation gives none there, that is a question, not a test to weaken.

## Event (commit 4), `D/gen_event.py`
C, C++ (`--list_preprocessing_events`, GNU and clang) and `__pragma`: operand written directly, by a macro, a macro's argument,
a stringized and a pasted token, nested macros, a system header's macro (operand and whole operator), `(` and `)` from other
macros, the four parts on four lines, the operator from a macro, several events sharing a chain's storage. [run on the pin]
19 events in the C++ source; its last case (the known limit, `ID(SEP) (__COUNTER__)`) does not parse outside `-E` and will
move to a file of its own; the `__pragma` file was not run (the runner adds `--clang_version`).

## Needed next
A build label with the field, then one with M5's clears off; the event's line format; the `.rto` recordings to review line
by line. Note for edg-backend-A2: `S/test-mutator-A-to-A2.md`.

## Side observation, not ours
[run] On unmodified upstream `6c9d69db9f`, `enum E { V = 1 + 1 }; void f() { E v = V; }` with `--il_display` shows the
file-scope enumerator's name as `**possible non-file-scope ptr**`. The enum test leaves names out of its filter.

## How it was run
Stock `cpfe` of the pin in the lane, one at a time, through `D/remote.sh` (a fresh `tmp.*` directory per run, removed);
`D/check.py <label> <tests>` filters with F's own `edg-il-filter` and evaluates the assertions. No build, no `edgy`. No
counsel call. Nothing of mine is running.
