// expect: rejected cerastes-program_file_read_as_system @ L8
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): a program header reached as <../tests/...> through the driver's system directory <repo>/include is read by the front end as a system file; refused whatever it contains
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: a header with no relaxed construct is refused for its route alone, in both modes; the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160).
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_free.h>

int use(int x)
{
  return x;
}
