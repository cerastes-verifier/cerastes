// expect: rejected cerastes-program_file_read_as_system @ L9
// mode: c23
// c-only: in C++ the same list is the front end's hard error #146 on both routes
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the route hides #1162 (an excess initializer) in C; refused at the include line (the quoted twin shows the front end's own refusal)
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: refused, not verified: EDG's #1162 (excess initializers) is dropped in a system file; the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160).
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_excess_init.h>

int use(int x)
{
  return x;
}
