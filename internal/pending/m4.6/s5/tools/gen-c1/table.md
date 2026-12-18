| file (N/ = negative/) | modes | expect | 0075 | rule pinned | U |
|---|---|---|---|---|---|
| lit_adjacent_concat.c | both | verified | items 8 and 10 | adjacent literals are one literal after translation phase 6: "ab" "cd" is the bytes of "abcd" (EDG's ck_string holds the concatena |  |
| lit_annotation_subscript.c | both | verified | item 9 | a literal named in an annotation (item 9: a function whose body or annotations name a read-only block holds its read atom): ensure | U |
| lit_assert_beside.c | both | verified | items 8 and 10 | an assert and a static_assert (with a message) beside a literal value: the assert's expansion (record 0015) and the static_assert  |  |
| lit_bytes_embedded_zero.c | both | verified | items 8 and 10 | an embedded zero ("ab\0cd", 5 bytes and a terminator): subscripts see every byte, a string argument measures to the first zero (2) |  |
| lit_bytes_escapes.c | both | verified | items 8 and 10 | the escape forms read back exactly: \n \t \\ \" \' \a \b \f \r \v, a hex escape, an octal escape, \0 alone (one byte, length 0), t |  |
| lit_bytes_high.c | both | verified | items 8 and 10 | a byte >= 128 of a literal read back through plain char: EDG holds the bytes unsigned, the cell is signed, so \xff reads -1 and \x |  |
| lit_chain_three.c | both | verified | items 8, 9 and 10 | a literal three calls deep (S61 (b) s61_b_chain): main calls f, f calls g, only g names the literal; f and main hold its implicit  |  |
| lit_cpp_auto.cpp | c++20 | verified | items 8 and 10 | C++: auto deduces const char * from a literal (a pointer local to a character type); the read and the length as in C |  |
| lit_empty.c | both | verified | items 8 and 10 | the empty literal: one byte (the terminator), length 0, read at index 0 |  |
| lit_equal_literals.c | both | verified | item 8 | two literals of equal bytes: the contents are known and equal through either pointer; nothing is claimed about their addresses |  |
| lit_libc_memcpy_from_literal.c | both | verified | items 8, 10 and 12 | a literal as the source of memcpy (a read range of its extent, 4 cells with the terminator) into a local array: the copied bytes a | U |
| lit_libc_strcmp.c | both | verified | items 6 (i), 10 and 14 | strcmp called from a function that takes two string parameters (the shape that keeps the run short: question 617), with two litera |  |
| lit_libc_strlen.c | both | verified | items 6 (i), 10 and 14 | vlibc's strlen with a literal argument: the trusted contract's atom is supplied from the literal (13) |  |
| lit_long_16.c | both | verified | items 8 and 18 (S61 (b)'s measured limit) | a 16-byte literal through main -> f -> g (S61 (b) s61_b_scale16: about 4 s on the workstation, one value row per byte, no limit):  |  |
| lit_long_256.c | both | verified | items 8 and 18 (S61 (b)'s measured limit) | a 256-byte literal through main -> f -> g (S61 (b) s61_b_scale256: about 17 s on the workstation, one value row per byte, no limit |  |
| lit_long_64.c | both | verified | items 8 and 18 (S61 (b)'s measured limit) | a 64-byte literal through main -> f -> g (S61 (b) s61_b_scale64: about 5 s on the workstation, one value row per byte, no limit):  |  |
| lit_no_main.c | both | verified | items 8 and 9 | a unit without main (a library file): functions that name literals hold their atoms from their own requires, a function nobody cal |  |
| lit_nonvalue_only.c | both | verified | item 8 | a unit whose only literals are at non-value sites (an assert's expansion, a static_assert message, an attribute's argument): no li |  |
| lit_null_compare.c | both | verified | items 8 and 10 | a pointer local holding a literal compared with a null constant: a literal is an object, so it is not null (the block's facts). UN | U |
| lit_overlap.c | both | verified | items 8 and 9 | "abc" beside "bc" (S61 (b) s61_b_overlap): the two blocks may overlap in a real program, program_start hands write / 3 of each cel |  |
| lit_ptr_local_assign.c | both | verified | items 8 and 10 | a pointer local assigned a literal (declared first, assigned later; reassigned; assigned on one branch): each read sees the bytes  |  |
| lit_ptr_local_init.c | both | verified | items 8 and 10 | a pointer local to a character type initialized from a literal, then read at constant indices (the bytes are known to the holder:  |  |
| lit_ptr_local_offset.c | both | verified | items 8 and 10 | a pointer local initialized from a pointer into a literal at a constant offset (&"abc"[1]): reads are relative to the offset. UNCE | U |
| lit_ptr_local_strlen.c | both | verified | items 6 (iv) and 10 | a pointer local initialized from a literal and never assigned (item 6 (iv): its root's rule at the local's offset) as a string arg |  |
| lit_reads_range_arg.c | both | verified | items 8 and 10 | a literal as the argument of a read range (cerastes_reads_range(p, n)): the literal's extent is its bytes and the terminator, so n |  |
| lit_recursion.c | both | verified | item 9 | a recursive function that reads a literal at each depth: the call edge is a cycle; the atom is carried through the recursive call  |  |
| lit_returned_unread.c | both | verified | item 10 | a function that returns a literal: the result is a constant Ref whose holder knows nothing more (item 10); returning it and discar | U |
| lit_shared_callers.c | both | verified | item 9 | two functions that name the same literal, called one after the other and in one expression: each call gives its share back, so the |  |
| lit_string_param_chain.c | both | verified | items 6 (i) and (ii), 8 and 9 | a literal handed down through two string parameters: main passes "hello" to outer, which passes its own parameter to inner (item 6 |  |
| lit_strlen_arg.c | both | verified | items 6 (i), 8 and 10 | a string literal as the argument of a string parameter (the interim pin str_reject_arg_literal.c, retired with C1, owner answer 63 |  |
| lit_strlen_arg_offset.c | both | verified | items 6 (i), 8 and 10 | a pointer into a literal at a constant offset as a string argument (the interim pin str_reject_arg_literal_offset.c, retired with  | U |
| lit_subscript_const.c | both | verified | items 8 and 10 | a literal subscripted at constant indices ("abc"[1]; the front end folds no subscript of a literal, P93 (a)): the bytes and the te |  |
| lit_subscript_loop.c | both | verified | items 8 and 10 | a loop that measures a literal: while ("Hello, world!"[n] != 0) n++; the invariant n <= 13 gives the bound row at the loop conditi |  |
| lit_subscript_var.c | both | verified | items 8 and 10 | a literal subscripted at a variable index under the bound row 0 <= i < 14 (S61 (b) s61_b_index): "Hello, world!"[i] for i < 13 is  |  |
| N/lit_adjacent_concat_wrong.c | both | postcondition @ L24 | items 8 and 10 | the length of "ab" "cd" is claimed to be 2 (the first piece) |  |
| N/lit_annotation_subscript_wrong.c | both | postcondition @ L11 | item 9 | ensures r == "abc"[1] with the body returning 99 |  |
| N/lit_assert_beside_wrong.c | both | postcondition @ L26 | items 8 and 10 | the same unit: the literal's length is claimed to be 6 beside the assert |  |
| N/lit_bytes_embedded_zero_wrong.c | both | postcondition @ L24 | items 8 and 10 | the length of "ab\0cd" as a string is claimed to be 5 (the number of bytes before the terminator): the string stops at the embedde |  |
| N/lit_bytes_escapes_wrong.c | both | postcondition @ L12 | items 8 and 10 | \n is claimed to read back as 13 (carriage return) |  |
| N/lit_bytes_high_other_reading.c | both | postcondition @ L12 | items 8 and 10 | the other reading of a byte >= 128: \xff read through plain char is claimed to be 255 (the unsigned reading) |  |
| N/lit_bytes_high_vacuity.c | both | check @ L12 | items 8 and 9 (S61 (b) s61_b_highbyte_vacuity_fail) | vacuity of the high-byte literal's rows: CERASTES_CHECK(false) after the reads fails |  |
| N/lit_chain_three_vacuity.c | both | check @ L22 | items 8 and 9 | vacuity of the chain's rows (s61_b_chain_vacuity_fail): CERASTES_CHECK(false) at the end of main must fail with the literal's atom |  |
| N/lit_chain_three_wrong_byte.c | both | postcondition @ L17 | items 8, 9 and 10 | f's postcondition claims the byte g reads is 102 ('f') where the literal holds 101 ('e'): the claim fails at f's return |  |
| N/lit_chain_three_wrong_len.c | both | check @ L24 | items 8, 9 and 10 | g checks that the literal's length is 12 (s61_b_chain_wronglen_fail) |  |
| N/lit_cpp_auto_wrong.cpp | c++20 | postcondition @ L25 | items 8 and 10 | C++: the length of an auto pointer to "abc" is claimed to be 4 |  |
| N/lit_empty_past.c | both | out-of-bounds @ L12; permission @ L12 | items 8 and 10 | the empty literal has one cell: index i <= 1 may name the cell after it (bound row, and the read permission at the same line; UNCE | U |
| N/lit_equal_addr_eq.c | both | check @ L12 | item 8 | two literals of equal bytes may or may not share storage (C23 6.4.5): CERASTES_CHECK(p == q) fails. DESIGN QUESTION to the orchest |  |
| N/lit_equal_addr_ne.c | both | check @ L12 | item 8 | two literals of equal bytes may share storage: CERASTES_CHECK(p != q) fails |  |
| N/lit_libc_memcpy_from_literal_wrong.c | both | postcondition @ L14 | items 8, 10 and 12 | the second byte copied from "abc" is claimed to be 99 |  |
| N/lit_libc_strcmp_equal_lengths.c | both | postcondition @ L19 | items 6 (i), 10 and 14 | two literals of the same length: the contract only says r != 0 // lengths equal, which holds for equal lengths with r == 0, so r ! |  |
| N/lit_libc_strlen_wrong.c | both | postcondition @ L12 | items 6 (i), 10 and 14 | strlen("Hello, world!") is claimed to be 12 |  |
| N/lit_long_16_wrong.c | both | postcondition @ L27 | items 8 and 18 | the last byte of the 16-byte literal is claimed to be 113 where it is 112 |  |
| N/lit_long_256_wrong.c | both | postcondition @ L27 | items 8 and 18 | the last byte of the 256-byte literal is claimed to be 119 where it is 118 |  |
| N/lit_long_64_wrong.c | both | postcondition @ L27 | items 8 and 18 | the last byte of the 64-byte literal is claimed to be 109 where it is 108 |  |
| N/lit_long_64_zero_wrong.c | both | postcondition @ L24 | items 8 and 10 (S61 (b) s61_b_scale64_zero_fail) | a 64-byte literal with a zero at byte 40: as a string it is 40 long, and 64 is claimed (the string stops at the embedded zero) |  |
| N/lit_no_main_wrong.c | both | postcondition @ L24 | items 8 and 9 | the same unit without main with a wrong length |  |
| N/lit_nonvalue_only_wrong.c | both | postcondition @ L18 | item 8 | the same unit with a wrong postcondition (a check of the program's own claim, so the missing block is not a vacuous pass) |  |
| N/lit_null_compare_wrong.c | both | postcondition @ L12 | items 8 and 10 | the pointer to a literal is claimed to be null |  |
| N/lit_overlap_eq.c | both | check @ L12 | item 8 | p = "abc", q = "bc": CERASTES_CHECK(p + 1 == q) fails (s61_b_overlap_eq_fail) |  |
| N/lit_overlap_ne.c | both | check @ L12 | item 8 | p = "abc", q = "bc": CERASTES_CHECK(p + 1 != q) fails (s61_b_overlap_ne_fail) |  |
| N/lit_overlap_vacuity.c | both | check @ L14 | items 8 and 9 | vacuity of the shares under an overlap (s61_b_overlap_vacuity_fail): CERASTES_CHECK(false) after the two reads fails |  |
| N/lit_owns_range_arg.c | c23 | permission @ L18 | items 8 and 9 | a literal as the argument of an owned range (cerastes_owns_range): the program holds only write / (L + 1) of each literal cell, so |  |
| N/lit_ptr_local_assign_branch_wrong.c | both | postcondition @ L15 | items 8 and 10 | a pointer assigned on one branch only: the first byte is claimed to be 99 whatever the flag says |  |
| N/lit_ptr_local_assign_stale.c | both | postcondition @ L13 | items 8 and 10 | a pointer local reassigned from "abc" to "xyz": the first byte read afterwards is claimed to be the old literal's (97) |  |
| N/lit_ptr_local_init_past.c | both | out-of-bounds @ L12; permission @ L12 | items 8, 9 and 10 | p[4] of a pointer to "abc" reads past the terminator: the bound row and the read permission each fail at the read (two real cases  | U |
| N/lit_ptr_local_init_wrong.c | both | postcondition @ L12 | items 8 and 10 | the second byte of "abc" read through a pointer local is claimed to be 99 |  |
| N/lit_ptr_local_offset_wrong.c | both | postcondition @ L12 | items 8 and 10 | p = &"abc"[1]: p[0] is claimed to be 97 (the first byte of the whole literal) |  |
| N/lit_ptr_local_strlen_wrong.c | both | check @ L25 | items 6 (iv) and 10 | the length of a pointer local holding "hello" is claimed to be 6 |  |
| N/lit_reads_range_arg_past.c | both | permission @ L17 | items 8 and 10 | a read range of 5 over "abc" (4 cells with the terminator): the caller holds no share of the fifth cell, so the call needs a permi |  |
| N/lit_reads_range_arg_wrong.c | both | postcondition @ L18 | items 8 and 10 | the result of first_last("abc", 3) is claimed to be 97 + 98 |  |
| N/lit_recursion_wrong.c | both | postcondition @ L17 | item 9 | the recursion over "aba" claims r == 0 for every i (the count of 'a' from index 0 is 2) |  |
| N/lit_reject_cast_away_const.c | both | rej cerastes-unsupported_expression @ L11 | items 8 and 10 (0040 item 2) | a literal read through a pointer local, converted to a pointer to non-const and written: a conversion that drops a qualifier is re | U |
| N/lit_reject_cast_unsigned.c | both | rej cerastes-unsupported_expression @ L10 | item 10 | a literal converted to a pointer to unsigned char: a pointer conversion to another character type is not item 10's pointer local t | U |
| N/lit_reject_func_arg.c | both | rej cerastes-unsupported_expression @ L23 | items 8 and 10 (M8: __func__ read as a value) | __func__ as a string argument: an implicit static const char array local with no written initializer (as char_reject_func_value.c) | U |
| N/lit_reject_lemma.c | both | rej cerastes-unsupported_expression @ L9 | item 9 (M8) | a lemma that names a literal in its contract: refused (M8) | U |
| N/lit_reject_macro_date_local.c | both | rej cerastes-unsupported_expression @ L10 | items 8 and 10 (Audit A's B1) | __DATE__ as the initializer of a pointer local | U |
| N/lit_reject_macro_file_arg.c | both | rej cerastes-string @ L23 | items 8 and 10 (P93 (a), Audit A's B1) | __FILE__ as a string argument: the bytes are the path the compiler was given, a fact about the compiler run and not about the prog |  |
| N/lit_reject_macro_file_subscript.c | both | rej cerastes-unsupported_expression @ L10 | items 8 and 10 (Audit A's B1) | __FILE__ subscripted | U |
| N/lit_reject_macro_user_arg.c | both | rej cerastes-string @ L24 | items 8 and 10 (Audit A's B1; the encoder design decides user macros) | a user macro that expands to a literal, as a string argument: strlen(MSG). EDG's IL cannot tell it from a written literal at the v | U |
| N/lit_reject_pointer_array.c | both | rej cerastes-unsupported_expression @ L10 | item 10 (M8: an element of an array of pointers) | an array of pointers initialized from literals: refused (M8). UNCERTAIN: tag and line | U |
| N/lit_reject_predicate.c | both | rej cerastes-predicate @ L8 | item 9 (M8) | a predicate whose body names a literal: refused (M8); the predicate reader's own tag | U |
| N/lit_reject_pure.c | both | rej cerastes-unsupported_expression @ L10 | item 9 (M8) | a pure function whose body names a string literal (read because a contract applies it): a literal block needs an implicit atom a p |  |
| N/lit_reject_return_conditional.c | both | rej cerastes-unsupported_expression @ L10 | item 10 | a conditional of two literals as the initializer of a pointer local: item 10 names the literal itself, not an expression that sele | U |
| N/lit_reject_static_local_pointer.c | both | rej cerastes-unsupported_expression @ L10 | item 10 | a static local pointer initialized from a literal: item 10 names a pointer local, and a static local's initializer is a constant o | U |
| N/lit_reject_store_through_pointer.c | both | rej cerastes-unsupported_expression @ L12 | item 10 (M8) | a literal stored through a pointer to a pointer local (a pointer in memory): the literal read back from memory is not readable the | U |
| N/lit_reject_strlen_assigned_ptr.c | both | rej cerastes-string @ L25 | items 6 (iv) and 10 | a pointer local assigned after its initialization is not 'never assigned' (item 6 (iv)): as a string argument it is refused (the s | U |
| N/lit_reject_struct_member.c | both | rej cerastes-unsupported_expression @ L14 | item 10 (M8: a string behind a pointer in memory) | a literal stored in a structure member (a pointer in memory): the literal read back from memory is not readable there; refused (M8 | U |
| N/lit_reject_utf16_local.c | both | rej cerastes-unsupported_expression @ L11 | item 10 (M8: wide and UTF literals) | a UTF-16 string literal as a pointer local's initializer: refused (M8) | U |
| N/lit_reject_wide_local.c | both | rej cerastes-unsupported_expression @ L10 | item 10 (M8: wide and UTF literals) | a wide string literal as a pointer local's initializer: refused (M8), as char_reject_wide_init.c refuses it as an array initialize | U |
| N/lit_returned_read.c | both | permission @ L16 | item 10 | a literal returned by a callee and read in its caller: not readable there (item 10: permission, fail closed; M8). UNCERTAIN: could | U |
| N/lit_shared_callers_wrong.c | both | postcondition @ L25 | item 9 | the same sum claimed to be one short |  |
| N/lit_string_param_chain_wrong.c | both | check @ L38 | items 6 (i) and (ii), 8 and 9 | the length of "hello" + 2 after two calls is claimed to be 5 |  |
| N/lit_strlen_arg_offset_past.c | both | out-of-bounds @ L23 | items 6 (i) and 10 | "abc" + 4 points one past the terminator: no string starts there. UNCERTAIN: item 6 (i) says only "the constant length from there" | U |
| N/lit_strlen_arg_offset_wrong_addr.c | both | postcondition @ L24 | items 6 (i), 8 and 10 | the length of &"abc"[1] (the spelling the positive uses) is claimed to be 3: the postcondition fails |  |
| N/lit_strlen_arg_offset_wrong_len.c | both | postcondition @ L24 | items 6 (i), 8 and 10 | the length of "abc" + 1 is claimed to be 3 (the length of the whole literal): the postcondition fails |  |
| N/lit_strlen_arg_offset_wrong_tail.c | both | check @ L24 | items 6 (i), 8 and 10 | the length of "abc" + 3 is claimed to be 1: the check fails |  |
| N/lit_strlen_arg_vacuity.c | both | check @ L25 | items 8 and 9 (program_start) | vacuity of program_start's literal rows: a main that holds a literal block has CERASTES_CHECK(false) after the call; the rows are  |  |
| N/lit_strlen_arg_wrong_len.c | both | check @ L24 | items 6 (i), 8 and 10 | the length of "Hello, world!" is claimed to be 14 (the terminator counted): the check fails |  |
| N/lit_strlen_arg_wrong_post.c | both | postcondition @ L24 | items 6 (i), 8 and 10 | a contract that claims 12 for "Hello, world!" (one short): the postcondition fails at the return |  |
| N/lit_subscript_const_wrong.c | both | check @ L10 | items 8 and 10 | "abc"[1] is claimed to be 'c' |  |
| N/lit_subscript_loop_past.c | both | out-of-bounds @ L14; permission @ L14 | items 8 and 10 | the invariant n <= 14 lets the loop condition read "Hello, world!"[14]: the bound row fails at the condition (permission may fail  | U |
| N/lit_subscript_var_loose.c | both | postcondition @ L12 | items 8 and 10 | requires i < 14 lets i name the terminator (value 0): ensures r > 0 fails (S61 (b) s61_b_index_loose_fail) |  |
| N/lit_subscript_var_negative.c | both | out-of-bounds @ L12; permission @ L12 | items 8 and 10 | a signed index with no lower bound (requires i < 4 only): a negative index is outside the literal (the bound row's lower half) | U |
| N/lit_subscript_var_past.c | both | out-of-bounds @ L12; permission @ L12 | items 8 and 10 | requires i <= 14 lets i be 14, one past the terminator: the bound row fails at the subscript (and, as for a pointer past a block,  | U |
| N/lit_write_after_read_c.c | c23 | permission @ L13 | item 8 | the literal is read first (a share is held) and then written: the write still needs full permission |  |
| N/lit_write_deref_offset_c.c | c23 | permission @ L12 | item 8 | a write through *(s + 1) of a pointer to a literal |  |
| N/lit_write_first_c.c | c23 | permission @ L12 | item 8 | a write through char *s = "abc" (C only: in C++ a literal is const char[4]): permission, 'writes to a string literal' (S61 (b) s61 |  |
| N/lit_write_in_main_c.c | c23 | permission @ L12 | items 8 and 9 | main holds the literal's atoms from program_start (a share each) and still cannot write through a literal |  |
| N/lit_write_terminator_c.c | c23 | permission @ L12 | item 8 | a write of the terminator's cell through a pointer to "abc" (the cell is part of the literal) |  |
