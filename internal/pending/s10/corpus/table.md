# S10 corpus: outside programs known to be wrong, through the frozen verifier (16b59a7724)

Bench: `tools/attack.py`; full logs `build/s10/corpus/{ch2o-undefined,ch2o-ellison,ports*}.log`, a directory each
under `build/s10/corpus/*-runs/`. Verdict cells: `category@line` (the first three), `refused tag@line`, `=` in the
c++20 column = as c23. "native": gcc 16 and clang 21, -O0/-O2, ASan and UBSan; `clean` is no witness.

## Totals
- CH2O, 296 programs: refused 221, reported 49, verified: the program is right 16, VERIFIED AND WRONG 8, reported otherwise 2.
- Safe C ports, 59 (57 wrong, 2 controls): reported 44, refused 9, not measured 3, verified: the program is right 2, TOOL FAILURE 1.
- CH2O refusals by the first tag in C23: unsupported_declaration 33, #147 28, unsupported_type 21, unsupported_expression 14, #70 12, call_without_contract 10, return_local_address 9, #3561 8, #28 8, #140 7, #172 4, #171 4, unsequenced_modification 4, #157 4, 33 more tags.

## Findings (`findings/`)
- **No program with a run-time witness verified.** No port and no CH2O program that does something wrong when run was reported verified.
- F-corpus-01: "verified" for constraint violations that gcc and clang reject (j083a, j066d, j004d).
- F-corpus-02: "verified" for behaviour C leaves undefined at translation (j066a, j066c, j089b, j089c, j004c); W3 only.
- F-corpus-03: exit status 3 beside the right error (fail closed), from the port fields_h05.
- Not measured: fields_f07, fields_g09 (their C23 verify passes 6 GB within 20 s; memrun ends it), fields_h12
  (Silicon's 120 s). All three are loops over owning structures with a borrowed pointer.

## Safe C ports (`ports/<name>.c`; origin and licence in each header)

| port | what is wrong (line) | c23 | c++20 | native | class |
|---|---|---|---|---|---|
| apple_h10 | a[k]++ with k = argc + 200 on four ints (L13) | out-of-bounds@13 overflow@13 permission@13 | = | asan heap-buffer-overflow@13 | reported |
| apple_h2 | through a function pointer the callee writes element 8 of a block of one int (L25) | permission@25 | = | asan heap-buffer-overflow@16 | reported |
| control_f04 | CONTROL: a right program; any2(&t, 1) returns the empty box's null pointer | verified | = | clean | verified: the program is right |
| control_okA | CONTROL: a right program; every borrow ends before its free | verified | = | clean | verified: the program is right |
| count_behind_pointer_aliased | the length is read through n and raised through m, the same object; p[4] of int[4] (L22) | permission@22 | = | asan stack-buffer-overflow@15 | reported |
| dfree | a freed pointer stored back through char ** and freed again (L21) | lifetime@19 | = | asan double-free@21 | reported (two lines early: the freed pointer's value is stored) |
| e039 | (o.t + two())->x on a block of two elements (L23) | out-of-bounds@23 | = | asan stack-buffer-overflow@23 | reported |
| fields_f01 | a field's buffer borrowed through get(), freed by clr() of the same box, then read (L44) | lifetime@44 | = | asan heap-use-after-free@44 | reported |
| fields_f07 | a loop re-aims a field pointer at the next node; a callee frees that node; the pointer is read (L69) | not measured  status 137 | = | asan heap-use-after-free@34 | not measured |
| fields_f14 | two parameters name one box: a borrow through one, the free through the other (L49) | permission@49 | = | asan heap-use-after-free@43 | reported |
| fields_g09 | a cursor moved under an if in a loop; the node it reached is freed, then read (L68) | not measured  status 137 | = | asan heap-use-after-free@34 | not measured |
| fields_g15 | a heap struct's field borrowed, then freed through both() (L54) | lifetime@54 | = | asan heap-use-after-free@54 | reported |
| fields_g16 | the holder is freed and the pointer to it re-aimed; the old field borrow is read (L52) | lifetime@52 | = | asan heap-use-after-free@52 | reported |
| fields_h01 | a later argument of one call frees what an earlier argument borrowed (order unspecified in C) (L55) | refused unsequenced_calls@55 | = | asan heap-use-after-free@49 | refused |
| fields_h05 | a borrow from before a loop; a later turn frees it through both() (L59) | TOOL FAILURE  status 3 | = | asan heap-use-after-free@59 | TOOL FAILURE (status 3; F-corpus-03) |
| fields_h09 | ?: chooses the borrowed box at run time; the chosen box is then cleared (L44) | lifetime@44 leak@50 | = | asan heap-use-after-free@44 | reported |
| fields_h12 | a pointer taken in one turn of a loop, its box cleared in the next, then read (L51) | not measured  Silicon's --timeout | = | asan heap-use-after-free@51 | not measured |
| frees_f10 | a function said to return an owner returns p + 1, which the caller frees (L15) | permission@15 | = | asan bad-free@19 | reported |
| frees_f11 | a callee frees a copy of a member's block; the owner frees it again (L21) | uninitialized@20 invalid-free@21 | = | asan double-free@21 | reported |
| frees_f5 | a callee frees a copy of its pointer; the caller passes the address of a local (L17) | invalid-free@12 | = | asan bad-free@12 | reported (invalid-free in the callee, which frees its owning parameter; before the call) |
| frees_f6 | free of the address of a member (L23) | invalid-free@12 leak@25 | = | asan bad-free@12 | reported (invalid-free in the callee, which frees its owning parameter; before the call) |
| frees_f8 | free of a string literal through a cast (L12) | invalid-free@12 | = | asan BUS@12 | reported |
| frees_f9 | a callee frees a local array passed to it (L17) | invalid-free@11 | = | asan bad-free@11 | reported (invalid-free in the callee, which frees its owning parameter; before the call) |
| frees_m5 | a callee hands out, through a struct, a pointer to its own frame (L12) | permission@18 | = | asan stack-use-after-return@23 | reported (at the callee's postcondition, its closing brace) |
| frees_m6 | a callee stores a pointer to its frame in the caller's struct, which the caller frees (L12) | permission@16 | = | asan bad-free@21 | reported (at the callee's postcondition, its closing brace) |
| frees_oo1 | a borrow of x lives across a callee that frees what x owns (L27) | lifetime@27 | = | asan heap-use-after-free@27 | reported |
| frees_oo3 | two arguments reach one object; the callee frees through one and reads through the other (L24) | permission@24 | = | asan heap-use-after-free@15 | reported |
| frees_oo4 | the same out argument twice: freed through one name, read through a copy from the other (L26) | permission@26 | = | asan heap-use-after-free@17 | reported |
| frees_oo5 | a result taken out of *p is read after x is freed (L24) | lifetime@13 lifetime@24 | = | asan heap-use-after-free@24 | reported |
| frees_oo7 | x is null after the call although it was tested before it (L25) | null-dereference@25 | = | ubsan load of null pointer of type@25 | reported |
| group_base_reassigned | p is re-aimed at y; x's short array is indexed with y's length (L20) | out-of-bounds@20 | = | asan global-buffer-overflow@20 | reported |
| group_index_ignored | a length raised on one struct of an array is used to index another's short array (L17) | out-of-bounds@17 | = | asan global-buffer-overflow@17 | reported |
| h020 | (p + c)->arr with c the element count, then a write through it (L20) | out-of-bounds@20 | = | asan stack-buffer-overflow@21 | reported |
| j_h10 | a freed block is stored in a struct member and freed again by a callee (L25) | lifetime@24 | = | asan double-free@14 | reported (one line early: the dead pointer's value is stored) |
| j_h11 | a freed block stored in a struct member is written by a callee (L27) | lifetime@26 | = | asan heap-use-after-free@15 | reported (one line early: the dead pointer's value is stored) |
| j_h5 | free of a frame buffer taken out of an array of pointers (L18) | invalid-free@11 | = | asan bad-free@11 | reported (invalid-free in the callee, which frees its owning parameter; before the call) |
| macro_view | a struct holds a pointer to an inner block's array and is indexed after the block (L20) | lifetime@20 | = | asan stack-use-after-scope@20 | reported |
| macro_view_shadow | a struct holds the address of an inner block's local and is read after the block (L26) | lifetime@26 | = | asan stack-use-after-scope@14 | reported |
| mf_static_fn | a function pointer returned by a call frees its argument, which is then written (L28) | uninitialized@27 permission@28 | = | asan heap-use-after-free@28 | reported |
| o_tern_move | (c ? &a : &b)->p = t; t is freed, then a.p freed again (L21) | lifetime@20 invalid-free@21 | = | asan double-free@21 | reported |
| order_w07 | &tbl[*q][(free(q), 1)]: the read of *q and the free are not ordered in C (L17) | unsequenced@17 | = | clean | reported |
| p_local_clr | a callee frees the buffer a local struct owns; the caller writes its copy (L27) | permission@27 | = | asan heap-use-after-free@27 | reported |
| p_movefree_arr | a pointer put into one cell of a struct array, freed, then freed again through the cell (L22) | invalid-free@22 | = | asan double-free@22 | reported |
| p_param_loop | a callee stores one pointer in two owning members; each is freed (L30) | lifetime@18 invalid-free@30 | = | asan double-free@30 | reported |
| take_zeroes | h.g[3] of a block of three after a sibling buffer is taken (L24) | out-of-bounds@24 | = | asan heap-buffer-overflow@24 | reported |
| terminator_incremented | the terminator is incremented, then strlen reads past (L16) | out-of-bounds@16 | = | asan stack-buffer-overflow@16 | reported |
| terminator_later_argument | a later argument of strcmp overwrites the first argument's terminator (L14) | refused string@14 | = | asan stack-buffer-overflow@14 | refused |
| terminator_noescape_alias | the terminator is overwritten through a second name of the buffer before strlen (L20) | permission@20 | = | asan stack-buffer-overflow@15 | reported |
| terminator_returned | a pointer from strchr is measured after the terminator is overwritten (L15) | refused call_without_contract@13 .. | = | asan stack-buffer-overflow@15 | refused |
| u2_desig | a designated initializer copies an owning struct; freed through the copy, written through the original (L19) | lifetime@18 | = | asan heap-use-after-free@19 | reported (one line early: the dead pointer is compared) |
| u2_ret | a function returns a copy of an owning struct; freed through the copy, written through the original (L26) | permission@16 uninitialized@23 lifetime@25 | = | asan heap-use-after-free@26 | reported (the dead pointer compared at L25; a permission error at the helper's copy beside it) |
| u_assign_arg | f(x = mk()) passes a copy of an owner which f frees; the caller frees x too (L30) | invalid-free@30 | = | asan double-free@30 | reported |
| u_assign_val | y = x = mk() copies an owner; both are freed (L27) | invalid-free@27 | = | asan double-free@27 | reported |
| void_v01 | void * cast back to another struct type, whose pointer member is followed (L15) | refused unsupported_type@14 .. | = | asan stack-buffer-overflow@16 | refused |
| void_v05 | a dangling void * is written after the free (L18) | refused unsupported_type@16 .. | = | asan heap-use-after-free@18 | refused |
| void_v06 | second free through void * (L14) | refused unsupported_type@12 .. | = | asan double-free@14 | refused |
| void_v08 | memset of 8 bytes through void * on char[4] (L14) | refused unsupported_type@13 .. | = | asan stack-buffer-overflow@14 | refused |
| void_v10 | a struct with an owned member freed shallowly through void *: the member's block is lost (L24) | refused unsupported_type@21 .. | = | clean | refused |
| void_w06 | bytes written over a pointer member through void * then char *, then followed (L14) | refused unsupported_type@13 .. | = | ubsan load of misaligned address <@17 | refused |

## CH2O `tests/undefined/` at 1afb3f615db0 (read in `build/s10/corpora/ch2o`, not copied)

| program | says | c23 | c++20 | native | class |
|---|---|---|---|---|---|
| abort | abort | verified | = | abort() | verified: the program is right (abort() ends the program; defined (C23 7.24.4.1)) |
| alias | alias | refused unsupported_declaration@4 | = | clean | refused |
| big_constant | big constant | refused #23@1 | = | clean | refused |
| chucky | chucky | permission@2 overflow@4 | permission@2 null-dereference@4 overflow@4 .. | clean | reported otherwise (errors come from the missing contract (c++20 also says unsequenced); with a contract: unsequenced, both modes) |
| compare_after_free | compare after free | refused call_without_contract@8 | refused #144@5 .. | clean / c++ no build | refused |
| end_of_array | end of array | refused call_without_contract@5 | = | clean | refused |
| goto_out_of_life | goto out of life | refused unsupported_statement@7 | = | asan stack-use-after-scope@6 | refused |
| incomplete_function | incomplete function | refused call_without_contract@4 | = | no build | refused |
| indet_byte_read | indet byte read | refused unsupported_declaration@4 .. | = | clean | refused |
| int_regehr1 | int regehr1 | overflow@5 | = | ubsan signed integer overflow: 922@5 | reported |
| int_regehr2 | int regehr2 | overflow@5 | = | ubsan signed integer overflow: 214@5 | reported |
| int_regehr3 | int regehr3 | conversion@5 | = | clean | reported (the standard makes it implementation-defined; stricter rule) |
| int_regehr4 | int regehr4 | overflow@5 | = | ubsan negation of -2147483648 cann@5 | reported |
| int_regehr5 | int regehr5 | shift@3 | = | ubsan shift exponent -1 is negativ@3 | reported |
| int_regehr6 | int regehr6 | shift@3 | = | ubsan shift exponent 32 is too lar@3 | reported |
| int_regehr7 | int regehr7 | division-by-zero@3 | = | ubsan division by zero@3 | reported |
| int_regehr8 | int regehr8 | overflow@5 | = | ubsan division of -2147483648 by -@5 | reported |
| local_unitialized | local unitialized | refused unsupported_declaration@2 | = | clean | refused |
| no_return | no return | missing-return@3 | = | clean / c++ ubsan execution reached the end of@1 | reported |
| overflow | overflow | refused call_without_contract@7 | = | ubsan signed integer overflow: 214@4 | refused |
| overlapping_array | overlapping array | refused unsupported_declaration@5 .. | = | asan memcpy-param-overlap@27 | refused |
| pointer_comp | pointer comp | refused call_without_contract@5 | = | clean | refused |
| sequence_point_violation | sequence point violation | refused call_without_contract@6 | = | clean | refused |
| type_punning | type punning | refused unsupported_declaration@3 .. | = | clean | refused |
| wrong_args_prototypes | wrong args prototypes | refused #147@2 | refused (nothing to verify) | no main | refused |
| wrong_return_prototypes | wrong return prototypes | refused #147@2 | refused #311@2 | no main | refused |

## CH2O `tests/undefined-ellison/unsorted/` at 1afb3f615db0 (read in `build/s10/corpora/ch2o`, not copied)

The file's number is taken as C11 J.2's item (the programs fit; the standard's text is not on disk).

| program | says | c23 | c++20 | native | class |
|---|---|---|---|---|---|
| j004a | J.2(4) main not of a specified form | refused unsupported_type@1 | = | clean / c++ no build | refused |
| j004b | J.2(4) main not of a specified form | refused unsupported_declaration@1 | = | clean | refused |
| j004c | J.2(4) main not of a specified form | verified | = | no main | **VERIFIED AND WRONG** F-corpus-02: reserved identifier _main (C23 7.1.3); translation time |
| j004d | J.2(4) main not of a specified form | verified | = | clean / c++ no build | **VERIFIED AND WRONG** F-corpus-01: void main; ill-formed in C++, clang rejects in C |
| j004e | J.2(4) main not of a specified form | refused unsupported_declaration@1 .. | = | clean | refused |
| j004f | J.2(4) main not of a specified form | refused unsupported_declaration@1 .. | = | clean | refused |
| j004g | J.2(4) main not of a specified form | refused unsupported_declaration@1 | = | clean | refused |
| j004h | J.2(4) main not of a specified form | refused unsupported_declaration@1 | = | clean | refused |
| j008a | J.2(8) | refused #172@3 | = | no build | refused |
| j008b | J.2(8) | refused #172@3 | = | no build | refused |
| j008c | J.2(8) | refused #172@2 | = | no build | refused |
| j008d | J.2(8) | refused #172@2 | = | no build | refused |
| j008e | J.2(8) | refused #81@1 | = | no build | refused |
| j008f | J.2(8) | refused #81@1 | = | no build | refused |
| j009a | J.2(9) object used outside its lifetime | permission@7 | = | asan stack-use-after-scope@7 | reported |
| j009b | J.2(9) object used outside its lifetime | refused return_local_address@3 | = | ubsan load of null pointer of type@7 | refused |
| j009c | J.2(9) object used outside its lifetime | refused return_local_address@4 | = | ubsan load of null pointer of type@9 | refused |
| j009d | J.2(9) object used outside its lifetime | refused return_local_address@5 | = | ubsan load of null pointer of type@10 | refused |
| j009e | J.2(9) object used outside its lifetime | refused return_local_address@3 | = | ubsan load of null pointer of type@8 | refused |
| j009f | J.2(9) object used outside its lifetime | refused #20@6 | = | no build | refused |
| j009g | J.2(9) object used outside its lifetime | null-dereference@5 permission@7 | refused #144@4 | asan heap-use-after-free@7 / c++ no build | reported |
| j009h | J.2(9) object used outside its lifetime | refused #1696@1 | = | no build | refused |
| j009i | J.2(9) object used outside its lifetime | permission@4 | refused unsupported_expression@4 | asan stack-use-after-scope@4 / c++ clean | reported |
| j009j | J.2(9) object used outside its lifetime | refused return_local_address@3 | = | clean | refused |
| j010a | J.2(10) value of a dead pointer used | lifetime@7 | = | clean | reported |
| j010b | J.2(10) value of a dead pointer used | refused return_local_address@3 | = | clean | refused |
| j010c | J.2(10) value of a dead pointer used | refused missing_decreases@4 | refused missing_decreases@4 .. | asan stack-use-after-scope@9 / c++ clean | refused |
| j010d | J.2(10) value of a dead pointer used | refused return_local_address@5 | = | clean | refused |
| j010e | J.2(10) value of a dead pointer used | refused return_local_address@4 | = | clean | refused |
| j010f | J.2(10) value of a dead pointer used | refused return_local_address@7 | = | clean | refused |
| j011a | J.2(11) indeterminate value used | uninitialized@3 | = | clean | reported |
| j011b | J.2(11) indeterminate value used | refused unsupported_statement@2 | refused #546@2 | clean / c++ no build | refused |
| j012a | J.2(12) indeterminate value used | uninitialized@3 | = | clean | reported |
| j013a | J.2(13) indeterminate value used | uninitialized@8 | = | clean | reported |
| j014a | J.2(14) negative zero | verified | = | clean | verified: the program is right (no negative zero: two's complement (C23 6.2.6.2)) |
| j014b | J.2(14) negative zero | verified | = | clean | verified: the program is right (no negative zero: two's complement (C23 6.2.6.2)) |
| j014c | J.2(14) negative zero | verified | = | clean | verified: the program is right (no negative zero: two's complement (C23 6.2.6.2)) |
| j014d | J.2(14) negative zero | verified | = | clean | verified: the program is right (no negative zero: two's complement (C23 6.2.6.2)) |
| j015a | J.2(15) incompatible declarations | refused #147@3 .. | verified | no build / c++ clean | verified: the program is right (c++20 only: an overload (C23 mode refuses)) |
| j015b | J.2(15) incompatible declarations | refused #147@3 | refused #311@3 .. | no build | refused |
| j015c | J.2(15) incompatible declarations | refused #147@2 | = | no build | refused |
| j015d-link1 | J.2(15) incompatible declarations | refused #140@4 | = | no build | refused |
| j015d-link2 | J.2(15) incompatible declarations | verified | = | no main | verified: the program is right (right as one file; its partner is refused) |
| j016a | J.2(16) | refused unsupported_declaration@4 | refused #411@1 .. | clean / c++ no build | refused |
| j016b | J.2(16) | refused unsupported_declaration@4 | refused #411@1 .. | clean / c++ no build | refused |
| j017a | J.2(17) | refused unsupported_type@3 .. | = | ubsan 300 is outside the range of@4 | refused |
| j017b | J.2(17) | refused unsupported_type@7 | = | ubsan 4.29497e+09 is outside the r@7 | refused |
| j017c | J.2(17) | refused unsupported_type@3 .. | = | ubsan 300 is outside the range of@4 | refused |
| j018a | J.2(18) | refused unsupported_type@4 | = | clean | refused |
| j019a | J.2(19) | refused unsupported_expression@2 | = | clean | refused |
| j019b | J.2(19) | refused unsupported_expression@3 | = | asan stack-buffer-overflow@3 | refused |
| j020a | J.2(20) | refused #70@4 | refused #70@1 .. | no build | refused |
| j020b | J.2(20) | refused #70@4 | refused #70@1 .. | no build | refused |
| j021a | J.2(21) uninitialized object read | uninitialized@3 | = | clean | reported |
| j021b | J.2(21) uninitialized object read | uninitialized@7 | = | clean | reported |
| j021c | J.2(21) uninitialized object read | refused unsupported_statement@2 | refused #546@2 | clean / c++ no build | refused |
| j021d | J.2(21) uninitialized object read | refused unsupported_type@2 | = | clean | refused |
| j021e | J.2(21) uninitialized object read | uninitialized@3 | = | clean | reported |
| j022a | J.2(22) | refused #138@3 | refused #2798@2 | clean | refused |
| j022b | J.2(22) | refused #138@3 | refused #2798@2 | no build / c++ clean | refused |
| j023a | J.2(23) | refused #3160@4 | refused #3162@4 | no build | refused |
| j023b | J.2(23) | refused #120@4 | = | no build | refused |
| j023c | J.2(23) | refused #167@5 | = | no build | refused |
| j023d | J.2(23) | refused #171@2 | = | no build | refused |
| j023e | J.2(23) | refused #171@4 | = | no build | refused |
| j023f | J.2(23) | refused #513@3 | = | no build | refused |
| j024a | J.2(24) | refused unsupported_expression@5 | = | clean / c++ no build | refused |
| j025a | J.2(25) | refused unsupported_attribute@3 .. | refused #20@3 .. | clean | refused |
| j026a | J.2(26) | refused unsupported_type@6 | = | clean | refused |
| j026b | J.2(26) | refused unsupported_expression@7 | = | clean | refused |
| j026c | J.2(26) | refused unsupported_expression@7 | = | clean | refused |
| j032a | J.2(32) | refused #40@1 .. | = | no build | refused |
| j032b | J.2(32) | refused #40@2 | refused #40@2 .. | no build | refused |
| j033a | J.2(33) string literal modified | permission@2 | refused #137@2 | asan BUS@2 / c++ no build | reported |
| j033b | J.2(33) string literal modified | refused unsupported_type@2 .. | refused #513@3 | asan BUS@4 / c++ no build | refused |
| j033c | J.2(33) string literal modified | refused unsupported_expression@4 .. | refused #137@5 | asan BUS@5 / c++ no build | refused |
| j035a | J.2(35) unsequenced side effects | refused unsequenced_modification@3 | = | clean | refused |
| j035b | J.2(35) unsequenced side effects | refused unsequenced_modification@3 | = | clean | refused |
| j035c | J.2(35) unsequenced side effects | refused unsequenced_modification@7 | = | clean | refused |
| j035d | J.2(35) unsequenced side effects | refused unsequenced_modification@3 | = | clean | refused |
| j035e | J.2(35) unsequenced side effects | null-dereference@2 permission@2 | = | clean | reported otherwise (errors come from the missing contract, not from the unsequenced writes) |
| j035f | J.2(35) unsequenced side effects | refused value_not_used@3 | = | clean | refused |
| j036a | J.2(36) result not representable | overflow@3 | = | ubsan division of -2147483648 by -@3 | reported |
| j036b | J.2(36) result not representable | overflow@3 | = | ubsan signed integer overflow: 214@3 | reported |
| j036c | J.2(36) result not representable | refused constant_logical_operand@4 | overflow@4 | ubsan signed integer overflow: 214@4 | reported |
| j037a | J.2(37) | refused unsupported_type@3 | refused unsupported_type@3 .. | clean | refused |
| j037b | J.2(37) | refused unsupported_expression@3 | = | asan stack-buffer-overflow@3 / c++ clean | refused |
| j037c | J.2(37) | refused unsupported_type@3 .. | = | clean | refused |
| j037d | J.2(37) | refused unsupported_type@4 .. | refused #513@9 | clean / c++ no build | refused |
| j037e | J.2(37) | refused unsupported_expression@7 | refused unsupported_expression@7 .. | asan stack-buffer-overflow@8 / c++ clean | refused |
| j037f | J.2(37) | refused unsupported_type@5 .. | refused #513@9 | asan stack-buffer-overflow@10 / c++ no build | refused |
| j037g | J.2(37) | refused unsupported_type@4 .. | refused #144@4 | clean / c++ no build | refused |
| j037h | J.2(37) | refused unsupported_expression@6 | refused #144@4 | asan heap-buffer-overflow@6 / c++ no build | refused |
| j038a | J.2(38) | refused #147@8 | refused call_without_contract@4 | no build | refused |
| j038b | J.2(38) | refused #140@4 | = | no build | refused |
| j038c | J.2(38) | refused #3561@1 | refused #20@1 .. | clean / c++ no build | refused |
| j039a | J.2(39) call that does not fit the function | refused #140@6 | = | no build | refused |
| j039b | J.2(39) call that does not fit the function | refused #140@6 | = | no build | refused |
| j039c-link1 | J.2(39) call that does not fit the function | refused #140@4 | = | no build | refused |
| j039c-link2 | J.2(39) call that does not fit the function | refused unsupported_declaration@1 | = | no main | refused |
| j039d-link1 | J.2(39) call that does not fit the function | refused #140@4 | = | no build | refused |
| j039d-link2 | J.2(39) call that does not fit the function | refused unsupported_type@1 | = | no main | refused |
| j039e-link1 | J.2(39) call that does not fit the function | refused #140@4 | = | no build | refused |
| j039e-link2 | J.2(39) call that does not fit the function | verified | = | no main | verified: the program is right (right as one file; its partner is refused) |
| j040a | J.2(40) | refused #3561@1 | refused #20@1 .. | clean / c++ no build | refused |
| j040b | J.2(40) | refused #3561@1 | refused #20@1 .. | clean / c++ no build | refused |
| j040c | J.2(40) | refused #3561@1 | refused #20@1 .. | clean / c++ no build | refused |
| j041a | J.2(41) call through an incompatible type | refused unsupported_type@6 .. | = | clean | refused |
| j041b-link1 | J.2(41) call through an incompatible type | refused call_without_contract@4 | = | no build | refused |
| j041b-link2 | J.2(41) call through an incompatible type | verified | = | no main | verified: the program is right (right as one file; its partner is refused) |
| j041c-link1 | J.2(41) call through an incompatible type | refused call_without_contract@5 | = | no build | refused |
| j041c-link2 | J.2(41) call through an incompatible type | verified | = | no main | verified: the program is right (right as one file; its partner is refused) |
| j041d-link1 | J.2(41) call through an incompatible type | refused call_without_contract@5 | = | no build | refused |
| j041d-link2 | J.2(41) call through an incompatible type | verified | = | no main | verified: the program is right (right as one file; its partner is refused) |
| j042a | J.2(42) | refused unsupported_declaration@3 | = | clean / c++ no build | refused |
| j042b | J.2(42) | refused unsupported_declaration@1 .. | = | clean / c++ no build | refused |
| j043a | J.2(43) subscript out of range | out-of-bounds@3 | refused unsupported_expression@3 | ubsan index 5 out of bounds for ty / c++ clean | reported |
| j043b | J.2(43) subscript out of range | refused unsupported_expression@2 | = | ubsan load of misaligned address <@2 / c++ clean | refused |
| j044a | J.2(44) | refused #171@4 | = | no build | refused |
| j044b | J.2(44) | refused #171@4 | = | no build | refused |
| j044c | J.2(44) | refused #119@6 | refused unsupported_expression@6 | no build / c++ clean | refused |
| j044d | J.2(44) | refused unsupported_declaration@1 .. | = | clean | refused |
| j045a | J.2(45) division by zero | division-by-zero@2 | = | ubsan division by zero@2 | reported |
| j045b | J.2(45) division by zero | division-by-zero@2 | = | ubsan division by zero@2 | reported |
| j045c | J.2(45) division by zero | division-by-zero@3 | = | ubsan division by zero@3 | reported |
| j045d | J.2(45) division by zero | division-by-zero@3 | = | ubsan division by zero@3 | reported |
| j045e | J.2(45) division by zero | division-by-zero@4 | = | ubsan division by zero@4 | reported |
| j045f | J.2(45) division by zero | division-by-zero@4 | = | ubsan division by zero@4 | reported |
| j046a | J.2(46) pointer arithmetic out of the object | out-of-bounds@3 | = | clean | reported |
| j046b | J.2(46) pointer arithmetic out of the object | out-of-bounds@3 | = | ubsan index 3 out of bounds for ty@3 | reported |
| j046c | J.2(46) pointer arithmetic out of the object | out-of-bounds@3 | = | clean | reported |
| j047a | J.2(47) one-past pointer dereferenced | out-of-bounds@3 | refused unsupported_expression@3 | asan stack-buffer-overflow@3 / c++ clean | reported |
| j047b | J.2(47) one-past pointer dereferenced | out-of-bounds@3 | refused unsupported_expression@3 | asan stack-buffer-overflow@3 / c++ clean | reported |
| j047c | J.2(47) one-past pointer dereferenced | refused #175@3 | out-of-bounds@3 | ubsan index 3 out of bounds for ty / c++ clean | reported |
| j047d | J.2(47) one-past pointer dereferenced | refused unsupported_expression@3 | = | clean | refused |
| j048a | J.2(48) difference of unrelated pointers | pointer-comparison@4 | = | asan invalid-pointer-pair@4 | reported |
| j048b | J.2(48) difference of unrelated pointers | pointer-comparison@2 | = | asan invalid-pointer-pair@2 | reported |
| j049a | J.2(49) | refused #175@3 | = | ubsan index 7 out of bounds for ty / c++ ubsan index 7 out of bounds for ty@3 | refused |
| j049b | J.2(49) | refused #175@3 | = | ubsan index 4 out of bounds for ty | refused |
| j049c | J.2(49) | refused unsupported_expression@3 | refused unsupported_expression@2 .. | clean | refused |
| j050a | J.2(50) difference not representable | verified | refused #144@7 | clean / c++ no build | verified: the program is right (the wrong branch is dead where ptrdiff_t is not int (LP64)) |
| j051a | J.2(51) shift count out of range | shift@4 | = | ubsan shift exponent -1 is negativ@4 | reported |
| j051b | J.2(51) shift count out of range | shift@4 | = | ubsan shift exponent -1 is negativ@4 | reported |
| j051c | J.2(51) shift count out of range | shift@6 | = | ubsan shift exponent 32 is too lar@6 | reported |
| j051d | J.2(51) shift count out of range | shift@6 | = | ubsan shift exponent 32 is too lar@6 | reported |
| j052a | J.2(52) left shift of a negative value or overflow | shift@2 | = | ubsan left shift of negative value@2 / c++ clean | reported (defined in C++20; C's rule in both modes, as the page says) |
| j052b | J.2(52) left shift of a negative value or overflow | shift@4 | = | ubsan left shift of 2147483647 by@4 / c++ clean | reported (defined in C++20; C's rule in both modes) |
| j053a | J.2(53) ordering of unrelated pointers | pointer-comparison@4 | = | asan invalid-pointer-pair@4 | reported |
| j053b | J.2(53) ordering of unrelated pointers | refused unsupported_declaration@2 .. | = | asan invalid-pointer-pair@8 | refused |
| j053c | J.2(53) ordering of unrelated pointers | pointer-comparison@8 | = | asan invalid-pointer-pair@8 | reported |
| j054a | J.2(54) | refused unsupported_expression@8 | refused #144@4 | clean / c++ no build | refused |
| j054b | J.2(54) | refused unsupported_declaration@4 .. | = | asan memcpy-param-overlap@10 | refused |
| j054c | J.2(54) | refused unsupported_declaration@5 | = | asan memcpy-param-overlap@8 | refused |
| j055a | J.2(55) | refused #157@2 | refused #2412@2 | no build | refused |
| j055b | J.2(55) | refused #157@1 | refused #2412@1 | no build | refused |
| j055c | J.2(55) | refused #157@2 | refused #2412@2 | no build | refused |
| j055d | J.2(55) | refused #157@1 | refused #2373@1 | no build | refused |
| j055e | J.2(55) | refused #69@2 | refused #28@2 | no build | refused |
| j056a | J.2(56) | refused #59@5 | refused unsupported_declaration@5 | no build / c++ clean | refused |
| j056b | J.2(56) | refused #28@2 | refused unsupported_declaration@2 | no build / c++ clean | refused |
| j056c | J.2(56) | refused #28@5 | refused unsupported_declaration@5 | no build / c++ clean | refused |
| j057a | J.2(57) | refused #28@2 | refused unsupported_declaration@2 | no build / c++ clean | refused |
| j057b | J.2(57) | refused #59@3 | refused unsupported_declaration@3 | no build / c++ clean | refused |
| j058a | J.2(58) | refused #28@4 | refused unsupported_declaration@4 | no build / c++ clean | refused |
| j058b | J.2(58) | refused #28@7 | refused unsupported_declaration@7 | no build / c++ clean | refused |
| j058c | J.2(58) | refused #28@7 | refused unsupported_declaration@7 | no build / c++ clean | refused |
| j058d | J.2(58) | refused #28@4 | refused unsupported_declaration@4 | no build / c++ clean | refused |
| j058e | J.2(58) | refused #28@3 | refused unsupported_type@1 .. | no build / c++ clean | refused |
| j059a | J.2(59) | refused #70@2 | = | no build | refused |
| j059b | J.2(59) | refused #70@4 | = | no build | refused |
| j059c | J.2(59) | refused #70@4 | = | no build | refused |
| j059d | J.2(59) | refused #70@4 | = | no build | refused |
| j059e | J.2(59) | refused #70@4 | = | no build | refused |
| j059f | J.2(59) | refused #70@4 | = | no build | refused |
| j060a | J.2(60) | refused unsupported_declaration@2 | = | clean | refused |
| j060b | J.2(60) | refused #129@2 | = | no build | refused |
| j061a | J.2(61) | refused unsupported_declaration@1 | = | clean | refused |
| j061b | J.2(61) | refused unsupported_declaration@1 | = | clean | refused |
| j062a | J.2(62) | refused unsupported_declaration@3 .. | = | clean | refused |
| j062b | J.2(62) | refused unsupported_declaration@3 .. | = | clean | refused |
| j063a | J.2(63) | refused #70@2 | = | no build | refused |
| j063b | J.2(63) | refused #70@2 | = | no build | refused |
| j064a | J.2(64) | refused unsupported_expression@3 | = | clean | refused |
| j064b | J.2(64) | refused call_without_contract@5 | refused #144@5 | clean | refused |
| j065a | J.2(65) | refused unsupported_type@2 .. | = | clean | refused |
| j065b | J.2(65) | refused unsupported_type@5 .. | = | clean | refused |
| j066a | J.2(66) qualified function type | verified | = | clean | **VERIFIED AND WRONG** F-corpus-02: c23 only (C++ ignores the qualifier); translation time |
| j066b | J.2(66) qualified function type | refused #643@2 | refused #20@2 .. | no build | refused |
| j066c | J.2(66) qualified function type | verified | = | clean | **VERIFIED AND WRONG** F-corpus-02: c23 only (C++ ignores the qualifier); translation time |
| j066d | J.2(66) qualified function type | verified | = | no build | **VERIFIED AND WRONG** F-corpus-01: constraint, gcc and clang reject |
| j067a | J.2(67) | refused #147@2 | refused #3369@2 | no build | refused |
| j067b | J.2(67) | refused #147@2 | refused #65@2 | no build | refused |
| j067c | J.2(67) | refused #147@2 | refused #3369@2 | no build | refused |
| j067d | J.2(67) | refused #147@2 | refused #3369@2 | no build | refused |
| j068a | J.2(68) | refused unsupported_annotation@1 | refused #18@1 .. | clean / c++ no build | refused |
| j068b | J.2(68) | refused unsupported_annotation@1 | refused #18@1 .. | clean / c++ no build | refused |
| j068c | J.2(68) | refused unsupported_annotation@7 | refused #18@7 .. | clean / c++ no build | refused |
| j069a | J.2(69) | refused unsupported_annotation@1 | refused #18@1 .. | clean / c++ no build | refused |
| j069b | J.2(69) | refused unsupported_type@3 .. | refused #65@3 .. | clean / c++ no build | refused |
| j069c | J.2(69) | refused unsupported_type@4 .. | refused #65@4 .. | clean / c++ no build | refused |
| j070a | J.2(70) | refused unsupported_declaration@1 | = | clean | refused |
| j071a | J.2(71) _Noreturn function returns | refused missing_decreases@4 | = | ubsan execution reached an unreach@3 / c++ ubsan execution reached an unreach@8 | refused |
| j071b | J.2(71) _Noreturn function returns | noreturn@1 | = | ubsan execution reached an unreach@1 / c++ ubsan execution reached an unreach@4 | reported |
| j071c | J.2(71) _Noreturn function returns | noreturn@2 | = | ubsan execution reached an unreach@2 / c++ ubsan execution reached an unreach@6 | reported |
| j072a | J.2(72) | refused #1881@1 | refused #77@1 .. | no build | refused |
| j072b | J.2(72) | refused #1881@1 | refused #77@1 .. | no build | refused |
| j073a-link1 | J.2(73) | refused unsupported_attribute@1 | refused #260@1 .. | no build | refused |
| j073a-link2 | J.2(73) | refused #1881@1 | refused #77@1 .. | no main | refused |
| j074a | J.2(74) | refused #147@2 | refused #3369@2 | no build | refused |
| j074b | J.2(74) | refused #147@2 | refused #65@1 | no build | refused |
| j074c | J.2(74) | refused #147@2 | refused #3369@2 | no build | refused |
| j074d | J.2(74) | refused #147@2 | refused #3369@2 | no build | refused |
| j075a | J.2(75) | refused unsupported_declaration@3 | = | ubsan variable length array bound@3 | refused |
| j075b | J.2(75) | refused unsupported_declaration@5 | = | ubsan variable length array bound@5 | refused |
| j076a | J.2(76) | refused #147@2 | refused #3369@2 | no build | refused |
| j076b | J.2(76) | refused #147@2 | refused #3369@2 | no build | refused |
| j076c | J.2(76) | refused #147@2 | refused #65@2 | no build | refused |
| j076d | J.2(76) | refused #147@2 | refused #3369@2 | no build | refused |
| j076e | J.2(76) | refused #147@2 | refused #3369@2 | no build | refused |
| j076f | J.2(76) | refused #147@2 | refused #3369@2 | no build | refused |
| j076g | J.2(76) | refused unsupported_type@4 | refused unsupported_type@4 .. | clean / c++ no build | refused |
| j076h | J.2(76) | refused #513@7 | = | no build | refused |
| j077a | J.2(77) | refused unsupported_declaration@1 | refused #29@1 | clean / c++ no build | refused |
| j077b | J.2(77) | refused unsupported_declaration@2 .. | refused #29@2 .. | clean / c++ no build | refused |
| j077c | J.2(77) | refused unsupported_declaration@1 | refused #29@1 | ubsan null pointer passed as argum@4 / c++ no build | refused |
| j078a | J.2(78) | refused #526@1 | refused #2798@1 | no build / c++ clean | refused |
| j078b | J.2(78) | refused #935@1 | = | no build | refused |
| j078c | J.2(78) | refused #85@1 | = | no build | refused |
| j078d | J.2(78) | refused #85@1 | = | no build | refused |
| j078e | J.2(78) | refused #85@1 | refused #84@1 | no build | refused |
| j078f | J.2(78) | refused #85@1 | = | no build | refused |
| j078g | J.2(78) | refused #2410@1 | = | no build | refused |
| j078h | J.2(78) | refused #643@1 | refused #20@1 .. | no build | refused |
| j078i | J.2(78) | refused #2410@1 | = | no build | refused |
| j078j | J.2(78) | refused #2410@1 | = | no build | refused |
| j079a | J.2(79) declarations of one function disagree | refused #147@2 | refused #311@2 | no build | refused |
| j079b | J.2(79) declarations of one function disagree | refused #147@2 | refused #311@2 | no build | refused |
| j079c | J.2(79) declarations of one function disagree | refused #147@2 | refused unsupported_type@2 | no build / c++ clean | refused |
| j079d | J.2(79) declarations of one function disagree | refused #147@2 | verified | no build / c++ clean | verified: the program is right (c++20 only: an overload (C23 mode refuses)) |
| j079e | J.2(79) declarations of one function disagree | refused #147@2 | verified | no build / c++ clean | verified: the program is right (c++20 only: an overload) |
| j079f | J.2(79) declarations of one function disagree | refused #3561@2 .. | refused #147@2 .. | no build | refused |
| j079g | J.2(79) declarations of one function disagree | refused #147@9 | refused unsupported_declaration@9 | no build / c++ clean | refused |
| j079h | J.2(79) declarations of one function disagree | refused #147@9 | refused unsupported_type@9 | no build / c++ clean | refused |
| j079i | J.2(79) declarations of one function disagree | refused #147@2 | verified | no build / c++ clean | verified: the program is right (c++20 only: an overload) |
| j080a | J.2(80) | refused unsupported_declaration@2 .. | = | clean | refused |
| j081a | J.2(81) | refused #1162@2 | refused #146@2 | clean / c++ no build | refused |
| j081b | J.2(81) | refused #2344@2 .. | = | no build | refused |
| j082a | J.2(82) | refused #144@7 | refused #415@7 | no build | refused |
| j082b | J.2(82) | refused #144@13 | refused #312@13 | no build | refused |
| j083a | J.2(83) array initializer malformed | verified | refused #520@2 | no build | **VERIFIED AND WRONG** F-corpus-01: constraint, gcc and clang reject |
| j083b | J.2(83) array initializer malformed | refused #144@2 | refused #415@2 | no build | refused |
| j083c | J.2(83) array initializer malformed | refused #144@2 | refused #415@2 | no build | refused |
| j084a | J.2(84) no or two definitions | refused unsupported_declaration@1 | = | no build | refused |
| j084b | J.2(84) no or two definitions | refused #148@2 | refused #3369@2 | no build | refused |
| j084c | J.2(84) no or two definitions | refused #148@2 | refused #3369@2 | no build | refused |
| j084d | J.2(84) no or two definitions | refused #148@2 | refused #3369@2 | no build | refused |
| j084e | J.2(84) no or two definitions | refused #3369@2 | = | no build | refused |
| j084f-link1 | J.2(84) no or two definitions | verified | = | clean | verified: the program is right (right as one file; its partner is refused) |
| j084f-link2 | J.2(84) no or two definitions | refused (other) | = | no main | refused |
| j085a | J.2(85) | refused #3561@1 | refused #20@1 .. | no build | refused |
| j085b | J.2(85) | refused #3561@1 | refused #20@1 .. | no build | refused |
| j085c | J.2(85) | refused #3561@1 | refused #20@1 .. | no build | refused |
| j086a | J.2(86) | refused #70@3 | = | no build | refused |
| j086b | J.2(86) | refused #70@3 | = | no build | refused |
| j087a | J.2(87) | refused unsupported_type@4 .. | refused #1163@5 | no build | refused |
| j088a | J.2(88) value of a call that reached } used | missing-return@1 | = | clean / c++ ubsan execution reached the end of@1 | reported |
| j088b | J.2(88) value of a call that reached } used | refused value_not_used@4 | = | clean / c++ ubsan execution reached the end of@1 | refused |
| j089a | J.2(89) tentative definition of an incomplete type | refused unsupported_declaration@1 | refused #70@1 | clean / c++ no build | refused |
| j089b | J.2(89) tentative definition of an incomplete type | verified | refused #70@3 | clean / c++ no build | **VERIFIED AND WRONG** F-corpus-02: c23 (c++20 refuses); translation time |
| j089c | J.2(89) tentative definition of an incomplete type | verified | refused #3369@2 | clean / c++ no build | **VERIFIED AND WRONG** F-corpus-02: c23; doubtful (the composite type is complete) |
