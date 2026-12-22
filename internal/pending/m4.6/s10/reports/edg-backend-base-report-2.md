# edg-backend-base report 2 (session 10): differential of c3 against base (6e27aaf7): STOP, one finding outside the pre-registration

Outcome: [R] items 2 and 3 and the byte comparison pass except for **5 existing tests that c3 now refuses and that the pre-registration does not allow**. Nothing was changed. Nothing of mine runs (ps checked: no run_diff/regen/rejections/java/z3 of mine). Outputs: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c3/ (compare.out, times.txt, vpr/, rejections.txt/.log/.diff, rej-out/, st/); scripts /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/edg-backend-base/{run_diff.sh,compare.sh}. Base report: report 1. c2: its regen finished (rc 1) and its rejections run was killed on your order (group killed, ps clean); /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c2/ is moot.

## STOP: false positive on ordinary programs (the macro "unix" formed by token pasting)
c3 refuses 5 existing verified/error tests (each in both modes: 20 base files missing from c3/vpr), with
  error #cerastes-config_macro_read: the macro "unix" can be formed here by token pasting from the identifiers "u", "n", "i", "x" of the program and of the macros it can reach, and cerastes defines it ...
at the line of the program's identifier x (e.g. "int x;"):
- tests/memory/negative/loop_heap_read_chain_trap.c (L9)
- tests/memory/negative/struct_member_array_struct_uninit.c (L18)
- tests/memory/struct_member_array_struct_access.c (L9)
- tests/memory/struct_member_array_struct_init.c (L9)
- tests/scalar/warn_accepted_neighbours.c (L88, "int not_eq_not(int x, int y)")
Common to them: the program has identifiers u, n, i, x as ordinary names (e.g. struct T u; int n; int i; field x); none pastes anything itself. Reproduce: build/m4.6/s10/frozen/c3/cerastes verify tests/memory/struct_member_array_struct_access.c --std=c23 --cerastes_verify_selftest=silicon_timeout (c3: the error above; base: the hook's "Silicon did not finish within 0 seconds"). None of the five files is modified in the worktree (git status). The rule seems to count the single-letter identifiers of the program as pasteable pieces of a name (the one-letter identifiers u, n, i, x concatenate to "unix") whenever a paste operator is reachable via a macro (cerastes.h or a system header); a first look at which header macro makes the paste reachable was not done. [I] on that cause; [R] on the refusals.
Impact: any real program that has one-letter identifiers u, n, i, x (and likely other combinations for other names: linux, i386, ...) would be refused; the base files of these 5 tests are the evidence.

## Item 1: regeneration c3 (from $W, -j 2): 12707 files expected, 12697 written, 10 missing (672 s); compared to base/vpr (12696 files)
- Common files: 25364 (vpr + map), every one byte-identical (0 differ). [R] compare.sh (cmp over the common set).
- Only in base (28 files): the pre-registered 8 (tests/memory/lit_has_paste_not_a_file_query.c and negative/lit_has_paste_not_a_file_query_wrong.c, both modes, .vpr and .map; as pre-registered) plus 20 files of the 5 tests above (the STOP).
- Only in c3 (30 files = new tests, all verified): doc/modules/ROOT/examples/verifying/config_macro_fixed.c (both modes), tests/annotations/config_own_macro_cpp.cpp (c++20), tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_own_macro_defined.c, config_own_macro_ifdef.c (both modes each). List: c3/only-new.txt.

## Item 2: rejections (c3 bin dir c3/bin; -j 1 beside the regen)
- rejections.txt: 4807 runs, 6953 lines (base 4731 / 6873). diff against base: 0 removed or changed lines, 80 added lines (76 added runs, all new tests: 42 files; the config_read_* family, each cerastes-config_macro_read).
- The pre-registered pair: tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes: cerastes-config_macro_read at L9 and L15 (the corrected pre-registration). It is an addition in this record (base had it as an error run, not a rejection). lit_has_paste_not_a_file_query.c (the other of the pair) is a verified test with no rejection row: it is not in the record in either (its refusal shows in item 1/the missing files).
- Raw outputs (rejtexts, -j 3): 4815 files, every run exit 2. Against base's 4731 files, after normalizing the base-wt/frozen paths: 0 base files differ, 0 missing; 84 new files (the new tests' runs).
- Observation: the 84 vs 76: 8 runs (tests/scalar/negative/config_read_command_line.c, config_read_command_line_tainted_unused.c, config_read_command_line_undefined.c, config_read_command_line_unused.c, both modes; -D macros) are in rej-out (exit 2, "error #cerastes-config_macro_read: the macro \"X\", defined on the command line, ...", no position) but have no row in rejections.txt and are not counted in its run totals (scalar/negative: 1167 rej-out runs vs 1159 counted): scripts/rejections.py silently drops a rejection with no line. [R] counts; the cause is [I]. Probably worth a note for the record or the script's owner.

## Item 3: VIR self-test with c3's cerastes-vir-selftest: 4802 lowering cases, 1418 rejection cases, 0 problems; diff -rq against base/st: identical (9604 files). [R]

## Times: st 15 s, rejections 325 s, regen 696 s, rejtexts 106 s (c3/times.txt). At most 3 verifier runs live at once.

## Decision for you
The 5 tests: the rule's pasting test needs to be fixed (a build c4) or the pre-registration widened by you; I changed nothing. I can re-run the differential on c4.
