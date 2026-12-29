# edg-backend-2, report 2 (M4.5e3 session 5): the preparations for J, and Commit 8's stale texts

S = W/build/m4.5e3/s5.  Nothing was applied to W's tree; no verifier run.

## At J
1. `S/tools/joinJ.sh <J>`: merge, pins, bootstrap, then J's test lists (`jlists.py write` -> S/j-lists).  With `JDIR=<S15's vpr/st/rej-out directory> FDIR=<S15's frozen driver>` (at once, or later with `STEP=base`): S/base and S/frozen/base become
   links (never written) and the baseline is checked against the lists (`jlists.py check`: every Viper file and map, every complete refusal text, a non-empty st/).  It says `BASE READY`.
2. `S/tools/assemble.sh` (W clean, J committed): see below.
3. `S/tools/proofJ.sh asm <6|10>`: builds W, freezes into S/frozen/asm, then self-test, regeneration, both lints, `--check-headers`, raw refusals, and `cmpJ.py` (S/asm/verdict.txt).  `REGEN_OPTS` for further regen_vpr.py options if S15's
   baseline used any.  `cmpJ.py` takes the baseline's checkout from FDIR's README; if S15 regenerated from another checkout, `BASE_ROOT=<a>:<b>`.
   Rules in cmpJ.py: Viper, maps, self-test files identical, new ones allowed; refusals identical but for the text-only names (`const_stat_struct_reject_quantifier`, `forall_reject_base_loaded`, `forall_reject_old_argument`,
   `reject_pure_forall_argument_reads_memory`; same exit, line and tag) and F-4 retired.  `ALLOW_ST="file ..."` for self-test files meant to change.
`cmpbase.sh` and `baseline.sh` are not used.

## Assembly
A merge, not patches: `assemble.sh` cuts a commit object from A's tree over 155d4237e9 (src tests scripts doc internal/encoding.md; ref refs/tmp/e3-asm), merges it three ways with W's HEAD and applies the difference to the working tree
(`git add -N` for new files; nothing staged or committed).  It holds the three parts and lint-owner2's and mutator-tests3's files as A has them when it runs.
Dry runs (`--dry <rev>`, W untouched; A as of about 22:35Z):
- s15 741cdcf216 merged with 155d4237e9 (as you asked): that merge itself conflicts in scripts/test_lint_viper.py and src/viper/selftest.cpp; A onto it: src/viper/selftest.cpp (the include list and the define calls) and tests/README.md.
- s15's tip has moved: c4a243abbb, which merges 155d4237e9 itself: A onto it conflicts in tests/README.md only (both sides insert into the `memory/` row).  `readme_row.py` (called by assemble.sh) keeps S15's row and adds our insertion; tested.
- S15's lint commits (1dbbd71b66, bba5f00e3e) merge with lint-owner2's changes without a textual conflict.  That they work together is not tested: the proof's lints and the lint's test scripts show it.
- W's HEAD 27a4e52605 and c4a243abbb merge cleanly.

## Commit 8's stale texts: S/edg-backend-2/stale_texts.py
`apply <checkout>`: 32 literals in encode.cpp, check.cpp and one line of selftest_cases37.inc; each old literal must stand exactly as often as the script says (four encode.cpp texts and one check.cpp text stand twice), or nothing is written.
Then `scripts/format.sh` (the raw replacement leaves 7 and 2 clang-format warnings).  Tried on a scratch copy of J-like sources (s15 tip + A): applies; no literal with those session names is left in either file; NOT built, self-test NOT run.
`rows <rej-out>...` and `selftest <checkout>` give the tables again; rerun `rows S/base/rej-out` at J (S15's, m5b's and cxx's new tests are not searched yet).

Two texts beyond the named sessions, because they contradict what is accepted:
- "a member read ... in a loop invariant or a `check` ... not built yet": both are built; it now names `CERASTES_KEEPS`, a measure, a ghost value.
- check.cpp's "a global or `static` array, a member is M8's" (both accepted as the argument) and encode.cpp's contract "a global: M8".

Self-test expected strings that change: only `e1e2e_rej_rowparam_of_a_pure_function` (cases37 916), on the plan's text-only list.  Other cases keep their substrings ("is not a pointer variable", "members and globals under a binder").

Corpus rows whose raw text changes (same tag and line; from m3-v0, S15's session-start base and A's runs; both modes):
| file | lines | pair | on the plan's text-only list |
|---|---|---|---|
| tests/memory/negative/ptr_spec_reject_quantifier_bases.c | 124 | pointer argument in code | yes |
| array_rows_param_depth3_reject_struct_elements.c | 26 27 34 35 | element of an unaccepted array of structures | NO |
| array_rows_struct_elem_nested_reject_positions.c | 56 63 71 79 85 151 | same | NO |
| const_arr_ptr_null_callback.cpp | 41 46 | same | NO |
| const_arr_ptr_null_library_leaf.cpp | 30 | same | NO |
| const_arr_ptr_pick_callback.cpp | 33 | same | NO |
| const_arr_ptr_pick_places.cpp | 50 | same | NO |
| const_arr_reject_element_leaves.c | 71 | same | NO |
| const_arr_reject_local_matrix_member.c | 30 36 42 48 54 | same | NO |
| const_arr_reject_local_shapes.cpp | 36 42 | same | NO |
(all in tests/memory/negative/).  The nine "NO" files need your word: the plan lists `array_rows_param_depth3_reject_pure.c`, not these.  Commit 8's proof needs them in its text-only list.
Left alone: the case description at selftest_cases36.inc 2050 ("Part F's", not a message); the survey's dead-code line (E 16353: code, not a text).

## Tested
- jlists.py on W against m3-v0: it reports 60 Viper files and 4 refusal texts missing.  m3-v0 lacks Commit 6's newest tests, so it is not HEAD's full list (my report 1 compared the six missing forall refusals with the frozen m3 directly).
- cmpJ.py on HEAD's baseline against a copy with three faults: the tag change fails, the listed text-only change passes, the retired F-4 text is not a failure; unchanged Viper and st compare equal.
- shellcheck: joinJ.sh, proofJ.sh clean; assemble.sh one style note (SC2001).  joinJ.sh and proofJ.sh themselves were NOT run.
