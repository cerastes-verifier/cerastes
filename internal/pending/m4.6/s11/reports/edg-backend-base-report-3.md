# edg-backend-base report 3 (M4.6 session 11): differential of c2 against the base: as pre-registered, no STOP

Run from $S/base-wt (tip c220ed2e's tests) with only the binaries replaced ($S/frozen/c2, SHA256SUMS OK after the
run). [R] every item.

| check | result |
|---|---|
| regeneration (regen_vpr.py -j 3, 693 s) | files expected 12709, written 12709, missing 0 |
| .vpr and .map against base (diff -r) | same list of 25418 files, every one byte-identical; MANIFEST entries equal |
| rejections.py --base (4867 runs, 7021 lines, -j 3) | differs in ONE test, 2 runs; every other run the same tag and line |
| raw outputs (rejtexts.py, 4867 runs, every one exit 2) | only the same 2 files differ; all others equal byte for byte after reading base-wt as $W (32 differ as written, paths only; line 1, the command, is not compared) |

The one difference, the pre-registered one: tests/scalar/negative/config_read_command_line_paste_gate_utf8.c,
c++20 and c23: `cerastes-config_macro_read @ 10` -> `cerastes-ambiguous_source_text` with no file or line. c2's text
(changed from c1's):
  error #cerastes-ambiguous_source_text: the replacement list of the macro "Y", defined on the command line, holds a
  character outside ASCII or a universal character name outside a literal, in a macro of the command line, whose
  bytes the front end does not read as the compilers do: write it in ASCII: the front end, GCC and Clang do not all
  read this text the same way, so cerastes could verify another program than the one that is built (decision 0074
  item 18)
The test's header still expects `rejected cerastes-config_macro_read @ L10`: rejections.py lists it as its only
MISMATCH (hence rc 1), and the test will fail until the owner's answer to question 684 is applied.

Setup (as report 2 described): $S/c2/bin from edg-backend-base/mkbin.sh: `cerastes` changes to $W for
vlibc_source_fixture runs only; `cerastes-fe.sh` sets CERASTES_INCLUDE_DIR=$W/include. $W/include, tests/vlibc and
scripts/testdata (without __pycache__) equalled base-wt's before and after the run.

Outputs: $S/c2/{rejections.txt,rejections.log,rej-out/,rej-compare.txt,vpr/,vpr-compare.txt,regen.log,times.txt}.
No self-test, lint, driver self-test or Silicon run was part of this job (not run). No process of mine is running.
