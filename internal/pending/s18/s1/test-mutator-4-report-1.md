# test-mutator-4 report 1 (S18 session 1: H2 tests for rules (T) and (D), steps 1 to 3 and the base runs of step 4), 2026-12-27 18:25Z

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output or code of this session; [I] = inferred. Counsel calls: none.

## Outcome
- [R] **38 new files in `tests/memory`** (11 rejected, 6 `error` twins, 6 positives, 15 headers), byte for byte the drafts
  of `test-mutator-2/gen2.py`; list: `test-mutator-4/landing-h2f.txt`. No existing test changed by this work
  (`git status`: the only ` M` files are the two of question 1730, as before). `--check-headers tests/memory
  tests/annotations`: 10545 of 10545 ok, 0 orphans.
- [R] On `frozen/base` (Silicon, one run at a time): the 11 rejected files **verify**; their 10 `b` halves verify;
  the 6 `error` twins give exactly their one error; the 6 positives verify (`test-mutator-4/out/base2/`).
- [R] 9 of the `b` halves linked with their `a`: **exit 3** in all 36 runs (gcc and clang, plain and ASan+UBSan;
  `test-mutator-4/link/pairs.log`). The variable pair: link fails (two definitions); with `-fcommon` exit 3 (same 4 runs).
- [R] native-ok of the 6 positives by hand: gcc, clang, g++, clang++ with `-Wall -Wextra -Werror`, by mode.

## Rejected (tag `unsupported_annotation`)
| `negative/own_text_*` | expect | rule |
|---|---|---|
| `enumeration_by_value_param`, `_member`, `_block`, `_range` | L9 (`enum e {...}`) | (T) |
| `enumeration_by_value_result` (the proof is the caller's) | L9 | (T) |
| `redeclared_enumeration` | the definition `void mode_take(enum e v)` | (D) |
| `redeclared_enumeration_in_header` | the same (nothing is completed: (T) does not reach it) | (D) |
| `redeclared_enumeration_pointer` | `void mode_put(enum e *p)` | (D) |
| `redeclared_two_declarations` (header: `unsigned` with the contract, then `enum e`; `.c`: enum) | the definition | (D), "every" |
| `redeclared_two_declarations_first` (same header; `.c`: `unsigned`, empty body; a pin) | the definition | (D), "every" |
| `redeclared_variable` (`enum e own_text_mode = A;`) | that line | (D), variables |
All are c23 only (`c-only`: C++ has no `enum e;` without a base, and no compatible types).

## Must-verify (each with an `error` twin `negative/..._wrong`)
- `enumeration_in_header.c` (both modes), `enumeration_fixed_base.c` (`enum e : int;`, both modes; twin: `k != 3`
  may not hold, the enumerators' range is not assumed), `enumeration_scoped.cpp` (`enum class mode;`, the same twin).
- `redeclared_same.c` (both modes): `int a[]`/`int *`; `int m[][3]`/`int (*)[3]`; `const` on the parameter in the
  definition only, also inside `void (*cb)(const int)`; typedef on either side; `size_t`/`unsigned long`;
  `f()`/`f(void)`; other and missing parameter names; `extern int t[];` completed by the `.c` file, no contract names it.
- `unnamed_parameter.c` (both modes) and `_alias.cpp`: regression S1, no header of the program.

## For the orchestrator
1. [R] **`int m[2][3]` against `int (*m)[3]` is refused on the base**, so counsel's "accepted" is wrong and the
   must-verify cannot be written: `array_parameter_mismatch`, "a pointer here, bound 2 at ... (-Warray-parameter)
   ... (decision 0060)", at the definition. The test uses `int m[][3]`. Nothing for H2 to change.
2. [R] **The `owning`-only redefinition cannot be expressed**: the base refuses every second definition of a
   structure tag, identical or not, also in one file: `unsupported_declaration`, "a second definition of the struct
   tag `box` (C23's compatible redefinition: M8, decision 0043 item 2)". No test written.
3. [R] `redeclared_variable` has a pair only with `-fcommon`. An `extern`-only `.c` declaration is refused on the base
   (M8), and a variable of type pointer to a row too (`unsupported_type`), so an inner bound of a variable has no test.
4. [R] Two header declarations with `enum e` FIRST give no pair: the base refuses the `b` call (`conversion`). The
   test's order (`unsigned` first) is the one that crosses.
5. [I] `redeclared_same.c` is what h2f could refuse by mistake: the array of unknown bound, the nested `const`.

## Not run
`frozen/h2f` (no README yet), so no expect line of the new tests is confirmed against the rules; the other H2 tests
again; the harness; `run_contracts.py`; `check.sh`; `check_doc_examples.py`.
