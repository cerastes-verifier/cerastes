// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 Not built: a designator of a `noreturn` function in a static initializer (UNSURE: how the fixture is spelled beside record 0075's noreturn rules)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

[[noreturn]] static void die(void)
    CERASTES_ENSURES(false)
{
  for (;;) {
  }
}

static void (*hook)(void) = die;  // <- here

int use(void)
{
  return hook != NULL;
}
