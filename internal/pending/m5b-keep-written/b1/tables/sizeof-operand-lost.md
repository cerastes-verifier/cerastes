# Table 1: where the front end's IL loses the operand of sizeof, _Alignof, __typeof__, decltype

il-analyst-2, session b1. Front end `b1/frozen/c1/cerastes-fe` (96b99e7772 + Commit 1's cut, pin 27b2162025), `--il_display`, `--c23` and `--c++20`.
Harness `sizeof-operand-lost/lost.py` (644 probes), `tmpl.py` (56 probes inside template instances), probes under `sizeof-operand-lost/probes/`,
raw results `raw.tsv`, `raw-template.tsv`, `raw-constants.tsv`. IL dumps are not kept (large); `lost.py` rewrites them.
Operands: G = `_Generic(x, int: 12345, default: 0L)` (marker: an `enk_c11_generic` node), Q = C `*(1 ? (void*)(0 && a) : p)` with `int* p`,
C++ `(x ? 12345 : 0L)` (marker: an `eok_question` node). "kept" = the marker node is in the IL; "gone" = it is nowhere in the IL.
`sizeof` and `__alignof__` gave the same verdict in every context, G and Q too.

## Contexts where the operand is GONE

Two shapes.

**(a) The node stays, with the type only (`is_type: TRUE`)** (il_def.h 15583 `is_type`, 15595 `type`; recorded by fork `expr.c` 15473 to 15484 for
`sizeof`, 15771 to 15782 for `alignof`: constant in file scope memory, inside a function or a local class):

| context | C | C++ | probe (G) |
|---|---|---|---|
| enumerator of a local enum | gone | gone | E052, E056 |
| enumerator of an enum in a local struct | gone | gone | E060 |
| array bound of a member of a local struct, union, nested struct | gone | gone | E036, E220, E228 |
| ... of a struct written inside a `sizeof` or a compound literal in a function | gone | - | E236, E240 |
| bit-field width in a local struct | gone | gone | E044 |
| `alignas` on a member of a local struct | gone | gone | E292 |
| `static_assert` in a local struct | gone | gone | E160 |
| array bound of a parameter of a block-scope prototype | gone | gone | E244 |
| default member initializer in a local struct | - | gone | E308 |
| default argument of a local class's member function | - | gone | E312 |
| all of the above in a function or class template instance (enumerator, member bound probed) | - | gone | M012 to M015, M032 to M035 |

**(b) No `sizeof` node and no operand at all** (only a number):

| context | C | C++ | probe | note |
|---|---|---|---|---|
| template argument (`W<sizeof(..)>`), file and local | - | gone | E460, E212 | 0084 C3 accepts no template argument by the field |
| array designator index, local and global | gone | - | E276, E512 | 0084 "Numbers ... without a constant": refused construct |
| array bound of a parameter of a block-scope function-pointer type | gone | gone | E252, E256 | nobody reads that number |

Excerpt (E052, `enum L { A = sizeof(_Generic(x, int: 12345, default: 0L)) };` in a function, C23; no `enk_c11_generic` in the whole dump):

    kind:                    enk_sizeof
    is_type:                 TRUE
    type:                    file-scope type@575ffe0a85e8: int

**A lost operand is indistinguishable from a written type.** `probes/indist-lost.c` (the line above with `0`/`0L`) and `probes/indist-typed.c`
(`enum L { A = sizeof(int      ...) }`, padded to the same columns) give the same `enk_sizeof` entry field for field: `is_type TRUE`, type `int`,
`expr_range` 2:18 to 2:57, `position` 2:18. So in contexts (a) no reader of the IL can know that an expression was written: a rule must refuse every
`sizeof`/`alignof` with `is_type TRUE` in those places (over-refuses `enum { N = sizeof(int) }` in a function), or read the source text, or the fork
must keep the operand (a scope reference, as it does for local bounds).

`__typeof__` and `decltype` themselves lose nothing: 36 contexts, kept in all (second table below), also inside the contexts of (a).
`sizeof(__typeof__(O))` in a local enum is a type operand whose typeref keeps `O`.

## Where a kept operand is held (what a reader must follow)

| holder | contexts | how to reach it |
|---|---|---|
| the constant's own `expr` (il_def.h 4838 to 4846 `a_constant::expr`) | initializers (all storage), case labels and ranges, `static_assert` (file, block), file-scope bounds, bit-fields, enumerators, default arguments, contract arguments, expression statements, call and `malloc` arguments | `c->expr` |
| the function scope's reference (il_def.h 5062 `local_expr_ref`; 14943 `lerk_array_bound`, 14955 `lerk_constant_expr`, 14956 `lerk_scoped_expr`) | bounds in a function (also typedef, cast, new, pointer-to-array, `_Alignas`, `aligned`), loop annotations, `check` | `written_expr` (dev `encode.cpp` 53870ff) / `find_local_expr_node` |
| typeref's `extra_info->expr` (il_def.h 9531) | `__typeof__`/`decltype` at file scope | `decltype_arg(tp)` |
| scope reference `lerk_decltype` (14951), typeref's `expr` NULL | `__typeof__`/`typeof`/`typeof_unqual` in a function; `decltype` of a non-constant operand | `decltype_arg(tp)` |
| typeref's `expr` = an `enk_constant` whose constant has `local_expr_ref` | `decltype(_Generic(..))` in a function (operand folds to a constant) | `decltype_arg(tp)`, then `written_expr` on the constant (gdb on T424: `typeref.kind=trk_is_decltype`, expr node kind `enk_constant`, constant `local_expr_ref=1`, `expr=0`) |

**Two routes that differ (a trap).** In a template, a local array bound or typedef bound whose `sizeof` operand is NOT dependent has a constant with
`local_expr_ref=1` AND a non-NULL `expr`. The own `expr` is `sizeof(type)` (`is_type=1`, operand gone); the scope reference holds the operand
(M002, M003, M006, M007, M010, M011; `raw-constants.tsv` "own_expr=enk_sizeof,is_type=1"). `expr_node_from_constant` (fork `il.c` 15361) returns the own
`expr` first. Dev's `written_expr` takes the scope reference first, which is right; `c->expr` or `expr_node_from_constant` is wrong there.
(T544, T546, T570 also have both, but their `sizeof` was written over a type: no loss.)

## Also seen

- The front end rejects `constexpr` objects in C23 (`expected a ";"`), so those rows are C++ only.
- **The front end crashes (SIGSEGV)** on `decltype(_Generic(x, int: x, default: 0L))` in C++ (also with extra parentheses, as `sizeof(decltype(..))`,
  and `..* v`): `void f(int x) { decltype(_Generic(x, int: x, default: 0L)) v = x; (void)v; }`. gdb: `il.c` 28397
  `examine_type_for_instantiation_dependence(type=0x0)` from `il.c` 28558, reached from `decltype_from_operand` (`expr.c` 18358); the `default:`
  association is an `enk_type_operand` with a NULL type. Stock `cpfe` accepts the file (exit 0); clang++-21 accepts it. With `__typeof__` no crash.
  Fails closed; not chased further (not tried against upstream).
- Not probed: contexts inside a lambda (refused by cerastes), `typeid`, `__builtin_offsetof` indexes, `explicit(bool)`/`noexcept(bool)` declarators,
  attribute arguments other than `aligned` and the cerastes ones, VLA bounds, OpenMP/UPC/Microsoft forms.

## All contexts: `sizeof` and `__alignof__` of an operand expression

| context | verdict (language) | where the operand is held | probes |
|---|---|---|---|
| bound local | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E000, E004 |
| bound static local | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E008, E012 |
| bound typedef local | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E016, E020 |
| bound in cast (local) | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E024, E028 |
| bound in new type (local) | kept (C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C++] | E032 |
| bound member of local struct | GONE-type (C/C++) | - | E036, E040 |
| bit-field width, local struct | GONE-type (C/C++) | - | E044, E048 |
| enumerator, local | GONE-type (C/C++) | - | E052, E056 |
| enumerator, local struct | GONE-type (C/C++) | - | E060, E064 |
| case label | kept (C/C++) | switch-case-entry.case_value (constant's own expr) [C/C++] | E068, E072 |
| initializer, static local | kept (C/C++) | local-static-variable-init.constant (constant's own expr) [C/C++] | E076, E080 |
| initializer, static local aggregate | kept (C/C++) | local-static-variable-init.constant (constant's own expr) [C/C++] | E084, E088 |
| initializer, auto variable | kept (C/C++) | dynamic-init.constant (constant's own expr) [C/C++] | E092, E096 |
| initializer, local aggregate | kept (C/C++) | dynamic-init.constant (constant's own expr) [C/C++] | E100, E104 |
| initializer, constexpr local | rejected (C), kept (C++) | dynamic-init.constant (constant's own expr) [C++] | E108, E112 |
| auto variable (auto) | kept (C/C++) | dynamic-init.constant (constant's own expr) [C/C++] | E116, E120 |
| auto variable (__auto_type) | kept (C) | dynamic-init.constant (constant's own expr) [C] | E124 |
| expression statement | kept (C/C++) | statement.expr (constant's own expr) [C/C++] | E128, E132 |
| call argument | kept (C/C++) | statement.expr (constant's own expr) [C/C++] | E136, E140 |
| malloc argument | kept (C/C++) | dynamic-init.expression (constant's own expr) [C/C++] | E144, E148 |
| static_assert, block | kept (C/C++) | static-assertion.condition (constant's own expr) [C/C++] | E152, E156 |
| static_assert, local struct | GONE-type (C/C++) | - | E160, E164 |
| constant expr in if condition | kept (C/C++) | statement.expr (constant's own expr) [C/C++] | E168, E172 |
| statement-expression bound | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E176, E180 |
| compound literal bound | kept (C) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C] | E184 |
| loop annotation (invariant) | kept (C/C++) | scope reference: scoped-expr referrer [C/C++] | E188, E192 |
| check annotation | kept (C/C++) | scope reference: scoped-expr referrer [C/C++] | E196, E200 |
| decreases annotation | kept (C/C++) | scope reference: scoped-expr referrer [C/C++] | E204, E208 |
| template argument, local | GONE-none (C++) | - | E212 |
| requires-expression / noexcept | kept (C++) | dynamic-init.constant (constant's own expr) [C++] | E216 |
| bound, local union member | GONE-type (C/C++) | - | E220, E224 |
| bound, nested local struct | GONE-type (C/C++) | - | E228, E232 |
| bound, anonymous struct in sizeof | GONE-type (C) | - | E236 |
| bound, struct in compound literal | GONE-type (C) | - | E240 |
| bound, parameter of local prototype | GONE-type (C/C++) | - | E244, E248 |
| bound, parameter of local function-pointer type | GONE-none (C/C++) | - | E252, E256 |
| bound, pointer to array local | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E260, E264 |
| type operand sizeof(char[E]) in local enum | kept (C/C++) | scope reference: array-bound referrer; scope reference: constant-expr referrer [C/C++] | E268, E272 |
| designator index, local array | GONE-none (C) | - | E276 |
| case range, local | kept (C) | switch-case-entry.range_end (constant's own expr) [C] | E280 |
| _Alignas on a local | kept (C/C++) | scope reference: constant-expr referrer [C/C++] | E284, E288 |
| alignas on a member, local struct | GONE-type (C/C++) | - | E292, E296 |
| aligned attribute, local | kept (C/C++) | scope reference: constant-expr referrer [C/C++] | E300, E304 |
| default member initializer, local struct | GONE-type (C++) | - | E308 |
| default argument, local class member | GONE-type (C++) | - | E312 |
| body of local class member | kept (C++) | statement.expr (constant's own expr) [C++] | E316 |
| if constexpr condition | kept (C++) | statement.expr (constant's own expr) [C++] | E320 |
| statement-expression initializer | kept (C/C++) | dynamic-init.constant (constant's own expr) [C/C++] | E324, E328 |
| bound global | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E332, E336 |
| bound static global | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E340, E344 |
| bound member, file struct | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E348, E352 |
| bound parameter, declaration | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E356, E360 |
| bound parameter, definition | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E364, E368 |
| bound typedef, file | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E372, E376 |
| bound in cast, file | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E380, E384 |
| bit-field width, file struct | kept (C/C++) | field.bit_size_constant (constant's own expr) [C/C++] | E388, E392 |
| enumerator, file | kept (C/C++) | source-sequence-entry.entity (constant's own expr); type(tk_integer).enum_info.constant_list (constant's own expr); variable.constant (constant's own expr) [C]; source-sequence-entry.entity (constant's own expr); type(tk_integer).enum_info.constant_list (constant's own expr) [C++] | E396, E400 |
| enumerator, file, class member | kept (C++) | source-sequence-entry.entity (constant's own expr); type(tk_integer).enum_info.constant_list (constant's own expr) [C++] | E404 |
| initializer, global | kept (C/C++) | variable.constant (constant's own expr) [C/C++] | E408, E412 |
| initializer, static global | kept (C/C++) | variable.constant (constant's own expr) [C/C++] | E416, E420 |
| initializer, global aggregate | kept (C/C++) | variable.constant (constant's own expr) [C/C++] | E424, E428 |
| initializer, constexpr global | rejected (C), kept (C++) | variable.constant (constant's own expr) [C++] | E432, E436 |
| static_assert, file | kept (C/C++) | static-assertion.condition (constant's own expr) [C/C++] | E440, E444 |
| static_assert, file struct | kept (C/C++) | static-assertion.condition (constant's own expr) [C/C++] | E448, E452 |
| default argument | kept (C++) | param-type.default_arg_expr (constant's own expr); statement.expr (constant's own expr) [C++] | E456 |
| template argument, file | GONE-none (C++) | - | E460 |
| default template argument | kept (C++) | class-type-supplement.constant (constant's own expr); template-parameter.default_arg_constant (constant's own expr) [C++] | E464 |
| contract requires, declaration | kept (C/C++) | attribute-arg.expr (constant's own expr) [C/C++] | E468, E472 |
| contract requires, definition | kept (C/C++) | attribute-arg.expr (constant's own expr) [C/C++] | E476, E480 |
| contract ensures, definition | kept (C/C++) | attribute-arg.expr (constant's own expr) [C/C++] | E484, E488 |
| bound, struct in file sizeof | kept (C) | type(tk_array).bound_constant (constant's own expr) [C] | E492 |
| bound, parameter of file function-pointer type | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E496, E500 |
| type operand sizeof(char[E]) in file enum | kept (C/C++) | type(tk_array).bound_constant (constant's own expr) [C/C++] | E504, E508 |
| designator index, global array | GONE-none (C) | - | E512 |
| default member initializer, file struct | kept (C++) | dynamic-init.constant (constant's own expr) [C++] | E516 |

## All contexts: the operand of `__typeof__` / `decltype` itself

| context | verdict (language) | where the operand is held | probes |
|---|---|---|---|
| declaration, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T520, T522 |
| declaration, static local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T524, T526 |
| typedef, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T528, T530 |
| cast, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T532, T534 |
| pointer declarator, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T536, T538 |
| array element, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T540, T542 |
| sizeof(typeof) local bound | kept (C/C++) | scope reference: decltype referrer [C/C++] | T544, T546 |
| sizeof(typeof) initializer | kept (C/C++) | scope reference: decltype referrer [C/C++] | T548, T550 |
| sizeof(typeof) static init | kept (C/C++) | scope reference: decltype referrer [C/C++] | T552, T554 |
| member of local struct | kept (C/C++) | scope reference: decltype referrer [C/C++] | T556, T558 |
| malloc sizeof(typeof) | kept (C/C++) | scope reference: decltype referrer [C/C++] | T560, T562 |
| decltype declaration, local | kept (C++) | scope reference: constant-expr referrer [C++]; scope reference: decltype referrer [C++] | T564 |
| decltype typedef, local | kept (C++) | scope reference: constant-expr referrer [C++]; scope reference: decltype referrer [C++] | T566 |
| decltype cast, local | kept (C++) | scope reference: constant-expr referrer [C++]; scope reference: decltype referrer [C++] | T568 |
| decltype sizeof, local bound | kept (C++) | scope reference: constant-expr referrer [C++]; scope reference: decltype referrer [C++] | T570 |
| typeof (C23 keyword), local | kept (C) | scope reference: decltype referrer [C] | T572 |
| typeof_unqual, local | kept (C) | scope reference: decltype referrer [C] | T574 |
| declaration, file | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T576, T578 |
| typedef, file | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T580, T582 |
| cast in file initializer | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T584, T586 |
| member of file struct | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T588, T590 |
| parameter type | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T592, T594 |
| return type | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T596, T598 |
| sizeof(typeof) global init | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T600, T602 |
| sizeof(typeof) file bound | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T604, T606 |
| sizeof(typeof) static_assert | kept (C/C++) | type(tk_typeref).expr (constant's own expr) [C/C++]; type(tk_typeref).expr [C/C++] | T608, T610 |
| decltype declaration, file | kept (C++) | type(tk_typeref).expr (constant's own expr) [C++]; type(tk_typeref).expr [C++] | T612 |
| decltype return type | kept (C++) | type(tk_typeref).expr (constant's own expr) [C++]; type(tk_typeref).expr [C++] | T614 |
| in local enumerator via sizeof(typeof) | kept (C/C++) | scope reference: decltype referrer [C/C++] | T616, T618 |
| in local struct bound via sizeof(typeof) | kept (C/C++) | scope reference: decltype referrer [C/C++] | T620, T622 |
| in local bit-field via sizeof(typeof) | kept (C/C++) | scope reference: decltype referrer [C/C++] | T624, T626 |
| in local struct static_assert via sizeof(typeof) | kept (C/C++) | scope reference: decltype referrer [C/C++] | T628, T630 |
| parameter of local prototype | kept (C/C++) | scope reference: decltype referrer [C/C++] | T632, T634 |
| fixed enum underlying type, local | kept (C/C++) | scope reference: decltype referrer [C/C++] | T636, T638 |
| _Alignas(typeof), local | kept (C) | scope reference: decltype referrer [C] | T640 |
| template argument decltype, local | kept (C++) | scope reference: constant-expr referrer [C++]; scope reference: decltype referrer [C++] | T642 |
