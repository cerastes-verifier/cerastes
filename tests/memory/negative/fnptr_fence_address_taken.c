// expect: rejected cerastes-unsupported_type @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): a function pointer local whose address is taken (declaration and `&p` on one line) is refused until Part C
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*p)(int) = NULL; (void)&p;  // <- here
  return p != NULL;
}
