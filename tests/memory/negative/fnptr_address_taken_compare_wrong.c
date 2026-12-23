// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_address_taken_compare.c
// Pins: record 0076 item 9: the cell holds the null it was initialized with
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*p)(int) = NULL; (void)&p;
  CERASTES_CHECK(p != NULL);  // <- here
  return p != NULL;
}
