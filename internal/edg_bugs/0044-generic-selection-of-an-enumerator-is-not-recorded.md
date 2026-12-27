# 0044 — A `_Generic` that selects an enumerator is not recorded in the IL, and the generated C++ has the enumerator alone

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27, Audit M). Reproduced on unmodified upstream `6c9d69db9f`
  (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0044`, commit `d864b360cc` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

With `REPRESENT_C11_GENERIC_CONSTRUCT_IN_IL`, a `_Generic` whose selected expression is a constant gives a constant with the
`enk_c11_generic` node behind it. Where the selected expression is an enumerator, the constant is still flagged as the
enumerator's definition (`is_named_constant_definition`), and three places then use the definition itself and drop the
expression: the IL has no `_Generic` and nothing of its controlling expression. `__extension__ B`, `+B` (C) and `(0, B)` lose their
expression the same way, in array bounds and bit-field widths too.

## Reproducer

```c
enum E { A = 1, B = 2 };
int f(int n) { return n + _Generic(n, int: B, default: A); }
int g(int n) { return n + _Generic(n, int: 20, default: 10); }
```

Command: `cpfe-cp --c23 --gen_c_file_name=x.int.c x.c`.

**Actual** (the two functions in the generated file):

```
int f(int n) { return n + (B); }
int g(int n) { return n + _Generic(n, int: 20, default: 10); }
```

**Expected:** `f` keeps its `_Generic(n, int: B, default: A)`, as `g` does.

## Confirmation

`scan_c11_generic_selection` (`src/expr.c`) makes the result from the selected node's constant and sets its `expr`, but leaves
`is_named_constant_definition` set. `constant_is_shareable` (`src/il.c`) then says that a named definition is shareable
without looking at `expr`, and `alloc_shareable_constant` returns the symbol's constant; `cast_operand_full`
(`src/exprutil.c`) ignores "the expression attached to a named constant"; `array_declarator` (`src/declarator.c`) does not
copy it onto a definition. `overload.c`, where `s.K` records the selection, clears the flag: the idiom that is missing here.

## Fix

Branch `0044`, commit `d864b360cc` "A written expression whose value is an enumerator is kept": the constructs that give such a
constant a backing expression (`_Generic`, `__builtin_choose_expr`, `__extension__`, parentheses, the conditional operator, a
folded builtin call) clear `is_named_constant_definition`, as `overload.c` does; the folder clears it on every value that
`unary_operation` and `binary_operation` return (unary plus and the comma can return a copy of an operand); and
`constant_is_shareable` no longer shares a copy that carries an expression of its own. Tests
`GH-enumerator-kept-expression{,-c}.sft.{cpp,c}` under `tests/tests/changes/` (they read the generated C++, so they run in the
`_cp` configuration; both fail before and pass after). `changes` in both 64-bit configurations: no other difference.
**Not changed:** `__real__ B` and `__generic(...)` in a C array bound are still recorded as the enumerator alone (the value is the
same whatever compiler reads it; `__generic` leaves no node anywhere).

## Impact on cerastes

Unsound (question 2013): every `_Generic` that selects an enumerator was read as the enumerator, in array bounds and bit-field widths too, and
the arm that the front end selects need not be the compiler's. For a bit-field operand
(`_Generic(p->ihl, unsigned int: B, default: A)`) GCC 16 takes `default` and Clang 21 `unsigned int`; a function that returned the
selection was verified with the front end's arm.
