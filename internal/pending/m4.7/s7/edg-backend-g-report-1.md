# edg-backend-g, report 1: the last hole of question 834

## Outcome
Done. The scan of a specification function's body now accepts a variable only if it is a parameter or automatic local of that body, or a named constant cerastes
registered. R1's two forms and its variants are refused. Nothing existing changed in the survey. Nothing is committed.

- Patch: `$S/part-834b.patch` (one file, `src/backend/encode.cpp`, +76 -6), against `refs/tmp/m4.7-s7-c834a`. [R] It applies with `patch -p1` to c834a and, at an
  offset of 113 lines, to `refs/tmp/m4.7-s7-cs2a`; `-fsyntax-only` of the patched cs2a `encode.cpp` returns 0. Not linked or run on cs2a.
- Tree: `$S/r1-dev` (c834a plus the patch), built; `format.sh --check` there: 159 files conform.
- Tests (not yet in the tree), under `$S/edg-backend-g/tests/memory/`:
  - `static_local_ext_pure_constant_local.cpp` (verified, native-ok)
  - `negative/static_local_ext_unread_pure_system_member_function.cpp` (rejected, L21: R1 form 1)
  - `negative/static_local_ext_unread_pure_system_member_global.cpp` (rejected, L16: R1 form 2)

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`.

## What the patch does [R]
- **Variables.** `mention_global` is now `mention_use`. A first walk of the body's memory region collects its `sc_auto` and `sc_register` variables. A mention
  passes only for one of those or one in `named_`. A registered global keeps its old message. A system file's variable gets the reader's "a global declared in a
  system file". Every other one gets "the variable ..., which is not a local or a parameter of this function" (with the function-name note for `__func__`).
- **Constants.** Both switches are positive now. Address kinds accepted: routine, variable, constant, temporary, and label (no object). Constant kinds with no
  address are named (integer, string, float, complex, imaginary, label difference, designator, void). Anything else is refused.
- **Dynamic initializations.** The old `default` names its five kinds; an unknown one is an internal error.
- **Routines.** I found no "not recognized, so accepted" case in `mention_function`; unchanged. Probes: a system member function, a conversion operator,
  `std::plus`/`integral_constant` call operators, `new`, `delete` and a builtin are all refused.

## Evidence [R] (no Silicon unless said)
- `audit-s2r/p`, 250 probes, c834 against new: R1's `t4` and `t10`, and `t12`-`t17`, `e7`, `u2`, go from accepted to refused. So do `e6_system_var_template`
  and `k13_nttp_struct` (the same form). A few already-refused ones gain a second error. All others are identical, the ordinary `f*` ones included.
- `audit-s2/p`, 218 probes: identical, `q5*`, `q8*`-`q11*`, `q14*` refused as before.
- My own (`edg-backend-g/p`): parameters, nested blocks, `for`, range `for`, `if`/`switch`/`while` declarations, `catch`, structured bindings, statement
  expressions, temporaries, compound literals, VLAs, label addresses, member pointers and file-scope constants (`&K` included) stay accepted.
- Survey (`edg-backend-g/survey`, 12 jobs) against `$S/base`: every Viper file both sides have is identical (31068, plus 152 long tier, plus 10400 self-test
  files). The rejection lines and texts that differ are only of tests added or removed since base (B1, pack, weak): none of an existing test. The other rejected
  tests' 114 texts are identical. Self-test: 0 problems.
  `vpr`, `vpr-long` and `st` of my survey are deleted to save disk; `compare.base.txt` is kept.
- The positive test: `verified (2 functions; ...)` with Silicon (my one Silicon run); g++ and clang++-21 build it and it exits 0.
- Not run: `run_tests.py` (I have no runner), the lints.

## For you to know (no decision blocks)
1. **Newly refused beyond R1, by the rule.** In an *unread* `pure` or predicate body, any standard library variable, also as a plain value:
   `std::numeric_limits<int>::digits`, `std::is_same_v<..>`, `std::integral_constant<..>::value`, `std::true_type::value`, `stdin`, `&std::cout`,
   `&std::nothrow`; also `__func__` and `__PRETTY_FUNCTION__`. No existing test or example has one. A read body already refused the value forms
   ("a variable reference that cannot be read").
2. **Record 0076 item 8** (and a page sentence, if one lists what such a body may not name) should say it positively. Suggested: "Of variables, such a body
   names only its parameters, its local variables and this file's named constants."
3. `&typeid(int)` in an unread body stays accepted: it is a typeid expression, not one of the address constants, and names no object of this file.
4. Unchanged and not mine: a `check` inside an unread `pure` body is accepted and never proved (the auditor's note, `u1_check_in_unread_body`).

No process of mine is left. `$S/r1-dev` (1.1 GB) can be removed after landing.

## Addendum
Must-fail twin added: `edg-backend-g/tests/memory/negative/static_local_ext_pure_constant_local_wrong.cpp` (`error check @ L38`). Run once on frozen/all: the check may not hold at line 38. Both headers pass `--check-headers` in all-wt; my copy there is removed.
