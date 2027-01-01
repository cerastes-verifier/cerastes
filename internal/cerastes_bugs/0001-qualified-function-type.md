# 0001 — A function declared through a qualified function type is verified, and gcc gives the qualifier a meaning that breaks it

- **Kind:** unsound
- **Found:** 2026-12-31, by S10's evaluation, the corpus lane (CH2O `tests/undefined-ellison/unsorted/j066a.c`, `j066c.c` at
  `1afb3f615`), made worse by its confirmation round, at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0011 item 4 (the two readings of a program) and item 9 (the front end's warnings); 0076 item 9 (pointers to
  qualified function types are refused: the refusal never sees them)

## Summary
In C, a type qualifier on a function type is undefined behaviour (C23 6.7.4.1). gcc gives it a meaning: a function whose
type is `volatile` does not return, a function whose type is `const` has no effects. EDG drops the qualifier with warning
#925, "type qualifiers on function types are ignored", and cerastes verifies the function that is left. The program that gcc
builds is another one: control runs on behind a call that gcc believes never returns, or the call is removed.

## Reproducer
`internal/pending/s10/corpus/findings/confirmed/p10_min.c`:
```c
#include <cerastes.h>
typedef void fun(void);
volatile fun g;
void g(void) CERASTES_ENSURES(1 == 1)
{
}
int main(void)
{
  g();
  return 0;
}
```
**Actual:** `cerastes verify --std=c23` prints the front end's warning #925 and then `verified (2 functions; ..)`, status 0. The
lint accepts the kept Viper.
**Expected:** a refusal at line 3 (C23 6.7.4.1: a qualified function type is undefined behaviour), as for a pointer to such a
type (`src/backend/encode.cpp` 42589, "a pointer to a qualified function type (M8)").

Beside it, in the same directory: `p1_volatile_fn.c`; `p9_volatile_fnptr.c` (a parameter `volatile step_fn *f`: the refusal in
`encode.cpp` does not fire); `p3_const_fn_asan.c` (`const fun next;`: gcc drops the call at `-O0`, and the next line reads `a[-1]`).

## Confirmation
- **W1.** gcc 16.2, `-std=c23`: `p10_min.c` under `-fsanitize=address,undefined` reports "execution reached an unreachable
  program point" at line 6, at `-O0` and `-O2`; without sanitizers it ends with status 133 (a trap) at both. gcc's own warning
  is "'noreturn' function does return". `p9_volatile_fnptr.c` ends with 139 at `-O0` and 133 at `-O2`. `p3_const_fn_asan.c` reads
  out of bounds at `-O0` and runs clean at `-O2`.
- Apple clang 21 ignores the qualifier: its builds run clean. In C++ the qualifier is ignored by the standard ([dcl.fct]),
  and g++'s builds run clean: **the bug is C mode's only.**
- A second reader (a fresh auditor on Opus) built these four programs from CH2O's hint; the orchestrator ran `p10_min.c` and `p9` again.
  `internal/pending/s10/corpus/confirm.md`.

## Analysis
The front end: `third_party/edg/src/decl_spec.c`, at `ec_cv_qualified_function_type`: "We handle the C case as in C++: We ignore
the qualifiers with a warning." The IL holds no trace of the qualifier, so no check in the encoder can see it. The driver
turns a list of EDG's C warnings into errors for the same reason (`src/driver/verify_main.cpp` 757: #42, #144, #167, #513,
#1162, #1828, #138, "verifying would silently prove another program"); #925 is not on it.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
