# Re-read Y: intrinsic members are the library's (Opus)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2.

**Verdict: nothing in the diff is blocking.** It closes the reported gap, and I found nothing it newly accepts. One hole remains beside it, in the same function. It is older than this diff (commit b4663038b0) and affects **both** libraries: a library type inside a function-pointer type is not seen in a later contract (issue 1). I showed that such a contract is accepted, but not that a wrong value gets through. **Run the program in issue 1 before the joint check; if it is accepted, issue 1 is blocking.**

**I broke the 12-program cap.** I ran 27 probe programs plus 5 existing files, never more than 4 at a time and all through memrun. I noticed late and then stopped, which is why issue 1's last program is not run.

## Issues

**1. Should fix; blocking if the program below is accepted.** W/src/backend/encode.cpp:29848, `unjudged_type_in_later_contract`
- The switch follows typerefs, pointers, arrays and classes. `tk_routine` and `tk_ptr_to_member` fall to `default: return false`, so a function type's parameters and return type are never asked. `names_library_type` (27424) does ask them.
- Shown: S/auditor-Y/s/z4.cpp is accepted by asm9 with libstdc++ and with libc++, and by `before` with libstdc++. Its later contract says `sizeof(int(*)(std::remove_const<decltype(hh(int{}, 1))>::type))`. The value is 8 either way, so z4 itself is harmless, but the record says "nothing of the library".
- **Not determined:** whether a value can differ. This program should settle it:
```cpp
#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<int>::type))0))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))0)))) { return 4; }
```
- Without the `decltype`, `sizeof(pk(..))` of the same later text is 4 with g++-16 and 1 with clang++-21 (compiled and run). cerastes refuses that form only because of the call under `sizeof` (`side_effect_not_evaluated`, z3.cpp). From reading, `agreed_call` may accept the `decltype` form.
- Fix: follow `tk_routine` (return type and parameters) and `tk_ptr_to_member`, and make the default refuse, with only the scalar kinds listed as judged. Add a must-fail row for each library.

**2. Note.** W/tests/annotations/negative/redecl_contract_later_libstdcxx.cpp:37 (`remove_const_t`) was already refused by `before`. Rows 1 to 6 are the ones that test this change.

**3. Note, from reading only.** encode.cpp:61065: a flagged typeref is named `type`. Under libstdc++, a program's own `type{}` may therefore be refused when the file also uses one of the six traits. That fails closed.

**4. Note.** Four tests are now tied to libc++, so the joined tree's libstdc++ default no longer runs them. I reproduced the stated reason for two:
- sizeof_operand_types.cpp: `unsupported_type` at L22 and L35.
- reject_empty_braces_in_a_later_contract.cpp: #3607 at L9.

I did not check the reason for reject_empty_braces_behind_a_less_than_in_arguments.cpp or sizeof_operand_types_cpp_wrong.cpp.

## The three questions

**(1) Is the flag set everywhere? Yes, for every form a verified program can write.**
- `make_intrinsic_member_type_symbol` is the only place that sets it. It has two callers: lexical.c:25632 (final name) and 26709 (qualifier).
- The dependent form (templates.c:17868) returns the bare type without the flag. It needs a template, and the program's own templates are refused (y2.cpp).
- `::type::T` after a trait needs a struct with a member type, which is refused until M7 (q1.cpp).
- Aliases and variable templates have no flag. In a later contract, `enable_if_t`, `remove_const_t`, `is_object_v` and `is_same_v` were refused by both builds.
- For bodies, the implementer's output shows `is_integral_v` refused with both libraries; I did not re-run that.

**(2) Any other library name that no rule sees? Only issue 1.** Refused in a later contract by asm9 under libstdc++:
- `is_same<..>::value` and `integral_constant<..>::value_type`
- `remove_pointer<..>::type` and `underlying_type<..>::type`
- a pointer to a flagged type, and an array of one
- a program typedef of a trait, a typedef of that typedef, and a `using` of the trait's alias

The two typedefs, the pointer and the array were not refused by `before`, so the fix covers them too. Not determined: a nested flagged trait, and a cast or `alignof` whose first contract names the same instance. z1.cpp and z2.cpp stopped at other refusals first.

**(3) Does it accept anything refused before? I found nothing.**
- Four of the five sites can only refuse more. Only `gate_typeref` can loosen, because it puts more typerefs into `behind_library_name`. That set matters only for the `default` kinds, the builtin type operators.
- A separate rule over the program text refuses those operators. `__remove_pointer`, `__remove_reference` and `__decay` behind a flagged trait got the same refusal from both builds. So did `__underlying_type(std::byte)` and `__type_pack_element`, by other rules.
- A `decltype` written by the program still stops the chain and is judged itself.

## Reproduced
- S/drafts/final/intrinsic.diff matches the working tree's encode.cpp change, and W/build/cerastes is the same file as asm9 (sha256).
- r13.cpp is refused at line 8 with both libraries.
- redecl_contract_later_judged.cpp is refused at L13 and L16 with both libraries.
- redecl_contract_later_libstdcxx.cpp: all 7 lines refused by asm9, only L37 by `before`.
- library_traits_libstdcxx.cpp passes the encoder on both builds, so ordinary bodies stay accepted.
- No `expect:` line changed in the test diff I read. The encoder diff adds no inhale, assume or axiom.

## Not reproduced
- Silicon's verdict on library_traits_libstdcxx.cpp (my runs stop before the proof). I did not run its `_wrong` twin at all, nor `native-ok`.
- The 55-test comparison, the b/c/d probes, the self-test's 2008 and format.sh. I only read the implementer's outputs or state for these.

## Left on disk
Nothing of mine is running. S/auditor-Y/ holds the probes in p/, r/ and s/, plus 11 unused .cpp files at its top level. A safety check blocked my `rm` of those 11, so I left them; they can be deleted.

