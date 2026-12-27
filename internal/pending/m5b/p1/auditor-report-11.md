# Audit I, Commit 3 (questions 1607 and 1608), 2026-12-26, 18:43Z to 19:04Z

**Verdict: 1 blocking.** 1607's rule held against every form I tried. 1608's lambda refusal works, but the class behind it stays open: with no lambda, the front end still runs the program's own code at compile time and g++ runs it in the program. Older than the session (the old pin verifies x9, w1, b5, v8, d3, f03 too).
Probes `P = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-i/` (`run.sh <file> [pin]`). Everything is [R] with `frozen/t2`, g++ 16 and clang 21 at -O0 and -O2, unless marked [I]. The contract is always `n == 1`, `r == 1`, and the body ends in `return n;`.

## Blocking
**1. `src/backend/encode.cpp`, `reject_unread_lambdas`, and record 0020's last section, item 2: a folded bound of a pointed-to array is read by nobody, whatever ran in it.** All of these are **verified**; clang returns 1 in each.
- **Statement expression: no lambda, no library, no iteration limit** (`x/x9.cpp`). g++ returns 2 at both levels:
  `(void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 10; ++i) {} q; })])0)[0][0]);`
  Without the loop (`y/y1`) g++ folds it too and returns 1. Same result with `if consteval` (`w2`), as a variable's `__typeof__` (`w3`) and in an array's initializer (`x7`). With `__builtin_trap()` in place of `n++` (`w8`) g++ dies of SIGILL.
- **Library function past g++'s loop limit** (`b/b5.cpp`; `big` is `constexpr char big[300000] {}`). g++ returns 2:
  `sizeof(((int (*)[__builtin_is_constant_evaluated() ? std::accumulate(big, big + 300000, 3) : n++])0)[0][0])`
  Also with `string_view::find` (`b4`), in a `static_cast<__typeof__(...)>` (`d4`), in an alias (`v9`) and with `(n = 2)` (`v8`). With a null read in the untaken arm (`f03`) g++ dies of SIGSEGV.
- **Without the name `is_constant_evaluated`** (`d/d3.cpp`, `w/w4.cpp`): `__builtin_constant_p(n) ? n++ : std::accumulate(...)`. g++ returns 1 at -O0 and **2 at -O2**. So 1608's option (b), refusing the names, would not close this.

False sentences in item 2: "with this rule no code of the program runs at compile time" and "nothing depends on where a compiler's own limits lie". The new sentence in `verifying.adoc` ("Code that only one compiler runs") lists only the array and the lambda, so it is incomplete too.

**Fix I would take** (no fork commit, no `src/vir` change): the IL keeps the folded expression. `--il_display` shows it in the function scope's `expr_node_refs`, as "array-bound referrer" and/or "constant-expr referrer", for the 7 shapes I displayed (`i/i1` to `i6`, `w1`; `i2`, whose effect is on a global, has only the second). `find_local_expr_node(..., lerk_array_bound)` already reads one kind.
- In C++, walk that list on the function's scope and the scopes in it, and refuse a kept expression that holds a call, a statement expression or a side effect.
- That a call or a statement expression is needed for the two compilers to differ is [I].
- It newly refuses harmless forms (`b7`, a plain `std::accumulate` bound; `d6`, `({ int q = 3; q; })`). Where a reader sees a folded call it is refused today (`v6`, `v7`), so this is consistent. What it does to existing tests is not determined; a no-Silicon sweep settles it.
- Owed with it: must-fail tests for `x9`, `b5`, `d3` and `v8`, and the corrected record and doc sentences. No test in the patch covers a folded bound without a lambda.

## Should fix
None beyond item 1.

## Notes
2. **The annotation exemption (edg-backend-I's (a)/(b)): (b) is sound.** One macro that puts the same lambda in a `CHECK` and in code is refused (`l3`, `l4`), as is an exempt lambda beside a real one (`l7`). The statement expression of `w1` inside a `CHECK` is refused (`x1`).
3. **Message:** "a lambda in an operand that is only measured or folded" is also what a lambda in a default argument or a namespace-scope initializer gets [I, from the code]. "a lambda" alone would be true everywhere.
4. **C, `__builtin_constant_p`:** gcc 16 -O2 returns 2 for `sizeof(int[__builtin_constant_p(n) ? n++ : 3])`, for an array variable and for a `__typeof__` of one (`g01`, `j2`, `j3`). All three are refused, by the folded-call rule. The record names only clang as the one that evaluates; gcc -O2 does too.

## What held
- **1607 (18 C++ forms, `e/`):** none verified. Refused: `if` and `for` init, `decltype`, `alignof`, `noexcept`, `offsetof`, `_Generic`, `__is_same`, `__builtin_constant_p`, a local class's member, a reference, a `static` local. Namespace scope, default arguments, member initializers and `requires` are front-end errors.
- **1608:** `#line` and a linemarker naming a system file (`l1`, `l2`), a generic lambda (`l5`) and an init-capture (`l6`) are refused.
- **Other compile-time code:** a program's `constexpr` function, a `constexpr` constructor and a defaulted `==` are refused (`x2` to `x4`). `is_constant_evaluated` and `__builtin_constant_p` in plain code, a `const int`, a global's initializer or a declared array's bound are refused (`a02` to `a06`, `c2`, `c3`, `v1` to `v3`).
- **C (35 programs, `g/`):** 7 verified (`g02`, `g03`, `g05`, `g17`, `h08` to `h10`), and both compilers return 1 in each. I found no hole in C.
- **Over-refusal and reports:** constant bounds with a `const` local, a `constexpr` global, `static_assert` and a `CHECK` verify (`o1`). A VLA, a second bound and two lambdas in one function gave one report each on two lines (`o2`).
- **Diff:** `git diff HEAD -- src` equals `commit3-src.diff`. No inhale, assume or axiom. `g_type_transform_uses.clear()` stands at the head of `check_annotations`.

**Not run / not covered:** test suites, lint, the implementer's sweeps and its 48 lambda forms, a lambda in a user header, a skipped template or a system header's macro, `new int[n]`, compound literals, `std::invoke` and comparators, `CERASTES_RUN_CONTRACTS`. I did not compare `frozen/t2` with a build of the diff (it differs from `build/cerastes`).
**Housekeeping:** one probe batch used `cd /` in a subshell, against your rule; the session's directory did not change. `f03` and `w8` crashed on purpose, so apport may hold reports. Nothing of mine is running.
