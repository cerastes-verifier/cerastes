// expect: error null-dereference @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_clobber_internal.c
// Pins: record 0076 item 8 (question 717): a declared-only function counts as calling every escaped function, so an exported owner's `static` pointer is unknown after it
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void fire(void)
    CERASTES_ENSURES(true);

int run(int x)
{
  static int (*s)(int);
  s = inc;
  fire();
  return s(x);  // <- here
}
