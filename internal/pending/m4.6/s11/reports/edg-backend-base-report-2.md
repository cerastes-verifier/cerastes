# edg-backend-base report 2 (M4.6 session 11): differential of c1, stopped for c2

Outcome: the c1 differential is **not complete**. rejections.py ran but FAILED (rc 1) on an artifact of my run
setup, so there is no c1 record to diff. The raw outputs and the regeneration on c1 were never started, so there was
nothing to kill; no process of mine is running.

## The c1 rejections run (207 s, -j 3; /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/c1/rejections.log)
- [R] 30 of 4867 runs failed, all with "the vlibc_source_fixture self-test option reads only
  $W/tests/vlibc/negative": c1's compiled-in fixture directory is $W's and I ran from base-wt. No record written.
- [R] Line counts per directory against the base: scalar 1281 = 1281, memory 4551 = 4551, annotations 709 = 709,
  vlibc 143 against 174 (the 30 failed runs), frontend-error 5916 against 306.
- [R] The frontend-error inflation was my wrapper too: it passed base-wt's include/ while c1's front end knows
  $W/include as <cerastes.h>'s directory. With CERASTES_INCLUDE_DIR=$W/include one rechecked test
  (annotation_expression_too_deep.cpp) is byte-identical to the base.
- Equal line counts do NOT prove equal tags and lines: apart from the next item, no difference is known and none is
  ruled out.

## The expected difference, confirmed by single runs (both modes, $S/edg-backend-base/utf8-{base,c1}-<std>.txt)
[R] tests/scalar/negative/config_read_command_line_paste_gate_utf8.c (verify-options "-DY=×__CONCAT(__OPTI, MIZE__)"),
c++20 and c23, both exit 2:
- base: line 10: error #cerastes-config_macro_read: the macro "__OPTIMIZE__" can be formed here by token pasting ...
- c1 (no file, no line): error #cerastes-ambiguous_source_text: the replacement list of the macro "Y", defined on the
  command line, holds a byte that is no UTF-8 character outside a comment and a literal: save the file as UTF-8: ...
The test's header expects `rejected cerastes-config_macro_read @ L10`, so c1 fails that test.

## Ready for c2
- [R] $S/edg-backend-base/mkbin.sh <name> (shellcheck clean) makes $S/<name>/bin: `cerastes` changes to $W for
  vlibc_source_fixture runs only; `cerastes-fe.sh` sets CERASTES_INCLUDE_DIR=$W/include. One run of each kind
  checked on c1: identical to the base. 49 test files use that fixture option.
- This needs $W/include, $W/tests/vlibc and $W/scripts/testdata identical to base-wt's: [R] they were, apart from a
  __pycache__ under scripts/testdata/predicates/probes. I re-check before the c2 run. If another agent edits
  tests/vlibc, say so: the fixture runs would then need another route.
- The regeneration on c2 uses the same `cerastes` wrapper (regen_vpr.py --cerastes $S/c2/bin/cerastes).
