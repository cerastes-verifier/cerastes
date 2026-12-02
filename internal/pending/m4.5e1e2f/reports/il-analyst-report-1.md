# il-analyst-1, report 1 (Part W: W1, W2, W3 in one snapshot)

Snapshot: refs/tmp/e1e2f-il02 = 15ef3b0bc45226e357a6044dbaa5a70ca1fb3084 (src/vir and src/viper only). Lane il is clean at il02.
il01 (f9c73bae6) failed its own text pins (I had guessed the Viper names) and is not proved. il02m (mutants) and il02p, il02p2 (probes) must never be joined.

## The five conditions for il02 (all RUN)
(a) Mac compile through the lock: ok; clang-format --dry-run -Werror on lower.cpp, lowered.h, check.cpp, emit.cpp, selftest.cpp, selftest_cases39.inc: clean.
(b) lane il, VIR self-test: `3643 lowering cases written, 586 rejection cases checked, 0 problems`. Base (8ae0d0f2, same lane): 3631 / 586, 0 problems.
    VIR_CASES_MIN in scripts/check.sh (not my file) should go from 3631 to 3643.
(c) the 12 new cases, copied alone to a directory: `python3 scripts/run_tests.py --expect-passed 12` -> `12 passed, 0 failed, 0 skipped`.
    That call plus the comparison took 141 s of box time in total (load average was about 18 at the time); the harness does not print per-case times. Not a 60 s per-case report: no case is a heavy one (zero-filled 2-element arrays, one function each).
(d) il-cmp.sh over build/e1e2f-il02 against build/e1e2f-base: identical 6536 files, differ only by the witness comment 726 (.vpr; after
    `sed -E 's# // cerastes:struct-types .*$##'` each equals the base file), other differences 0, missing 0, files only in the new output 24 (the 12 new cases).
    Every .vpr.map is byte-identical (no .map is among the 726). No older case's head-line pin needed updating (0 problems; I changed no older case).
(e) two mutants in one snapshot (il02m): `struct_suffix(prog_.structs().front())` in place of the entry's own structure, in params_witness and in globals_witness.
    11 of the 12 new cases fail, each at its head-line pin: e1e2w_two_globals_a_then_b, _b_then_a, _wrong_value_fail, e1e2w_globals_mixed, e1e2w_static_local_and_global
    (program_start) and e1e2w_declared_ranges, _declared_ranges_reversed, _defined_two_formals, _swapped, _wrong_claim_fail, e1e2w_result_and_formal (function heads).
    e1e2w_no_entry_pointer_to_pointer does not change (as it should). Sources restored; the diff against il02's files is empty.

## W1, W2: what I changed (by function name)
- src/vir/lowered.h: `LMethod::head_comment` (a string; empty = nothing written).
- src/viper/emit.cpp `method()`: appends ` // <head_comment>` to the END of the head line, after `returns (...)`. No line is added; the .map files are byte-identical.
- src/vir/lower.cpp: new `witness_pointee(Type)` (a pointer whose pointee is a structure -> its StructType, else null), `params_witness(const Function&)`, `globals_witness()`;
  set in `function()` (right after the results are built, so it covers the bodiless branch too), in `wf_method()` (before the ghost formals) and in `program_start_method()`.
  Entry text: `<Viper name>=<struct_suffix(st)>`, the string the allocation method name holds (`struct_suffix` appends `_e` when the name ends in `__<digits>`: same function the `alloc_` name uses).
  Formals first, then the result, in order. A global's `<ref>` is `Global::viper_name()` (`GB_<name>__<id>`, a static local `GB_<owner>__<name>__<id>`), written without `()`.
- Real names (read in the output): a formal is `p_<cname>__<k>` (e.g. `p_p__0`), the result is `res`, so entries look like
  `method f_id__0(p_q__0: Ref, amt_0: Perm) returns (res: Ref, out_0: Perm) // cerastes:struct-types p_q__0=struct_1_B res=struct_1_B`
  and `method program_start() // cerastes:struct-types GB_gc__0=struct_2_C GB_gb__3=struct_1_B`. The lint must read these names, not the C names.
- Every construction of an LMethod from a C function's parameters, found by `grep -n 'LMethod\|out_.methods' src/vir/lower.cpp`: three sites, all covered:
  `function()` (own method; the bodiless branch is the same `m`), `wf_method()` (the `__wf` method, also for `pure` functions), `program_start_method()` (globals).
  The others build no C formals: `alloc_*`, `zero_arr_*`, `copy_arr_*`, `alloc_struct_*` (they take `n`, `r`).
- Typed views of `malloc`/`calloc`/`free` (question from the orchestrator): the encoder builds them as bodiless vir::Function (`heap_view`, encode.cpp), so they go through `function()` and get an entry:
  e.g. `method f_free__ ... p_ptr__0=struct_0_SA` (94 files) and `method f_calloc__ ... res=struct_0_SA` (44 files) in il02's output. No change needed unless you want them excluded.
- Sites looked at and left: `pure_function()` builds an `LFunction` (`pf_...`), not an LMethod: see Question 1. `alloc_methods()`/`array_alloc_method` etc.: no C formals.

## Confirmation that the VIR type keeps neither `const` nor a typedef (read, not run)
- src/vir/vir.h, `struct Type`: fields are `kind`, `int_type`, `pointee`, `struct_type`, `element`, `count`; there is no qualifier and no typedef name (`Kind` is Void, Bool, Int, Ptr, Struct, Array).
- src/backend/encode.cpp, the `tk_pointer` case of the type translation (about line 3911 to 3955): the pointee's qualifiers are read only for `TQ_VOLATILE | TQ_C11_ATOMIC` (which reject);
  `const` is never recorded; the translation starts from `skip_typerefs(type)`; the result is `prog_.pointer_to(e.t)`. So `const struct S *` and a typedef'd pointer are the same `Ptr(Struct)` as `struct S *`.
- Not run: a C probe with `const struct S *` and a typedef'd pointer. Please have edg-backend's end-to-end probe include one of each and show the witness.
- A pointer to a pointer to a structure, a pointer to a scalar: `witness_pointee` returns null (pinned by `e1e2w_no_entry_pointer_to_pointer`: `f_pp__` and `f_ip__` heads and `__wf` carry no witness).

## W3: the cases (src/viper/selftest_cases39.inc, new; registered in selftest.cpp: the include after cases38 and `define_part_w_witness_cases()` last)
Two structures with an array at member index 1: `struct A { int n; int a[2]; }` (type 0), `struct B { int n; int b[3]; }` (type 1).
1. e1e2w_two_globals_a_then_b: global arrays of A then B; `GB_ga__0=struct_0_A GB_gb__1=struct_1_B`; main reads both (verifies).
2. e1e2w_two_globals_b_then_a: the other order; `GB_gb__0=struct_1_B GB_ga__1=struct_0_A`.
3. e1e2w_two_globals_wrong_value_fail: the wrong claim fails at the check.
4. e1e2w_globals_mixed: struct C (no array member) global, an int global, a pointer-to-A global, a global array of B: entries only for gc and gb (`GB_gc__0=struct_2_C GB_gb__3=struct_1_B`).
5. e1e2w_static_local_and_global: static local array of A in counter() and a global array of B: `GB_counter__s__0=struct_0_A GB_gb__1=struct_1_B`.
6. e1e2w_declared_ranges, 7. _declared_ranges_reversed: two declarations with a range over each type; own head and `__wf` head pinned to their own structure.
8. e1e2w_defined_two_formals, 9. _swapped, 10. _wrong_claim_fail: defined function with both formals (`p_p__0=struct_0_A p_q__1=struct_1_B` and the swapped order), twin fails at the check.
11. e1e2w_result_and_formal: formal and result both pointers to B (`p_q__0=struct_1_B res=struct_1_B`, head and `__wf`).
12. e1e2w_no_entry_pointer_to_pointer: `struct B **` and `int *` formals: no witness.
Every pin is exact (the head line ends exactly in the witness text; no-entry means no `cerastes:struct-types` on the line); `e1e2w_total(n)` pins the number of witness comments in the whole text.
Not built as cases: a pointer leaf of a by-value structure parameter (Question 3).

## Questions for the orchestrator (all fail closed or lint-side; none unsound as far as I can see)
1. **`pf_` function heads carry no witness (fail closed in the lint if its rule says "a group with no entry is refused", but the lint may then refuse correct text).**
   Probe (ran, then removed): a `pure` function `int one(struct B *p)` with no atom and a constant body reaches emission as
   `function pf_one__0(p_p__0: Ref): Int // cerastes:result -2147483648 2147483647` (no witness) while `method pf_one__0__wf(p_p__0: Ref, res: Int) // cerastes:struct-types p_p__0=struct_1_B` has one.
   Item 17 says "after `// cerastes:result`, on the same line", which only an `LFunction` head has, but its "which methods" sentence lists methods only. What I would do: add `head_comment` to `LFunction` too,
   written after `result_tag`, set from `params_witness` (formals only), with a case; it changes no existing text (no existing test has a structure-pointer `pure` function: 81 files have a `pf_` head with a Ref formal, all over scalars). Waiting for your word; not built.
   (Side fact: a `pure` function with `reads(*p)` on a structure pointer passes `check_program` and then stops in the lowering with "a struct has no cell fields of its own: its leaves do (decision 0043 item 3)": an exit 3 today, fail closed, not chased.)
2. **Typed heap views get entries** (see above): fine for the lint if it reads `p_ptr__0` and `res`; say if you want them left out.
3. **Two rules the code applies that the record does not state:** (a) a pointer-to-structure LEAF of a by-value structure parameter or result gets an entry (params_witness walks `param_vars` and `result_vars`, i.e. every Ref formal), no case pins it;
   (b) in `wf_method` the comment is set before the `wf_ghosts_` formals, so a pointer-typed GHOST formal of a `__wf` method (a pointer read under a quantifier) gets no entry. I would keep (a) (it is a Ref formal whose C type is a pointer to a structure: the rule's own words) and add a case once you confirm, and keep (b) (a ghost is neither a formal, a result nor a global). Say if either is wrong.
4. **The lint's refusal "an entry that names no `alloc_struct_` method of the file" against il02's self-test output (read with a script in the lane):** 737 files carry a witness (1606 head lines, 1787 entries, all on lines starting with `method `: 0 elsewhere);
   in 298 of them an entry names a type with no `method alloc_<type>(` in the same file (e.g. struct_0_P 370 entries, struct_0_S 161, in hl_member_alias_leak.vpr, mf_tie_other_or_replaces.vpr; of my cases e1e2w_globals_mixed, struct_2_C).
   Cause (read): the self-test kit only emits an allocation for a structure used as a local; record 0064 item 17's text for the table collision says the C-level encoder emits an allocation for every declared structure type, so the C-level text probably has them. I could not check the C-level half (src/backend/scripts are not mine, nothing run on C files).
   The lint-owner must measure the rule on regeneration output, not on the self-test output; if C-level text also lacks one for a structure that is only reached through pointers, the lowering would have to emit the allocation or the lint rule must not require it.

## Other facts for the record
- Flips W: 726 of the 3631 older .vpr files change by the comment only.
- No `src/backend`, tests/ or scripts/ file edited by me. Uncommitted edits (mine): src/vir/lowered.h, src/vir/lower.cpp, src/viper/emit.cpp, src/viper/selftest.cpp; new: src/viper/selftest_cases39.inc.
- Scripts of mine: build/m4.5e1e2f/il-run.sh, il-cmp.sh. Token count: not known.
- Standing by for audit round LW's fixes; I did not start the check.cpp re-pointing (question 429).
