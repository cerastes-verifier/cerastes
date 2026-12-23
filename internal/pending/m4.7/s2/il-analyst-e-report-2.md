# il-analyst-e report 2: (C) reads any two integer types of one width as one type (M4.7 session 2)

**Outcome: built and checked. It refuses no existing `verified` or `error` test and changes no Viper. Only the four new `static_local_ext_reject_sign_*` tests turn from accepted to refused, at the line each expects.** 2026-12-22, 08:13Z to 08:19Z. No process of mine is running.

## Changed [R]
- `src/vir/vir.cpp`: `same_for_output` no longer asks for an enumeration (two `Kind::Int` types, neither a function-pointer type, same `bits`); `bool` is another kind and stays apart. `has_enum_twin` renamed `has_inexact_twin`. `Type::==`, `cov_of`, "handed out", (A), (B) untouched.
- `src/vir/vir.h`: the comment.
- `src/backend/encode.cpp` (the message only): "gives `owns` of type `int` that may be the local or a part of it, which no condition of this version says".
- `src/viper/selftest_cases75.inc`: rejections `fnptr_rej_decl_unclear_sign_{direct,depth,leaf}`; acceptances `fnptr_decl_handed_char_as_schar` (covered: the wrong `check` fails) and `fnptr_decl_handed_other_width` (`short*` beside a `static int`: verifies). Helper renamed `sel_type_output`.
- `src/vir/check.cpp`: unchanged.
- sha256: vir.cpp f4ce664c..., vir.h fb4efdd5..., encode.cpp fb198faf..., selftest_cases75.inc 11a48799....

## For test-mutator-f: what is refused now that `frozen/x4` accepted
Hook only, `frozen/x4` against the new build, over 364 files (`il-analyst-e/regen.list`: `static_local_ext_*`, `fnptr_ext_*`, the `static_local_*` doc examples, and every test or doc example with a `static` local).
- `verified` / `error` tests: 581 expected, 581 written by both, 0 missing, **581 identical, 0 differences. None is newly refused; no `leaf_kinds` test needs reshaping.**
- `rejected` tests (115 runs): after normalising the message's wording, 8 runs differ, all of them `tests/memory/negative/static_local_ext_reject_sign_{char,int,long_reverse,member}.c` (both modes; untracked, new). x4 accepts them; the new build gives `unsupported_declaration` at L14, L14, L14, L20, as their `expect:` lines say.

## Checks [R]
- VIR self-test: 4860 lowering cases, 1483 rejection cases, 0 problems. `$S/base/st` and `$S/x3/st`: 0 missing, 0 differ.
- Silicon on the three acceptance `.vpr`: `enum_not_handed` and `other_width` succeed; `char_as_schar` fails its one assert (`loc(GB_give__n__0(), 0).v_schar == 0`), which is the case's expectation. `lint_viper`: 3 files clean.
- `format.sh --check`: 140 files conform.

## Not run
A negative control of the three new rejection cases (no build with the old clause); `run_tests.py`; the whole suite's Viper (the change needs a `static` local, and every test file with one that the grep found is in the list); the full lint.

## Record
At 08:19Z record 0076 (C) in the worktree already reads the wider rule, and no "needs a cast" sentence is left in it (grep). Nothing needed from me.
