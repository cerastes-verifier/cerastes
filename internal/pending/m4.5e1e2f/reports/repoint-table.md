# repoint-table.md (edg-backend, Task 2 Step A; read only, no edit made)

Base 8ae0d0f2; `git grep -n M4.5e2 -- src/backend/encode.cpp` = 98 lines.

Columns: line; enclosing function; literal / comment; text; forms that reach it; theme of plan.md's table; home; action; confidence ("inferred" = the table names the family but not this exact form).

## encode.cpp

| line | function | kind | text | forms | theme | home | action | conf |
|---|---|---|---|---|---|---|---|---|
| 178 | describe_operation | literal | `...pointer arithmetic, `p + i` (M4.5e2, decision 0059 item 1)` | pointer arithmetic `p + i` | (a) | M4.5e2 | stays M4.5e2 | clear |
| 180 | describe_operation | literal | `...pointer arithmetic, `p - i` (M4.5e2, decision 0059 item 1)` | pointer arithmetic `p - i` | (a) | M4.5e2 | stays M4.5e2 | clear |
| 182 | describe_operation | literal | `...a difference of pointers, `p - q` (M4.5e2, decision 0059 ite` | pointer difference `p - q` | (a) | M4.5e2 | stays M4.5e2 | clear |
| 1547 | const Expr* contract_element_address(an_ | literal | `...a second index or a row under a binder (`p[i].a[j]`, `m[i][j` | a second index or a row under a binder as the pointer argument | (d) Part F family | M8 | swap to M8 | clear |
| 1569 | const Expr* contract_element_address(an_ | literal | `...an element of something other than a pointer parameter or a ` | an element `x[i]` in a contract of a loaded pointer or the result | none named ((c)-rest by analogy: bases other than a parameter) | M8 (proposed) | no row names it: left, listed | unclear |
| 1687 | bool reject_old_element_struct(const Exp | literal | `...)`, question 346: M4.5e2, decision 0064 items 7 and 14)` | `cerastes_old` of a matrix-member cell (question 346) | (e) 383/377/381 with 346 | M8 | swap to M8 | clear |
| 1728 | const Expr* contract_element_finish(an_e | literal | `...an index that reads memory in a contract (M4.5e2, decision 0` | an index that reads memory in a contract | none named ((d)-rest "applications in ... indexes" or (c)-rest "reads memory") | M8 (proposed) | no row names it: left, listed | unclear |
| 1740 | const Expr* contract_element_finish(an_e | literal | `...an index that names the bound variable in another form than ` | an index form other than `i`, `i + c`, `i - c` under a binder | (d) rest: index forms other than i +- c | M8 | swap to M8 | clear |
| 1812 | const char* struct_element_pointee_reaso | literal | `...an element of a pointer to a structure whose array member do` | element structure whose array member is not direct (question 382) | (e) 382 | M8 | swap to M8 | clear |
| 1835 | const char* range_element_reason(const v | literal | `...has an array member that does not stand directly in it as an` | range element whose array member is not direct (question 382) | (e) 382 | M8 | swap to M8 | clear |
| 2030 | const Expr* subscript_address(an_expr_no | literal | `...a second index or a row under a binder (`p[i].a[j]`, `m[i][j` | a second index or a row under a binder (code position) | (d) Part F family | M8 | swap to M8 | clear |
| 2155 | const Expr* subscript_address(an_expr_no | literal | `...an index that names the bound variable in another form than ` | an index form other than `i`, `i + c`, `i - c` | (d) rest: index forms | M8 | swap to M8 | clear |
| 2211 | const Expr* array_decay(an_expr_node_ptr | literal | `...an array used as a pointer in a contract (a global array is ` | a range on part of a global array in a contract (`owns_range(g, n)`) | (c) rest: range base is a global | M8 | swap to M8 | clear |
| 2266 | const Expr* member_array_decay(an_expr_n | literal | `...an array member used as a pointer in a contract (its element` | a range on part of an array member in a contract (`owns_range(p->a, n)`) | (c) rest: range base is a member | M8 | swap to M8 | clear |
| 2303 | const Expr* row_decay(an_expr_node_ptr e | literal | `...a row of an array of arrays used as a pointer in a contract ` | a row of an array of arrays as the base of a range | (c) rest (range base; a row is not named literally) | M8 | swap to M8 | inferred |
| 2311 | const Expr* row_decay(an_expr_node_ptr e | literal | `...a row of an array of arrays as the pointer argument of a qua` | a row as the pointer argument of a quantifier (`m[r]`) | (d) Part F family: a row as the argument | M8 | swap to M8 | clear |
| 2433 | const Expr* elem_value_read(an_expr_node | literal | `...an index that reads memory in a contract (M4.5e2, decision 0` | an index that reads memory in a contract | none named (see 1728) | M8 (proposed) | no row names it: left, listed | unclear |
| 4973 | bool read_marker(a_routine_ptr r, a_rout | comment | `// decision 0064 item 15 (question 348): a pointee with an array member of scala...` | | | | comment: not touched | |
| 4977 | bool read_marker(a_routine_ptr r, a_rout | literal | `... (a pointer to a structure with an array member of structure` | marker on a pointer to a structure with an array member of structures/arrays (348) | (e) 348 | M8 | swap to M8 | clear |
| 4987 | bool read_marker(a_routine_ptr r, a_rout | literal | `... (a pointer to a row of an array of arrays: a marker over ro` | marker (`uninit`...) on a pointer to a row of arrays: "a marker over rows is not built" | none named ((e) array shapes by analogy to 383) | M8 (proposed) | no row names it: left, listed | unclear |
| 5567 | void check_marker_atoms(a_routine_ptr r, | literal | `..., n)` over structures whose element has an array member (a m` | marker over `owns_range`/`reads_range` of structures with an array member (383) | (e) 383 | M8 | swap to M8 | clear |
| 5758 | void apply_function_markers(a_routine_pt | literal | `... with an argument on a function (an owned range beyond a par` | `owning(n)` with an argument on a function: an owned range beyond a parameter | (b) owning(n) beyond parameters | M4.5e2 | stays M4.5e2 | clear |
| 5781 | void apply_function_markers(a_routine_pt | literal | `... on a function that returns a pointer to a structure with an` | marker on a function returning a pointer to a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 7274 | void encode_contract(a_routine_ptr r, vi | literal | `... in the guard of a permission atom (a guard reads no memory,` | a call in the guard of a permission atom | (d) rest: applications in guards | M8 | swap to M8 | clear |
| 8048 | bool pure_clause_ok(const Expr* c, Annot | comment | `// names where it is lifted; a call under a quantifier's binder stays `call_in_a...` | | | | comment: not touched | |
| 8065 | const Expr* application(an_expr_node_ptr | literal | `...under `old` (an application counts as a read of memory: M4.5` | an application under `old` | (d) rest: `old` of an application | M8 | swap to M8 | clear |
| 8074 | const Expr* application(an_expr_node_ptr | literal | `...in a position that must read no memory (the count of an atom` | an application where no memory may be read (count, element index, trailing forall argument) | (d) rest: applications in guards, counts and indexes | M8 | swap to M8 | clear |
| 8107 | const Expr* application(an_expr_node_ptr | literal | `... in a `check` or a loop invariant whose function reads point` | a call in a check/invariant whose function reads pointer elements (`T **`) | (d) rest (inventory (d); no row exact) | M8 | swap to M8 | inferred |
| 8136 | const Expr* application(an_expr_node_ptr | literal | `..., which reads through it, that is not a bare pointer paramet` | a pointer argument that is not a bare parameter/variable/named array (`&a[1]`, `&x`) | (d) pointer-shaped: base forms `&a[1]` (`&x` not named by the table) | M4.5e2 | stays M4.5e2 | inferred |
| 8217 | const Expr* application(an_expr_node_ptr | literal | `... that reads memory for a parameter its quantifier takes (the` | an argument that reads memory for a parameter the quantifier takes | (d) rest: memory-reading arguments | M8 | swap to M8 | clear |
| 8232 | const Expr* application(an_expr_node_ptr | literal | `..., which reads through it, that is not a bare pointer paramet` | pointer argument: `&a[1]`, `p + 1` (stay) and a loaded pointer, the result (memory-reading: M8) | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 8234 | const Expr* application(an_expr_node_ptr | literal | `..., which reads through it, that is not a pointer variable (no` | pointer argument: `&a[1]`, `p + 1` and a loaded pointer | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 10009 | vir::Global* address_target(a_constant_p | literal | `...`: M4.5e2, decision 0063 items 1 and 9)` | an address into a global array that is not its decay (`&g[k]`, `g + k`) as an initializer | (a) address with an offset as a global initializer | M4.5e2 | stays M4.5e2 | clear |
| 10032 | vir::Global* address_target(a_constant_p | literal | `...` or of one of its elements as an initializer (`int *gp = s.` | the address of an array member or of one of its elements as an initializer | (a) (inventory (a)) | M4.5e2 | stays M4.5e2 | inferred |
| 10043 | vir::Global* address_target(a_constant_p | literal | `...` (pointer arithmetic or a subobject: M4.5e2)` | an address that is not exactly `&g` (pointer arithmetic or a subobject) | (a) | M4.5e2 | stays M4.5e2 | clear |
| 10341 | vir_struct_has_array | comment | `// (Part D) and keep rejecting an aggregate one (the general form is M4.5e2's). ...` | | | | comment: not touched | |
| 10427 | static const char* element_arrays_not_di | literal | `...an element structure whose array member does not stand direc` | element structure with a non-direct array member (382) | (e) 382 | M8 | swap to M8 | clear |
| 12610 | const Expr* comparison(an_expr_node_ptr  | literal | `...an ordering comparison of pointers (M4.5e2, decision 0059 it` | an ordering comparison of pointers | (a) | M4.5e2 | stays M4.5e2 | clear |
| 12868 | bool reject_array_behind_load(const Expr | literal | `...a place of a contract reached through a heap read (a pointer` | contract place through a heap read, structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 12869 | bool reject_array_behind_load(const Expr | literal | `...a place of a contract reached through a pointer member of a ` | contract place through a pointer member of a by-value structure (348, seventh route) | (e) 348 | M8 | swap to M8 | clear |
| 12899 | const Expr* place_pointer(an_expr_node_p | literal | `...a place of a contract reached through a pointer read from an` | a place through a pointer read from an element of a pointer parameter | (c) rest: a place through a pointer read from an element | M8 | swap to M8 | clear |
| 12911 | const Expr* place_pointer(an_expr_node_p | comment | `// another load of it is M4.5e2's...` | | | | comment: not touched | |
| 12920 | const Expr* place_pointer(an_expr_node_p | literal | `...a place reached through a load of a quantifier's pointer arg` | a place through a load of a quantifier's pointer argument (`**pp`) | (d) rest: memory-reading arguments (inventory (d)) | M8 | swap to M8 | inferred |
| 12936 | const Expr* place_pointer(an_expr_node_p | literal | `...(an element's place, `&p[i]` or `p + i`: M4.5e2, decision 00` | a contract place that is an element place (`&p[i]`, `p + i`) | (c) pointer-shaped: an element's address in a contract | M4.5e2 | stays M4.5e2 | clear |
| 13055 | const Expr* contract_place_address_raw(a | comment | `// structures, a contract place that a range atom's leaf frames.  An element as ...` | | | | comment: not touched | |
| 13535 | const Expr* spec_atom(an_expr_node_ptr e | literal | `... of a member of an element of a pointer parameter (`p[i].x`:` | an atom on one element: a member of an element of a pointer parameter (`p[i].x`) | (c) pointer-shaped: an atom on one element | M4.5e2 | stays M4.5e2 | clear |
| 13605 | const Expr* spec_atom(an_expr_node_ptr e | literal | `...or a member of one (`*local`: not a place; an atom on one el` | an atom on one element `owns(p[i])`; `*local` | (c) pointer-shaped: an atom on one element | M4.5e2 | stays M4.5e2 | clear |
| 13738 | const Expr* spec_range_atom(an_expr_node | literal | `... in a loop invariant (a range atom written in an invariant: ` | a range atom written in a loop invariant | (c) pointer-shaped: a range atom written in an invariant | M4.5e2 | stays M4.5e2 | clear |
| 13792 | const Expr* spec_range_atom(an_expr_node | literal | `... of something other than a pointer parameter (the result, a ` | a range of the result, a global, a member, a loaded pointer or a place (token twice, same line) | (c) rest: range bases | M8 | swap to M8 (both tokens) | clear |
| 13807 | const Expr* spec_range_atom(an_expr_node | literal | `... of something other than a pointer parameter (the result, a ` | same text as 13792 (second spec_range_atom site; token twice) | (c) rest: range bases | M8 | swap to M8 (both tokens) | clear |
| 13864 | const Expr* spec_range_atom(an_expr_node | literal | `... with a count that reads memory (M4.5e2, decision 0060 item ` | a range count that reads memory | (c) rest: a count that reads memory | M8 | swap to M8 | clear |
| 13950 | const Expr* invariant_atom(an_expr_node_ | literal | `... of a place other than `*P` of a pointer variable or of a po` | an atom on one element in a loop invariant | (c) pointer-shaped: an atom on one element | M4.5e2 | stays M4.5e2 | clear |
| 13970 | const Expr* invariant_atom(an_expr_node_ | literal | `... written in a loop invariant on an array member of structure` | written atom on an array member of structures/arrays (348) | (e) 348 | M8 | swap to M8 | clear |
| 13982 | const Expr* invariant_atom(an_expr_node_ | literal | `... written in a loop invariant on a structure with an array me` | written `reads` of an array part in a loop invariant | (c) rest: written reads atoms (355) | M8 | swap to M8 | inferred |
| 13996 | const Expr* invariant_atom(an_expr_node_ | literal | `...(a pointer read through memory, a global pointer, an address` | written atom reached through memory/global pointer/address-taken local | (c) rest: written atoms (inventory (c) rest) | M8 | swap to M8 | inferred |
| 14004 | const Expr* invariant_atom(an_expr_node_ | literal | `... written in a loop invariant on an array member of a structu` | written atom on an array member of a structure that also has an aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 14023 | const Expr* invariant_atom(an_expr_node_ | literal | `... of something other than a pointer variable or a place reach` | invariant atom of "a local or an element" | a local: none named; an element: (c) pointer-shaped (stays) | M4.5e2 (element) / none (local) | no row names it: left, listed | unclear |
| 14115 | bool check_invariant_atoms(const std::ve | literal | `... written in a loop invariant on a structure with an array me` | written atom under a condition that reads memory | (c) rest: memory-reading guards on written atoms (355) | M8 | swap to M8 | clear |
| 14523 | const Expr* forall_parameter(a_variable_ | comment | `// `a[i]` of a named array) (item 3): `&a[1]`, `p + 1`, a loaded pointer and the...` | | | | comment: not touched | |
| 14551 | bool forall_base_ok(const Expr& fa, cons | literal | `...an element of a pointer argument of a quantifier that is not` | quantifier pointer argument element: `&a[1]`, `p + 1` (stay) and a loaded pointer, the result (M8) | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 14552 | bool forall_base_ok(const Expr& fa, cons | literal | `...an element of a pointer argument of a quantifier that is not` | same, in a check/invariant; also "a structure's member: M4.5e1e2" (second token on the line is not M4.5e2) | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 14567 | bool forall_deref_ok(const Expr& fa, con | literal | `...`*p` of a quantifier's array argument (write `a[0]`: M4.5e2,` | `*p` of a quantifier's array argument | (d) none exact (inventory (d)) | M8 (proposed) | no row names it: left, listed | unclear |
| 14650 | static bool forall_index_form(const Expr | comment | `// other form, a conversion around the bound variable included (M4.5e2)....` | | | | comment: not touched | |
| 14686 | static void forall_classes_in(const Expr | comment | `// computation may combine the reads of two classes (check.cpp's forall_multi_cl...` | | | | comment: not touched | |
| 14845 | bool read_forall_function(a_routine_ptr  | literal | `... has a contract (`requires`, `ensures` or `decreases`): a qu` | a quantifier's function that has a contract (question 265); text reads "M4.5e2 lifts it" | (d) rest: a forall naming a function with a contract | M8 | swap to M8 (text becomes "M8 lifts it") | clear |
| 15008 | an_expr_node_ptr first_forall_effect(an_ | comment | `// The shapes of a quantifier's body that check.cpp refuses in a loop invariant ...` | | | | comment: not touched | |
| 15017 | bool forall_loop_body_ok(const Expr& x,  | literal | `... (M4.5e2, decision 0061 question 259)` | quantifier body shapes refused in invariant/check (question 259) | (d) rest: question 259's narrowings | M8 | swap to M8 | clear |
| 15102 | static void forall_class_order(const Exp | comment | `// the first (question 261: the obligation of the arithmetic is a row of the fir...` | | | | comment: not touched | |
| 15292 | const Expr* forall_site(an_expr_node_ptr | literal | `...a pointer argument of a quantifier that is not a bare pointe` | a quantifier pointer argument not a bare parameter (`&a[1]`) | (d) pointer-shaped: base form `&a[1]` | M4.5e2 | stays M4.5e2 | clear |
| 15359 | const Expr* forall_site(an_expr_node_ptr | literal | `...an argument of a quantifier that reads memory or names `cera` | a quantifier argument that reads memory or names `cerastes_old` (question 248) | (d) rest: memory-reading arguments | M8 | swap to M8 | inferred |
| 15425 | const Expr* forall_site(an_expr_node_ptr | literal | `...whose function reads no element at an index that names the q` | quantifier function reads no element at index i, i+-c | (d) rest: index forms (inventory (d)) | M8 | swap to M8 | inferred |
| 15436 | const Expr* forall_site(an_expr_node_ptr | literal | `..., beside reads of several classes (`p[i]` and `p[i + 1]`, or` | quantifier function with several read classes (decision 0061 item 7) | (d) rest: multi-class forms | M8 | swap to M8 | clear |
| 15448 | const Expr* forall_site(an_expr_node_ptr | literal | `...compute on the first class's reads; M4.5e2, question 261)` | arithmetic on a read of a class other than the first (question 261) | (d) rest: multi-class forms (261) | M8 | swap to M8 | clear |
| 15690 | void finish_atoms(vir::Function* f, bool | literal | `... under a guard (`c == 0 // ...`, an arm of `?:`) over struct` | guarded range atom over structures with matrix member or matrix rows (question 397) | (e) question 397 | M4.5e4 | swap to M4.5e4 | clear |
| 15691 | void finish_atoms(vir::Function* f, bool | literal | `... under a guard (`c == 0 // ...`, an arm of `?:`) on a struct` | guarded atom on a structure with a matrix member / aggregate array member (question 384) | (e) 384 | M8 | swap to M8 | clear |
| 15809 | void finish_atoms(vir::Function* f, bool | literal | `...` with another count than the `requires` atom of that parame` | an `ensures` range with another count than the `requires` atom | (c) rest: re-counted `ensures` range | M8 | swap to M8 | clear |
| 15814 | void finish_atoms(vir::Function* f, bool | literal | `... of that parameter in the `requires` (a range nothing was ta` | an `ensures` range with no atom of that parameter in the `requires` | (c) rest: partnerless `ensures` range | M8 | swap to M8 | clear |
| 15848 | void finish_atoms(vir::Function* f, bool | literal | `...: a permission given on an array member of structures or arr` | a permission given on an aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 15906 | void finish_atoms(vir::Function* f, bool | literal | `...` reads memory (a range atom's guard is an expression over p` | a range atom's guard reads memory | (c) rest: a guard that reads memory | M8 | swap to M8 | clear |
| 16416 | const Expr* call(an_expr_node_ptr e) | comment | `// where `old` is read (an `ensures`, through contract_read), and is `old_outsid...` | | | | comment: not touched | |
| 16889 | bool declarations_agree(const std::vecto | comment | `// (unsupported_annotation) a non-pointer, a pointer to a function, a `void *`, ...` | | | | comment: not touched | |
| 16963 | LocalMarks read_variable_markers(a_varia | literal | `...` (a pointer to a structure with an array member of structur` | marker/owning on a pointer to a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 17005 | LocalMarks read_variable_markers(a_varia | literal | `...` (an owned range beyond a parameter: M4.5e2, decision 0060 ` | `owning(n)` on a variable: an owned range beyond a parameter | (b) owning(n) beyond parameters | M4.5e2 | stays M4.5e2 | clear |
| 18782 | const Expr* address_of(an_expr_node_ptr  | literal | `...the address of an element, `&p[e]`, in a contract (an elemen` | the address of an element `&p[e]` in a contract | (c) pointer-shaped: an element's address in a contract | M4.5e2 | stays M4.5e2 | clear |
| 18897 | const Expr* indirect_read(an_expr_node_p | comment | `// M4.5e2 lifts it for an invariant: record 0061 item 12, cut 1)...` | | | | comment: not touched | |
| 20821 | const Expr* allocation_view(an_expr_node | literal | `...` is supported for one object, `sizeof(T)` bytes, until M4.5` | allocation size not a constant (`n * sizeof(T)`): "until M4.5e2" | (b) heap arrays | M4.5e2 | stays M4.5e2 | clear |
| 20848 | const Expr* allocation_view(an_expr_node | literal | `... bytes): only `sizeof(T)` bytes for a `T *` is supported unt` | allocation of other than `sizeof(T)` bytes: "until M4.5e2" | (b) heap arrays | M4.5e2 | stays M4.5e2 | clear |
| 20857 | const Expr* allocation_view(an_expr_node | literal | `...` of a structure with an array member of structures or array` | `malloc`-family of a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 20871 | const Expr* allocation_view(an_expr_node | literal | `...): the view of `calloc` states every value is zero one by on` | `calloc` block over the clause cap (quantified zero line) | (b) heap arrays: calloc quantified zero line (354) | M4.5e2 | stays M4.5e2 | clear |
| 21009 | const Expr* heap_call(an_expr_node_ptr e | literal | `...` of a structure with an array member of structures or array` | heap call of a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 21092 | const Expr* spec_block_atom(an_expr_node | literal | `... of a pointer to a structure with an array member of structu` | block atom of a pointer to a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 21116 | const Expr* spec_block_atom(an_expr_node | literal | `...M4.5e2, decision 0054 item 2)` | `owns_block` of something that is not a parameter/global/result (a local or an element) | (b) owns_block of an element | M4.5e2 | stays M4.5e2 | clear |
| 21186 | const Expr* invariant_block_atom(an_expr | literal | `... of a pointer to a structure with an array member of structu` | block atom in a loop invariant, aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 21204 | const Expr* invariant_block_atom(an_expr | literal | `...through loads (`*pp`, `s->q`) or a global's pointer value (`` | `owns_block` in a loop invariant (a local or an element) | (b) owns_block of an element | M4.5e2 | stays M4.5e2 | clear |
| 29269 | Encoder::struct_info | literal | `...`owning(n)`, an owned range: M4.5e2 (an array member: M4.5e2` | `owning(n)`, an owned range (three tokens: the range, an array member, a member that points to structures) | (b) owning(n) beyond parameters | M4.5e2 | stays M4.5e2 (all three) | clear |
| 29302 | Encoder::struct_info | literal | `...a pointer to a structure with an array member of structures ` | `owning` on a member pointing to a structure with aggregate array member (348) | (e) 348 | M8 | swap to M8 | clear |
| 29351 | Encoder::struct_info | literal | `...a pointer to a structure with an array member of structures ` | `ref_to_uninit` on a member, same (348) | (e) 348 | M8 | swap to M8 | clear |
| 29526 | Encoder::struct_info | literal | `... has an array member of structures or arrays and an `owning`` | a structure with aggregate array member and an owning/ref_to_uninit member (348, 293) | (e) 348 | M8 | swap to M8 | clear |

## Counts (lines; two lines carry the token twice or three times)

- comment: not touched: 13
- no row names it: left, listed: 6
- stays M4.5e2: 23
- swap to M4.5e4: 1
- swap to M8: 51
- two homes: left, listed: 4
- total lines: 98

## Notes

- Counts of lines by action: swap to M8 51; swap to M4.5e4 1 (line 15690, question 397); stays M4.5e2 23; two homes (left, listed) 4 (8232, 8234, 14551, 14552);
  no row of the table names the form (left, listed, proposal in the "home" column) 6 (1569, 1728, 2433, 4987, 14023, 14567); comments (not touched) 13
  (4973, 8048, 10341, 12911, 13055, 14523, 14650, 14686, 15008, 15102, 16416, 16889, 18897).  98 in all.
- Tokens, not lines: 13792, 13807 carry the token twice (both swap); 29269 carries it three times (all three stay).  So the swaps are 51 lines (53 tokens) to M8 and 1 line (1 token) to M4.5e4.
- Where a swap gives an M8 text, the existing M8 texts in encode.cpp have the fixed form "(M8, decision NNNN item N)" or ": M8, decision ..." (lines 686,
  691, 1806, 1829, 2715, 4522, 4534); a swap of "(M4.5e2, decision 0064 item 15, question 348)" gives "(M8, decision 0064 item 15, question 348)", the same
  form.  Lines 29302 and 29351 read "...: M4.5e2; decision ..." and give ": M8; decision ...".  Line 14845 reads "(M4.5e2 lifts it; ...)" and would read
  "(M8 lifts it; ...)": the swap is the token only, as the advisor's rule says, but the sentence is a little odd; the orchestrator may prefer to leave it.
  The existing M4.5e4 form does not occur yet in encode.cpp (the name is plan.md's).
- Line 14552's second token "M4.5e1e2" is not M4.5e2 and is not touched.  14023 and 8136 are the closest calls (8136: `&a[1]` stays, `&x` is not named by
  any row, so the literal is left as "stays"; 14023: "a local" is named by no row, "an element" is (c) pointer-shaped).
- check.cpp is the il-analyst's and is not in this table.
- Reading only: no edit was made; the table was generated by build/m4.5e1e2f/mk_repoint_table.py from the source lines and a hand-written classification.

## The orchestrator's check against plan.md's table "Where each form deferred to M4.5e2 lives now" (16:42:17 UTC)

Read every row against the table and the literal's full text (13792, 13807, 13864, 13982, 13996, 14023, 14567,
14845, 15359, 15425, 1569, 1728, 8107, 8136, 12920 and the decay sites 2211, 2266, 2303 read in place). Accepted as
classified, with three changes:

- **13792 and 13807 → two homes: left, listed (both tokens).** `spec_range_atom` sends EVERY base that is not a
  `enk_param_ref` pointer here, so `owns_range(&p[1], n)` and `owns_range(p + 1, n)` reach these literals: a range
  based at an element's address in a contract is the pointer-shaped row (c) ("an element's address in a contract
  (`&p[e]`, `p + i`)"), M4.5e2; the result, a global, a member and a loaded pointer are (c) rest, M8.
- **2303 → two homes: left, listed.** A row as a range's base is `a[i]` of an array-of-rows parameter (an
  element's address, pointer-shaped, M4.5e2) or a row of a global matrix (a global base, M8). The re-plan's survey
  listed 2303 under (c) rest; the literal names neither.
- 14845 ("M8 lifts it"): the swap stands (token only).
- The "inferred" rows 8107, 12920, 13982, 13996, 15359, 15425 stand as M8: each is in the re-plan's inventory
  (internal/pending/m4-replan/c-m4-5e2-inventory.md) under (c) rest or (d), and no pointer-shaped form reaches it
  (`cerastes_old` as a quantifier's argument at 15359 is question 248, not question 260's loop-invariant `old`).
  8136, 10032 stay M4.5e2 (conservative: `&a[1]` and a subobject address as an initializer are row (a)/(d)
  pointer-shaped).

**Counts after the check:** swap to M8 48 lines (48 tokens); swap to M4.5e4 1 (15690); stays M4.5e2 23; two homes,
left, listed 7 (2303, 8232, 8234, 13792, 13807, 14551, 14552); no row names it, left, listed 6 (1569, 1728, 2433,
4987, 14023, 14567); comments not touched 13. Total 98.

## check.cpp and the self-test

(il-analyst-1, 2026-12-01; read only; `git grep -n 'M4\.5e2'` at refs/tmp/e1e2f-il02: src/vir/check.cpp 24 lines, src/viper/selftest_cases*.inc 2 lines; no edit made.
Lines are at il02; the check.cpp file is the same as at base for these lines.  The judging follows edg-backend's table and the orchestrator's check above:
a literal that a pointer-shaped form (`&p[1]`, `p + 1`, an element's address) AND a (c)-rest / (d)-rest form (a loaded pointer, the result, a global, a member) reach has two homes and is left; a form no row of plan.md's table names is left and listed.)

| line | function | kind | text | forms that reach it | theme | home | action | conf |
|---|---|---|---|---|---|---|---|---|
| 1847 | atoms | literal | `an `ensures` range permission atom without a `requires` range atom of its kind, parameter and count to return (record 0060 item 3: M4.5e2)` | an `ensures` range with no `requires` range atom of that parameter (partnerless) or with another count (re-counted); the check compares amounts, not base forms | (c) rest: a partnerless or re-counted `ensures` range | M8 | swap to M8 | clear |
| 2026 | range_atom_operands | literal | `an atom on a global array whose count is not the literal number of its elements (decision 0063 item 7: a part of a global array is M4.5e2's)` | `owns_range(g, 2)` of `int g[3]`, or any non-literal count on a global array (the base is a global array; `&g[1]` is not this branch, it falls to 2039) | (c) rest: a range whose base is a global | M8 | swap to M8 | clear |
| 2039 | range_atom_operands | literal | `a range permission atom of something other than a pointer parameter to a ... or a row (record 0060 item 3, decision 0064 item 7; other bases: M4.5e2)` | every base that is not a pointer-parameter `Formal`: `&p[1]`, `p + 1` (an element's address, pointer-shaped (c): M4.5e2) and the result, a member (`p->a`), a loaded pointer (c rest: M8); same literal family as encode.cpp 13792 and 13807, which the orchestrator ruled two homes | (c) pointer-shaped + (c) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 2511 | loop_atom_sites | literal | `a written atom on a structure with an array member, or on an array member, under a guard that reads memory (decision 0064 item 15: ...; M4.5e2's)` | a written `owns` atom in a loop invariant with an array part whose guard reads memory | (c) rest: memory-reading guards on written atoms (question 355) | M8 | swap to M8 | clear |
| 2845 | forall_shape | literal | `a pointer argument used as a value in the body of a quantifier (record 0061 item 4: a pointer is only read through; M4.5e2)` | the quantifier's pointer argument as a value in its body in a loop invariant or check (`p == q`, `p` passed on); no base-form or pointer-arithmetic form | none named ((d) rest by analogy: no row lists a pointer argument used as a value) | M8 (proposed) | no row names it: left, listed | unclear |
| 2851 | forall_shape | literal | `a quantifier in a `check` over pointer elements (record 0061 item 10: the check's rows read integers and booleans; M4.5e2)` | a quantifier in a `check` whose body reads pointer elements (`T **` array arguments); the encoder's counterpart 8107 is M8 inferred | (d) rest (inventory (d); no row exact) | M8 | swap to M8 | inferred |
| 2868 | forall_shape | literal | ``*p` in the body of a quantifier of an array argument (record 0061 item 3: write `p[0]`; M4.5e2)` | `*p` for `p[0]` in a quantifier body (loop invariant or check); same text family as encode.cpp 14567, which stays "no row names it" | (d) none exact | M8 (proposed) | no row names it: left, listed | unclear |
| 2874 | forall_shape | literal | `an element read under a quantifier whose pointer argument is not a pointer variable or a named local array (record 0061 item 3: `&a[1]`, `p + 1`, a loaded pointer are M4.5e2's)` | the text itself lists `&a[1]` and `p + 1` (pointer-shaped base forms, row (d): M4.5e2) and a loaded pointer (a memory-reading argument, (d) rest: M8) | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 2875 | forall_shape | literal | `an element read under a quantifier whose pointer argument is not a pointer parameter (record 0061 item 1: a base that is not a bare pointer parameter is M4.5e2's)` | the contract-site arm of the same ternary: `&a[1]`, `p + 1` (M4.5e2) and a loaded pointer or the result (M8); same two homes as encode.cpp 14551 | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |
| 2881 | forall_shape | literal | `a read the bound variable does not index, in a quantifier of a `check` (record 0061 item 10: the rows are per read class; M4.5e2)` | a quantifier in a `check` that reads `p[0]` or another element not indexed by the bound variable; an index form other than `i` `i + c` `i - c`; counterpart of encode.cpp 15425 (M8 inferred) | (d) rest: index forms | M8 | swap to M8 | inferred |
| 2889 | forall_shape | literal | `an index that names the bound variable in another form than `i`, `i + c` or `i - c` (record 0061 item 6; M4.5e2)` | an index form other than `i`, `i + c`, `i - c`; same text as encode.cpp 1740 and 2155 | (d) rest: index forms other than `i +- c` | M8 | swap to M8 | clear |
| 3046 | forall_multi_class | literal | ` in a quantifier with several read classes (record 0061 item 7: each obligation row is over one class's binder; M4.5e2)` (a prefix `why` is concatenated: a computation over the reads of two classes, or of a class other than the first) | a quantifier body with several read classes (`p[i]` and `p[i + 1]`) computed on; same family as encode.cpp 15436 and 15448 | (d) rest: the multi-class forms (questions 253, 255, 261) | M8 | swap to M8 | clear |
| 3107 | forall_node | literal | `a trailing argument of a quantifier that reads memory or holds `old` (record 0061 item 3, question 248; M4.5e2)` | a trailing argument of `cerastes_forall` that reads memory, a cell, or holds `cerastes_old`; same text as encode.cpp 15359 (M8 inferred; question 248, not question 260's loop-invariant `old`) | (d) rest: memory-reading arguments | M8 | swap to M8 | inferred |
| 3118 | forall_node | literal | `a quantifier whose body has no element read indexed by the bound variable (record 0061 item 6; M4.5e2)` | a quantifier whose body reads no element at an index that names the bound variable (a constant index, or no read); counterpart of encode.cpp 15425 (M8 inferred) | (d) rest: index forms | M8 | swap to M8 | inferred |
| 4281 | expr | comment | `// ... a range atom stands in a function's requires and ensures and nowhere else (a loop invariant is M4.5e2's, question 237).` | | | | comment: not touched | |
| 4285 | expr | literal | `a range permission atom (`owns_range`, `reads_range`) outside the `requires` and `ensures` of a function (record 0060 item 3; in a loop invariant: M4.5e2, question 237)` | a range atom written in a loop invariant (the token names that form; a `check`, a measure and code reach the literal without the token mattering) | (c) pointer-shaped: a range atom written in a loop invariant (question 237) | M4.5e2 | stays M4.5e2 | clear |
| 4392 | expr | literal | `a `reads` atom on an array member in a loop invariant (decision 0064 item 15: S48 (k) covers `owns` only; a written `reads` of an array part is M4.5e2's)` | a written `reads` atom on an array member in a loop invariant | (c) rest: written `reads` atoms (question 355) | M8 | swap to M8 | clear |
| 4425 | expr | literal | `a `reads` atom on a structure with an array member in a loop invariant (decision 0064 item 15: ...; a written `reads` of an array part is M4.5e2's)` | a written `reads` atom on a structure with an array member in a loop invariant | (c) rest: written `reads` atoms (question 355) | M8 | swap to M8 | clear |
| 4704 | expr | comment | `// ... its address as a value (`&p[e]`, `p + i`) is M4.5e2's (question 236).` | | | | comment: not touched | |
| 4710 | expr | literal | `the address of an array element in a contract is a read only as the operand of `p[e]`; used as a value (`&p[e]`, `p + i`, an atom on an element) it is M4.5e2's (record 0060 item 1, question 236)` | `&p[e]`, `p + i` and an atom on one element in a contract | (c) pointer-shaped: an element's address in a contract; an atom on one element (question 236) | M4.5e2 | stays M4.5e2 | clear |
| 5900 | apply | literal | `an application of a `pure` function under a quantifier's binder (record 0062 item 1: M4.5e2)` | a `pure` application inside a quantifier's function body | (d) rest: calls under a binder (questions 265, 266) | M8 | swap to M8 | clear |
| 5905 | apply | literal | `an application of a `pure` function under `old` (record 0062 item 4: M4.5e2)` | `old(f(x))` | (d) rest: `old` of an application | M8 | swap to M8 | clear |
| 5959 | apply | literal | `argument N of the application of 'g' reads memory and is a trailing argument of a quantified clause of the callee (record 0062 item 7: M4.5e2)` | an argument that reads memory, a cell or `old`, for a parameter the callee's quantifier takes as a trailing argument; encode.cpp 8217 is the same form (M8 clear) | (d) rest: memory-reading arguments | M8 | swap to M8 | inferred |
| 5998 | apply | literal | `argument N of the application of 'g' is a pointer the callee's `reads` names, and is not <a parameter of the function / a pointer variable that is not address-taken or a named array> (record 0062 item 4: M4.5e2)` | an argument that is `&a[1]`, `p + 1` (pointer-shaped base forms, row (d): M4.5e2) or a loaded pointer, the result, `&x` of an address-taken cell (not a bare variable; memory-reading, M8, or named by no row); the encoder's counterparts: 8136 stays M4.5e2 (inferred), 8232 and 8234 two homes | (d) pointer-shaped + (d) rest | M4.5e2 and M8 | two homes: left, listed | clear |

### The two self-test lines (src/viper/selftest_cases34.inc)

| line | case | kind | pins a check.cpp text? | action |
|---|---|---|---|---|
| 79 | `arr_store_rej_atom_on_part_of_a_global_array` | comment (`// owns_range(g, 2) of int g[3]: a part of a global array is M4.5e2's`) | yes, check.cpp 2026: `rc(..., "whose count is not the literal number of its elements", ...)`; the `must_contain` string stops before the session token, so a swap at 2026 leaves the pin as it is | comment: not touched.  After the swap at 2026 (to M8) the comment is stale; the sweep that finds it re-points it (question 423's rule: comments are not touched here) |
| 1442 | `marr_rej_owns_range_of_a_member_array` | comment (`// requires(owns_range(p->a, 2)): a part of an array member is M4.5e2's`) | yes, check.cpp 2039: `rc(..., "a range permission atom of something other than a pointer parameter", ...)`; the string is the literal's start and holds no token; 2039 is left (two homes), so nothing changes. The comment names a form (a range based at a member: (c) rest, M8) that the left literal also reaches: the comment is stale by the table | comment: not touched |

Neither line names M4.5e2 on its own; both are comments over an `rc` case whose `must_contain` holds no session token. No `rc`/`rl`/`ru`/`rh` string in src/viper contains `M4.5e2`, so no case pins an M4.5e2 text.

### Counts (check.cpp 24 lines, self-test 2 lines; total 26)

| action | lines | lines |
|---|---|---|
| swap to M8, clear | 9 | 1847, 2026, 2511, 2889, 3046, 4392, 4425, 5900, 5905 |
| swap to M8, inferred | 5 | 2851, 2881, 3107, 3118, 5959 |
| stays M4.5e2 | 2 | 4285, 4710 |
| two homes (M4.5e2 and M8): left, listed | 4 | 2039, 2874, 2875, 5998 |
| no row names it: left, listed (proposed M8) | 2 | 2845, 2868 |
| comment: not touched (check.cpp) | 2 | 4281, 4704 |
| comment: not touched (self-test) | 2 | selftest_cases34.inc 79, 1442 |

By home: M8 14 swaps (9 clear, 5 inferred); M4.5e4 0; M4.8 0; stays M4.5e2 2; left 6 (4 two homes, 2 unnamed); comments 4.  Literals 22, comments 4.
Notes: (1) 2874 and 2875 are two string literals of one conditional expression (two lines); a swap there would need both, which is why both are left. (2) 2039's pins: the self-test's `marr_rej_owns_range_of_a_member_array` still passes whatever the tail says. (3) Nothing goes to M4.5e5 or M4.5e4 (question 397's form, a guarded range atom, is not in check.cpp's M4.5e2 lines: it is encode.cpp 15690).
(4) 3107 and 5959 carry an `old` component beyond "memory-reading arguments"; I read it as question 248's (a trailing argument), not question 260's, as the orchestrator did for encode.cpp 15359; if question 260's design (`cerastes_old` in a loop invariant) is meant to lift it, those two would be two homes.

## The orchestrator's check of the check.cpp section (17:03:39 UTC)

Each of the 22 literals read in place at il02 against plan.md's table. Accepted as classified: swap to M8 14 lines
(1847, 2026, 2511, 2851, 2881, 2889, 3046, 3107, 3118, 4392, 4425, 5900, 5905, 5959); stays M4.5e2 2 (4285, 4710);
two homes, left, listed 4 (2039, 2874, 2875, 5998); no row names it, left, listed 2 (2845, 2868); comments not
touched 2 in check.cpp (4281, 4704) and 2 in selftest_cases34.inc (79, 1442; no pin string holds the token). 3107
and 5959's `old`: question 248 (an argument that holds `old`), not question 260 (`cerastes_old` in a loop
invariant), so M8 stands.
