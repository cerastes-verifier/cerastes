// expect: rejected cerastes-unsupported_type @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): an array of function pointers is refused until Part R
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*table[2])(int) = {NULL, NULL};  // <- here
  return table[0] != NULL;
}
