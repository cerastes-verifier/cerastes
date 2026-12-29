edg-backend, Part E's encoder, report 2 (S = build/s15/s6). OUTCOME: the encoder accepts the record's forms and refuses the rest. Builds (rc 0), encode.cpp
matches the pinned format. Silicon was not run; lowering is il-analyst-L's and was not yet complete, so accepted programs end in its internal errors.

CHANGES (src/backend/encode.cpp, internal/encoding.md; nothing else):
1. array_vtype: an element with a const leaf is accepted iff const_element_struct_reason is empty (item 7's positive test); else unsupported_declaration with that reason.
2. has_new_pointer_cells: an array not const as a whole answers has_const_leaf(t) (question 2018). Probe (probe3/picked.c): a picked address is refused in a
   static local, a local and a global array of such structures. Other front-end value readers (folded_const_path, folded_const_element,
   folded_const_member_element) all require g->read_only, i.e. an object const as a whole; bound_constexpr_array requires constexpr. Closed by reading.
3. declaration(): no change needed (the freeze with members=true and C's freeze at a declaration without initializer were already there); a static local is a global.
4. make_range_atom: positive (same test) for owns_range, reads_range, element atoms; also over const arrays' elements (no other change).
5. 1552: reject_unchecked_const_element_owns, ahead of the old tests (returns after a refusal: one message a mistake). Matches check.cpp's owns_const_element
   on every program the encoder accepts. Text names cerastes_reads_range(p, n) or cerastes_reads(obj), and a body (not for a contract type).
6. Quantifiers/pure: no change (record: forall opens wherever accepted without const; pure over structures and forall over a member array stay refused by older rules; probed).
7. Not opened: apply_owning's net (text reworded, tag and line unchanged); counted heap view (text reworded). Probed: malloc/free of a structure holding such
   an array is refused by question 348; loop-clause owns_range, owns(p[0]), owns(s->it), owns(*s) by the older rules; const member holding such an array, a matrix,
   a pointer to a row, a row member, an owning member, an array compound literal: refused.

RUN (no Silicon, --cerastes_verify_selftest=silicon_timeout): tests/memory/negative/const_mem_reject* all modes: only the planned flips differ (_global, _local, _member,
_owns_range, _reads_range in c23 and c++20; they now reach lowering). _heap and _owning_range unchanged. Drafts (S/drafts, without loop_owns*): no encoder
refusal in any program that expects verified or error, except body_owning (below). Raw: S/edg-backend/nosil/, neg/; compare: S/edg-backend/cmp.py.

FOR THE ORCHESTRATOR / test-mutator (drafts, before they become tests; none needs an encoder change unless you say so):
a. const_mem_arr_body_owning.c expects verified; it is rejected unsupported_annotation at L12: counted owning stays refused (question 1561). Make it a pin or drop it.
b. const_mem_arr_reject_bodyless.c: L30 (f_global) is not reported: a bodiless declaration that nothing calls and that has no struct pointer parameter is never
   read (function_of is lazy; older behaviour, every contract rule; a caller in any unit reads it and is refused: probe2/glob2.c). The draft must call f_global.
c. const_mem_arr_ptr_member_computed.c: a second line, L22 unsupported_expression (the follow-on for the refused declaration), needs its expect line.

OPEN: snapshots and proofs when you ask (after checker and lowering); no counsel call made.
