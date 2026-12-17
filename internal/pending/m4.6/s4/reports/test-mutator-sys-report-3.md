# test-mutator-sys report 3 (audit SYS3, S1: the continuation tests), on frozen/sys2

Outcome: three new must-fail tests, all PASS on `build/cerastes` (cmp-equal to frozen/sys2) in every mode; `--check-headers` 9990 of 9990 ok [R]. Only these three files were added; nothing else changed. No process left.

| file (tests/scalar/negative/) | modes | expect | for |
|---|---|---|---|
| sysroute_linemarker_pair_system.c | c23 (c-only: C++ #146 is a hard error a system region does not drop) | rejected cerastes-line_directive_in_verify @ L9 (first linemarker) | the reliance: a pair closed `2 3`, then an excess initializer (probe q10.c); the first run matched the pre-registered line |
| sysroute_linemarker_chain.c | c23, c++20 | rejected cerastes-program_file_read_as_system @ L16 | the `c = c->next` chain: two pairs in a row, route include after the second (probe q5.c) |
| sysroute_linemarker_pair_system_include.c | c23, c++20 | rejected cerastes-program_file_read_as_system @ L12 | `!parent.continuation` (system_read.cpp:120): pair closed `2 3`, then a quoted include of sysroute_multichar.h (the q4.c shape: a file included below the flagged continuation) |

Run: `run_tests.py -j 3` over the three, once each, all PASS (chain: 2 modes, the others as listed).

## Question 160 correction (one) and a finding
`sysroute_linemarker_chain.c` was first written with the route include on the line directly after the second closing linemarker (L15). The binary refused it correctly
but printed the error as `bar.h`, line 2 (the harness: "unexpected error (in bar.h) ... @ L2; missing @ L15"). The boundary line after a closing linemarker takes the
presumed position of the previous marker's file: the invariant-7 cosmetic of audit SYS3's S2, here at the very first line after the pair (the lookup entry's reuse,
il.c:3858-3869 [I]). The auditor's q5.c has a filler line between marker and include; I did the same (`int sysroute_lmc_w;`) and moved the expectation L15 -> L16, reason in
the test's header. This is a refusal either way; the position for a include on the line right after a closing linemarker is wrong (bar.h:2 instead of the primary's line 15)
and is not pinned by any test (I did not write a test that pins the wrong position). For the orchestrator: report it with S2.
The other two tests' pre-registered lines matched on the first run. Not run: mutation of system_read.cpp (mutate.py), so "kills line 95 / line 120 mutants" is [I].
