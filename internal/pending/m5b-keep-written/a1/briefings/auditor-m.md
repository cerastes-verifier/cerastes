# Audit M (Fable, 120 minutes): the field "what the front end vouches for" in the fork

Read `S/briefings/auditor-common.md`, record 0084 (M1 to M9, Tables O and C, "Tests beyond the tables"), then the diff: `git -C C diff af87a2a638 d95d9a74d6` (the snapshot kw-snap-3 of commit 2: the field alone, on the merge of 0035; the recordings are not in it yet; the final commit may differ by what the suites still ask for, and any such change is re-read on its own). Evidence: `S/tables/tc.md` (forms, verdicts, edits), `tc-compiler-list.md`, `to.md`, `S/counsel-report-2.md`, `S/advisor-report-1.md`, the implementer's report `S/edg-backend-A2-report-*.md`, the tests' report `S/test-mutator-A-report-2.md`, `S/suites/m9-bites.txt`, T-V's second pass `S/tables/tv2.md` if it is there.
**The question: is there a path on which a constant that stands for more than one token keeps value 1, a constant that is no zero of the front end's own gains value 2, or a constant that is not the named enumerator keeps value 3?** Write the program that shows it, in C23 or C++20 with GNU extensions, in a context where no expression is recorded (a non-type template argument outside a template) or where one is lost.
Where to look first, in this order:
1. the rows of Table C that rest on M5 alone (E9, E11, E12, E17, E18, E19, builtins that keep the argument's range, `__extension__`, a form that begins and ends in one place of one macro's text, the hand-on with the range unchanged);
2. raw copies that pass `copy_constant` by; **in-place writes** of `integer_value`, `float_value`, `type`, a string's length, through a pointer to the value, a macro or a template copy: no list of the compiler has them (E22 covers what goes through `set_constant_kind`): make this search yourself;
3. an expression lost at a site that part 2 lacks; a constant that gets one after it was allocated;
4. the sharing table (M6: every kind, strings too) and the shared constants that an operand is built from;
5. the carries (parentheses, braces, the two conversions: value the same integer, the sign included; no enumeration, no pointer), the token's global constant and its cached copies;
6. aggregates: the field on the braced list; value 2 set by the callers only; a selected, copied or read aggregate; an empty one;
7. M9: does the comparison stand before every stamp, on every constant that a site makes, on the copy; is the remembered range null wherever it must be.
What is not yours: K (Audit X), the event (Audit P), cerastes's side.
Report: `S/auditor-report-m1.md`.

## State at the start (04:3xZ)
- The names: `a_constant::origin`, `cno_literal` (value 1), `cno_empty_initializer` (2), `cno_enumerator` (3); `an_operand::written_range`; helpers `forget_constant_origin`, `drop_constant_expr`, `clear_origin_of_explained_constant`, `forget_origin_of_shared_string`, `check_operand_constant_origin`.
- Changed since the advisor's read: M6 (strings are shared as before, and one shared between constants whose fields differ holds none: question 2012); the trapped left parenthesis of `sizeof`, `alignof`, `__typeof__` widens the remembered range as the scanner does; the enumerators of C23's fixed-type enumerations; C1 (a) where a constant has an expression and a reference.
- [run] T-V's second pass on the snapshot before (17,344 runs over every verified and error test, the examples and the 62 wrong programs): about 1.9 million constants with value 1, 2,213 with 2, 448 with 3: no computed value holds a field, none holds a field and an expression. So what is left to find is a form that no test has: **write programs, do not re-read the tests.** `S/tables/m9-bites.md` says which clears no test holds.
- A `cerastes-fe` with the field for this workstation: `S/il-analyst-3/` (its state file names the newest build and its wrapper `fe.sh`); stock builds in the lane: `S/tools/rcpfe.sh m86 ...`.
