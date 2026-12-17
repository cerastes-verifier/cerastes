// expect: rejected cerastes-program_file_read_as_system @ L16
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): two linemarker pairs in a row make two continuations of the primary (a chain, primary -> C1 -> C2); the walk follows the chain, so the route include after the second pair is refused at its line (audit SYS3, S1; probe q5.c)
// Pre-registered from audit SYS3 (S1) and the rule, before any run of this test: rejected program_file_read_as_system at the route include after the second pair (line 16); no internal_inconsistency. Corrected under question 160 after the first run: written with the include on line 15, directly after the closing linemarker, the binary reported the error as `bar.h`, line 2 (the presumed position of the boundary line: invariant 7, audit SYS3's S2, reported to the orchestrator); a filler line `int sysroute_lmc_w;` now stands between the marker and the include, as in the auditor's probe q5.c, and the expectation moved from L15 to L16
#include <cerastes.h>

# 1 "foo.h" 1
int sysroute_lmc_x;
# 11 "tests/scalar/negative/sysroute_linemarker_chain.c" 2
int sysroute_lmc_y;
# 1 "bar.h" 1
int sysroute_lmc_z;
# 15 "tests/scalar/negative/sysroute_linemarker_chain.c" 2
int sysroute_lmc_w;
#include <../tests/scalar/headers/sysroute_free.h>

int use(int x)
{
  return x;
}
