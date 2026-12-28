# Audit X2 (Opus): functions with the GNU attribute `noreturn`, C++ (0011 (8), question 2042)
Binary frozen/x2 (sha256 equal to edg-backend-B-4/wt/build/cerastes). Diff audit-x2-scratch/noreturn.diff. Programs: S/audit-x2-scratch/p (t6 in ../t). Scripts there: acc.sh (all gates, no prover), ver.sh (whole run), nat.sh (g++-16, g++ 15, clang++-21).

**Verdict: NOT APPROVED as written. 12 wrong programs still verify (whole run, prover): in each, g++-16 and g++ 15 do what is claimed and clang++-21 does not.**
None is new: the rule only adds refusals, and w3 accepts the five I tried there (y1, y2, w1, v1, t6). But (8) says "every other mention is refused", and that is false. The holes are in the token part.

## Cause
The IL part is strong: about 90 mentions in different positions were reported by it or refused by an older rule. But the front end drops the operand in at least two forms:
the builtin `__is_same(decltype(&ex), ...)` inside `std::bool_constant<>`, and `decltype(std::make_optional(&ex))::value_type`. There only the token part is left, and four of its excuses are too wide.
(Report 4 says every mention tried had a node; `__is_same` was not among them.)

## Blocking (two_readings.cpp unless said)
1. **`used()`, line 1269: any `::name,` or `::name;` after a `using` counts as a using-declaration, an alias's right side included.** `y2.cpp`, with nothing unusual but the builtin:
   `using T = std::conjunction<std::bool_constant<__is_same(decltype(std::make_pair(std::abort, 0)), decltype(std::make_pair(ey, 0)))>, std::allocator<long>>::value_type;` (`void ey() noexcept;`)
   verified; g++-16 and g++ return 5 as claimed; clang++-21 reads outside `char a[1]`. The same with the program's own function: `y1.cpp` (UBSan: index 1 out of bounds), `w2.cpp`.
   Fix: walk back over names, `::`, `,`, `typename` only; stop at anything else (`=`, `<`, `(`).
2. **`others`, line 1359 and late_checks.cpp:1232: a line's places of other entities are only counted, and declarations, calls and contracts are in that count but not in the token count.** So one other `ex` on the line hides `&ex`.
   Verified: `w1` (`namespace m { int ex = 0; } typedef ...&ex...`), `w6` (another function), `w7` (a struct member), `w9` (a parameter), `v6` (a parameter and a contract), `v7` (a call `m::ex(1)`). `y4` (make_optional) passes every gate; not run with the prover.
   Fix: when a line has an unexcused mention, compare ALL tokens of the name on it (declarations, members and calls too) with the IL's places, those in contracts left out.
3. **A name that is not ASCII is never matched.** `t6.cpp`: `__attribute__((noreturn)) void éx(int);`. The front end's name is `\u00e9x` (its message prints it so), the token is `éx`. Verified.
   Fix: compare in one spelling, or refuse the attribute on such a function.
4. **`declarator()`, line 1291, and the `*` after a name: "neither is a product or a bit-and with a function" is false for an overloaded operator.** `v1.cpp` (`d * ex`) and `v2.cpp` (`ex * d`), `d` a parameter of a requires-expression of type `std::chrono::duration<std::nullptr_t>`. Verified. Contrived, but it widens when the program's own templates are accepted.
   Fix: no such excuse inside the parentheses of `decltype`, `sizeof`, `noexcept`, `__is_*`, or in a requires-expression.
Each needs a must-fail test: y2, w1, w9, v6, t6, v1. The noreturn_gnu_type_* negatives now in the tree have, by name, none of these forms (I did not read them).

## Should fix: ordinary code refused now, accepted by w3, not in the record's list
5. **A macro that uses its argument twice**: all expansions have one column, so the count is too low. `return MAX(err, 0);` (`z1`), `return ABS(exit);` with a local `int exit` and only `<string>` included (`z2`), `DECL(exit)` (`m7`), a macro call over two lines (`m10`, stated).
   The record says a variable or a parameter of such a name is no mention: not so here. Fix it or state it.
6. A prototype's parameter that is a function pointer: `void log_all(const char*, int (*exit)(int));` (`z5`). The record names only `>` and `&&`.
7. `enum class Cmd { start, exit, last = exit };` (`z3`): covered by the record's "an enumerator". `(exit)(1)`, `(abort)()`: stated.

## Notes
8. `v4`, `v8` to `v12`: the attribute given only where `__CERASTES__` is not defined (or `[[noreturn]]` in one arm and the GNU form in the other): verified, clang differs. This is 0011's stated choice ("differs on purpose"). No finding, but (8) could say it.
9. No inhale, assume or axiom in the diff.

## By the points
1. **Spellings: held.** `__noreturn__`, `[[gnu::..]]`, `[[__gnu__::..]]`, `[[clang::..]]`, `__attribute`, after the declarator, after the name, behind a macro, on a later declaration only, through a function typedef, `extern "C"`, two declarators, with `[[noreturn]]`, inline namespace, trailing return type: refused.
   Refused earlier by other rules: member and friend functions, block-scope declarations, templates, lambdas in such operands, asm labels, `__declspec`. Accepted rightly (clang agrees): `[[noreturn]]`, `[[__noreturn__]]`, `_Noreturn` (g++ rejects it), and `exit`, `_exit`, `_Exit`, `abort` declared by the program without the attribute.
2. **Mentions:** findings 1 to 4. Refused as they should be: macro, pasting, -D body, using-declaration, using-directive, namespace alias, `extern "C"` again in another namespace, `?:`, comma, cast, default argument, `decltype(auto)`.
3. **A type that never names the function:** none found; no typedef or pointer with the attribute in the glibc and libstdc++ 16 headers searched.
4. **False refusals:** 5 to 7. Accepted: variables, parameters, members, designated initializers, `case Cmd::exit:`, labels, `sizeof err`, `static_assert(err == 0)`, contracts, functions and variables of a namespace.
5. **One report a line: held** (z6, z7).
Also: --selftest 1794 passed; e1 and e2 refused; w1 and w2 pass every gate over libc++ too (no prover). In C, `_Generic` on such a function gives one answer in gcc-16, gcc 15 and clang-21.
**Not determined:** the implementer's 25,961 runs without a flip; run_tests.py; run_selftests.py; macOS; other forms whose operand the front end drops (what would settle it: a listing of the front end's folding of builtin traits and of nested decltype).
