# il-analyst-l2 report 1: Part A1 in the lowering, L1 to L3 (CODE READY)
File: src/vir/lower.cpp only, in A = S/a1-wt. Diff: S/il-analyst-l2/part.diff. No edit of lowered.h or emit.cpp. Pinned clang-format applied; built -Werror.

## Code
- L1: fq_reads_memory, fq_argument_form_refused, fq_loads_pointer and fq_reads_through_load (question 1987 (a)), fq_argument_misused; internal errors in forall_expr's argument loop (pointer argument, pure function, application/old/quantifier/resource, loaded pointer, parameter in an index or under old) and in apply_site_forall (a substituted argument that reads memory).
- L2: in a `check`, `t__N := (guard ? R : dummy)` after the argument's own rows, before the class rows.
- L3: the leaf table gets the structures of member reads in a memory-reading argument (fq_note_member_read, now shared with fq_loop_read).

## Run and seen
- Self-test: the 6,050 files and maps of s4/m3-v0 are byte-identical (paths normalized) after L1 and after L3; 36 new files.
- 5 self-test problems remain, all in il-analyst-v's cases (see below).
- Regeneration over the 667 test files holding cerastes_forall: 901 expected, 901 written; all identical to HEAD (853 against m3-v0; 48 absent there, against s4/frozen/m3 regenerated here).
- lint_viper (HEAD's script) over the 36 fqc*/fq_argument* files: clean.
- Silicon on hand-built check cases, one at a time under memrun: fqc_check verifies; fqc_check_fail fails at the fact; fqc_check_past_bound_fail at the bound row; fqc_check_cell_uninitialized_fail at d_int; fqc_two_classes verifies and its twin fails.
- Read by eye: loop, f__wf and call texts of the hand-built cases agree with il-analyst-l/rows.md.

## For il-analyst-v
- fq_argument_reads_memory_fail (cases31): the element row is at the quantifier's site line with a note at the element (question 247), not at element->loc.
- fqc_arithmetic_overflow_fail: the same (row at the site, note at the operation).
- fqc_call_fail: three precondition rows (one per requires clause of h); the case expects 1.
- fqc_rej_function_type, fqc_rej_old_element: checker rejections.

## Not done
L4 on real programs: the encoder's gate is not open yet. No mutation, no full proof, no lint of a real A1 program.
