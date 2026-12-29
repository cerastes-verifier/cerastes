# Re-read Y2: the later-contract walk (Opus)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2. My probes are in S/auditor-Y/w/.

**Verdict: one blocking finding, in a place this diff does not touch.** The new walk closes the three roads we knew: z4, later1 and later2 are refused with libstdc++. But an explicit template argument on one of `<cerastes.h>`'s own templates is still judged by nobody. **It also gets through in an ordinary first contract, with both libraries, proved in full.** It is not a regression from this diff.

## Issues

**1. Blocking.** W/src/backend/encode.cpp, `later_contract_entity` (about 29828) and the template tests in `unjudged_type_in_later_contract`
- Both let anything declared in `<cerastes.h>` pass. The IL keeps only the instance (`old<int>`, `seq<int>`), not how its argument was written.
- w6.cpp, first contract only, is **verified** (exit 0, full proof) with libstdc++ and with libc++:
```cpp
#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int g(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type)) { return 4; }
int f(int n) CERASTES_ENSURES(r, r == (int)cerastes::old<std::remove_const<decltype(hh(int{}, 1))>::type>(n)) { return n; }
```
- The front end and g++-16 read the argument as `int`; clang++-21 reads `char`. A plain copy of `old` with that argument, compiled and run, keeps 300 under g++-16 and loses it under clang++-21. So `f(300)` does not satisfy clang++'s reading of its contract.
- Later contracts, libc++, both **verified** in full:
  - w1.cpp: `cerastes::old<int>(n)`, then `cerastes::old<std::remove_const<decltype(hh(int{}, 1))>::type>(n)`
  - w2.cpp: the same with `cerastes::seq<..>(300)[0]`
- With libstdc++, w1 and w2 are refused, but by the overload rule rather than the later-contract rule. That depends on the file: in w6 the first function names `std::remove_const<int>::type`, and libstdc++ accepts.
- Fix for the function templates (`old`, `owns`, `reads`, `live` and so on): `a_routine::expl_template_arg_list_used` (il_def.h:12911) says an explicit argument list was used. Refuse on it in every contract, not only later ones. My search of the C++ tests found no `old<..>` or `owns<..>`. I did not check whether the flag is set on the instance or on the template.
- `seq<T>` needs its argument written, so that flag does not help. Either the driver's token rule accepts only plain type names there, or the fork keeps the written argument.
- **Not determined:** the other templates of the header, and a bare `cerastes::old<decltype(..)>(n)` without a trait.

**2. Should fix.** encode.cpp, `search_constant` (29492): the depth limit gives up without a finding
- I did not get a program past it. w3.cpp puts 70 casts around the trait's cast and is refused by the later-contract rule. That is one shape, so it does not prove the limit is unreachable.
- Fix: set `found` when an expression is left at depth 64. The callers I read refuse on a hit. I did not read the one at 30231; check it first.

**3. Should fix, from reading only.** `search_constant` asks a constant's expression, never its `type` or `orig_type`
- il_def.h says that some implicitly converted constants have no `expr` and keep the original type in `orig_type`. The elements of an aggregate constant are reached, but only through their expressions.
- I have no program that gets through. The constant gate also walks these attributes and may refuse such a constant first.
- Fix: ask both types for every constant met in a later contract.

## The places you asked about

| Place | Answer |
|---|---|
| Constant whose expression was dropped | Not reached by this walk; left to the constant gate (issue 3). Not tested. |
| `orig_type` | Not asked (issue 3). Not tested. |
| Designator | Not determined. The walk has no case for one, and I ran no program. |
| Quantifier's bound | In C++, `forall` takes a lambda, and any lambda is refused (reading). C's form: not looked at. |
| The annotation's binder | A bare token with no type, so nothing to judge (reading). |
| Redeclared typedef's contract | Reached: w5.cpp is refused at the later typedef. |

w4.cpp has ten later contracts, all refused at their own lines: C-style, `static_cast` and functional casts, `?:`, `sizeof` of a cast, `alignof`, an array of the type, `decltype` of a cast, arithmetic, and a cast in an array bound. There the first contract names the library too, so these rows show that library names are refused, not which rule caught each one.

## The new functions, read against the rule
- `unjudged_type_in_later_contract` now has a closed default, and running out of depth refuses.
- `unjudged_in_later_expression` refuses on a missing expression and at 64 levels.
- `unjudged_later_typeref` refuses every kind it does not list. That includes `__underlying_type` and deduced types.
- `computed_exception_specification` refuses anything beyond the bare word.
- I found nothing in the new code that accepts more than before.

## What I ran
- Ten programs, the cap: w1 to w7, later1, later2, z4. At most 4 at a time, through memrun. w1, w2 and w6 also ran as full proofs.
- Two small files went to the compilers only (m.cc, m2.cc).
- The build is S/frozen/asm9, the same file as W/build/cerastes (sha256). intrinsic2.diff matches the working tree's encode.cpp change.
- Not run: the test suite, the self-test, the format check, and w1, w2 or w6 on an older build. "Not a regression" comes from the diff, which leaves those `<cerastes.h>` exemptions as they were.
- Nothing of mine is running.

