# Re-read 841R2 (M4.7 session 8): report of the soundness-auditor (auditor-7, Opus)

**Verdict: ready. No blocking finding. R1 is closed, and I found no pair in scope that verifies and is false natively.**
Binary `S/frozen/q841d` (SHA256SUMS checked); code read: `S/q841-dev/src/backend/encode.cpp` 10973-11132 (and its callers), `decl_typedef` in EDG's `decls.c`. Everything is [R] (run or read by me) unless marked [I].
"False" = the caller's `check` is false in the linked binary; every pair was linked with g++ 16 and clang++ 21 at -O0 and -O2, in both orders. Programs `S/audit-841r2/p/<a..e>/<name>`.

## Blocking
None.

## What was checked
1. **R1's pairs.** All 20 named in 841R are refused in both files, at `slot`, `tag` or `proto` (`typeof` 9, `typeof` of an enumeration 1, `decltype` 1, alias 9). Of all 841R pairs of the sets z y u n k t re s, those that both files still accept are true or do not link (one symbol), but for three that write something above the `#include` (`cfg_spec`, `own_range_macroarg`, `sf_type`: the stated trust, out of scope).
2. **240 new pairs** (each through the front end and natively). None is accepted in both files and false.
   - *Refused by this rule, as they should be:* a typedef of a pointer, a pointer to a pointer, an array or a `const` form of the unnamed type (before or after the braces); `typeof` of a variable, a dereference, a sum, under an attribute, or redeclared; `decltype`, `__remove_pointer`, `__remove_cvref`, `std::type_identity`, `std::remove_const_t` of one; a typedef or using-declaration of an alias, also with the same name in another namespace; unnamed enumerations with and without enumerators; types of unnamed, nested unnamed and `inline` unnamed namespaces.
   - *The attack on the new test itself:* the front end's name comes from a `typeof` in another namespace or in a function's body, and a typedef of the same name in the type's own scope reaches the type another way (`px_ns_*`, `px_fn_*`, `tx_*`). Refused every time: only a direct definition leaves the type itself behind an ordinary typedef entry [the last clause I, from `decl_typedef`: one entry per name and scope].
   - *Refused earlier, for another reason:* nested and block-scope types, member functions, base classes, class templates, unions, library types, `aligned`, `mode`, `visibility`, `abi_tag`, `may_alias`, `packed`.
   - *`extern "C"`* over a type without linkage (in a block, by an earlier declaration, in a namespace): accepted, and one symbol with both compilers (`nm`: `W tag`, `u`/`V slot`). `extern "C++"` inside `extern "C"` is refused.
3. **Over-refusal: none in ordinary headers.** Accepted and true natively: `typedef struct { ... } T;` in C and C++, `struct T_ { ... } typedef T;`, `typedef struct T { ... } T;`, `struct { ... } typedef T;`, `A, B`, `*P, T`, `A, *B, C`, `Q[2], T`, `(T)`, a chain, a redeclaration, `extern "C"`, namespaces (nested, inline, reopened, aliased, by using-declaration), `unused` and `deprecated` in every position, an alias or `typeof` of a named type, enumerations with and without a base or enumerators. 17 of these pairs were also run with Silicon: 34 files, all `verified`.

## Should fix (a test, not the rule)
1. **No must-fail test covers an enumeration.** The rule has a branch of its own for one (`tk_integer` with `enum_type`, and the enumeration's own `originally_unnamed`, encode.cpp 11006 and 11099), and none of the C++ `static_header_*` drafts in `S/tmc-841/tests/memory` contains an `enum`. The code is right today. A pair that is false natively with both compilers and refused in both files: `p/c/px_enum_typeof`
   (`typedef enum : int { } *P; typedef __typeof__(*P()) S; inline S slot;`). An enumeration of an unnamed namespace as a function's parameter: `p/c/sc_anonenum` (judged with clang++ only).

## Notes (one line each; nothing to do before the commit)
- **For M5 and M7, wrong when their refusals are lifted, unreachable today:** (a) `linkage_is_external` looks at a function's type, not at its class: a `static` member function of a class named by `typeof`, an alias or an unnamed namespace is false natively (`sm_typeof`, `sm_anon` with both compilers, `sm_using`, `sm_nest`, `sm_tmpl`, `fn_tmpl` with g++). (b) New: g++ settles the linkage of a template instance when it is first mentioned, so `typedef struct { struct In { int y; } in; W<In> w; } T; inline W<T::In> slot;` is per file with g++, though every name in it passes the rule [the pass is I] (`ta_in`, `ta_in_ptr`, `ta_enum`, `ta_declr`, `ta_this`). Both belong in the record's sentence on what M5 and M7 must extend.
- A contract over a type written `typeof(sl0)` is refused at `sl0` on the typedef's line, also where C linkage makes it safe (`ec_var_unn`): fail closed, as the record says of `typeof` operands.
- g++ 16 crashes on a member `int (*cb)(T *)` with `T` in an unnamed namespace (841R saw it too), so those pairs were judged with clang++ and by `nm`.

## Not done
The identity comparisons, `run_tests.py`, the lints and `check.sh`; test-mutator's new drafts were read in his report 6 only, not run. Modes other than C++20 and C23 were not tried.

## Runs
36 Silicon runs, five at a time through `memrun`, none killed; two of them failed on my own `(void)t` in the program (`lifetime`) and verify without it. 954 front-end outputs without Silicon. 03:15 to 03:24 UTC. No process left; nothing written outside `S/audit-841r2/`.
