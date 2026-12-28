# T-N: numbers from written constant expressions that the IL holds without an `a_constant` (il-analyst, A0)

**Result: one point to run before Commit R (O1 below), else no blocking finding.** No array count without
`bound_constant` was found that comes from anything but an initializer list or a string, or from a type the front end
makes itself. No other number that cerastes reads for its
meaning lacks a constant and is not refused. Two points for half B are under the table (`explicit(bool)` and C bounds).

Probes: `S/tables/tn/{n1.cpp,n2.c,copy.cpp,copy.c,new1..4.cpp,init.cpp,ex.cpp}`, read with `S/il-analyst/tools/tn.py`
(the pin's `cerastes-fe`, the display completed under gdb, every array type with its count and `bound_constant`) [run].
Line numbers: `il_def.h` at 9a224d16f2; `E` = W/src/backend/encode.cpp.

| Place | il_def.h | Without `a_constant`? | Who in cerastes reads it | Rule | Evidence |
|---|---|---|---|---|---|
| Array type count `number_of_elements` with a written bound | 10368, `bound_constant` 10387 | no: a `bound_constant` is there for every written bound: local, typedef, `const`/`volatile` copy, C23 `typeof`, `_Atomic`, template instance, `int (&)[3]`, `new T[2+3]`, `new int[2][4]`, `sizeof(int[2+1])` | E 1087 to 1225 (types), 7092 to 7100, 19934, 29907, 52187 | the count is the constant's; C1 judges the constant (C3) | [run] tn.py: `n=3 bound_constant=3UL(expr)` for `typedef int A3[1+2]`, its `const` copy, and `S<const int,1+2>` (bare 3: template argument, refused by C3 as the plan says) |
| Array count with `bound_constant` NULL | 10368 | **yes** | same readers | only: from an initializer (`int a[] = {1,2,3}`, `{[5]=1}` gives 6, `new int[]{..}`, `(int[]){1,2}`, outer of `int m[][3]`, `auto il = {1,2}`'s backing array), from a string's length (`char s[] = "abc"`, string literal types), incomplete types (count 0: refused at E 1087 as zero-length), and front-end types (`__va_list_tag [1]`). Run-time bounds are not constants at all (VLA, `new int[k]`), refused | [run] n1.cpp, n2.c, new4.cpp, init.cpp: `n=.. bound_constant=NULL` for exactly these |
| A designator's index (`array_element`) | 5537 (in the designator, 5520 to 5581) | yes (plain `a_targ_size_t`) | only the text of a diagnostic (E 4003) | every array designator is refused (E 4026, 4968, 43939, 44047, both modes; the C++ branch is `c99_designator`) | [run] n2.c: `constant array_element=5`; [read] the four callers of `reject_array_designator` |
| A field designator (`variant.field`) | same | a name, not a number | E 4376, 44372 | n/a | [read] |
| A repeat's count (`init_repeat.count`) | 5500s | yes | **no reader of the count**: a range designator or repeat in an array initializer is refused (E 4060 to 4064); `contract_constant`/`mention_constant` read only the repeated constant (E 11434, 22782) | refused | [run] n2.c: `count=2`; [read] no `init_repeat.count` in src/backend |
| Bit-field width (`bit_size`, `bit_size_constant`) | 11977, 12121 | `bit_size` is a plain number, its constant is kept beside it | none: every bit-field member is refused (E 51983) | refused | [run] n1.cpp: `bit_size=3 bit_size_constant->3(expr)`; [read] |
| `alignas`, `__attribute__((aligned(e)))` | 7049, 11346, 11990 (`alignment`); the value is also the attribute's constant argument | the field: yes | the layout is only read to refuse a packed or under-aligned struct (E 52027 to 52031, 51914) | the attribute is not in the allow-list (E 66 to 76: `maybe_unused`, `nodiscard`, `deprecated`, `likely`, `unlikely`, `unused`, `warn_unused_result`, `fallthrough`), so it is refused; `_Alignof(T)` is a constant with its expression | [run] n1.cpp: variable `alignment=8`; [read] the allow-list |
| Vector size (`vector_size`) | 10992 `size_constant` | no: `size_constant` is kept | none: a vector type is refused at every use (E 51446; the attribute alone on a typedef is let through, E 51413) | refused | [run] n1.cpp: `size_constant->16(expr)` |
| `_BitInt(N)` width | type record; `bit_width_constant` 9423 is the template-dependent form | **yes** for a written non-dependent width: the type carries the number only | none: a `_BitInt` type is refused (E 6398, 51570) | refused | [read] |
| `explicit(bool)` | 7591 `is_conditionally_explicit`; `decl_spec.c` 10955 records an internal attribute `explicit` with an `a_constant` argument | no | `is_explicit_constructor` in `seq_class.cpp` 343 and 349 (which members of a `cerastes_seq` class); the attribute name `explicit` is not in the allow-list | refused where the attribute is checked | [run] ex.cpp: attribute `conditional_explicit` with `attribute-arg` constant `true` on the routine TYPE; [read, NOT run] that `check_attributes` reaches a routine type's attributes (E 52730 to 52748) |
| `noexcept(bool)` | `an_exception_specification.noexcept_arg` | no: a constant is kept | only presence (`exception_specification != nullptr`: E 6149, annotation_checks.cpp 5160); the value is not read | n/a | [run] n1.cpp/ex.cpp: `noexcept_arg->1(expr)`; [read] |
| `case` ranges `case 1 ... 3` | switch-case entry `case_value`, `range_end` | no: constants | the switch reader | constants, C1 | [run] n1.cpp |
| Enumerator value | the enumerator constant | no | | C1 (b)/(d) | T-O |

**O1 (counsel's reading, `S/counsel-report-il-analyst-1.md`; NOT run by anybody):** the array type of the front end's
function-name string (`__PRETTY_FUNCTION__`) has no `bound_constant`, and its count is the front end's own: 18 for
`unsigned long f()`, g++ 16 has more (`S/tables/to/micro/pf.cpp` [run]: front end only). `sizeof` of the variable is
refused (E 18780), but `sizeof(decltype(__PRETTY_FUNCTION__))` appears to pass (E 18766 to 18777 lets a `const char`
array through; a null `bound_constant` returns true, E 1380 to 1383). If `cerastes verify` accepts
`unsigned long f() CERASTES_ENSURES(r, r == 18) { return sizeof(decltype(__PRETTY_FUNCTION__)); }` it is a wrong
verification older than this row. Fail-closed fix: refuse an array type reached through `decltype`/`typeof` of the
function-name variable.

For half B:
1. **`explicit(bool)` is the one number whose refusal I only read** (the attribute allow-list on a routine type). A
   must-fail test `explicit(sizeof(int) == 4)` in a verified file should be among Commit 2's, run through `cerastes verify`.
2. The bounds of **C** types are judged by nobody today (`reject_bounds` returns for C, E 23299); C3 covers them
   through the types named, as the plan says.

**What this table cannot see:** a number that the front end consumed and did not store at all (a template argument used
only to pick a specialization; `#if`; `_Pragma` operands), and numbers inside class layouts that the front end computes
from written constants (field offsets after `alignas`), which reach a program only through `sizeof`/`offsetof`, constants
that keep their expression.
