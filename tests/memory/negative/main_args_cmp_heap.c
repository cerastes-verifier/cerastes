// expect: error pointer-comparison @ L15
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (premise (i) of the ARGV_LIVE argument, C23 6.5.9 (6): an argument string may sit right after another object; Audit M0 should-fix 2): the comparison row of `==` is unprovable for argv[0] against a pointer into a block it is not known to be in: pointer-comparison at the `==`, one error (here against a live heap pointer)
// Audit M0 should-fix 2: pointer-comparison at the marked line
#include <cerastes.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
  char *p = (char *)malloc(1);
  if (p == NULL) {
    return 2;
  }
  int same = argv[0] == p;  // <- here
  free(p);
  return same;
}
