// expect: rejected cerastes-program_file_read_as_system @ L8
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): a file that a route header includes by quotes is flagged by inheritance: one error, at the program's own #include (the nearest ancestor the front end read as the program's)
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: exactly one error at the program's include line: the inner file (quotes, inside the route header) is flagged too, and is covered by its ancestor's report, not reported at its own line or in the header; the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160).
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_nested.h>

int use(int x)
{
  return x;
}
