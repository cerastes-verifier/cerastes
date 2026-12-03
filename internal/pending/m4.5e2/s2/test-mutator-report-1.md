# test-mutator report 1 (Step 0, Task 1), M4.5e2 session 2, 2026-12-03 14:52 to 15:10 UTC

Lane work (6 jobs, capped table, outside the window), commit ac8e9027, `git status --short` empty before the runs and after R3 (not
re-read after R1; only the untracked `build/m4.5e2/s0/` outputs were added); the lane's `build/cerastes` and `build/cerastes-fe` have the same md5 as `build/e2s2-frozen/` (d92c8ec2..., 30ad62f0...), so
the lane's own build is the frozen one. Box load at the runs: 11 to 16 (one-minute average). Nothing under `src/`, `scripts/` or
any existing test touched. No test was shipped to a lane (R3 ran on the clean lane tree). My outputs are in
`build/m4.5e2/s0/` here and in the lane's untracked `build/m4.5e2/s0/`.

## R3 (ran: `scripts/rejections.py build/m4.5e2/s0/rejected-base.txt --bin-dir build/e2s2-frozen -j 6`, 25 s, exit status captured: **rc=0**)
Total 2,758 runs, 4,221 lines (session 1's base: 2,720 / 4,114; the growth is Part A and B's new pins). By directory:
tests/scalar/negative 1,030 runs / 1,070 lines; tests/memory/negative 1,391 / 2,795; tests/vlibc/negative 76 / 79;
tests/annotations/negative 0 / 0; tests/annotations (frontend-error) 261 / 277. No MISMATCH line, no `<verified>` or
`<error:...>` line in the record (`r3.log`, grep 0). Record: `build/m4.5e2/s0/rejected-base.txt`, md5
`ad12d1cc77a662edb876f228bf22f819` (copied from the lane; same md5 in both places).

## R1 for Flips C (ran: `run_tests.py -v -j 6` over 13 files, 26 runs, **26 PASS**, 4 s; the rows below are what the frozen binaries printed, from the R3 record)
Every row is what section 11 says; **no difference** for the rows section 11 names.
| file | row (today) | section 11 |
|---|---|---|
| array_reject_element_atom.c | unsupported_annotation @ L9 | lifted (deleted) |
| range_reject_address_in_contract.c | unsupported_expression @ L10 | lifted (deleted) |
| range_struct_reject_later.c | unsupported_annotation @ L26, L33, L39, L58, L67, L74; unsupported_expression @ L45 | L26, L33, L45 lifted; L39 stays (M8); L58 with Part D; L67 M8; L74 M4.8 |
| forall_reject_base_address.c | unsupported_annotation @ L15 | lifted (deleted) |
| forall_reject_base_arithmetic.c | unsupported_expression @ L15 | lifted (deleted) |
| reject_pure_argument_address_in_check.c | unsupported_annotation @ L19 | lifted (deleted) |
| reject_pure_argument_address_in_contract.c | unsupported_annotation @ L18 | lifted (deleted) |
| global_array_reject_expressions.c | array_address_null_test @ L31; unsupported_annotation @ L41, L47, L52, L57 | L47 stays rejected, text re-pointed |
| array_rows_reject_forms.c | sizeof_array_argument @ L13; unsupported_annotation @ L17; unsupported_type @ L24, L29 | L17 stays, text re-pointed |
| array_struct_reject_loop_pointer.c | unsupported_expression @ L18 | stays, text re-pointed |

**Difference to report (not flipped, goes to you):** section 11's Flips C does not name session 1's **Part C staging pins** or
one later pin whose `Pins:` line says "retired by Part C" (all four pass today as written):
- `tests/memory/negative/reject_contract_pointer_add.c` (unsupported_expression @ L10: `p + 1 != p` in a requires; item 7),
- `tests/memory/negative/reject_range_at_offset.c` (unsupported_annotation @ L10: `owns_range(p + 1, 2)`; item 8),
- `tests/memory/negative/reject_range_at_element_address.c` (unsupported_annotation @ L10: `owns_range(&p[1], 2)`; item 8),
- `tests/memory/negative/ptr_arith_reject_pure_arg.c` (unsupported_expression @ L17: `pick(p + 1, 0)` as a check's pure
  application; item 7 last bullet / item 10, "retired by Part C").
All four are lifted by Part C as their own `Pins:` lines say, so each is deleted with Flips C (a file whose rows are all lifted);
I have not touched them. The other session-1 staging pins stay rejected and are not Part C's: `reject_owns_block_element_contract.c`,
`reject_owns_block_element_loop.c`, `reject_owns_block_local_object.c` (M4.8 / item 18). `forall_reject_member_array_code.c` and
`struct_array_reject_members.c` say "Part C" in older senses (M4.5e1e2) and are stale text, not this Part C's. I grepped every
`ptr_arith_reject_*` and `ptr_step_reject_*` pin for rows at a `CERASTES_REQUIRES/ENSURES/INVARIANT/CHECK/DECREASES` line: only
`ptr_arith_reject_pure_arg.c` has one.

## Flips X's list: files an uniform row at a structure-pointer argument or result is expected to change
Method (ran on the box host, read-only, `nice`, 2 s): `build/m4.5e2/s0/flipsx_scan.py` over the baseline's kept Viper
(`~/cerastes-e1e2/base/build/e2s2-base/regen`, run 20261203T144943Z-495c38d7, 7,808 .vpr) with the test headers from lane work.
The discriminator is the head witness `// cerastes:struct-types` that names a Ref formal or `res` as a structure pointer (checked:
all 43,063 `method` heads parse, 0 failures, 1,471 .vpr carry a witness). A **call site** = a line in a bodied, non-`__wf` method that
calls a callee whose witness names a formal at an argument position of the call; a **return site** = a `res :=` line in a bodied
method whose witness names `res`. The C line of a site is read from the `.map` (the call's vpr line; for a return the entries
between `res :=` and `goto l_end`), never from a regex over the C source. Tag (i) is from the test's `expect:` header; tag (ii)
is "an expected `error` row's line equals a site's C line".
- **List (primary: a call with a structure-pointer argument to a user function, or a call to a bodiless user declaration, or a
  structure-pointer return): 325 files, 633 runs (files x modes; both modes in 308 files, one in 17).**
  By outcome today (tag i): verified 166 files / 322 runs; must-fail 159 files / 311 runs; rejected 0 (a rejected test has no
  Viper); no other kind. Files with a return site 39, with a user call 289, with a bodiless callee 27, with a `?:` on the returned
  line 2 (`ret_has_qmark`), under `tests/long/`: 6 (`owning_field_loop_chain3.c` and five `negative/` files), and doc examples
  under `doc/modules/ROOT/examples/`. 113 of the 325 also call a heap view.
- **Tag (ii), the must-fail files re-run first: 60 files, 116 runs** (of the 159); the other 99 must-fail files, 195 runs, have no
  expected error on a site line. The tagged rows by category and class (rows, not files): permission at a user call 40, permission
  at a bodiless call 2, permission at a return 3, postcondition at a user call 5, postcondition at a return 3, uninitialized at a user
  call 5, uninitialized at a return 1, unsequenced at a user call 19, termination at a user call 1 (invalid-free at a heap call 14
  is in the borderline list). **The 45 `permission` rows at a call or return are the ones the new row (category `permission`, same
  line) could meet without the harness noticing**; per-file rows with category and line are in the TSV's last column.
- **Borderline class listed separately (not decided):** heap views. `free(p)`, `malloc`/`calloc` and the other trusted allocation
  views are monomorphised methods (`f_free__N`, `f_malloc__N`) whose heads carry the witness (`p_ptr__0=struct_0_S`, `res=struct_0_S`),
  but their IL argument is a `void *` conversion, so whether record 0065 item 11's "each argument of structure-pointer type" reaches
  them is the il-analyst's to say. **Files whose only site is a heap view: 100 files, 193 runs** (verified 38 / 72 runs, must-fail 62 /
  121 runs, of which tag (ii) yes 12 files / 23 runs, all `invalid-free` at the `free` line). Union of both lists: 425 files.
  Bodiless callees are inside the primary list (a flag column); a result through `?:` is the `ret_has_qmark` column; `tests/long`
  the `long` column.
- **Times:** the harness records none (no timing option in `run_tests.py`, no per-file time in `regen.log`: only the total, 87 s at -j 4),
  so there is no median or maximum to report; the re-run will time each file itself.
- Files: `build/m4.5e2/s0/flipsx-expected.tsv` (the 325, with columns file, outcome, modes, user_calls, bodiless_calls, heap_calls, ret_sites,
  ret_has_qmark, long, tag_ii, tag_ii_rows), `flipsx-borderline.tsv` (the 100), and ready path lists for the re-run:
  `flipsx-rerun-1-mustfail-tagged.txt` (72 files: the 60 and the 12 heap ones), `flipsx-rerun-2-primary-rest.txt` (265),
  `flipsx-rerun-3-heap-only-rest.txt` (88). The script is `build/m4.5e2/s0/flipsx_scan.py` (used once; not to be re-run on a changed baseline without
  re-reading it).
- **Checks of the scan** (ran after the first output): the known case `tests/memory/negative/range_struct_owns_call_past.c` is in the
  list as `must-fail ... yes permission@L36(user)` (its expected row L36 is the call line, as the map says); **sites with no mapped C line:
  0** (calls and returns, both modes; a second run of the script with a counter, `flipsx_scan2.py`, wrote a byte-identical list), so no
  must-fail file is silently tagged `no` for lack of a map entry.
- Caveats: (a) site lines for a return come from entries between `res :=` and `goto l_end`; a function whose return line has no mapped
  entry in a mode would be tagged `no`; (b) a call's argument is "structure-pointer" by the callee's head witness, not by the argument
  expression, so a call of a callee whose witness names a formal counts even when the actual argument is `&local`; (c) pointers to
  pointers to structures (`struct S **`) are in the list only if the head names them (not checked separately).

## Not run
`--check-headers` for the session's new files ran in Task 2 (24 of 24 ok); R2 (not asked this session); the compiler cells; any run
outside lane work.

Token count: not known (about 110,000 estimated).
