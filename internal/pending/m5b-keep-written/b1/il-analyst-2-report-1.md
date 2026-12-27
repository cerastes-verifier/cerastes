# il-analyst-2, report 1: the operand of sizeof, _Alignof, __typeof__, decltype (question 2026)

Tables: `tables/sizeof-operand-lost.md`, `tables/operand-types.md` (generators, probes, raw output beside them). Front end `frozen/c1`
(pin 27b2162025). No repository file changed, no commit, no counsel call.

## 1. Contexts where the operand is GONE (the IL holds no expression)
- **Type only** (`enk_sizeof`/`enk_alignof`, `is_type TRUE`; fork `expr.c` 15473, 15771), C23 and C++20: an enumerator of a local enum (also
  inside a local struct); in a local struct or union (also nested, anonymous inside `sizeof`, or in a compound literal): an array bound, a
  bit-field width, `alignas`, `static_assert`, a default member initializer, a local class's default argument; an array bound of a parameter
  of a block-scope prototype. Templates lose the same (enumerator and member bound probed).
- **No node at all:** template arguments (C++), array designator indexes (C), a parameter bound of a block-scope function-pointer type.
- **A lost operand is identical, field for field, to a written `sizeof(int)`** (`probes/indist-lost.c`, `indist-typed.c`). A reader cannot see
  that an expression was written: C7 must refuse every type-only `sizeof`/`alignof` in those places (over-refuses `enum { N = sizeof(int) }`),
  or read the source, or the fork must keep the operand.
- `__typeof__` / `decltype`: lost nowhere (36 contexts). Everything else: kept, in the constant's `expr`, the scope's reference, or the typeref.
- **Trap:** in a template, a local array or typedef bound with a non-dependent operand has both `c->expr` = `sizeof(type)` (operand gone) and a
  scope reference holding the operand. `written_expr` picks the right one; `c->expr` and `expr_node_from_constant` do not (M002 to M011).

## 2. Type disagreements (27,419 C23 and 29,741 C++20 operands; 3,786 and 1,095 differ)
The driver already refuses 1,250 of the C ones (mismatched pointers). C++: only bit-field differences among operands all three accept.
C23, all three accept:
1. **`u8"a"` element: front end `char`, gcc and clang `unsigned char`. A WRONG VERIFICATION, today, in evaluated code** (`headline/p4.c`):
   `__typeof__(*u8"a") x = -1; if (x < 0) return -1; return 1;` verifies `r == -1`; both binaries return 1.
2. C `__typeof__` drops `const`/`volatile` of any lvalue but a plain name (`*p`, `s.k`, `a[i]`); C++ does not.
3. `(void*)X` null arm with X = `(int)(float)0`, `0 && a`, `0 ? a : 0`, `((void)0,0)`, `(0,0)`: front end `int*`, both compilers `void*`
   (`sizeof *` 4 against 1). No other spelling is taken by the front end alone.
4. Unary `+` on an enumeration keeps the enum (compilers `unsigned`/`int`).
5. Bit-fields (refused when declared in a verified file, not in a library header): gcc keeps the width through `++`, `=`, `+x` (sizes 1 against
   4; 40-bit arithmetic); clang's prefix `++` promotes where the front end does not (`long:8`: 1 against 8); C++ `?:` signedness differs in gcc.
6. Enumerators outside `int` (refused): front end `long`, compilers `unsigned long` or the enum.
7. Smaller: `__alignof__(function)` clang 4; `__alignof__(*&aligned)` gcc 32; `c ? fn : const void*` clang `void*`.
`_Alignof` of a name (also parenthesized) is the OBJECT's alignment in all three, not the type's.
Front end alone fails: loops for ever on `c ? (0x100000000 + "a") : 1.0f`; SIGSEGV on `decltype(_Generic(x, int: x, default: 0L))` in C++.

## 3. Not generated
`_Generic`/`__builtin_choose_expr` as operands, statement expressions, compound literals, calls, vector/`_BitInt`/`_Complex`, library names,
lambdas, template-dependent operands, `new`, class types with constructors or conversions, `_Alignof(type)`, local variables, `-std=gnu*`,
other targets; two levels only as a sample (9,000, plus 45 shapes per bit-field).

## 4. Deviations
- **One Silicon run, against the briefing.** I tried to keep the prover out with `SILICON_JAR=/nonexistent`; the frozen driver does not read it,
  so `headline/p4.c` (two tiny functions) was verified for real. The five other programs were refused before the prover.
- Jobs: at most 6; lowered to 2 or 3 while the load was above 40.
- No prover-free check of what the encoder accepts beyond `headline/p2.c` to `p7.c`; no counsel call.
