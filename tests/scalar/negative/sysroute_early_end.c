// expect: rejected cerastes-program_file_read_as_system @ L8
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the refusal is the back end's first check and ends the run: one error, the new one, though the program also has an annotation error
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: the run ends at the refusal: the program's own old_outside_ensures (the pure body of g) is not reported beside it, since no annotation check runs; the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160).
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_free.h>

CERASTES_PURE bool g(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return cerastes_old(*p) > 0;
}

int use(int x)
{
  return x;
}
