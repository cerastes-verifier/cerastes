# Audit F1: verdict on `ea51e10d27` (binaries S/frozen/f2; pin = S/frozen/base)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2. Evidence, scripts and 183 hand-written probes are in S/auditor-F1/work. Fork file:line numbers are those of `ea51e10d27`. The fork worktree is now at `2242292c51`; I did not audit that.

## Verdict

**No blocking issue for cerastes.**
- I found no node with `is_written_type` TRUE over an operand written as an expression.
- I found no kept operand that is not the one written.
- Every loss I found leaves the flag FALSE, or a constant with no expression, no reference and no origin. Both can be refused.
- There are three should-fix items. One is a new internal error, in stock `cpfe` only.

**Correction to my own method.** My first check for file-to-function pointers was vacuous. It looked for `func-scope`, but `il_display` prints such a pointer as `**NON FILE SCOPE PTR**`. I fixed it, saw it fire on k/x02.cpp, and reran every set. Only the reruns are used below. Anything written during the tmpfs overflow was also rerun.

## Blocking

None. The crash in `ac0827d3f8` is fixed in `ea51e10d27`: `struct L { int g : sizeof(({ int q = 1; q; })); }` in C, and the `enum M : short` form in a local structure, gave `i_copy_expr_tree: bad expr kind`. I reproduced it on f1. On f2 the same programs (p/t01.c, t06.c, t07.c) give a type with the flag FALSE.

## Should fix

**1. New internal error in stock `cpfe` (the configuration that writes and reads IL).**
- Program (l/n02.cpp): `int f(int n) { struct L { char g[sizeof([x = 1] { return x; })]; } l{}; (void)&l; return n; }`
- g++-16 and clang++-21 accept it. The pin exits 0. The new build stops with `read_memory_region: not all expected entries were read` (134).
- The same happens in a local class for a bit-field width, `alignas`, `static_assert`, a default argument and an enumerator. A default member initializer alone passes, and so does a lambda without an init-capture.
- It is an old defect with a new way in. At the pin, `decltype`, `noexcept` and `__typeof__` of `[x = 1] { return x; }()` in a local class already fail the same way (l/o01 to o04).
- `cerastes-fe` is not affected: it writes no IL, and exits 0 on all of these.
- Options: keep only the type for such a lambda, or fix the older defect. At least log it.

**2. The operand of an unnamed bit-field's width is lost without a trace** (src/class_decl.c:22067-22075 and 22111-22115).
- `struct L { int : sizeof(n + 1L); }` in a function: the width names a local entity, so the expression is taken off the constant. The reference is made only inside `else if (dps->sym != NULL)`, and an unnamed field has no symbol.
- The constant `8UL` then has no `expr`, no `local_expr_ref` and no `origin` (k/k08.c). The pin still had a type-only node.
- It is fail-closed, but ext_intf.rst says a bit-field's width is kept.
- `int : sizeof(2 + 2L)`, which names nothing local, is kept.

**3. Two statements in doc/source/ext_intf.rst are wrong.**
- Lines 6172-6174 say that a parameter's bound in a function type written in a function keeps no node. It does now: `void (*fp)(char (*q)[sizeof(n + 1L)])` has an array-bound and a constant-expr reference to the operand (k/k06.c; `lost.py` E252 to E259). The listing does not print a file-scope type that only a function reaches, which probably led to that sentence.
- The text says the reference is `lerk_constant_expr`. For a named bit-field whose width names a local entity it is `lerk_bit_field_width`, on the *field*. The constant itself has nothing, so a reader that starts from `bit_size_constant` finds no operand.

## Notes

4. C++ statement expressions in a local class crash the pin and f2 alike (`il_alloc.c`, `alloc_source_sequence_entry`; p/t13 to t20). Not from this commit.
5. `compare_expressions` (src/il.c:8638) ignores `is_written_type`. Constants with an expression are never shared, so I found no way for this to move the flag. It matters if someone later merges equal trees.
6. `cerastes verify` refuses the contexts I tried where the IL changes: local structures and enumerations, and block-scope prototypes. In one probe (v/w01.c) f2 adds a second diagnostic, "an array bound that names a local variable outside a function", to a file already refused.
7. In C++, `reject_bounds` (src/backend/encode.cpp, about line 27335) judges every integer `lerk_constant_expr` reference of a function. There are more of these now. No verdict changes today, but C7 should expect it once local classes are accepted.

## Your questions

**1. The flag: sound.**
- TRUE is written only at the two type branches of the `sizeof` scanner and the one of the `alignof` scanner. A rescan copies it only from a node that already has it.
- `copy_expr_tree` clears it when it turns an expression into a type. No other place replaces the type of such a node.
- *TRUE, rightly:* `sizeof(T)`, through a macro, `_Alignof`, `__datasizeof(int)`, `sizeof I` in Microsoft mode (FALSE-side correct too when a variable hides `I`).
- *FALSE:* `sizeof(int){0}`, `sizeof(T){}` (also in instances, default template arguments and rescanned return types), `sizeof(f)`.
- `sizeof(__typeof__(e))` and `sizeof(decltype(e))` are TRUE. The type still says it is a typeof or decltype and leads to `e`, also through aliases, alias templates and instances. C7 must follow that typeref.

**2. The kept operand: correct in everything I ran.**
- Covered: instances, inline functions, generic and returned lambdas, nested local classes, enumerators used elsewhere, default arguments and member initializers used later, `static_assert`, constants used as template arguments.
- Printing the source back with `cpfe-cp` gave the written operand in the outputs I compared.
- A constant copied after the move has neither expression nor reference, and origin unknown.
- **Not every file-to-function pointer is gone.** File-scope nodes that name a variable, in `_Generic(n, ...)`, `requires { hh(n); }`, `__builtin_constant_p(n)` and `typeid(n)`, still point at it from a local enumeration or class. Counts at the pin and f2 are equal in all six cases found.

**3. Folded expressions.** The inner constant is repaired when it is itself allocated in file scope, so its `expr` is already a reference when the outer tree is walked. No counterexample found.

**The narrowed region fix.** It no longer moves a file-scope top over a function-region node that is not under a kept `sizeof` operand. I found no program where that matters: f1 and f2 have the same reference and node counts on 541 constant expressions, including `noexcept`, `requires` and `typeid`. The violations that remain are those in question 2, and they were at the pin.

**4. Region switching: correct by reading.** The switch and its restore enclose one call with no error path between. Without a function scope, or with the operand in file scope, only the type is recorded. `statement_expression_seen` is passed up to the parent, so nested cases are type-only (q/).

**5. Behaviour**

| Set | Result, pin against f2 |
|---|---|
| `lost.py`, 644 probes | same exit codes; the 13 type-only contexts are all kept; still no node for template arguments and array designators |
| generated operand forms by context, 1191 | same exit codes, no file-to-function pointer |
| generated constant expressions, 541 | same exit codes, same pointer counts |
| the same 1732 through stock `cpfe` | 7 new crashes, all item 1 |
| repository tests with `sizeof`/`alignof`, 248 (hook) | no difference |
| kept `.vpr`, 72 files | identical |

`cpfe-cp` no longer crashes on six of my programs (p/g01.c, p/h05.cpp, q/q31.c to q33.c, k/k04.c).

**6. M4: holds.** `drop_constant_expr` clears the origin before the reference is made, and the allocators clear it again. I saw no constant with both.

## Not reached, or weaker than it looks

- The fork's test suites were not run. I read the three new tests and did not run them.
- No sanitizer build and no Silicon run.
- `il_display` omits file-scope types that only a function reaches. For those I rely on the stock `cpfe` round trip.
- My checks for cross-function pointers and for a reference in the wrong function never fired, and I did not prove that they can.
- The stock `cpfe` in S/edg-backend-F was built at 09:12, before the commit at 09:20. I treat it as the same source: the source files I checked date from 09:08, none was newer than the binary, and the tree was clean at the commit.

**Clean-up.** I deleted my own listings, including those you moved to S/auditor-F1/moved. 6.6 MB remain, and none of my processes is running.

