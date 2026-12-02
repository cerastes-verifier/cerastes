> **Superseded on 2026-12-02** by section 5 of `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md` (three
> fresh surveys of the tree at `d3438ec6`). Its section 5.7 lists what this inventory had wrong: fact 1 (the lint's
> `alloc_contract` pins an address-taken local, not the heap), fact 9 (`owns_block(&p[1])` is rejected earlier, at
> `encode.cpp` 18778), `ptr_offset` (the field is `variant.address.offset`, in bytes), and the `s43_d_heap_array`
> fixtures (a one-slot block beside an automatic array). Kept as the re-plan's record.

## C. The M4.5e2 inventory and what it builds on (for M4.5e2's planning)

**Where pointer arithmetic is rejected today.** `encode.cpp`: `describe_operation` 177–182 (`p ± i`, `p -
q`), 12608–12611 (ordering), 24053–24056 (`p++`, no session named), 24083–24086 (`p += i` reaches "a
compound assignment to a bool", inferred), 10002–10044 (global initializers), 18782 (contracts).
`check.cpp`: 4704–4711, and the integer-only rules 5646–5700. IL nodes: `eok_padd`, `eok_psubtract`,
`eok_pdiff`, `eok_padd_assign`, `eok_psubtract_assign`, the relational kinds on pointers, the four
increment kinds, folded `ck_address` constants with `ptr_offset`. **No probe has measured the compound
assignments or a pointer `++`.**

**Pins and `src/` lines per theme** (rows are section 3's):

- **(a)** `array_reject_pointer_arith.c`, `reject_struct_member_arith.c`, `global_address_arith_cpp.cpp`,
  `global_array_reject_expressions.c` L37; global initializers at `encode.cpp` 10009, 10032, 10043;
  `array_one_past_read.c` (question 229); fixture `e2_double_free_fail.vpr` for `free(p + 1)`.
- **(b)** `reject_malloc_size_{array,variable,zero,wrong_constant}.c`, `reject_calloc_size_count.c`,
  `reject_realloc.c`, `tests/vlibc/negative/reject_vlibc_realloc.c`,
  `struct_array_heap_calloc_over_cap.c`; `encode.cpp` 20821, 20848, 20871 (sizes), 5758, 17005, 29269
  (`owning(n)`), 21116, 21204 (`owns_block`).
- **(c), pointer-shaped** `encode.cpp` 13535, 13605, 13950 (an atom on one element), 18782, 12936 and
  `check.cpp` 4710 (an element's address), 13738 and `check.cpp` 4285 (a range in a loop invariant);
  `range_loop_pin_assigned_param.c` (the false alarm); question 343 has no pin (the harness cannot pin an
  exit 3; record 0064 lines 639–660).
- **(c), the rest** `encode.cpp` 13792, 13807, 2211, 2266, 2303 and `check.cpp` 2026, 2039 (range bases),
  13864 (count), 15906 (guard), 15809, 15814 and `check.cpp` 1847 (`ensures` ranges), 13982, 13996, 14115
  and `check.cpp` 2511, 4392, 4425 (written atoms), 12899 (a place through an element's pointer);
  `struct_array_reject_written_atoms.c`, `range_reject_guard_reads_memory.c`.
- **(d)** `old_loop_invariant_reject_{cell,elem,scalar}.c` (question 260; handoff 550–603 has the design
  notes and the tutorial example); `encode.cpp` 1740, 2155, 14551, 14552, 15292, 12920, 15359, 15425,
  15436, 15448, 15017, 14567, 14845, 8065, 8074, 8107, 8136, 8217, 8232, 8234, 7274, 1547, 2030, 2311;
  `check.cpp` 2845–2889, 3046, 3107, 3118, 5900, 5905, 5959; `forall_one_term_*` (question 253),
  `forall_reject_e_call.c`, `forall_reject_e_global.c`.
- **(e)** question 348: `struct_array_reject_aggregate_{members,owners}.c`,
  `matrix_member{,_nested}_reject_{positions,route7}.c`,
  `array_rows_struct_elem_member_reject_{positions,route7}.c` (143 rows; `encode.cpp` 20857, 21009, 21092,
  21186, 29302, 29351, 29526, 4977, 5781, 12868, 13970, 14004, 15848, 16963; the 14 lowering sites to
  re-derive are at handoff 113–117); 382 at `encode.cpp` 1812, 1835, 10427; 384 at 15691; 383 at 5567;
  381 at 1687; 396 in `matrix_depth3_member_whole_values_reject.c`; 397 in
  `array_rows_param_depth3_reject_forms.c` (15690).

**Nine facts of the current model that M4.5e2 invalidates or must re-argue:**

1. Every heap block has one slot: `len(b) == 1` is in `owns_block` and the free rows (record 0047 items 4
   and 6), in the typed views' tag and soundness note, and in the lint's `alloc_contract` rule.
2. No owner holds an interior pointer: the `offset_of == 0` backstops in `flag_follows`' user row, the leak
   rows and the lint's loop-carry exemption (handoff 531–535; record 0059 item 10).
3. Sizes are folded constants equal to `sizeof(T)`, and a view has no parameters; an n-element view needs
   one, and `calloc`'s zero clauses become a quantified line of new trusted text.
4. A loop place exists only for a pointer the function never assigns (record 0060 item 11; record 0059
   item 10). A `p++` loop needs one for a pointer it does assign.
5. `*p` one past the end is reported as `permission` (question 229); the bounds row is M4.5e2's to decide.
6. The one-past row after `==` and `!=` was first argued from one-slot blocks at offset 0 (il-inventory
   5289; loosened by record 0037 item 12).
7. Question 343's explicit row changes the Viper of existing programs: the owner's approval.
8. No `+` in a trigger; a derived base is bound to a local first (spike S24; S44 (b) fact F-b1).
9. `owns_block`, owners and the token rows assume offset 0; `owns_block(&p[1])` needs a meaning
   (`encode.cpp` 21116 already sends it to M4.5e2).

**What already holds.** A pointer parameter is not assumed to be at offset 0: `owns_range(p, n)` is written
relative to `offset_of(p)` (record 0060 items 4, 5, 11), and callers already pass `&a[1]`. In code `a[i]`,
`&a[i]` and `p[i]` are `ElemAddr` nodes lowered to `loc(block_of(base), offset_of(base) + i)` (record 0059
item 4); VIR has no pointer add or difference node.

**Evidence in the tree.** Fixtures in `tests/viper-smoke/memory/`: `e2_array_sum.vpr` (one past the end, a
zero-length block), `e2_ptr_diff{,_fail}.vpr`, `e2_ptr_compare{,_fail}.vpr`, `e2_swap.vpr` (`swap(a, a+1)`),
`e2_malloc_free.vpr` (a heap block of n slots), `e2_double_free_fail.vpr`,
`s26_member_malloc_struct_array.vpr`, `s43_d_heap_array*.vpr`, `s43_f_*` (an owner holding an interior
pointer), `s44_b_caller*`. In `internal/il-inventory.md`: P51 (4626: the IL of `padd`, `psubtract`, `pdiff`,
pointer `lt`, `malloc(n*sizeof(T))`), S24 (4819), S26 (5044), P63 hazards H1 and H5 (6285–6303: `&g + 1` is
a bare `padd`, `&h + 1` folds to a constant), P65, P72 (b), S43 (f) (8317), P79 (d) (8446: C's `&p[i]` is
never folded into a `padd`), P82 (8868), S47 (x), S48.

**Other notes for it** (handoff 526–548): `void*` variants cannot be written; `&s.x < &s.y` is reported
because members are different blocks (an accepted gap); vlibc's `realloc`, `aligned_alloc`, `free_sized`
and `free_aligned_sized` need contracts, and `free_sized` a deallocation shape with a size.

