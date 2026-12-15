# test-mutator-r7 state (written after Task 1)
Done: Task 1 and Task 2 (81 passed, 0 failed on frozen r7; report 2 written). Nothing running.
Next step: when told that build/m4.5f3/s4/frozen/r7/ is cut, check sha256 of build/cerastes and build/cerastes-fe against it, then
one `python3 scripts/run_tests.py -j 4 <the 20 files>` (timed; ask the orchestrator first: one runner at a time), correct only NEW
tests' expect lines under question 160 (reason in the header, listed in report 2); the four re-expected files take run lines only if
they match the Q-s4-1 rule, else report. Report 2 = build/m4.5f3/s4/test-mutator-r7-report-2.md.
Files: tests/annotations/pp_paste_ident_outer_harmless.c, pp_char_sep_harmless.c (edited); tests/annotations/negative/pp_{char_sep_relex.c,
char_sep_relex.cpp,counter_paste_three.c (edited), lone_quote_relex.cpp, dquote_relex.c, nonlone_quote_relex.c, prefixed_quote_relex.c,
formed_quote_relex.c, paste_middle_param_outer.c, paste_middle_literal_outer.c, paste_middle_digraph.c, paste_chain_params.c,
paste_middle_unused.c, lone_quote_alone.c, dquote_alone.c, nonlone_quote_alone.c, prefixed_quote_alone.c, system_paste_middle.c}.
Scratch: build/m4.5f3/s4/test-mutator-r7/ (gen.py + spec.py regenerate the new files; do not rerun gen.py after any hand edit).
Open question for the orchestrator: twin pointers of pp_char_sep_relex.* re-pointed (finding 1); move pp_char_sep_harmless.c under negative/?
