// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): a pointer to a function pointer is refused until Part C
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (**pp)(int))  // <- here
{
  return pp != NULL;
}
