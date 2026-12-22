// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): a global function pointer is refused until Part C
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*hook)(int);  // <- here

int use(void)
{
  return hook != NULL;
}
