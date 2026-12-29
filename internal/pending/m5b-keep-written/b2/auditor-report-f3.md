# Re-read F3: the fork's corrections since Audits F1 and G (2242292c51..ecc4d74ba0, binaries S/frozen/f4)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2; F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork; A = S/auditor-F3 (probes and scripts, 6.3 MB). "Pin" = S/frozen/base.

## Verdict

**Do not move the pin to `ecc4d74ba0`. One blocking regression: the front end stops with an internal error on an ordinary C++ template (item 1).** The error is loud, so nothing wrong is verified, but valid programs that f3 and the pin accept are lost.

**In the unsound direction I found nothing in this diff:**
- No node says "written as a type" over an operand whose type the front end had to compute.
- No header that a compiler reads is passed by in silence.

Outside the diff, one older hole ends in a wrong `verified` (item 2).

## Blocking

**1. New internal error: a member alias template of a class template that names an array with a constant bound.**
- **Program** (A/m/e6.cpp): `template <class T> struct G { template <class U> using al = U[411]; };`
- **Command:** `A/fe.sh f4 A/m/e6.cpp`, which is cerastes-fe with `--c++20`.
- **Answer:** `internal error: assertion failed at: "scope_stk.c", line 15538 in get_innermost_function_scope`, exit 4.
  - The pin and f3 exit 0.
  - g++-16 and clang++-21 accept the same shape (A/g/06.cpp, 31.cpp).
  - The stock `cpfe` of the new tree stops too (134).
  - `cerastes verify` says "internal error in the front end".
- **Also fails:**
  - `U[3][4]`, `T[N + 3]`, `T[sizeof(int) * 2]`, `U(*)[3]`, `U(&)[sizeof(U) + sizeof(int)]`, `int[sizeof...(U) + 1]`
  - the same alias in a nested class, a partial or an explicit specialization
- **Does not fail:** a namespace-scope alias template, a member alias of a class that is no template, and aliases with constants only as template arguments (`A<U, 3>`).
- **Three of the fork's own imported tests now end in this error** (exit 2 on f3, 4 on f4). The six suites should show them:
  - `imported/clang/cpp/SemaCXX/alias-template`
  - `imported/clang/cpp/SemaTemplate/alias-templates`
  - `imported/gnu/cpp/template/parm-cv3`
- **Cause:** `32c4258f2a`, F/src/il.c, `fix_memory_region_problems_in_copied_constant` (the condition near line 5656). It now calls `get_innermost_function_scope()` for every file-scope constant that has an expression. That routine asserts when the innermost scope is an alias template's own scope inside a class.
- **Fix I suggest (not built):** search first and ask for the scope only when an operand is found, or drop the guard. The guard looks redundant: the callback now skips a reclaimed node before `traverse_expr` reaches its assertion (il_walk.c, near 3503).
- **Do not use `innermost_function_scope != NULL || inside_local_class` as the guard.** By reading, it can miss an operand while an alias template is substituted inside a function.
- Add the program above as a test.

**2. Older, not from this diff, on the cerastes side: the contract on a later declaration is not read when it folds to the same value as the first.**
- **Program** (A/v/k4.c):
```c
#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && n) : (int *)0))) { return 4; }
int main(void) { return f(3) == 4 ? 0 : 9; }
```
- **dev10** (the build with the C7 draft) says **verified** with Silicon. That `sizeof` is 1 for gcc-16 and clang-21, so the definition's contract says `r == 1` and is false.
- With the two contracts swapped, or the odd operand in both, dev10 refuses it under C7.
- **f4 has the same gap:** `r == (int)_Generic(1.0f, float: 4, default: 5)` is refused on the first declaration. It passes the encoder on the definition when the first declaration says `r == 4` (A/v/q4a.c, q4b.c; hook only).
- **Reach:** only the later contract's text is misjudged. What the first contract says about the program is still proved. A run with contracts enabled should abort; I did not run that.
- **Fix:** judge the annotations of every declaration, not only the one that is encoded.
- It does not block the fork change. It does belong to C7 before that commit closes.

## Should fix

**3. Stock `cpfe` only: two roads still keep an operand with a lambda and crash when the IL is read back** (`read_memory_region: not all expected entries were read`). The pin exits 0 on both; cerastes-fe is not affected.
- **`typeid`** (A/m/y1.cpp): `struct L { char g[sizeof(typeid([x = 1] { return x; }) == typeid(n))]; }` in a function. By reading, the `typeid` scanner saves and clears the expression stack (`save_expr_stack`), so `lambda_expression_seen` does not reach the `sizeof`. Eleven of my local-class and prototype contexts fail.
- **A default argument scanned earlier** (A/m/y5.cpp): `unsigned b : sizeof(n + S2{}.g())`, where `g` has `int k = sizeof([x = 1] { return x; })`. The lambda is not scanned in this expression at all. Only the bit-field context fails.
- F1's own program is fixed. Either close these two or log them.

## Notes

4. **Compound literal and written type merge in redeclarations.** For `char (&m1(T))[sizeof(T[301]) + 1]` followed by the same with `sizeof(T[301]){}`, the front end sees one template and the first declaration's mark survives. The node then says TRUE although the second wrote a compound literal. This is harmless: the literal's type is itself written, and g++ and clang++ call the use ambiguous.
5. **The new comparison in `compare_constants` does nothing for sharing.** `constant_is_shareable` never shares a dependent `sizeof` constant. It is harmless.
6. **The mark says nothing about the template argument.** In an instance `d1<decltype(a + 1L)>`, the node of `sizeof(T)` is TRUE with the plain type `long`; the `decltype` is gone. Templates are refused by `cerastes verify` today. When they come, C7 must judge the argument where it is written.
7. **An unreadable directory named like the header is passed by; both compilers stop.** No other file than the compilers' is read when the directory is readable, so it is not unsound.
8. `--il_display` does not print the constant's new field.

## Your questions

**1. The mark in template instances: sound in everything I ran.** About 100 operands in four files (A/t), checked by script against how each was written. Covered:
- names, `T{}`, casts, member and element operands, `sizeof...`, folds, non-type and `auto` parameters
- default arguments, requires-clauses, concepts, alias templates, partial specializations, friends, out-of-class members, abbreviated templates
- `alignof` and `__alignof__`

By reading: TRUE is set only together with `is_type`, so a constant with TRUE has no expression. A constant whose expression is dropped keeps FALSE. `sizeof(T)` and `sizeof(t)` are never equivalent, because one has an expression and the other has none. Only the pair in note 4 merges.

**2. Lambda and reclaimed expression.**

| Set | Result |
|---|---|
| 456 lambda programs, stock `cpfe`, pin against new | same exit codes |
| 486 more nestings, stock `cpfe` | 12 new crashes, all item 3 |
| 108 programs that use the entities outside the function | same exit codes, no pointer from file scope into a function |

- The 108 cover lambdas at namespace scope, default arguments of local classes, instances and constexpr. I found no kept operand that the search misses.
- The reclaimed-expression error is fixed: `GH-constant-origin-literal-operator` exits 4 on f3 and 0 on f4.

**3. Files.** `errno_value` is taken directly after the open; nothing runs in between. All rows with `<>`, quotes, `#include_next`, `__has_include`, `__has_include_next`, `#embed`, `__has_embed` and `--preinclude`, unless noted:

| `d1/n.h` is | f4 | gcc and clang |
|---|---|---|
| no permission, link loop, socket, terminal without a session, block device, closed directory | error | stop (clang passes by for `#embed`) |
| link to `/dev/null` | empty; error for `#embed` | empty |
| `/dev/full` | error | gcc fails to read it, clang reads it as empty |
| `/dev/zero` | error | not run |
| directory, dangling link, missing | passes by | pass by |
| name too long (not `--preinclude`) | error | stop (clang passes by for `__has_embed`) |
| `d1/sub` is a file, for `<sub/x.h>` | passes by | pass by |
| unreadable directory | passes by | stop (note 7) |

- **Too few descriptors:** always an error, from 4 upwards, flat and nested.
- **Your run.py with f4 (closed parent directory):** the pin says `verified`, f4 stops, both binaries exit 0. Report G's item 1 is closed for that case.
- **Working directory:** a removed one, a false `PWD` and a linked one all read the compilers' file.
- **Report G's item 2 (`.stdh`):** f4's driver now gives the postcondition error.

**4. Regressions.** Item 1 is the only one found.
- **Header programs, pin against f4:** 261 programs, each including one header of libc++, libstdc++ or C, with templates and local classes using `sizeof`. 253 are accepted with identical output, 3 are refused alike, and 1 ends in the same internal error on both.
- 4 "all headers" runs hit my 200-second limit on both builds and say nothing.
- **The fork's own tests, f3 against f4:** 900 of the change tests, one difference (the fix above). About 127 tests with array aliases, the three new errors of item 1.

## Not reached

- The fork's six suites, which I neither ran nor read.
- The header programs through stock `cpfe` (stopped for time).
- A pipe with a writer: without one, both builds and gcc wait. I rely on report G here.
- A working directory whose name is longer than 4096 bytes, macOS, and any build with a fix for item 1.
- For item 2, which other clauses of record 0084 are missed on a later declaration.

I ran three verifications with Silicon through memrun, one at a time; the other `verify` runs stopped earlier or used the hook. No process of mine is left. I called neither `advisor` nor `counsel`.
