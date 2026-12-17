// expect: rejected cerastes-program_file_read_as_system @ L8
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the route hides #1422 (a multi-character constant) in both modes
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: refused in both modes: EDG's #1422 (a multi-character constant) is dropped in a system file in C and in C++; the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160).
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_multichar.h>

int use(int x)
{
  return x;
}
