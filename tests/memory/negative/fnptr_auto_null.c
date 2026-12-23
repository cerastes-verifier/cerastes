// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_auto.c
// Pins: record 0076 item 6: an `auto` local may be null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int plain(int (*f)(int), int x)
{
  auto g = f;
  return g(x);  // <- here
}
