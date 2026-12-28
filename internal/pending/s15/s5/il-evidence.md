# S15 session 5 (Part M): IL facts (il-analyst-v)

Tree: base 9a8af61c23 + Part P (working tree), `build/cerastes-fe` of BUILD-READY (build/cerastes sha256 f93d1026...), EDG pin 27b2162025.
Probes, outputs and the printers (`iltree.py`, `iltypes.py`) are in `$S/il-analyst-v/` (`probes/<f>` and `probes/<f>.il`); command
`scripts/cerastes-fe.sh --c23|--c++20 [--il_display] [--display_error_number] <probe>`. Today's verifier outcomes: `$S/il-analyst-v/cerastes.copy
verify <probe> --cerastes_verify_selftest=silicon_timeout` through `memrun` (no Silicon). [R] = in output produced this session.

## E1. The declaration: where `const` is (probes/decl.c.il, decl.cpp.il; `iltypes.py`)
[R] a field's `type` carries it: `const int`; `const int [4]` / `const char [8]` / `const int [2][2]` (element level, NOT on the array type);
`int *const`; `int (*const)(int)`; `cint` (a `tk_typeref` whose qualifiers are inside the typedef); `const struct in`; `const int *p` has no member
qualifier; `struct in [2]` has none (the const is on `in`'s own field `b`).  So the test is `f_get_type_qualifiers(f->type, FALSE) & TQ_CONST`
(types.c:4507: FALSE walks typerefs and every array level, not pointers).  `tk_typeref` qualifiers: il_def.h:10844; `a_field` flags
`is_bit_field`, `is_anonymous_parent_object`, `is_mutable`, `compiler_generated`: il_def.h:12055-12072.
[R] Today two readers refuse it: `struct_info` (`encode.cpp` ~60453 "a `const` member", ~60585 "a `const` array member") and, for a matrix or a
row, `array_vtype`'s row recursion (`const_array_site_text(DepthSite::Member)`, ~1029): m22.c, m22b.c, m22c.c are all
`unsupported_declaration ... a row that this version cannot read ... a `const` array member (S15, decision 0063 item 2)`.  Both gates test
ONE array level (`f_get_type_qualifiers(x, TRUE)`); a member `const int m[2][2]` is refused only by the recursion.  When Part M opens the gates,
every `const` test of a member must use FALSE, or a matrix or typedef'd row is read without `const`.
[R] Other members already refused and unchanged: bit-field, anonymous union/struct member, `mutable`, reference, default member initializer,
union (struct_info).  A union holding such a struct: "a union (effective types: M8)".

## E2. Initializations: which statement ends each (probes/init.c.il, init.cpp.il; `iltree.py`)
[R] every automatic object with an initializer is `stmk_decl` then ONE `stmk_init` (il_def.h dynamic-init kinds, :3965-3992):
| form | the init's dynamic-init |
|---|---|
| `{1, 2}`, `{.count = 3, .id = 4}`, `{.count = 3}`, `{}`, C++ `item{}`/`{.id = 3}` | `dik_constant {..}` (C++ inserts a 0 before a skipped earlier member: `{0, .count 3}`) |
| `{n + 1, 0}`, `{1, n}`, `g1{n}` | `dik_nonconstant_aggregate {dyn(..), ..}` |
| `= a1`, `= *p`, `= f(n)`; C++ `item q(x);` | `dik_expression` (variable, `indirect`, `call`): no copy constructor call |
| C `= (struct item){5, 6}` | `dik_expression temp_init(.. [is_compound_literal])` |
| C `struct item c1;` | no `stmk_init` at all: `stmk_decl` only (C: warning "uninitialized const field"; C++: error #369-D, discretionary, not suppressed by the driver) |
| `static struct item s1 = {7, 8};`, `s2;` | no statement in the routine; the variable's static initializer |
By-value argument: the object, or `temp_init` of the list; parameter: the callee's copy. `return {..}` / `return (T){..}`: `temp_init` (C),
`return_dynamic_init` (C++); `return z;`: the variable. So the end of an initialization is the `stmk_init` (encoded as several VIR leaf stores: the
last of them), or the declaration itself; a parameter: the copy-in. Same as record 0078 item 2's table.

## E3. What the front end refuses by itself (probes/write.c, err.cpp, err2.cpp; `--display_error_number`)
[R] C: `s.id = 3`, `s = t`, `*p = t`, `p->id++`, `--q->id`, `p->id += 1`, `w->it = t`, `*w = *w`, `ar->tag[0] = 1`, `w[0] = w[1]`: all #137-D (rc 2).
C++: `s.id = 3`, `p->id++`, `--q->id`, `+=`, `ar->tag[0] = 1`: #137; `s = t`, `*p = t`, `*ar = *ar`: #1776 (deleted `operator=`, not
discretionary); `item u;` #369-D; `new item` #1790; `item()` (value-init) #1790 (`new item()` is accepted by EDG, and clang refuses it: moot, `new`
is unsupported).  #137-D is "discretionary": only an EDG diagnostic pragma could lower it, and those are refused in verified files.
[R] Not refused by the front end: `*(int *)&s.id = 3`, `*(int *)&h->id = 2`, C++ `*const_cast<int *>(&s.id) = 4`, `const_cast<int &>(s.id) = 3`
(IL `assign(ref_cast(..))`), union init.  Today's verifier refuses: `memcpy`/`memset` on a `struct T *` (`byte_range`, record 0075 item 12: mc.c),
`const_cast<int &>(x) = v` (`unsupported_expression` "an assignment to anything but a local variable": refcast.cpp), conversions between
pointers to different structs (`unsupported_expression`: cp2.c), unions.  So the only way to write a `const` leaf is a cast of its address (a store
through `int *`, record 0078 item 3's identity) and, on a heap block in C, that cast is the only way to initialize it (`p->id = ..` is #137).

## E4. Folding (probes/folds.c.il, folds.cpp.il, folds2.c.il, folds2.cpp.il, notconst*.c/cpp)
[R] a member of a mutable object is never folded to a value: `gm.id`, `sm.id`, `l.id`, `g.x.b` stay `dot_field(..)` in code, `if` conditions and
initializers, both modes; `static_assert(g.id == 1)`, `case g.id:`, `int k = g.id;` at file scope are errors (#28/#60).  C++ `constexpr`
objects are folded (`C:11 <expr dot_field(cx, id)>`): that is the existing `const` object case.  `kc.id` (a `const` struct, C++) is not folded.
[R] C folds the DECAY of a static object's member array into an address constant whose `expr` is `array_to_pointer(dot_field(g, tag))` (folds2.c:
`g.tag[1]` is `subscript(C:address, 1)`, `n = g.name` is `dik_constant address`); C++ keeps the tree.  The same happens today for a member array
without `const` (decay.c, a `static` global: accepted).  No value of a `const` member is folded, so no new `kept_constant` reader; the pointer
CONSTANTS of a member are read by the old readers unless `has_new_pointer_cells` says otherwise (E6).

## E5. C++ special members (probes/decl.cpp.il, init.cpp.il, dflt.cpp.il)
[R] a class with a `const` member (at any depth: `wrap { item it; }`, `arr { const int tag[2]; }`) has an implicit copy assignment
`operator=(const T&)` with `compiler_generated`, `special_kind == sfk_operator`, `is_deleted` (il_def.h:13092); its copy and move constructors are
`is_trivial_copy_function` (il_def.h:12590) and not deleted.  `collect_class_features` puts every `is_deleted` implicit member in
`class_implicit_`, and `struct_info` refuses it (`encode.cpp` ~60165, ~60828) AFTER the member rules: opening the `const` member refusal alone
still refuses every such struct in C++ with "an implicitly declared special member that is not trivial or is deleted" (M7).  Trivial copies of the
object (`z = x`) are `dik_expression` of the variable: no constructor call in the IL.

## E6. The heap and `new` (probes/heap.cpp.il, newp.cpp, mal.cpp)
[R] C++ `static_cast<item *>(std::malloc(sizeof(item)))` of a plain struct is accepted today (mal.cpp: only the timeout hook's message), so C++
has a heap path to close (record item 10: a `const` member is a `const` object in any storage). `new`/`delete` are refused whole
(`unsupported_expression` "an expression of kind enk_new_delete": newp.cpp), so only `malloc`-family casts, `owns_block`, `owning` and predicates
put such a struct on the heap.
