// expect: error invalid-free @ L11
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17 (Audit M0 should-fix 2): free(argv): the array's block is held by nobody and only a read share of its cells and liveness is given: invalid-free at the call
// Audit M0 should-fix 2: invalid-free at the marked line (prediction, as main_args_free_string.c)
#include <cerastes.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
  free(argv);  // <- here
  return argc;
}
