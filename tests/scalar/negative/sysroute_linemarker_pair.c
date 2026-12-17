// expect: rejected cerastes-line_directive_in_verify @ L8
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628) with the line-directive rule: a linemarker pair in the primary file (the shape of a preprocessor's output, `gcc -E`) makes EDG record a second top-level file record for the primary's continuation; the walk of the include tree must leave it to line_directive_in_verify, at the linemarker's line, and not end in an internal inconsistency (exit 3, no position)
// Pre-registered from the audit of question 628's port (S1, probe lm1.c), before the fix and before any run on it: rejected line_directive_in_verify, as Commit 4's binary reports it for the probe, at the first linemarker's line (8 on frozen/v2d, run directly with the silicon_timeout hook before any fix; frozen/sys, which ends in internal_inconsistency, exit 3, is the regression this test pins)
#include <cerastes.h>

# 1 "foo.h" 1
int sysroute_lm_x(int x)
{
  return x;
}
# 14 "tests/scalar/negative/sysroute_linemarker_pair.c" 2

int use(int x)
{
  return x;
}
