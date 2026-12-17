// expect: rejected cerastes-program_file_read_as_system @ L12
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the primary's continuation after a linemarker pair is the primary's own text, so a route include after the pair is refused at its line, as without the pair
// Pre-registered from the audit of question 628's port (S1, probe lm2.c), before the fix and before any run on it: rejected program_file_read_as_system at the route include after the pair (the walk reads the continuation's children as the primary's); the line_directive_in_verify of the pair itself is not expected, because the new check is the back end's first and ends the run; a question-160 candidate
#include <cerastes.h>

# 1 "foo.h" 1
int sysroute_lm2_x;
# 11 "tests/scalar/negative/sysroute_linemarker_route.c" 2

#include <../tests/scalar/headers/sysroute_free.h>

int use(int x)
{
  return x;
}
