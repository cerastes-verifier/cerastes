// expect: error null-dereference @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_clobber_internal.c
// Pins: record 0076 item 8: an exported owner is escaped: the call through `f` may call it back, so its `static` local is unknown after it
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int run(void (*f)(void), int x)
    CERASTES_REQUIRES(f != NULL)
{
  static int (*s)(int);
  s = inc;
  f();
  return s(x);  // <- here
}
