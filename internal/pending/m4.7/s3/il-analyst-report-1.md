# il-analyst report 1 (M4.7 session 3, question 736)

## Outcome
The hole is closed for C: rule (C)'s type test now reads two C structures as one when both have no tag (or both the same tag)
and their members correspond. All nine wrong-program variants verified on HEAD and are refused now; no existing test changes.
One decision for you (below): a mixed C/C++ (`extern "C"`) form of the same program still verifies.

## Diff, in words [R: git diff, W/src]
- `src/vir/vir.h` `StructType`: two flags, `c_compatible` (a structure of a C unit) and `untagged` (no tag in the source).
- `src/backend/encode.cpp` `struct_info`, after `add_struct` (+3 lines): `c_compatible = il_header.source_language == sl_C`,
  `untagged = cs.originally_unnamed` (il_def.h:10500, "TRUE if the class was declared without a tag").
- `src/vir/vir.cpp`: `same_for_output` compares structures by `same_struct_for_output`: both `c_compatible`, both untagged or
  the same tag, same member count, pairwise same name and `same_for_output` types (recursive; a pair met again counts as one).
  Nothing else calls it: `==`, `cov_of`, "handed out", (A), (B) keep exact types. `check.cpp` gets it through the helper.
- `src/viper/selftest_cases75.inc`: helpers `sel_zero_leaf`, `sel_compat`, `sel_compat_apart`, a struct-leaf branch in
  `sel_type_output`; 9 refused cases `fnptr_rej_decl_unclear_struct_*`, 8 passing `fnptr_decl_struct_*`.
- `internal/encoding.md`: the sentence on rule (C) (in the "Handed-out static locals" paragraph).

## Evidence [R]
- IL: `--il_display` of `typedef struct { int v; } A;` in C23 shows the type with no name and `originally_unnamed: TRUE`
  (`il-analyst/probes/tags.c.il`); in C++20 the same struct has the name "A" and the flag TRUE (`tags.cpp.il`).
- Same tag in two scopes (HEAD binary): a block-scope or parameter-list struct is refused ("a struct defined in a block /
  parameter list"), also in the `return &s;` program; a C23 redefinition at file scope is refused too ("a second definition
  of the struct tag `P`"). No verifying path found, so the same-tag half matters for the output side only (self-test).
- Probes `il-analyst/for-tests/` (table in `OUTCOMES.txt`): all `r_*` `verified` on HEAD, `unsupported_declaration` now;
  the `p_*`, `c_same_type` and C++20 programs give byte-identical `.vpr` and `.map` on both binaries.
- `cerastes-vir-selftest`: "4868 lowering cases ..., 1492 rejection cases checked, 0 problems". The 8 new lowering cases:
  "Silicon finished verification successfully", one at a time.
- Existing tests: the 92 `static_local_ext_*` / `fnptr_*` files that contain `struct` (of 436; the others have no StructType
  and cannot be touched), 184 runs through the no-Silicon hook, HEAD vs new: 0 differences in exit, stdout, stderr, vpr, map
  (`il-analyst/cmp.out`). A search of tests/ and doc/ found no file with two tagless structures (`struct {` twice).
- `scripts/format.sh --check`: "140 files conform". `run_tests.py` and the lint: not run.

## Decision needed: the C++ form through `extern "C"` (not built)
[R] `il-analyst/externc/this.cpp` (the finding's program in C++20 with `extern "C"` on `get`, `where`, `use`): the new binary
says `verified`. With `other.c` (`typedef struct { int v; } C; C* where(void); C* get(void) { return where(); }`, gcc-16
-std=c23 -Wall -Wextra -pedantic: no diagnostic) and g++-16: `use() returned 0` at -O0 (the check claims 1), `returned 1` at
-O2 (g++ takes A and B not to alias). [I] C++ has no compatibility by members, but the C half of the program does; the record
says the flag is false in C++. Options: (a) as is, stated as a limit (fail-open); (b) refuse: also compare by members when
the method without a body has C language linkage (needs a linkage flag on the VIR function; refusal only; changes no C
program). I would take (b), or put it to the owner with (b) as the fail-closed default. This is the advisor's or owner's call.

## Note for Part C [I]
(C)'s test reads two function-pointer types as one only by identity (K). Across files two contract types of one signature are
one C type, so when function-pointer members or cells are built, (C) must read them as one. Unreachable today [R]: static
locals and members of function-pointer type are refused (`il-analyst/probes/fnstatic.c`).

## For the test-mutator
`il-analyst/for-tests/*.c, p_cxx.cpp` with `OUTCOMES.txt`. Good tests: `r_tagless.c` (rejected), `r_member.c`,
`r_pointer.c`, `r_ptrmember.c`, `r_unsigned.c`; passing twins `p_member_name.c`, `p_two_tags.c`, `p_one_tag.c`,
`p_not_handed.c`; `p_cxx.cpp`. `r_element.c` hands out `&s.k` (a whole structure with an array member is refused for an
unrelated reason).

## Processes
All runs ended; monitors stopped; nothing left running. No `git` write. Frozen HEAD binary: `frozen/head/cerastes`.
