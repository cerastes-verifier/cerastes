# Audit 1020 (soundness-auditor): the comparison of the two readings

Audited: worktree m5b-q1020 against main a2c6abbe. Probes: /tmp/claude-1000/s/459125290560/scratchpad/audit-1020/p/ ;
helper /tmp/claude-1000/s/459125290560/scratchpad/audit-1020/rd.sh (prints either reading as the driver's child does).
"accepted" below = the no-prover hook printed "Silicon did not finish within 0 seconds".

**Verdict: not sound as built. One blocking finding (1): a wrong program verifies.**

**Which binary.** Every run here is of build/cerastes dated 14:02:59 local (19:02:59Z). src/driver/two_readings.cpp was
changed at 14:19:35 local and not rebuilt while I tested. I read the newer source; I ran the older binary. Finding 1 is in
code the newer source still has (tokenize, is_id_start), but it has to be re-run on the rebuilt binary.

## 1. BLOCKING: a token boundary that the preprocessed text does not show
- p/j1.c: `cerastes verify` (one real Silicon run) -> "verified (1 function ...)", exit 0; the contract is `r == 1`.
  gcc -std=c23 and clang-21 -std=c23: f() = 2.
- p/j1.cpp: accepted (hook only, no real run); g++ and clang++-21 -std=c++20: f() = 2.
- p/j3.c (the mirror, contract `r == 2`): accepted (hook only); gcc and clang-21: f() = 1.
- How: a selector macro (`__VA_OPT__`) picks `a##b` when the annotation is there and `ID(a)ID(b)` when it is not, with
  `sizeof` and a variable `é` (UTF-8). cerastes reads one identifier `sizeofé`, the compilers read `sizeof é`. Both
  readings print `return sizeofé;` (rd.sh output seen), so the token lists are equal.
- Cause: src/driver/two_readings.cpp:345 (tokenize) takes token boundaries from white space in the text, and :80-84 takes
  a byte >= 0x80 as an identifier character. The front end's -E puts a blank between two expanded tokens only by the
  category of the two characters (third_party/edg/src/lexical.c:5699-5738); a byte >= 0x80 and `\` are not identifier
  characters there, so no blank is printed.
- Fix, two options: (a) the hidden preprocess mode prints one preprocessing token per line (from the token stream, a fork
  change or a hook), so no boundary is inferred from text; (b) stopgap, fail closed: in tokenize refuse any identifier or
  number token outside a literal that holds a byte >= 0x80 or `\`, in either reading (refuses UTF-8 names; universal
  character names are refused already).
- Owed with it: p/j1.c as a must-fail test; a self-test that prints each pair of token kinds through `ID(a)ID(b)` and
  checks that the text splits into the same two tokens.
- Other pairs printed without a blank (65 x 65 token pairs, C and C++, plus a few): number + character literal (`1'c'`),
  `R` + string (C++), character literal + identifier (C++), `0x1p` + sign, `.` + `*`, and in C `:` with `<`, `%`, `>`,
  `:`. For each I found no pair of valid programs (by reasoning, not a proof); they split into bigger tokens that keep
  every character, or fail to split (a refusal).

## 2. SHOULD FIX: the binary is behind the source
- See "Which binary". On it, p/u/u0.c reports "another compiler reads the file" at line 2; the `#include` is on line 4.
  That is the defect the tests report names (two off here, not one). tests/annotations/negative/two_readings_unread_file.c
  fails until the rebuild; its expect line must not be edited.

## 3. SHOULD FIX (invariant 2): a rule with no must-fail test
- two_readings.cpp:529-540, "a `#` line or a _Pragma stands inside an annotation": the message is in no test, not in
  selftest.cpp, not in test_run_tests.py. The rule does fire: p/e/e40.c is refused at line 3. Add it as a must-fail test.
- "cannot be split into tokens" is in the self-test only; "killed by a signal" and the 300 s limit have no test (notes).

## 4. NOTE: a `#pragma` line inside an annotation macro's argument
- p/e/e30.c: neither reading prints the line, the compile run acts on it (the struct is refused as packed). So rule 3
  cannot see it and both readings agree. gcc and clang-21 refuse such a program (errors seen), so no binary differs.
- cerastes accepts p/e/e33.c (`push_macro`/`pop_macro` there) and p/e/e34.c (`#pragma once` there). The record's "it also
  sees every wrong program of the preprocessor channel" is too wide for this form. Older class (0074 item 18).

## 5. NOTE: the static assertion that replaced `#error`
- A macro named `_Static_assert` or `static_assert` before the header: refused by the comparison (p/h2.c, p/h3.cpp: the
  `;` stays in the erased reading). The message points at cerastes.h line 139 / 119, not at the user's `#define`.
  `-D` of either name is refused by the driver.
- A run that lost its attributes: no route found (`#define __has_c_attribute`, `#undef CERASTES_H`, `-D`, `-U`, all
  refused: p/h1.c, p/g1.c). If one existed, an empty `_Static_assert` macro would remove the guard from all three runs
  alike and the comparison would pass: there the guard is weaker than `#error` was. Not determined beyond those tries.
  Patch: add both names to `fixed[]` in src/backend/annotation_checks.cpp:1728.
- Taken away in four spellings (two names x `false`/`0`) where the header writes two, and wherever it stands: p/e/e08.c
  (the guard's text by hand under `#ifndef CERASTES_ATTRIBUTES_`) is accepted. gcc fails on that text, so no binary.

## 6. NOTE: exit classes
- A child whose output cannot be written exits 4 (stdout on /dev/full). For the erased child the driver calls that a
  refusal of the program (exit 2), not a tool failure (exit 3). Fail closed either way.
- verify_main.cpp, preprocess_command: `fflush(stdout) != 0` misses an earlier failed write; test `ferror(stdout)` too.
  Reasoning only, no accepted program shown.

## 7. NOTE: stated limits seen
- `#ifdef __CERASTES__` is accepted (p/h4.c), as the record says. `__EDG__` (p/h5.c), a pasted `__has_c_attribute`
  (p/h6.c) and `CERASTES_ATTRIBUTES_` changing a token (p/h7.c) are refused.

## What held (reproduced)
- Options: both children get the run's whole command line (verify_main.cpp:698) and the scrubbed environment (:786
  before :791); the annotated one differs by `register_attribute_namespace` only (register_attributes.cpp:116-119).
- Skip paths: none found by reading (the check is before the Viper files and Silicon); `--keep-vpr` accepted after it,
  two files and an empty file refused, `-E` refused.
- Erasure shapes: group with a second attribute compared whole (p/e/e01.c accepted, same tokens both sides);
  hand-written unfolding refused (spec_call_in_code); `using cerastes:` refused; hand-written lemma anchor refused (ghost);
  `#line` refused (line_directive_in_verify), so a file name cannot be faked into cerastes's reading.
- 1021: `#if ('a' << 25) < 0` refused, error #3634 (p/e/e10.c); `#pragma diag_suppress pp_value_wraps` and
  `#pragma diag_warning 3634` refused. The option is in both children's command line too.
- Over-refusals: 16 wrapper and test-macro shapes accepted (p/o/). Six more of my shapes were refused by older rules for
  mistakes of mine (placement, a tautology, a template): no evidence either way.
- Tests: all 21 `negative/two_readings_*` carry `rejected cerastes-annotation_changes_program`; 7 positives.

## Not reproduced / not determined
- `cerastes --selftest` (1000 checks), format check, timings, the harness self-test, the suite: not run.
- p/j1.cpp and p/j3.c: accepted through the hook only, no real Silicon run.
- Point 4 beyond the probes above (`#pragma`, `#include`, `#define` in an argument; `__LINE__` refused by an older
  rule): `__COUNTER__`, `__TIME__`, the re-run on two differing string literals were not probed.
- A full disk cutting an output: not reproduced.
