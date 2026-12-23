# Question 744: a typedef declared twice whose types differ in a contract behind a pointer -- the table (before code)

Parent: the fork's `cerastes` = `7ca74c058a`, stock build `$S/744/stock` [R]. Probes: `$S/744/probe/gen.py` (writes `p/`),
`run.py <cpfe>`; parent output: `probe/parent.txt` [R]. C23: `--c23`; C17: `--c17 --gnu_version=150000` (plain `--c17`
has no `[[...]]`); C++20: `--c++20`. Attributes: `edg::r_tpre` on `typedef int F(int x)` / `typedef void cb(int x)`.
"A" = the declaration without the list, "B" = the one with it; "both orders" = A then B, B then A.

## The walk
`skip_typerefs` on both (typedefs, alias templates, `decltype`/`typeof`, qualifiers, attribute typerefs). The same
`a_type` entry: nothing (nothing below can differ). Either an error type: nothing (an error is out). Same kind:
pointer/reference -> the type pointed to; array -> element; pointer to member -> class type, then member type; routine ->
the two lists of `RAF_TYPEDEF_FUNCTION_TYPE` attributes (today's comparison), then result, then parameters pairwise.
Anything that cannot be walked in parallel (different kinds, different parameter counts, two distinct class entries):
**the error if either side reaches a flagged list there** (`traverse_type_tree`: results, parameters, `this` class,
template arguments), nothing if neither does. Other kinds (integers, floats, vectors, two distinct template
parameters) hold no function type: nothing. First mismatch only: one error per declaration. Position and note as
today: at the later list's first attribute when it has one, else at the later declarator; note at the earlier list's
first attribute, else at the earlier declaration.

The walk ends: it follows only the edges that build a type expression (pointee, element, member type, result,
parameter) after expanding typedefs, never a class's members, a base or an enumeration's underlying type. A type
expression is a finite term over already declared names; a structure that holds a pointer to itself is a leaf (one
class entry, the same on both sides). EDG's own `identical_types`, which has just succeeded, walks the same edges.

## Rows (all but where said: both orders)
| # | Node | Test case | Today C23 / C17 / C++20 | With the rule |
|---|---|---|---|---|
| 1 | pointer | `int (*T)(int)` / `F *T` | silent / silent / silent | error |
| 2 | pointer to pointer | `int (**T)(int)` / `F **T` | silent x3 | error |
| 3 | array of pointers; incomplete array; pointer to array of pointers | `int (*T[3])(int)` / `F *T[3]` (`T[]`, `(*T)[3]`) | silent x3 | error |
| 4 | parameter is a callback | `void T(void (*f)(int))` / `void T(cb *f)` | silent x3 | error |
| 5 | parameter of function type, adjusted; array of callbacks as parameter | `void T(cb f)`, `void T(cb *f[2])` | silent x3 | error |
| 6 | result is a callback; pointer to such a function | `void (*T(void))(int)` / `cb *T(void)`; `(*(*T)(void))(int)` | silent x3 | error |
| 7 | reference, rvalue reference | `int (&T)(int)` / `F &T` | C++ only: silent | error |
| 8 | pointer to member | `int (S::*T)(int)` / `F S::*T`; `F S::*T` / `G S::*T` (other contract) | C++ only: silent | error (the `this` copy of the function type keeps the list [R]: `--il_display`) |
| 9 | `const` pointer | `int (*const T)(int)` / `F *const T` | silent x3 | error |
| 10 | alias-declaration on either side or both | `using T = int (*)(int);` / `typedef F *T;`, `using T = F *;` | C++ only: silent | error |
| 11 | both have lists, different | `F *T` / `G *T` | silent x3 | error |
| 12 | same spelling, through an alias, or an equivalent contract on another typedef (`H`, other parameter name); `typedef T T;` | `F *T` x2, `G *T` with `typedef F G;`, `H *T` | silent x3 | **silent** |
| 13 | no list anywhere | `int (*T)(int)` x2 (other parameter names), `T *[2]` / `T *[]` parameters | silent x3 | **silent** (no change) |
| 14 | structure that holds a pointer to itself and a callback | `typedef struct node *NP;` x2 | silent x3 | **silent** (same entry) |
| 15 | inner block: a new typedef | `void g() { typedef F *T; }` after a file one | silent x3 | **silent** (not a redeclaration) |
| 16 | same block, twice | `void g() { typedef int (*T)(int); typedef F *T; }` | silent x3 | error |
| 17 | namespace opened again | `namespace N {..} namespace N {..}` | C++ only: silent | error |
| 18 | class scope | `struct C { typedef A T; typedef B T; };` | C++ only: warning "class member typedef may not be redeclared" (strict: error) | error and the warning |
| 19 | redeclared through a using-declaration | `using N::T; typedef B T;` | C++ only: silent | error (the check is before the using branch) |
| 20 | three declarations | A, A, B and B, B, A | silent x3 | error on the third: compared with the first, the one EDG keeps |
| 21 | class template specialization | `S<F *> T` / `S<int (*)(int)> T` | C++ only: silent | **silent**: both name ONE specialization, the same entry; the written arguments are gone before the typedef (see below) |
| 22 | the same, dependent, in a template | `S<U, F *> T` / `S<U, int (*)(int)> T` | silent | **silent** if EDG makes one non-real entry (to be confirmed); else error (default) |
| 23 | alias template | `A<F> T` (`A<P> = P *`) / `int (*T)(int)` | C++ only: silent | error |
| 24 | `decltype` / `typeof` | `decltype(v) T`, `typeof(v) T` with `F *v;` | silent x3 (C++ / C) | error |
| 25 | dependent against flagged, in a template | `typedef U T; typedef F *T;` (either order) | silent (also when instantiated) | error at the definition (default: the parameter's place cannot be found) |
| 26 | dependent parameter of a function type | `int (*T)(U)` / `F *T` | silent | error (one has a list) |
| 27 | dependent, two equal spellings | `void (*T)(U, F *)` x2, instantiated | silent | **silent** |
| 28 | old-style `int ()` against a prototype | C17: `int (*T)()` / `F *T` | error already (EDG: invalid redeclaration) -- never reaches the check | unchanged. C23: `()` is `(void)`; same kind, walked |
| 29 | `noexcept` differs | `int (*T)(int) noexcept` / `F *T` | C++20: error already | unchanged |
| 30 | `auto` | not allowed in a typedef (error already) | -- | unchanged |
| 31 | a function typedef itself (today's check) | `GH-typedef-fn-redecl*` | error #3607 | unchanged (same function, now the walk's first node) |

## Where else EDG keeps only one of two declared types of one typedef name (named, not built)
All silent today for the pointer forms too [R] (`probe/parent.txt`: `usingafter`, `udir`, `twousing`, `inline`); which
one wins is §5.16's [I] here: a using-declaration that follows a typedef; two using-directives; two using-declarations
in one scope; an inline namespace and its parent. Not a lookup but the same loss: **two template argument lists that
differ only in the contracts name one specialization** (row 21: `S<F *>` and `S<int (*)(int)>` are one type, whose
members have the contract of whichever was written first [I]) -- with one typedef name or with two. Not examined: IFC
modules, several translation units.

## After the build (parent `probe/parent.txt`, series `probe/final.txt`)
Every row is as the rule column says [R]. Row 22: one non-real entry, silent. Row 25 errs at the definition. Rows 21 and
the lookup merges stay silent.

## Question
None blocks. Rows 21/22 are the one place where the rule's default has nothing to work on (one type entry on both
sides): noted for the orchestrator as a soundness edge outside a typedef redeclaration (templates).
