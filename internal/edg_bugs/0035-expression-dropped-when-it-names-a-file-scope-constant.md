# 0035 — The expression behind a constant is dropped when it names a file-scope constant that has an expression of its own

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27). Reproduced on unmodified upstream `6c9d69db9f` (`main`,
  2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0035`, commit `fe443d74f1` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

When a constant expression in a function is folded, the front end records the expression that was written (`expr` of
`a_constant`). Since `20f4cc541d` (2026-09-02, "Address aborts uncovered by overnight testing") `evaluate_expr` records
nothing when the expression tree "mixes" nodes of the file-scope memory region with nodes of the function's region.
The test follows a constant into its own expression, so an ordinary use of a file-scope constant that was itself written as
an expression, or a call with a default argument that is converted, makes the tree mixed. The IL then holds a bare number
that cannot be told from a literal, and the C++-generating back end prints the number in place of what was written.

## Reproducer

```c++
enum { W = 2 * 8 };
int f() {
  constexpr int x = W + 1;
  return x;
}
```

Command: `cpfe-cp --c++20 --gen_c_file_name=x.gen.c x.cpp`.

**Actual** (the declaration of `x` in the generated file):

```
constexpr int x = 17;
```

**Expected:** what the same program gives with `enum { V = 5 };` and `V + 1`:

```
constexpr int x = ((V) + 1);
```

## Confirmation

`cpfe --c++20 --il_display x.cpp`: the initializer's constant (`ck_integer`, 17, position 3:21 to 3:25) has no `expr:` line;
with `V = 5` it has one. The condition is in `evaluate_expr`, `src/interpret.c` lines 36812 and 36813 at `6c9d69db9f`:
`!(in_file_scope(result_con) && mixed_regions_in_expr_tree(expr))`. Its first half is always true there (the callers pass
a `local_constant()`, which lies in file-scope memory), and `check_node_for_mixed_memory_regions` (`src/il.c`) walks into
the expression of every constant that the tree refers to.

A program that is affected without an enumerator: `std::string_view("abc").find('c')` in a constant expression of a
function; `find`'s default argument `size_type __pos = 0` is a file-scope constant with a cast behind it.

## Fix

Branch `0035`, commit `fe443d74f1` "A written constant expression that names a file-scope constant is kept": the walk of
`mixed_regions_in_expr_tree` (`src/il.c`) stops at a reference to a constant, provided that the constant and everything that
its expressions hold, at any depth, lie in file scope and name no variable of a block. Such a constant is an entry of its
own, as a variable is; the tree only refers to it. A tree that is mixed otherwise is treated as before. Tests
`GH-kept-expressions.sft.cpp` (an initializer, a `case` label, the bounds of a declared array and of a cast's type, with an
enumerator and with default arguments) and `GH-kept-expressions-stmt-expr.sft.cpp` under `tests/tests/changes/`; all seven
expected lines are missing before and present after. `changes` and `regressions` in both 64-bit configurations: no difference from its
expectations. **A sentence to correct when you open the pull request:** the commit's message and the second test's comment say that this test
"is not run with" the C++-generating back end; it is run there, and its expectation records the abort of 0041. More programs now reach [0041](0041-statement-expression-in-a-bound-aborts-the-generator.md) in the
C++-generating build: their bound was dropped before.

## Impact on cerastes

Unsound without a rule against it: cerastes judges the expression behind a constant, and a constant without one looks like
a literal (question 1616: 33 programs were verified with a value that no compiler gives). It is also what would make an
ordinary program unverifiable once cerastes accepts a constant only by a positive sign (record 0084).
