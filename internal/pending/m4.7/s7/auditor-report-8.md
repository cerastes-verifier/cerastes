# Re-read R1 of question 834 (commit bb73a977ab, `refs/tmp/m4.7-s7-c834`; frozen build `all`)

## Verdict: 834 can land. No blocking item.
- R1's two forms and all its variants are refused.
- I found nothing that carries the address of an internal function or of a file's variable into an unread body and is still accepted.
- One should-fix: the rule now also refuses library constants that are only named at compile time (`static_assert(std::is_same_v<..>)`), even in a `pure` function that is read and that `base` verifies. It fails closed.

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Probes are in `$S/audit-834b/p/<name>/`. I ran everything below unless it is marked [read] or [not run].

## Blocking
None.

## Should fix
**1. Names that are never evaluated are refused too, in read bodies as well.** The scan counts a mention inside `static_assert`, `if constexpr`, `sizeof` and `decltype`. For example (`w9_sa_read`):
```cpp
[[cerastes::pure]] int f(int x) CERASTES_REQUIRES(x == 0) { static_assert(std::is_same_v<int, int>); return x; }
```
- `base` with Silicon: `verified (2 functions; ...)`.
- `all`: `error #cerastes-unsupported_expression: a global declared in a system file (`is_same_v`; ...)`.

| Probe | Form in a `pure` body | base | s2f | all |
|---|---|---|---|---|
| `w9_sa_read` | `static_assert(std::is_same_v<..>)`, read | accepted | accepted | refused |
| `w2`, `w3` | the same, and with `numeric_limits<int>::digits`, unread | accepted | accepted | refused |
| `w6` | `if constexpr (std::is_same_v<..>)`, unread | accepted | accepted | refused |
| `w4` | `x + std::numeric_limits<int>::digits`, unread | accepted | accepted | refused |
| `w1`, `w7` | `sizeof(gx)`, `decltype(gx)`, unread | accepted | refused | refused |
| `w5` | `static_assert(std::numeric_limits<int>::max() == INT_MAX)`, unread | accepted | refused | refused |

`edg-backend-g-report-1.md` item 1 says a read body already refused the value forms. That is true of `w8` (`digits` as a value), not of `w9`.

No existing test has such a form, so this need not hold up the landing. What I would do:
- Say it on the page and in record 0076 item 8: "also inside `sizeof`, `decltype` or a `static_assert`".
- Leave accepting unevaluated names to a later row. Do not narrow the scan now.

**2. `$S/frozen/c834` is a stale build.** Its README says it was built from `c834a`, before this fix. It still accepts all 12 R1 programs. Do not use it as evidence for this commit: `all` holds the same scan code as the commit (I diffed that section) and its checksums are good.

## Note
The page sentence in `annotations.adoc` names global variables and other functions only. A lambda, an `asm` statement and `__func__` in such a body are refused too. Record 0076 item 8 gives the first two; the page gives none.

## Found sound
**Point 1: R1.** `t4`, `t10`, `t12` to `t17`, `e7`, `u2`, `e6` and `k13` are all refused by the new rule. I reproduced the original hole: `base` with Silicon says `verified` for `t4` and `t10`, and all four binaries (gcc and clang, -O0 and -O2) exit 1.

**Point 2: what the rule accepts.**
- **Registered named constants.** Only a variable whose initializer is an integer constant gets into `named_` [read], so none can hold an address. These are refused at the declaration:
  - a `const` or `constexpr` pointer, function pointer or reference
  - a `const` structure or an array of pointers
  - an integer made from an address (C and C++)
  - a static member, a member of a class template, a variable template
  - an `inline constexpr` pointer or one in a namespace
  - a file-scope structured binding

  C23 `constexpr` is not parsed by the front end in C mode, so that form cannot occur.
- **Library templates** (libc++, 69 probes). Refused:
  - `&IC::value` through a reference, `?:`, a comma, an array, `void *`, an integer, a statement expression, every kind of declaration, a default argument, `throw`, `new`, a result or an out-parameter
  - a structure as template argument, copied, bound or passed
  - `std::unique_ptr` with a deleter that is an internal function, also empty, in an array, as a temporary or bound to a reference
- **Default arguments:** refused for an address, an assignment, a reference and a function call.
- **Locals.** Each `dik_*` kind was checked:

| Kind | Evidence |
|---|---|
| any kind with a destructor | looked at before the switch [read]; the `unique_ptr` probes |
| `dik_zero` | carries no expression [read] |
| `dik_constant` | aggregates, designators, ranges, repeats, compound literals |
| `dik_nonconstant_aggregate` | brace initializers and default member initializers with `(gx = 5)` |
| `dik_expression` | `alignas`, `goto`, conditions |
| `dik_constructor` | `tuple`, `optional`, `atomic`, `span`, `reference_wrapper`, `constexpr` ones too |
| `dik_bitwise_copy` | `v01` to `v07`, with a side effect in the copied expression |
| `dik_class_result_via_ctor` | the front end's walk follows its expression [read]; its call must name a function |
| `dik_lambda` | refused whole [read] |

  - Structured bindings (`initk_binding`) of a global array or structure are refused in 9 forms.
  - A `static` local is refused whole.
- **Constants.** `(int)(unsigned long)&gx`, address differences and comparisons, and a pointer to a member function are refused. A pointer to a data member, a label, a string and a designator carry no address.
- **The scan cannot be skipped for an accepted program.** It is skipped only when something was reported, and reports are never taken back [read].

**Point 3: the rest of the body.**
- *Refused by the scan:* library call operators and conversion operators, a call through a converted function pointer, a user-defined literal, an operator on an enumeration, `delete`, placement `new`, `cleanup`, function try blocks, `std::array ==`.
- *Refused before the scan:* a local class of any kind (so its `operator()`, conversion and member functions), a class with member functions, friends or a defaulted comparison, a coroutine's promise type, concepts and abbreviated templates.
- *Internal functions named like cerastes's own* (`N::cerastes_owns`, an overload) are scanned like any other. So are functions marked `pure` only on one declaration.

**Point 4: over-refusal.**
- *Existing tests:* all 517 `expect: verified` tests and doc examples that mention `pure` or a predicate are accepted by `all` without Silicon. This leaves out `tests/long` and tests with `verify-options`. It checks acceptance only, not that the Viper is the same.
- *Ordinary functions:* 22 of my 32 are accepted, among them a `constexpr` local, named constants of a namespace (by value, address, reference, alias, unnamed), structured bindings of a parameter, a pointer and an array, enumerators, strings, `INT_MAX`, a variable length array, a label and `catch`. Eight of them verify with Silicon.
- *The other ten:* `__func__` (C and C++), a `const` array, a `static` local (three forms), an enumeration in a block, a library constant, and two that use C23 `constexpr`, which the front end does not parse.

**Tests and new trust.** The three tests of the fix give their `expect:` verdicts and lines (L21, L16, `verified`). The commit adds no inhale, assume or axiom under `src/`.

## Leak probes that were accepted
Four, and none is a counterexample:
- `E06_K_ext` and `t20_constwrite` return the address of a `const` integer; writing through it is undefined.
- `u13_neighbour_const` only reads a named constant.
- `r07_lemma` has a body that mentions nothing.

## Not reached
- A user's own library read as a system header (a destructor, a default member initializer or a virtual function over a template argument). The driver refuses `#pragma GCC system_header`, and the test directory for this lies in a checkout I do not write to. The libc++ forms above stand in for it.
- About nine leak probes stopped at a front-end error (for example `b9`, `q22`, `n09_enum`, `L27`, `v13`, `t01`) and prove nothing. Probes with a local class show the scan only where they also report the global.
- The lints, the VIR self-test, `run_tests.py`, and identity of the Viper files [not run].

## Runs
- 16 verifier runs with Silicon allowed, at most 4 at a time. About 940 without Silicon, 8 at a time. All went through `memrun`, and none was killed.
- Native: `t4` and `t10` with gcc and clang at -O0 and -O2.
- No process of mine is left. I wrote only under `$S/audit-834b/` (6.3 MB, binaries deleted) and changed no tracked file.
- I wrote no `auditor-report-<n>.md`, because my own instructions forbid report files. This message is the only copy.

