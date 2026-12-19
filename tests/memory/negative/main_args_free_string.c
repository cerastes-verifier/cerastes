// expect: error invalid-free @ L11
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (Audit M0 should-fix 2; "no free on a reachable path"): free(argv[0]): the block of an argument string is held by nobody (no token, no permission): invalid-free at the call (argv[0] may be NULL, free(NULL) is fine: the failing case is argc > 0)
// Audit M0 should-fix 2: invalid-free at the marked line (prediction: the category of heap_free_borrowed.c; a second category at the line would be a first-run correction with its reason)
#include <cerastes.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
  free(argv[0]);  // <- here
  return argc;
}
