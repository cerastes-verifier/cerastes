// expect: rejected cerastes-program_file_read_as_system @ L9
// expect: rejected cerastes-program_file_read_as_system @ L10
// mode: c23, c++20
// twin: tests/scalar/sysroute_twice_quoted.c
// Pins: 0011 item 4 (question 628): the same route header included twice is two errors, one at each line (the user repairs both)
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run: one error for each include line that reached a relaxed file: two lines, two errors (a header read twice is two records); the line is the program's own `#include`, and the test-mutator confirms it on the built binary (question 160). Corrected under question 160 after the first run (the sys-wt binary, the builder's): the expectation was L8 and L9, written one line short, because the generator counted the two `expect:` lines as one header line; the two `#include` lines are lines 9 and 10 of the file, and the binary reports 9 and 10 in both modes.
#include <cerastes.h>

#include <../tests/scalar/headers/sysroute_twice.h>
#include <../tests/scalar/headers/sysroute_twice.h>

int use(sysroute_word x)
{
  return x;
}
