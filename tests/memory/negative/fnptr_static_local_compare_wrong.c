// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_static_local_compare.c
// Pins: record 0076 item 9 with record 0041 item 12: the value of a `static` local is unknown on entry: not known null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  static int (*p)(int);
  CERASTES_CHECK(p == NULL);  // <- here
  return p != NULL;
}
